#include "board_dsy.h"
#include "emu_common.h"
#include <string.h>

/* ============================================================================
 * DSY Hardware Helpers:
 *   - 80186 Timer 0/1 External Clock pulse (driven by U600 Diag Mux 0x0101)
 *   - Waveform Data Buffer (U622) + Attribute Encoder (U533D/U632/U635) on 0x0202
 *   - Video DRAM Address Mux Diagnostic Readback (0x0101=0x83/0x87 -> 0x0280/0x0300)
 *   - VRS Generation & Control Gate Array (U125) serial capture on MUART Port 1/2
 * ============================================================================ */

static void dsy_pulse_ext_timer(board_dsy_t *dsy, int idx, uint32_t pulses) {
    i186_timer_t *t = &dsy->pcb.timers[idx];
    /* Clock Timer 0/1 only when EN (bit 15) and EXT (bit 2) are both set */
    if ((t->con & 0x8004U) != 0x8004U || pulses == 0) return;
    t->cnt = (uint16_t)(t->cnt + pulses);
}

static uint16_t dsy_transform_wfm_word(uint16_t raw, uint8_t ctrl1) {
    /* 0x8000 is the empty/blanking sample sentinel -> Trace Plane idle 0x1000 */
    if (raw == 0x8000U) {
        return 0x1000U;
    }
    /* Signed 16-bit -> unsigned offset-binary */
    uint16_t u = (uint16_t)(raw ^ 0x8000U);
    /* CTRL1 bit 6 (0x40) selects half-scale (>>8) vs full-scale 9-bit Y (>>7) */
    uint16_t y = (ctrl1 & 0x40U) ? ((u >> 8) & 0x00FFU) : ((u >> 7) & 0x01FFU);
    /* Overrange (+FS 0x7FFF -> bit 11) and Underrange (-FS 0x8001 -> bit 10) */
    uint16_t flags = 0;
    if (raw == 0x7FFFU) flags |= 0x0800U;
    if (raw == 0x8001U) flags |= 0x0400U;
    /* Attribute Encoder: CTRL1[2:0] -> color bits [15:13], CTRL1[3] -> bit 9 */
    uint16_t attr = (uint16_t)(((uint16_t)(ctrl1 & 0x07U) << 13) |
                               ((uint16_t)(ctrl1 & 0x08U) << 6));
    return (uint16_t)(y | flags | attr);
}

static uint16_t dsy_read_addr_mux(const board_dsy_t *dsy, uint16_t port) {
    if (dsy->diag_addr_is_mpu) {
        /* MPU Bit Plane / Trace Plane DRAM RAS/CAS address mux */
        uint16_t a = dsy->diag_mpu_addr;
        if (port == 0x0280U) {
            return (uint16_t)((((a >> 2) & 0x00FFU) << 8) | ((a >> 10) & 0x003FU));
        } else {
            return (uint16_t)((((a >> 2) & 0x000FU) << 12) |
                              (((a >> 12) & 0x000FU) << 8) |
                              ((a >> 6) & 0x003FU));
        }
    } else {
        /* CRTC Start Address (R12:R13, 14-bit MA) DRAM address mux */
        uint16_t ma = (uint16_t)((((uint16_t)(dsy->crtc_regs[12] & 0x3FU)) << 8) |
                                 (uint16_t)dsy->crtc_regs[13]);
        if (port == 0x0280U) {
            uint16_t hi = (uint16_t)((ma >> 8) & 0x003FU);
            return (uint16_t)((((ma >> 1) & 0x001FU) << 8) |
                              ((hi & 0x0001U) << 15) |
                              hi | (hi >> 1));
        } else {
            return (uint16_t)(((ma & 0x000FU) << 8) | ((ma >> 8) & 0x003FU));
        }
    }
}

