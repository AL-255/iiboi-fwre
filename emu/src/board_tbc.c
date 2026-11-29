#include "board_tbc.h"
#include "emu_common.h"
#include <string.h>

/* ============================================================================
 * TBC PCS0 (0x30000..0x3007F) Register Helpers
 * ============================================================================ */

static void tbc_record_led(board_tbc_t *tbc, uint16_t val) {
    if (val != tbc->diag_leds) {
        tbc->diag_leds = val;
        if (tbc->led_history_len < 64U) {
            tbc->led_history[tbc->led_history_len++] = val;
        }
    }
}

static inline bool tbc_exec_loopback_mode(const board_tbc_t *tbc) {
    return (tbc->pcs0[0x10U >> 1] & 0x0010U) != 0;
}

/* Clock an 80186 external-clocked timer (idx 0 or 1) by `pulses` ticks. */
static uint32_t tbc_clock_ext_timer(board_tbc_t *tbc, int idx, uint32_t pulses) {
    i186_timer_t *t = &tbc->pcb.timers[idx];
    if (!(t->con & 0x8000U) || !(t->con & 0x0004U) || pulses == 0) {
        return 0;
    }
    uint32_t matches = 0;
    while (pulses > 0 && (t->con & 0x8000U)) {
        uint16_t cmp = ((t->con & 0x0002U) && t->use_cmpb) ? t->cmpb : t->cmpa;
        uint32_t dist = (uint16_t)(cmp - t->cnt);
        if (dist == 0) dist = 65536U;
        if (pulses < dist) {
            t->cnt = (uint16_t)(t->cnt + pulses);
            pulses = 0;
        } else {
            pulses -= dist;
            t->cnt = 0;
            matches++;
            t->con |= 0x0020U; /* MC */
            if (t->con & 0x0002U) { /* ALT */
                t->use_cmpb = !t->use_cmpb;
                if (t->use_cmpb)
                    t->con |= 0x1000U; /* RIU */
                else
                    t->con &= (uint16_t)~0x1000U;
                if (!t->use_cmpb && !(t->con & 0x0001U)) {
                    t->con &= (uint16_t)~0x8000U; /* EN=0 */
                }
            } else if (!(t->con & 0x0001U)) {
                t->con &= (uint16_t)~0x8000U;
            }
            if (t->con & 0x2000U) { /* INT */
                t->irq_pending = true;
                tbc->pcb.insts |= (uint16_t)(1U << idx);
                tbc->pcb.reqst |= (uint16_t)(1U << I186_INT_BIT_TMR);
            }
        }
    }
    return matches;
}

static void tbc_init_nvram_confidence(board_tbc_t *tbc) {
    /* A5 U500/U511 battery-backed CMOS SRAM SmartSockets (Tek 119-2746-00):
     * confidence words at 0x1FFF0..0x1FFF6 persist across power cycles. */
    static const uint16_t k_nvram_magic[4] = { 0x5555U, 0xAAAAU, 0x1234U, 0xBCDEU };
    for (int i = 0; i < 4; i++) {
        uint32_t addr = 0x1FFF0U + (uint32_t)i * 2U;
        tbc->sram[addr]     = (uint8_t)(k_nvram_magic[i] & 0xFFU);
        tbc->sram[addr + 1] = (uint8_t)(k_nvram_magic[i] >> 8);
    }
}

/* Sample A5 U841 analog mux -> U750 10-bit Calibration ADC (0..1023).
 * Channel selected by STROBE_CTRL (0x3001C) bits [6:4]. */
static uint16_t tbc_sample_cal_adc(const board_tbc_t *tbc) {
    uint32_t mux = (tbc->pcs0[0x1CU >> 1] >> 4) & 7U;
    int64_t val = 512;
    switch (mux) {
    case 0U: /* VCO temperature sensor (T = 3342 - 7*adc = 1998 @ adc=192) */
        val = 192;
        break;
    case 1U: /* DADJ: 12-bit Trigger Delay Adjust DAC (0x3002C) */
        val = (227LL * (tbc->pcs0[0x2CU >> 1] & 0x0FFFU) + 46500LL) / 1000LL;
        break;
    case 2U: /* ANSLOP: 8-bit Ramp Slope DAC (0x30018) */
        val = (2660LL * (tbc->pcs0[0x18U >> 1] & 0x00FFU) + 47104LL) / 1000LL;
        break;
    case 3U: /* ANDLY: 12-bit Ramp Position DAC (0x3001E) */
        val = (169LL * (tbc->pcs0[0x1EU >> 1] & 0x0FFFU) + 46489LL) / 1000LL;
        break;
    case 4U: /* TRIG_LVL: 8-bit Trigger Level DAC (0x30020) */
        val = (494000LL - 1220LL * (tbc->pcs0[0x20U >> 1] & 0x00FFU)) / 1000LL;
        break;
    case 5U: { /* MVCO: VCO Coarse DAC (0x30026) + Temp-Comp DAC (0x30036) */
        int64_t coarse = (int64_t)(tbc->pcs0[0x26U >> 1] & 0x00FFU);
        int64_t tcomp  = (int64_t)(tbc->pcs0[0x36U >> 1] & 0x00FFU);
        const int64_t temp = 1998; /* 3342 - 7 * 192 */
        val = (479200000LL - coarse * (2396000LL - 942LL * temp) - tcomp * 1470000LL) / 1000000LL;
        break;
    }
    case 6U: /* VCO_FINE: 12-bit VCO Fine DAC (0x30024) */
        val = (977400LL - 227LL * (tbc->pcs0[0x24U >> 1] & 0x0FFFU)) / 1000LL;
        break;
    default:
        val = 512;
        break;
    }
    if (val < 0) val = 0;
    if (val > 1023) val = 1023;
    return (uint16_t)val;
}

