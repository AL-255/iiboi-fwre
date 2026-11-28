#include "board_dsy.h"
#include "emu_common.h"
#include <string.h>

/* ============================================================================
 * DSY Memory Bus (20-bit Real Mode)
 *   0x00000..0x0FFFF : 64 KiB SRAM
 *   0x40000..0x4FFFF : 64 KiB MCS0
 *   0x50000..0x5FFFF : 64 KiB Bit Plane 2 (fb_dirty on write)
 *   0x60000..0x6FFFF : 64 KiB Bit Plane 1 (fb_dirty on write)
 *   0x70000..0x7FFFF : 64 KiB Trace Plane (fb_dirty on write)
 *   0xE0000..0xFFFFF : 128 KiB ROM
 * ============================================================================ */

static uint8_t dsy_mem_read8(void *ctx, uint32_t addr) {
    board_dsy_t *dsy = (board_dsy_t *)ctx;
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

static void dsy_mem_write8(void *ctx, uint32_t addr, uint8_t val) {
    board_dsy_t *dsy = (board_dsy_t *)ctx;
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

static uint16_t dsy_mem_read16(void *ctx, uint32_t addr) {
    uint16_t lo = dsy_mem_read8(ctx, addr);
    uint16_t hi = dsy_mem_read8(ctx, (addr + 1U) & 0xFFFFFU);
    return (uint16_t)(lo | (hi << 8));
}

static void dsy_mem_write16(void *ctx, uint32_t addr, uint16_t val) {
    dsy_mem_write8(ctx, addr, (uint8_t)(val & 0xFFU));
    dsy_mem_write8(ctx, (addr + 1U) & 0xFFFFFU, (uint8_t)(val >> 8));
}

/* ============================================================================
 * DSY I/O Space (80186 PCB + PCS0..PCS6)
 * ============================================================================ */

static void dsy_record_diag(board_dsy_t *dsy, uint16_t val) {
    if (val != dsy->diag_latch) {
        dsy->diag_latch = val;
        if (dsy->diag_history_len < 64U) {
            dsy->diag_history[dsy->diag_history_len++] = val;
        }
    }
}

static void dsy_write_ctrl2(board_dsy_t *dsy, uint8_t val) {
    uint8_t old = dsy->ctrl2;
    /* Rising edge on bit 1 (SCLK) shifts bit 0 (SDATA) into serial_shift_reg */
    if (!(old & 0x02U) && (val & 0x02U)) {
        dsy->serial_shift_reg = (dsy->serial_shift_reg << 1) | (uint32_t)(val & 0x01U);
        dsy->serial_shift_bits++;
    }
    /* Rising edge on bit 2 (STROBE) latches 8-bit CRT intensity DAC */
    if (!(old & 0x04U) && (val & 0x04U)) {
        uint8_t dac = (uint8_t)(dsy->serial_shift_reg & 0xFFU);
        if (dac >= 0x20U) {
            dsy->crt_intensity = dac;
        }
    }
    dsy->ctrl2 = val;
    dsy->vid_regs[0x12 >> 1] = val;
}

static uint8_t dsy_io_read8(void *ctx, uint16_t port) {
    board_dsy_t *dsy = (board_dsy_t *)ctx;
    uint8_t off = 0;

    if (i186_pcb_match_io(&dsy->pcb, port, &off)) {
        return i186_pcb_read8(&dsy->pcb, off);
    }

    /* PCS0 (0x0000..0x001F): Video timing & control registers */
    if (port <= 0x001FU) {
        if (port == 0x0010U) return dsy->ctrl1;
        if (port == 0x0012U) return dsy->ctrl2;
        uint16_t w = dsy->vid_regs[(port >> 1) & 0x0FU];
        return (port & 1U) ? (uint8_t)(w >> 8) : (uint8_t)(w & 0xFFU);
    }

    /* PCS1 (0x0080/0x0082): MC6845 CRTC */
    if (port == 0x0080U) {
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

    /* PCS4..6: IBCS ports (DSY_CTRL2 bit 4 = LOOPBACKEN(L), active-low) */
    if (port == 0x0200U || port == 0x0202U || port == 0x0280U) {
        if ((dsy->ctrl2 & 0x10U) == 0) {
            return (uint8_t)(dsy->ibcs_last_cmd & 0xFFU);
        }
        uint16_t v = 0;
        if (dsy->ipc) ipc_fifo_pop(&dsy->ipc->exp_to_dsy, &v);
        return (uint8_t)(v & 0xFFU);
    }
    if (port == 0x0300U) {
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
        dsy->crtc_idx = (uint8_t)(val & 0x1FU);
        return;
    }
    if (port == 0x0082U) {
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
        if (port == 0x0010U) return dsy->ctrl1;
        if (port == 0x0012U) return dsy->ctrl2;
        return dsy->vid_regs[(port >> 1) & 0x0FU];
    }
    if (port == 0x0080U) {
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
    if (port == 0x0200U || port == 0x0202U || port == 0x0280U) {
        if ((dsy->ctrl2 & 0x10U) == 0) {
            if (dsy->ibcs_loop_count > 0) {
                uint16_t v = dsy->ibcs_loop_fifo[dsy->ibcs_loop_head];
                dsy->ibcs_loop_head = (uint8_t)((dsy->ibcs_loop_head + 1U) & 63U);
                dsy->ibcs_loop_count--;
                return v;
            }
            return dsy->ibcs_last_cmd;
        }
        uint16_t v = 0;
        if (dsy->ipc) ipc_fifo_pop(&dsy->ipc->exp_to_dsy, &v);
        return v;
    }
    if (port == 0x0300U) {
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
        dsy->crtc_idx = (uint8_t)(val & 0x1FU);
        return;
    }
    if (port == 0x0082U) {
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

    dsy->crtc_idx        = 0;
    memset(dsy->crtc_regs, 0, sizeof(dsy->crtc_regs));
    dsy->vsync_cycle_acc = 0;
    dsy->vsync_active    = false;
    dsy->vsync_count     = 0;

    dsy->diag_latch       = 0;
    dsy->diag_history_len = 0;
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

        /* Periodic VSync pulse: active for 2000 cycles every 100000 cycles (~60 Hz) */
        dsy->vsync_cycle_acc += (uint32_t)cyc;
        if (dsy->vsync_cycle_acc >= 100000U) {
            dsy->vsync_cycle_acc -= 100000U;
            dsy->vsync_count++;
        }
        dsy->vsync_active = (dsy->vsync_cycle_acc < 2000U);

        total += cyc;
    }
    return total;
}