static void dsy_vrs_capture(board_dsy_t *dsy) {
    /* Decode 12-bit VRS capture configuration shifted in via F20C:0273 */
    uint16_t s = dsy->vrs_cfg_shift;
    uint8_t arg2 = (uint8_t)(((s >> 11) & 1U) |
                             (((s >> 10) & 1U) << 1) |
                             (((s >> 9) & 1U) << 2) |
                             (((s >> 8) & 1U) << 3));
    uint16_t y_start = (uint16_t)(((s >> 2) & 0x003FU) << 3);
    uint8_t chan = (uint8_t)(s & 0x0003U); /* 1=bit2, 2=bit1, 3=bit0 */

    /* Column 512 (0x200): Trace Plane 0x0800 + t*0x1000, Bit Planes 0xC000 + ((144 + y_start)>>3) */
    uint16_t mins[9], maxs[9];
    for (int t = 0; t < 9; t++) {
        uint32_t off = 0x0800U + (uint32_t)t * 0x1000U;
        mins[t] = (uint16_t)dsy->traceplane[off] | ((uint16_t)dsy->traceplane[off + 1] << 8);
        maxs[t] = (uint16_t)dsy->traceplane[off + 2] | ((uint16_t)dsy->traceplane[off + 3] << 8);
    }

    uint32_t bp_off = 0xC000U + ((((uint32_t)144U + y_start) >> 3) & 0xFFFEU);
    uint16_t bp2 = 0, bp1 = 0;
    if (bp_off + 1U < DSY_MCS_BANK_SIZE) {
        bp2 = (uint16_t)dsy->bitplane2[bp_off] | ((uint16_t)dsy->bitplane2[bp_off + 1] << 8);
        bp1 = (uint16_t)dsy->bitplane1[bp_off] | ((uint16_t)dsy->bitplane1[bp_off + 1] << 8);
    }

    bool dual_axis = (dsy->ctrl1 & 0x40U) != 0;
    uint16_t clip_min = mins[8] & 0x01FFU;
    uint16_t clip_max = maxs[8] & 0x01FFU;
    uint16_t out_word = 0;

    for (int p = 0; p < 16; p++) {
        uint16_t y = (uint16_t)(y_start + (uint16_t)p);
        uint8_t vrs_raw = 0;
        bool clipped = ((clip_min != 0 || clip_max != 0) && y < clip_min);
        if (!clipped) {
            for (int t = 0; t < 8; t++) {
                uint16_t mn = mins[t];
                uint16_t mx = maxs[t];
                /* Suppress trace if any attribute/range/empty flag bits [12:9] are set */
                if (((mn | mx) & 0x1E00U) != 0) continue;
                uint16_t ymin = mn & 0x01FFU;
                uint16_t ymax = mx & 0x01FFU;
                /* Dual-axis mode prevents traces from crossing the y=256 boundary */
                if (dual_axis && ((ymin & 0x0100U) != (y & 0x0100U))) continue;
                if (y >= ymin && y <= ymax) {
                    uint8_t col = (uint8_t)((mn >> 13) & 0x07U);
                    if (col > vrs_raw) vrs_raw = col;
                }
            }
        }
        /* Apply 24-bit Color Map (MSB 3 bits = color 0, LSB 3 bits = color 7) */
        uint8_t vrs_out = (uint8_t)((dsy->vrs_cmap >> ((7U - vrs_raw) * 3U)) & 0x07U);
        uint8_t b2 = (uint8_t)((bp2 >> (15 - p)) & 1U);
        uint8_t b1 = (uint8_t)((bp1 >> (15 - p)) & 1U);
        uint8_t out_px;
        if (arg2 == 7U) {
            out_px = vrs_out;
        } else if (arg2 == 8U) {
            out_px = (uint8_t)((b2 << 2) | (b1 << 1));
        } else {
            if (b2 && b1)      out_px = vrs_out;
            else if (b2)       out_px = 4U;
            else if (b1)       out_px = 2U;
            else               out_px = 6U;
        }
        uint8_t bit = 0;
        if (chan == 1U)      bit = (out_px >> 2) & 1U;
        else if (chan == 2U) bit = (out_px >> 1) & 1U;
        else if (chan == 3U) bit = (out_px >> 0) & 1U;
        out_word = (uint16_t)((out_word << 1) | bit);
    }
    dsy->vrs_out_reg = out_word;
}

static void dsy_on_mem_access(board_dsy_t *dsy, uint32_t addr) {
    addr &= 0xFFFFFU;
    uint8_t mux = (uint8_t)(dsy->diag_latch >> 8);
    if (addr >= 0x50000U && addr < 0x60000U) {
        if (mux == 0xB3U) dsy_pulse_ext_timer(dsy, 1, 1); /* B1LE (Bit Plane 2) */
        if (dsy->diag_addr_mux_en && mux == 0x87U) {
            dsy->diag_addr_is_mpu = true;
            dsy->diag_mpu_addr = (uint16_t)(addr - 0x50000U);
        }
    } else if (addr >= 0x60000U && addr < 0x70000U) {
        if (mux == 0xA3U) dsy_pulse_ext_timer(dsy, 1, 1); /* B2HE (Bit Plane 1) */
    } else if (addr >= 0x70000U && addr < 0x80000U) {
        if (mux == 0xC3U) dsy_pulse_ext_timer(dsy, 1, 1); /* V0LE (Trace Plane) */
    }
}

/* ============================================================================
 * DSY Memory Bus (20-bit Real Mode)
 *   0x00000..0x0FFFF : 64 KiB SRAM
 *   0x40000..0x4FFFF : 64 KiB MCS0
 *   0x50000..0x5FFFF : 64 KiB Bit Plane 2 (fb_dirty on write)
 *   0x60000..0x6FFFF : 64 KiB Bit Plane 1 (fb_dirty on write)
 *   0x70000..0x7FFFF : 64 KiB Trace Plane (fb_dirty on write)
 *   0xE0000..0xFFFFF : 128 KiB ROM
 * ============================================================================ */

