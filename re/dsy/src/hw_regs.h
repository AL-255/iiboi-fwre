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
 *   PCS0 (0x0000..0x007F) : Intel 8256A MUART (U523): UART/timing regs (0x00..0x0E, 0x1E),
 *                           Port 1 DSY_CTRL1 (0x0010), Port 2 DSY_CTRL2 (0x0012)
 *   PCS1 (0x0080..0x00FF) : MC6845 / HD6345 CRTC (U515: 0x0080 = addr/status, 0x0082 = data)
 *   PCS2 (0x0100..0x017F) : Diagnostic Status / LED / Timer & Addr Mux Latch (U600: 0x0100/0x0101)
 *   PCS3 (0x0180..0x01FF) : Color Map / Palette LUT (U125: 0x0192..0x019E, 7 entries; zeroed in mono)
 *   PCS4 (0x0200..0x027F) : Executive IBCS Command (0x0200) & Waveform Attr Encoder (0x0202, U622)
 *   PCS5 (0x0280..0x02FF) : Executive IBCS Latch / Diagnostic DRAM Addr Mux Readback A (0x0280)
 *   PCS6 (0x0300..0x037F) : Executive IBCS Status / Diagnostic DRAM Addr Mux Readback B (0x0300)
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

/* PCS0: Intel 8256A MUART (U523) — UART/Timing, Waveform Attrs & Serial VRS/DAC Control */
#define DSY_VID_MODE        0x0000  /* MUART Cmd1 / Mode (Init: 0x0002) */
#define DSY_VID_TIMING2     0x0002  /* MUART Cmd2 (Init: 0x0024) */
#define DSY_VID_ATTR        0x0004  /* MUART Cmd3 / Mode (Init: 0x0027, then 0x00D1) */
#define DSY_VID_CTRL6       0x0006  /* MUART Port1 Control (Init: 0x0003) */
#define DSY_VID_PRIO        0x0008  /* MUART Interrupt/Priority (Init: 0x00DF) */
#define DSY_VID_MASK        0x000C  /* MUART Mask (Init: 0x00FF; 0xFFFF in diag) */
#define DSY_CTRL1           0x0010  /* MUART Port 1 (shadowed @ 00AE:0000):
                                     *   [2:0] = Wfm color attr -> Trace Plane [15:13] via U533D/U632/U635
                                     *   [3]   = Wfm attr flag  -> Trace Plane bit 9
                                     *   [5]   = DATA IN (RO, U523-34): U125 VRS 16-bit output shift reg MSB
                                     *   [6]   = SCALE(L) / dual-axis (U523-33): 1=half-scale (>>8) & split y=256 */
#define DSY_CTRL2           0x0012  /* MUART Port 2 (shadowed @ 00AE:0002):
                                     *   [0] = SDATA / DATA OUT (U523-31)
                                     *   [1] = BRITE CLK (U523-30): rising edge shifts SDATA -> 8-bit CRT DAC (A8 U601)
                                     *   [2] = COLOR CLK (U523-29): rising edge shifts SDATA LSB-first -> 24-bit U125 Color Map
                                     *   [3] = VRS IN CLK (U523-28): rising edge shifts SDATA -> 12-bit U125 VRS capture cfg
                                     *   [4] = LOOPBACKEN(L) (U523-27): 0=local 64-word DMA loopback FIFO (D1622), 1=EXP
                                     *   [5] = VRS GATE (U523-26): rising edge captures 16-px col 512 slice into U125 out reg
                                     *   [6] = VRS OUT CLK (U523-25): rising edge shifts U125 16-bit output reg -> CTRL1[5]
                                     *   [7] = UNBLANK: CRT video unblank (1=visible, 0=blanked) */
#define DSY_VID_REG1E       0x001E  /* Init: 0x0000 */

#define DSY_CTRL1_ATTR_MASK     0x07    /* Bits [2:0]: Trace Plane color/attr bits [15:13] */
#define DSY_CTRL1_ATTR_BIT3     0x08    /* Bit 3: Trace Plane attribute bit 9 */
#define DSY_CTRL1_DATA_IN       0x20    /* Bit 5 (RO): Serial DATA IN from U125 VRS output shift reg MSB */
#define DSY_CTRL1_DUAL_AXIS     0x40    /* Bit 6: Half-scale (>>8 vs >>7) & dual-axis y=256 split */
#define DSY_CTRL1_MODE_BIT      DSY_CTRL1_DUAL_AXIS /* Legacy alias */

