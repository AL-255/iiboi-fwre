#include "board_exp.h"
#include "emu_common.h"
#include <string.h>

/* ============================================================================
 * Intel 8259A Programmable Interrupt Controller (3x Cascaded)
 *   pic[0] = Master (0x0900/0x0902), Slave1 on IR1, Slave2 on IR3
 *   pic[1] = Slave1 (0x0200/0x0202), vectors 0x28..0x2F
 *   pic[2] = Slave2 (0x0400/0x0402), vectors 0x38..0x3F
 * ============================================================================ */

static void pic_reset(pic8259_t *p, uint8_t default_vec_base) {
    memset(p, 0, sizeof(*p));
    p->imr      = 0xFF;
    p->vec_base = default_vec_base;
}

static int pic_highest_pending(const pic8259_t *p) {
    uint8_t pend = (uint8_t)(p->irr & (uint8_t)~p->imr);
    if (!pend) return -1;
    for (int i = 0; i < 8; i++) {
        uint8_t mask = (uint8_t)(1U << i);
        if (p->isr & mask) {
            /* Higher or equal priority IRQ is currently in service */
            return -1;
        }
        if (pend & mask) {
            return i;
        }
    }
    return -1;
}

static void pic_update_cascade(board_exp_t *exp) {
    if (pic_highest_pending(&exp->pic[1]) >= 0) {
        exp->pic[0].irr |= (uint8_t)(1U << 1);
    } else {
        exp->pic[0].irr &= (uint8_t)~(1U << 1);
    }

    if (pic_highest_pending(&exp->pic[2]) >= 0) {
        exp->pic[0].irr |= (uint8_t)(1U << 3);
    } else {
        exp->pic[0].irr &= (uint8_t)~(1U << 3);
    }
}

static void pic_clear_highest_isr(pic8259_t *p) {
    for (int i = 0; i < 8; i++) {
        uint8_t mask = (uint8_t)(1U << i);
        if (p->isr & mask) {
            p->isr &= (uint8_t)~mask;
            return;
        }
    }
}

static void pic_write_cmd(board_exp_t *exp, int idx, uint8_t val) {
    pic8259_t *p = &exp->pic[idx];
    if (val & 0x10U) {
        /* ICW1 */
        p->icw[0]   = val;
        p->icw_step = 1;
        /* icw_expect bitmask: bit 1 = ICW3 expected (!SNGL), bit 2 = ICW4 expected (IC4) */
        bool sngl = (val & 0x02U) != 0;
        bool ic4  = (val & 0x01U) != 0;
        p->icw_expect = (uint8_t)((sngl ? 0U : 2U) | (ic4 ? 4U : 0U));
        p->imr      = 0x00;
        p->isr      = 0x00;
        p->irr      = 0x00;
        p->read_isr = false;
        p->auto_eoi = false;
    } else if ((val & 0x18U) == 0x00U) {
        /* OCW2: EOI / Rotate commands */
        uint8_t cmd = (uint8_t)((val >> 5) & 0x07U);
        switch (cmd) {
        case 1: /* Non-specific EOI (0x20) */
        case 5: /* Rotate on non-specific EOI */
            pic_clear_highest_isr(p);
            break;
        case 3: /* Specific EOI (0x60..0x67) */
        case 7: /* Rotate on specific EOI */
            p->isr &= (uint8_t)~(1U << (val & 0x07U));
            break;
        default:
            break;
        }
    } else if ((val & 0x18U) == 0x08U) {
        /* OCW3: IRR / ISR read select */
        if (val & 0x02U) {
            p->read_isr = (val & 0x01U) != 0;
        }
    }
    pic_update_cascade(exp);
}

static void pic_write_data(board_exp_t *exp, int idx, uint8_t val) {
    pic8259_t *p = &exp->pic[idx];
    if (p->icw_step != 0) {
        if (p->icw_step == 1) {
            /* ICW2: Vector base */
            p->icw[1]   = val;
            p->vec_base = (uint8_t)(val & 0xF8U);
            if (p->icw_expect & 2U) {
                p->icw_step = 2;
            } else if (p->icw_expect & 4U) {
                p->icw_step = 3;
            } else {
                p->icw_step = 0;
            }
        } else if (p->icw_step == 2) {
            /* ICW3: Cascade config */
            p->icw[2] = val;
            p->icw_step = (p->icw_expect & 4U) ? 3 : 0;
        } else if (p->icw_step == 3) {
            /* ICW4: Mode / Auto-EOI */
            p->icw[3]   = val;
            p->auto_eoi = (val & 0x02U) != 0;
            p->icw_step = 0;
        }
    } else {
        /* OCW1: IMR */
        p->imr = val;
    }
    pic_update_cascade(exp);
}

static uint8_t pic_read_cmd(const board_exp_t *exp, int idx) {
    const pic8259_t *p = &exp->pic[idx];
    return p->read_isr ? p->isr : p->irr;
}

static uint8_t pic_read_data(const board_exp_t *exp, int idx) {
    return exp->pic[idx].imr;
}

static int exp_irq_ack(void *ctx) {
    board_exp_t *exp = (board_exp_t *)ctx;
    pic_update_cascade(exp);

    int m_line = pic_highest_pending(&exp->pic[0]);
    if (m_line < 0) return -1;

    if (m_line == 1) {
        /* Cascaded Slave 1 */
        int s_line = pic_highest_pending(&exp->pic[1]);
        if (s_line < 0) return -1;
        exp->pic[1].irr &= (uint8_t)~(1U << s_line);
        if (!exp->pic[1].auto_eoi) {
            exp->pic[1].isr |= (uint8_t)(1U << s_line);
        }
        exp->pic[0].irr &= (uint8_t)~(1U << 1);
        if (!exp->pic[0].auto_eoi) {
            exp->pic[0].isr |= (uint8_t)(1U << 1);
        }
        pic_update_cascade(exp);
        return (int)(exp->pic[1].vec_base | (uint8_t)s_line);
    }

    if (m_line == 3) {
        /* Cascaded Slave 2 */
        int s_line = pic_highest_pending(&exp->pic[2]);
        if (s_line < 0) return -1;
        exp->pic[2].irr &= (uint8_t)~(1U << s_line);
        if (!exp->pic[2].auto_eoi) {
            exp->pic[2].isr |= (uint8_t)(1U << s_line);
        }
        exp->pic[0].irr &= (uint8_t)~(1U << 3);
        if (!exp->pic[0].auto_eoi) {
            exp->pic[0].isr |= (uint8_t)(1U << 3);
        }
        pic_update_cascade(exp);
        return (int)(exp->pic[2].vec_base | (uint8_t)s_line);
    }

    /* Master direct IRQ */
    exp->pic[0].irr &= (uint8_t)~(1U << m_line);
    if (!exp->pic[0].auto_eoi) {
        exp->pic[0].isr |= (uint8_t)(1U << m_line);
    }
    return (int)(exp->pic[0].vec_base | (uint8_t)m_line);
}

void board_exp_raise_irq(board_exp_t *exp, int pic_idx, int irq_line) {
    if (pic_idx < 0 || pic_idx > 2 || irq_line < 0 || irq_line > 7) return;
    exp->pic[pic_idx].irr |= (uint8_t)(1U << irq_line);
    pic_update_cascade(exp);
}

/* ============================================================================
 * Intel 8253/8254 PIT (0x3100..0x3106, 2 MHz clock = CPU cycles / 4)
 * ============================================================================ */

static void pit_write_ctrl(board_exp_t *exp, uint8_t val) {
    pit8253_t *pit = &exp->pit;
    int sc = (val >> 6) & 0x03;
    if (sc == 3) {
        /* Intel 8254 Read-Back Command: bit 5 = 0 latches count for selected channels (bits 1..3) */
        if ((val & 0x20U) == 0) {
            for (int ch = 0; ch < 3; ch++) {
                if (val & (1U << (ch + 1))) {
                    pit_ch_t *c = &pit->ch[ch];
                    if (!c->latched) {
                        c->latch    = c->count;
                        c->latched  = true;
                        c->rw_hi_rd = false;
                    }
                }
            }
        }
        return;
    }
    pit_ch_t *c = &pit->ch[sc];
    uint8_t rw = (uint8_t)((val >> 4) & 0x03U);
    if (rw == 0) {
        /* Counter latch command */
        if (!c->latched) {
            c->latch    = c->count;
            c->latched  = true;
            c->rw_hi_rd = false;
        }
    } else {
        c->rw_mode  = rw;
        c->mode     = (uint8_t)((val >> 1) & 0x07U);
        c->latched  = false;
        c->rw_hi_rd = false;
        c->rw_hi_wr = false;
        c->enabled  = false; /* Halts until new count is loaded (8254 spec) */
        /* Mode 0 drives OUT low immediately, clearing pending PIC IRR */
        if (sc == 1) exp->pic[2].irr &= (uint8_t)~(1U << 0);
        if (sc == 2) exp->pic[2].irr &= (uint8_t)~(1U << 1);
        pic_update_cascade(exp);
    }
}

static void pit_write_ch(pit8253_t *pit, int ch, uint8_t val) {
    pit_ch_t *c = &pit->ch[ch];
    switch (c->rw_mode) {
    case 1: /* LSB only */
        c->reload  = (uint16_t)((c->reload & 0xFF00U) | val);
        c->count   = c->reload;
        c->enabled = true;
        break;
    case 2: /* MSB only */
        c->reload  = (uint16_t)((c->reload & 0x00FFU) | ((uint16_t)val << 8));
        c->count   = c->reload;
        c->enabled = true;
        break;
    case 3: /* LSB then MSB */
    default:
        if (!c->rw_hi_wr) {
            c->reload   = (uint16_t)((c->reload & 0xFF00U) | val);
            c->rw_hi_wr = true;
        } else {
            c->reload   = (uint16_t)((c->reload & 0x00FFU) | ((uint16_t)val << 8));
            c->rw_hi_wr = false;
            c->count    = c->reload;
            c->enabled  = true;
        }
        break;
    }
}

static uint8_t pit_read_ch(pit8253_t *pit, int ch) {
    pit_ch_t *c = &pit->ch[ch];
    uint16_t v = c->latched ? c->latch : c->count;
    switch (c->rw_mode) {
    case 1:
        c->latched = false;
        return (uint8_t)(v & 0xFFU);
    case 2:
        c->latched = false;
        return (uint8_t)(v >> 8);
    case 3:
    default:
        if (!c->rw_hi_rd) {
            c->rw_hi_rd = true;
            return (uint8_t)(v & 0xFFU);
        } else {
            c->rw_hi_rd = false;
            c->latched  = false;
            return (uint8_t)(v >> 8);
        }
    }
}

static void pit_clock_ch2_pulses(board_exp_t *exp, uint32_t pulses) {
    pit_ch_t *c = &exp->pit.ch[2];
    if (!c->enabled || pulses == 0) return;
    uint32_t period = (c->reload == 0) ? 65536U : (uint32_t)c->reload;
    uint32_t cur    = (c->count == 0)  ? 65536U : (uint32_t)c->count;
    if (pulses >= cur) {
        board_exp_raise_irq(exp, 2, 1); /* Slave2 IR1 -> vector 0x39 */
        if (c->mode == 0) {
            c->enabled = false;
            c->count   = 0;
        } else {
            uint32_t rem = (pulses - cur) % period;
            uint32_t next = (rem == 0) ? period : (period - rem);
            c->count = (uint16_t)(next & 0xFFFFU);
        }
    } else {
        c->count = (uint16_t)((cur - pulses) & 0xFFFFU);
    }
}