static uint8_t dsy_mem_read8_raw(board_dsy_t *dsy, uint32_t addr) {
    addr &= 0xFFFFFU;

    if (addr < DSY_SRAM_SIZE) {
        return dsy->sram[addr];
    }
    if (addr >= 0x40000U && addr < 0x50000U) {
        return dsy->mcs0[addr - 0x40000U];
    }
    if (addr >= 0x50000U && addr < 0x60000U) {
        return dsy->bitplane2[addr - 0x50000U];
    }
    if (addr >= 0x60000U && addr < 0x70000U) {
        return dsy->bitplane1[addr - 0x60000U];
    }
    if (addr >= 0x70000U && addr < 0x80000U) {
        return dsy->traceplane[addr - 0x70000U];
    }
    if (addr >= 0xE0000U) {
        return dsy->rom[addr - 0xE0000U];
    }
    return 0xFF;
}

static void dsy_mem_write8_raw(board_dsy_t *dsy, uint32_t addr, uint8_t val) {
    addr &= 0xFFFFFU;

    if (addr < DSY_SRAM_SIZE) {
        dsy->sram[addr] = val;
    } else if (addr >= 0x40000U && addr < 0x50000U) {
        dsy->mcs0[addr - 0x40000U] = val;
    } else if (addr >= 0x50000U && addr < 0x60000U) {
        dsy->bitplane2[addr - 0x50000U] = val;
        dsy->fb_dirty = true;
    } else if (addr >= 0x60000U && addr < 0x70000U) {
        dsy->bitplane1[addr - 0x60000U] = val;
        dsy->fb_dirty = true;
    } else if (addr >= 0x70000U && addr < 0x80000U) {
        dsy->traceplane[addr - 0x70000U] = val;
        dsy->fb_dirty = true;
    }
}

static uint8_t dsy_mem_read8(void *ctx, uint32_t addr) {
    board_dsy_t *dsy = (board_dsy_t *)ctx;
    dsy_on_mem_access(dsy, addr);
    return dsy_mem_read8_raw(dsy, addr);
}

static void dsy_mem_write8(void *ctx, uint32_t addr, uint8_t val) {
    board_dsy_t *dsy = (board_dsy_t *)ctx;
    dsy_on_mem_access(dsy, addr);
    dsy_mem_write8_raw(dsy, addr, val);
}

static uint16_t dsy_mem_read16(void *ctx, uint32_t addr) {
    board_dsy_t *dsy = (board_dsy_t *)ctx;
    dsy_on_mem_access(dsy, addr);
    uint16_t lo = dsy_mem_read8_raw(dsy, addr);
    uint16_t hi = dsy_mem_read8_raw(dsy, (addr + 1U) & 0xFFFFFU);
    return (uint16_t)(lo | (hi << 8));
}

static void dsy_mem_write16(void *ctx, uint32_t addr, uint16_t val) {
    board_dsy_t *dsy = (board_dsy_t *)ctx;
    dsy_on_mem_access(dsy, addr);
    dsy_mem_write8_raw(dsy, addr, (uint8_t)(val & 0xFFU));
    dsy_mem_write8_raw(dsy, (addr + 1U) & 0xFFFFFU, (uint8_t)(val >> 8));
}

/* ============================================================================
 * DSY I/O Space (80186 PCB + PCS0..PCS6)
 * ============================================================================ */

static void dsy_record_diag(board_dsy_t *dsy, uint16_t val) {
    uint8_t hi = (uint8_t)(val >> 8);
    if (hi == 0x83U) {
        dsy->diag_addr_mux_en = true;
        dsy->diag_addr_is_mpu = false;
    } else if (hi == 0x87U) {
        dsy->diag_addr_mux_en = true;
    } else {
        dsy->diag_addr_mux_en = false;
    }
    if (val != dsy->diag_latch) {
        dsy->diag_latch = val;
        if (dsy->diag_history_len < 64U) {
            dsy->diag_history[dsy->diag_history_len++] = val;
        }
    }
}

