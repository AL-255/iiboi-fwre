#include "board_acqm.h"
#include "emu_common.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

/* ============================================================================
 * Acquisition MPU (ACQM, Board A25/A28) — Motorola MC6809
 * Memory Map:
 *   0x0000..0x5FFF : 24 KiB RAM (Dual-Port + Mailbox + Private SRAM)
 *   0x6000..0x7FFF : MMIO Peripheral Registers
 *   0x8000..0xFFFF : Banked 32 KiB EPROM (Bank 0/1 via 0x6830 bit 7)
 * ============================================================================ */

/* --- Sampling Head Catalog & Real NMC9346 EEPROM Loader --- */

const char *head_model_name(head_model_t model) {
    switch (model) {
        case HEAD_SD24: return "SD-24";
        case HEAD_SD26: return "SD-26";
        case HEAD_SD22: return "SD-22";
        case HEAD_SD20: return "SD-20";
        case HEAD_SD32: return "SD-32";
        default:        return "EMPTY";
    }
}

const char *head_model_filename(head_model_t model) {
    switch (model) {
        case HEAD_SD24: return "Tek_SD24_B022902.bin";
        case HEAD_SD26: return "Tek_SD26_B022381.bin";
        case HEAD_SD22: return "Tek_SD22_B010254.bin";
        case HEAD_SD20: return "Tek_SD20_B010594.bin";
        case HEAD_SD32: return "Tek_SD32_B010122.bin";
        default:        return NULL;
    }
}

int head_model_channels(head_model_t model) {
    switch (model) {
        case HEAD_SD24:
        case HEAD_SD26:
        case HEAD_SD22: return 2;
        case HEAD_SD20:
        case HEAD_SD32: return 1;
        default:        return 0;
    }
}

head_model_t head_model_parse(const char *name) {
    if (!name || !*name) return HEAD_NONE;
    char norm[16];
    size_t n = 0;
    for (const char *p = name; *p && n < sizeof(norm) - 1; p++) {
        if (*p == '-' || *p == '_' || *p == ' ') continue;
        norm[n++] = (char)toupper((unsigned char)*p);
    }
    norm[n] = '\0';
    if (strcmp(norm, "SD24") == 0) return HEAD_SD24;
    if (strcmp(norm, "SD26") == 0) return HEAD_SD26;
    if (strcmp(norm, "SD22") == 0) return HEAD_SD22;
    if (strcmp(norm, "SD20") == 0) return HEAD_SD20;
    if (strcmp(norm, "SD32") == 0) return HEAD_SD32;
    return HEAD_NONE;
}

/* --- NMC9306 / NMC9346 Microwire Serial EEPROM --- */

static void nmc9346_reset_io(nmc9346_t *ee) {
    ee->cs = 0;
    ee->sk = 0;
    ee->di = 0;
    ee->oe = 0;
    ee->prev_sk = 0;
    ee->shift_in = 0;
    ee->bits_in = 0;
    ee->shift_out = 0xFFFFu;
    ee->bits_out = 0;
    ee->reading = false;
    ee->dummy_zero = false;
}

static void nmc9346_clock_rising(nmc9346_t *ee) {
    if (!ee->cs) {
        return;
    }

    if (ee->reading) {
        if (ee->dummy_zero) {
            /* 10th SK rising edge clocks out the Microwire dummy 0-bit and presents D15 */
            ee->dummy_zero = false;
            return;
        }
        if (ee->bits_out > 0) {
            ee->shift_out = (uint16_t)((ee->shift_out << 1) | 1u);
            ee->bits_out--;
            if (ee->bits_out == 0) {
                ee->reading = false;
            }
        }
        return;
    }

    /* Wait for Start Bit (1) */
    if (ee->bits_in == 0 && ee->di == 0) {
        return;
    }

    ee->shift_in = (ee->shift_in << 1) | (uint32_t)(ee->di & 1u);
    ee->bits_in++;

    /* NMC9346: 1 start bit + 2-bit opcode + 6-bit address = 9 bits */
    if (ee->bits_in == 9) {
        uint8_t opcode = (uint8_t)((ee->shift_in >> 6) & 0x03u);
        uint8_t addr = (uint8_t)(ee->shift_in & 0x3Fu);
        if (opcode == 0x02u) {
            /* READ command: DO outputs dummy 0-bit until next SK rising edge presents D15 */
            ee->shift_out = ee->words[addr];
            ee->bits_out = 16;
            ee->reading = true;
            ee->dummy_zero = true;
        }
    } else if (ee->bits_in == 25) {
        /* WRITE command: 9-bit header + 16-bit data */
        uint8_t opcode = (uint8_t)((ee->shift_in >> 22) & 0x03u);
        uint8_t addr = (uint8_t)((ee->shift_in >> 16) & 0x3Fu);
        if (opcode == 0x01u) {
            ee->words[addr] = (uint16_t)(ee->shift_in & 0xFFFFu);
        }
        ee->bits_in = 0;
        ee->shift_in = 0;
    }
}