static void pit_step(board_exp_t *exp, int cpu_cycles) {
    bool ch0_wrapped = false;
    for (int i = 0; i < 3; i++) {
        pit_ch_t *c = &exp->pit.ch[i];
        if (!c->enabled) continue;
        uint32_t ticks = 0;
        if (i == 1 && (exp->diag_ctrl_3200 & 0x20U) != 0) {
            /* U352B bit 5 (0x3200 & 0x20): cascade PIT CH1 from PIT CH0 output (50 Hz knob poll) */
            ticks = ch0_wrapped ? 1U : 0U;
        } else if (i == 2 && (exp->diag_ctrl_3200 & 0xC0U) != 0) {
            /* CH2 gated to DIAGNSIG/wait-state pulses (0x8004) or DRAM refresh RAS (0x3200 bit7 & 0x8020 bit1) */
            if ((exp->diag_ctrl_3200 & 0x80U) != 0 && (exp->sys_ctrl_8020 & 0x02U) != 0) {
                c->tick_acc += (uint32_t)cpu_cycles * 1000U;
                ticks = c->tick_acc / 59130U;
                c->tick_acc %= 59130U;
            } else {
                continue;
            }
        } else {
            /* CH0 = 2 MHz, CH1 & CH2 = 6 MHz (when un-cascaded / un-gated); calibrated to 8 MHz 80286 */
            uint32_t mult = (i == 0) ? 1000U : 3000U;
            c->tick_acc += (uint32_t)cpu_cycles * mult;
            ticks = c->tick_acc / 3490U;
            c->tick_acc %= 3490U;
        }
        if (ticks == 0) continue;

        uint32_t period = (c->reload == 0) ? 65536U : (uint32_t)c->reload;
        uint32_t cur    = (c->count == 0)  ? 65536U : (uint32_t)c->count;

        if (ticks >= cur) {
            /* Counter wrapped */
            if (i == 0) {
                ch0_wrapped = true;
                exp->pit_tick_count++;
                board_exp_raise_irq(exp, 0, 2); /* Master IR2 -> vector 0x22 */
            } else if (i == 1) {
                board_exp_raise_irq(exp, 2, 0); /* Slave2 IR0 -> vector 0x38 */
            } else if (i == 2) {
                board_exp_raise_irq(exp, 2, 1); /* Slave2 IR1 -> vector 0x39 */
            }
            if (c->mode == 0) {
                /* Mode 0: Interrupt on Terminal Count (one-shot) */
                c->enabled = false;
                c->count   = 0;
            } else {
                uint32_t rem = (ticks - cur) % period;
                uint32_t next = (rem == 0) ? period : (period - rem);
                c->count = (uint16_t)(next & 0xFFFFU);
            }
        } else {
            c->count = (uint16_t)((cur - ticks) & 0xFFFFU);
        }
    }
}

/* ============================================================================
 * EXP Memory Bus (20-bit Real Mode + External Banked MMU)
 * ============================================================================ */

static uint8_t exp_mem_read8(void *ctx, uint32_t addr) {
    board_exp_t *exp = (board_exp_t *)ctx;
    addr &= 0xFFFFFU;

    if (addr >= 0x20000U && addr < 0x30000U) {
        return exp->ram_banks[exp->mmu_ctrl & 0x03U][addr - 0x20000U];
    }
    if (addr < EXP_RAM_SIZE) {
        return exp->ram[addr];
    }
    if (addr < 0xE0000U) {
        /* 0x80000..0xDFFFF: Banked 384 KiB ROM selected by (mmu_ctrl & 0x0C) >> 2 */
        uint8_t bank = (uint8_t)((exp->mmu_ctrl & 0x0CU) >> 2);
        uint32_t off = addr - 0x80000U;
        if (bank == 0) return exp->rom_bank0[off];
        if (bank == 1) return exp->rom_bank1[off];
        return 0xFF;
    }
    /* 0xE0000..0xFFFFF: Fixed 128 KiB Common ROM */
    return exp->rom_bank0[addr - 0x80000U];
}

static uint8_t mmu_rol8(uint8_t v) {
    return (uint8_t)((v << 1) | (v >> 7));
}

static void mmu_arb_enqueue(board_exp_t *exp, int prio, uint8_t row, uint8_t col) {
    exp->mmu_arb_mask |= (uint8_t)(1U << prio);
    exp->mmu_arb_row[prio] = row;
    exp->mmu_arb_col[prio] = col;
    /* Pick highest-priority pending master (0=Refr, 1=SAG_Wr, 2=RAG, 3=SAG_Rd, 4=CPU) */
    for (int i = 0; i < 5; i++) {
        if (exp->mmu_arb_mask & (1U << i)) {
            exp->mmu_arb_cur = (uint8_t)i;
            break;
        }
    }
    exp->mmu_diag_phase = 0;
    exp->mmu_diag_clk   = 0;
}

static void exp_mem_write8(void *ctx, uint32_t addr, uint8_t val) {
    board_exp_t *exp = (board_exp_t *)ctx;
    addr &= 0xFFFFFU;
    if (addr >= 0x20000U && addr < 0x30000U) {
        exp->ram_banks[exp->mmu_ctrl & 0x03U][addr - 0x20000U] = val;
        return;
    }
    if (addr < EXP_RAM_SIZE) {
        exp->ram[addr] = val;
        if (addr >= 0x40000U && (exp->wca_mode & 0x0001U) == 0 && exp->mmu_arb_mask != 0) {
            uint32_t off = addr - 0x40000U;
            mmu_arb_enqueue(exp, 3, (uint8_t)((off >> 2) & 0xFFU), 0x01U);
        }
    }
}

static uint16_t exp_mem_read16(void *ctx, uint32_t addr) {
    uint16_t lo = exp_mem_read8(ctx, addr);
    uint16_t hi = exp_mem_read8(ctx, (addr + 1U) & 0xFFFFFU);
    return (uint16_t)(lo | (hi << 8));
}

static void exp_mem_write16(void *ctx, uint32_t addr, uint16_t val) {
    exp_mem_write8(ctx, addr, (uint8_t)(val & 0xFFU));
    exp_mem_write8(ctx, (addr + 1U) & 0xFFFFFU, (uint8_t)(val >> 8));
}

/* ============================================================================
 * EXP I/O Space
 * ============================================================================ */

static uint8_t exp_io_read8(void *ctx, uint16_t port) {
    board_exp_t *exp = (board_exp_t *)ctx;

    switch (port) {
    /* MMU Bank Control Latch */
    case 0x0000:
        return exp->mmu_ctrl;

    /* 3x 8259A PICs */
    case 0x0900: return pic_read_cmd(exp, 0);
    case 0x0902: return pic_read_data(exp, 0);
    case 0x0200: return pic_read_cmd(exp, 1);
    case 0x0202: return pic_read_data(exp, 1);
    case 0x0400: return pic_read_cmd(exp, 2);
    case 0x0402: return pic_read_data(exp, 2);

    /* 82258 ADMA Controller (0x0A00=GMR, 0x0A08=GCR, 0x0A20/0x0A22=CPR0L/H) */
    case 0x0A00:
        return (uint8_t)(exp->dsy_ipc_ctrl & 0xFFU);
    case 0x0A08:
        return (uint8_t)(exp->adma_gcr & 0xFFU);
    case 0x0A09:
        return (uint8_t)(exp->adma_gcr >> 8);
    case 0x0A20: return (uint8_t)(exp->dsy_ipc_ext[0] & 0xFFU);
    case 0x0A22: return (uint8_t)(exp->dsy_ipc_ext[1] & 0xFFU);

    /* Front-Panel Rotary Encoders & LED Drivers (0x2028..0x203C) */
    case 0x2028: return exp->fp_ctrl0;
    case 0x202C: return (uint8_t)(exp->fp_enc[0] & 0x3FU);
    case 0x202E: return (uint8_t)(exp->fp_enc[1] & 0x3FU);
    case 0x2030: return exp->fp_status;
    case 0x2038: return exp->fp_led_ctrl[0];
    case 0x203A: return exp->fp_led_ctrl[1];
    case 0x203C: return exp->fp_led_ctrl[2];

    /* 8253 PIT */
    case 0x3100: return pit_read_ch(&exp->pit, 0);
    case 0x3102: return pit_read_ch(&exp->pit, 1);
    case 0x3104: return pit_read_ch(&exp->pit, 2);
    case 0x3106: return 0x00;

    /* PIT IRQ Acknowledge */
    case 0x3200:
        exp->pic[0].irr &= (uint8_t)~(1U << 2);
        return 0x00;

    /* Intel 8279 KBD/DISP (0x3300=Data, 0x3302=Cmd/Status) */
    case 0x3300: {
        if (exp->k8279_read_sensor) {
            uint8_t v = exp->k8279_sensor[exp->k8279_sensor_addr & 0x07U];
            if (exp->k8279_auto_inc) {
                exp->k8279_sensor_addr = (uint8_t)((exp->k8279_sensor_addr + 1U) & 0x07U);
            }
            return v;
        }
        uint8_t v = exp->k8279_disp[exp->k8279_addr & 0x0FU];
        if (exp->k8279_auto_inc) {
            exp->k8279_addr = (uint8_t)((exp->k8279_addr + 1U) & 0x0FU);
        }
        return v;
    }
    case 0x3302: {
        uint8_t st = exp->k8279_status;
        if (exp->k8279_du_cyc > 0) st |= 0x80U; /* DU: Clear in progress */
        return st;
    }

    /* Misc system & Aux/Touch/Button ports (0x3400, 0x3700..0x370C, 0x3720/0x3722) */
    case 0x3400: return exp->aux_latch_3400;
    case 0x3700: return exp->aux_stat_3700[0];
    case 0x3702: return exp->aux_stat_3700[1];
    case 0x3704: return exp->aux_stat_3700[2];
    case 0x3706: return exp->aux_stat_3700[3];
    case 0x3708: return exp->aux_stat_3700[4];
    case 0x370A: return exp->aux_stat_3700[5];
    case 0x370C: return exp->aux_stat_3700[6];
    case 0x3720: return (uint8_t)(exp->aux_irq_stat & 0xFFU);
    case 0x3722: return exp->aux_irq_ctrl;
    case 0x3800: return (uint8_t)(exp->beeper_tone & 0xFFU);
    case 0x3900: {
        uint8_t comp = (exp->temp_dac <= exp->temp_ambient) ? 0x80U : 0x00U;
        return (uint8_t)((exp->diag_jumpers & 0x7FU) | comp);
    }

    /* TI TMS9914A GPIB (0x4100..0x410E) */
    case 0x4100: { uint8_t v = exp->gpib.isr0; exp->gpib.isr0 = 0; return v; }
    case 0x4102: { uint8_t v = exp->gpib.isr1; exp->gpib.isr1 = 0; return v; }
    case 0x4104: return exp->gpib.adsr;
    case 0x4106: return exp->gpib.auxcr;
    case 0x4108: return exp->gpib.adr;
    case 0x410A: return exp->gpib.spmr;
    case 0x410C: return exp->gpib.ppr;
    case 0x410E:
        if (exp->gpib.rx_count > 0) {
            uint8_t ch = exp->gpib.rx_buf[exp->gpib.rx_head];
            exp->gpib.rx_head = (exp->gpib.rx_head + 1U) & 0xFFU;
            exp->gpib.rx_count--;
            return ch;
        }
        return 0x00;

    /* Signetics SCN2681 DUART (0x4200..0x421E) */
    case 0x4200: {
        uint8_t v = exp->duart.mr[exp->duart.mr_idx & 1U];
        exp->duart.mr_idx = 1;
        return v;
    }
    case 0x4202: {
        /* SRA: TxRDY (0x04) | TxEMT (0x08), plus RxRDY (0x01) if rx_count > 0, plus error bits */
        uint8_t sra = (uint8_t)(0x0CU | exp->duart.sr_err);
        if (exp->duart.rx_count > 0) sra |= 0x01U;
        return sra;
    }
    case 0x4206:
        if (exp->duart.rx_count > 0) {
            uint8_t ch = exp->duart.rx_buf[exp->duart.rx_head];
            exp->duart.rx_head = (exp->duart.rx_head + 1U) & 0xFFU;
            exp->duart.rx_count--;
            if (exp->duart.rx_count == 0) {
                exp->duart.isr &= (uint8_t)~0x02U;
            }
            return ch;
        }
        return 0x00;
    case 0x4208: return 0x00; /* IPCR */
    case 0x420A: {
        uint8_t isr = (uint8_t)(exp->duart.isr | 0x01U); /* TxRDYA */
        if (exp->duart.rx_count > 0) isr |= 0x02U;       /* RxRDYA */
        return isr;
    }
    case 0x420C: return exp->duart.ctu;
    case 0x420E: return exp->duart.ctl;
    case 0x421A: return exp->duart.opcr;

    /* Centronics Parallel Interface (8255 PPI @ 0x6200..0x6206) */
    case 0x6200: return exp->centronics_data;
    case 0x6202: return exp->centronics_loop ? exp->centronics_data : 0xD8U;
    case 0x6204: return 0x00;
    case 0x6206: return 0x00;

    /* Diagnostic LED Latch & System Status */
    case 0x8002: return exp->diag_led;
    case 0x8040: return (uint8_t)(0x90U | (exp->mmu_ctrl & 0x0FU));

    default:
        break;
    }

    /* WCA / System Memory Config (0x1000..0x1980) */
    if (port == 0x1980) {
        return (uint8_t)(exp->sys_mem_cfg & 0xFFU);
    }
    if (port == 0x1981) {
        return (uint8_t)(exp->sys_mem_cfg >> 8);
    }
    if (port == 0x1900) {
        return (uint8_t)(exp->wca_mode & 0xFFU);
    }
    if (port >= 0x1000 && port < 0x1980) {
        uint16_t w = exp->wca_regs[(port >> 1) & 63U];
        return (port & 1U) ? (uint8_t)(w >> 8) : (uint8_t)(w & 0xFFU);
    }

    return 0x00;
}

