/**
 * @file hw_regs.h
 * @brief Tektronix 11801 Display Subsystem (DSY) 80186 Hardware Registers & Types
 *
 * Derived from firmware/dsy_80186.bin (128 KiB, Intel 80186, 0xE0000..0xFFFFF).
 *
 * Memory Map (configured at FFC0:0008..0031):
 *   0x00000..0x0FFFF : LMCS (0x00F8) — 64 KiB Static RAM (IVT, stacks, globals, heap)
 *   0x40000..0x4FFFF : MCS0          — 64 KiB Mid-range memory bank 0
 *   0x50000..0x5FFFF : MCS1          — 64 KiB Bit Plane 2 (53,760 active bytes = 560 x 96)
 *   0x60000..0x6FFFF : MCS2          — 64 KiB Bit Plane 1 (53,760 active bytes = 560 x 96)
 *   0x70000..0x7FFFF : MCS3          — 64 KiB Trace Plane (waveform persistence/vector plane)
 *   0xE0000..0xFFFFF : UMCS (0xC038) — 128 KiB EPROM (U612 even LSB, U602 odd MSB)
 *
 * I/O Space Map (PACS = 0x003B, MPCS = 0xA0B8 -> PCS0..6 @ 0x0000..0x037F):
 *   PCS0 (0x0000..0x007F) : Video Timing, Attributes, Priority, Display Control (0x10, 0x12)
 *   PCS1 (0x0080..0x00FF) : MC6845 / HD6345 CRTC (0x0080 = addr/status, 0x0082 = data)
 *   PCS2 (0x0100..0x017F) : Diagnostic Status / LED Latch (0x0100 word, 0x0101 byte)
 *   PCS3 (0x0180..0x01FF) : Color Map / Palette LUT (0x0192..0x019E, 7 entries)
 *   PCS4 (0x0200..0x027F) : Executive IBCS Command Port (0x0200, 0x0202)
 *   PCS5 (0x0280..0x02FF) : Executive IBCS Waveform Port (0x0280)
 *   PCS6 (0x0300..0x037F) : Executive IBCS DMA / Handshake Status (0x0300)
 *   PCB  (0xFF00..0xFFFF) : Intel 80186 Internal Peripheral Control Block (RELREG = 0x20FF)
 */

#ifndef DSY_HW_REGS_H
#define DSY_HW_REGS_H

#include <stdint.h>

/* ============================================================================
 * Intel 80186 Internal Peripheral Control Block (I/O 0xFF00..0xFFFF)
 * ============================================================================ */
#define PCB_BASE            0xFF00

/* Interrupt Controller */
#define I186_EOI            0xFF22  /* End-Of-Interrupt (0x8000 = non-specific) */
#define I186_POLL           0xFF24
#define I186_POLLSTS        0xFF26
#define I186_IMASK          0xFF28  /* Interrupt Mask Register */
#define I186_PRIMSK         0xFF2A  /* Priority Mask Register */
#define I186_INSERV         0xFF2C
#define I186_REQST          0xFF2E  /* Interrupt Request (bit 0 = TMR, driven by INSTS[2:0] != 0) */
#define I186_INSTS          0xFF30  /* Interrupt Status (writing non-zero bits [2:0] drives REQST bit 0) */
#define I186_TCUCON         0xFF32  /* Timer Interrupt Control */
#define I186_DMA0CON        0xFF34  /* DMA0 Interrupt Control */
#define I186_DMA1CON        0xFF36  /* DMA1 Interrupt Control */
#define I186_INT0CON        0xFF38
#define I186_INT3CON        0xFF3E

/* Timers 0, 1, 2 */
#define I186_T0CNT          0xFF50
#define I186_T0CMPA         0xFF52
#define I186_T0CMPB         0xFF54
#define I186_T0CON          0xFF56
#define I186_T1CNT          0xFF58
#define I186_T1CMPA         0xFF5A
#define I186_T1CON          0xFF5E
#define I186_T2CNT          0xFF60
#define I186_T2CMPA         0xFF62
#define I186_T2CON          0xFF66

/* Chip-Select Unit */
#define I186_UMCS           0xFFA0  /* Upper Memory CS   = 0xC038 (0xC0000..0xFFFFF) */
#define I186_LMCS           0xFFA2  /* Lower Memory CS   = 0x00F8 (0x00000..0x0FFFF) */
#define I186_PACS           0xFFA4  /* Peripheral CS     = 0x003B (I/O 0x0000, 3 WS) */
#define I186_MMCS           0xFFA6  /* Mid-Range Mem CS  = 0x41F8 (0x40000 base) */
#define I186_MPCS           0xFFA8  /* MMCS & PCS Config = 0xA0B8 (256 KiB, 7 PCS I/O) */