static uint8_t nmc9346_get_do(const nmc9346_t *ee) {
    if (ee->cs && ee->reading) {
        if (ee->dummy_zero) {
            return 0u;
        }
        return (uint8_t)((ee->shift_out >> 15) & 1u);
    }
    return 1u;
}

static void nmc9346_write_pin(nmc9346_t *ee, uint8_t pin, uint8_t val) {
    uint8_t bit = val & 1u;
    switch (pin & 3u) {
        case 0: /* CS */
            ee->cs = bit;
            if (!ee->cs) {
                ee->shift_in = 0;
                ee->bits_in = 0;
                ee->reading = false;
                ee->dummy_zero = false;
                ee->bits_out = 0;
                ee->shift_out = 0xFFFFu;
            }
            break;
        case 1: /* SK */
            if (!ee->prev_sk && bit) {
                nmc9346_clock_rising(ee);
            }
            ee->prev_sk = bit;
            ee->sk = bit;
            break;
        case 2: /* DI */
            ee->di = bit;
            break;
        case 3: /* OE */
            ee->oe = bit;
            break;
        default:
            break;
    }
}

/* --- Acquisition Analog Signal Path, Diag ADC & Measurement Engine --- */

#define ACQM_FIRQ_PERIOD_CYCLES 16667u /* ~120 Hz periodic timer at 2 MHz 6809 E-clock */

static void acqm_update_irq(board_acqm_t *acqm) {
    bool exec_irq = (acqm->acq_status & 0x40u) != 0u;
    bool cha_irq  = ((acqm->acq_status & 0x20u) != 0u) && ((acqm->sys_ctrl_bank & 0x08u) != 0u);
    bool chb_irq  = ((acqm->acq_status & 0x10u) != 0u) && ((acqm->sys_ctrl_bank & 0x10u) != 0u);
    m6809_set_irq(&acqm->cpu, exec_irq || cha_irq || chb_irq);
}

static double acqm_rand_gauss(board_acqm_t *acqm) {
    /* Fast xorshift32 summed over 3 uniforms -> approx zero-mean Gaussian in [-1, +1] */
    uint32_t x = acqm->noise_rng;
    if (x == 0u) x = 0x9E3779B9u ^ (uint32_t)(acqm->board_idx * 0x10001u);
    double sum = 0.0;
    for (int i = 0; i < 3; i++) {
        x ^= x << 13;
        x ^= x >> 17;
        x ^= x << 5;
        sum += ((double)(x & 0xFFFFu) / 32767.5) - 1.0;
    }
    acqm->noise_rng = x;
    return sum / 3.0;
}

static double acqm_head_signal_v(board_acqm_t *acqm, int head, int subch, bool with_noise) {
    if (head < 0 || head > 1) return 0.0;
    head_model_t model = acqm->head_model[head];
    if (model == HEAD_NONE || subch >= head_model_channels(model)) {
        return 0.0;
    }

    /* Realistic sampling-head fast rising edge with subtle overshoot/ring & thermal noise:
     *   - Baseline ~ -0.15 V, high level ~ +0.17 V (~320 mVpp step, ~3-4 divs at 100 mV/div)
     *   - Distinct edge phase & amplitude per head/subchannel so Ch1..Ch8 are distinguishable
     *   - Crisp rise time (width ~0.022 of screen) + realistic damped under/overshoot ring */
    double u = acqm->acq_sample_t;
    int ch_id = acqm->board_idx * 4 + head * 2 + subch;
    double u0 = 0.32 + 0.06 * (double)(ch_id & 3);
    double amp = (subch == 0) ? 0.165 : 0.135;
    if (model == HEAD_SD32) amp *= 1.10;
    else if (model == HEAD_SD22) amp *= 0.90;

    double dt = u - u0;
    double step = amp * tanh(dt / 0.022);
    double ring = 0.0;
    if (dt > 0.0) {
        ring = amp * 0.16 * exp(-dt / 0.065) * sin(dt * 68.0);
    }
    double v = 0.01 + step + ring;
    if (with_noise) {
        /* ~7 mV RMS realistic sampling thermal noise */
        v += 0.014 * acqm_rand_gauss(acqm);
    }
    return v;
}

static double acqm_input_voltage(board_acqm_t *acqm, int ch, bool head_strobed, bool with_noise) {
    uint8_t shift = (uint8_t)((1 - ch) * 3);
    uint8_t sel = (uint8_t)(7u - ((acqm->input_mux_gain >> shift) & 0x07u));
    switch (sel) {
        case 4u: return  2.0;    /* +2V calibration reference */
        case 5u: return -2.0;    /* -2V calibration reference */
        case 6u: return  0.016;  /* +16mV calibration reference */
        case 7u: return  0.0;    /* Ground */
        default: {
            /* sel 0..3: Sampling head inputs (head = sel >> 1, subch = sel & 1).
             * Sampling bridge only outputs V(t) when strobed by TBC hardware strobe;
             * during ACQM internal software strobe ($6C20) for cal/POST, bridge is quiescent (0V). */
            if (!head_strobed) return 0.0;
            int head = (int)((sel >> 1) & 1u);
            int subch = (int)(sel & 1u);
            return acqm_head_signal_v(acqm, head, subch, with_noise);
        }
    }
}