static void exp_adma_exec_ch0(board_exp_t *exp) {
    /* Intel/Siemens 82258A ADMA Channel 0 Command Block at CPR0 (0x0A20/0x0A22):
     *   [+0] Command word, [+2..+4] 24-bit Src, [+6..+8] 24-bit Dst, [+10] Byte count */
    uint32_t cpr = (((uint32_t)(exp->dsy_ipc_ext[1] & 0x0FU)) << 16) | exp->dsy_ipc_ext[0];
    if (cpr + 12U <= EXP_RAM_SIZE) {
        uint16_t src_lo = (uint16_t)exp->ram[cpr + 2]  | ((uint16_t)exp->ram[cpr + 3] << 8);
        uint16_t src_hi = (uint16_t)exp->ram[cpr + 4]  | ((uint16_t)exp->ram[cpr + 5] << 8);
        uint16_t dst_lo = (uint16_t)exp->ram[cpr + 6]  | ((uint16_t)exp->ram[cpr + 7] << 8);
        uint16_t dst_hi = (uint16_t)exp->ram[cpr + 8]  | ((uint16_t)exp->ram[cpr + 9] << 8);
        uint16_t cnt    = (uint16_t)exp->ram[cpr + 10] | ((uint16_t)exp->ram[cpr + 11] << 8);
        uint32_t src = (((uint32_t)(src_hi & 0x0FU)) << 16) | src_lo;
        uint32_t dst = (((uint32_t)(dst_hi & 0x0FU)) << 16) | dst_lo;
        if (cnt > 0 && cnt <= 4096U && src + cnt <= EXP_RAM_SIZE && dst + cnt <= EXP_RAM_SIZE) {
            memmove(&exp->ram[dst], &exp->ram[src], cnt);
        }
    }
    board_exp_raise_irq(exp, 1, 6); /* Slave1 IR6 -> INT 0x2E */
}

static void exp_sys_mem_cfg_write16(board_exp_t *exp, uint16_t val) {
    uint16_t prev = exp->sys_mem_cfg;
    exp->sys_mem_cfg = val;
    /* A15 MMU diagnostic DTalk pulse (0x1E -> 0x1A): SMR bit 2 + Slave1 IR2 (INT 0x2A) */
    if ((prev & 0xFFU) == 0x1EU && (val & 0xFFU) == 0x1AU) {
        exp->smr_status |= 0x0004U;
        board_exp_raise_irq(exp, 1, 2);
    }
    /* A15 MMU diagnostic RAG pulse (0x8A -> 0x9A): SMR bit 4 + Slave1 IR1 (INT 0x29) */
    if ((prev & 0xFFU) == 0x8AU && (val & 0xFFU) == 0x9AU) {
        exp->smr_status |= 0x0010U;
        board_exp_raise_irq(exp, 1, 1);
    }
}

uint32_t board_exp_beeper_freq_hz(uint16_t reg) {
    if ((reg & 0x0100U) == 0) return 0U;
    /* A14 555 timer + U212 Tone DAC: frequency inversely proportional to DAC code.
     * 0x0100 (DAC=0x00) -> ~2000 Hz (key click / alert high)
     * 0x013F (DAC=0x3F) -> ~1207 Hz (alert low) */
    uint32_t dac = (uint32_t)(reg & 0x00FFU);
    return (uint32_t)(192000U / (96U + dac));
}

static void exp_write_beeper(board_exp_t *exp, uint16_t val) {
    bool was_active = exp->beeper_active;
    uint16_t prev   = exp->beeper_tone;
    exp->beeper_tone    = val;
    exp->beeper_active  = (val & 0x0100U) != 0;
    exp->beeper_freq_hz = board_exp_beeper_freq_hz(val);
    if (exp->beeper_active && (!was_active || val != prev)) {
        exp->beeper_trigger_count++;
        exp->beeper_last_tone = val;
    }
}