static void dsy_write_ctrl2(board_dsy_t *dsy, uint8_t val) {
    uint8_t old = dsy->ctrl2;
    uint8_t data_bit = (uint8_t)(val & 0x01U);

    /* Bit 1 (BRITE CLK): rising edge shifts bit 0 into 8-bit CRT intensity DAC */
    if (!(old & 0x02U) && (val & 0x02U)) {
        dsy->serial_shift_reg = (dsy->serial_shift_reg << 1) | (uint32_t)data_bit;
        dsy->serial_shift_bits++;
        if ((dsy->serial_shift_bits & 7U) == 0) {
            uint8_t dac = (uint8_t)(dsy->serial_shift_reg & 0xFFU);
            if (dac >= 0x20U) {
                dsy->crt_intensity = dac;
            }
        }
    }
    /* Bit 2 (COLOR CLK): rising edge shifts bit 0 LSB-first into 24-bit U125 Color Map */
    if (!(old & 0x04U) && (val & 0x04U)) {
        dsy->vrs_cmap = (dsy->vrs_cmap >> 1) | ((uint32_t)data_bit << 23);
    }
    /* Bit 3 (VRS IN CLK): rising edge shifts bit 0 into 12-bit U125 VRS capture config */
    if (!(old & 0x08U) && (val & 0x08U)) {
        dsy->vrs_cfg_shift = (uint16_t)(((dsy->vrs_cfg_shift << 1) | data_bit) & 0x0FFFU);
        if (dsy->vrs_cfg_bits < 12U) dsy->vrs_cfg_bits++;
    }
    /* Bit 5 (VRS GATE): rising edge captures 16-pixel video slice into U125 output shift reg */
    if (!(old & 0x20U) && (val & 0x20U)) {
        dsy_vrs_capture(dsy);
    }
    /* Bit 6 (VRS OUT CLK): rising edge advances U125 16-bit serial output shift reg */
    if (!(old & 0x40U) && (val & 0x40U)) {
        dsy->vrs_out_reg = (uint16_t)(dsy->vrs_out_reg << 1);
    }

    dsy->ctrl2 = val;
    dsy->vid_regs[0x12 >> 1] = val;
}

static uint8_t dsy_read_ctrl1(const board_dsy_t *dsy) {
    /* MUART Port 1 bit 5 (0x20) is DATA IN from U125 VRS output shift register MSB */
    uint8_t v = (uint8_t)(dsy->ctrl1 & (uint8_t)~0x20U);
    if (dsy->vrs_out_reg & 0x8000U) {
        v |= 0x20U;
    }
    return v;
}

static void dsy_step_raster(board_dsy_t *dsy, uint32_t cyc);

static uint8_t dsy_io_read8(void *ctx, uint16_t port) {
    board_dsy_t *dsy = (board_dsy_t *)ctx;
    uint8_t off = 0;

    if (i186_pcb_match_io(&dsy->pcb, port, &off)) {
        return i186_pcb_read8(&dsy->pcb, off);
    }

    /* PCS0 (0x0000..0x001F): Video timing & control registers */
    if (port <= 0x001FU) {
        if (port == 0x0010U) return dsy_read_ctrl1(dsy);
        if (port == 0x0012U) return dsy->ctrl2;
        uint16_t w = dsy->vid_regs[(port >> 1) & 0x0FU];
        return (port & 1U) ? (uint8_t)(w >> 8) : (uint8_t)(w & 0xFFU);
    }

    /* PCS1 (0x0080/0x0082): MC6845 CRTC (PACS=0x003B: 3 WS + external READY sync) */
    if (port == 0x0080U) {
        dsy_step_raster(dsy, 32U);
        return dsy->vsync_active ? 0x20U : 0x00U;
    }
    if (port == 0x0082U) {
        return dsy->crtc_regs[dsy->crtc_idx & 0x1FU];
    }

    /* PCS2 (0x0100/0x0101): Diagnostic Latch */
    if (port == 0x0100U) return (uint8_t)(dsy->diag_latch & 0xFFU);
    if (port == 0x0101U) return (uint8_t)(dsy->diag_latch >> 8);

    /* PCS3 (0x0192..0x019F): Color Map LUT */
    if (port >= 0x0192U && port <= 0x019FU) {
        uint16_t w = dsy->cmap_lut[((port - 0x0192U) >> 1) & 0x07U];
        return (port & 1U) ? (uint8_t)(w >> 8) : (uint8_t)(w & 0xFFU);
    }

    /* PCS4: IBCS Command (0x0200) & Waveform (0x0202) ports */
    if (port == 0x0200U || port == 0x0202U) {
        if (port == 0x0200U) dsy->diag_addr_mux_en = false;
        uint16_t v = 0;
        if ((dsy->ctrl2 & 0x10U) == 0) {
            v = dsy->ibcs_last_cmd;
        } else if (dsy->ipc) {
            ipc_fifo_pop(&dsy->ipc->exp_to_dsy, &v);
        }
        if (port == 0x0202U) {
            v = dsy_transform_wfm_word(v, dsy->ctrl1);
        }
        return (uint8_t)(v & 0xFFU);
    }
    /* PCS5 (0x0280) & PCS6 (0x0300): Diagnostic Address Mux Readback / IBCS Status */
    if (port == 0x0280U) {
        if (dsy->diag_addr_mux_en) {
            return (uint8_t)(dsy_read_addr_mux(dsy, 0x0280U) & 0xFFU);
        }
        return (uint8_t)(dsy->ibcs_last_cmd & 0xFFU);
    }
    if (port == 0x0300U) {
        if (dsy->diag_addr_mux_en) {
            return (uint8_t)(dsy_read_addr_mux(dsy, 0x0300U) & 0xFFU);
        }
        uint16_t st = dsy->ibcs_status;
        if (dsy->ipc && ipc_fifo_count(&dsy->ipc->exp_to_dsy) > 0) {
            st |= 0x0001U;
        }
        return (uint8_t)(st & 0xFFU);
    }

    return 0x00;
}