static uint8_t acqm_sample_adc8(board_acqm_t *acqm, int ch, bool head_strobed) {
    double vin = acqm_input_voltage(acqm, ch, head_strobed, true);
    double sig_offs = (double)((int)acqm->sig_offs_dac[ch] - 0x2000);
    double oscor = (double)((int)acqm->dac_regs[ch] - 0x80);
    double gain_scale = (double)acqm->var_gain_dac[ch] / (double)0x0155;
    /* Bit (6 + ch) of input_mux_gain: 1 = x2 mode, 0 = x20 mode (10x higher gain) */
    bool x2_mode = ((acqm->input_mux_gain >> (6 + ch)) & 1u) != 0u;
    double atten_mult = x2_mode ? 1.0 : 10.0;

    /* At gain_dac=0x0155 and x2:
     *   vin:      +125 counts/V (+16mV -> +2 counts, +/-2V -> saturate)
     *   sig_offs: +1/32 count/LSB (+/-2048 -> +/-64, span 128)
     *   oscor:    -110/255 count/LSB (0x00..0xFF -> span 110) */
    double val = 128.0
               + (vin * 125.0 + sig_offs / 32.0) * gain_scale * atten_mult
               - (oscor * (110.0 / 255.0));

    if (val <= 0.0)   return 0x00u;
    if (val >= 255.0) return 0xFFu;
    return (uint8_t)(val + 0.5);
}

static uint8_t acqm_comp_raw(board_acqm_t *acqm, int ch, bool head_strobed) {
    double vin = acqm_input_voltage(acqm, ch, head_strobed, false);
    int sig_dac = 0x2000 + (int)(vin * (double)0x1E7A / 2.0);
    return (sig_dac > (int)acqm->comp_ref_dac[ch]) ? 1u : 0u;
}

static uint8_t acqm_read_diag_adc_mux(const board_acqm_t *acqm) {
    uint8_t mux = acqm->diag_adc_mux;
    switch (mux) {
        case 0x00u: case 0x01u: case 0x02u: case 0x03u:
            return acqm->dac_regs[0x1Cu + (mux & 3u)];
        case 0x04u: return (uint8_t)((acqm->head_ctrl3_dac[0] >> 4) & 0xFFu);
        case 0x05u: return (uint8_t)((acqm->head_ctrl3_dac[2] >> 4) & 0xFFu);
        case 0x06u: return (uint8_t)((acqm->head_ctrl3_dac[3] >> 4) & 0xFFu);
        case 0x07u: return (uint8_t)((acqm->head_ctrl3_dac[1] >> 4) & 0xFFu);
        case 0x08u: case 0x09u: case 0x0Au: case 0x0Bu:
            return acqm->dac_regs[0x08u + (mux - 0x08u)];
        case 0x0Cu: case 0x0Du: case 0x0Eu: case 0x0Fu:
            return acqm->dac_regs[0x04u + (mux - 0x0Cu)];
        case 0x12u: return acqm->dac_regs[0x03u];
        case 0x13u: return acqm->dac_regs[0x02u];
        case 0x18u: return acqm->dac_regs[0x00u];
        case 0x19u: return acqm->dac_regs[0x01u];
        case 0x28u: return (uint8_t)((acqm->comp_ref_dac[0] >> 6) & 0xFFu);
        case 0x29u: return (uint8_t)((acqm->comp_ref_dac[1] >> 6) & 0xFFu);
        case 0x2Au: return (uint8_t)((acqm->sig_offs_dac[0] >> 6) & 0xFFu);
        case 0x2Bu: return (uint8_t)((acqm->sig_offs_dac[1] >> 6) & 0xFFu);
        case 0x30u: return 0xB3u; /* +Reference rail (expected 0xA1..0xC5) */
        case 0x38u: return 0x4Du; /* -Reference rail (expected 0x3B..0x5F) */
        case 0x90u: {
            uint32_t v = ((uint32_t)acqm->var_gain_dac[0] * 12u / 10u) >> 4;
            return (v > 255u) ? 255u : (uint8_t)v;
        }
        case 0x91u: {
            uint32_t v = ((uint32_t)acqm->var_gain_dac[1] * 12u / 10u) >> 4;
            return (v > 255u) ? 255u : (uint8_t)v;
        }
        default:
            return 0x80u;
    }
}