static void exp_io_write8(void *ctx, uint16_t port, uint8_t val) {
    board_exp_t *exp = (board_exp_t *)ctx;

    switch (port) {
    /* MMU Bank Control Latch (bits 3:2 = ROM bank, bit 5 = GPSIG -> TBC INT3) */
    case 0x0000: {
        uint8_t prev = exp->mmu_ctrl;
        exp->mmu_ctrl = val;
        if (exp->ipc && (prev & 0x20U) == 0 && (val & 0x20U) != 0) {
            exp->ipc->exp_gpsig_to_tbc = true;
        }
        return;
    }

    /* 3x 8259A PICs */
    case 0x0900: pic_write_cmd(exp, 0, val); return;
    case 0x0902: pic_write_data(exp, 0, val); return;
    case 0x0200: pic_write_cmd(exp, 1, val); return;
    case 0x0202: pic_write_data(exp, 1, val); return;
    case 0x0400: pic_write_cmd(exp, 2, val); return;
    case 0x0402: pic_write_data(exp, 2, val); return;

    /* 82258 ADMA Controller (0x0A00=GMR, 0x0A08=GCR, 0x0A20/0x0A22=CPR0L/H) */
    case 0x0A00:
        exp->dsy_ipc_ctrl = (uint16_t)((exp->dsy_ipc_ctrl & 0xFF00U) | val);
        if ((val & 0x02U) != 0) {
            exp_adma_exec_ch0(exp);
        } else {
            exp->pic[1].irr &= (uint8_t)~(1U << 6);
            pic_update_cascade(exp);
        }
        return;
    case 0x0A08:
        exp->adma_gcr = (uint16_t)((exp->adma_gcr & 0xFF00U) | val);
        exp->pic[1].irr &= (uint8_t)~(1U << 6);
        pic_update_cascade(exp);
        return;
    case 0x0A09:
        exp->adma_gcr = (uint16_t)((exp->adma_gcr & 0x00FFU) | ((uint16_t)val << 8));
        return;
    case 0x0A20: exp->dsy_ipc_ext[0] = (uint16_t)((exp->dsy_ipc_ext[0] & 0xFF00U) | val); return;
    case 0x0A22: exp->dsy_ipc_ext[1] = (uint16_t)((exp->dsy_ipc_ext[1] & 0xFF00U) | val); return;

    /* Front-Panel Rotary Encoders & LED Drivers (0x2028..0x203C) */
    case 0x2028:
        exp->fp_ctrl0 = val;
        if (val & 0x02U) {
            /* Reset strobe on bit 1: preset 6-bit quadrature counters to 0x3F */
            exp->fp_status &= (uint8_t)~0x01U;
            exp->fp_enc[0] = 0x3FU;
            exp->fp_enc[1] = 0x3FU;
        }
        return;
    case 0x202C: exp->fp_enc[0] = (uint8_t)(val & 0x3FU); return;
    case 0x202E: exp->fp_enc[1] = (uint8_t)(val & 0x3FU); return;
    case 0x2030: exp->fp_status = val; return;
    case 0x2038: exp->fp_led_ctrl[0] = val; return;
    case 0x203A: {
        uint8_t prev = exp->fp_quad_prev;
        exp->fp_led_ctrl[1] = val;
        exp->fp_quad_prev = val;
        /* Diagnostic quadrature test clock on bits[7:5]:
         *   0xC0 -> 0x80 completes 1 forward step (decrement)
         *   0xA0 -> 0x80 completes 1 reverse step (increment) */
        if ((prev & 0xE0U) == 0xC0U && (val & 0xE0U) == 0x80U) {
            exp->fp_enc[0] = (uint8_t)((exp->fp_enc[0] - 1U) & 0x3FU);
            exp->fp_enc[1] = (uint8_t)((exp->fp_enc[1] - 1U) & 0x3FU);
        } else if ((prev & 0xE0U) == 0xA0U && (val & 0xE0U) == 0x80U) {
            exp->fp_enc[0] = (uint8_t)((exp->fp_enc[0] + 1U) & 0x3FU);
            exp->fp_enc[1] = (uint8_t)((exp->fp_enc[1] + 1U) & 0x3FU);
        }
        return;
    }
    case 0x203C:
        exp->fp_led_ctrl[2] = val;
        if ((val & 0x01U) != 0) {
            board_exp_raise_irq(exp, 1, 4); /* Slave1 IR4 -> INT 0x2C */
        }
        return;

    /* 8253 PIT */
    case 0x3100: pit_write_ch(&exp->pit, 0, val); return;
    case 0x3102: pit_write_ch(&exp->pit, 1, val); return;
    case 0x3104: pit_write_ch(&exp->pit, 2, val); return;
    case 0x3106:
        if ((exp->wait_diag_en & 0x01U) != 0 && (exp->diag_ctrl_3200 & 0xC0U) != 0) {
            /* 1 wait state / DIAGNSIG pulse into PIT CH2 (E2241 / E2421) */
            pit_clock_ch2_pulses(exp, 1U);
        }
        pit_write_ctrl(exp, val);
        return;

    /* PIT IRQ Acknowledge & U352B DIAGNSIG latch (bit 6 = PIT CH2 refresh RAS gate) */
    case 0x3200:
        exp->diag_ctrl_3200 = val;
        exp->pic[0].irr &= (uint8_t)~(1U << 2);
        return;

    /* Intel 8279 KBD/DISP (0x3300=Data, 0x3302=Cmd/Status) */
    case 0x3300:
        exp->k8279_disp[exp->k8279_addr & 0x0FU] = val;
        if (exp->k8279_auto_inc) {
            exp->k8279_addr = (uint8_t)((exp->k8279_addr + 1U) & 0x0FU);
        }
        return;
    case 0x3302: {
        if ((exp->wait_diag_en & 0x01U) != 0 && (exp->diag_ctrl_3200 & 0x40U) != 0) {
            /* 8279 peripheral access = 2 wait states (E2431) */
            pit_clock_ch2_pulses(exp, 2U);
        }
        uint8_t cmd = (uint8_t)(val & 0xE0U);
        if (cmd == 0x00U) {
            exp->k8279_mode = val;
        } else if (cmd == 0x40U) {
            /* 0x40..0x5F: Read FIFO / Sensor RAM (0x50 = auto-increment from addr 0) */
            exp->k8279_read_sensor = true;
            exp->k8279_sensor_addr = (uint8_t)(val & 0x07U);
            exp->k8279_auto_inc    = (val & 0x10U) != 0;
        } else if (cmd == 0x60U) {
            /* 0x60..0x7F: Read Display RAM */
            exp->k8279_read_sensor = false;
            exp->k8279_addr        = (uint8_t)(val & 0x0FU);
            exp->k8279_auto_inc    = (val & 0x10U) != 0;
        } else if (cmd == 0x80U) {
            /* 0x80..0x9F: Write Display RAM (0x90 = auto-increment from addr 0) */
            exp->k8279_read_sensor = false;
            exp->k8279_addr        = (uint8_t)(val & 0x0FU);
            exp->k8279_auto_inc    = (val & 0x10U) != 0;
        } else if (cmd == 0xC0U) {
            /* Intel 8279 Clear command:
             *   bit 4 (CD2) = Clear Display, bits[3:2] (CD1:CD0): 00/01=all 0s, 10=0x20, 11=all 1s (0xFF)
             *   Sets DU (bit 7) briefly while clearing (~160 us = ~1280 cycles) */
            if (val & 0x10U) {
                uint8_t cd = (uint8_t)((val >> 2) & 0x03U);
                uint8_t fill = (cd == 3U) ? 0xFFU : ((cd == 2U) ? 0x20U : 0x00U);
                memset(exp->k8279_disp, fill, sizeof(exp->k8279_disp));
                exp->k8279_du_cyc = 250U;
            }
            exp->k8279_status = 0x00U;
        } else if (cmd == 0xE0U) {
            /* End Interrupt / Error Mode Set */
            exp->k8279_status &= (uint8_t)~0x0FU;
            exp->pic[0].irr &= (uint8_t)~(1U << 4);
        }
        return;
    }

    /* Misc system & Aux/Touch/Button ports */
    case 0x3400: {
        uint8_t prev = exp->aux_latch_3400;
        exp->aux_latch_3400 = val;
        /* Bit 0 = IRDIS(L): 0 = IR LEDs disabled (all 11x22 IR beams dark/closed -> sensor[0..5]=0xFF),
         * 1 = IR LEDs enabled (beams open -> sensor[0..5]=0x00 unless user touches CRT) */
        if ((val & 0x01U) == 0) {
            memset(exp->k8279_sensor, 0xFF, 6);
        } else {
            if (!exp->touch_active) {
                memset(exp->k8279_sensor, 0x00, 6);
            }
            if ((prev & 0x01U) == 0) {
                exp->k8279_status |= 0x01U;
                board_exp_raise_irq(exp, 0, 4);
            }
        }
        return;
    }
    case 0x3700: exp->aux_stat_3700[0] = val; return;
    case 0x3702: exp->aux_stat_3700[1] = val; return;
    case 0x3704: exp->aux_stat_3700[2] = val; return;
    case 0x3706: exp->aux_stat_3700[3] = val; return;
    case 0x3708: exp->aux_stat_3700[4] = val; return;
    case 0x370A: exp->aux_stat_3700[5] = val; return;
    case 0x370C: exp->aux_stat_3700[6] = val; return;
    case 0x3720:
        exp->aux_irq_stat = (uint16_t)((exp->aux_irq_stat & 0xFF00U) | val);
        if ((exp->aux_irq_ctrl & 0x10U) != 0 && (val & 0x02U) != 0) {
            board_exp_raise_irq(exp, 2, 6); /* Slave2 IR6 -> INT 0x3E */
        }
        return;
    case 0x3722: exp->aux_irq_ctrl = val; return;
    case 0x3800: exp_write_beeper(exp, (uint16_t)((exp->beeper_tone & 0xFF00U) | val)); return;
    case 0x3801: exp_write_beeper(exp, (uint16_t)((exp->beeper_tone & 0x00FFU) | ((uint16_t)val << 8))); return;
    case 0x3900: exp->temp_dac = val; return;

    /* TI TMS9914A GPIB (0x4100..0x410E) */
    case 0x4100: exp->gpib.imr0  = val; return;
    case 0x4102: exp->gpib.imr1  = val; return;
    case 0x4104: exp->gpib.adsr  = val; return;
    case 0x4106: exp->gpib.auxcr = val; return;
    case 0x4108: exp->gpib.adr   = val; return;
    case 0x410A: exp->gpib.spmr  = val; return;
    case 0x410C: exp->gpib.ppr   = val; return;
    case 0x410E:
        exp->gpib.isr0 |= 0x10U; /* BO ready */
        if (exp->gpib_tx_cb) {
            exp->gpib_tx_cb(exp->gpib_tx_ctx, val);
        }
        return;

    /* Signetics SCN2681 DUART (0x4200..0x421E) */
    case 0x4200:
        exp->duart.mr[exp->duart.mr_idx & 1U] = val;
        exp->duart.mr_idx = 1;
        return;
    case 0x4202:
        exp->duart.csr = val;
        return;
    case 0x4204: {
        exp->duart.cr = val;
        if ((val & 0x03U) == 0x01U) exp->duart.rx_en = true;
        if ((val & 0x03U) == 0x02U) exp->duart.rx_en = false;
        if ((val & 0x0CU) == 0x04U) exp->duart.tx_en = true;
        if ((val & 0x0CU) == 0x08U) exp->duart.tx_en = false;
        uint8_t misc = (uint8_t)((val >> 4) & 0x07U);
        if (misc == 1U) {
            exp->duart.mr_idx = 0; /* Reset MR pointer */
        } else if (misc == 2U) {
            exp->duart.rx_head = exp->duart.rx_tail = exp->duart.rx_count = 0;
            exp->duart.isr &= (uint8_t)~0x02U;
            exp->duart.sr_err = 0;
            exp->duart.lb_pending = false;
        } else if (misc == 4U) {
            exp->duart.sr_err = 0; /* Reset Error Status */
        }
        return;
    }
    case 0x4206:
        exp->rs232_tx_count++;
        /* SCN2681 MR2A bits 7:6 == 10 (0x80): local loopback into 3-byte RX FIFO + Slave2 IR4 */
        if ((exp->duart.mr[1] & 0xC0U) == 0x80U) {
            if ((exp->duart.imr & 0x02U) != 0 && exp->duart.csr == 0xBBU) {
                /* Baud rate measurement test (1200/2400 baud loopback): ~6350 PIT ticks = ~25400 cycles */
                exp->duart.lb_pending    = true;
                exp->duart.lb_pending_ch = val;
                exp->duart.lb_delay_cyc  = 7387U;
            } else {
                if (exp->duart.rx_count >= 3U) {
                    exp->duart.sr_err |= 0x10U; /* OE: 3-byte RX FIFO Overrun Error */
                }
                if (exp->duart.rx_count < 256U) {
                    exp->duart.rx_buf[exp->duart.rx_tail] = val;
                    exp->duart.rx_tail = (exp->duart.rx_tail + 1U) & 0xFFU;
                    exp->duart.rx_count++;
                }
                exp->duart.isr |= 0x02U; /* RxRDYA */
                if ((exp->duart.imr & 0x02U) != 0) {
                    board_exp_raise_irq(exp, 2, 4); /* Slave2 IR4 -> INT 0x3C */
                }
            }
        } else if (exp->rs232_tx_cb) {
            exp->rs232_tx_cb(exp->rs232_tx_ctx, val);
        }
        return;
    case 0x4208: exp->duart.acr  = val; return;
    case 0x420A: exp->duart.imr  = val; return;
    case 0x420C: exp->duart.ctu  = val; return;
    case 0x420E: exp->duart.ctl  = val; return;
    case 0x421A: exp->duart.opcr = val; return;
    case 0x421C: exp->duart.opr |= val; return;
    case 0x421E: exp->duart.opr &= (uint8_t)~val; return;

    /* Centronics Parallel Port (8255 PPI @ 0x6200..0x6206 -> Master IR6 INT 0x26) */
    case 0x6200:
        exp->centronics_data = val;
        if (exp->centronics_inte) {
            board_exp_raise_irq(exp, 0, 6); /* Master IR6 -> INT 0x26 */
        }
        return;
    case 0x6206:
        if ((exp->wait_diag_en & 0x01U) != 0 && (exp->diag_ctrl_3200 & 0x40U) != 0) {
            /* 8255 Centronics PPI peripheral access = 4 wait states (E2441) */
            pit_clock_ch2_pulses(exp, 4U);
        }
        if ((val & 0x80U) == 0) {
            /* 8255 BSR command: PC4 (0x08/0x09) = active-low loopback, PC6 (0x0C/0x0D) = INTEA */
            uint8_t bit = (uint8_t)((val >> 1) & 0x07U);
            if (bit == 6U) {
                exp->centronics_inte = (val & 0x01U) != 0;
            } else if (bit == 4U) {
                exp->centronics_loop = (val & 0x01U) == 0;
            }
        } else {
            exp->centronics_inte = false;
            exp->centronics_loop = false;
        }
        return;

    /* Diagnostic LED Latch & System Control (0x8002, 0x8004, 0x8020) */
    case 0x8002:
        if (val != exp->diag_led) {
            exp->diag_led = val;
            if (exp->led_history_len < 64U) {
                exp->led_history[exp->led_history_len++] = val;
            }
        }
        return;
    case 0x8004:
        exp->wait_diag_en = val;
        return;
    case 0x8020:
        exp->sys_ctrl_8020 = val;
        return;

    default:
        break;
    }

    /* WCA / System Memory Config (0x1980: A15 MMU diagnostic strobe & memory config) */
    if (port == 0x1980) {
        exp_sys_mem_cfg_write16(exp, (uint16_t)((exp->sys_mem_cfg & 0xFF00U) | val));
        return;
    }
    if (port == 0x1981) {
        exp->sys_mem_cfg = (uint16_t)((exp->sys_mem_cfg & 0x00FFU) | ((uint16_t)val << 8));
        return;
    }
    if (port == 0x1900) {
        exp->wca_mode = (uint16_t)((exp->wca_mode & 0xFF00U) | val);
        return;
    }
    if (port >= 0x1000 && port < 0x1980) {
        uint16_t *r = &exp->wca_regs[(port >> 1) & 63U];
        if (port & 1U) {
            *r = (uint16_t)((*r & 0x00FFU) | ((uint16_t)val << 8));
        } else {
            *r = (uint16_t)((*r & 0xFF00U) | val);
        }
    }
}

