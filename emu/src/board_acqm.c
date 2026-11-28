#include "board_acqm.h"
#include "emu_common.h"
#include <string.h>

/* ============================================================================
 * Acquisition MPU (ACQM, Board A25) — Motorola MC6809
 * Memory Map:
 *   0x0000..0x5FFF : 24 KiB RAM (Dual-Port + Mailbox + Private SRAM)
 *   0x6000..0x7FFF : MMIO Peripheral Registers
 *   0x8000..0xFFFF : Banked 32 KiB EPROM (Bank 0/1 via 0x6830 bit 7)
 * ============================================================================ */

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
}

static void nmc9346_clock_rising(nmc9346_t *ee) {
    if (!ee->cs) {
        return;
    }

    if (ee->reading) {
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
            /* READ command */
            ee->shift_out = ee->words[addr];
            ee->bits_out = 16;
            ee->reading = true;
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

/* --- MMIO & Memory Bus --- */

static uint8_t acqm_mmio_read(board_acqm_t *acqm, uint16_t addr) {
    if (addr >= 0x7400u && addr <= 0x741Fu) {
        return acqm->dac_regs[addr - 0x7400u];
    }

    switch (addr) {
        case 0x6000u: return acqm->acq_status;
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
        acqm->dac_regs[addr - 0x7400u] = val;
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
            break;

        case 0x6C00u:
            /* Clear incoming Executive IRQ */
            acqm->acq_status &= (uint8_t)~0x40u;
            m6809_set_irq(&acqm->cpu, false);
            break;

        case 0x6C10u:
            /* Raise interrupt to Executive (80286) */
            if (acqm->ipc != NULL) {
                acqm->ipc->acqm_irq_to_exp = true;
                acqm->ipc->acqm_irqs_to_exp++;
            }
            break;

        case 0x6C30u: acqm->dot_filter_slope = val; break;
        case 0x6C60u: acqm->acq_status &= (uint8_t)~0x10u; break; /* Clear Ch B acq done */
        case 0x6C70u: acqm->acq_status &= (uint8_t)~0x20u; break; /* Clear Ch A acq done */

        case 0x7000u:
            if (val & 1u) {
                acqm->diag_adc_ready = true;
                acqm->diag_adc_val = 0x80u;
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

void board_acqm_init(board_acqm_t *acqm, ipc_bus_t *ipc) {
    memset(acqm, 0, sizeof(*acqm));
    acqm->ipc = ipc;
    if (ipc != NULL) {
        ipc->acqm_dpram = acqm->ram;
    }

    acqm->jumpers = 0xFFu;
    acqm->diag_led = 0xFFu;
    acqm->diag_adc_val = 0x80u;

    for (int h = 0; h < 2; h++) {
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
    acqm->diag_adc_ready = false;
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
    m6809_set_irq(&acqm->cpu, true);
}

int board_acqm_step(board_acqm_t *acqm, int max_cycles) {
    if (acqm->ipc != NULL && acqm->ipc->exp_irq_to_acqm) {
        acqm->ipc->exp_irq_to_acqm = false;
        acqm->ipc->acqm_irqs_to_acqm++;
        board_acqm_trigger_exec_irq(acqm);
    }

    int cycles = 0;
    while (cycles < max_cycles && !acqm->cpu.halted) {
        cycles += m6809_step(&acqm->cpu);
        if ((acqm->sys_ctrl_bank & 0x80u) && acqm->cpu.pc == 0x8B66u) {
            acqm->reached_main = true;
        }
    }
    return cycles;
}