static void acqm_clear_meas_ch(board_acqm_t *acqm, int ch) {
    if (ch == 0) {
        acqm->acq_status &= (uint8_t)~0x20u;
        acqm->wfm_addr_a = 0u;
    } else {
        acqm->acq_status &= (uint8_t)~0x10u;
        acqm->wfm_addr_b = 0u;
    }
    acqm->meas_filter_init[ch] = false;
    acqm->meas_filter_streak[ch] = 0u;
    acqm->meas_trans_seen[ch] = 0u;
    acqm_update_irq(acqm);
}

static void acqm_pulse_strobe(board_acqm_t *acqm, bool head_strobed) {
    /* 1. Waveform RAM capture (even bytes = Ch B, odd bytes = Ch A, base 0x0002) */
    if ((acqm->acq_ctrl & 0x0Cu) != 0u && acqm->wfm_ram_idx < 0x1400u) {
        uint16_t off = (uint16_t)(0x0002u + acqm->wfm_ram_idx * 2u);
        if (acqm->acq_ctrl & 0x04u) {
            acqm->ram[off] = acqm_sample_adc8(acqm, 1, head_strobed);
        }
        if (acqm->acq_ctrl & 0x08u) {
            acqm->ram[off + 1u] = acqm_sample_adc8(acqm, 0, head_strobed);
        }
        acqm->wfm_ram_idx++;
    }

    /* 2. Measurement system: comparators, dot filters, transition counters, interleave */
    bool prev_done[2] = {
        (acqm->acq_status & 0x20u) != 0u,
        (acqm->acq_status & 0x10u) != 0u
    };

    for (int ch = 0; ch < 2; ch++) {
        uint8_t raw = acqm_comp_raw(acqm, ch, head_strobed);
        acqm->meas_comp_raw[ch] = raw;

        bool en = (ch == 0) ? ((acqm->acq_ctrl & 0x20u) != 0u)
                            : ((acqm->acq_ctrl & 0x10u) != 0u);
        bool gate_ok = (ch == 0) ? (((acqm->acq_ctrl & 0x80u) != 0u) || prev_done[1])
                                 : (((acqm->acq_ctrl & 0x40u) != 0u) || prev_done[0]);

        if (!en || !gate_ok || prev_done[ch]) {
            continue;
        }

        if (ch == 0) {
            acqm->wfm_addr_a++;
        } else {
            acqm->wfm_addr_b++;
        }

        uint8_t nib = (uint8_t)((acqm->dot_filter_slope >> (ch * 4)) & 0x0Fu);
        uint8_t filter_len = (uint8_t)(7u - (nib & 0x07u));
        if (filter_len == 0u) filter_len = 1u;
        bool neg_slope = (nib & 0x08u) != 0u;

        if (!acqm->meas_filter_init[ch]) {
            acqm->meas_filter_out[ch] = raw;
            acqm->meas_filter_init[ch] = true;
            acqm->meas_filter_streak[ch] = 0u;
        } else if (raw == acqm->meas_filter_out[ch]) {
            acqm->meas_filter_streak[ch] = 0u;
        } else {
            acqm->meas_filter_streak[ch]++;
            if (acqm->meas_filter_streak[ch] >= filter_len) {
                uint8_t old_out = acqm->meas_filter_out[ch];
                acqm->meas_filter_out[ch] = raw;
                acqm->meas_filter_streak[ch] = 0u;

                bool slope_match = neg_slope ? (old_out == 1u && raw == 0u)
                                             : (old_out == 0u && raw == 1u);
                if (slope_match) {
                    uint8_t tc_nib = (uint8_t)((acqm->meas_trans_cnt >> (ch * 4)) & 0x0Fu);
                    uint8_t target = (uint8_t)(0x0Fu - tc_nib);
                    acqm->meas_trans_seen[ch]++;
                    if (target > 0u && acqm->meas_trans_seen[ch] >= target) {
                        acqm->acq_status |= (ch == 0) ? 0x20u : 0x10u;
                        acqm_update_irq(acqm);
                    }
                }
            }
        }
    }
}

/* --- MMIO & Memory Bus --- */