static uint16_t tbc_pcs0_read16(board_tbc_t *tbc, uint32_t off) {
    uint32_t idx = (off >> 1) & 63U;
    switch (off & 0x7EU) {
    case 0x10U: {
        /* exec_ctrl_sts:
         *   bits [7:0]  = control register readback
         *   bit 9  (0x0200) = RX_DRQ (DMA0 request)
         *   bit 10 (0x0400) = EXEC_TX_READY
         *   bit 11 (0x0800) = TX_DRQ (DMA1 request)
         *   bit 12 (0x1000) = ADC_BUSY (0 = ready) */
        uint16_t v = (uint16_t)(tbc->pcs0[idx] & 0x00FFU);
        bool tx_ready = (tbc->ipc == NULL) ||
                        (ipc_fifo_count(&tbc->ipc->tbc_to_exp) < IPC_FIFO_CAP);
        if (tx_ready) v |= 0x0400U;
        if (tbc_exec_loopback_mode(tbc)) {
            if (tbc->exec_drq0) v |= 0x0200U;
            if (tbc->exec_drq1) v |= 0x0800U;
        } else {
            if (tbc->ipc && ipc_fifo_count(&tbc->ipc->exp_to_tbc) > 0) {
                v |= 0x0200U;
            }
            if (tbc->exec_drq1) v |= 0x0800U;
        }
        return v;
    }
    case 0x16U:
        /* In loopback mode: latches/selects 13-bit address loopback and asserts DRQ0 */
        if (tbc_exec_loopback_mode(tbc)) {
            tbc->exec_loop_sel_addr = true;
            tbc->exec_drq0 = true;
            i186_pcb_set_drq(&tbc->pcb, 0, true);
        }
        return tbc->pcs0[idx];
    case 0x18U:
        /* In loopback mode: selects 16-bit data loopback and asserts DRQ0 + DRQ1 */
        if (tbc_exec_loopback_mode(tbc)) {
            tbc->exec_loop_sel_addr = false;
            tbc->exec_drq0 = true;
            tbc->exec_drq1 = true;
            i186_pcb_set_drq(&tbc->pcb, 0, true);
            i186_pcb_set_drq(&tbc->pcb, 1, true);
        }
        return tbc->pcs0[idx];
    case 0x1AU:
        /* Read clears external INT3 (GPSIG) latch */
        tbc->int3_latched = false;
        return tbc->pcs0[idx];
    case 0x1EU:
        /* corct_data / DMA1 ack (clears DRQ1) */
        tbc->exec_drq1 = false;
        if (tbc_exec_loopback_mode(tbc)) {
            i186_pcb_set_drq(&tbc->pcb, 1, false);
        }
        return tbc->corct_table[tbc->pcs0[0x18U >> 1] & 0xFFU];
    case 0x24U:
        /* Readback of 8-bit hardware prescaler feeding Timer 0 (VCO freq measurement) */
        return (uint16_t)tbc->tmr0_prescale;
    case 0x26U:
        /* Readback of 8-bit hardware prescaler feeding Timer 1 (Strobe period measurement) */
        return (uint16_t)tbc->tmr1_prescale;
    case 0x2CU: {
        /* U750 10-bit Calibration ADC two-read protocol:
         *   1st read: bits [7:0] = adc[9:2]
         *   2nd read: bits [7:6] = adc[1:0] */
        uint16_t v;
        if (tbc->cal_adc_phase == 0U) {
            v = (uint16_t)((tbc->cal_adc_val >> 2) & 0x00FFU);
            tbc->cal_adc_phase = 1U;
        } else {
            v = (uint16_t)((tbc->cal_adc_val & 0x0003U) << 6);
            tbc->cal_adc_phase = 0U;
        }
        return v;
    }
    case 0x2EU:
        /* Reading 0x3002E triggers a U750 10-bit Calibration ADC conversion */
        tbc->cal_adc_val   = tbc_sample_cal_adc(tbc);
        tbc->cal_adc_phase = 0U;
        return tbc->pcs0[idx];
    case 0x40U: {
        /* Slow PDG 48-bit strobe delay counter serial shift-out (MSB first) */
        uint16_t bit = (uint16_t)((tbc->pdg_cnt40 >> 47) & 1ULL);
        tbc->pdg_cnt40 = (tbc->pdg_cnt40 << 1) & 0xFFFFFFFFFFFFULL;
        return bit;
    }
    case 0x42U: {
        /* Slow PDG 24-bit coarse counter serial shift-out (MSB first) */
        uint16_t bit = (uint16_t)((tbc->pdg_cnt42 >> 23) & 1U);
        tbc->pdg_cnt42 = (tbc->pdg_cnt42 << 1) & 0xFFFFFFU;
        return bit;
    }
    case 0x44U: {
        /* Slow PDG 24-bit holdoff counter serial shift-out (MSB first) */
        uint16_t bit = (uint16_t)((tbc->pdg_cnt44 >> 23) & 1U);
        tbc->pdg_cnt44 = (tbc->pdg_cnt44 << 1) & 0xFFFFFFU;
        return bit;
    }
    case 0x48U: {
        /* Slow PDG shadow register serial shift-out (sel = STROBE_CTRL[9:8]) */
        uint32_t sel = (tbc->pcs0[0x1CU >> 1] >> 8) & 3U;
        uint16_t bit;
        if (sel == 2U) {
            bit = (uint16_t)((tbc->pdg_shadow[2] >> 23) & 1ULL);
            tbc->pdg_shadow[2] = (tbc->pdg_shadow[2] << 1) & 0xFFFFFFULL;
        } else {
            bit = (uint16_t)((tbc->pdg_shadow[sel] >> 47) & 1ULL);
            tbc->pdg_shadow[sel] = (tbc->pdg_shadow[sel] << 1) & 0xFFFFFFFFFFFFULL;
        }
        return bit;
    }
    case 0x4AU: {
        /* PIPELINE_RD_STS:
         *   bits [4:1] = 4x8-bit serial shift-out (MSB first)
         *   bit 5 (0x20) = active-low TC for 0x42 counter (1 while != 0xFFFFFF)
         *   bit 6 (0x40) = active-low TC for 0x44 counter (1 while != 0xFFFFFF) */
        uint16_t v = 0;
        for (int i = 0; i < 4; i++) {
            if (tbc->pipe_out[i] & 0x80U) {
                v |= (uint16_t)(1U << (i + 1));
            }
            if ((tbc->pcs0[0x1CU >> 1] & 0x000BU) == 0x0003U) {
                tbc->pipe_out[i] <<= 1;
            }
        }
        if (tbc->pdg_cnt42 != 0xFFFFFFU) v |= 0x0020U;
        if (tbc->pdg_cnt44 != 0xFFFFFFU) v |= 0x0040U;
        return v;
    }
    default:
        return tbc->pcs0[idx];
    }
}

