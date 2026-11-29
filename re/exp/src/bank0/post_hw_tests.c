/**
 * @file post_hw_tests.c
 * @brief Tektronix 11801 Executive Processor — Bank 0 POST & Extended Hardware
 *        Self-Tests (ROM 0x82B50..0x8D200, U240/U230 Mem Xpn).
 *
 * Reconstructed from Ghidra headless decompilation of exp_bank0_80286.bin
 * (Intel 80286 real mode, Intel iC-86 large-model C).
 *
 * Covers:
 *  - Diagnostic graphics / delay utilities (82B5, 831E)
 *  - Siemens SAB82258A ADMA GCR (0x0A08) & Ch0 Command Block test (84F4 -> INT 0x2E)
 *  - Intel 8279 front-panel Sensor Matrix / Display RAM test (8558 -> INT 0x24)
 *  - VLSI VF4157RC SDI ASIC knob quadrature reset/test clock (8674, 87DF -> INT 0x2C)
 *  - Intel 8255A Centronics PC4 loopback & INTEA test (8887 -> INT 0x26)
 *  - Signetics SCN2681 RS-232 DUART 3-byte RX FIFO overrun & baud loopback (88C9 -> INT 0x3C)
 *  - A15 MMU Gate Array U210 & A16 WCA compressor/adder/arbitrator tests (894C, 8C55, 8CF6)
 */

#include <stdint.h>
#include <stdbool.h>
#include "../include/hw_regs.h"

/* ============================================================================
 * External Common-ROM I/O & RTOS Wrappers (Segment 0xE000 / 0xF000)
 * ============================================================================
 * In Bank 0, Ghidra sees calls to E000:07C0..0800 which are the bank-safe
 * diagnostic I/O wrappers in Common ROM:
 *   E000:07C0 = diag_inw(port, &val)
 *   E000:07D0 = diag_outw(port, val)
 *   E000:07E0 = diag_inb(port, &val)
 *   E000:07F0 = diag_outb(port, val)
 *   E000:0800 = diag_inb_ext(port, &val)
 */
extern void     diag_inw(uint16_t port, uint16_t *out_val);      /* E000:07C0 */
extern void     diag_outw(uint16_t port, uint16_t val);          /* E000:07D0 */
extern void     diag_inb(uint16_t port, uint8_t *out_val);       /* E000:07E0 */
extern void     diag_outb(uint16_t port, uint8_t val);           /* E000:07F0 */
extern void     diag_inb_ext(uint16_t port, uint8_t *out_val);   /* E000:0800 */
extern void    *diag_get_wca_buf(void);                          /* F000:2B50 */

/* Diagnostic Display Drawing Primitives (Bank 0) */
extern void     diag_draw_rect(const void *rect_params);         /* 93DE:0000 */
extern void     diag_draw_line(const void *line_params);         /* 93FB:0000 */
extern void     diag_draw_text_box(const void *text_params);     /* 9420:0000 */

/* ============================================================================
 * Diagnostic Result & Hardware Test Structures
 * ============================================================================ */

/** Generic hardware test failure/result descriptor passed to POST routines */
typedef struct {
    uint8_t  status_char;   /* +0x00: '0' (0x30) = PASS, '1' (0x31) = FAIL */
    uint16_t port_addr;     /* +0x01: failing I/O port or register address */
    uint16_t sub_code;      /* +0x03: test sub-index / address high */
    uint16_t expected;      /* +0x05: expected value */
    uint16_t pad;           /* +0x07 */
    uint16_t actual;        /* +0x09: actual value read back */
} hw_test_result_t;

/** Diagnostic display line draw command packet (12 bytes) */
typedef struct {
    uint16_t opcode;        /* 0x000B = vector line draw */
    int16_t  x0;
    int16_t  y0;
    int16_t  x1;
    int16_t  y1;
    uint16_t color;
} diag_line_cmd_t;

/** Diagnostic display rectangle fill/clear packet (10 bytes) */
typedef struct {
    uint16_t x0;
    uint16_t y0;
    uint16_t x1;            /* 0x227 = 551 (display width - 1) */
    uint16_t y1;            /* 0x2BF = 703 (display height - 1) */
    uint16_t color;
} diag_rect_cmd_t;