static uint8_t acqm_mmio_read(board_acqm_t *acqm, uint16_t addr) {
    if (addr >= 0x7400u && addr <= 0x741Fu) {
        return acqm->dac_regs[addr - 0x7400u];
    }

    switch (addr) {
        case 0x6000u: {
            uint8_t low = (uint8_t)((acqm->meas_comp_raw[0] & 1u)
                        | ((acqm->meas_filter_out[0] & 1u) << 1)
                        | ((acqm->meas_comp_raw[1] & 1u) << 2)
                        | ((acqm->meas_filter_out[1] & 1u) << 3));
            return (uint8_t)((acqm->acq_status & 0xF0u) | low);
        }
        case 0x6004u: return acqm->meas_trans_cnt;
        case 0x6008u: return acqm->acq_ctrl;
        case 0x600Cu: return (uint8_t)(acqm->wfm_addr_a >> 8);
        case 0x600Du: return (uint8_t)(acqm->wfm_addr_a & 0xFFu);
        case 0x600Eu: return (uint8_t)(acqm->wfm_addr_b >> 8);
        case 0x600Fu: return (uint8_t)(acqm->wfm_addr_b & 0xFFu);

        case 0x6800u:
        case 0x6804u: {
            uint8_t d0 = nmc9346_get_do(&acqm->eeprom[0]);
            uint8_t d1 = nmc9346_get_do(&acqm->eeprom[1]);
            return (uint8_t)(d0 | (uint8_t)(d1 << 1));
        }

        case 0x6810u: return acqm->jumpers;
        case 0x6820u: return acqm->board_ctrl_6820;
        case 0x6830u: return acqm->sys_ctrl_bank;

        case 0x6C30u: return acqm->dot_filter_slope;

        case 0x7000u: return acqm->diag_adc_val;
        case 0x7004u: return acqm->input_mux_gain;
        case 0x7008u: return acqm->misc_analog_ctrl;
        case 0x700Cu: return acqm->diag_adc_mux;
        case 0x7010u: return acqm->diag_adc_ready ? 1u : 0u;
        case 0x7018u: return (uint8_t)(acqm->var_gain_dac[0] >> 8);
        case 0x7019u: return (uint8_t)(acqm->var_gain_dac[0] & 0xFFu);
        case 0x701Au: return (uint8_t)(acqm->var_gain_dac[1] >> 8);
        case 0x701Bu: return (uint8_t)(acqm->var_gain_dac[1] & 0xFFu);

        default:
            return 0x00u;
    }
}

static void acqm_mmio_write(board_acqm_t *acqm, uint16_t addr, uint8_t val) {
    if (addr >= 0x6800u && addr <= 0x6807u) {
        int head = (addr >= 0x6804u) ? 1 : 0;
        nmc9346_write_pin(&acqm->eeprom[head], (uint8_t)(addr & 3u), val);
        return;
    }

    if (addr >= 0x7400u && addr <= 0x741Fu) {
        uint8_t off = (uint8_t)(addr - 0x7400u);
        acqm->dac_regs[off] = val;
        /* Latch 14-bit Signal Offset & Comparator Ref DACs on +2 trigger write */
        if (off == 0x0Fu) {
            acqm->sig_offs_dac[0] = (uint16_t)(((uint16_t)acqm->dac_regs[0x0Du] << 8) | acqm->dac_regs[0x0Eu]) & 0x3FFFu;
        } else if (off == 0x13u) {
            acqm->sig_offs_dac[1] = (uint16_t)(((uint16_t)acqm->dac_regs[0x11u] << 8) | acqm->dac_regs[0x12u]) & 0x3FFFu;
        } else if (off == 0x17u) {
            acqm->comp_ref_dac[0] = (uint16_t)(((uint16_t)acqm->dac_regs[0x15u] << 8) | acqm->dac_regs[0x16u]) & 0x3FFFu;
        } else if (off == 0x1Bu) {
            acqm->comp_ref_dac[1] = (uint16_t)(((uint16_t)acqm->dac_regs[0x19u] << 8) | acqm->dac_regs[0x1Au]) & 0x3FFFu;
        }
        return;
    }

    if (addr >= 0x7010u && addr <= 0x7017u) {
        int idx = (int)((addr - 0x7010u) >> 1);
        if ((addr & 1u) == 0u) {
            acqm->head_ctrl3_dac[idx] = (uint16_t)((acqm->head_ctrl3_dac[idx] & 0x00FFu) | ((uint16_t)val << 8));
        } else {
            acqm->head_ctrl3_dac[idx] = (uint16_t)((acqm->head_ctrl3_dac[idx] & 0xFF00u) | val);
        }
        return;
    }

    switch (addr) {
        case 0x6000u:
            /* Xilinx XC2018 FPGA serial bitstream data */
            if (acqm->sys_ctrl_bank & 0x04u) {
                acqm->fpga_bits_loaded++;
            }
            break;
        case 0x6004u: acqm->meas_trans_cnt = val; break;
        case 0x6008u: acqm->acq_ctrl = val; break;
        case 0x600Cu: acqm->wfm_addr_a = (uint16_t)((acqm->wfm_addr_a & 0x00FFu) | ((uint16_t)val << 8)); break;
        case 0x600Du: acqm->wfm_addr_a = (uint16_t)((acqm->wfm_addr_a & 0xFF00u) | val); break;
        case 0x600Eu: acqm->wfm_addr_b = (uint16_t)((acqm->wfm_addr_b & 0x00FFu) | ((uint16_t)val << 8)); break;
        case 0x600Fu: acqm->wfm_addr_b = (uint16_t)((acqm->wfm_addr_b & 0xFF00u) | val); break;

        case 0x6810u:
            if (val != acqm->diag_led) {
                if (acqm->led_history_len < 64u) {
                    acqm->led_history[acqm->led_history_len++] = val;
                }
                if (acqm->diag_led == 0xFAu && val == 0xF9u) {
                    acqm->passed_rom_post = true;
                }
                if (acqm->diag_led == 0xF9u && (val == 0xF8u || val == 0xFFu)) {
                    acqm->passed_ram_post = true;
                }
                acqm->diag_led = val;
            }
            break;

        case 0x6820u: acqm->board_ctrl_6820 = val; break;

        case 0x6830u:
            if ((acqm->sys_ctrl_bank & 0x04u) && !(val & 0x04u) && acqm->fpga_bits_loaded > 0u) {
                acqm->fpga_configured = true;
            }
            acqm->sys_ctrl_bank = val;
            acqm_update_irq(acqm);
            break;

        case 0x6C00u:
            /* Clear incoming Executive IRQ */
            acqm->acq_status &= (uint8_t)~0x40u;
            acqm_update_irq(acqm);
            break;

        case 0x6C10u:
            /* Raise interrupt to TBC/Executive (Bank 0 or Bank 1 arbiter) */
            if (acqm->ipc != NULL) {
                int b = acqm->board_idx & 1;
                acqm->ipc->acqm_irq_to_exp[b] = true;
                acqm->ipc->acqm_irqs_to_exp++;
            }
            break;

        case 0x6C20u:
            /* Software acquisition / measurement strobe pulse (internal cal/self-test) */
            acqm_pulse_strobe(acqm, false);
            break;

        case 0x6C30u: acqm->dot_filter_slope = val; break;
        case 0x6C50u: acqm->wfm_ram_idx = 0u; break; /* Reset waveform RAM capture pointer */
        case 0x6C60u: acqm_clear_meas_ch(acqm, 1); break; /* Clear Ch B meas done & counter */
        case 0x6C70u: acqm_clear_meas_ch(acqm, 0); break; /* Clear Ch A meas done & counter */

        case 0x7000u:
            if (val & 1u) {
                acqm->diag_adc_ready = true;
                acqm->diag_adc_val = acqm_read_diag_adc_mux(acqm);
            }
            break;
        case 0x7004u: acqm->input_mux_gain = val; break;
        case 0x7008u: acqm->misc_analog_ctrl = val; break;
        case 0x700Cu: acqm->diag_adc_mux = val; break;
        case 0x7018u: acqm->var_gain_dac[0] = (uint16_t)((acqm->var_gain_dac[0] & 0x00FFu) | ((uint16_t)val << 8)); break;
        case 0x7019u: acqm->var_gain_dac[0] = (uint16_t)((acqm->var_gain_dac[0] & 0xFF00u) | val); break;
        case 0x701Au: acqm->var_gain_dac[1] = (uint16_t)((acqm->var_gain_dac[1] & 0x00FFu) | ((uint16_t)val << 8)); break;
        case 0x701Bu: acqm->var_gain_dac[1] = (uint16_t)((acqm->var_gain_dac[1] & 0xFF00u) | val); break;

        default:
            break;
    }
}