static void dsy_io_write8(void *ctx, uint16_t port, uint8_t val) {
    board_dsy_t *dsy = (board_dsy_t *)ctx;
    uint8_t off = 0;

    if (i186_pcb_match_io(&dsy->pcb, port, &off)) {
        i186_pcb_write8(&dsy->pcb, off, val);
        return;
    }

    /* PCS0 (0x0000..0x001F) */
    if (port <= 0x001FU) {
        if (port == 0x0010U) {
            dsy->ctrl1 = val;
            dsy->vid_regs[0x10 >> 1] = val;
            return;
        }
        if (port == 0x0012U) {
            dsy_write_ctrl2(dsy, val);
            return;
        }
        uint16_t *r = &dsy->vid_regs[(port >> 1) & 0x0FU];
        if (port & 1U) {
            *r = (uint16_t)((*r & 0x00FFU) | ((uint16_t)val << 8));
        } else {
            *r = (uint16_t)((*r & 0xFF00U) | val);
        }
        return;
    }

    /* PCS1 (0x0080/0x0082): MC6845 CRTC */
    if (port == 0x0080U) {
        if ((uint8_t)(dsy->diag_latch >> 8) == 0x93U) {
            dsy_pulse_ext_timer(dsy, 1, 1); /* CRTC R/W strobe */
        }
        dsy->crtc_idx = (uint8_t)(val & 0x1FU);
        return;
    }
    if (port == 0x0082U) {
        if ((uint8_t)(dsy->diag_latch >> 8) == 0x93U) {
            dsy_pulse_ext_timer(dsy, 1, 1); /* CRTC R/W strobe */
        }
        dsy->crtc_regs[dsy->crtc_idx & 0x1FU] = val;
        return;
    }

    /* PCS2 (0x0100/0x0101): Diagnostic Latch */
    if (port == 0x0100U) {
        dsy_record_diag(dsy, (uint16_t)((dsy->diag_latch & 0xFF00U) | val));
        return;
    }
    if (port == 0x0101U) {
        dsy_record_diag(dsy, (uint16_t)((dsy->diag_latch & 0x00FFU) | ((uint16_t)val << 8)));
        return;
    }

    /* PCS3 (0x0192..0x019F): Color Map LUT */
    if (port >= 0x0192U && port <= 0x019FU) {
        uint16_t *r = &dsy->cmap_lut[((port - 0x0192U) >> 1) & 0x07U];
        if (port & 1U) {
            *r = (uint16_t)((*r & 0x00FFU) | ((uint16_t)val << 8));
        } else {
            *r = (uint16_t)((*r & 0xFF00U) | val);
        }
        return;
    }

    /* PCS4..6: IBCS ports (DSY_CTRL2 bit 4 = LOOPBACKEN(L), active-low) */
    if (port == 0x0200U || port == 0x0202U || port == 0x0280U) {
        dsy->ibcs_last_cmd = val;
        if ((dsy->ctrl2 & 0x10U) != 0 && dsy->ipc) {
            ipc_fifo_push(&dsy->ipc->dsy_to_exp, (uint16_t)val);
            dsy->ipc->dsy_packets_to_exp++;
            dsy->ipc->dsy_irq_to_exp = true;
        }
        return;
    }
    if (port == 0x0300U) {
        dsy->ibcs_status = (uint16_t)((dsy->ibcs_status & 0xFF00U) | val);
    }
}