/** Diagnostic DMA descriptor placed at physical 0x30000 (3000:0000) */
typedef struct {
    uint16_t cmd_magic;     /* 0xC8DD */
    uint16_t src_off;       /* 0x0020 */
    uint16_t src_len;       /* 0x0013 */
    uint16_t dst_off;       /* 0x0040 */
    uint16_t dst_len;       /* 0x0013 */
    uint16_t count;         /* 0x0010 */
    uint16_t reserved0;     /* 0x0000 */
    uint16_t reserved1;     /* 0x0000 */
    uint16_t flags;         /* 0x0401 */
} diag_dma_desc_t;

/* Bank 0 Diagnostic Globals */
static uint16_t g_diag_fg_color;            /* 8000:02DC */
static volatile int16_t g_diag_abort_flag;  /* 8000:0072 (0xFF = running) */
static volatile uint16_t g_wca_tx_busy;     /* 8000:00CC */
static const uint16_t g_wca_irq_bit_tbl[12] = {
    0x0001, 0x0002, 0x0004, 0x0008, 0x0010, 0x0020,
    0x0040, 0x0080, 0x0100, 0x0200, 0x0400, 0x0800
};                                          /* 8000:0168 */

/* ============================================================================
 * 1. Diagnostic Graphics & Busy-Wait Timing Utilities (82B5, 831E)
 * ============================================================================ */

/**
 * @brief Draw a list of closed polygons for front-panel / touch-panel tests.
 * @address 82B5:0000 (phys 0x82B50, 11 callers)
 *
 * Each polygon is a list of (x, y) int16_t pairs terminated when a vertex
 * matches the starting vertex; the entire list is terminated by x == -1.
 */
void diag_draw_polygons(const int16_t *poly_pts, int16_t offset_x, int16_t offset_y)
{
    diag_line_cmd_t cmd;
    cmd.opcode = 0x000B;
    cmd.color  = g_diag_fg_color;

    while (*poly_pts != -1) {
        int16_t start_x = poly_pts[0];
        int16_t start_y = poly_pts[1];
        cmd.x0 = (int16_t)(offset_x + start_x);
        cmd.y0 = (int16_t)(offset_y + start_y);

        const int16_t *cur = poly_pts;
        do {
            cur += 2;
            cmd.x1 = (int16_t)(offset_x + cur[0]);
            cmd.y1 = (int16_t)(offset_y + cur[1]);
            diag_draw_line(&cmd);
            cmd.x0 = cmd.x1;
            cmd.y0 = cmd.y1;
        } while (cur[0] != start_x || cur[1] != start_y);

        poly_pts = cur + 2;
    }
}

/**
 * @brief Clear the full 552x704 diagnostic display area.
 * @address 82B5:009D (phys 0x82BED, 7 callers)
 */
void diag_clear_screen(void)
{
    diag_rect_cmd_t rect = { 0, 0, 0x0227, 0x02BF, g_diag_fg_color };
    diag_draw_rect(&rect);
}

/**
 * @brief Mask Slave1 PIC (IR3..IR7) and clear the diagnostic display.
 * @address 82B5:00D6 (phys 0x82C26, 7 callers)
 */
void diag_prepare_screen(void)
{
    diag_outb(IO_PIC_SLAVE1_DATA, 0xF8U);
    diag_clear_screen();
}

/**
 * @brief Interruptible delay loop (exits early if g_diag_abort_flag != 0xFF).
 * @address 831E:0000 (phys 0x831E0, 14 callers)
 */
void diag_delay_abortable(uint16_t count)
{
    for (uint32_t i = 0; i < (uint32_t)count; i++) {
        if (g_diag_abort_flag != 0x00FF) {
            return;
        }
    }
}

/**
 * @brief Unconditional busy-wait delay loop.
 * @address 831E:003F (phys 0x8321F, 37 callers)
 */
void diag_delay_spin(uint16_t count)
{
    for (volatile uint32_t i = 0; i < (uint32_t)count; i++) {
        /* calibrated CPU spin */
    }
}

/* ============================================================================
 * 2. Siemens SAB82258A ADMA GCR & Ch0 Command Block Self-Tests (84F4)
 * ============================================================================ */