static uint8_t acqm_read8(void *ctx, uint16_t addr) {
    board_acqm_t *acqm = (board_acqm_t *)ctx;
    if (addr < ACQM_RAM_SIZE) {
        return acqm->ram[addr];
    }
    if (addr < 0x8000u) {
        return acqm_mmio_read(acqm, addr);
    }
    uint32_t bank = (acqm->sys_ctrl_bank & 0x80u) ? 0x8000u : 0x0000u;
    return acqm->rom[bank + (uint32_t)(addr - 0x8000u)];
}

static void acqm_write8(void *ctx, uint16_t addr, uint8_t val) {
    board_acqm_t *acqm = (board_acqm_t *)ctx;
    if (addr < ACQM_RAM_SIZE) {
        acqm->ram[addr] = val;
        return;
    }
    if (addr < 0x8000u) {
        acqm_mmio_write(acqm, addr, val);
    }
    /* Writes to 0x8000..0xFFFF (ROM) are ignored */
}

/* --- Public Board API --- */

static void acqm_strobe_trampoline(void *ctx, double norm_t) {
    board_acqm_strobe((board_acqm_t *)ctx, norm_t);
}

void board_acqm_init_bank(board_acqm_t *acqm, ipc_bus_t *ipc, int board_idx) {
    memset(acqm, 0, sizeof(*acqm));
    acqm->ipc = ipc;
    acqm->board_idx = board_idx & 1;
    acqm->noise_rng = 0xA511E9B3u ^ (uint32_t)(acqm->board_idx * 0x517CC1B7u);
    if (ipc != NULL) {
        ipc->acqm_dpram[acqm->board_idx] = acqm->ram;
        ipc->acqm_ctx[acqm->board_idx]   = acqm;
        ipc->acqm_strobe_fn              = acqm_strobe_trampoline;
    }

    acqm->jumpers = 0xFFu;
    acqm->diag_led = 0xFFu;
    acqm->diag_adc_val = 0x80u;
    acqm->diag_adc_ready = true;
    acqm->dac_regs[0] = 0x80u;
    acqm->dac_regs[1] = 0x80u;
    acqm->sig_offs_dac[0] = 0x2000u;
    acqm->sig_offs_dac[1] = 0x2000u;
    acqm->comp_ref_dac[0] = 0x2000u;
    acqm->comp_ref_dac[1] = 0x2000u;
    acqm->var_gain_dac[0] = 0x0155u;
    acqm->var_gain_dac[1] = 0x0155u;

    for (int h = 0; h < 2; h++) {
        acqm->head_model[h] = HEAD_NONE;
        for (int i = 0; i < ACQM_EEPROM_LEN; i++) {
            acqm->eeprom[h].words[i] = 0xFFFFu;
        }
        nmc9346_reset_io(&acqm->eeprom[h]);
    }

    m6809_init(&acqm->cpu);
    acqm->cpu.bus_ctx = acqm;
    acqm->cpu.mem_read8 = acqm_read8;
    acqm->cpu.mem_write8 = acqm_write8;
}

