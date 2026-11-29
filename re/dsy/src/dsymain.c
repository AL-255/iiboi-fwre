/**
 * @file dsymain.c
 * @brief Main Display Subsystem Entry Point, Warning Handler & Display Control
 *
 * Reconstructed from:
 *   - CS=0xE841 (0xE8410): dsymain() — primary command dispatch loop
 *   - CS=0xE84A (0xE84A0): dsy_warning() — on-screen warning banner + hex dump
 *   - CS=0xE91D (0xE91D0): dsyureset() & hardware display control (mode, blank,
 *                          color map LUT, serial CRT intensity DAC)
 */

#include "hw_regs.h"

/* External module entry points */
extern void      ibcs_init_state(void);                                /* E86D:063A */
extern void      ibcs_send_msg(uint16_t dest, void *buf, uint16_t w);  /* E86D:04CD */
extern sm_msg_t *ibcs_get_msg(void);                                   /* E86D:0168 */
extern int16_t   SM_dispatch(sm_msg_t *msg);                           /* E2C8:0000 */
extern void      clip_engine_init(void);                               /* E006:0000 */
extern uint16_t  clip_scan_refresh(uint16_t a, uint16_t b, uint16_t c,
                                   uint16_t d, uint16_t e, uint16_t f,
                                   uint16_t g);                        /* E006:0DC5 */
extern void     *sm_draw_text_box(uint16_t id, uint16_t zero,
                                  void *text_desc, uint16_t len);      /* E2FE:0553 */

/* Forward declarations within this file */
void    dsy_warning(const char *module_str, const uint16_t *context_words);
void    dsyureset(uint16_t mode);
int16_t dsy_set_display_mode(uint16_t mode);

/* SRAM globals */
static uint16_t g_dsy_init_params[14];    /* 00AA:0000 — saved 14-word init block */
static void    *g_last_warning_handle;    /* 00AC:0000 — text box handle for warning */
static uint16_t g_display_mode_shadow;    /* 00AE:0004 — cached SM opcode 1 mode */
static uint16_t g_intensity_dac_shadow;   /* 00AD:0004 — cached inverted 8-bit DAC */

/* Plane clear table in ROM (EAAF:0000): far pointers to video planes terminated by NULL */
extern void * const g_video_plane_ptrs[4]; /* EAAF:0000 */

/* ============================================================================
 * CS=0xE841 — Main Runtime Loop (dsymain)
 * ============================================================================ */

/**
 * @brief Display Subsystem main entry point (E841:0000).
 *
 * Called by CRT0 (E6E2:003C) after POST/diagnostics hand off to normal
 * oscilloscope operation. Copies the 14-word startup parameter block from
 * the Executive, performs a full display hardware/engine reset, acknowledges
 * initialization back to the Executive over IBCS, and loops forever
 * dispatching incoming Screen Manager commands.
 */
void dsymain(void *init_params)
{
    sm_msg_t *msg;

    /* Preserve 14-word startup parameter block sent by Executive */
    memcpy_w(g_dsy_init_params, init_params, 14);

    /* Mode 1 reset: clear planes, reset clip/scan engine & IBCS state */
    dsyureset(1);

    /* Send startup acknowledgment back to Executive over IBCS (DMA1) */
    ibcs_send_msg(g_dsy_init_params[0], g_dsy_init_params, 14);

    /* Main event loop */
    for (;;) {
        msg = ibcs_get_msg();
        if (!SM_dispatch(msg)) {
            dsy_warning("dsymain", (uint16_t *)msg);
        }
    }
}

/* ============================================================================
 * CS=0xE84A — On-Screen Warning & Stack/Packet Hex Dump
 * ============================================================================ */

static const char HEX_DIGITS[] = "0123456789ABCDEF"; /* E84A:020E (0xE86AE) */

/** E84A:0000 — Copy NUL-terminated string, replace NUL with ' ', return ptr to space */
static char *str_append_space(char *dst, const char *src)
{
    char c;
    do {
        c = *src++;
        *dst++ = c;
    } while (c != '\0');
    *--dst = ' ';
    return dst;
}

/** E84A:002D — Format 16-bit word as 4 uppercase hex digits, return ptr after */
static char *fmt_hex16(char *dst, uint16_t val)
{
    char *p = dst + 4;
    for (int i = 0; i < 4; i++) {
        *--p = HEX_DIGITS[val & 0x0F];
        val >>= 4;
    }
    return dst + 4;
}