static void tbc_pcs0_write16(board_tbc_t *tbc, uint32_t off, uint16_t val) {
    uint32_t idx = (off >> 1) & 63U;
    tbc->pcs0[idx] = val;

    switch (off & 0x7EU) {
    case 0x10U:
        /* exec_ctrl_sts: bits 5 (0x20) / 6 (0x40) reset loopback FIFO/DRQ latches;
         * in live mode (bit 4 == 0), low nibble 0x0F arms one-shot TX commit. */
        if ((val & 0x0060U) != 0) {
            tbc->exec_drq0 = false;
            tbc->exec_drq1 = false;
            tbc->exec_loop_sel_addr = false;
            if (val & 0x0010U) {
                i186_pcb_set_drq(&tbc->pcb, 0, false);
                i186_pcb_set_drq(&tbc->pcb, 1, false);
            }
        }
        tbc->exec_tx_commit_armed = ((val & 0x0010U) == 0) && ((val & 0x000FU) == 0x000FU);
        break;
    case 0x18U: {
        /* CORCT_ADDR / Slope LUT data write */
        uint32_t lut_addr = (uint32_t)((tbc->pdg_cnt40 >> 10) & 0xFFULL);
        tbc->slope_table[lut_addr] = (uint8_t)(val & 0xFFU);
        break;
    }
    case 0x1AU:
        /* diag_leds */
        tbc_record_led(tbc, val);
        break;
    case 0x1CU:
        /* STROBE_CTRL: arming gated strobe mode (0x0403) resets Acq sample counter */
        if (val == 0x0403U) {
            tbc->acq_strobe_idx = 0;
        }
        break;
    case 0x1EU: {
        /* corct_data: write 12-bit Position LUT entry at current Slow PDG LUT address */
        uint32_t lut_addr = (uint32_t)((tbc->pdg_cnt40 >> 10) & 0xFFULL);
        tbc->corct_table[lut_addr] = (uint16_t)(val & 0x0FFFU);
        break;
    }
    case 0x28U:
        /* HOLDOFF_LO_STS: loads 48-bit active delay counter from Initial Dot Delay shadow */
        tbc->pdg_cnt40 = tbc->pdg_shadow[1] & 0xFFFFFFFFFFFFULL;
        break;
    case 0x2EU: {
        /* DELAY_REG_2E: parallel load into selected Slow PDG shadow register */
        uint32_t sel = (tbc->pcs0[0x1CU >> 1] >> 8) & 3U;
        tbc->pdg_shadow[sel] = (uint64_t)val;
        break;
    }
    case 0x40U: {
        uint16_t ctrl = tbc->pcs0[0x1CU >> 1];
        if ((ctrl & 0x0003U) == 0x0001U) {
            /* Serial shift-in into 48-bit Slow PDG counter */
            tbc->pdg_cnt40 = ((tbc->pdg_cnt40 << 1) | (uint64_t)(val & 1U)) & 0xFFFFFFFFFFFFULL;
        } else if ((ctrl & 0x000BU) == 0x000BU) {
            /* Latch 4x8-bit serial pipeline shift-in into readback latch */
            memcpy(tbc->pipe_latch, tbc->pipe_in, 4);
        } else if ((ctrl & 0x0007U) == 0x0007U) {
            /* Add Dot Delay shadow (48-bit adder) & advance LUT address */
            tbc->pdg_cnt40 = (tbc->pdg_cnt40 + tbc->pdg_shadow[0]) & 0xFFFFFFFFFFFFULL;
        } else if ((ctrl & 0x0003U) == 0x0003U) {
            /* Latch Slope & Position LUT outputs into pipeline readback latch */
            uint32_t lut_addr = (uint32_t)((tbc->pdg_cnt40 >> 10) & 0xFFULL);
            uint16_t pos = tbc->corct_table[lut_addr] & 0x0FFFU;
            tbc->pipe_latch[1] = tbc->slope_table[lut_addr];
            tbc->pipe_latch[2] = (uint8_t)(pos & 0xFFU);
            tbc->pipe_latch[3] = (uint8_t)((pos >> 8) & 0x0FU);
        }
        if ((ctrl & 0x0003U) == 0x0003U) {
            tbc_clock_ext_timer(tbc, 0, 1);
        }
        if (ctrl == 0x0403U) {
            /* Mainframe Acq 1/2 gated strobe sample acquisition:
             * 1st strobe arms, strobes 1..4 acquire midscale 0x8080 into word offsets 0x02..0x08 */
            if (tbc->acq_strobe_idx >= 1U && tbc->acq_strobe_idx <= 4U) {
                uint32_t woff = tbc->acq_strobe_idx * 2U;
                for (int b = 0; b < 2; b++) {
                    uint8_t *dpram = (tbc->ipc && tbc->ipc->acqm_dpram[b])
                                   ? tbc->ipc->acqm_dpram[b]
                                   : (b == 1 ? &tbc->ram20[0x4000U] : NULL);
                    if (dpram && dpram[woff] == 0xA5U && dpram[woff + 1U] == 0x5AU) {
                        dpram[woff]      = 0x80U;
                        dpram[woff + 1U] = 0x80U;
                    }
                }
            }
            tbc->acq_strobe_idx++;
        }
        break;
    }
    case 0x42U: {
        uint16_t ctrl = tbc->pcs0[0x1CU >> 1];
        if ((ctrl & 0x0003U) == 0x0001U) {
            tbc->pdg_cnt42 = ((tbc->pdg_cnt42 << 1) | (uint32_t)(val & 1U)) & 0xFFFFFFU;
        } else if ((ctrl & 0x0007U) == 0x0007U) {
            tbc->pdg_cnt42 = (tbc->pdg_cnt42 + 1U) & 0xFFFFFFU;
        }
        break;
    }
    case 0x44U: {
        uint16_t ctrl = tbc->pcs0[0x1CU >> 1];
        if ((ctrl & 0x0003U) == 0x0001U) {
            tbc->pdg_cnt44 = ((tbc->pdg_cnt44 << 1) | (uint32_t)(val & 1U)) & 0xFFFFFFU;
        } else if ((ctrl & 0x0007U) == 0x0007U) {
            tbc->pdg_cnt44 = (tbc->pdg_cnt44 + 1U) & 0xFFFFFFU;
        }
        break;
    }
    case 0x46U:
        /* HOLDOFF_RESET: load active Slow PDG counters from shadow registers */
        tbc->pdg_cnt40 = tbc->pdg_shadow[1] & 0xFFFFFFFFFFFFULL;
        tbc->pdg_cnt42 = (uint32_t)((tbc->pdg_shadow[1] >> 24) & 0xFFFFFFULL);
        tbc->pdg_cnt44 = (uint32_t)(tbc->pdg_shadow[2] & 0xFFFFFFULL);
        break;
    case 0x48U: {
        /* Slow PDG shadow register serial shift-in */
        uint32_t sel = (tbc->pcs0[0x1CU >> 1] >> 8) & 3U;
        uint64_t mask = (sel == 2U) ? 0xFFFFFFULL : 0xFFFFFFFFFFFFULL;
        tbc->pdg_shadow[sel] = ((tbc->pdg_shadow[sel] << 1) | (uint64_t)(val & 1U)) & mask;
        break;
    }
    case 0x4AU: {
        uint16_t ctrl = tbc->pcs0[0x1CU >> 1];
        if ((ctrl & 0x000BU) == 0x000BU) {
            /* Parallel load readback shift registers from pipe_latch */
            memcpy(tbc->pipe_out, tbc->pipe_latch, 4);
        } else if ((ctrl & 0x0003U) == 0x0002U) {
            /* 4-channel serial shift-in (bits 1..4) */
            for (int i = 0; i < 4; i++) {
                tbc->pipe_in[i] = (uint8_t)((tbc->pipe_in[i] << 1) | ((val >> (i + 1)) & 1U));
            }
        }
        break;
    }
    default:
        break;
    }
}