#define DSY_CTRL2_SDATA         0x01    /* Bit 0: Shared serial DATA OUT (CRT DAC & U125 VRS) */
#define DSY_CTRL2_BRITE_CLK     0x02    /* Bit 1: Rising edge shifts SDATA MSB-first -> 8-bit CRT intensity DAC */
#define DSY_CTRL2_COLOR_CLK     0x04    /* Bit 2: Rising edge shifts SDATA LSB-first -> 24-bit U125 Color Map */
#define DSY_CTRL2_VRS_IN_CLK    0x08    /* Bit 3: Rising edge shifts SDATA MSB-first -> 12-bit U125 capture cfg */
#define DSY_CTRL2_LOOPBACKEN_L  0x10    /* Bit 4: Active-low LOOPBACKEN(L): 0=64-word local DMA loopback FIFO (D1622), 1=EXP */
#define DSY_CTRL2_VRS_GATE      0x20    /* Bit 5: Rising edge captures 16-px slice at col 512 into U125 output reg */
#define DSY_CTRL2_VRS_OUT_CLK   0x40    /* Bit 6: Rising edge shifts U125 16-bit output reg left (MSB -> CTRL1[5]) */
#define DSY_CTRL2_UNBLANK       0x80    /* Bit 7: CRT video unblank (1=visible, 0=blanked) */
#define DSY_CTRL2_SCLK          DSY_CTRL2_BRITE_CLK    /* Legacy alias */
#define DSY_CTRL2_STROBE        DSY_CTRL2_COLOR_CLK    /* Legacy alias */
#define DSY_CTRL2_DIAG_EN       DSY_CTRL2_LOOPBACKEN_L /* Legacy alias */
#define DSY_VRS_CMAP_DEFAULT    0x053977UL /* Boot default 24-bit U125 Color Map (8 x 3-bit entries) */
#define DSY_CRT_DAC_DEFAULT     224        /* Default latched 8-bit CRT intensity DAC value */

/* PCS1: MC6845 / HD6345 CRT Controller (U515)
 * Raster timing on 8 MHz 80186 (R0=0x37, R1=0x2C, R4=0x24, R5=0x08, R6=0x23, R9=0x0F):
 *   56 chars/line x 4 cyc = 224 cyc/scanline (active H = 44 chars = 176 cyc)
 *   37 rows x 16 + 8 adjust = 600 scanlines/frame = 134,400 cyc/frame (~59.52 Hz)
 *   Active V = 35 rows = 560 scanlines; VBlank/VSync = scanlines 560..599 */
#define CRTC_ADDR_STATUS    0x0080  /* Write: register index 0..13; Read: status */
#define CRTC_DATA           0x0082  /* Write/Read: selected CRTC register */
#define CRTC_STATUS_VSYNC   0x20    /* Bit 5: Vertical Retrace / VSync active */

/* PCS2: Diagnostic Status / LED / Timing & Address Mux Latch (U600) */
#define DSY_DIAG_LATCH      0x0100  /* Word: [15]=probe trig, [9:8]=state, [7:0]=~POST code */
#define DSY_DIAG_LATCH_HI   0x0101  /* High byte: Diagnostic Timer Mux (TMR IN 0/1) & DRAM Addr Mux select */
#define DIAG_STATE_FAIL     0x0100
#define DIAG_STATE_RUNNING  0x0200
#define DIAG_STATE_PASSED   0x0300

/* U600 Diagnostic Timer Mux (0x0101) -> 80186 Timer 0 (TMR IN 0, T0CON EN|EXT=0x8004) */
#define DIAG_MUX_T0_TRACE_CAS   0x8B    /* Trace CAS: 500 kHz (CLK/16) */
#define DIAG_MUX_T0_BSRLOAD     0x9B    /* BSRLOAD: CLK/16 gated by H-active (44/56 chars = 176/224 cyc) */
#define DIAG_MUX_T0_BIT1_CAS    0xAB    /* Bit1 CAS: 250 kHz (CLK/32) */
#define DIAG_MUX_T0_ACCLK       0xBB    /* ACCLK: 500 kHz (CLK/16) */
#define DIAG_MUX_T0_TRACE_RAS   0xCB    /* Trace RAS: 500 kHz (CLK/16) */