/* ============================================================================
 * A15 MMU Gate Array (U210) Sequential Address Generator (SAG) & SMR (0x1860)
 *
 * Verified against re/exp/src/common/vrtx_kernel.c (F1C8), hw_drivers.c (F1D1),
 * isrs_and_ivt.asm (INT 0x28/0x29/0x2A), and Tek 11801 Diagnostics Manual (E561X):
 *   - 0x1840: SAG Address Counter (AC) — starting 16-bit word offset
 *   - 0x1842: SAG Message Length Register (MLR) — stop 16-bit word offset
 *   - 0x1846: SAG Message Pointer Register (MPR) — 32-byte block index in 0x40000..0x7FFFF
 *   - Physical byte address in EXP Waveform RAM (0x40000..0x7FFFF):
 *       phys = 0x40000 + (((MPR << 5) + (word_idx << 1)) & 0x3FFFF)
 *   - 0x1860 (SMR):
 *       Read:  (smr_mode & 0x00E3) | (smr_status & 0x001C)
 *       Write: bit 2/3/4 = W1C status/IRQ ack (DTalk / SAG / RAG)
 *              bit 9  (0x0200) = SAG Write Display (Waveform RAM -> exp_to_dsy)
 *              bit 10 (0x0400) = SAG Read Display  (dsy_to_exp -> Waveform RAM)
 *              bit 11 (0x0800) = SAG Write TBC/Dig (Waveform RAM -> exp_to_tbc)
 * ============================================================================ */

static uint32_t exp_sag_phys_addr(uint16_t mpr, uint16_t word_idx) {
    uint32_t off = (((uint32_t)mpr << 5) + ((uint32_t)word_idx << 1)) & 0x3FFFEU;
    return 0x40000U + off;
}

static uint16_t wca_add_offset(uint16_t s, uint16_t offset) {
    if (s == 0x8000U) return 0x8000U;
    if (s == 0x7FFFU || s == 0x8001U) return s;
    int32_t sum = (int32_t)(int16_t)s + (int32_t)(int16_t)offset;
    if (sum > 32767)  return 0x7FFFU;
    if (sum < -32767) return 0x8001U;
    return (uint16_t)(int16_t)sum;
}

static void exp_sag_poll_write(board_exp_t *exp) {
    if (!exp->ipc || !exp->sag_write_pending) return;

    /* Handshaked IBCS backpressure: only push words while exp_to_dsy has space so
     * bursts of Screen Manager packets never drop words or desync DSY framing.
     * When A16 WCA Compression/Vector mode is active (0x1000 bit 0 = 1), each group of
     * `wca_comp_factor` waveform samples emits a (min, max) 2-word pair to DSY 0x0202! */
    bool wca_compress = (exp->wca_u724_mode & 0x0001U) != 0;
    bool wca_vectored = (exp->wca_u724_mode & 0x0002U) != 0;

    if (wca_compress) {
        uint16_t factor = (exp->wca_comp_factor == 0U) ? 1U : exp->wca_comp_factor;
        while (exp->sag_w_rem > 0 && (ipc_fifo_count(&exp->ipc->exp_to_dsy) + 2U) <= IPC_FIFO_CAP) {
            uint16_t grp = (exp->sag_w_rem < factor) ? exp->sag_w_rem : factor;
            bool have_valid = false;
            int16_t vmin = 32767, vmax = -32767;
            uint16_t last_raw = 0x8000U;
            for (uint16_t i = 0; i < grp; i++) {
                uint32_t phys = exp_sag_phys_addr(exp->sag_w_mpr, exp->sag_w_ac);
                uint16_t raw = (uint16_t)exp->ram[phys] | ((uint16_t)exp->ram[phys + 1] << 8);
                exp->sag_w_ac++;
                exp->sag_w_rem--;
                uint16_t w = wca_add_offset(raw, exp->wca_offset);
                if (w != 0x8000U) {
                    int16_t sv = (int16_t)w;
                    if (!have_valid) {
                        vmin = vmax = sv;
                        have_valid = true;
                    } else {
                        if (sv < vmin) vmin = sv;
                        if (sv > vmax) vmax = sv;
                    }
                    last_raw = w;
                }
            }
            uint16_t out_min = 0x8000U, out_max = 0x8000U;
            if (have_valid) {
                if (wca_vectored && exp->wca_have_valid && exp->wca_last_sample != 0x8000U) {
                    int16_t prev = (int16_t)exp->wca_last_sample;
                    if (prev < vmin) vmin = prev;
                    if (prev > vmax) vmax = prev;
                }
                out_min = (uint16_t)vmin;
                out_max = (uint16_t)vmax;
                exp->wca_last_sample = last_raw;
                exp->wca_have_valid  = true;
            } else {
                exp->wca_have_valid  = false;
            }
            ipc_fifo_push(&exp->ipc->exp_to_dsy, out_min);
            ipc_fifo_push(&exp->ipc->exp_to_dsy, out_max);
            exp->ipc->exp_irq_to_dsy = true;
        }
    } else {
        while (exp->sag_w_rem > 0 && ipc_fifo_count(&exp->ipc->exp_to_dsy) < IPC_FIFO_CAP) {
            uint32_t phys = exp_sag_phys_addr(exp->sag_w_mpr, exp->sag_w_ac);
            uint16_t w = (uint16_t)exp->ram[phys] | ((uint16_t)exp->ram[phys + 1] << 8);
            if (!ipc_fifo_push(&exp->ipc->exp_to_dsy, w)) break;
            exp->sag_w_ac++;
            exp->sag_w_rem--;
            exp->ipc->exp_irq_to_dsy = true;
        }
    }

    if (exp->sag_w_rem == 0) {
        exp->sag_write_pending = false;
        exp->wca_have_valid    = false;
        exp->wca_regs[(0x1840U >> 1) & 63U] = exp->sag_w_mlr;
        exp->ipc->dsy_packets_to_dsy++;
        exp->smr_status |= 0x0008U; /* SAG Done */
        board_exp_raise_irq(exp, 1, 0); /* Slave1 IR0 = INT 0x28 */
    }
}

static void exp_sag_poll_read(board_exp_t *exp) {
    if (!exp->ipc) return;

    exp_sag_poll_write(exp);

    /* Drain incoming DSY->EXP words into Waveform RAM if a SAG Read Display is armed */
    while (exp->sag_read_pending && ipc_fifo_count(&exp->ipc->dsy_to_exp) > 0) {
        uint16_t w = 0;
        if (!ipc_fifo_pop(&exp->ipc->dsy_to_exp, &w)) break;
        uint32_t phys = exp_sag_phys_addr(exp->sag_mpr, exp->sag_ac);
        exp->ram[phys]     = (uint8_t)(w & 0xFFU);
        exp->ram[phys + 1] = (uint8_t)(w >> 8);
        exp->sag_ac++;
        if (exp->sag_ac == exp->sag_mlr) {
            exp->sag_read_pending = false;
            exp->wca_regs[(0x1840U >> 1) & 63U] = exp->sag_ac;
            exp->smr_status |= 0x0008U; /* SAG Done */
            board_exp_raise_irq(exp, 1, 0); /* Slave1 IR0 = INT 0x28 */
        }
    }

    /* Assert Display Talk Request (SMR bit 2 + Slave1 IR2 = INT 0x2A) whenever DSY has unread data */
    if (!exp->sag_read_pending && ipc_fifo_count(&exp->ipc->dsy_to_exp) > 0) {
        if ((exp->smr_status & 0x0004U) == 0) {
            exp->smr_status |= 0x0004U;
            board_exp_raise_irq(exp, 1, 2); /* Slave1 IR2 = INT 0x2A */
        }
    }

    /* A15 MMU Random Address Generator (RAG): deliver committed TBC->EXP packet into
     * Waveform RAM block selected by IO_WCA_CMD_REG (0x181C: 1 KiB block index in 0x40000..0x7FFFF),
     * using the 9-bit word offset from TBC MCS0/MCS1 (0x38000 + 2*word_off),
     * then assert SMR bit 4 (RAG Done) + Slave1 IR1 (INT 0x29). */
    if (exp->ipc->tbc_irq_to_exp && (exp->smr_status & 0x0010U) == 0 &&
        ipc_fifo_count(&exp->ipc->tbc_to_exp) > 0) {
        uint16_t rag_blk = exp->wca_regs[(0x181CU >> 1) & 63U] & 0x00FFU;
        uint32_t base_off = ((uint32_t)rag_blk << 10) & 0x3FFFEU;
        uint32_t idx = 0;
        uint16_t w = 0, woff = 0;
        while (idx < 512U && ipc_fifo_pop(&exp->ipc->tbc_to_exp, &w)) {
            if (!ipc_fifo_pop(&exp->ipc->tbc_to_exp_addr, &woff)) {
                woff = (uint16_t)idx;
            }
            uint32_t phys = 0x40000U + ((base_off + ((uint32_t)(woff & 0x01FFU) << 1)) & 0x3FFFEU);
            exp->ram[phys]     = (uint8_t)(w & 0xFFU);
            exp->ram[phys + 1] = (uint8_t)(w >> 8);
            idx++;
        }
        exp->ipc->tbc_irq_to_exp = false;
        exp->smr_status |= 0x0010U; /* RAG Done */
        board_exp_raise_irq(exp, 1, 1); /* Slave1 IR1 = INT 0x29 */
    }
}

static uint8_t wca_cmp_byte2(uint8_t latch_b, uint8_t new_b) {
    if (new_b == latch_b) return 1U;
    return (new_b > latch_b) ? 2U : 3U;
}

static uint8_t wca_cmp_nibble(uint16_t latch_w, uint16_t new_w) {
    uint16_t lu = (uint16_t)(latch_w ^ 0x8000U);
    uint16_t nu = (uint16_t)(new_w ^ 0x8000U);
    return (uint8_t)((wca_cmp_byte2((uint8_t)(lu >> 8), (uint8_t)(nu >> 8)) << 2) |
                     wca_cmp_byte2((uint8_t)(lu & 0xFFU), (uint8_t)(nu & 0xFFU)));
}

static void wca_reset_state(board_exp_t *exp) {
    exp->wca_max_val       = 0x8000U;
    exp->wca_min_val       = 0x8000U;
    exp->wca_last_sample   = 0x0000U;
    exp->wca_sample_cnt    = 0;
    exp->wca_comp_byte     = 0x55U;
    exp->wca_status_lo     = 0x40U; /* ALLNULL = 1 on reset */
    exp->wca_have_valid    = false;
    exp->wca_group_allnull = true;
    exp->wca_comp_min_sel  = false;
}