/* ============================================================================
 * TBC PCS4/PCS5 (0x30200..0x302FF) MCU Shared-Memory Arbiter Helpers
 *   Bank 0 (Main Acq / ACQM @ 0x20000): 0x30200 (ctrl/IRQ), 0x30202 (active-low status)
 *   Bank 1 (0x24000):                   0x30204 (ctrl/IRQ), 0x30206 (active-low status)
 *   Banks 2..33 (MCU A..D @ 0x40000+):  0x30240..0x302BC (stride 4)
 * ============================================================================ */

static uint16_t tbc_arb_read16(board_tbc_t *tbc, uint32_t off) {
    uint32_t idx = (off >> 1) & 127U;
    if ((off & 0xFEU) == 0x00U) {
        /* Read of Bank 0 arbiter clears ACQM->TBC pending IRQ bit 0 (active-low -> 1) */
        tbc->arb_regs[1] |= 0x0001U;
        if (tbc->cpu.sregs[X86_SEG_CS] != 0xE1A1U &&
            (tbc->arb_regs[1] & 0x0002U) == 0 &&
            (tbc->pcb.imask & (1U << I186_INT_BIT_INT2)) == 0) {
            i186_pcb_raise_ext_int(&tbc->pcb, 2);
        }
    } else if ((off & 0xFEU) == 0x04U) {
        /* Read of Bank 1 arbiter clears Acq 2->TBC pending IRQ bit 1 (active-low -> 1) */
        tbc->arb_regs[1] |= 0x0002U;
        tbc->arb_regs[3] |= 0x0002U;
        if (tbc->cpu.sregs[X86_SEG_CS] != 0xE1A1U &&
            (tbc->arb_regs[1] & 0x0001U) == 0 &&
            (tbc->pcb.imask & (1U << I186_INT_BIT_INT2)) == 0) {
            i186_pcb_raise_ext_int(&tbc->pcb, 2);
        }
    }
    return tbc->arb_regs[idx];
}

static void tbc_arb_write16(board_tbc_t *tbc, uint32_t off, uint16_t val) {
    uint32_t idx = (off >> 1) & 127U;
    /* Odd arbiter registers (0x30202, 0x30206, ...) are read-only active-low MCU->TBC IRQ status */
    if ((idx & 1U) != 0) {
        return;
    }
    tbc->arb_regs[idx] = val;
    if ((off & 0xFEU) == 0x00U && tbc->ipc != NULL) {
        /* Write to Bank 0 arbiter raises IRQ to Main Acq 1 (ACQM 6809) */
        tbc->ipc->exp_irq_to_acqm[0] = true;
    } else if ((off & 0xFEU) == 0x04U) {
        if (tbc->ipc != NULL && tbc->ipc->acqm_dpram[1] != NULL) {
            /* Write to Bank 1 arbiter raises IRQ to Main Acq 2 (ACQM2 6809) */
            tbc->ipc->exp_irq_to_acqm[1] = true;
        } else {
            /* Standalone TBC fallback (no ACQM2 attached): respond to T3122 diagnostic */
            uint8_t *b1 = &tbc->ram20[0x4000U];
            uint16_t flag = (uint16_t)(b1[0x2B9EU] | ((uint16_t)b1[0x2B9FU] << 8));
            if (b1[0x2BA4U] == 0x27U && flag == 0x5A5AU) {
                b1[0x2BC8U] = 0x06U;
                b1[0x2BC9U] = 0x00U;
                for (uint32_t i = 0; i < 15U; i++) {
                    uint32_t src = 0x2BAAU + i * 2U;
                    uint32_t dst = 0x2BCAU + i * 2U;
                    b1[dst]      = (uint8_t)~b1[src];
                    b1[dst + 1U] = (uint8_t)~b1[src + 1U];
                }
                b1[0x2B9EU] = 0xA5U;
                b1[0x2B9FU] = 0xA5U;
                b1[0x2BA4U] = 0x00U;
                b1[0x2BA5U] = 0x00U;
                tbc->arb_regs[3] &= (uint16_t)~0x0002U;
                i186_pcb_raise_ext_int(&tbc->pcb, 2);
            } else if (b1[0x2BA4U] != 0x00U) {
                b1[0x2BA4U] = 0x00U;
                b1[0x2BA5U] = 0x00U;
            }
        }
    }
}

/* ============================================================================
 * TBC Memory Bus (20-bit Real Mode + Relocated 80186 PCB @ 0x37F00)
 * ============================================================================ */

static uint8_t tbc_mem_read8(void *ctx, uint32_t addr) {
    board_tbc_t *tbc = (board_tbc_t *)ctx;
    addr &= 0xFFFFFU;

    uint8_t off = 0;
    if (i186_pcb_match_mem(&tbc->pcb, addr, &off)) {
        return i186_pcb_read8(&tbc->pcb, off);
    }

    if (addr < TBC_SRAM_SIZE) {
        return tbc->sram[addr];
    }
    if (addr < 0x30000U) {
        /* Bank 0 (0x20000..0x23FFF, 16 KiB) = Main Acq 1 (ACQM) dual-port RAM
         * Bank 1 (0x24000..0x27FFF, 16 KiB) = Main Acq 2 (ACQM2) dual-port RAM */
        if (addr < 0x24000U && tbc->ipc && tbc->ipc->acqm_dpram[0]) {
            return tbc->ipc->acqm_dpram[0][addr - 0x20000U];
        }
        if (addr >= 0x24000U && addr < 0x28000U && tbc->ipc && tbc->ipc->acqm_dpram[1]) {
            return tbc->ipc->acqm_dpram[1][addr - 0x24000U];
        }
        return tbc->ram20[addr - 0x20000U];
    }
    if (addr >= 0x30000U && addr < 0x30080U) {
        uint16_t w = tbc_pcs0_read16(tbc, addr - 0x30000U);
        return (addr & 1U) ? (uint8_t)(w >> 8) : (uint8_t)(w & 0xFFU);
    }
    if (addr >= 0x30200U && addr < 0x30300U) {
        uint16_t w = tbc_arb_read16(tbc, addr - 0x30200U);
        return (addr & 1U) ? (uint8_t)(w >> 8) : (uint8_t)(w & 0xFFU);
    }
    if (addr >= 0x38000U && addr < 0x40000U) {
        return tbc->mcs_ram[addr - 0x38000U];
    }
    if (addr >= 0x40000U && addr < 0xC0000U) {
        return tbc->mcu_shm[addr - 0x40000U];
    }
    if (addr >= 0xC0000U) {
        return tbc->rom[addr - 0xC0000U];
    }
    return 0xFF;
}