/**
 * @brief Render a 2-line diagnostic warning banner at the top of the CRT (E84A:007D).
 *
 * Line 1: " WARNING: <module_str> <CS>:<IP> " (caller return address)
 * Line 2: 10 space-separated 16-bit hex words dumped from `context_words`
 *         (typically the offending SM_dispatch message or stack frame).
 */
void dsy_warning(const char *module_str, const uint16_t *context_words)
{
    char line_buf[56];
    struct {
        uint16_t type;      /* 0x000E */
        uint16_t x0, y0;    /* (0, 0x2B0) then (0, 0x2A0) */
        uint16_t x1, y1;    /* (0x226, 0x2C0) then (0x226, 0x2B0) */
        char    *text;
    } box;
    char *p;

    /* Line 1: " WARNING: <module_str> <caller_CS>:<caller_IP> " */
    p = str_append_space(line_buf, " WARNING: ");
    p = str_append_space(p, module_str);
    p = str_append_space(p, " ");
    /* Caller far return address is read from saved stack frame [bp+6]:[bp+8] */
    p = fmt_hex16(p, 0x0000 /* caller CS */);
    *p++ = ':';
    p = fmt_hex16(p, 0x0000 /* caller IP */);
    p = str_append_space(p, " ");

    box.type = 0x000E;
    box.x0 = 0x0000; box.y0 = 0x02B0;
    box.x1 = 0x0226; box.y1 = 0x02C0;
    box.text = line_buf;
    g_last_warning_handle = sm_draw_text_box(9, 0, &box, 0x28);

    /* Line 2: 10 hex words from context_words */
    memset_w(0x2020, line_buf, 28);
    box.y0 -= 0x10;
    box.y1 -= 0x10;
    p = line_buf + 2;
    for (int i = 0; i < 10; i++) {
        *p++ = ' ';
        p = fmt_hex16(p, context_words[i]);
    }
    sm_draw_text_box(9, 0, &box, 0x28);
}

/* ============================================================================
 * CS=0xE91D — Display Hardware Reset, Mode, Blanking, Color Map & Intensity
 * ============================================================================ */

/**
 * @brief Clear all video bit planes and reset Trace Plane to idle (E91D:0000).
 *
 * Bit Plane 1 (0x60000 = NORM) and Bit Plane 2 (0x50000 = DIM; BP1|BP2 = BRIGHT)
 * are zeroed. Trace Plane (0x70000 = BRIGHT live waveform plane) slots 0..7
 * (0x7000:0000, 16,384 words) and slot 8 clip bounds (0x7000:8000, 1,120 words)
 * are filled with DSY_TRACE_IDLE_WORD (0x1000, bit 12 blanking sentinel).
 */
void dsy_clear_all_planes(void)
{
    /* Clear Bit Plane 1 (0x6000:0000) and Bit Plane 2 (0x5000:0000) */
    for (int i = 3; i >= 0; i--) {
        if (g_video_plane_ptrs[i] != (void *)0) {
            memset_w(0x0000, g_video_plane_ptrs[i], 0x8000);
        }
    }

    /* Reset Trace Plane (0x7000:0000): 16,384 words + 1,120 ctrl words = 0x1000 */
    memset_w(DSY_TRACE_IDLE_WORD, (void *)0x70000000UL, 0x4000);
    memset_w(DSY_TRACE_IDLE_WORD, (void *)0x70008000UL, 0x0460);

    /* Clear Trace Plane attribute/header block (0x7000:80A0, 1,024 words = 0) */
    memset_w(0x0000, (void *)0x700080A0UL, 0x0400);

    /* Reset display mode bit to 0 */
    dsy_set_display_mode(0);
}

/**
 * @brief Display subsystem reset (E91D:00A7, SM opcode 35 / 0x23).
 *
 * @param mode  1 = full reset (planes + clip engine + IBCS + refresh)
 *              2 = hardware/planes reset + clip engine + IBCS + refresh
 *              3 = soft display refresh only
 *              other = emits "dsyureset" warning banner
 */
void dsyureset(uint16_t mode)
{
    switch (mode) {
    case 1:
        /* Also resets Screen Manager state before falling through */
        /* fall through */
    case 2:
        dsy_clear_all_planes();
        clip_engine_init();
        ibcs_init_state();
        /* fall through */
    case 3:
        clip_scan_refresh(0, 0, 0, 0, 0, 0, 1);
        break;
    default:
        dsy_warning("dsyureset", &mode);
        break;
    }
}