static uint16_t dsy_io_read16(void *ctx, uint16_t port) {
    board_dsy_t *dsy = (board_dsy_t *)ctx;
    uint8_t off = 0;

    if (i186_pcb_match_io(&dsy->pcb, port, &off)) {
        return i186_pcb_read16(&dsy->pcb, off);
    }

    if (port <= 0x001EU) {
        if (port == 0x0010U) return dsy_read_ctrl1(dsy);
        if (port == 0x0012U) return dsy->ctrl2;
        return dsy->vid_regs[(port >> 1) & 0x0FU];
    }
    if (port == 0x0080U) {
        dsy_step_raster(dsy, 32U);
        return dsy->vsync_active ? 0x0020U : 0x0000U;
    }
    if (port == 0x0082U) {
        return dsy->crtc_regs[dsy->crtc_idx & 0x1FU];
    }
    if (port == 0x0100U) {
        return dsy->diag_latch;
    }
    if (port >= 0x0192U && port <= 0x019EU) {
        return dsy->cmap_lut[((port - 0x0192U) >> 1) & 0x07U];
    }
    /* PCS4: IBCS Command (0x0200) & Waveform Data Buffer + Attr Encoder (0x0202) */
    if (port == 0x0200U || port == 0x0202U) {
        if (port == 0x0200U) dsy->diag_addr_mux_en = false;
        uint16_t v = 0;
        if ((dsy->ctrl2 & 0x10U) == 0) {
            if (dsy->ibcs_loop_count > 0) {
                v = dsy->ibcs_loop_fifo[dsy->ibcs_loop_head];
                dsy->ibcs_loop_head = (uint8_t)((dsy->ibcs_loop_head + 1U) & 63U);
                dsy->ibcs_loop_count--;
            } else {
                v = dsy->ibcs_last_cmd;
            }
        } else if (dsy->ipc) {
            ipc_fifo_pop(&dsy->ipc->exp_to_dsy, &v);
        }
        if (port == 0x0202U) {
            v = dsy_transform_wfm_word(v, dsy->ctrl1);
        }
        return v;
    }
    /* PCS5 (0x0280): Diagnostic Address Mux readback (does not pop IBCS FIFO) */
    if (port == 0x0280U) {
        if (dsy->diag_addr_mux_en) {
            return dsy_read_addr_mux(dsy, 0x0280U);
        }
        return dsy->ibcs_last_cmd;
    }
    /* PCS6 (0x0300): Diagnostic Address Mux readback or IBCS Status */
    if (port == 0x0300U) {
        if (dsy->diag_addr_mux_en) {
            return dsy_read_addr_mux(dsy, 0x0300U);
        }
        uint16_t st = dsy->ibcs_status;
        if (dsy->ipc && ipc_fifo_count(&dsy->ipc->exp_to_dsy) > 0) {
            st |= 0x0001U;
        }
        return st;
    }

    return (uint16_t)dsy_io_read8(ctx, port);
}

static void dsy_io_write16(void *ctx, uint16_t port, uint16_t val) {
    board_dsy_t *dsy = (board_dsy_t *)ctx;
    uint8_t off = 0;

    if (i186_pcb_match_io(&dsy->pcb, port, &off)) {
        i186_pcb_write16(&dsy->pcb, off, val);
        return;
    }

    if (port <= 0x001EU) {
        if (port == 0x0010U) {
            dsy->ctrl1 = (uint8_t)(val & 0xFFU);
            dsy->vid_regs[0x10 >> 1] = val;
            return;
        }
        if (port == 0x0012U) {
            dsy_write_ctrl2(dsy, (uint8_t)(val & 0xFFU));
            return;
        }
        dsy->vid_regs[(port >> 1) & 0x0FU] = val;
        return;
    }
    if (port == 0x0080U) {
        if ((uint8_t)(dsy->diag_latch >> 8) == 0x93U) {
            dsy_pulse_ext_timer(dsy, 1, 1); /* CRTC R/W strobe */
        }
        dsy->crtc_idx = (uint8_t)(val & 0x1FU);
        return;
    }
    if (port == 0x0082U) {
        if ((uint8_t)(dsy->diag_latch >> 8) == 0x93U) {
            dsy_pulse_ext_timer(dsy, 1, 1); /* CRTC R/W strobe */
        }
        dsy->crtc_regs[dsy->crtc_idx & 0x1FU] = (uint8_t)(val & 0xFFU);
        return;
    }
    if (port == 0x0100U) {
        dsy_record_diag(dsy, val);
        return;
    }
    if (port >= 0x0192U && port <= 0x019EU) {
        dsy->cmap_lut[((port - 0x0192U) >> 1) & 0x07U] = val;
        return;
    }
    if (port == 0x0200U || port == 0x0202U || port == 0x0280U) {
        dsy->ibcs_last_cmd = val;
        if ((dsy->ctrl2 & 0x10U) == 0) {
            if (dsy->ibcs_loop_count < 64U) {
                dsy->ibcs_loop_fifo[dsy->ibcs_loop_tail] = val;
                dsy->ibcs_loop_tail = (uint8_t)((dsy->ibcs_loop_tail + 1U) & 63U);
                dsy->ibcs_loop_count++;
            }
        } else if (dsy->ipc) {
            ipc_fifo_push(&dsy->ipc->dsy_to_exp, val);
            dsy->ipc->dsy_packets_to_exp++;
            dsy->ipc->dsy_irq_to_exp = true;
        }
        return;
    }
    if (port == 0x0300U) {
        dsy->ibcs_status = val;
        return;
    }

    dsy_io_write8(ctx, port, (uint8_t)(val & 0xFFU));
}

static int dsy_irq_ack(void *ctx) {
    board_dsy_t *dsy = (board_dsy_t *)ctx;
    return i186_pcb_irq_ack(&dsy->pcb);
}

/* ============================================================================
 * Public DSY Board API
 * ============================================================================ */