static void tbc_mem_write8(void *ctx, uint32_t addr, uint8_t val) {
    board_tbc_t *tbc = (board_tbc_t *)ctx;
    addr &= 0xFFFFFU;

    uint8_t off = 0;
    if (i186_pcb_match_mem(&tbc->pcb, addr, &off)) {
        i186_pcb_write8(&tbc->pcb, off, val);
        return;
    }

    if (addr < TBC_SRAM_SIZE) {
        tbc->sram[addr] = val;
    } else if (addr < 0x30000U) {
        if (addr < 0x24000U && tbc->ipc && tbc->ipc->acqm_dpram[0]) {
            tbc->ipc->acqm_dpram[0][addr - 0x20000U] = val;
        } else if (addr >= 0x24000U && addr < 0x28000U && tbc->ipc && tbc->ipc->acqm_dpram[1]) {
            tbc->ipc->acqm_dpram[1][addr - 0x24000U] = val;
        } else {
            tbc->ram20[addr - 0x20000U] = val;
        }
    } else if (addr >= 0x30000U && addr < 0x30080U) {
        uint32_t reg_off = addr - 0x30000U;
        uint16_t cur = tbc->pcs0[(reg_off >> 1) & 63U];
        if (addr & 1U) {
            cur = (uint16_t)((cur & 0x00FFU) | ((uint16_t)val << 8));
        } else {
            cur = (uint16_t)((cur & 0xFF00U) | val);
        }
        tbc_pcs0_write16(tbc, reg_off, cur);
    } else if (addr >= 0x30200U && addr < 0x30300U) {
        uint32_t reg_off = addr - 0x30200U;
        uint16_t cur = tbc->arb_regs[(reg_off >> 1) & 127U];
        if (addr & 1U) {
            cur = (uint16_t)((cur & 0x00FFU) | ((uint16_t)val << 8));
        } else {
            cur = (uint16_t)((cur & 0xFF00U) | val);
        }
        tbc_arb_write16(tbc, reg_off, cur);
    } else if (addr >= 0x38000U && addr < 0x40000U) {
        tbc->mcs_ram[addr - 0x38000U] = val;
    } else if (addr >= 0x40000U && addr < 0xC0000U) {
        tbc->mcu_shm[addr - 0x40000U] = val;
    }
}

static uint16_t tbc_mem_read16(void *ctx, uint32_t addr) {
    board_tbc_t *tbc = (board_tbc_t *)ctx;
    addr &= 0xFFFFFU;

    uint8_t off = 0;
    if (i186_pcb_match_mem(&tbc->pcb, addr, &off)) {
        return i186_pcb_read16(&tbc->pcb, off);
    }

    if (addr >= 0x30000U && addr < 0x30080U) {
        return tbc_pcs0_read16(tbc, addr - 0x30000U);
    }
    if (addr >= 0x30200U && addr < 0x30300U) {
        return tbc_arb_read16(tbc, addr - 0x30200U);
    }
    if (addr >= 0x38000U && addr < 0x3C000U) {
        /* Executive Interface (MCS0/MCS1: 0x38000..0x3BFFE) */
        if (tbc_exec_loopback_mode(tbc)) {
            tbc->exec_drq0 = false;
            i186_pcb_set_drq(&tbc->pcb, 0, false);
            return tbc->exec_loop_sel_addr ? tbc->exec_loop_addr : tbc->exec_loop_data;
        }
        if (tbc->ipc && ipc_fifo_count(&tbc->ipc->exp_to_tbc) > 0) {
            uint16_t v = 0;
            ipc_fifo_pop(&tbc->ipc->exp_to_tbc, &v);
            return v;
        }
    }

    uint16_t lo = tbc_mem_read8(ctx, addr);
    uint16_t hi = tbc_mem_read8(ctx, (addr + 1U) & 0xFFFFFU);
    return (uint16_t)(lo | (hi << 8));
}