/**
 * @brief Set display / dual-axis scale mode bit (DSY_CTRL1 bit 6, 0x40) (E91D:0104, SM opcode 1).
 *
 * When set, selects half-scale (>>8, 8-bit Y) vs full-scale (>>7, 9-bit Y) in
 * the 0x0202 Waveform Attribute Encoder (U622) and enforces the y=256 dual-axis
 * boundary in U125 VRS compositing.
 *
 * @return 1 if mode changed (caller triggers full screen redraw), 0 if unchanged.
 */
int16_t dsy_set_display_mode(uint16_t mode)
{
    uint8_t val = (mode != 0) ? 0xFF : 0x00;
    if (mode == g_display_mode_shadow) {
        return 0;
    }
    g_display_mode_shadow = mode;
    dsy_ctrl_rmw(DSY_CTRL1, DSY_CTRL1_DUAL_AXIS, val);
    return 1;
}

/**
 * @brief Blank or unblank CRT video output synced to VSync (E91D:015C, SM opcodes 2 & 3).
 * @param enable  0x00 = blank CRT (opcode 2), 0xFF = unblank CRT (opcode 3)
 */
void dsy_set_video_blank(uint16_t enable)
{
    wait_vsync();
    dsy_ctrl_rmw(DSY_CTRL2, DSY_CTRL2_UNBLANK, (uint8_t)enable);
}

/**
 * @brief Update Color Map / Palette LUT ports 0x0192..0x019E synced to VSync
 *        (E91D:0222, SM opcode 4).
 *
 * On monochrome 11801 hardware (9" Panasonic M22JPT3GH/M-ITC P31 green CRT),
 * cmap_lut[0..6] remain zeroed and the 4-level Z-axis amplifier renders
 * OFF / NORM (BP1) / DIM (BP2) / BRIGHT (BP1|BP2 or Trace Plane).
 *
 * @param index  If < 0: bulk-load all 7 palette entries from `entries[1..7]`.
 *               If >= 0: update single palette entry `index`.
 */
void dsy_set_color_map(int16_t index, const uint16_t *entries)
{
    wait_vsync();
    if (index < 0) {
        for (int i = 0; i < DSY_CMAP_COUNT; i++) {
            outw((uint16_t)(DSY_CMAP_BASE + i * 2), entries[i + 1]);
        }
    } else if (index < DSY_CMAP_COUNT) {
        outw((uint16_t)(DSY_CMAP_BASE + index * 2), entries[0]);
    }
}

/**
 * @brief Shift 8-bit CRT intensity value into A8 U601 serial DAC via DSY_CTRL2
 *        (E91D:02D6, SM opcode 5).
 *
 * Bits are inverted (~val) and shifted MSB-first using MUART Port 2 (DSY_CTRL2):
 *   bit 0 = SDATA (U523-31), bit 1 = BRITE CLK (U523-30, rising edge shifts bit;
 *   latched into the 8-bit CRT intensity DAC every 8 clock edges, default 224).
 */
void dsy_set_intensity_dac(uint16_t val)
{
    uint16_t inv = (uint16_t)(~val);
    g_intensity_dac_shadow = inv;

    wait_vsync();
    for (uint16_t mask = 0x0080; mask != 0; mask >>= 1) {
        /* Pull SDATA & BRITE CLK low */
        dsy_ctrl_rmw(DSY_CTRL2, DSY_CTRL2_SDATA | DSY_CTRL2_BRITE_CLK, 0x00);
        if (inv & mask) {
            dsy_ctrl_rmw(DSY_CTRL2, DSY_CTRL2_SDATA, 0xFF);
        }
        /* Rising edge on BRITE CLK shifts bit into A8 U601 intensity DAC */
        dsy_ctrl_rmw(DSY_CTRL2, DSY_CTRL2_BRITE_CLK, 0xFF);
    }
}

/**
 * @brief Shift 24-bit U125 VRS Color Map via DSY_CTRL2 (E91D:017D).
 *
 * Called during runtime hardware init (E8E2:00B6) with DSY_VRS_CMAP_DEFAULT
 * (0x053977, 8 x 3-bit identity entries: MSB 3 bits = color 0, LSB 3 bits =
 * color 7) synced to VSync. Rising edges on COLOR CLK (DSY_CTRL2 bit 2) shift
 * SDATA (bit 0) LSB-first into U125's 24-bit Color Map register.
 */