void board_dsy_init(board_dsy_t *dsy, ipc_bus_t *ipc) {
    memset(dsy, 0, sizeof(*dsy));
    dsy->ipc = ipc;

    x86_init(&dsy->cpu, X86_MODEL_80186, false, "DSY");
    dsy->cpu.bus_ctx     = dsy;
    dsy->cpu.mem_read8   = dsy_mem_read8;
    dsy->cpu.mem_write8  = dsy_mem_write8;
    dsy->cpu.mem_read16  = dsy_mem_read16;
    dsy->cpu.mem_write16 = dsy_mem_write16;
    dsy->cpu.io_read8    = dsy_io_read8;
    dsy->cpu.io_write8   = dsy_io_write8;
    dsy->cpu.io_read16   = dsy_io_read16;
    dsy->cpu.io_write16  = dsy_io_write16;
    dsy->cpu.irq_ack     = dsy_irq_ack;

    i186_pcb_init(&dsy->pcb);
    dsy->pcb.bus_ctx     = dsy;
    dsy->pcb.mem_read8   = dsy_mem_read8;
    dsy->pcb.mem_write8  = dsy_mem_write8;
    dsy->pcb.mem_read16  = dsy_mem_read16;
    dsy->pcb.mem_write16 = dsy_mem_write16;
    dsy->pcb.io_read8    = dsy_io_read8;
    dsy->pcb.io_write8   = dsy_io_write8;
    dsy->pcb.io_read16   = dsy_io_read16;
    dsy->pcb.io_write16  = dsy_io_write16;
}

int board_dsy_load_rom(board_dsy_t *dsy, const char *rom_path) {
    size_t len = 0;
    if (emu_load_bin(rom_path, dsy->rom, DSY_ROM_SIZE, &len) != 0) {
        return -1;
    }
    dsy->rom_loaded = true;
    EMU_INFO("DSY", "Loaded ROM: %zu bytes", len);
    return 0;
}

void board_dsy_reset(board_dsy_t *dsy) {
    memset(dsy->sram, 0, sizeof(dsy->sram));
    memset(dsy->mcs0, 0, sizeof(dsy->mcs0));
    memset(dsy->bitplane2, 0, sizeof(dsy->bitplane2));
    memset(dsy->bitplane1, 0, sizeof(dsy->bitplane1));
    memset(dsy->traceplane, 0, sizeof(dsy->traceplane));

    memset(dsy->vid_regs, 0, sizeof(dsy->vid_regs));
    dsy->ctrl1             = 0;
    dsy->ctrl2             = 0;
    dsy->serial_shift_reg  = 0;
    dsy->serial_shift_bits = 0;
    dsy->crt_intensity     = 224;

    dsy->vrs_cmap          = 0x053977U; /* Default identity color map */
    dsy->vrs_cfg_shift     = 0;
    dsy->vrs_cfg_bits      = 0;
    dsy->vrs_out_reg       = 0;

    dsy->crtc_idx         = 0;
    memset(dsy->crtc_regs, 0, sizeof(dsy->crtc_regs));
    dsy->raster_cycle_acc = 0;
    dsy->tclk_acc         = 0;
    dsy->vsync_active     = false;
    dsy->vsync_count      = 0;

    dsy->diag_latch       = 0;
    dsy->diag_history_len = 0;
    dsy->diag_addr_mux_en = false;
    dsy->diag_addr_is_mpu = false;
    dsy->diag_mpu_addr    = 0;
    memset(dsy->cmap_lut, 0, sizeof(dsy->cmap_lut));
    dsy->ibcs_status      = 0;
    dsy->ibcs_last_cmd    = 0;
    dsy->ibcs_loop_head   = 0;
    dsy->ibcs_loop_tail   = 0;
    dsy->ibcs_loop_count  = 0;

    dsy->reached_c_post  = false;
    dsy->reached_dsymain = false;
    dsy->fb_dirty        = false;

    i186_pcb_reset(&dsy->pcb);
    x86_reset(&dsy->cpu);
}

/* Real MC6845/HD6345 CRTC raster geometry on 8 MHz 80186 (boot_ffc0.asm):
 *   R0=0x37: 56 chars/scanline x 4 CPU cycles/char = 224 cycles/scanline
 *   R1=0x2C: Active H-display = 44 chars = 176 cycles/scanline
 *   R4=0x24 (37 rows) x R9=0x0F (16 lines/row) + R5=0x08 (8 adjust lines) = 600 scanlines/frame
 *   600 scanlines x 224 cycles = 134400 cycles/frame (~59.52 Hz)
 *   R6=0x23: Active V-display = 35 rows = 560 scanlines; VBlank/VSync: scanlines 560..599 */
#define DSY_LINE_CYCLES   224U
#define DSY_HACTIVE_CYC   176U
#define DSY_VACTIVE_LINES 560U
#define DSY_TOTAL_LINES   600U
#define DSY_FRAME_CYCLES  (DSY_TOTAL_LINES * DSY_LINE_CYCLES) /* 134400 */