static void wca_feed_sample(board_exp_t *exp, uint16_t w) {
    bool compress = (exp->wca_u724_mode & 0x0001U) != 0;
    exp->wca_last_sample = w;
    if (exp->wca_sample_cnt == 0) {
        exp->wca_group_allnull = true;
    }

    if (w == 0x8000U) {
        if (compress) exp->wca_status_lo |= 0x10U; /* Comprss Null */
        if (exp->wca_have_valid) {
            uint8_t max_n = wca_cmp_nibble(exp->wca_max_val, w);
            uint8_t min_n = wca_cmp_nibble(exp->wca_min_val, w);
            exp->wca_comp_byte = exp->wca_comp_min_sel
                ? (uint8_t)((min_n << 4) | max_n)
                : (uint8_t)((max_n << 4) | min_n);
        } else {
            exp->wca_comp_byte = 0x55U;
        }
    } else {
        exp->wca_status_lo &= (uint8_t)~0x40U; /* Clear ALLNULL */
        exp->wca_group_allnull = false;
        if (compress) {
            if (w == 0x7FFFU) exp->wca_status_lo |= 0x04U; /* Comprss Over */
            if (w == 0x8001U) exp->wca_status_lo |= 0x08U; /* Comprss Undr */
        }
        if (!exp->wca_have_valid) {
            exp->wca_max_val    = w;
            exp->wca_min_val    = w;
            exp->wca_have_valid = true;
            exp->wca_comp_byte  = 0x55U;
        } else {
            if ((int16_t)w > (int16_t)exp->wca_max_val) exp->wca_max_val = w;
            if ((int16_t)w < (int16_t)exp->wca_min_val) exp->wca_min_val = w;
            uint8_t max_n = wca_cmp_nibble(exp->wca_max_val, w);
            uint8_t min_n = wca_cmp_nibble(exp->wca_min_val, w);
            exp->wca_comp_byte = exp->wca_comp_min_sel
                ? (uint8_t)((min_n << 4) | max_n)
                : (uint8_t)((max_n << 4) | min_n);
        }
    }

    uint16_t factor = (exp->wca_comp_factor == 0) ? 1U : exp->wca_comp_factor;
    exp->wca_sample_cnt++;
    if (exp->wca_sample_cnt >= factor) {
        if ((exp->wca_u724_mode & 0x0002U) == 0) {
            exp->wca_status_lo |= 0x20U; /* M/Mund: non-vectored group boundary */
        }
        uint8_t st = (uint8_t)(exp->wca_status_lo & 0x03U);
        exp->wca_status_lo = (uint8_t)((exp->wca_status_lo & 0xFCU) | ((st == 0) ? 1U : 3U));
        exp->wca_sample_cnt = 0;
    }
}

static uint16_t wca_adder_read(const board_exp_t *exp) {
    uint16_t s = exp->wca_last_sample;
    if (s == 0x8000U) return 0x8000U;
    int32_t sum = (int32_t)(int16_t)s + (int32_t)(int16_t)exp->wca_offset;
    if (sum > 32767)  sum = 32767;
    if (sum < -32768) sum = -32767;
    return (uint16_t)(int16_t)sum;
}

static void exp_smr_write16(board_exp_t *exp, uint16_t val) {
    if (val == 0x007FU) {
        exp->smr_mode          = 0;
        exp->smr_status        = 0;
        exp->sag_read_pending  = false;
        exp->sag_write_pending = false;
        exp->sag_w_rem         = 0;
        exp->mmu_arb_mask      = 0;
        exp->mmu_arb_cur       = 0xFFU;
        exp->mmu_arb_total_clk = 0;
        exp->mmu_diag_src      = 0;
        exp->pic[1].irr       &= (uint8_t)~0x07U; /* Deassert Slave1 IR0/IR1/IR2 */
        return;
    }

    exp->smr_mode = (uint16_t)(val & 0x00E3U);
    /* Write-1-to-clear status bits 2 (DTalk->IR2), 3 (SAG->IR0), 4 (RAG->IR1) */
    exp->smr_status &= (uint16_t)~(val & 0x001CU);
    if (val & 0x0004U) exp->pic[1].irr &= (uint8_t)~(1U << 2);
    if (val & 0x0008U) exp->pic[1].irr &= (uint8_t)~(1U << 0);
    if (val & 0x0010U) exp->pic[1].irr &= (uint8_t)~(1U << 1);

    uint16_t ac  = exp->wca_regs[(0x1840U >> 1) & 63U];
    uint16_t mlr = exp->wca_regs[(0x1842U >> 1) & 63U];
    uint16_t mpr = exp->wca_regs[(0x1846U >> 1) & 63U];
    /* Port 0x1900 (U530): bit 0 = normal mode (0x0005); Port 0x1000 (WCA U724): bit 2 = WCA test mode */
    bool normal_mode = ((exp->wca_mode & 0x0001U) != 0);
    bool wca_test_mode = ((exp->wca_u724_mode & 0x0004U) != 0);

    /* Bit 9 (0x0200): SAG Write Display (Waveform RAM -> DSY IBCS or A16 WCA in test mode) */
    if (val & 0x0200U) {
        uint16_t count = (uint16_t)(mlr - ac);
        if (count == 0) count = 1;
        if (count > IPC_FIFO_CAP) count = IPC_FIFO_CAP;
        if ((exp->wca_mode & 0x0004U) == 0) {
            /* Single-step diagnostic clock mode (0x1900 bit 2 = 0, E5151/E5121 prio 4) */
            uint16_t ma = (uint16_t)((((uint32_t)mpr << 4) + (uint32_t)ac) >> 1);
            mmu_arb_enqueue(exp, 4, (uint8_t)(ma & 0xFFU), mmu_rol8((uint8_t)(ma >> 8)));
            exp->mmu_diag_src = 1;
            if (ac == mlr || (uint16_t)(ac + 1U) == mlr) {
                exp->smr_status |= 0x0008U;
                board_exp_raise_irq(exp, 1, 0);
            }
        } else if (wca_test_mode) {
            for (uint16_t i = 0; i < count; i++) {
                uint32_t phys = exp_sag_phys_addr(mpr, (uint16_t)(ac + i));
                uint16_t w = (uint16_t)exp->ram[phys] | ((uint16_t)exp->ram[phys + 1] << 8);
                wca_feed_sample(exp, w);
            }
            exp->wca_regs[(0x1840U >> 1) & 63U] = mlr;
            exp->smr_status |= 0x0008U; /* SAG Done */
            board_exp_raise_irq(exp, 1, 0);
        } else {
            if (normal_mode && exp->ipc) {
                /* Use handshaked IBCS backpressure so large bursts never overflow exp_to_dsy */
                exp->sag_w_ac          = ac;
                exp->sag_w_mlr         = mlr;
                exp->sag_w_mpr         = mpr;
                exp->sag_w_rem         = (uint16_t)(mlr - ac);
                if (exp->sag_w_rem == 0) exp->sag_w_rem = 1;
                /* Normal SAG->DSY transfer */
                exp->sag_write_pending = true;
                exp_sag_poll_write(exp);
            } else {
                exp->wca_regs[(0x1840U >> 1) & 63U] = mlr;
                exp->smr_status |= 0x0008U; /* SAG Done */
                board_exp_raise_irq(exp, 1, 0); /* Slave1 IR0 = INT 0x28 */
            }
        }
    }

    /* Bit 10 (0x0400): SAG Read Display (DSY -> Waveform RAM) */
    if (val & 0x0400U) {
        if (!normal_mode) {
            /* Isolated A15 MMU diagnostic mode (E5161 SAG Adder / E5121 prio 1): MA = ((MPR << 4) + AC) >> 1 */
            uint16_t ma = (uint16_t)((((uint32_t)mpr << 4) + (uint32_t)ac) >> 1);
            exp->mmu_diag_addr = ma;
            mmu_arb_enqueue(exp, 1, (uint8_t)(ma & 0xFFU), mmu_rol8((uint8_t)(ma >> 8)));
            exp->mmu_diag_src  = 1;
            exp->smr_status |= 0x0008U;
            board_exp_raise_irq(exp, 1, 0);
        } else {
            exp->sag_ac  = ac;
            exp->sag_mlr = mlr;
            exp->sag_mpr = mpr;
            if (exp->sag_ac == exp->sag_mlr) {
                exp->smr_status |= 0x0008U;
                board_exp_raise_irq(exp, 1, 0);
            } else {
                exp->sag_read_pending = true;
                exp_sag_poll_read(exp);
            }
        }
    }

    /* Bit 11 (0x0800): SAG Write Digitizer / TBC */
    if (val & 0x0800U) {
        if (!normal_mode && (exp->wca_mode & 0x0004U) == 0) {
            uint16_t ma = (uint16_t)((((uint32_t)mpr << 4) + (uint32_t)ac) >> 1);
            mmu_arb_enqueue(exp, 1, (uint8_t)(ma & 0xFFU), mmu_rol8((uint8_t)(ma >> 8)));
            exp->mmu_diag_src = 1;
        }
        if (normal_mode && !wca_test_mode && exp->ipc) {
            uint16_t count = (uint16_t)(mlr - ac);
            if (count == 0) count = 1;
            if (count > IPC_FIFO_CAP) count = IPC_FIFO_CAP;
            for (uint16_t i = 0; i < count; i++) {
                uint32_t phys = exp_sag_phys_addr(mpr, (uint16_t)(ac + i));
                uint16_t w = (uint16_t)exp->ram[phys] | ((uint16_t)exp->ram[phys + 1] << 8);
                ipc_fifo_push(&exp->ipc->exp_to_tbc, w);
            }
            exp->ipc->tbc_packets_to_tbc++;
            exp->ipc->exp_irq_to_tbc = true;
        }
        exp->wca_regs[(0x1840U >> 1) & 63U] = mlr;
        exp->smr_status |= 0x0008U; /* SAG Done */
        board_exp_raise_irq(exp, 1, 0); /* Slave1 IR0 = INT 0x28 */
    }
}

static uint16_t exp_io_read16(void *ctx, uint16_t port) {
    board_exp_t *exp = (board_exp_t *)ctx;

    switch (port) {
    case 0x0A00: return exp->dsy_ipc_ctrl;
    case 0x0A08: return exp->adma_gcr;
    case 0x0A20: return exp->dsy_ipc_ext[0];
    case 0x0A22: return exp->dsy_ipc_ext[1];
    case 0x1000: return (uint16_t)(((uint16_t)exp->wca_comp_byte << 8) | exp->wca_status_lo);
    case 0x1002: return wca_adder_read(exp);
    case 0x1004: return exp->wca_comp_factor;
    case 0x1006: return exp->wca_offset;
    case 0x1860:
        exp_sag_poll_read(exp);
        return (uint16_t)((exp->smr_mode & 0x00E3U) | (exp->smr_status & 0x001CU));
    case 0x187E:
        if ((exp->wca_mode & 0x0001U) == 0) {
            if (exp->mmu_diag_src == 1) return 0x0001U; /* SAG active */
            if (exp->mmu_diag_src == 2) return 0x0040U; /* RAG active */
        }
        return 0x0000U;
    case 0x1900: return exp->wca_mode;
    case 0x1980: {
        if ((exp->wca_mode & 0x0001U) == 0 && exp->mmu_arb_cur < 5U) {
            uint8_t ma = (exp->mmu_diag_phase == 0)
                ? exp->mmu_arb_row[exp->mmu_arb_cur]
                : exp->mmu_arb_col[exp->mmu_arb_cur];
            /* Refresh address decrements by 1 after refresh clock pulses (E5121), not on 0-clock read (E5132) */
            if (exp->mmu_arb_cur == 0 && exp->mmu_diag_clk >= 1U) {
                ma = (uint8_t)(ma - 1U);
            }
            if (exp->mmu_diag_phase == 0) {
                exp->mmu_diag_phase = 1;
            } else {
                /* COL read completes this master's cycle; advance arbitrator to next pending master */
                exp->mmu_arb_mask &= (uint8_t)~(1U << exp->mmu_arb_cur);
                exp->mmu_arb_cur = 0xFFU;
                for (int i = 0; i < 5; i++) {
                    if (exp->mmu_arb_mask & (1U << i)) {
                        exp->mmu_arb_cur = (uint8_t)i;
                        break;
                    }
                }
                exp->mmu_diag_phase = 0;
            }
            return (uint16_t)((exp->sys_mem_cfg & 0xFF00U) | ma);
        }
        return exp->sys_mem_cfg;
    }
    case 0x3720: return exp->aux_irq_stat;
    case 0x3800: return exp->beeper_tone;
    default:
        break;
    }

    if (port >= 0x1000 && port < 0x1980) {
        return exp->wca_regs[(port >> 1) & 63U];
    }

    return (uint16_t)exp_io_read8(ctx, port);
}