void board_acqm_init(board_acqm_t *acqm, ipc_bus_t *ipc) {
    board_acqm_init_bank(acqm, ipc, 0);
}

int board_acqm_insert_head(board_acqm_t *acqm, int head_idx, head_model_t model, const char *heads_dir) {
    if (!acqm || head_idx < 0 || head_idx > 1) return -1;
    if (model <= HEAD_NONE || model >= HEAD_MODEL_COUNT) {
        acqm->head_model[head_idx] = HEAD_NONE;
        for (int i = 0; i < ACQM_EEPROM_LEN; i++) {
            acqm->eeprom[head_idx].words[i] = 0xFFFFu;
        }
        nmc9346_reset_io(&acqm->eeprom[head_idx]);
        EMU_INFO("ACQM", "Bay M%d ejected (EMPTY)", acqm->board_idx * 2 + head_idx + 1);
        return 0;
    }

    const char *fname = head_model_filename(model);
    if (!fname) return -1;

    char path[600];
    uint8_t raw[ACQM_EEPROM_LEN * 2];
    size_t len = 0;
    const char *dir = (heads_dir && *heads_dir) ? heads_dir : "../raw/heads";
    snprintf(path, sizeof(path), "%s/%s", dir, fname);
    if (emu_load_bin(path, raw, sizeof(raw), &len) != 0 || len != sizeof(raw)) {
        /* Fallback to raw/heads relative to repo root */
        snprintf(path, sizeof(path), "raw/heads/%s", fname);
        if (emu_load_bin(path, raw, sizeof(raw), &len) != 0 || len != sizeof(raw)) {
            EMU_ERR("ACQM", "Failed to load %s EEPROM from '%s'", head_model_name(model), dir);
            return -1;
        }
    }

    /* Raw programmer dumps are little-endian 64 x 16-bit words */
    for (int i = 0; i < ACQM_EEPROM_LEN; i++) {
        acqm->eeprom[head_idx].words[i] = (uint16_t)raw[i * 2] | ((uint16_t)raw[i * 2 + 1] << 8);
    }
    nmc9346_reset_io(&acqm->eeprom[head_idx]);
    acqm->head_model[head_idx] = model;
    EMU_INFO("ACQM", "Bay M%d inserted %s (EEPROM loaded from '%s')",
             acqm->board_idx * 2 + head_idx + 1, head_model_name(model), path);
    return 0;
}

void board_acqm_set_head_button(board_acqm_t *acqm, int head_idx, int subch, bool pressed) {
    if (!acqm || head_idx < 0 || head_idx > 1 || subch < 0 || subch > 1) return;
    /* DIAG_LED_SWITCH_REG (0x6810) bits 7:4 are active-low sampling head pushbuttons:
     *   bit 4 (0x10) = Head 0 Subch 0 (CH 1 / CH 5)
     *   bit 5 (0x20) = Head 0 Subch 1 (CH 2 / CH 6)
     *   bit 6 (0x40) = Head 1 Subch 0 (CH 3 / CH 7)
     *   bit 7 (0x80) = Head 1 Subch 1 (CH 4 / CH 8) */
    uint8_t mask = (uint8_t)(0x10u << (head_idx * 2 + subch));
    if (pressed) {
        acqm->jumpers &= (uint8_t)~mask;
    } else {
        acqm->jumpers |= mask;
    }
}

bool board_acqm_get_head_led(const board_acqm_t *acqm, int head_idx, int subch) {
    if (!acqm || head_idx < 0 || head_idx > 1 || subch < 0 || subch > 1) return false;
    if (acqm->head_model[head_idx] == HEAD_NONE || subch >= head_model_channels(acqm->head_model[head_idx])) {
        return false;
    }
    uint8_t bit = (uint8_t)(1u << (head_idx * 2 + subch));
    return (acqm->board_ctrl_6820 & bit) != 0u;
}