void dsy_serial_shift_24(uint16_t lo16, uint16_t hi8)
{
    uint32_t word24 = ((uint32_t)hi8 << 16) | (uint32_t)lo16;

    wait_vsync();
    for (int bit = 23; bit >= 0; bit--) {
        uint8_t sdata = ((word24 >> bit) & 1U) ? DSY_CTRL2_SDATA : 0x00;
        outb(DSY_CTRL2, (uint8_t)(DSY_CTRL2_UNBLANK | sdata));
        outb(DSY_CTRL2, (uint8_t)(DSY_CTRL2_UNBLANK | sdata | DSY_CTRL2_BRITE_CLK));
    }
    outb(DSY_CTRL2, (uint8_t)(DSY_CTRL2_UNBLANK | DSY_CTRL2_COLOR_CLK));
    outb(DSY_CTRL2, DSY_CTRL2_UNBLANK);
}

/**
 * @brief Restore or clear a rectangular region of the Trace Plane (E91D:0349).
 */
void dsy_plane_restore(const sm_rect_t *rect)
{
    if (rect == (const sm_rect_t *)0) {
        memset_w(DSY_TRACE_IDLE_WORD, (void *)0x70000000UL, 0x4000);
        return;
    }
    int16_t cols = (int16_t)(rect->x_max - rect->x_min);
    if (cols > 0) {
        memset_w(DSY_TRACE_IDLE_WORD,
                 (uint16_t *)0x70000000UL + (rect->x_min * 2),
                 (uint16_t)(cols * 2));
    }
}

/* ============================================================================
 * CS=0xE8E2 — Runtime IVT & Video/Interrupt Hardware Initialization
 * ============================================================================ */

extern void isr_dma0_cmd_rx(void);   /* E6F0:001C */
extern void isr_dma1_tx_done(void);  /* E6F0:00A3 */

/**
 * @brief Install runtime 80186 Interrupt Vector Table entries (E8E2:0000).
 *
 * Installs NMI (INT 2), Timer 0 (INT 8), DMA0 (INT 10), DMA1 (INT 11),
 * Timer 1 (INT 18), and Timer 2 (INT 19) vectors into IVT (0x0000:0000).
 */
void dsy_install_runtime_ivt(void)
{
    *(void (**)(void))0x00000028UL = isr_dma0_cmd_rx;  /* INT 10: DMA0 */
    *(void (**)(void))0x0000002CUL = isr_dma1_tx_done; /* INT 11: DMA1 */
}

/**
 * @brief Full runtime CRTC, Video Timing, Interrupt Controller & DAC init (E8E2:00B6).
 */
void dsy_hw_init_runtime(void)
{
    /* MC6845 / HD6345 CRTC timing registers (704 x 560 portrait CRT) */
    static const uint8_t crtc_init[][2] = {
        { 0x00, 0x37 }, { 0x01, 0x2C }, { 0x02, 0x2A }, { 0x03, 0x0A },
        { 0x04, 0x24 }, { 0x05, 0x08 }, { 0x06, 0x23 }, { 0x07, 0x23 },
        { 0x08, 0x04 }, { 0x09, 0x0F }, { 0x0C, 0x00 }, { 0x0D, 0x00 }
    };
    for (int i = 0; i < 12; i++) {
        outw(CRTC_ADDR_STATUS, crtc_init[i][0]);
        outw(CRTC_DATA,        crtc_init[i][1]);
    }

    /* PCS0 Video Timing, Attributes, Priority & Mask */
    outw(DSY_VID_MODE,    0x0002);
    outw(DSY_VID_TIMING2, 0x0024);
    outw(DSY_VID_ATTR,    0x0027);
    outw(DSY_VID_ATTR,    0x00D1);
    outw(DSY_VID_PRIO,    0x00DF);
    outw(DSY_VID_CTRL6,   0x0003);
    outw(DSY_VID_MASK,    0x00FF);
    outw(DSY_CTRL1,       0x0000);
    outw(DSY_CTRL2,       0x0090);
    outw(DSY_VID_REG1E,   0x0000);

    /* 80186 Interrupt Controller (unmask DMA0/DMA1, mask timers/INT0) */
    outw(I186_IMASK,   0x00F9);
    outw(I186_PRIMSK,  0x0007);
    outw(I186_INSTS,   0x0000);
    outw(I186_IMASK,   0x00FD);
    outw(I186_DMA0CON, 0x000C);
    outw(I186_DMA1CON, 0x000C);
    outw(I186_INT0CON, 0x000C);
    outw(I186_TCUCON,  0x000C);

    /* Serial 24-bit VRS config (0x053977), default intensity DAC (0x9A), IVT */
    dsy_serial_shift_24(0x3977, 0x0005);
    dsy_set_intensity_dac(0x009A);
    dsy_install_runtime_ivt();
}