static void exp_io_write16(void *ctx, uint16_t port, uint16_t val) {
    board_exp_t *exp = (board_exp_t *)ctx;

    switch (port) {
    case 0x0A00:
        exp->dsy_ipc_ctrl = val;
        if ((val & 0x02U) != 0) {
            exp_adma_exec_ch0(exp);
        } else {
            exp->pic[1].irr &= (uint8_t)~(1U << 6);
            pic_update_cascade(exp);
        }
        return;
    case 0x0A08:
        exp->adma_gcr = val;
        exp->pic[1].irr &= (uint8_t)~(1U << 6);
        pic_update_cascade(exp);
        return;
    case 0x0A20: exp->dsy_ipc_ext[0] = val; return;
    case 0x0A22: exp->dsy_ipc_ext[1] = val; return;
    case 0x1000: exp->wca_u724_mode = val; return;
    case 0x1002: wca_reset_state(exp); return;
    case 0x1004: exp->wca_comp_factor = val; return;
    case 0x1006: exp->wca_offset = val; return;
    case 0x1008: exp->wca_comp_min_sel = true; return;
    case 0x1860: exp_smr_write16(exp, val); return;
    case 0x1900: {
        uint16_t prev = exp->wca_mode;
        exp->wca_mode = val;
        if ((val & 0x0001U) != 0) {
            exp->mmu_diag_src = 0;
            exp->mmu_arb_mask = 0;
            exp->mmu_arb_cur  = 0xFFU;
        } else if ((prev & 0x0002U) == 0 && (val & 0x0002U) != 0) {
            /* Rising edge on diagnostic clock (0x1900 bit 1) */
            exp->mmu_arb_total_clk++;
            exp->mmu_diag_clk++;
        }
        return;
    }
    case 0x1980: exp_sys_mem_cfg_write16(exp, val); return;
    case 0x3720: exp->aux_irq_stat = val; return;
    case 0x3800: exp_write_beeper(exp, val); return;
    default:
        break;
    }

    if (port >= 0x1000 && port < 0x1980) {
        exp->wca_regs[(port >> 1) & 63U] = val;
        if ((exp->wca_mode & 0x0001U) == 0) {
            if (port == 0x1870U) {
                /* A15 MMU Refresh Address Register -> MA[7:0] (E5132 / E5121 prio 0) */
                uint8_t r = (uint8_t)(val & 0xFFU);
                mmu_arb_enqueue(exp, 0, r, r);
                exp->mmu_diag_src = 3;
            } else if (port >= 0x1800U && port <= 0x181CU) {
                /* A15 MMU RAG Pointer Register -> MA[15:8] (E5181 / E5121 prio 2) */
                mmu_arb_enqueue(exp, 2, 0x00U, mmu_rol8((uint8_t)(val & 0xFFU)));
                exp->mmu_diag_src = 2;
            }
        }
        return;
    }

    exp_io_write8(ctx, port, (uint8_t)(val & 0xFFU));
}

/* ============================================================================
 * Public EXP Board API
 * ============================================================================ */

void board_exp_init(board_exp_t *exp, ipc_bus_t *ipc) {
    memset(exp, 0, sizeof(*exp));
    exp->ipc          = ipc;
    if (ipc != NULL) {
        ipc->exp_wfm_ram  = &exp->ram[0x40000U];
        ipc->exp_wca_regs = exp->wca_regs;
    }
    exp->sys_mem_cfg  = 0x0100U; /* Expanded RAM */
    exp->diag_jumpers = 0x7FU;   /* Normal operation: NO internal jumpers installed */
    exp->temp_dac     = 0x00U;
    exp->temp_ambient = 0x70U;   /* ~28 C ambient temperature comparator threshold */

    x86_init(&exp->cpu, X86_MODEL_80286, true, "EXP");
    exp->cpu.bus_ctx     = exp;
    exp->cpu.mem_read8   = exp_mem_read8;
    exp->cpu.mem_write8  = exp_mem_write8;
    exp->cpu.mem_read16  = exp_mem_read16;
    exp->cpu.mem_write16 = exp_mem_write16;
    exp->cpu.io_read8    = exp_io_read8;
    exp->cpu.io_write8   = exp_io_write8;
    exp->cpu.io_read16   = exp_io_read16;
    exp->cpu.io_write16  = exp_io_write16;
    exp->cpu.irq_ack     = exp_irq_ack;

    pic_reset(&exp->pic[0], 0x20);
    pic_reset(&exp->pic[1], 0x28);
    pic_reset(&exp->pic[2], 0x38);
}

int board_exp_load_roms(board_exp_t *exp, const char *bank0_path, const char *bank1_path) {
    size_t len0 = 0, len1 = 0;
    if (emu_load_bin(bank0_path, exp->rom_bank0, EXP_ROM_BANK_SIZE, &len0) != 0) {
        return -1;
    }
    if (emu_load_bin(bank1_path, exp->rom_bank1, EXP_ROM_BANK_SIZE, &len1) != 0) {
        return -1;
    }
    exp->rom_loaded = true;
    EMU_INFO("EXP", "Loaded ROMs: bank0=%zu bytes, bank1=%zu bytes", len0, len1);
    return 0;
}

void board_exp_reset(board_exp_t *exp) {
    memset(exp->ram, 0, sizeof(exp->ram));
    memset(exp->ram_banks, 0, sizeof(exp->ram_banks));
    /* Battery-backed CMOS NVRAM confidence words (146-0055-00 Li battery healthy):
     *   NoBank NVRAM: 0x3C000 = 0xDEAD, 0x3C002 = 0x2152 (checked by E1711)
     *   Bank 0 NVRAM: ram_banks[0][0..3] = 0xDEAD, 0x2152 (checked by E1811) */
    exp->ram[0x3C000] = 0xADU; exp->ram[0x3C001] = 0xDEU;
    exp->ram[0x3C002] = 0x52U; exp->ram[0x3C003] = 0x21U;
    exp->ram_banks[0][0] = 0xADU; exp->ram_banks[0][1] = 0xDEU;
    exp->ram_banks[0][2] = 0x52U; exp->ram_banks[0][3] = 0x21U;
    exp->mmu_ctrl = 0x01U; /* Normal RAM bank 1 at 0x20000..0x2FFFF */

    pic_reset(&exp->pic[0], 0x20);
    pic_reset(&exp->pic[1], 0x28);
    pic_reset(&exp->pic[2], 0x38);

    memset(&exp->pit, 0, sizeof(exp->pit));
    memset(exp->k8279_disp, 0, sizeof(exp->k8279_disp));
    /* Sensor RAM idle state:
     *   Bytes 0..5 = 0x00 (no IR touchscreen beams broken; active-high)
     *   Bytes 6..7 = 0xFF (all 11 front-panel pushbuttons released; active-low) */
    memset(exp->k8279_sensor, 0, 6);
    exp->k8279_sensor[6]    = 0xFFU;
    exp->k8279_sensor[7]    = 0xFFU;
    exp->k8279_addr         = 0;
    exp->k8279_sensor_addr  = 0;
    exp->k8279_mode         = 0;
    exp->k8279_status       = 0;
    exp->k8279_auto_inc     = false;
    exp->k8279_read_sensor  = false;

    exp->fp_ctrl0           = 0;
    exp->fp_enc[0]          = 0;
    exp->fp_enc[1]          = 0;
    exp->fp_status          = 0;
    memset(exp->fp_led_ctrl, 0, sizeof(exp->fp_led_ctrl));
    exp->touch_active       = false;
    exp->touch_row          = -1;
    exp->touch_col          = -1;
    exp->fp_btn_mask        = 0;

    memset(&exp->duart, 0, sizeof(exp->duart));
    memset(&exp->gpib, 0, sizeof(exp->gpib));
    memset(exp->wca_regs, 0, sizeof(exp->wca_regs));
    exp->diag_ctrl_3200  = 0;
    exp->wait_diag_en    = 0;
    exp->sys_ctrl_8020   = 0;
    exp->wca_u724_mode   = 0;
    exp->wca_comp_factor = 0;
    exp->wca_offset      = 0;
    exp->wca_max_val     = 0;
    exp->wca_min_val     = 0;
    exp->wca_last_sample = 0;
    exp->wca_sample_cnt  = 0;
    exp->wca_comp_byte   = 0;
    exp->wca_status_lo   = 0;
    exp->wca_have_valid  = false;
    exp->wca_group_allnull = false;
    exp->wca_comp_min_sel  = false;
    exp->wca_mode        = 0;
    exp->mmu_diag_addr   = 0;
    exp->mmu_diag_phase  = 0;
    exp->mmu_diag_clk    = 0;
    exp->mmu_diag_src    = 0;
    exp->mmu_arb_mask    = 0;
    memset(exp->mmu_arb_row, 0, sizeof(exp->mmu_arb_row));
    memset(exp->mmu_arb_col, 0, sizeof(exp->mmu_arb_col));
    exp->mmu_arb_cur     = 0;
    exp->mmu_arb_total_clk = 0;
    exp->sys_mem_cfg     = 0x0100U;
    /* Preserve physical hardware jumpers (exp->diag_jumpers) across reset */
    exp->temp_dac        = 0x00U;
    exp->temp_ambient    = 0x70U;
    exp->diag_led        = 0;
    exp->beeper_tone          = 0;
    exp->beeper_active        = false;
    exp->beeper_freq_hz       = 0;
    exp->beeper_trigger_count = 0;
    exp->beeper_last_tone     = 0;
    exp->centronics_inte = false;
    exp->centronics_loop = false;
    exp->centronics_data = 0;
    exp->rtc_cyc_acc     = 0;
    exp->k8279_du_cyc    = 0;
    exp->fp_quad_prev    = 0;
    exp->aux_latch_3400  = 0x01U; /* IRDIS(L)=1: IR touchscreen LEDs enabled */
    memset(exp->aux_stat_3700, 0, sizeof(exp->aux_stat_3700));
    exp->aux_irq_stat    = 0;
    exp->aux_irq_ctrl    = 0;
    exp->dsy_ipc_ctrl    = 0;
    exp->adma_gcr        = 0;
    exp->dsy_ipc_ext[0]  = 0;
    exp->dsy_ipc_ext[1]  = 0;
    exp->smr_mode        = 0;
    exp->smr_status      = 0;
    exp->sag_read_pending  = false;
    exp->sag_ac            = 0;
    exp->sag_mlr           = 0;
    exp->sag_mpr           = 0;
    exp->sag_write_pending = false;
    exp->sag_w_ac          = 0;
    exp->sag_w_mlr         = 0;
    exp->sag_w_mpr         = 0;
    exp->sag_w_rem         = 0;

    exp->led_history_len   = 0;
    exp->reached_vrtx_init = false;
    exp->reached_vrtx_go   = false;
    exp->hit_panic         = false;
    exp->pit_tick_count    = 0;
    exp->rs232_tx_count    = 0;

    x86_reset(&exp->cpu);
}