static void tbc_mem_write16(void *ctx, uint32_t addr, uint16_t val) {
    board_tbc_t *tbc = (board_tbc_t *)ctx;
    addr &= 0xFFFFFU;

    uint8_t off = 0;
    if (i186_pcb_match_mem(&tbc->pcb, addr, &off)) {
        if (off == 0x50U) tbc->tmr0_prescale = 0;
        if (off == 0x58U) {
            tbc->tmr1_prescale = 0;
            tbc->vco_ps_rem = 0;
            tbc->strobe_cyc_acc = 0;
        }
        i186_pcb_write16(&tbc->pcb, off, val);
        return;
    }

    if (addr >= 0x30000U && addr < 0x30080U) {
        tbc_pcs0_write16(tbc, addr - 0x30000U, val);
        return;
    }
    if (addr >= 0x30200U && addr < 0x30300U) {
        tbc_arb_write16(tbc, addr - 0x30200U, val);
        return;
    }
    if (addr >= 0x38000U && addr < 0x3C000U) {
        /* Executive Interface (MCS0/MCS1: 0x38000..0x3BFFE) */
        tbc->mcs_ram[addr - 0x38000U]     = (uint8_t)(val & 0xFFU);
        tbc->mcs_ram[addr - 0x38000U + 1] = (uint8_t)(val >> 8);
        if (tbc_exec_loopback_mode(tbc)) {
            tbc->exec_loop_data = val;
            tbc->exec_loop_addr = (uint16_t)(((addr - 0x38000U) >> 1) & 0x1FFFU);
            return;
        }
        if (tbc->ipc) {
            uint16_t rag_ch = tbc->pcs0[0x10U >> 1] & 0x000FU;
            if (tbc->exec_tx_commit_armed) {
                /* EXEC_CTRL_CMD_TX_COMMIT (0x000F): one-shot commit packet to Executive RAG */
                tbc->exec_tx_commit_armed = false;
                tbc->ipc->tbc_packets_to_exp++;
                tbc->ipc->tbc_irq_to_exp = true;
            } else if (tbc->reached_oper_fw && rag_ch < 0x000EU &&
                       tbc->ipc->exp_wfm_ram && tbc->ipc->exp_wca_regs) {
                /* Direct 16-bit waveform transfer via A15 MMU RAG pointer register rag_ch (0x1800+2*rag_ch) */
                uint32_t rag_blk = (uint32_t)(tbc->ipc->exp_wca_regs[rag_ch] & 0x00FFU);
                uint32_t byte_off = ((rag_blk << 10) + ((addr - 0x38000U) & 0x3FFEU)) & 0x3FFFEU;
                tbc->ipc->exp_wfm_ram[byte_off]      = (uint8_t)(val & 0xFFU);
                tbc->ipc->exp_wfm_ram[byte_off + 1U] = (uint8_t)(val >> 8);
                tbc->ipc->tbc_wfm_samples_to_exp++;
            } else {
                uint16_t word_off = (uint16_t)(((addr - 0x38000U) >> 1) & 0x01FFU);
                ipc_fifo_push(&tbc->ipc->tbc_to_exp, val);
                ipc_fifo_push(&tbc->ipc->tbc_to_exp_addr, word_off);
            }
        }
        return;
    }

    if (addr >= 0x3C000U && addr < 0x40000U) {
        /* Executive Waveform Interface (MCS2/MCS3: 0x3C000..0x3FFFE):
         * Extracts Ch A (high byte, bit 7=1) or Ch B (low byte, bit 7=0) from ACQM 8-bit ADC word,
         * converts unsigned 0x00..0xFF -> signed 16-bit waveform sample ((b^0x80)<<8)|lo,
         * and writes into EXP Waveform RAM via A15 MMU RAG pointer register rag_ch (0..13). */
        tbc->mcs_ram[addr - 0x38000U]     = (uint8_t)(val & 0xFFU);
        tbc->mcs_ram[addr - 0x38000U + 1] = (uint8_t)(val >> 8);
        uint8_t b  = (tbc->pcs0[0x10U >> 1] & 0x0080U)
                   ? (uint8_t)(val >> 8) : (uint8_t)(val & 0xFFU);
        uint8_t lo = (b == 0x00U) ? 0x01U : (b == 0xFFU) ? 0xFFU : 0x00U;
        uint16_t sample16 = (uint16_t)(((uint16_t)(b ^ 0x80U) << 8) | lo);
        if (tbc_exec_loopback_mode(tbc)) {
            tbc->exec_loop_data = sample16;
            tbc->exec_loop_addr = (uint16_t)(((addr - 0x3C000U) >> 1) & 0x1FFFU);
        } else if (tbc->ipc && tbc->ipc->exp_wfm_ram && tbc->ipc->exp_wca_regs) {
            uint16_t rag_ch = tbc->pcs0[0x10U >> 1] & 0x000FU;
            if (rag_ch < 0x000EU) {
                uint32_t rag_blk = (uint32_t)(tbc->ipc->exp_wca_regs[rag_ch] & 0x00FFU);
                uint32_t byte_off = ((rag_blk << 10) + ((addr - 0x3C000U) & 0x3FFEU)) & 0x3FFFEU;
                tbc->ipc->exp_wfm_ram[byte_off]      = (uint8_t)(sample16 & 0xFFU);
                tbc->ipc->exp_wfm_ram[byte_off + 1U] = (uint8_t)(sample16 >> 8);
                tbc->ipc->tbc_wfm_samples_to_exp++;
            }
        }
        return;
    }

    tbc_mem_write8(ctx, addr, (uint8_t)(val & 0xFFU));
    tbc_mem_write8(ctx, (addr + 1U) & 0xFFFFFU, (uint8_t)(val >> 8));
}

/* ============================================================================
 * TBC I/O Space (80186 PCB at reset before RELREG=0x337F relocates to 0x37F00)
 * ============================================================================ */

static uint8_t tbc_io_read8(void *ctx, uint16_t port) {
    board_tbc_t *tbc = (board_tbc_t *)ctx;
    uint8_t off = 0;
    if (i186_pcb_match_io(&tbc->pcb, port, &off)) {
        return i186_pcb_read8(&tbc->pcb, off);
    }
    return 0x00;
}

static void tbc_io_write8(void *ctx, uint16_t port, uint8_t val) {
    board_tbc_t *tbc = (board_tbc_t *)ctx;
    uint8_t off = 0;
    if (i186_pcb_match_io(&tbc->pcb, port, &off)) {
        i186_pcb_write8(&tbc->pcb, off, val);
    }
}

static uint16_t tbc_io_read16(void *ctx, uint16_t port) {
    board_tbc_t *tbc = (board_tbc_t *)ctx;
    uint8_t off = 0;
    if (i186_pcb_match_io(&tbc->pcb, port, &off)) {
        return i186_pcb_read16(&tbc->pcb, off);
    }
    return 0x0000;
}

static void tbc_io_write16(void *ctx, uint16_t port, uint16_t val) {
    board_tbc_t *tbc = (board_tbc_t *)ctx;
    uint8_t off = 0;
    if (i186_pcb_match_io(&tbc->pcb, port, &off)) {
        i186_pcb_write16(&tbc->pcb, off, val);
    }
}

static int tbc_irq_ack(void *ctx) {
    board_tbc_t *tbc = (board_tbc_t *)ctx;
    return i186_pcb_irq_ack(&tbc->pcb);
}

/* ============================================================================
 * Public TBC Board API
 * ============================================================================ */

void board_tbc_init(board_tbc_t *tbc, ipc_bus_t *ipc) {
    memset(tbc, 0, sizeof(*tbc));
    tbc->ipc = ipc;
    for (int i = 1; i < 128; i += 2) {
        tbc->arb_regs[i] = 0xFFFFU;
    }
    tbc_init_nvram_confidence(tbc);

    x86_init(&tbc->cpu, X86_MODEL_80186, false, "TBC");
    tbc->cpu.bus_ctx     = tbc;
    tbc->cpu.mem_read8   = tbc_mem_read8;
    tbc->cpu.mem_write8  = tbc_mem_write8;
    tbc->cpu.mem_read16  = tbc_mem_read16;
    tbc->cpu.mem_write16 = tbc_mem_write16;
    tbc->cpu.io_read8    = tbc_io_read8;
    tbc->cpu.io_write8   = tbc_io_write8;
    tbc->cpu.io_read16   = tbc_io_read16;
    tbc->cpu.io_write16  = tbc_io_write16;
    tbc->cpu.irq_ack     = tbc_irq_ack;

    i186_pcb_init(&tbc->pcb);
    tbc->pcb.bus_ctx     = tbc;
    tbc->pcb.mem_read8   = tbc_mem_read8;
    tbc->pcb.mem_write8  = tbc_mem_write8;
    tbc->pcb.mem_read16  = tbc_mem_read16;
    tbc->pcb.mem_write16 = tbc_mem_write16;
    tbc->pcb.io_read8    = tbc_io_read8;
    tbc->pcb.io_write8   = tbc_io_write8;
    tbc->pcb.io_read16   = tbc_io_read16;
    tbc->pcb.io_write16  = tbc_io_write16;
}

int board_tbc_load_rom(board_tbc_t *tbc, const char *rom_path) {
    size_t len = 0;
    if (emu_load_bin(rom_path, tbc->rom, TBC_ROM_SIZE, &len) != 0) {
        return -1;
    }
    tbc->rom_loaded = true;
    EMU_INFO("TBC", "Loaded ROM: %zu bytes", len);
    return 0;
}