/**
 * @brief Test Siemens SAB82258A ADMA General Control Register (GCR) at port 0x0A08.
 * @address 84F4:0000 (phys 0x84F40, 2 callers)
 *
 * Writes 0x7F01 to IO_ADMA_GCR / IO_DSY_IPC_DATA (0x0A08) and verifies exact readback.
 */
void post_test_dsy_ipc_reg(hw_test_result_t *res)
{
    uint16_t readback = 0;

    res->port_addr   = IO_DSY_IPC_DATA;
    res->sub_code    = 0;
    res->expected    = 0x7F01U;
    res->actual      = 0x7F01U;
    res->status_char = '0'; /* PASS */

    diag_outw(IO_DSY_IPC_DATA, 0x7F01U);
    diag_inw(IO_DSY_IPC_DATA, &readback);
    if (readback != 0x7F01U) {
        res->actual      = readback;
        res->status_char = '1'; /* FAIL */
    }
}

/**
 * @brief Prepare 82258A ADMA Ch0 Command Block & loopback buffers in Low RAM (3000:0000).
 * @address 84F4:005A (phys 0x84F9A, 2 callers)
 *
 * Populates a 5-word walking-bit pattern (0xAAAA, 0xCCCC, 0xF0F0, 0xFF00,
 * 0x5555) at 3000:0020 and initializes the destination buffer at 3000:0040
 * with 0x8000 sentinels, headed by an 82258A Ch0 Command Block at 3000:0000
 * (pointed to by CPR0 0x0A20/0x0A22; started via GMR 0x0A00 bit 1 -> INT 0x2E).
 */
void post_init_dma_test_buffers(void)
{
    static const uint16_t test_patterns[5] = {
        0xAAAAU, 0xCCCCU, 0xF0F0U, 0xFF00U, 0x5555U
    };

    volatile diag_dma_desc_t *desc = (volatile diag_dma_desc_t *)0x30000UL;
    desc->cmd_magic = 0xC8DDU;
    desc->src_off   = 0x0020U;
    desc->src_len   = 0x0013U;
    desc->dst_off   = 0x0040U;
    desc->dst_len   = 0x0013U;
    desc->count     = 0x0010U;
    desc->reserved0 = 0x0000U;
    desc->reserved1 = 0x0000U;
    desc->flags     = 0x0401U;

    volatile uint16_t *src = (volatile uint16_t *)0x30020UL;
    volatile uint16_t *dst = (volatile uint16_t *)0x30040UL;
    for (int i = 0; i < 5; i++) {
        src[i] = test_patterns[i];
        dst[i] = 0x8000U;
    }
}

/* ============================================================================
 * 3. Intel 8279 Front-Panel Controller & Knob/LED Tests (8558, 8674, 87DF)
 * ============================================================================ */

/**
 * @brief Drain Intel 8279 FIFO and verify Master PIC IR4 interrupt clears.
 * @address 8558:0000 (phys 0x85580, 10 callers)
 *
 * Issues 8279 Read FIFO RAM command (0x50), reads 8 bytes from IO_8279_DATA
 * (0x3300), issues Clear/End-Interrupt (0xE0), then polls Master PIC IRR
 * (command 0x0A -> read 0x0900) until bit 4 (IR4) is deasserted.
 */
void post_test_8279_fifo_drain(uint16_t *fifo_out)
{
    uint8_t pic_irr = 0;

    do {
        diag_outb(IO_8279_CMD_STAT, 0x50U); /* Read FIFO/Sensor RAM */
        for (int i = 0; i < 8; i++) {
            uint8_t b = 0;
            diag_delay_spin(0x00FFU);
            diag_inb_ext(IO_8279_DATA, &b);
            fifo_out[i] = b;
        }
        diag_outb(IO_8279_CMD_STAT, 0xE0U); /* End Interrupt / Error Mode */
        diag_delay_spin(0x1000U);

        diag_outb(IO_PIC_MASTER_CMD, 0x0AU); /* OCW3: Read IRR */
        diag_inb(IO_PIC_MASTER_CMD, &pic_irr);
    } while ((pic_irr & 0x10U) != 0);
}