int board_exp_step(board_exp_t *exp, int max_cycles) {
    int total = 0;
    while (total < max_cycles) {
        uint32_t pc = (((uint32_t)exp->cpu.sregs[X86_SEG_CS] << 4) + exp->cpu.ip) & 0xFFFFFU;

        /* Track fatal kernel_panic (EFEB:0000 = 0xEFEB0) and panic_report_internal_error (847E:0347 = 0x84B27 in Bank 1) */
        if (pc == 0xEFEB0U || (pc == 0x84B27U && (((exp->mmu_ctrl >> 2) & 3U) == 1U))) {
            if (!exp->hit_panic) {
                EMU_ERR("EXP", "Guest panic hit at %04X:%04X (phys %05X, BANK=%u, AX=%04X, BX=%04X, SS:SP=%04X:%04X)",
                        exp->cpu.sregs[X86_SEG_CS], exp->cpu.ip, pc,
                        (unsigned)((exp->mmu_ctrl >> 2) & 3U),
                        exp->cpu.regs[X86_REG_AX], exp->cpu.regs[X86_REG_BX],
                        exp->cpu.sregs[X86_SEG_SS], exp->cpu.regs[X86_REG_SP]);
            }
            exp->hit_panic = true;
        }

        /* Track VRTX milestones: INT 0x79 or VRTX code range 0xF37B0..0xF475F */
        if (pc >= 0xF37B0U && pc <= 0xF475FU) {
            exp->reached_vrtx_init = true;
        } else if (exp_mem_read8(exp, pc) == 0xCDU &&
                   exp_mem_read8(exp, (pc + 1U) & 0xFFFFFU) == 0x79U) {
            uint16_t ax = exp->cpu.regs[X86_REG_AX];
            exp->reached_vrtx_init = true;
            if (ax == 0x0031U) {
                exp->reached_vrtx_go = true;
            }
        }

        int cyc = x86_step(&exp->cpu);
        if (cyc <= 0) cyc = 1;

        pit_step(exp, cyc);

        /* Intel 8279 Display Unavailable (DU) clear countdown */
        if (exp->k8279_du_cyc > 0) {
            exp->k8279_du_cyc = (exp->k8279_du_cyc > (uint32_t)cyc) ? (exp->k8279_du_cyc - (uint32_t)cyc) : 0;
        }

        /* Real-Time Clock (0x3700 = 1/100s, 0x3706 = seconds) */
        exp->rtc_cyc_acc += (uint32_t)cyc;
        if (exp->rtc_cyc_acc >= 2000U) {
            exp->rtc_cyc_acc -= 2000U;
            exp->aux_stat_3700[0] = (uint8_t)((exp->aux_stat_3700[0] + 1U) % 100U);
            if (exp->aux_stat_3700[0] == 0) {
                exp->aux_stat_3700[3] = (uint8_t)((exp->aux_stat_3700[3] + 1U) % 60U);
            }
        }

        /* SCN2681 DUART loopback character delay (for baud-rate self-test E4521) */
        if (exp->duart.lb_pending) {
            if (exp->duart.lb_delay_cyc > (uint32_t)cyc) {
                exp->duart.lb_delay_cyc -= (uint32_t)cyc;
            } else {
                exp->duart.lb_pending = false;
                if (exp->duart.rx_count >= 3U) {
                    exp->duart.sr_err |= 0x10U;
                }
                if (exp->duart.rx_count < 256U) {
                    exp->duart.rx_buf[exp->duart.rx_tail] = exp->duart.lb_pending_ch;
                    exp->duart.rx_tail = (exp->duart.rx_tail + 1U) & 0xFFU;
                    exp->duart.rx_count++;
                }
                exp->duart.isr |= 0x02U;
                if ((exp->duart.imr & 0x02U) != 0) {
                    board_exp_raise_irq(exp, 2, 4);
                }
            }
        }

        /* Poll A15 MMU SAG Read Display & Display Talk Request (Slave1 IR2 / INT 0x2A) */
        exp_sag_poll_read(exp);

        total += cyc;
    }
    return total;
}

void board_exp_rs232_rx(board_exp_t *exp, uint8_t ch) {
    if (exp->duart.rx_count < sizeof(exp->duart.rx_buf)) {
        exp->duart.rx_buf[exp->duart.rx_tail] = ch;
        exp->duart.rx_tail = (exp->duart.rx_tail + 1U) & 0xFFU;
        exp->duart.rx_count++;
    }
    exp->duart.isr |= 0x02U; /* RxRDYA */
    if (exp->duart.imr & 0x02U) {
        board_exp_raise_irq(exp, 2, 4); /* Slave2 IR4 -> vector 0x3C */
    }
}

void board_exp_gpib_rx(board_exp_t *exp, uint8_t ch) {
    if (exp->gpib.rx_count < sizeof(exp->gpib.rx_buf)) {
        exp->gpib.rx_buf[exp->gpib.rx_tail] = ch;
        exp->gpib.rx_tail = (exp->gpib.rx_tail + 1U) & 0xFFU;
        exp->gpib.rx_count++;
    }
    exp->gpib.isr0 |= 0x20U; /* BI (Byte In) */
    if (exp->gpib.imr0 & 0x20U) {
        board_exp_raise_irq(exp, 2, 2); /* Slave2 IR2 -> vector 0x3A */
    }
}

/* ============================================================================
 * Front-Panel Hardware Input / LED Helpers
 *
 * Verified against re/exp/src/common/hw_drivers.c:
 *   - 8279 Sensor Matrix (cmd 0x50 -> 8 bytes @ 0x3300, IRQ = Master IR4 / INT 0x24):
 *       * 11 Front-Panel Buttons: bits 0x30..0x36 (byte 6), 0x38..0x3B (byte 7), active-low
 *       * 11x22 IR Touchscreen:   row bits 0x20..0x2A (row = 0x2A - bit),
 *                                 col bits 0x0A..0x1F (col = 0x1F - bit), active-high
 *   - 8279 Display RAM (cmd 0x90 -> 8 bytes @ 0x3300):
 *       * 8 Front-Panel LEDs mapped via F5F3:10FA = {0,1,2,3,4,7,5,6}
 *   - Rotary Encoders (0x202C / 0x202E, IRQ = Slave2 IR0 / INT 0x38):
 *       * 6-bit counters [0..63], signed wrap-around delta in [-32, +31]
 * ============================================================================ */

void board_exp_set_button(board_exp_t *exp, int btn_idx, bool pressed) {
    if (!exp || btn_idx < 0 || btn_idx >= EXP_FP_NUM_BUTTONS) return;

    /* Map btn_idx 0..10 to 8279 sensor bit index: 0..6 -> 0x30..0x36, 7..10 -> 0x38..0x3B */
    int bit_pos = (btn_idx < 7) ? (0x30 + btn_idx) : (0x38 + (btn_idx - 7));
    int byte_i  = bit_pos >> 3;
    uint8_t mask = (uint8_t)(1U << (bit_pos & 7));

    if (pressed) {
        exp->k8279_sensor[byte_i] &= (uint8_t)~mask; /* active-low */
        exp->fp_btn_mask |= (uint16_t)(1U << btn_idx);
    } else {
        exp->k8279_sensor[byte_i] |= mask;
        exp->fp_btn_mask &= (uint16_t)~(1U << btn_idx);
    }

    exp->k8279_status |= 0x01U; /* Sensor matrix change pending */
    board_exp_raise_irq(exp, 0, 4); /* Master IR4 -> INT 0x24 */
}

void board_exp_set_touch(board_exp_t *exp, bool active, int row, int col) {
    if (!exp) return;

    /* Clear all IR touchscreen beam bits (bytes 0..5) */
    memset(exp->k8279_sensor, 0, 6);

    if (active) {
        if (row < 0) row = 0;
        if (row >= EXP_TOUCH_ROWS) row = EXP_TOUCH_ROWS - 1;
        if (col < 0) col = 0;
        if (col >= EXP_TOUCH_COLS) col = EXP_TOUCH_COLS - 1;

        /* Firmware decodes row = 0x2A - bit (0x20..0x2A), col = 0x1F - bit (0x0A..0x1F) */
        int row_bit = 0x2A - row;
        int col_bit = 0x1F - col;

        exp->k8279_sensor[row_bit >> 3] |= (uint8_t)(1U << (row_bit & 7));
        exp->k8279_sensor[col_bit >> 3] |= (uint8_t)(1U << (col_bit & 7));

        exp->touch_active = true;
        exp->touch_row    = row;
        exp->touch_col    = col;

        /* Mirror touch coordinates into Aux status registers (0x3700/0x3706/0x3720) */
        exp->aux_stat_3700[0] = (uint8_t)(((row & 0x0FU) << 4) | (col & 0x0FU));
        exp->aux_stat_3700[3] = (uint8_t)(0x80U | (col & 0x1FU));
        exp->aux_irq_stat    |= 0x08U;
    } else {
        exp->touch_active = false;
        exp->touch_row    = -1;
        exp->touch_col    = -1;
        exp->aux_stat_3700[3] &= (uint8_t)~0x80U;
        exp->aux_irq_stat     &= (uint16_t)~0x08U;
    }

    exp->k8279_status |= 0x01U;
    board_exp_raise_irq(exp, 0, 4); /* Master IR4 -> INT 0x24 */
}

void board_exp_turn_knob(board_exp_t *exp, int knob_idx, int delta) {
    if (!exp || knob_idx < 0 || knob_idx > 1 || delta == 0) return;

    int cur = (int)(exp->fp_enc[knob_idx] & 0x3FU);
    int nxt = (cur + delta) & 0x3F;
    exp->fp_enc[knob_idx] = (uint8_t)nxt;

    /* Raise Slave2 IR0 (INT 0x38 -> front_panel_knob_isr @ F736:0000) */
    board_exp_raise_irq(exp, 2, 0);
}

uint8_t board_exp_get_8279_leds(const board_exp_t *exp) {
    if (!exp) return 0;
    /* Empirically verified against live EXP firmware k8279_disp[0]:
     *   bit 0 (0x01) = WAVEFORM, bit 1 (0x02) = TRIGGER, bit 2 (0x04) = MEASURE,
     *   bit 3 (0x08) = STORE/RECALL, bit 4 (0x10) = ENHANCED ACCURACY,
     *   bit 5 (0x20) = TOUCH PANEL ON, bit 7 (0x80) = UTILITY */
    static const uint8_t led_bit[8] = { 0, 1, 2, 3, 4, 5, 7, 6 };
    uint8_t raw = exp->k8279_disp[0];
    uint8_t out = 0;
    for (int i = 0; i < 8; i++) {
        if (raw & (1U << led_bit[i])) {
            out |= (uint8_t)(1U << i);
        }
    }
    return out;
}