void board_tbc_reset(board_tbc_t *tbc) {
    memset(tbc->sram, 0, sizeof(tbc->sram));
    memset(tbc->ram20, 0, sizeof(tbc->ram20));
    memset(tbc->mcs_ram, 0, sizeof(tbc->mcs_ram));
    memset(tbc->mcu_shm, 0, sizeof(tbc->mcu_shm));
    memset(tbc->pcs0, 0, sizeof(tbc->pcs0));
    memset(tbc->corct_table, 0, sizeof(tbc->corct_table));
    memset(tbc->slope_table, 0, sizeof(tbc->slope_table));
    tbc->pdg_cnt40 = 0;
    tbc->pdg_cnt42 = 0;
    tbc->pdg_cnt44 = 0;
    memset(tbc->pdg_shadow, 0, sizeof(tbc->pdg_shadow));
    memset(tbc->pipe_in, 0, sizeof(tbc->pipe_in));
    memset(tbc->pipe_latch, 0, sizeof(tbc->pipe_latch));
    memset(tbc->pipe_out, 0, sizeof(tbc->pipe_out));
    memset(tbc->arb_regs, 0, sizeof(tbc->arb_regs));
    /* Odd arbiter status words (0x30202, 0x30206, 0x30242, ...) are active-low IRQ pending */
    for (int i = 1; i < 128; i += 2) {
        tbc->arb_regs[i] = 0xFFFFU;
    }
    tbc_init_nvram_confidence(tbc);

    tbc->exec_drq0            = false;
    tbc->exec_drq1            = false;
    tbc->exec_loop_data       = 0;
    tbc->exec_loop_addr       = 0;
    tbc->exec_loop_sel_addr   = false;
    tbc->exec_tx_commit_armed = false;
    tbc->exec_dma_pace        = 0;
    tbc->int3_latched         = false;
    tbc->tmrin1_acc         = 0;
    tbc->tmr0_prescale      = 0;
    tbc->tmr1_prescale      = 0;
    tbc->strobe_cyc_acc     = 0;
    tbc->vco_ps_rem         = 0;
    tbc->cal_adc_val        = 0;
    tbc->cal_adc_phase      = 0;
    tbc->acq_strobe_idx     = 0;

    tbc_init_nvram_confidence(tbc);

    tbc->diag_leds       = 0;
    tbc->led_history_len = 0;

    tbc->pcb_relocated   = false;
    tbc->reached_c_post  = false;
    tbc->reached_oper_fw = false;

    i186_pcb_reset(&tbc->pcb);
    x86_reset(&tbc->cpu);
}

void board_tbc_raise_gpsig_int3(board_tbc_t *tbc) {
    tbc->int3_latched = true;
    i186_pcb_raise_ext_int(&tbc->pcb, 3);
}

