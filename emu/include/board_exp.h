#ifndef TEK11801_BOARD_EXP_H
#define TEK11801_BOARD_EXP_H

#include <stdint.h>
#include <stdbool.h>
#include "cpu_x86.h"
#include "ipc_bus.h"

/* ============================================================================
 * Executive Processor (EXP) Board — Intel 80286 + 80287 FPU
 * ============================================================================ */

#define EXP_RAM_SIZE       (512 * 1024)  /* 0x00000..0x7FFFF (std 380K / exp 512K) */
#define EXP_ROM_BANK_SIZE  (512 * 1024)  /* 512 KiB per bank image (0x80000..0xFFFFF) */

/* Intel 8259A Programmable Interrupt Controller */
typedef struct {
    uint8_t  irr;         /* Interrupt Request Register */
    uint8_t  isr;         /* In-Service Register */
    uint8_t  imr;         /* Interrupt Mask Register */
    uint8_t  icw[4];
    uint8_t  icw_step;
    uint8_t  icw_expect;
    uint8_t  vec_base;
    bool     read_isr;
    bool     auto_eoi;
} pic8259_t;

/* Intel 8253/8254 Programmable Interval Timer */
typedef struct {
    uint16_t reload;
    uint16_t count;
    uint16_t latch;
    uint8_t  mode;
    uint8_t  rw_mode;
    bool     latched;
    bool     rw_hi_rd;
    bool     rw_hi_wr;
    bool     enabled;
    uint32_t tick_acc;
} pit_ch_t;

typedef struct {
    pit_ch_t ch[3];
} pit8253_t;

/* Signetics SCN2681 DUART (Channel A RS-232) */
typedef struct {
    uint8_t  mr[2];
    uint8_t  mr_idx;
    uint8_t  csr;
    uint8_t  cr;
    uint8_t  acr;
    uint8_t  imr;
    uint8_t  isr;
    uint8_t  opcr;
    uint8_t  opr;
    uint8_t  ctu, ctl;
    uint8_t  rx_buf[256];
    uint32_t rx_head, rx_tail, rx_count;
    bool     tx_en, rx_en;
} duart2681_t;

/* TI TMS9914A GPIB Controller */
typedef struct {
    uint8_t  isr0, isr1;
    uint8_t  imr0, imr1;
    uint8_t  adsr, auxcr, adr, spmr, ppr;
    uint8_t  rx_buf[256];
    uint32_t rx_head, rx_tail, rx_count;
} gpib9914_t;

typedef void (*exp_char_tx_fn)(void *ctx, uint8_t ch);