static void dsy_step_raster(board_dsy_t *dsy, uint32_t cyc) {
    uint8_t mux = (uint8_t)(dsy->diag_latch >> 8);
    uint32_t prev_pos = dsy->raster_cycle_acc;
    uint32_t new_pos = prev_pos + cyc;

    /* Periodic CLK/16 (500 kHz) and CLK/32 (250 kHz) signals routed to Timer 0 via U600 */
    uint32_t tclk_prev = dsy->tclk_acc;
    uint32_t tclk_new = tclk_prev + cyc;
    uint32_t ticks16 = (tclk_new >> 4) - (tclk_prev >> 4);
    uint32_t ticks32 = (tclk_new >> 5) - (tclk_prev >> 5);
    dsy->tclk_acc = tclk_new;

    if (ticks16 > 0) {
        if (mux == 0x8BU || mux == 0xBBU || mux == 0xCBU) {
            /* Trace CAS (0x8B), ACCLK (0xBB), Trace RAS (0xCB): 500 kHz (CLK/16) */
            dsy_pulse_ext_timer(dsy, 0, ticks16);
        } else if (mux == 0x9BU) {
            /* BSRLOAD (0x9B): CLK/16 gated by horizontal active display (44/56 chars) */
            for (uint32_t t = 0; t < ticks16; t++) {
                uint32_t sample_pos = (prev_pos + ((t + 1U) << 4)) % DSY_LINE_CYCLES;
                if (sample_pos < DSY_HACTIVE_CYC) {
                    dsy_pulse_ext_timer(dsy, 0, 1);
                }
            }
        }
    }
    if (ticks32 > 0 && mux == 0xABU) {
        /* Bit1 CAS (0xAB): 250 kHz (CLK/32) */
        dsy_pulse_ext_timer(dsy, 0, ticks32);
    }

    /* Scanline-rate signals routed to Timer 1 via U600 */
    uint32_t prev_line = prev_pos / DSY_LINE_CYCLES;
    uint32_t new_line  = new_pos / DSY_LINE_CYCLES;
    if (new_line > prev_line) {
        for (uint32_t ln = prev_line; ln < new_line; ln++) {
            uint32_t cur_ln = ln % DSY_TOTAL_LINES;
            if (mux == 0xD3U) {
                /* Crastersync: 1 pulse per scanline (224 cycles) */
                dsy_pulse_ext_timer(dsy, 1, 1);
            } else if (mux == 0xF3U && cur_ln < DSY_VACTIVE_LINES) {
                /* Dispen: 1 pulse per active display scanline (560/592) */
                dsy_pulse_ext_timer(dsy, 1, 1);
            }
        }
    }

    /* Frame-rate VSync & Cfieldsync */
    while (new_pos >= DSY_FRAME_CYCLES) {
        new_pos -= DSY_FRAME_CYCLES;
        dsy->vsync_count++;
        if (mux == 0xE3U) {
            /* Cfieldsync: 1 pulse per frame (592 scanlines) */
            dsy_pulse_ext_timer(dsy, 1, 1);
        }
    }
    dsy->raster_cycle_acc = new_pos;
    dsy->vsync_active = (new_pos >= (DSY_VACTIVE_LINES * DSY_LINE_CYCLES));
}

int board_dsy_step(board_dsy_t *dsy, int max_cycles) {
    int total = 0;
    while (total < max_cycles) {
        /* Track boot milestones */
        uint16_t cs = dsy->cpu.sregs[X86_SEG_CS];
        if (cs == 0xF12CU) dsy->reached_c_post  = true;
        if (cs == 0xE841U) dsy->reached_dsymain = true;

        /* Drive DMA0 DRQ when EXP->DSY FIFO (or local loopback FIFO when LOOPBACKEN(L)=0) has data */
        bool rx_drq = ((dsy->ctrl2 & 0x10U) == 0)
            ? (dsy->ibcs_loop_count > 0)
            : ((dsy->ipc != NULL) && (ipc_fifo_count(&dsy->ipc->exp_to_dsy) > 0));
        bool tx_drq = ((dsy->ctrl2 & 0x10U) == 0)
            ? (dsy->ibcs_loop_count < 64U)
            : ((dsy->ipc == NULL) || (ipc_fifo_count(&dsy->ipc->dsy_to_exp) < IPC_FIFO_CAP));
        i186_pcb_set_drq(&dsy->pcb, 0, rx_drq);
        i186_pcb_set_drq(&dsy->pcb, 1, tx_drq);

        int cyc = x86_step(&dsy->cpu);
        if (cyc <= 0) cyc = 1;

        i186_pcb_step(&dsy->pcb, cyc);
        dsy_step_raster(dsy, (uint32_t)cyc);

        total += cyc;
    }
    return total;
}
