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

static uint16_t tbc_pcs0_read16(board_tbc_t *tbc, uint32_t off) {
    uint32_t idx = (off >> 1) & 63U;
    switch (off & 0x7EU) {
    case 0x10U:
        /* exec_ctrl_sts: always report EXEC_TX_READY (bit 10) and ADC_BUSY=0 (bit 12) */
        return (uint16_t)((tbc->pcs0[idx] | 0x0400U) & (uint16_t)~0x1000U);
    case 0x1EU:
        /* corct_data / DMA1 ack */
        return tbc->corct_table[tbc->pcs0[0x18U >> 1] & 0xFFU];
    case 0x2CU:
        /* ramp_dac_adc: return midscale 0x0200 on read */
        return 0x0200U;
    default:
        return tbc->pcs0[idx];
    }
}

static void tbc_pcs0_write16(board_tbc_t *tbc, uint32_t off, uint16_t val) {
    uint32_t idx = (off >> 1) & 63U;
    tbc->pcs0[idx] = val;

    switch (off & 0x7EU) {
    case 0x1AU:
        /* diag_leds */
        tbc_record_led(tbc, val);
        break;
    case 0x1EU:
        /* corct_data: write into correction table at corct_addr */
        tbc->corct_table[tbc->pcs0[0x18U >> 1] & 0xFFU] = (uint16_t)(val & 0x0FFFU);
        break;
    case 0x40U:
        /* corct_wr_strobe: latch corct_data into correction table */
        tbc->corct_table[tbc->pcs0[0x18U >> 1] & 0xFFU] =
            (uint16_t)(tbc->pcs0[0x1EU >> 1] & 0x0FFFU);
        break;
    default:
        break;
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
        return tbc->ram20[addr - 0x20000U];
    }
    if (addr >= 0x30000U && addr < 0x30080U) {
        uint16_t w = tbc_pcs0_read16(tbc, addr - 0x30000U);
        return (addr & 1U) ? (uint8_t)(w >> 8) : (uint8_t)(w & 0xFFU);
    }
    if (addr >= 0x30200U && addr < 0x30300U) {
        uint16_t w = tbc->arb_regs[((addr - 0x30200U) >> 1) & 127U];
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
        tbc->ram20[addr - 0x20000U] = val;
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
        uint16_t *r = &tbc->arb_regs[((addr - 0x30200U) >> 1) & 127U];
        if (addr & 1U) {
            *r = (uint16_t)((*r & 0x00FFU) | ((uint16_t)val << 8));
        } else {
            *r = (uint16_t)((*r & 0xFF00U) | val);
        }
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
        return tbc->arb_regs[((addr - 0x30200U) >> 1) & 127U];
    }
    if (addr == 0x38000U || addr == 0x38002U) {
        /* Exec FIFO: read from IPC if data available, otherwise fallback to mcs_ram for POST loopback */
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
        i186_pcb_write16(&tbc->pcb, off, val);
        return;
    }

    if (addr >= 0x30000U && addr < 0x30080U) {
        tbc_pcs0_write16(tbc, addr - 0x30000U, val);
        return;
    }
    if (addr >= 0x30200U && addr < 0x30300U) {
        tbc->arb_regs[((addr - 0x30200U) >> 1) & 127U] = val;
        return;
    }
    if (addr == 0x38000U || addr == 0x38002U) {
        /* Mirror to mcs_ram for POST loopback and forward to IPC */
        tbc->mcs_ram[addr - 0x38000U]     = (uint8_t)(val & 0xFFU);
        tbc->mcs_ram[addr - 0x38000U + 1] = (uint8_t)(val >> 8);
        if (tbc->ipc) {
            ipc_fifo_push(&tbc->ipc->tbc_to_exp, val);
            tbc->ipc->tbc_packets_to_exp++;
            tbc->ipc->tbc_irq_to_exp = true;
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
    memset(tbc->arb_regs, 0, sizeof(tbc->arb_regs));

    tbc->diag_leds       = 0;
    tbc->led_history_len = 0;

    tbc->pcb_relocated   = false;
    tbc->reached_c_post  = false;
    tbc->reached_oper_fw = false;

    i186_pcb_reset(&tbc->pcb);
    x86_reset(&tbc->cpu);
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

        /* Drive DMA0 DRQ when EXP->TBC FIFO has data; DMA1 DRQ when ready to TX */
        bool rx_drq = (tbc->ipc != NULL) && (ipc_fifo_count(&tbc->ipc->exp_to_tbc) > 0);
        bool tx_drq = (tbc->ipc == NULL) || (ipc_fifo_count(&tbc->ipc->tbc_to_exp) < IPC_FIFO_CAP);
        i186_pcb_set_drq(&tbc->pcb, 0, rx_drq);
        i186_pcb_set_drq(&tbc->pcb, 1, tx_drq);

        int cyc = x86_step(&tbc->cpu);
        if (cyc <= 0) cyc = 1;

        i186_pcb_step(&tbc->pcb, cyc);

        total += cyc;
    }
    return total;
}