typedef struct {
    x86_cpu_t   cpu;
    uint8_t     ram[EXP_RAM_SIZE];
    uint8_t     rom_bank0[EXP_ROM_BANK_SIZE];
    uint8_t     rom_bank1[EXP_ROM_BANK_SIZE];
    bool        rom_loaded;

    /* External MMU bank latch (I/O 0x0000) */
    uint8_t     mmu_ctrl;

    /* 3x Cascaded 8259A PICs: 0=Master(0x0900), 1=Slave1(0x0200), 2=Slave2(0x0400) */
    pic8259_t   pic[3];

    /* 8253 PIT (0x3100..0x3106) & U352B DIAGNSIG / PIT ack latch (0x3200) */
    pit8253_t   pit;
    uint8_t     diag_ctrl_3200; /* Bit 5 = PIT CH1 50 Hz cascade, Bit 6 = PIT CH2 DRAM refresh RAS */
    bool        centronics_inte; /* 8255 PPI (0x6206 BSR 0x0D/0x0C) Master IR6 INT 0x26 enable */

    /* 8279 Keyboard/Display Controller (0x3300/0x3302) + Master IR4 (INT 0x24)
     *   Display RAM (8/16 bytes, cmd 0x90): front-panel LEDs (bits 0..7 via F5F3:10FA)
     *   Sensor Matrix RAM (8 bytes, cmd 0x50):
     *     Bytes 0..5 (bits 0x0A..0x1F = 22 cols, 0x20..0x2A = 11 rows): IR touchscreen (active-high)
     *     Bytes 6..7 (bits 0x30..0x36, 0x38..0x3B): 11 front-panel pushbuttons (active-low)
     */
    uint8_t     k8279_disp[16];
    uint8_t     k8279_sensor[8];
    uint8_t     k8279_addr;
    uint8_t     k8279_sensor_addr;
    uint8_t     k8279_mode;
    uint8_t     k8279_status;
    bool        k8279_auto_inc;
    bool        k8279_read_sensor;

    /* Front-Panel Rotary Encoders & LED Drivers (0x2028..0x203C) + Slave2 IR0 (INT 0x38) */
    uint8_t     fp_ctrl0;       /* Port 0x2028 */
    uint8_t     fp_enc[2];      /* Ports 0x202C (Knob 1), 0x202E (Knob 2): 6-bit counters 0..63 */
    uint8_t     fp_status;      /* Port 0x2030 */
    uint8_t     fp_led_ctrl[3]; /* Ports 0x2038, 0x203A, 0x203C */

    /* Front-panel UI state mirror (for GUI status bar & tests) */
    bool        touch_active;
    int         touch_row;      /* 0..10 (11 IR rows) */
    int         touch_col;      /* 0..21 (22 IR cols) */
    uint16_t    fp_btn_mask;    /* Bits 0..10: 1 = pressed */

    /* SCN2681 RS-232 DUART (0x4200..0x421E) */
    duart2681_t duart;

    /* TMS9914A GPIB (0x4100..0x410E) */
    gpib9914_t  gpib;

    /* WCA / A15 MMU Gate Array (0x1800..0x187E, 0x1860=SMR) & A16 WCA (0x1000..0x1008) */
    uint16_t    wca_regs[64];
    uint16_t    wca_u724_mode;  /* Port 0x1000: A16 WCA Mode Select Latch U724 (0=transparent, bit2=test) */
    uint16_t    wca_mode;       /* Port 0x1900: A15 MMU Diagnostics U530 (0x0005=normal, 0/4=isolated) */
    uint16_t    smr_mode;       /* 0x1860 writable mode bits (0x00E3) */
    uint16_t    smr_status;     /* 0x1860 W1C status bits: bit2=DTalk, bit3=SAG, bit4=RAG */
    bool        sag_read_pending;
    uint16_t    sag_ac;
    uint16_t    sag_mlr;
    uint16_t    sag_mpr;
    uint16_t    sys_mem_cfg;    /* Port 0x1980: bit 8 = expanded RAM */
    uint8_t     diag_jumpers;   /* Port 0x3900: bits[1:0] (3=normal, 0=bypass) */
    uint8_t     diag_led;       /* Port 0x8002 */
    uint16_t    beeper_tone;    /* Port 0x3800 */
    uint8_t     aux_latch_3400;
    uint8_t     aux_stat_3700[7]; /* Ports 0x3700, 0x3702..0x370C */
    uint16_t    aux_irq_stat;   /* Port 0x3720 (INT 0x3E / Slave2 IR6) */
    uint8_t     aux_irq_ctrl;   /* Port 0x3722 */
    uint16_t    dsy_ipc_ctrl;   /* Port 0x0A00: 82258 ADMA GMR */
    uint16_t    adma_gcr;       /* Port 0x0A08: 82258 ADMA GCR (read/write register) */
    uint16_t    dsy_ipc_ext[2]; /* Ports 0x0A20/0x0A22: 82258 ADMA CPR0L/H */

    /* Diagnostic / Boot milestone tracking */
    uint8_t     led_history[64];
    uint32_t    led_history_len;
    bool        reached_vrtx_init;
    bool        reached_vrtx_go;
    uint32_t    pit_tick_count;
    uint64_t    rs232_tx_count;

    /* External links & callbacks */
    ipc_bus_t      *ipc;
    exp_char_tx_fn  rs232_tx_cb;
    void           *rs232_tx_ctx;
    exp_char_tx_fn  gpib_tx_cb;
    void           *gpib_tx_ctx;
} board_exp_t;

void board_exp_init(board_exp_t *exp, ipc_bus_t *ipc);
int  board_exp_load_roms(board_exp_t *exp, const char *bank0_path, const char *bank1_path);
void board_exp_reset(board_exp_t *exp);
int  board_exp_step(board_exp_t *exp, int max_cycles);
void board_exp_rs232_rx(board_exp_t *exp, uint8_t ch);
void board_exp_gpib_rx(board_exp_t *exp, uint8_t ch);
void board_exp_raise_irq(board_exp_t *exp, int pic_idx, int irq_line);

/* Front-panel hardware input/output helpers (verified against re/exp/src/common/hw_drivers.c) */
#define EXP_FP_NUM_BUTTONS  11  /* 8279 sensor bits 0x30..0x36, 0x38..0x3B (active-low) */
#define EXP_TOUCH_ROWS      11  /* 8279 sensor bits 0x20..0x2A (row = 0x2A - bit) */
#define EXP_TOUCH_COLS      22  /* 8279 sensor bits 0x0A..0x1F (col = 0x1F - bit) */

void    board_exp_set_button(board_exp_t *exp, int btn_idx, bool pressed);
void    board_exp_set_touch(board_exp_t *exp, bool active, int row, int col);
void    board_exp_turn_knob(board_exp_t *exp, int knob_idx, int delta);
uint8_t board_exp_get_8279_leds(const board_exp_t *exp);

#endif /* TEK11801_BOARD_EXP_H */