/* DMA Channel 0 (Executive IBCS RX / Command & Waveform Port) */
#define I186_D0SRCL         0xFFC0
#define I186_D0SRCH         0xFFC2
#define I186_D0DSTL         0xFFC4
#define I186_D0DSTH         0xFFC6
#define I186_D0TC           0xFFC8
#define I186_D0CON          0xFFCA

/* DMA Channel 1 (Executive IBCS TX) */
#define I186_D1SRCL         0xFFD0
#define I186_D1SRCH         0xFFD2
#define I186_D1DSTL         0xFFD4
#define I186_D1DSTH         0xFFD6
#define I186_D1TC           0xFFD8
#define I186_D1CON          0xFFDA

#define I186_RELREG         0xFFFE  /* PCB Relocation Register = 0x20FF */

/* ============================================================================
 * Display Controller & Executive Interface I/O Ports (PCS0..PCS6)
 * ============================================================================ */

/* PCS0: Video Timing, Attributes, Priority & Display Control */
#define DSY_VID_MODE        0x0000  /* Init: 0x0002 */
#define DSY_VID_TIMING2     0x0002  /* Init: 0x0024 */
#define DSY_VID_ATTR        0x0004  /* Init: 0x0027, then 0x00D1 */
#define DSY_VID_CTRL6       0x0006  /* Init: 0x0003 */
#define DSY_VID_PRIO        0x0008  /* Init: 0x00DF (Video Shifter / Priority) */
#define DSY_VID_MASK        0x000C  /* Init: 0x00FF (0xFFFF in diag) */
#define DSY_CTRL1           0x0010  /* Shadowed @ 00AE:0000; [2:0]=plane/DMA, bit6=mode */
#define DSY_CTRL2           0x0012  /* Shadowed @ 00AE:0002; bit7=unblank, bit4=LOOPBACKEN(L), [2:0]=serial DAC */
#define DSY_VID_REG1E       0x001E  /* Init: 0x0000 */

#define DSY_CTRL1_MODE_BIT  0x40
#define DSY_CTRL2_SDATA         0x01    /* Serial DAC/VRS data bit */
#define DSY_CTRL2_SCLK          0x02    /* Serial DAC/VRS clock bit */
#define DSY_CTRL2_STROBE        0x04    /* Serial DAC/VRS latch strobe */
#define DSY_CTRL2_LOOPBACKEN_L  0x10    /* Active-low LOOPBACKEN(L): 0 loops DSY TX->RX locally (F327 self-test), 1 = normal EXP path */
#define DSY_CTRL2_DIAG_EN       DSY_CTRL2_LOOPBACKEN_L /* Legacy alias */
#define DSY_CTRL2_UNBLANK       0x80    /* Video unblank (1=visible, 0=blanked) */

/* PCS1: MC6845 / HD6345 CRT Controller */
#define CRTC_ADDR_STATUS    0x0080  /* Write: register index 0..13; Read: status */
#define CRTC_DATA           0x0082  /* Write/Read: selected CRTC register */
#define CRTC_STATUS_VSYNC   0x20    /* Bit 5: Vertical Retrace / VSync active */

/* PCS2: Diagnostic Status / LED / Kernel Progress Latch */
#define DSY_DIAG_LATCH      0x0100  /* Word: [15]=probe trig, [9:8]=state, [7:0]=~code */
#define DSY_DIAG_LATCH_HI   0x0101  /* High byte access */
#define DIAG_STATE_FAIL     0x0100
#define DIAG_STATE_RUNNING  0x0200
#define DIAG_STATE_PASSED   0x0300

/* PCS3: Color Map / Palette LUT (7 active color entries) */
#define DSY_CMAP_BASE       0x0192  /* Ports 0x0192, 0x0194, ..., 0x019E */
#define DSY_CMAP_COUNT      7

/* PCS4..PCS6: Executive Processor (EXP) IBCS Interface */
#define IBCS_CMD_PORT       0x0200  /* PCS4: Command Port (16-bit word, DMA0/DMA1) */
#define IBCS_CMD_ALT_PORT   0x0202  /* PCS4: Alternate Command/Status Port (DMA0) */
#define IBCS_WFM_PORT       0x0280  /* PCS5: Waveform Data Port (16-bit word) */
#define IBCS_STATUS_PORT    0x0300  /* PCS6: Executive DMA / Handshake Status */

/* ============================================================================
 * Video Memory Segments & Display Geometry
 * ============================================================================ */
#define SEG_BITPLANE2       0x5000  /* 0x50000..0x5D1FF (53,760 bytes = 0x6900 words) */
#define SEG_BITPLANE1       0x6000  /* 0x60000..0x6D1FF (53,760 bytes = 0x6900 words) */
#define SEG_TRACEPLANE      0x7000  /* 0x70000..0x7FFFF (waveform persistence plane) */
#define SEG_TRACE_DMA_BUF   0x78A0  /* 0x78A00: Waveform DMA staging buffer */
#define SEG_TRACE_CTRL      0x7900  /* 0x79000: Trace plane control/metadata */