void board_acqm_strobe(board_acqm_t *acqm, double norm_t) {
    if (!acqm) return;
    acqm->acq_sample_t = norm_t;
    acqm_pulse_strobe(acqm, true);
}

int board_acqm_load_rom(board_acqm_t *acqm, const char *rom_path) {
    size_t len = 0;
    if (emu_load_bin(rom_path, acqm->rom, ACQM_ROM_SIZE, &len) != 0) {
        return -1;
    }
    if (len == 32768u) {
        memcpy(acqm->rom + 32768u, acqm->rom, 32768u);
    }
    acqm->rom_loaded = true;
    EMU_INFO("ACQM", "Loaded %zu bytes of ROM from '%s'", len, rom_path);
    return 0;
}

void board_acqm_reset(board_acqm_t *acqm) {
    memset(acqm->ram, 0, sizeof(acqm->ram));
    acqm->sys_ctrl_bank = 0;
    acqm->diag_led = 0xFFu;
    acqm->board_ctrl_6820 = 0;
    acqm->acq_status = 0;
    acqm->acq_ctrl = 0;
    acqm->meas_trans_cnt = 0;
    acqm->wfm_addr_a = 0;
    acqm->wfm_addr_b = 0;
    acqm->dot_filter_slope = 0;
    acqm->input_mux_gain = 0;
    acqm->misc_analog_ctrl = 0;
    acqm->diag_adc_mux = 0;
    acqm->diag_adc_val = 0x80u;
    acqm->diag_adc_ready = true;
    memset(acqm->head_ctrl3_dac, 0, sizeof(acqm->head_ctrl3_dac));
    memset(acqm->dac_regs, 0, sizeof(acqm->dac_regs));
    acqm->dac_regs[0] = 0x80u;
    acqm->dac_regs[1] = 0x80u;
    acqm->sig_offs_dac[0] = 0x2000u;
    acqm->sig_offs_dac[1] = 0x2000u;
    acqm->comp_ref_dac[0] = 0x2000u;
    acqm->comp_ref_dac[1] = 0x2000u;
    acqm->var_gain_dac[0] = 0x0155u;
    acqm->var_gain_dac[1] = 0x0155u;
    acqm->wfm_ram_idx = 0;
    memset(acqm->meas_comp_raw, 0, sizeof(acqm->meas_comp_raw));
    memset(acqm->meas_filter_out, 0, sizeof(acqm->meas_filter_out));
    memset(acqm->meas_filter_streak, 0, sizeof(acqm->meas_filter_streak));
    memset(acqm->meas_filter_init, 0, sizeof(acqm->meas_filter_init));
    memset(acqm->meas_trans_seen, 0, sizeof(acqm->meas_trans_seen));
    acqm->firq_cycle_acc = 0;
    acqm->firq_last_count = 0;
    acqm->fpga_bits_loaded = 0;
    acqm->fpga_configured = false;
    acqm->led_history_len = 0;
    acqm->passed_rom_post = false;
    acqm->passed_ram_post = false;
    acqm->reached_main = false;

    for (int h = 0; h < 2; h++) {
        nmc9346_reset_io(&acqm->eeprom[h]);
    }

    m6809_reset(&acqm->cpu);
}

void board_acqm_trigger_exec_irq(board_acqm_t *acqm) {
    acqm->acq_status |= 0x40u;
    acqm_update_irq(acqm);
}

int board_acqm_step(board_acqm_t *acqm, int max_cycles) {
    int b = acqm->board_idx & 1;
    if (acqm->ipc != NULL && acqm->ipc->exp_irq_to_acqm[b]) {
        acqm->ipc->exp_irq_to_acqm[b] = false;
        acqm->ipc->acqm_irqs_to_acqm++;
        board_acqm_trigger_exec_irq(acqm);
    }

    int cycles = 0;
    while (cycles < max_cycles && !acqm->cpu.halted) {
        int c = m6809_step(&acqm->cpu);
        cycles += c;

        /* Auto-deassert periodic FIRQ pulse once CPU services it */
        if (acqm->cpu.firq_count != acqm->firq_last_count) {
            acqm->firq_last_count = acqm->cpu.firq_count;
            m6809_set_firq(&acqm->cpu, false);
        }

        /* Periodic timer FIRQ (~120 Hz at 2 MHz E-clock) */
        acqm->firq_cycle_acc += (uint32_t)c;
        if (acqm->firq_cycle_acc >= ACQM_FIRQ_PERIOD_CYCLES) {
            acqm->firq_cycle_acc -= ACQM_FIRQ_PERIOD_CYCLES;
            m6809_set_firq(&acqm->cpu, true);
        }

        if ((acqm->sys_ctrl_bank & 0x80u) && acqm->cpu.pc == 0x8B66u) {
            acqm->reached_main = true;
        }
    }
    return cycles;
}