/* U600 Diagnostic Timer Mux (0x0101) -> 80186 Timer 1 (TMR IN 1, T1CON EN|EXT=0x8004) */
#define DIAG_MUX_T1_CRTC_RW     0x93    /* CRTC R/W strobe (1 pulse per write to 0x0080/0x0082) */
#define DIAG_MUX_T1_B2HE        0xA3    /* B2HE: Bit Plane 1 (0x60000..0x6FFFF) access strobe */
#define DIAG_MUX_T1_B1LE        0xB3    /* B1LE: Bit Plane 2 (0x50000..0x5FFFF) access strobe */
#define DIAG_MUX_T1_V0LE        0xC3    /* V0LE: Trace Plane (0x70000..0x7FFFF) access strobe */
#define DIAG_MUX_T1_CRASTERSYNC 0xD3    /* Crastersync: 1 pulse per scanline (224 cycles) */
#define DIAG_MUX_T1_CFIELDSYNC  0xE3    /* Cfieldsync: 1 pulse per frame (600 scanlines / 134,400 cyc) */
#define DIAG_MUX_T1_DISPEN      0xF3    /* Dispen: 1 pulse per active display scanline (560/600) */

/* U600 Diagnostic DRAM Address Mux Readback Select (0x0101 -> read via 0x0280 / 0x0300) */
#define DIAG_MUX_ADDR_CRTC      0x83    /* Select CRTC Start Address (R12:R13 14-bit MA) mux readback */
#define DIAG_MUX_ADDR_MPU       0x87    /* Select MPU Bit Plane 2 (0x50000) latched DRAM RAS/CAS readback */

/* PCS3: Color Map / Palette LUT (U125, 7 active entries; zeroed in monochrome 11801) */
#define DSY_CMAP_BASE       0x0192  /* Ports 0x0192, 0x0194, ..., 0x019E (12-bit RGB in color models) */
#define DSY_CMAP_COUNT      7

/* PCS4..PCS6: Executive Processor (EXP) IBCS Interface & Diagnostic Addr Mux Readback */
#define IBCS_CMD_PORT       0x0200  /* PCS4 (A1=0): Raw 16-bit IBCS Command Port (DMA0 RX / DMA1 TX);
                                     *              read also clears diagnostic DRAM addr mux enable */
#define IBCS_WFM_ENC_PORT   0x0202  /* PCS4 (A1=1): Waveform Data Buffer (U622) + Attr Encoder (U533D/U632/U635):
                                     *              read converts signed 16-bit sample -> Trace Plane word:
                                     *                0x8000 -> 0x1000 (blank/idle sentinel)
                                     *                y = (w ^ 0x8000) >> (CTRL1&0x40 ? 8 : 7)
                                     *                0x7FFF -> bit11 (+FS), 0x8001 -> bit10 (-FS)
                                     *                CTRL1[2:0] -> [15:13], CTRL1[3] -> bit9 */
#define IBCS_CMD_ALT_PORT   IBCS_WFM_ENC_PORT /* Legacy alias */
#define IBCS_WFM_PORT       0x0280  /* PCS5: IBCS Last-Cmd Latch (no FIFO pop) OR DRAM Addr Mux Readback A */
#define IBCS_STATUS_PORT    0x0300  /* PCS6: IBCS Status (bit0=EXP->DSY RX ready) OR DRAM Addr Mux Readback B */
#define IBCS_LOOP_FIFO_CAP  64      /* 64-word local DMA loopback FIFO (D1622) when LOOPBACKEN(L)=0 */

/* ============================================================================
 * Video Memory Segments, 4-Level Monochrome P31 CRT & VRS Trace Plane Format
 * ============================================================================ */
#define SEG_BITPLANE2       0x5000  /* 0x50000..0x5D1FF (53,760 bytes = 0x6900 words) — Z-axis DIM */
#define SEG_BITPLANE1       0x6000  /* 0x60000..0x6D1FF (53,760 bytes = 0x6900 words) — Z-axis NORM */
#define SEG_TRACEPLANE      0x7000  /* 0x70000..0x7FFFF (8 slots x 0x1000 + slot 8 @ 0x8000 clip bounds) */
#define SEG_TRACE_DMA_BUF   0x78A0  /* 0x78A00: Waveform DMA staging buffer */
#define SEG_TRACE_CTRL      0x7900  /* 0x79000: Trace plane control/metadata */

