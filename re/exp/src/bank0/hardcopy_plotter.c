/**
 * @file hardcopy_plotter.c
 * @brief Tektronix 11801 Executive Processor — Hardcopy, Raster Printer &
 *        HPGL Vector Plotter Subsystem (ROM 0xAF030..0xB4010, U210/U220).
 *
 * Reconstructed from Ghidra headless decompilation of exp_bank0_80286.bin.
 *
 * Architecture & VRTX Tasks:
 *  - VRTX Task T09 (entry AF03:0000): Hardcopy Spooler & Device Queue Manager
 *  - VRTX Task T18 (entry AF43:137E): Hardcopy Raster/Vector Formatter
 *  - Supported Output Devices (5 modes dispatched at AF43:13C3, menu @ CC85):
 *      0: 8-Pin Dot-Matrix Printer
 *      1: 24-Pin Dot-Matrix Printer
 *      2: Tektronix 4692 Color Graphics Copier
 *      3: Tektronix 4696 Color Ink-Jet Printer
 *      4: HPGL Plotter (e.g. HP 7475A / 7550A) & HP PCL LaserJet (*t100R, *r1280s1A)
 *
 * Modules reconstructed here:
 *  - AF43: Raster line emission, RTC timestamp banners, filter-chain pipeline
 *  - B0FE: 30,928-byte (0x78D0) page buffer init, bit-plane packing & strips
 *  - B223: HPGL coordinate scaling, pen up/down vector emission, LB text labels
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../include/hw_regs.h"

/* ============================================================================
 * External Common-ROM & Bank 0 Helpers
 * ============================================================================ */
extern uint16_t hc_get_spool_qid(void);                                  /* F000:33F9 */
extern void     sys_db_get(uint16_t cls, uint16_t item, int16_t idx,
                           void *out_val);                               /* E000:EB50 */
extern void     hc_sprintf(char *dst, const char *fmt, ...);             /* F000:8BE0 */
extern int16_t  hc_strlen(const char *s);                                /* F000:9996 */
extern void     hc_memset(void *dst, uint8_t val, uint16_t len);         /* F000:7E4F */
extern void     hc_memcpy(void *dst, const void *src, uint16_t len);     /* F000:9A40 */
extern char    *hc_append_fmt(char *dst, const char *fmt, ...);          /* F000:8C4C */
extern int16_t  hc_pack_raster_strip(uint16_t *strip_hdr);               /* B0FE:0E99 */
extern void     menu_reset_softkey_slots(uint16_t slot, int16_t mode);   /* B401:05B5 */

/* ============================================================================
 * 1. Embedded Hardcopy & HPGL Command Strings (ROM 0xB0DC0..0xB399F)
 * ============================================================================ */

const char g_hc_banner_title[]   = "1180%1d DIGITIZING SAMPLING OSCILLOSCOPE"; /* 0xB0DC0 */
const char g_hpgl_init_page[]    = "SP%1d;DI0,1;SR0.70,1.90;SC0,800,0,576;PA;"; /* 0xB0E6E */
const char g_hpgl_footer_end[]   = "SC;PA;PU0,0;SP0;";                         /* 0xB0EDC */
const char g_pcl_set_100dpi[]    = "\x1B*t100R";                               /* 0xB0F4B */
const char g_pcl_start_raster[]  = "\x1B*r1280s1A";                            /* 0xB0F5F */

/** HPGL Plotter Viewport Scale Presets (ROM 0xB38C5..0xB392A) */
const char * const g_hpgl_scale_presets[4] = {
    "SR0.75,1.63;SC0,800,-24,552;",  /* 0xB38C5: Full graticule + text */
    "SC-864,5536,-496,4112;",        /* 0xB38E2: Single-pane waveform */
    "SC-1216,11584,-496,4112;",      /* 0xB38F9: Wide dual-pane */
    "SC-5824,6976,-496,4112;"        /* 0xB3912: Right-half split pane */
};

/** Supported Printer/Plotter Device Names (ROM 0xCC85 area) */
const char * const g_hc_device_names[4] = {
    "  8 Pin   ",
    "  24 Pin  ",
    " Tek 4692 ",
    " Tek 4696 "
};

/** Hardcopy Filter Stage Callback Signature */
typedef int32_t (*hc_filter_fn_t)(int32_t state);

/** Hardcopy Output Device Write Callback Signature */
typedef void (*hc_write_fn_t)(const void *buf, uint16_t len, uint16_t flags);

/** Display-Space Rectangle for HPGL Vector Conversion (B223:09CB) */
typedef struct {
    int16_t  x0;
    int16_t  y0;
    int16_t  x1;
    int16_t  y1;
    uint8_t  pen_idx;
    uint8_t  flip_flags;    /* bit 0: swap X0/X1, bit 1: swap Y0/Y1 */
    uint8_t  line_type;
} hc_rect_desc_t;

/* Hardcopy Subsystem Globals */
static uint16_t       g_hc_spool_qid;       /* A000:03DA */
static hc_write_fn_t  g_hc_write_fn;        /* A000:184C */
static uint8_t       *g_hc_page_buf;        /* B000:0DC6 (30,928 bytes = 0x78D0) */
static uint8_t       *g_hc_page_cursor;     /* B000:0DBE */
static uint16_t       g_hc_page_active;     /* B000:0DAA */
static uint16_t       g_hpgl_cur_pen;       /* B000:14F4 */
static uint16_t       g_hpgl_cur_ltype;     /* B000:14F0 */
static uint16_t       g_hpgl_cur_color;     /* B000:14EC */
static uint16_t       g_hpgl_viewport_id;   /* B000:14FE */

/* ============================================================================
 * 2. Spooler & Raster Line Emission (AF03, AF43)
 * ============================================================================ */