/* Real 11801 mounts its 9" Panasonic M22JPT3GH CRT vertically (portrait
 * 560x704 square pixels) with Cartesian Y-up bottom-to-top scanline order
 * (fb_y = 703 - row, per 070-7041-00 p. 4-18).
 */
#define DSY_PLANE_WORDS     0x6900  /* 26,880 words = 53,760 bytes per bit plane */
#define DSY_COL_STRIDE      0x0060  /* 96 bytes (768 bits) per vertical scan column */
#define DSY_VISIBLE_COLS    560     /* Horizontal width: 35 CRTC rows x 16 scanlines */
#define DSY_VISIBLE_ROWS    704     /* Vertical height:  44 CRTC chars x 16 pixels (fb_y = 703 - row) */
#define DSY_TRACE_IDLE_WORD 0x1000  /* Sentinel value written to Trace Plane on clear */

/* ============================================================================
 * Core Firmware Data Structures
 * ============================================================================ */

/* IBCS packet framing tags (word[0] of 16-word DMA transfer) */
#define IBCS_TAG_NORMAL     0xF004  /* Standard command/response packet */
#define IBCS_TAG_DSY_LOCK   0xF00A  /* Locked / high-priority synchronization packet */
#define IBCS_MAX_EXT_WORDS  0x0088  /* Max extension payload (136 words = 272 bytes) */

/** Screen Manager rectangle / bounding box (used by SMUrectXrect & clip engine) */
typedef struct {
    int16_t  x_min;
    int16_t  y_min;
    int16_t  x_max;
    int16_t  y_max;
    uint16_t flags;     /* Bits [7:4] = plane/clip attribute mask */
} sm_rect_t;

/** Screen Manager message header (follows the 4-byte IBCS framing header) */
typedef struct {
    uint16_t src_dst;   /* +0x00: Routing / sequence word */
    uint16_t flags;     /* +0x02: Message flags */
    uint16_t opcode;    /* +0x04: SM_dispatch opcode (1..39 / 0x01..0x27) */
    uint16_t param0;    /* +0x06: Primary parameter (e.g. wfm_id, diag mode) */
    uint16_t param1;    /* +0x08: Secondary parameter (e.g. object handle) */
    uint16_t param2;    /* +0x0A: Tertiary parameter (e.g. reset mode, intensity) */
    uint16_t payload[8];/* +0x0C..+0x1B: Command-specific payload (14 words total) */
} sm_msg_t;

/** IBCS RX/TX ring buffer slot (stride 0x0120 = 288 bytes in segment 0x0065) */
typedef struct {
    uint16_t tag;       /* +0x00: IBCS_TAG_NORMAL (0xF004) or IBCS_TAG_DSY_LOCK (0xF00A) */
    uint16_t ext_words; /* +0x02: Extra payload words beyond base 14-word sm_msg_t */
    sm_msg_t msg;       /* +0x04: Screen Manager command packet */
    uint16_t ext_data[IBCS_MAX_EXT_WORDS]; /* +0x20: Optional extension payload */
} ibcs_slot_t;

/* Low-level 80186 assembly helpers (E6FC, E710..E715, E6F0) */
extern void     enable_irq(void);                                       /* E6FC:0000 */
extern void     disable_irq(void);                                      /* E6FC:0002 */
extern uint32_t far_to_phys(void *far_ptr);                             /* E6FC:0004 */
extern void    *phys_to_far(uint32_t phys_addr);                        /* E6FC:0023 */
extern uint16_t rol16(uint16_t val, uint16_t count);                    /* E6FC:0041 */
extern uint16_t ror16(uint16_t val, uint16_t count);                    /* E6FC:0053 */
extern void     memset_w(uint16_t val, void *dst, uint16_t words);      /* E6FC:0065 */
extern void     memcpy_w(void *dst, const void *src, uint16_t words);   /* E6FC:007E */
extern void     memmove_w_rev(void *dst, const void *src, uint16_t w);  /* E6FC:0097 */
extern void     memcpy_b(void *dst, const void *src, uint16_t bytes);   /* E6FC:00B9 */
extern int16_t  memcmp_w(const void *a, const void *b, uint16_t words); /* E6FC:00D2 */
extern void     wait_vsync(void);                                       /* E6FC:00F6 */
extern void     dsy_ctrl_rmw(uint16_t port, uint8_t mask, uint8_t val); /* E6FC:0104 */

extern void     inw(uint16_t port, uint16_t *out_val);                  /* E710:0000 */
extern void     outw(uint16_t port, uint16_t val);                      /* E712:0000 */
extern void     inb(uint16_t port, uint8_t *out_val);                   /* E713:0000 */
extern void     outb(uint16_t port, uint8_t val);                       /* E715:0000 */

extern void     dma0_start_io_to_mem(uint16_t port, void *dst,
                                     uint16_t words, uint16_t d0con);   /* E6F0:0042 */

#endif /* DSY_HW_REGS_H */