int board_tbc_step(board_tbc_t *tbc, int max_cycles) {
    int total = 0;
    while (total < max_cycles) {
        /* Track boot milestones */
        if (tbc->pcb.mem_mapped && tbc->pcb.base_addr == 0x37F00U) {
            tbc->pcb_relocated = true;
        }
        uint16_t cs = tbc->cpu.sregs[X86_SEG_CS];
        if (cs == 0xEEE5U) {
            tbc->reached_c_post = true;
        }
        if (cs == 0xC5C1U || cs == 0xC0F7U) {
            tbc->reached_oper_fw = true;
        }

        /* Deliver Main Acq 1/2 (ACQM/ACQM2) -> TBC shared-memory IRQ (Bank 0/1 -> INT2) */
        if (tbc->ipc) {
            if (tbc->ipc->acqm_irq_to_exp[0]) {
                tbc->ipc->acqm_irq_to_exp[0] = false;
                tbc->arb_regs[1] &= (uint16_t)~0x0001U; /* Active-low Bank 0 IRQ pending */
                i186_pcb_raise_ext_int(&tbc->pcb, 2);   /* INT2 */
            }
            if (tbc->ipc->acqm_irq_to_exp[1]) {
                tbc->ipc->acqm_irq_to_exp[1] = false;
                tbc->arb_regs[1] &= (uint16_t)~0x0002U; /* Active-low Bank 1 IRQ pending in Group 0 (0x30202) */
                tbc->arb_regs[3] &= (uint16_t)~0x0002U;
                i186_pcb_raise_ext_int(&tbc->pcb, 2);   /* INT2 */
            }
        }

        /* Deliver EXP GPSIG strobe (port 0x0000 bit 5) -> TBC INT3 */
        if (tbc->ipc && tbc->ipc->exp_gpsig_to_tbc) {
            tbc->ipc->exp_gpsig_to_tbc = false;
            tbc->int3_latched = true;
            i186_pcb_raise_ext_int(&tbc->pcb, 3);   /* INT3 */
        }

        /* Drive DMA0/DMA1 DRQ: loopback latches in POST mode vs live IPC FIFOs */
        bool rx_drq, tx_drq;
        if (tbc_exec_loopback_mode(tbc)) {
            rx_drq = tbc->exec_drq0;
            tx_drq = tbc->exec_drq1;
        } else {
            rx_drq = (tbc->ipc != NULL) && (ipc_fifo_count(&tbc->ipc->exp_to_tbc) > 0);
            /* Pace TBC->EXP DMA1 (~1 word per 20 cycles, matching real IBCS bus handshake)
             * so CPU's immediate header write to 0x38000 lands before DMA1 TC ISR commits. */
            bool can_tx = (tbc->ipc == NULL) ||
                          (!tbc->ipc->tbc_irq_to_exp && ipc_fifo_count(&tbc->ipc->tbc_to_exp) < IPC_FIFO_CAP);
            if (can_tx && (tbc->pcb.dma[1].con & 0x0002U)) {
                tbc->exec_dma_pace++;
                tx_drq = (tbc->exec_dma_pace >= 8U);
                if (tx_drq) tbc->exec_dma_pace = 0;
            } else {
                tbc->exec_dma_pace = 0;
                tx_drq = false;
            }
        }
        i186_pcb_set_drq(&tbc->pcb, 0, rx_drq);
        i186_pcb_set_drq(&tbc->pcb, 1, tx_drq);

        int cyc = x86_step(&tbc->cpu);
        if (cyc <= 0) cyc = 1;

        i186_pcb_step(&tbc->pcb, cyc);

        /* External Timer 0 / Timer 1 clocking (1 MHz Ref, 200 MHz VCO, Strobe Generator) */
        uint16_t tb_mode = tbc->pcs0[0x22U >> 1];
        uint16_t st_ctrl = tbc->pcs0[0x1CU >> 1];
        if ((tb_mode & 0x0002U) == 0 && (tbc->pcb.timers[1].con & 0x8004U) == 0x8004U) {
            /* Mode 1: Timer 1 clocked by 1 MHz ref (1 pulse / 8 CPU cycles).
             * If Timer 0 is also armed in EXT mode (VCO freq measurement), clock
             * (T0CNT<<8)|tmr0_prescale at 200 MHz (200 ticks per 1 MHz pulse) while T1 gate is open. */
            tbc->tmrin1_acc += (uint32_t)cyc;
            uint32_t pulses = tbc->tmrin1_acc >> 3;
            tbc->tmrin1_acc &= 7U;
            for (uint32_t p = 0; p < pulses; p++) {
                bool gate_open = tbc->pcb.timers[1].use_cmpb && (tbc->pcb.timers[1].con & 0x8000U);
                tbc_clock_ext_timer(tbc, 1, 1);
                if (gate_open && (tbc->pcb.timers[0].con & 0x8004U) == 0x8004U) {
                    int32_t vco_fine = (int32_t)(tbc->pcs0[0x24U >> 1] & 0x0FFFU);
                    uint32_t vco_ticks = (uint32_t)(500 + ((vco_fine - 0x800) * 2) / 2048);
                    uint32_t sum = (uint32_t)tbc->tmr0_prescale + vco_ticks;
                    tbc->tmr0_prescale = (uint8_t)(sum & 0xFFU);
                    if (sum >> 8) {
                        tbc_clock_ext_timer(tbc, 0, sum >> 8);
                    }
                }
            }
        } else if ((st_ctrl & 0xC000U) != 0 &&
                   (tbc->pcb.timers[0].con & 0x8004U) == 0x8004U) {
            /* Mode 2: Strobe Generator / Ref Clocks / Live Waveform Acquisition:
             * Timer 0 counts strobe triggers; while T0 gate (RIU=1) is open:
             *   - If Timer 1 is armed in EXT mode: (T1CNT<<8)|tmr1_prescale counts VCO ticks.
             *   - Otherwise (live waveform acquisition): pulse ACQM/ACQM2 Flash ADCs at dot norm_t! */
            bool ref_clk_mode = ((tb_mode & 0x00C2U) == 0x00C2U);
            bool cal_t1_armed = (tbc->pcb.timers[1].con & 0x8004U) == 0x8004U;
            uint64_t period_ps;
            uint64_t tick_ps;
            if (ref_clk_mode) {
                /* Reference Clocks mode (T2341): 0x2F040 selects 1 MHz (0xFFFE) vs 100 kHz (0xFFEC),
                 * counted against 200 MHz (5000 ps/tick). */
                uint16_t pipe_cfg = (uint16_t)(tbc->ram20[0xF040U] | (tbc->ram20[0xF041U] << 8));
                period_ps = (pipe_cfg == 0xFFFEU) ? 1000000ULL : 10000000ULL;
                tick_ps   = 5000ULL;
            } else if (!cal_t1_armed) {
                /* Live waveform acquisition sweep: strobe at ~200 kHz (5 us = 5,000,000 ps)
                 * so a 512-dot sweep completes in ~2.5 ms (~20k CPU cycles) — crisp real-time CRT updates! */
                period_ps = 5000000ULL;
                tick_ps   = 2000ULL;
            } else {
                /* Strobe Delay mode: Fast/Slow PDG + Holdoff + Trigger Dly Adj + Ramp Pos DAC */
                bool fast_mode = (st_ctrl & 0x8000U) != 0;
                uint32_t init_neg = (uint32_t)((0ULL - (tbc->pdg_shadow[1] >> 16)) & 0xFFFFULL);
                uint32_t arg0_eff = fast_mode ? (init_neg >> 2) : init_neg;
                int64_t p_ps = (int64_t)arg0_eff * 1000LL + (fast_mode ? 51000LL : 109000LL);
                if (tb_mode & 0x0080U) {
                    /* Variable Holdoff DAC (0x30028 high byte, inverted): 0x00 adds +1024 ps vs 0xFF */
                    int64_t ho_hi = (int64_t)((tbc->pcs0[0x28U >> 1] >> 8) & 0xFFU);
                    p_ps += ((255LL - ho_hi) * 1024LL) / 255LL;
                }
                /* Trigger Delay Adjust DAC (0x3002C, centered at 0x800): inverted polarity */
                int64_t dadj = (int64_t)(tbc->pcs0[0x2CU >> 1] & 0x0FFFU);
                p_ps += ((0x800LL - dadj) * 2400LL) / 2048LL;
                /* Fine Ramp Position DAC (0x3001E, 12-bit): 10000 ps full scale (0 at 0xFFF) */
                int64_t andly = (int64_t)(tbc->pcs0[0x1EU >> 1] & 0x0FFFU);
                p_ps += ((andly - 0x0FFFLL) * 10000LL) / 4096LL;
                if (p_ps < 100000LL) p_ps = 100000LL;
                period_ps = (uint64_t)p_ps;
                tick_ps   = 2000ULL;
            }
            /* 8 MHz CPU = 125,000 ps per CPU cycle */
            tbc->strobe_cyc_acc += (uint64_t)cyc * 125000ULL;
            while (tbc->strobe_cyc_acc >= period_ps && (tbc->pcb.timers[0].con & 0x8000U)) {
                tbc->strobe_cyc_acc -= period_ps;
                bool gate_open = tbc->pcb.timers[0].use_cmpb && (tbc->pcb.timers[0].con & 0x8000U);
                if (gate_open && !cal_t1_armed && tbc->ipc && tbc->ipc->acqm_strobe_fn) {
                    uint16_t total_dots = tbc->pcb.timers[0].cmpb ? tbc->pcb.timers[0].cmpb : 512U;
                    double norm_t = (double)tbc->pcb.timers[0].cnt / (double)total_dots;
                    if (tbc->ipc->acqm_ctx[0]) tbc->ipc->acqm_strobe_fn(tbc->ipc->acqm_ctx[0], norm_t);
                    if (tbc->ipc->acqm_ctx[1]) tbc->ipc->acqm_strobe_fn(tbc->ipc->acqm_ctx[1], norm_t);
                }
                tbc_clock_ext_timer(tbc, 0, 1);
                if (gate_open && cal_t1_armed) {
                    tbc->vco_ps_rem += period_ps;
                    uint32_t vco_ticks = (uint32_t)(tbc->vco_ps_rem / tick_ps);
                    tbc->vco_ps_rem %= tick_ps;
                    uint32_t sum = (uint32_t)tbc->tmr1_prescale + vco_ticks;
                    tbc->tmr1_prescale = (uint8_t)(sum & 0xFFU);
                    if (sum >> 8) {
                        tbc_clock_ext_timer(tbc, 1, sum >> 8);
                    }
                }
            }
        } else {
            tbc->tmrin1_acc = 0;
        }

        total += cyc;
    }
    return total;
}