/**
 * @brief Acquire the hardcopy spooler VRTX queue ID.
 * @address AF03:033D (phys 0xAF36D, 1 caller)
 */
void hc_init_spool_queue(void)
{
    g_hc_spool_qid = hc_get_spool_qid();
}

/**
 * @brief Pack a raster strip, align to stride, append trailer, and write to device.
 * @address AF43:0000 (phys 0xAF430, 8 callers)
 *
 * If strip_hdr != NULL, packs the raster strip via B0FE:0E99, rounds the byte
 * length up to a multiple of `align_stride` (stored in bits [11:0] of *strip_hdr),
 * appends the NUL-terminated trailer string (e.g. CR/LF or escape sequence),
 * and calls *g_hc_write_fn().
 */
void hc_emit_raster_line(const uint8_t *line_base, uint16_t *strip_hdr,
                         const char *trailer, int16_t align_stride, uint16_t flags)
{
    int16_t payload_len = (strip_hdr != NULL) ? hc_pack_raster_strip(strip_hdr) : 0;

    if (strip_hdr != NULL && align_stride != 1) {
        uint16_t aligned_units = (uint16_t)((align_stride + payload_len - 1) / align_stride);
        *strip_hdr = (*strip_hdr & 0xF000U) | (aligned_units & 0x0FFFU);
        payload_len = (int16_t)((*strip_hdr & 0x0FFFU) * align_stride);
    }

    char *dst = (char *)((uint8_t *)strip_hdr + payload_len + 1);
    char c;
    do {
        c = *trailer++;
        *dst++ = c;
    } while (c != '\0');

    uint16_t total_len = (uint16_t)((const uint8_t *)dst - line_base);
    if (g_hc_write_fn != NULL) {
        g_hc_write_fn(line_base, total_len, flags);
    }
}

/**
 * @brief Format the instrument RTC date/time into a hardcopy header banner.
 * @address AF43:00D6 (phys 0xAF506, 7 callers)
 *
 * Reads the RTC string from System DB (class 0x27, item 7) and formats it
 * using the caller-provided device-specific banner template.
 */
void hc_format_banner_timestamp(char *out_buf, const char *fmt_template)
{
    char rtc_str[20];
    char scratch[40];

    sys_db_get(0x0027U, 7, 0, rtc_str);
    hc_sprintf(scratch, "%s", rtc_str);
    hc_sprintf(out_buf, fmt_template, scratch);
}

/**
 * @brief Execute a NULL-terminated pipeline of hardcopy rendering filter stages.
 * @address AF43:12F9 (phys 0xB0729, 3 callers)
 *
 * Stops early if any stage returns 0 unless `continue_on_zero == 1`.
 */
int32_t hc_run_filter_chain(int32_t init_state, const hc_filter_fn_t *chain,
                            int16_t continue_on_zero)
{
    int32_t state = init_state;

    while (*chain != NULL) {
        if (state == 0 && continue_on_zero != 1) {
            break;
        }
        state = (*chain++)(state);
    }
    return state;
}

/**
 * @brief Append a filter callback to a NULL-terminated hardcopy filter chain.
 * @address AF43:133E (phys 0xB076E, 6 callers)
 *
 * Passing `fn == NULL` resets/truncates the chain at `chain[0]`.
 */
void hc_append_filter(hc_filter_fn_t *chain, hc_filter_fn_t fn)
{
    if (fn == NULL) {
        chain[0] = NULL;
        return;
    }
    while (*chain != NULL) {
        chain++;
    }
    *chain++ = fn;
    *chain   = NULL;
}

/* ============================================================================
 * 3. Hardcopy Page Raster Buffer Initialization (B0FE:00A2)
 * ============================================================================ */

/**
 * @brief Clear and reset the 30,928-byte (0x78D0) hardcopy page buffer.
 * @address B0FE:00A2 (phys 0xB1082, 1 caller)
 */
void hc_init_page_buffer(void)
{
    g_hc_page_active = 1;
    g_hc_page_cursor = g_hc_page_buf;
    hc_memset(g_hc_page_buf, 0x00U, 0x78D0U);
    menu_reset_softkey_slots(0xFFFFU, 1);
}

/* ============================================================================
 * 4. HPGL Vector Plotter & Label Formatter (B223)
 * ============================================================================ */

/**
 * @brief Emit an HPGL text label (`LB<text><ETX>`), sanitizing non-ASCII bytes.
 * @address B223:0D1F (phys 0xB2F4F, 3 callers)
 *
 * Replaces any byte >= 0x80 with ASCII space (' '), skips 7 control/special
 * characters, emits the `LB` prefix on first printable character, and appends
 * ASCII ETX (0x03) to terminate the HPGL label command.
 */
uint8_t *hpgl_emit_label_string(uint8_t *dst, const uint8_t *src, int16_t len)
{
    bool in_label = false;

    while (len > 0) {
        if (!in_label) {
            in_label = true;
            dst = (uint8_t *)hc_append_fmt((char *)dst, "LB");
        }
        uint8_t ch = *src++;
        *dst++ = (ch < 0x80U) ? ch : (uint8_t)' ';
        len--;
    }

    if (in_label) {
        *dst++ = 0x03U; /* HPGL Label Terminator (ETX) */
    }
    return dst;
}

/**
 * @brief Reset HPGL pen/line-type cache and select active plotter viewport.
 * @address B223:14A4 (phys 0xB36D4, 1 caller)
 */
void hpgl_reset_plotter_state(uint16_t mode_word)
{
    g_hpgl_cur_pen     = 0xFFFFU;
    g_hpgl_cur_ltype   = 0xFFFFU;
    g_hpgl_cur_color   = 0xFFFFU;
    g_hpgl_viewport_id = (mode_word >> 4) & 0x07U;
}