/**
 * @brief Pulse VF4157RC SDI ASIC quadrature counter reset strobe (port 0x2028 bit 1).
 * @address 8674:0000 (phys 0x86740, 3 callers)
 *
 * Presets both 6-bit knob quadrature counters (0x202C/0x202E) to 0x3F and
 * clears bit 0 of SDI status register (0x2030).
 */
void fp_ctrl_pulse_reset(void)
{
    diag_outb(IO_FP_CTRL_0, 0x02U);
    diag_outb(IO_FP_CTRL_0, 0x00U);
}

/**
 * @brief Drive 5-step VF4157RC SDI diagnostic quadrature test clock on 0x203A.
 * @address 8674:0038 (phys 0x86778, 5 callers)
 *
 * Bits [7:5] drive synthetic quadrature transitions into both 6-bit knob
 * counters (0x202C/0x202E): 0xC0 -> 0x80 completes 1 forward step (decrement),
 * 0xA0 -> 0x80 completes 1 reverse step (increment). Writing bit 0 of 0x203C
 * asserts Slave1 IR4 (INT 0x2C).
 */
void fp_led_walk_sequence(int16_t cycles)
{
    static const uint8_t seq[5] = { 0x80U, 0xA0U, 0xE0U, 0xC0U, 0x80U };

    for (int16_t c = 0; c < cycles; c++) {
        for (int i = 0; i < 5; i++) {
            diag_outb(IO_FP_LED_CTRL_1, seq[i]);
        }
    }
}

/**
 * @brief Initialize Front-Panel LED control latches to diagnostic idle state.
 * @address 87DF:0000 (phys 0x87DF0, 1 caller)
 */
void fp_diag_led_init(void)
{
    diag_outb(IO_FP_LED_CTRL_0, 0x38U);
    diag_outb(IO_FP_LED_CTRL_2, 0x00U);
    diag_outb(IO_FP_LED_CTRL_1, 0x00U);
}

/**
 * @brief Probe Front-Panel status register (0x2030) and enable LED bank.
 * @address 87DF:0047 (phys 0x87E37, 1 caller)
 */
void fp_diag_led_probe(void)
{
    uint8_t status = 0;

    diag_outb(IO_FP_LED_CTRL_0, 0x3CU);
    diag_inb_ext(IO_FP_STATUS, &status);
    diag_outb(IO_FP_LED_CTRL_0, 0x04U);
    diag_outb(IO_FP_LED_CTRL_2, 0x0EU);
    diag_outb(IO_FP_LED_CTRL_1, 0x00U);
}

/* ============================================================================
 * 4. Centronics Printer & SCN2681 RS-232 DUART Self-Tests (8887, 88C9)
 * ============================================================================ */

/**
 * @brief Poll Intel 8255A Centronics parallel port loopback handshake (0x6202..0x6206).
 * @address 8887:0210 (phys 0x88A80, 7 callers)
 *
 * Uses 8255A BSR control on 0x6206 (PC4 0x08/0x09 = active-low Port A->Port B
 * loopback, PC6 0x0C/0x0D = INTEA Master IR6 INT 0x26 enable; 0x6206 access
 * generates 4 wait-state pulses into PIT Ch2 when 0x8004[0] & 0x3200[6] set).
 * Toggles STROBE (0x0B -> 0x0A on 0x6206) and waits up to 3840 iterations for
 * status nibble (IO_CENTRONICS_STAT & 0xF0) == 0x30 and auxiliary loopback bit
 * (IO_CENTRONICS_IN2 & 0x08) == 0x08.
 *
 * @return true if loopback handshake succeeded before timeout.
 */
bool post_test_centronics_loopback(void)
{
    uint8_t stat = 0;
    uint8_t in2  = 0;

    for (int16_t timeout = 0x0F00; timeout != 0; timeout--) {
        diag_outb(IO_CENTRONICS_CTRL, 0x0BU);
        diag_outb(IO_CENTRONICS_CTRL, 0x0AU);
        diag_inb(IO_CENTRONICS_STAT, &stat);
        diag_inb(IO_CENTRONICS_IN2, &in2);
        if ((stat & 0xF0U) == 0x30U && (in2 & 0x08U) == 0x08U) {
            return true;
        }
    }
    return false;
}

/**
 * @brief Wait for SCN2681 DUART Channel A RxRDY (SRA bit 0).
 * @address 88C9:0000 (phys 0x88C90, 1 caller)
 */