/* Authentic 11801 9" Panasonic M22JPT3GH/M-ITC monochrome P31 green phosphor CRT:
 *   - Mounted vertically (portrait 560x704 square pixels) with Cartesian Y-up
 *     bottom-to-top deflection (fb_y = 703 - row, per 070-7041-00 p. 4-18).
 *   - Within each 16-bit LE word in BP1/BP2, bit 15 is highest Y, bit 0 is lowest Y.
 *   - 4-level Z-axis amplifier (A8 U600) with cmap_lut[0..6] zeroed in monochrome mode:
 *       idx 0 (BP2=0, BP1=0, PT=0): OFF    — dark P31 phosphor background
 *       idx 1 (BP2=0, BP1=1, PT=0): NORM   — text, borders, active readouts, selected box fill
 *       idx 2 (BP2=1, BP1=0, PT=0): DIM    — graticule dots, unselected box fills, secondary labels
 *       idx 3 (BP2=1, BP1=1, PT=0): BRIGHT — peak text inside NORM highlight boxes, bright markers
 *       idx 4..7 (Trace Plane PT=1): BRIGHT — vivid P31 phosphor green live waveform trace
 */
#define DSY_ZLEVEL_OFF      0       /* BP2=0, BP1=0, PT=0 */
#define DSY_ZLEVEL_NORM     1       /* BP1=1 (0x60000) */
#define DSY_ZLEVEL_DIM      2       /* BP2=1 (0x50000) */
#define DSY_ZLEVEL_BRIGHT   3       /* BP1|BP2 */
#define DSY_ZLEVEL_TRACE    4       /* Trace Plane (0x70000, idx 4..7 = BRIGHT) */

#define DSY_PLANE_WORDS     0x6900  /* 26,880 words = 53,760 bytes per bit plane */
#define DSY_COL_STRIDE      0x0060  /* 96 bytes (768 bits) per vertical scan column */
#define DSY_VISIBLE_COLS    560     /* Horizontal width: 35 CRTC rows x 16 scanlines */
#define DSY_VISIBLE_ROWS    704     /* Vertical height:  44 CRTC chars x 16 pixels (fb_y = 703 - row) */

/* VRS Trace Plane (0x70000..0x7FFFF) Min/Max Vector Word Format:
 *   8 waveform slots at slot*0x1000 + col*4 (col = 0..559): 4-byte LE (wmin, wmax) pair.
 *   Slot 8 at 0x8000 + col*4 holds hardware clipping bounds (clip_min, clip_max).
 *   Vertical span covers fb_y = (144 + y_min) .. (144 + y_max) in the 512-px graticule. */
#define DSY_TRACE_SLOT_STRIDE 0x1000 /* 4 KiB per VRS waveform slot (slots 0..7) */
#define DSY_TRACE_CLIP_OFF    0x8000 /* Slot 8 hardware clip bounds offset in Trace Plane */
#define DSY_TRACE_Y_OFFSET    144    /* Graticule bottom fb_y offset (fb_y = 144 + y[8:0]) */
#define DSY_TRACE_Y_MASK      0x01FF /* Bits [8:0]: 9-bit Y coordinate (0..511) */
#define DSY_TRACE_ATTR_BIT9   0x0200 /* Bit 9: Attribute flag from DSY_CTRL1[3] */
#define DSY_TRACE_UNDERRANGE  0x0400 /* Bit 10: -FS underrange flag (raw == 0x8001) */
#define DSY_TRACE_OVERRANGE   0x0800 /* Bit 11: +FS overrange flag (raw == 0x7FFF) */
#define DSY_TRACE_IDLE_WORD   0x1000 /* Bit 12: Blanking/empty sentinel (1 = hidden / idle clear) */
#define DSY_TRACE_SUPPRESS    0x1E00 /* Bits [12:9]: Any set bit suppresses trace in U125 VRS capture */
#define DSY_TRACE_COLOR_MASK  0xE000 /* Bits [15:13]: 3-bit color/priority (0=blank, 1..7=active) */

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
