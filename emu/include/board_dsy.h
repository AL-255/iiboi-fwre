#ifndef TEK11801_BOARD_DSY_H
#define TEK11801_BOARD_DSY_H

#include <stdint.h>
#include <stdbool.h>
#include "cpu_x86.h"
#include "ipc_bus.h"

/* ============================================================================
 * Display Subsystem (DSY) Board — Intel 80186
 * ============================================================================ */

#define DSY_SRAM_SIZE     (64 * 1024)   /* 0x00000..0x0FFFF */
#define DSY_MCS_BANK_SIZE (64 * 1024)   /* 64 KiB each for MCS0..MCS3 */
#define DSY_ROM_SIZE      (128 * 1024)  /* 0xE0000..0xFFFFF */

#define DSY_FB_COLS       560           /* 35 CRTC rows x 16 scanlines */
#define DSY_FB_ROWS       704           /* 44 CRTC chars x 16 pixels */
#define DSY_COL_STRIDE    96            /* 0x60 bytes (768 bits) per column */

typedef struct {
    x86_cpu_t   cpu;
    i186_pcb_t  pcb;

    uint8_t     sram[DSY_SRAM_SIZE];
    uint8_t     mcs0[DSY_MCS_BANK_SIZE];        /* 0x40000..0x4FFFF */
    uint8_t     bitplane2[DSY_MCS_BANK_SIZE];   /* 0x50000..0x5FFFF */
    uint8_t     bitplane1[DSY_MCS_BANK_SIZE];   /* 0x60000..0x6FFFF */
    uint8_t     traceplane[DSY_MCS_BANK_SIZE];  /* 0x70000..0x7FFFF */
    uint8_t     rom[DSY_ROM_SIZE];
    bool        rom_loaded;

    /* PCS0: Video timing & control registers (Intel 8256A MUART U523) */
    uint16_t    vid_regs[16];     /* 0x0000..0x001E (even ports) */
    uint8_t     ctrl1;            /* 0x0010 (Port 1: wfm attrs, bit5=DATA IN, bit6=dual-axis/scale) */
    uint8_t     ctrl2;            /* 0x0012 (Port 2: bit0=SDATA, 1=BRITE, 2=COLOR, 3=VRS_IN, 4=LOOPBACK(L), 5=VRS_GATE, 6=VRS_OUT, 7=UNBLANK) */
    uint32_t    serial_shift_reg; /* Captured 8-bit CRT intensity DAC */
    uint32_t    serial_shift_bits;
    uint8_t     crt_intensity;    /* Latched CRT intensity DAC (0..255, default 224) */

    /* U125 VRS Generation & Control Gate Array (serial via MUART Port 2 / Port 1) */
    uint32_t    vrs_cmap;         /* 24-bit Color Map (8 x 3-bit entries, boot default 0x053977) */
    uint16_t    vrs_cfg_shift;    /* 12-bit VRS capture config shift register */
    uint8_t     vrs_cfg_bits;     /* Number of bits shifted into vrs_cfg_shift */
    uint16_t    vrs_out_reg;      /* 16-bit captured video signature shifted out via VRS_OUT_CLK -> CTRL1 bit 5 */

    /* PCS1: MC6845 / HD6345 CRTC (0x0080/0x0082) */
    uint8_t     crtc_idx;
    uint8_t     crtc_regs[32];
    uint32_t    raster_cycle_acc; /* Cycle position within 134400-cycle (600-scanline) frame */
    uint32_t    tclk_acc;         /* Sub-cycle accumulator for CLK/16 and CLK/32 timing clocks */
    bool        vsync_active;
    uint32_t    vsync_count;

    /* PCS2: Diagnostic Status / Timing Mux Latch (0x0100/0x0101, U600) */
    uint16_t    diag_latch;
    uint16_t    diag_history[64];
    uint32_t    diag_history_len;
    bool        diag_addr_mux_en; /* Active when 0x0101 selects Address Mux readback (0x83/0x87) */
    bool        diag_addr_is_mpu; /* false=CRTC R12:R13 address, true=MPU Bit Plane address */
    uint16_t    diag_mpu_addr;    /* Latched 16-bit offset of MPU Bit Plane access */

    /* PCS3: Color Map / Palette LUT (0x0192..0x019E, 7 entries) */
    uint16_t    cmap_lut[8];

    /* PCS4..6: IBCS Executive Interface */
    uint16_t    ibcs_status;
    uint16_t    ibcs_last_cmd;
    uint16_t    ibcs_loop_fifo[64];
    uint8_t     ibcs_loop_head;
    uint8_t     ibcs_loop_tail;
    uint8_t     ibcs_loop_count;

    /* Boot milestone tracking */
    bool        reached_c_post;
    bool        reached_dsymain;
    bool        fb_dirty;

    ipc_bus_t  *ipc;
} board_dsy_t;

void board_dsy_init(board_dsy_t *dsy, ipc_bus_t *ipc);
int  board_dsy_load_rom(board_dsy_t *dsy, const char *rom_path);
void board_dsy_reset(board_dsy_t *dsy);
int  board_dsy_step(board_dsy_t *dsy, int max_cycles);

#endif /* TEK11801_BOARD_DSY_H */