void duart_diag_wait_rx_ready(void)
{
    uint8_t sra = 0;
    for (uint16_t i = 0; i <= 0x00FFU; i++) {
        diag_inb_ext(IO_DUART_SRA_CSRA, &sra);
        if ((sra & 0x01U) != 0) {
            return;
        }
    }
}

/**
 * @brief Wait for SCN2681 DUART Channel A TxRDY + TxEMT (SRA bits [3:2]).
 * @address 88C9:005A (phys 0x88CEA, 5 callers)
 */
void duart_diag_wait_tx_empty(void)
{
    uint8_t sra = 0;
    for (uint16_t i = 0; i <= 0x00FFU; i++) {
        diag_inb_ext(IO_DUART_SRA_CSRA, &sra);
        if ((sra & 0x0CU) == 0x0CU) {
            return;
        }
    }
}

/**
 * @brief Configure SCN2681 DUART Channel A for normal 9600-8-N-1 diagnostic I/O.
 * @address 88C9:00B4 (phys 0x88D44, 5 callers)
 *
 * MR1A=0x13 (no parity, 8-bit), MR2A=0x07 (normal mode, 1 stop bit),
 * CSRA=0xBB (9600 baud Rx/Tx), ACR=0xE5 (BRG set 2, counter mode),
 * CTU/CTL=0x0006, enable Rx & Tx (CRA=0x05).
 */
void duart_diag_init_normal(void)
{
    uint8_t dummy = 0;

    diag_outb(IO_DUART_MRA,      0x13U); /* MR1A: 8 data bits, no parity */
    diag_outb(IO_DUART_MRA,      0x07U); /* MR2A: Normal mode, 1 stop bit */
    diag_outb(IO_DUART_SRA_CSRA, 0xBBU); /* CSRA: 9600 bps Rx/Tx */
    diag_outb(IO_DUART_IPCR_ACR, 0xE5U); /* ACR:  BRG Set 2, Timer/Counter */
    diag_inb_ext(IO_DUART_IPCR_ACR, &dummy);
    diag_outb(IO_DUART_ISR_IMR,  0x00U); /* Mask all DUART IRQs */
    diag_inb_ext(IO_DUART_ISR_IMR, &dummy);
    diag_outb(IO_DUART_OPR_SET,  0x01U); /* Assert RTS */
    diag_outb(IO_DUART_OPCR,     0x04U); /* OP2 = TxCA clock output */
    diag_outb(IO_DUART_CTU,      0x00U);
    diag_outb(IO_DUART_CTL,      0x06U);
    diag_outb(IO_DUART_CRA,      0x30U); /* Reset Tx */
    diag_outb(IO_DUART_CRA,      0x20U); /* Reset Rx */
    diag_outb(IO_DUART_CRA,      0x05U); /* Enable Rx & Tx */
    diag_delay_spin(0x0400U);
}

/**
 * @brief Configure SCN2681 DUART Channel A for internal Local Loopback test.
 * @address 88C9:01BE (phys 0x88E4E, 4 callers)
 *
 * Identical to duart_diag_init_normal() except MR2A=0x87 (bits [7:6] = 10b
 * enables SCN2681 internal local loopback into the 3-byte RX FIFO: writing
 * >=4 unread bytes sets sticky SRA bit 4 OE=0x10; with IMR bit 1 set and
 * CSRA=0xBB, loopback characters arrive after baud-rate delay and assert
 * Slave2 IR4 -> INT 0x3C).
 */
void duart_diag_init_loopback(void)
{
    uint8_t dummy = 0;

    duart_diag_wait_tx_empty();
    diag_delay_spin(0x0100U);

    diag_outb(IO_DUART_CRA,      0x30U); /* Reset Tx */
    diag_outb(IO_DUART_CRA,      0x20U); /* Reset Rx */
    diag_outb(IO_DUART_CRA,      0x1AU); /* Reset MR ptr + disable Rx/Tx */
    diag_outb(IO_DUART_MRA,      0x13U); /* MR1A: 8 data bits, no parity */
    diag_outb(IO_DUART_MRA,      0x87U); /* MR2A: Local Loopback, 1 stop bit */
    diag_outb(IO_DUART_SRA_CSRA, 0xBBU); /* CSRA: 9600 bps */
    diag_outb(IO_DUART_IPCR_ACR, 0xE5U);
    diag_inb_ext(IO_DUART_IPCR_ACR, &dummy);
    diag_outb(IO_DUART_ISR_IMR,  0x00U);
    diag_inb_ext(IO_DUART_ISR_IMR, &dummy);
    diag_outb(IO_DUART_OPR_SET,  0x01U);
    diag_outb(IO_DUART_OPCR,     0x04U);
    diag_outb(IO_DUART_CTU,      0x00U);
    diag_outb(IO_DUART_CTL,      0x06U);
    diag_outb(IO_DUART_CRA,      0x30U);
    diag_outb(IO_DUART_CRA,      0x20U);
    diag_outb(IO_DUART_CRA,      0x05U); /* Enable Rx & Tx */
}

/* ============================================================================
 * 5. A15 MMU Gate Array (U210) & A16 WCA Compressor/Adder Tests (894C, 8C55, 8CF6)
 * ============================================================================ */

/**
 * @brief Full diagnostic reset of A15 MMU SMR (0x1860=0x007F) and U530 (0x1900=0).
 * @address 894C:0000 (phys 0x894C0, 6 callers)
 *
 * Clears SMR mode/status, pending SAG/RAG transfers, 5-level priority arbitrator,
 * Slave1 IR0..IR2, and puts U530 (0x1900 bit 0 = 0) into isolated diag mode where
 * 0x1980 reads alternate ROW MA[7:0] / COL rol8(MA[15:8], 1) across masters.
 */
void wca_diag_reset(void)
{
    diag_outw(IO_WCA_IRQ_CTRL, 0x007FU);
    diag_outw(IO_WCA_MODE_REG, 0x0000U);
}

/**
 * @brief Pulse A15 MMU U530 diagnostic single-step clock (bit 1 of 0x1900).
 * @address 894C:00C2 (phys 0x89582, 17 callers)
 */
void wca_diag_clock_pulses(uint16_t count)
{
    for (uint16_t i = 1; i <= count; i++) {
        diag_outw(IO_WCA_MODE_REG, 0x0002U);
        diag_outw(IO_WCA_MODE_REG, 0x0000U);
    }
}

/**
 * @brief Set or clear a mode/command/W1C-ack bit in A15 MMU SMR (0x1860).
 * @address 894C:00FF (phys 0x895BF, 32 callers)
 *
 * Preserves mode bits (mask 0x00E3) and modifies the bit indexed by bit_idx:
 *   bit 2 (0x0004): W1C DTalk ack (INT 0x2A)
 *   bit 3 (0x0008): W1C SAG Done ack (INT 0x28)
 *   bit 4 (0x0010): W1C RAG Done ack (INT 0x29)
 *   bit 9 (0x0200): SAG Write Display (or local A16 WCA when 0x1000 bit 2 = 1)
 *   bit 10 (0x0400): SAG Read Display
 *   bit 11 (0x0800): SAG Write TBC / Digitizer
 */
void wca_diag_set_ctrl_bit(int16_t bit_idx, int16_t state)
{
    uint16_t reg = 0;
    diag_inw(IO_WCA_IRQ_CTRL, &reg);
    reg &= 0x00E3U;
    if (state == 1) {
        reg |= g_wca_irq_bit_tbl[bit_idx];
    } else if (state == 0) {
        reg &= (uint16_t)~g_wca_irq_bit_tbl[bit_idx];
    }
    diag_outw(IO_WCA_IRQ_CTRL, reg);
}

/**
 * @brief Wait for any previous WCA diagnostic transfer to complete.
 * @address 8C55:0000 (phys 0x8C550, 25 callers)
 */
void wca_diag_wait_idle(void)
{
    for (uint16_t i = 0; g_wca_tx_busy != 0 && i < 0x00FFU; i++) {
        /* spin */
    }
}

/**
 * @brief Load a waveform test pattern into WCA compressor and trigger transfer.
 * @address 8C55:0027 (phys 0x8C577, 24 callers)
 *
 * Copies word_count 16-bit samples into the shared WCA DMA buffer, sets
 * IO_WCA_COMP_A (0x1840) = 0, IO_WCA_COMP_C (0x1846) = buffer page,
 * IO_WCA_COMP_B (0x1842) = word_count, and if trigger_irq == 1 arms bit 9.
 */
void wca_diag_load_and_start(int16_t trigger_irq, int16_t word_count,
                             const uint16_t *samples, uint16_t comp_page)
{
    wca_diag_wait_idle();
    uint16_t *wca_buf = (uint16_t *)diag_get_wca_buf();
    for (int16_t i = 0; i < word_count; i++) {
        wca_buf[i] = samples[i];
    }

    wca_diag_set_ctrl_bit(3, 1);
    diag_outw(IO_WCA_COMP_A, 0x0000U);
    diag_outw(IO_WCA_COMP_C, comp_page);
    diag_outw(IO_WCA_COMP_B, (uint16_t)word_count);

    if (trigger_irq == 1) {
        g_wca_tx_busy = 1;
        wca_diag_set_ctrl_bit(9, 1);
    }
}

/**
 * @brief Run WCA compressor/adder DMA transfer and poll completion bit (bit 3).
 * @address 8CF6:0000 (phys 0x8CF60, 2 callers)
 *
 * mode == 2: triggers control bit 9 (normal compressor transfer).
 * mode == 3: triggers control bit 11 (adder/alternate transfer).
 */
void wca_diag_run_transfer(int16_t mode, int16_t len, uint16_t page, int16_t start_addr)
{
    uint16_t stat = 0;

    diag_outw(IO_WCA_COMP_A, (uint16_t)start_addr);
    diag_outw(IO_WCA_COMP_C, page);
    diag_outw(IO_WCA_COMP_B, (uint16_t)(start_addr + len));

    if (mode == 2) {
        wca_diag_set_ctrl_bit(9, 1);
    } else if (mode == 3) {
        wca_diag_set_ctrl_bit(11, 1);
    }

    for (int16_t timeout = 0x0FFF; timeout >= 0; timeout--) {
        diag_inw(IO_WCA_IRQ_CTRL, &stat);
        if ((stat & 0x0008U) != 0) {
            break;
        }
    }
    wca_diag_set_ctrl_bit(3, 1); /* acknowledge completion */
}

/**
 * @brief Wait for WCA ready (bit 2), execute transfer (bit 10), wait done (bit 3).
 * @address 8CF6:0121 (phys 0x8D081, 1 caller)
 *
 * @return 1 on success, 0 on timeout.
 */
uint16_t wca_diag_handshake_transfer(int16_t len, uint16_t page, int16_t start_addr)
{
    uint16_t stat = 0;

    for (int16_t timeout = 0x0FFF; timeout >= 0; timeout--) {
        diag_inw(IO_WCA_IRQ_CTRL, &stat);
        if ((stat & 0x0004U) != 0) {
            break;
        }
    }
    if ((stat & 0x0004U) == 0) {
        return 0;
    }

    wca_diag_set_ctrl_bit(2, 1);
    diag_outw(IO_WCA_COMP_A, (uint16_t)start_addr);
    diag_outw(IO_WCA_COMP_C, page);
    diag_outw(IO_WCA_COMP_B, (uint16_t)(start_addr + len));
    wca_diag_set_ctrl_bit(10, 1);

    for (int16_t timeout = 0x0FFF; timeout >= 0; timeout--) {
        diag_inw(IO_WCA_IRQ_CTRL, &stat);
        if ((stat & 0x0008U) != 0) {
            wca_diag_set_ctrl_bit(3, 1);
            return 1;
        }
    }
    return 0;
}

/**
 * @brief Poll WCA diagnostic interrupt latch (bit 4 of IO_WCA_IRQ_CTRL 0x1860).
 * @address 8CF6:01FD (phys 0x8D15D, 1 caller)
 *
 * @return true if WCA IRQ bit 4 asserted and acknowledged.
 */
bool wca_diag_poll_irq_bit4(void)
{
    uint16_t stat = 0;

    for (int16_t timeout = 0x0FFF; timeout >= 0; timeout--) {
        diag_inw(IO_WCA_IRQ_CTRL, &stat);
        if ((stat & 0x0010U) != 0) {
            wca_diag_set_ctrl_bit(4, 1);
            return true;
        }
    }
    return false;
}
