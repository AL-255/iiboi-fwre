#include "front_panel.h"
#include "emu_common.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef HAVE_SDL2
#include <SDL.h>
#endif

/* ============================================================================
 * Compact 5x7 ASCII Bitmap Font (0x20..0x7E) — Zero External Dependencies
 * Each glyph is 5 columns x 7 rows, bit 0 = top row, bit 6 = bottom row.
 * ============================================================================ */
static const uint8_t k_font5x7[96][5] = {
    {0x00,0x00,0x00,0x00,0x00}, /* ' ' */
    {0x00,0x00,0x5F,0x00,0x00}, /* '!' */
    {0x00,0x07,0x00,0x07,0x00}, /* '"' */
    {0x14,0x7F,0x14,0x7F,0x14}, /* '#' */
    {0x24,0x2A,0x7F,0x2A,0x12}, /* '$' */
    {0x23,0x13,0x08,0x64,0x62}, /* '%' */
    {0x36,0x49,0x55,0x22,0x50}, /* '&' */
    {0x00,0x05,0x03,0x00,0x00}, /* '\'' */
    {0x00,0x1C,0x22,0x41,0x00}, /* '(' */
    {0x00,0x41,0x22,0x1C,0x00}, /* ')' */
    {0x14,0x08,0x3E,0x08,0x14}, /* '*' */
    {0x08,0x08,0x3E,0x08,0x08}, /* '+' */
    {0x00,0x50,0x30,0x00,0x00}, /* ',' */
    {0x08,0x08,0x08,0x08,0x08}, /* '-' */
    {0x00,0x60,0x60,0x00,0x00}, /* '.' */
    {0x20,0x10,0x08,0x04,0x02}, /* '/' */
    {0x3E,0x51,0x49,0x45,0x3E}, /* '0' */
    {0x00,0x42,0x7F,0x40,0x00}, /* '1' */
    {0x42,0x61,0x51,0x49,0x46}, /* '2' */
    {0x21,0x41,0x45,0x4B,0x31}, /* '3' */
    {0x18,0x14,0x12,0x7F,0x10}, /* '4' */
    {0x27,0x45,0x45,0x45,0x39}, /* '5' */
    {0x3C,0x4A,0x49,0x49,0x30}, /* '6' */
    {0x01,0x71,0x09,0x05,0x03}, /* '7' */
    {0x36,0x49,0x49,0x49,0x36}, /* '8' */
    {0x06,0x49,0x49,0x29,0x1E}, /* '9' */
    {0x00,0x36,0x36,0x00,0x00}, /* ':' */
    {0x00,0x56,0x36,0x00,0x00}, /* ';' */
    {0x08,0x14,0x22,0x41,0x00}, /* '<' */
    {0x14,0x14,0x14,0x14,0x14}, /* '=' */
    {0x00,0x41,0x22,0x14,0x08}, /* '>' */
    {0x02,0x01,0x51,0x09,0x06}, /* '?' */
    {0x32,0x49,0x79,0x41,0x3E}, /* '@' */
    {0x7E,0x11,0x11,0x11,0x7E}, /* 'A' */
    {0x7F,0x49,0x49,0x49,0x36}, /* 'B' */
    {0x3E,0x41,0x41,0x41,0x22}, /* 'C' */
    {0x7F,0x41,0x41,0x22,0x1C}, /* 'D' */
    {0x7F,0x49,0x49,0x49,0x41}, /* 'E' */
    {0x7F,0x09,0x09,0x09,0x01}, /* 'F' */
    {0x3E,0x41,0x49,0x49,0x7A}, /* 'G' */
    {0x7F,0x08,0x08,0x08,0x7F}, /* 'H' */
    {0x00,0x41,0x7F,0x41,0x00}, /* 'I' */
    {0x20,0x40,0x41,0x3F,0x01}, /* 'J' */
    {0x7F,0x08,0x14,0x22,0x41}, /* 'K' */
    {0x7F,0x40,0x40,0x40,0x40}, /* 'L' */
    {0x7F,0x02,0x0C,0x02,0x7F}, /* 'M' */
    {0x7F,0x04,0x08,0x10,0x7F}, /* 'N' */
    {0x3E,0x41,0x41,0x41,0x3E}, /* 'O' */
    {0x7F,0x09,0x09,0x09,0x06}, /* 'P' */
    {0x3E,0x41,0x51,0x21,0x5E}, /* 'Q' */
    {0x7F,0x09,0x19,0x29,0x46}, /* 'R' */
    {0x46,0x49,0x49,0x49,0x31}, /* 'S' */
    {0x01,0x01,0x7F,0x01,0x01}, /* 'T' */
    {0x3F,0x40,0x40,0x40,0x3F}, /* 'U' */
    {0x1F,0x20,0x40,0x20,0x1F}, /* 'V' */
    {0x3F,0x40,0x38,0x40,0x3F}, /* 'W' */
    {0x63,0x14,0x08,0x14,0x63}, /* 'X' */
    {0x07,0x08,0x70,0x08,0x07}, /* 'Y' */
    {0x61,0x51,0x49,0x45,0x43}, /* 'Z' */
    {0x00,0x7F,0x41,0x41,0x00}, /* '[' */
    {0x02,0x04,0x08,0x10,0x20}, /* '\\' */
    {0x00,0x41,0x41,0x7F,0x00}, /* ']' */
    {0x04,0x02,0x01,0x02,0x04}, /* '^' */
    {0x40,0x40,0x40,0x40,0x40}, /* '_' */
    {0x00,0x01,0x02,0x04,0x00}, /* '`' */
    {0x20,0x54,0x54,0x54,0x78}, /* 'a' */
    {0x7F,0x48,0x44,0x44,0x38}, /* 'b' */
    {0x38,0x44,0x44,0x44,0x20}, /* 'c' */
    {0x38,0x44,0x44,0x48,0x7F}, /* 'd' */
    {0x38,0x54,0x54,0x54,0x18}, /* 'e' */
    {0x08,0x7E,0x09,0x01,0x02}, /* 'f' */
    {0x0C,0x52,0x52,0x52,0x3E}, /* 'g' */
    {0x7F,0x08,0x04,0x04,0x78}, /* 'h' */
    {0x00,0x44,0x7D,0x40,0x00}, /* 'i' */
    {0x20,0x40,0x44,0x3D,0x00}, /* 'j' */
    {0x7F,0x10,0x28,0x44,0x00}, /* 'k' */
    {0x00,0x41,0x7F,0x40,0x00}, /* 'l' */
    {0x7C,0x04,0x18,0x04,0x78}, /* 'm' */
    {0x7C,0x08,0x04,0x04,0x78}, /* 'n' */
    {0x38,0x44,0x44,0x44,0x38}, /* 'o' */
    {0x7C,0x14,0x14,0x14,0x08}, /* 'p' */
    {0x08,0x14,0x14,0x18,0x7C}, /* 'q' */
    {0x7C,0x08,0x04,0x04,0x08}, /* 'r' */
    {0x48,0x54,0x54,0x54,0x20}, /* 's' */
    {0x04,0x3F,0x44,0x40,0x20}, /* 't' */
    {0x3C,0x40,0x40,0x20,0x7C}, /* 'u' */
    {0x1C,0x20,0x40,0x20,0x1C}, /* 'v' */
    {0x3C,0x40,0x30,0x40,0x3C}, /* 'w' */
    {0x44,0x28,0x10,0x28,0x44}, /* 'x' */
    {0x0C,0x50,0x50,0x50,0x3C}, /* 'y' */
    {0x44,0x64,0x54,0x4C,0x44}, /* 'z' */
    {0x00,0x08,0x36,0x41,0x00}, /* '{' */
    {0x00,0x00,0x7F,0x00,0x00}, /* '|' */
    {0x00,0x41,0x36,0x08,0x00}, /* '}' */
    {0x10,0x08,0x08,0x10,0x08}, /* '~' */
    {0x00,0x00,0x00,0x00,0x00}
};

/* ============================================================================
 * Front-Panel Layout Geometry (Authentic Tektronix 11801)
 * Matches real Tektronix 11801 front panel:
 *   - Left half (0..638): Portrait 448x564 CRT + MENUS/TOUCH PANEL column + 2 stacked rotary knobs
 *   - Right half (642..1160): ACQUISITION/POWER top strip + 4 vertical plug-in bays + BNC/SMA jacks
 * ============================================================================ */

typedef struct {
    const char *label;
    const char *label2;      /* Optional 2nd line for tall Tektronix labels */
    const char *key_hint;
    fp_rect_t   rect;        /* Tactile light-grey pushbutton rect */
    fp_rect_t   lbl_rect;    /* Adjacent backlit indicator / label rect */
    bool        top_label;   /* True for top-row horizontal buttons (label above) */
    int         led_src;     /* 0..7 = 8279 LED bit, 8..10 = fp_led_ctrl[0] bits 2..4 */
} fp_button_def_t;

static const fp_button_def_t k_buttons[EXP_FP_NUM_BUTTONS] = {
    /* Hardware-verified 8279 Sensor Matrix bit mapping (bits 0x30..0x36, 0x38..0x3B):
     *   0 (0x30) WAVEFORM          1 (0x31) TRIGGER          2 (0x32) MEASURE
     *   3 (0x33) STORE/RECALL      4 (0x34) ENHANCED ACC     5 (0x35) TOUCH PANEL ON/OFF
     *   6 (0x36) UTILITY           7 (0x38) RUN/STOP         8 (0x39) AUTOSET
     *   9 (0x3A) HARDCOPY         10 (0x3B) SEQUENCE SETTING */
    { "WAVEFORM", NULL,       "1",   { 696,  82, 46, 28 }, { 630,  86, 60, 20 }, false,  0 },
    { "TRIGGER",  NULL,       "2",   { 696, 126, 46, 28 }, { 630, 130, 60, 20 }, false,  1 },
    { "MEASURE",  NULL,       "3",   { 696, 170, 46, 28 }, { 630, 174, 60, 20 }, false,  2 },
    { "STORE/",   "RECALL",   "4",   { 696, 214, 46, 28 }, { 630, 218, 60, 20 }, false,  3 },
    { "ENHANCED", "ACCURACY", "5",   { 696, 258, 46, 28 }, { 630, 262, 60, 20 }, false,  4 },
    { "ON",       "OFF",      "T",   { 696, 386, 46, 28 }, { 636, 386, 46, 15 }, false,  5 },
    { "UTILITY",  NULL,       "6",   { 696, 302, 46, 28 }, { 630, 306, 60, 20 }, false,  6 },
    { "RUN",      "STOP",     "SPC", { 856,  64, 48, 28 }, { 790,  72, 52, 16 }, false,  8 },
    { "AUTOSET",  NULL,       "A",   { 936,  64, 48, 28 }, { 932,  44, 56, 14 }, true,  -1 },
    { "HARDCOPY", NULL,       "H",   { 1016, 64, 48, 28 }, { 1010, 44, 60, 14 }, true,  -1 },
    { "SEQUENCE", "SETTING",  "S",   { 1096, 64, 48, 28 }, { 1090, 40, 60, 18 }, true,  -1 }
};

typedef struct {
    const char *label;
    const char *port_tag;
    int         cx, cy, radius;
    fp_rect_t   dec_btn;
    fp_rect_t   inc_btn;
} fp_knob_def_t;

static const fp_knob_def_t k_knobs[3] = {
    { "KNOB 1", "0x202C",  686, 526, 48, { 630, 566, 20, 18 }, { 722, 566, 20, 18 } },
    { "KNOB 2", "0x202E",  686, 678, 48, { 630, 718, 20, 18 }, { 722, 718, 20, 18 } },
    { "INTENS", "CRT",    1204,  66, 20, { 1172, 92, 26, 16 }, { 1210, 92, 26, 16 } }
};

/* Emulator control buttons in bottom telemetry bar: 1x-5x scale slider, RESET & Fast Mode */
static const fp_rect_t k_scale_rect     = {  968, 810, 170, 38 };
static const int       k_scale_track_x0 = 984;
static const int       k_scale_track_step = 34; /* 5 discrete stops: 984, 1018, 1052, 1086, 1120 */
static const fp_rect_t k_reset_rect     = { 1146, 810,  88, 38 };
static const fp_rect_t k_fast_mode_rect = { 1242, 810, 104, 38 };

/* ============================================================================
 * Software RGB24 Drawing Primitives
 * ============================================================================ */

static inline void put_px(uint8_t *buf, int x, int y, uint8_t r, uint8_t g, uint8_t b) {
    if (x < 0 || x >= PANEL_WIDTH || y < 0 || y >= PANEL_HEIGHT) return;
    size_t p = ((size_t)y * PANEL_WIDTH + (size_t)x) * 3;
    buf[p + 0] = r;
    buf[p + 1] = g;
    buf[p + 2] = b;
}

static inline void blend_px(uint8_t *buf, int x, int y, uint8_t r, uint8_t g, uint8_t b, uint8_t alpha) {
    if (x < 0 || x >= PANEL_WIDTH || y < 0 || y >= PANEL_HEIGHT) return;
    size_t p = ((size_t)y * PANEL_WIDTH + (size_t)x) * 3;
    uint32_t a = alpha;
    uint32_t inv = 255U - a;
    buf[p + 0] = (uint8_t)((buf[p + 0] * inv + r * a) / 255U);
    buf[p + 1] = (uint8_t)((buf[p + 1] * inv + g * a) / 255U);
    buf[p + 2] = (uint8_t)((buf[p + 2] * inv + b * a) / 255U);
}

static void fill_rect(uint8_t *buf, int x, int y, int w, int h, uint8_t r, uint8_t g, uint8_t b) {
    int x0 = (x < 0) ? 0 : x;
    int y0 = (y < 0) ? 0 : y;
    int x1 = (x + w > PANEL_WIDTH) ? PANEL_WIDTH : (x + w);
    int y1 = (y + h > PANEL_HEIGHT) ? PANEL_HEIGHT : (y + h);
    for (int yy = y0; yy < y1; yy++) {
        uint8_t *row = buf + ((size_t)yy * PANEL_WIDTH + (size_t)x0) * 3;
        for (int xx = x0; xx < x1; xx++) {
            row[0] = r; row[1] = g; row[2] = b;
            row += 3;
        }
    }
}

static void draw_rect_outline(uint8_t *buf, int x, int y, int w, int h, uint8_t r, uint8_t g, uint8_t b) {
    fill_rect(buf, x, y, w, 1, r, g, b);
    fill_rect(buf, x, y + h - 1, w, 1, r, g, b);
    fill_rect(buf, x, y, 1, h, r, g, b);
    fill_rect(buf, x + w - 1, y, 1, h, r, g, b);
}

static void draw_bevel_rect(uint8_t *buf, int x, int y, int w, int h,
                            uint8_t r, uint8_t g, uint8_t b, bool sunken) {
    fill_rect(buf, x, y, w, h, r, g, b);
    uint8_t hi_r = (uint8_t)(r + 36 > 255 ? 255 : r + 36);
    uint8_t hi_g = (uint8_t)(g + 36 > 255 ? 255 : g + 36);
    uint8_t hi_b = (uint8_t)(b + 36 > 255 ? 255 : b + 36);
    uint8_t lo_r = (uint8_t)(r > 36 ? r - 36 : 0);
    uint8_t lo_g = (uint8_t)(g > 36 ? g - 36 : 0);
    uint8_t lo_b = (uint8_t)(b > 36 ? b - 36 : 0);
    if (sunken) {
        fill_rect(buf, x, y, w, 2, lo_r, lo_g, lo_b);
        fill_rect(buf, x, y, 2, h, lo_r, lo_g, lo_b);
        fill_rect(buf, x, y + h - 2, w, 2, hi_r, hi_g, hi_b);
        fill_rect(buf, x + w - 2, y, 2, h, hi_r, hi_g, hi_b);
    } else {
        fill_rect(buf, x, y, w, 2, hi_r, hi_g, hi_b);
        fill_rect(buf, x, y, 2, h, hi_r, hi_g, hi_b);
        fill_rect(buf, x, y + h - 2, w, 2, lo_r, lo_g, lo_b);
        fill_rect(buf, x + w - 2, y, 2, h, lo_r, lo_g, lo_b);
    }
}

static void fill_circle(uint8_t *buf, int cx, int cy, int rad, uint8_t r, uint8_t g, uint8_t b) {
    int r2 = rad * rad;
    for (int dy = -rad; dy <= rad; dy++) {
        for (int dx = -rad; dx <= rad; dx++) {
            if (dx * dx + dy * dy <= r2) {
                put_px(buf, cx + dx, cy + dy, r, g, b);
            }
        }
    }
}

static void draw_circle_ring(uint8_t *buf, int cx, int cy, int rad, int thickness,
                             uint8_t r, uint8_t g, uint8_t b, uint8_t alpha) {
    int ro2 = rad * rad;
    int ri = rad - thickness;
    int ri2 = (ri > 0) ? ri * ri : 0;
    for (int dy = -rad; dy <= rad; dy++) {
        for (int dx = -rad; dx <= rad; dx++) {
            int d2 = dx * dx + dy * dy;
            if (d2 <= ro2 && d2 >= ri2) {
                blend_px(buf, cx + dx, cy + dy, r, g, b, alpha);
            }
        }
    }
}

static void draw_line(uint8_t *buf, int x0, int y0, int x1, int y1,
                      uint8_t r, uint8_t g, uint8_t b, int thick) {
    int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
    int dy = -abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
    int err = dx + dy;
    for (;;) {
        for (int ty = -thick / 2; ty <= thick / 2; ty++) {
            for (int tx = -thick / 2; tx <= thick / 2; tx++) {
                put_px(buf, x0 + tx, y0 + ty, r, g, b);
            }
        }
        if (x0 == x1 && y0 == y1) break;
        int e2 = 2 * err;
        if (e2 >= dy) { err += dy; x0 += sx; }
        if (e2 <= dx) { err += dx; y0 += sy; }
    }
}

static void draw_text(uint8_t *buf, int x, int y, const char *s, int scale,
                      uint8_t r, uint8_t g, uint8_t b) {
    if (!s || scale < 1) return;
    int cx = x;
    for (const char *p = s; *p; p++) {
        unsigned char c = (unsigned char)*p;
        if (c < 0x20 || c > 0x7E) c = '?';
        const uint8_t *glyph = k_font5x7[c - 0x20];
        for (int col = 0; col < 5; col++) {
            uint8_t bits = glyph[col];
            for (int row = 0; row < 7; row++) {
                if (bits & (1U << row)) {
                    fill_rect(buf, cx + col * scale, y + row * scale, scale, scale, r, g, b);
                }
            }
        }
        cx += 6 * scale;
    }
}

static void draw_led(uint8_t *buf, int cx, int cy, int rad, bool lit,
                     uint8_t on_r, uint8_t on_g, uint8_t on_b) {
    fill_circle(buf, cx, cy, rad + 1, 20, 25, 30);
    if (lit) {
        draw_circle_ring(buf, cx, cy, rad + 4, 3, on_r, on_g, on_b, 90);
        fill_circle(buf, cx, cy, rad, on_r, on_g, on_b);
        put_px(buf, cx - 1, cy - 1, 255, 255, 255);
    } else {
        fill_circle(buf, cx, cy, rad, (uint8_t)(on_r / 5), (uint8_t)(on_g / 5), (uint8_t)(on_b / 5));
    }
}

/* ============================================================================
 * Public Geometry / Hit-Test & Input Dispatch API
 * ============================================================================ */

static bool pt_in_rect(int x, int y, fp_rect_t r) {
    return x >= r.x && x < (r.x + r.w) && y >= r.y && y < (r.y + r.h);
}

void front_panel_init(front_panel_state_t *fp) {
    if (!fp) return;
    memset(fp, 0, sizeof(*fp));
    fp->crt_brightness = 210;
    fp->show_graticule = true;
    fp->ui_scale           = PANEL_SCALE_MIN;
    fp->hover_btn          = -1;
    fp->hover_bay          = -1;
    fp->popup_bay          = -1;
    fp->popup_hover        = -1;
    fp->pressed_head_bay   = -1;
    fp->pressed_head_subch = -1;
    fp->pressed_btn        = -1;
    fp->drag_knob      = -1;
    fp->last_btn_idx   = -1;
}

bool front_panel_crt_pixel_to_grid(int panel_x, int panel_y, int *out_row, int *out_col) {
    if (panel_x < PANEL_CRT_X || panel_x >= PANEL_CRT_X + PANEL_CRT_W ||
        panel_y < PANEL_CRT_Y || panel_y >= PANEL_CRT_Y + PANEL_CRT_H) {
        return false;
    }
    int rx = panel_x - PANEL_CRT_X;
    int ry = panel_y - PANEL_CRT_Y;
    /* Hardware 11x22 IR touchscreen matrix orientation (verified against EXP F5F3:06D1/078E
     * and live Extended Diagnostics soft-key hits):
     *   row = 0 (left) .. 10 (right)  [11 horizontal X beams, 8279 bits 0x2A..0x20]
     *   col = 0 (top)  .. 21 (bottom) [22 vertical Y beams,   8279 bits 0x1F..0x0A]
     */
    int row = (rx * EXP_TOUCH_ROWS) / PANEL_CRT_W;
    int col = (ry * EXP_TOUCH_COLS) / PANEL_CRT_H;
    if (row < 0) row = 0;
    if (row >= EXP_TOUCH_ROWS) row = EXP_TOUCH_ROWS - 1;
    if (col < 0) col = 0;
    if (col >= EXP_TOUCH_COLS) col = EXP_TOUCH_COLS - 1;
    if (out_row) *out_row = row;
    if (out_col) *out_col = col;
    return true;
}

int front_panel_hit_button(int panel_x, int panel_y) {
    for (int i = 0; i < EXP_FP_NUM_BUTTONS; i++) {
        if (pt_in_rect(panel_x, panel_y, k_buttons[i].rect)) {
            return i;
        }
    }
    return -1;
}

int front_panel_hit_knob(int panel_x, int panel_y) {
    for (int i = 0; i < 3; i++) {
        int dx = panel_x - k_knobs[i].cx;
        int dy = panel_y - k_knobs[i].cy;
        int r  = k_knobs[i].radius + 6;
        if (dx * dx + dy * dy <= r * r) {
            return i;
        }
    }
    return -1;
}

int front_panel_hit_knob_step(int panel_x, int panel_y, int *out_delta) {
    for (int i = 0; i < 3; i++) {
        if (pt_in_rect(panel_x, panel_y, k_knobs[i].dec_btn)) {
            if (out_delta) *out_delta = -1;
            return i;
        }
        if (pt_in_rect(panel_x, panel_y, k_knobs[i].inc_btn)) {
            if (out_delta) *out_delta = 1;
            return i;
        }
    }
    return -1;
}

#define BAY_POPUP_ITEMS  6
#define BAY_POPUP_W      166
#define BAY_POPUP_HDR_H  24
#define BAY_POPUP_ROW_H  24
#define BAY_POPUP_H      (BAY_POPUP_HDR_H + BAY_POPUP_ITEMS * BAY_POPUP_ROW_H + 8)

typedef struct {
    head_model_t model;
    const char  *label;
} bay_popup_item_t;

static const bay_popup_item_t k_bay_popup_items[BAY_POPUP_ITEMS] = {
    { HEAD_NONE, "Empty (Eject)"   },
    { HEAD_SD20, "SD-20 1Ch Loop"  },
    { HEAD_SD22, "SD-22 2Ch 12.5G" },
    { HEAD_SD24, "SD-24 2Ch TDR"   },
    { HEAD_SD26, "SD-26 2Ch 20GHz" },
    { HEAD_SD32, "SD-32 1Ch 50GHz" },
};

head_model_t front_panel_popup_item_model(int item_idx) {
    if (item_idx < 0 || item_idx >= BAY_POPUP_ITEMS) return HEAD_NONE;
    return k_bay_popup_items[item_idx].model;
}

static fp_rect_t bay_popup_rect(int bay) {
    /* Position popup cleanly next to bay collar, clamped inside the 1360x860 panel */
    int sx = 796 + bay * 134 + 22;
    int px = (bay < 2) ? (sx + 106) : (sx - BAY_POPUP_W - 4);
    int py = 252;
    if (px < 12) px = 12;
    if (px + BAY_POPUP_W > PANEL_WIDTH - 12) px = PANEL_WIDTH - 12 - BAY_POPUP_W;
    fp_rect_t r = { px, py, BAY_POPUP_W, BAY_POPUP_H };
    return r;
}

static fp_rect_t head_channel_btn_rect(int bay, int subch) {
    /* Channel pushbutton on SD-xx faceplate right below each SMA connector */
    int sx = 796 + bay * 134 + 22;
    int mx = sx + 10;
    int my = 239 + 20;
    int cy = (subch == 0) ? (my + 80) : (my + 164);
    fp_rect_t r = { mx + 8, cy + 20, 66, 22 };
    return r;
}

int front_panel_hit_module_bay(int panel_x, int panel_y) {
    for (int i = 0; i < 4; i++) {
        fp_rect_t r = { 796 + i * 134 + 22, 239, 102, 286 };
        if (pt_in_rect(panel_x, panel_y, r)) {
            return i;
        }
    }
    return -1;
}

int front_panel_hit_head_button(const tek11801_t *m, int panel_x, int panel_y, int *out_subch) {
    if (!m) return -1;
    for (int bay = 0; bay < 4; bay++) {
        head_model_t hm = tek11801_get_head(m, bay);
        int nch = head_model_channels(hm);
        for (int c = 0; c < nch; c++) {
            if (pt_in_rect(panel_x, panel_y, head_channel_btn_rect(bay, c))) {
                if (out_subch) *out_subch = c;
                return bay;
            }
        }
    }
    return -1;
}

int front_panel_hit_bay_popup(const front_panel_state_t *fp, int panel_x, int panel_y) {
    if (!fp || fp->popup_bay < 0 || fp->popup_bay > 3) return -1;
    fp_rect_t pr = bay_popup_rect(fp->popup_bay);
    if (!pt_in_rect(panel_x, panel_y, pr)) return -1;
    int rel_y = panel_y - (pr.y + BAY_POPUP_HDR_H + 4);
    if (rel_y < 0) return -1;
    int item = rel_y / BAY_POPUP_ROW_H;
    if (item < 0 || item >= BAY_POPUP_ITEMS) return -1;
    return item;
}

bool front_panel_hit_fast_mode(int panel_x, int panel_y) {
    return pt_in_rect(panel_x, panel_y, k_fast_mode_rect);
}

bool front_panel_hit_reset(int panel_x, int panel_y) {
    return pt_in_rect(panel_x, panel_y, k_reset_rect);
}

int front_panel_clamp_scale(int scale) {
    if (scale < PANEL_SCALE_MIN) return PANEL_SCALE_MIN;
    if (scale > PANEL_SCALE_MAX) return PANEL_SCALE_MAX;
    return scale;
}

void front_panel_set_scale(front_panel_state_t *fp, int scale) {
    if (!fp) return;
    fp->ui_scale = front_panel_clamp_scale(scale);
}

static int scale_from_track_x(int panel_x) {
    int rel = panel_x - k_scale_track_x0;
    int idx = (rel >= 0) ? ((rel + k_scale_track_step / 2) / k_scale_track_step) : 0;
    return front_panel_clamp_scale(PANEL_SCALE_MIN + idx);
}

bool front_panel_hit_scale_slider(int panel_x, int panel_y, int *out_scale) {
    if (!pt_in_rect(panel_x, panel_y, k_scale_rect)) return false;
    if (out_scale) *out_scale = scale_from_track_x(panel_x);
    return true;
}

void front_panel_window_to_panel(int win_x, int win_y, int scale, int *out_px, int *out_py) {
    int s = front_panel_clamp_scale(scale);
    int px = (win_x >= 0) ? (win_x / s) : 0;
    int py = (win_y >= 0) ? (win_y / s) : 0;
    if (px >= PANEL_WIDTH)  px = PANEL_WIDTH - 1;
    if (py >= PANEL_HEIGHT) py = PANEL_HEIGHT - 1;
    if (out_px) *out_px = px;
    if (out_py) *out_py = py;
}

void front_panel_trigger_reset(front_panel_state_t *fp, tek11801_t *m) {
    if (m) {
        tek11801_reset(m);
    }
    if (fp) {
        /* Clear transient interaction state; preserve fast_mode, ui_scale, crt_brightness, show_graticule */
        fp->pressed_btn        = -1;
        fp->drag_knob          = -1;
        fp->drag_accum         = 0;
        fp->drag_scale         = false;
        fp->touch_dragging     = false;
        fp->touch_fade_frames  = 0;
        fp->last_btn_idx       = -1;
        fp->reset_flash_frames = 12;
    }
    EMU_INFO("PANEL", "Full-system hardware reset triggered (EXP, DSY, TBC, ACQM, IPC, CRT)");
}

static void apply_knob_delta(front_panel_state_t *fp, tek11801_t *m, int knob_idx, int delta) {
    if (delta == 0) return;
    if (knob_idx == 0 || knob_idx == 1) {
        if (m) board_exp_turn_knob(&m->exp, knob_idx, delta);
    } else if (knob_idx == 2 && fp) {
        int nb = (int)fp->crt_brightness + delta * 12;
        if (nb < 32)  nb = 32;
        if (nb > 255) nb = 255;
        fp->crt_brightness = (uint8_t)nb;
    }
}

void front_panel_mouse_down(front_panel_state_t *fp, tek11801_t *m, int x, int y) {
    if (!fp || !m) return;

    /* -1. Open module-bay popup menu takes modal priority */
    if (fp->popup_bay >= 0) {
        int item = front_panel_hit_bay_popup(fp, x, y);
        if (item >= 0) {
            tek11801_insert_head(m, fp->popup_bay, front_panel_popup_item_model(item));
        }
        fp->popup_bay   = -1;
        fp->popup_hover = -1;
        return;
    }

    /* 0. Emulator control bar (bottom status bar): Scale Slider, RESET & Fast Mode */
    int new_scale = 0;
    if (front_panel_hit_scale_slider(x, y, &new_scale)) {
        fp->drag_scale = true;
        front_panel_set_scale(fp, new_scale);
        return;
    }
    if (front_panel_hit_reset(x, y)) {
        fp->reset_pressed = true;
        front_panel_trigger_reset(fp, m);
        return;
    }
    if (front_panel_hit_fast_mode(x, y)) {
        fp->fast_mode = !fp->fast_mode;
        return;
    }

    /* 1. CRT Touchscreen */
    int row = 0, col = 0;
    if (front_panel_crt_pixel_to_grid(x, y, &row, &col)) {
        fp->touch_dragging    = true;
        fp->touch_px_x        = x - PANEL_CRT_X;
        fp->touch_px_y        = y - PANEL_CRT_Y;
        fp->touch_fade_frames = 30;
        board_exp_set_touch(&m->exp, true, row, col);
        return;
    }

    /* 2. Front-Panel Pushbuttons */
    int btn = front_panel_hit_button(x, y);
    if (btn >= 0) {
        fp->pressed_btn  = btn;
        fp->last_btn_idx = btn;
        board_exp_set_button(&m->exp, btn, true);
        return;
    }

    /* 3. Knob [-] / [+] detent buttons */
    int step_delta = 0;
    int step_knob  = front_panel_hit_knob_step(x, y, &step_delta);
    if (step_knob >= 0) {
        apply_knob_delta(fp, m, step_knob, step_delta);
        return;
    }

    /* 4. Rotary Knob click-and-drag */
    int knob = front_panel_hit_knob(x, y);
    if (knob >= 0) {
        fp->drag_knob   = knob;
        fp->drag_last_x = x;
        fp->drag_last_y = y;
        fp->drag_accum  = 0;
        return;
    }

    /* 5. Sampling-Head Front-Panel Channel Pushbuttons (wired to ACQM 0x6810 bits 7:4) */
    int head_subch = -1;
    int head_bay = front_panel_hit_head_button(m, x, y, &head_subch);
    if (head_bay >= 0) {
        fp->pressed_head_bay   = head_bay;
        fp->pressed_head_subch = head_subch;
        tek11801_set_head_button(m, head_bay, head_subch, true);
        return;
    }

    /* 6. Sampling-Head Module Bays (M1..M4): open module selector popup menu */
    int bay = front_panel_hit_module_bay(x, y);
    if (bay >= 0) {
        fp->popup_bay   = bay;
        fp->popup_hover = -1;
    }
}

void front_panel_mouse_right_down(front_panel_state_t *fp, tek11801_t *m, int x, int y) {
    (void)m;
    if (!fp) return;
    int bay = front_panel_hit_module_bay(x, y);
    if (bay >= 0) {
        if (fp->popup_bay == bay) {
            fp->popup_bay   = -1;
            fp->popup_hover = -1;
        } else {
            fp->popup_bay   = bay;
            fp->popup_hover = -1;
        }
    } else if (fp->popup_bay >= 0) {
        fp->popup_bay   = -1;
        fp->popup_hover = -1;
    }
}

void front_panel_mouse_move(front_panel_state_t *fp, tek11801_t *m, int x, int y) {
    if (!fp || !m) return;

    fp->hover_btn   = front_panel_hit_button(x, y);
    fp->hover_bay   = front_panel_hit_module_bay(x, y);
    fp->hover_reset = front_panel_hit_reset(x, y);
    fp->popup_hover = (fp->popup_bay >= 0) ? front_panel_hit_bay_popup(fp, x, y) : -1;

    if (fp->drag_scale) {
        front_panel_set_scale(fp, scale_from_track_x(x));
        return;
    }

    if (fp->touch_dragging) {
        int row = 0, col = 0;
        if (front_panel_crt_pixel_to_grid(x, y, &row, &col)) {
            fp->touch_px_x        = x - PANEL_CRT_X;
            fp->touch_px_y        = y - PANEL_CRT_Y;
            fp->touch_fade_frames = 30;
            if (row != m->exp.touch_row || col != m->exp.touch_col) {
                board_exp_set_touch(&m->exp, true, row, col);
            }
        }
        return;
    }

    if (fp->drag_knob >= 0) {
        int dx = x - fp->drag_last_x;
        int dy = fp->drag_last_y - y; /* Drag up or right = clockwise (+) */
        fp->drag_last_x = x;
        fp->drag_last_y = y;
        fp->drag_accum += dx + dy;
        int steps = fp->drag_accum / 6;
        if (steps != 0) {
            fp->drag_accum -= steps * 6;
            apply_knob_delta(fp, m, fp->drag_knob, steps);
        }
    }
}

void front_panel_mouse_up(front_panel_state_t *fp, tek11801_t *m, int x, int y) {
    (void)x; (void)y;
    if (!fp || !m) return;

    if (fp->touch_dragging) {
        fp->touch_dragging = false;
        board_exp_set_touch(&m->exp, false, -1, -1);
    }
    if (fp->pressed_btn >= 0) {
        board_exp_set_button(&m->exp, fp->pressed_btn, false);
        fp->pressed_btn = -1;
    }
    if (fp->pressed_head_bay >= 0) {
        tek11801_set_head_button(m, fp->pressed_head_bay, fp->pressed_head_subch, false);
        fp->pressed_head_bay   = -1;
        fp->pressed_head_subch = -1;
    }
    fp->drag_knob     = -1;
    fp->drag_scale    = false;
    fp->reset_pressed = false;
}

void front_panel_mouse_wheel(front_panel_state_t *fp, tek11801_t *m, int x, int y, int wheel_y) {
    if (!fp || !m || wheel_y == 0) return;
    int knob = front_panel_hit_knob(x, y);
    if (knob >= 0) {
        apply_knob_delta(fp, m, knob, wheel_y);
    }
}

/* ============================================================================
 * Software Front-Panel Renderer (1160x720 RGB24 — Authentic Tektronix 11801)
 * ============================================================================ */

static void draw_tek_knob(uint8_t *buf, const fp_knob_def_t *k, float angle_rad,
                          bool dragging, bool compact) {
    /* Soft drop shadow on light-grey chassis */
    fill_circle(buf, k->cx + 3, k->cy + 4, k->radius + 2, 118, 120, 117);
    /* Outer dark bezel recess */
    fill_circle(buf, k->cx, k->cy, k->radius + 2, 130, 132, 128);
    /* Light-grey Tektronix knurled outer cylinder */
    uint8_t base = dragging ? 208 : 196;
    fill_circle(buf, k->cx, k->cy, k->radius, base, (uint8_t)(base + 1), (uint8_t)(base - 3));
    int teeth = compact ? 16 : 32;
    for (int i = 0; i < teeth; i++) {
        float a = (float)i * (6.2831853f / (float)teeth);
        int kx = k->cx + (int)lroundf(cosf(a) * (float)(k->radius - 1));
        int ky = k->cy + (int)lroundf(sinf(a) * (float)(k->radius - 1));
        put_px(buf, kx, ky, 142, 144, 140);
    }
    /* Upper-left specular highlight rim */
    draw_circle_ring(buf, k->cx, k->cy, k->radius - 2, 2, 220, 221, 217, 160);
    /* Inner recessed cap (classic Tektronix 11801 dish) */
    int inner_r = compact ? (k->radius - 5) : (k->radius - 8);
    fill_circle(buf, k->cx, k->cy, inner_r, 182, 183, 179);
    draw_circle_ring(buf, k->cx, k->cy, inner_r, 1, 136, 138, 134, 210);
    if (!compact) {
        fill_circle(buf, k->cx, k->cy, inner_r - 5, 190, 191, 187);
        draw_circle_ring(buf, k->cx, k->cy, inner_r - 5, 1, 210, 211, 207, 170);
    }

    /* Rotating index dimple / pointer */
    int pr = compact ? (k->radius - 6) : (k->radius - 13);
    int px = k->cx + (int)lroundf(cosf(angle_rad) * (float)pr);
    int py = k->cy + (int)lroundf(sinf(angle_rad) * (float)pr);
    if (compact) {
        draw_line(buf, k->cx, k->cy, px, py, 64, 68, 72, 1);
    } else {
        fill_circle(buf, px, py, 4, 146, 148, 144);
        fill_circle(buf, px + 1, py + 1, 2, 112, 115, 112);
    }

    /* Subtle [-] / [+] step pads */
    draw_bevel_rect(buf, k->dec_btn.x, k->dec_btn.y, k->dec_btn.w, k->dec_btn.h, 178, 180, 176, false);
    draw_text(buf, k->dec_btn.x + k->dec_btn.w / 2 - 2, k->dec_btn.y + 4, "-", 1, 48, 52, 56);
    draw_bevel_rect(buf, k->inc_btn.x, k->inc_btn.y, k->inc_btn.w, k->inc_btn.h, 178, 180, 176, false);
    draw_text(buf, k->inc_btn.x + k->inc_btn.w / 2 - 2, k->inc_btn.y + 4, "+", 1, 48, 52, 56);
}

static void draw_bnc_jack(uint8_t *buf, int cx, int cy, const char *top_lbl, const char *sub_lbl) {
    if (top_lbl) {
        int lx = cx - (int)strlen(top_lbl) * 3;
        draw_text(buf, lx, cy - 36, top_lbl, 1, 44, 48, 52);
    }
    if (sub_lbl) {
        int sx = cx - (int)strlen(sub_lbl) * 3;
        draw_text(buf, sx, cy - 25, sub_lbl, 1, 72, 76, 80);
    }
    /* Hex nut / bezel shadow */
    fill_circle(buf, cx + 2, cy + 2, 15, 118, 120, 116);
    fill_circle(buf, cx, cy, 14, 166, 170, 174);
    draw_circle_ring(buf, cx, cy, 14, 2, 214, 218, 222, 200);
    /* Metallic BNC barrel + bayonet lugs */
    fill_circle(buf, cx, cy, 10, 134, 138, 142);
    fill_rect(buf, cx - 12, cy - 1, 3, 3, 204, 208, 212);
    fill_rect(buf, cx + 10, cy - 1, 3, 3, 204, 208, 212);
    /* White PTFE insulator + center pin */
    fill_circle(buf, cx, cy, 6, 226, 228, 224);
    fill_circle(buf, cx, cy, 2, 188, 158, 72);
}

static void draw_section_rule(uint8_t *buf, int x0, int x1, int y, const char *title) {
    int tw = (int)strlen(title) * 6;
    int mid = (x0 + x1) / 2;
    int tx = mid - tw / 2;
    fill_rect(buf, x0, y + 3, tx - x0 - 4, 1, 88, 92, 96);
    fill_rect(buf, tx + tw + 3, y + 3, x1 - (tx + tw + 3), 1, 88, 92, 96);
    draw_text(buf, tx, y, title, 1, 44, 48, 52);
}

void front_panel_render_rgb24(const front_panel_state_t *fp, const tek11801_t *m, uint8_t *rgb24) {
    if (!fp || !m || !rgb24) return;

    /* 1. Classic Tektronix 11801 Warm Light-Grey / Putty Chassis */
    fill_rect(rgb24, 0, 0, PANEL_WIDTH, PANEL_HEIGHT, 186, 187, 182);
    /* Outer chassis dark trim */
    draw_rect_outline(rgb24, 0, 0, PANEL_WIDTH, PANEL_HEIGHT, 64, 67, 70);

    /* Left Display & Controls Half (proud bezel) */
    draw_bevel_rect(rgb24, 6, 6, 754, 794, 192, 193, 188, false);
    /* Vertical split seam between left display half and right plug-in mainframe half */
    fill_rect(rgb24, 760, 6, 5, 794, 78, 82, 86);
    /* Right Acquisition & Plug-In Mainframe Half */
    draw_bevel_rect(rgb24, 765, 6, 589, 794, 186, 187, 182, false);

    /* 2. Top-Left Tektronix 11801 Brand Nameplate Strip */
    fill_rect(rgb24, 18, 14, 730, 34, 196, 197, 192);
    draw_rect_outline(rgb24, 18, 14, 730, 34, 128, 130, 126);
    draw_text(rgb24, 30, 24, "Tektronix", 2, 24, 122, 198);
    draw_text(rgb24, 150, 24, "11801", 2, 42, 46, 50);
    draw_text(rgb24, 224, 28, "DIGITAL SAMPLING OSCILLOSCOPE", 1, 56, 60, 64);

    /* 3. Left: Deep Recessed Portrait CRT Bezel & Exact 1:1 560x704 Portrait CRT */
    draw_bevel_rect(rgb24, 18, 54, PANEL_CRT_W + 36, PANEL_CRT_H + 32, 152, 154, 150, true);
    draw_bevel_rect(rgb24, 26, 60, PANEL_CRT_W + 20, PANEL_CRT_H + 20, 28, 31, 34, true);
    draw_rect_outline(rgb24, PANEL_CRT_X - 2, PANEL_CRT_Y - 2, PANEL_CRT_W + 4, PANEL_CRT_H + 4, 14, 16, 18);

    /* Render live upright portrait 560x704 CRT (exact 1:1 integer pixel copy) */
    static uint8_t crt_rgb[PANEL_CRT_W * PANEL_CRT_H * 3];
    video_render_crt_landscape(&m->dsy, crt_rgb, PANEL_CRT_W, PANEL_CRT_H,
                               fp->crt_brightness, fp->show_graticule);
    for (int y = 0; y < PANEL_CRT_H; y++) {
        memcpy(rgb24 + ((size_t)(PANEL_CRT_Y + y) * PANEL_WIDTH + (size_t)PANEL_CRT_X) * 3,
               crt_rgb + ((size_t)y * PANEL_CRT_W) * 3,
               (size_t)PANEL_CRT_W * 3);
    }

    /* Subtle CRT touchscreen feedback reticle when active or fading */
    if (m->exp.touch_active || fp->touch_fade_frames > 0) {
        int tx = PANEL_CRT_X + fp->touch_px_x;
        int ty = PANEL_CRT_Y + fp->touch_px_y;
        uint8_t a = m->exp.touch_active ? 210U : (uint8_t)(fp->touch_fade_frames * 6U);
        draw_circle_ring(rgb24, tx, ty, 18, 2, 64, 255, 220, a);
        draw_circle_ring(rgb24, tx, ty, 8, 2, 255, 235, 110, a);
        for (int d = -12; d <= 12; d++) {
            blend_px(rgb24, tx + d, ty, 64, 255, 220, a);
            blend_px(rgb24, tx, ty + d, 64, 255, 220, a);
        }
        if (m->exp.touch_active) {
            char tlbl[24];
            snprintf(tlbl, sizeof(tlbl), "IR(%d,%d)", m->exp.touch_row, m->exp.touch_col);
            int lx = (tx + 22 + 60 < PANEL_CRT_X + PANEL_CRT_W) ? (tx + 22) : (tx - 78);
            int ly = (ty - 16 > PANEL_CRT_Y + 4) ? (ty - 16) : (ty + 16);
            fill_rect(rgb24, lx - 2, ly - 2, 64, 12, 12, 26, 32);
            draw_rect_outline(rgb24, lx - 2, ly - 2, 64, 12, 64, 210, 200);
            draw_text(rgb24, lx + 1, ly + 1, tlbl, 1, 120, 255, 220);
        }
    }

    /* 4. Middle Column: MENUS + TOUCH PANEL + Two Stacked Rotary Knobs */
    /* MENUS framed recess */
    draw_rect_outline(rgb24, 624, 56, 126, 290, 128, 130, 126);
    draw_section_rule(rgb24, 630, 744, 60, "MENUS");

    /* TOUCH PANEL framed recess */
    draw_rect_outline(rgb24, 624, 358, 126, 76, 128, 130, 126);
    draw_section_rule(rgb24, 630, 744, 362, "TOUCH PANEL");

    /* Right Top Strip: ACQUISITION box + Power switch */
    draw_rect_outline(rgb24, 778, 28, 136, 114, 128, 130, 126);
    draw_section_rule(rgb24, 784, 908, 32, "ACQUISITION");
    draw_rect_outline(rgb24, 772, 16, 574, 164, 148, 150, 146);

    uint8_t leds_8279 = board_exp_get_8279_leds(&m->exp);
    uint8_t led_ctrl0 = m->exp.fp_led_ctrl[0];

    for (int i = 0; i < EXP_FP_NUM_BUTTONS; i++) {
        const fp_button_def_t *b = &k_buttons[i];
        bool pressed = (fp->pressed_btn == i) || ((m->exp.fp_btn_mask & (1U << i)) != 0);
        bool hovered = (fp->hover_btn == i);

        /* Live backlit indicator driven by EXP 8279 Display RAM (0x3300) or 0x2038 */
        bool led_on = false;
        if (b->led_src >= 0 && b->led_src < 8) {
            led_on = (leds_8279 & (1U << b->led_src)) != 0;
        } else if (b->led_src >= 8) {
            led_on = (led_ctrl0 & (1U << (b->led_src - 6))) != 0;
        }

        /* Recessed dark key well + tactile light-grey Tektronix button cap */
        fill_rect(rgb24, b->rect.x - 2, b->rect.y - 2, b->rect.w + 4, b->rect.h + 4, 96, 98, 95);
        uint8_t br = pressed ? 172 : (hovered ? 218 : 204);
        uint8_t bg = pressed ? 173 : (hovered ? 219 : 205);
        uint8_t bb = pressed ? 168 : (hovered ? 214 : 200);
        draw_bevel_rect(rgb24, b->rect.x, b->rect.y, b->rect.w, b->rect.h, br, bg, bb, pressed);

        /* Adjacent Tektronix label / backlit yellow-green status bar */
        if (i == 5) {
            /* TOUCH PANEL: backlit ON pill when 8279 LED bit 5 is set, OFF pill otherwise */
            if (led_on || pressed) {
                fill_rect(rgb24, b->lbl_rect.x, b->lbl_rect.y, b->lbl_rect.w, b->lbl_rect.h, 214, 240, 62);
                draw_rect_outline(rgb24, b->lbl_rect.x, b->lbl_rect.y, b->lbl_rect.w, b->lbl_rect.h, 138, 152, 52);
            } else {
                fill_rect(rgb24, b->lbl_rect.x, b->lbl_rect.y + 16, b->lbl_rect.w, b->lbl_rect.h, 214, 240, 62);
                draw_rect_outline(rgb24, b->lbl_rect.x, b->lbl_rect.y + 16, b->lbl_rect.w, b->lbl_rect.h, 138, 152, 52);
            }
            draw_text(rgb24, b->lbl_rect.x + 17, b->lbl_rect.y + 4, "ON", 1, 36, 40, 34);
            draw_text(rgb24, b->lbl_rect.x + 14, b->lbl_rect.y + 20, "OFF", 1, 36, 40, 34);
        } else if (i == 7) {
            /* ACQUISITION: RUN above, backlit STOP pill below */
            draw_text(rgb24, b->lbl_rect.x + 14, b->lbl_rect.y - 18, "RUN", 1, 44, 48, 52);
            if (led_on || pressed || !m->exp.reached_vrtx_go) {
                fill_rect(rgb24, b->lbl_rect.x, b->lbl_rect.y, b->lbl_rect.w, b->lbl_rect.h, 214, 240, 62);
                draw_rect_outline(rgb24, b->lbl_rect.x, b->lbl_rect.y, b->lbl_rect.w, b->lbl_rect.h, 138, 152, 52);
            }
            draw_text(rgb24, b->lbl_rect.x + 12, b->lbl_rect.y + 4, "STOP", 1, 36, 40, 34);
        } else if (b->top_label) {
            /* Top horizontal buttons: centered label above button */
            if (led_on || pressed) {
                fill_rect(rgb24, b->lbl_rect.x, b->lbl_rect.y, b->lbl_rect.w, b->lbl_rect.h, 214, 240, 62);
            }
            int lx = b->rect.x + b->rect.w / 2 - (int)strlen(b->label) * 3;
            if (b->label2) {
                draw_text(rgb24, lx, b->lbl_rect.y + 1, b->label, 1, 42, 46, 50);
                int lx2 = b->rect.x + b->rect.w / 2 - (int)strlen(b->label2) * 3;
                draw_text(rgb24, lx2, b->lbl_rect.y + 10, b->label2, 1, 42, 46, 50);
            } else {
                draw_text(rgb24, lx, b->lbl_rect.y + 4, b->label, 1, 42, 46, 50);
            }
        } else {
            /* Left MENUS buttons: label to left, backlit yellow-green when active */
            if (led_on || pressed) {
                fill_rect(rgb24, b->lbl_rect.x, b->lbl_rect.y, b->lbl_rect.w, b->lbl_rect.h, 214, 240, 62);
                draw_rect_outline(rgb24, b->lbl_rect.x, b->lbl_rect.y, b->lbl_rect.w, b->lbl_rect.h, 138, 152, 52);
            }
            if (b->label2) {
                int lx1 = b->lbl_rect.x + b->lbl_rect.w / 2 - (int)strlen(b->label) * 3;
                int lx2 = b->lbl_rect.x + b->lbl_rect.w / 2 - (int)strlen(b->label2) * 3;
                draw_text(rgb24, lx1, b->lbl_rect.y + 2, b->label, 1, 38, 42, 46);
                draw_text(rgb24, lx2, b->lbl_rect.y + 11, b->label2, 1, 38, 42, 46);
            } else {
                int lx = b->lbl_rect.x + b->lbl_rect.w / 2 - (int)strlen(b->label) * 3;
                draw_text(rgb24, lx, b->lbl_rect.y + 6, b->label, 1, 38, 42, 46);
            }
        }
    }

    /* Two large stacked rotary knobs below TOUCH PANEL + compact CRT Intensity knob */
    float ang0 = -1.5707963f + ((float)(m->exp.fp_enc[0] & 0x3FU) / 64.0f) * 6.2831853f;
    float ang1 = -1.5707963f + ((float)(m->exp.fp_enc[1] & 0x3FU) / 64.0f) * 6.2831853f;
    float ang2 = -2.3561945f + ((float)fp->crt_brightness / 255.0f) * 4.7123889f;

    draw_tek_knob(rgb24, &k_knobs[0], ang0, fp->drag_knob == 0, false);
    draw_tek_knob(rgb24, &k_knobs[1], ang1, fp->drag_knob == 1, false);
    draw_text(rgb24, 1186, 28, "INTENS", 1, 44, 48, 52);
    draw_tek_knob(rgb24, &k_knobs[2], ang2, fp->drag_knob == 2, true);

    /* Top-Right Power Switch & Green Power LED (matching real 11801) */
    draw_bevel_rect(rgb24, 1266, 28, 72, 114, 152, 154, 150, true);
    draw_led(rgb24, 1282, 50, 5, true, 90, 248, 120);
    draw_text(rgb24, 1294, 47, "ON", 1, 42, 46, 50);
    draw_text(rgb24, 1274, 118, "STANDBY", 1, 46, 50, 54);
    /* Dark rocker switch */
    fill_rect(rgb24, 1302, 62, 26, 44, 22, 24, 26);
    draw_bevel_rect(rgb24, 1304, 64, 22, 20, 46, 50, 54, false);
    draw_bevel_rect(rgb24, 1304, 84, 22, 20, 30, 33, 36, true);

    /* 5. Right Middle: Heavy-Framed 4-Bay Sampling-Head Plug-In Compartment
     * Authentic SD-24/SD-26 module aspect ratio (~24mm W x 71mm H = ~3.0:1 H:W):
     *   Outer bay collar: 102x286 px (~2.80:1), inner slot opening: 82x246 px (exact 3.00:1) */
    fill_rect(rgb24, 776, 198, 568, 368, 34, 38, 42);
    draw_bevel_rect(rgb24, 782, 204, 556, 356, 178, 179, 175, false);
    draw_rect_outline(rgb24, 788, 210, 544, 344, 128, 130, 126);

    static const char * const bay_top[4] = { "CH", "CH", "CH", "CH" };
    static const char * const bay_n1[4]  = { "1",  "3",  "5",  "7"  };
    static const char * const bay_n2[4]  = { "2",  "4",  "6",  "8"  };
    for (int i = 0; i < 4; i++) {
        int bx = 796 + i * 134;
        int by = 239;
        /* Vertical divider line between bays */
        if (i > 0) {
            fill_rect(rgb24, bx - 5, 220, 1, 324, 138, 140, 136);
        }
        /* CH 1/2 .. CH 7/8 labels on left of each vertical bay */
        draw_text(rgb24, bx + 2, by + 84,  bay_top[i], 1, 48, 52, 56);
        draw_text(rgb24, bx + 5, by + 95,  bay_n1[i],  1, 48, 52, 56);
        draw_text(rgb24, bx + 2, by + 184, bay_top[i], 1, 48, 52, 56);
        draw_text(rgb24, bx + 5, by + 195, bay_n2[i],  1, 48, 52, 56);

        /* Chamfered light-grey plug-in bay collar (102x286) */
        int sx = bx + 22;
        bool bay_hover = (fp->hover_bay == i);
        draw_bevel_rect(rgb24, sx, by, 102, 286,
                        bay_hover ? 210 : 198, bay_hover ? 214 : 199, bay_hover ? 218 : 195, false);
        draw_bevel_rect(rgb24, sx + 5, by + 10, 92, 266, 152, 154, 150, true);

        head_model_t hm = tek11801_get_head(m, i);
        if (hm != HEAD_NONE) {
            /* Installed Tektronix SD-xx Sampling Head Faceplate (82x246 = exact 3.00:1) */
            int mx = sx + 10;
            int my = by + 20;
            draw_bevel_rect(rgb24, mx, my, 82, 246, 170, 174, 178, false);
            draw_rect_outline(rgb24, mx, my, 82, 246, bay_hover ? 90 : 48, bay_hover ? 185 : 52, bay_hover ? 245 : 58);

            /* Dark charcoal top badge header + Tektronix blue accent bar */
            fill_rect(rgb24, mx + 3, my + 4, 76, 36, 36, 40, 46);
            fill_rect(rgb24, mx + 3, my + 37, 76, 3, 28, 114, 188);
            draw_text(rgb24, mx + 9, my + 9, head_model_name(hm), 2, 232, 236, 240);

            const char *sub_lbl = "";
            switch (hm) {
                case HEAD_SD24: sub_lbl = "20G TDR"; break;
                case HEAD_SD26: sub_lbl = "20 GHz";  break;
                case HEAD_SD22: sub_lbl = "12.5G";   break;
                case HEAD_SD20: sub_lbl = "20G 1CH"; break;
                case HEAD_SD32: sub_lbl = "50 GHz";  break;
                default: break;
            }
            draw_text(rgb24, mx + 8, my + 26, sub_lbl, 1, 150, 210, 248);

            /* Green active status LED near top-right */
            draw_led(rgb24, mx + 71, my + 48, 4, true, 56, 238, 108);
            draw_text(rgb24, mx + 8, my + 45, "ACTIVE", 1, 44, 50, 56);

            /* Precision metallic SMA connector(s) + tactile CH pushbutton(s) with LEDs */
            int nch = head_model_channels(hm);
            for (int c = 0; c < nch; c++) {
                int cx = mx + 41;
                int cy = (c == 0) ? (my + 80) : (my + 164);
                /* Outer machined steel flange */
                fill_circle(rgb24, cx, cy, 15, 118, 124, 130);
                fill_circle(rgb24, cx, cy, 12, 184, 188, 192);
                /* Gold-plated SMA threaded collar */
                fill_circle(rgb24, cx, cy, 9, 206, 170, 74);
                fill_circle(rgb24, cx, cy, 6, 232, 202, 108);
                /* White PTFE dielectric + center pin */
                fill_circle(rgb24, cx, cy, 4, 236, 238, 240);
                fill_circle(rgb24, cx, cy, 2, 192, 148, 48);

                /* Tactile sampling-head front-panel channel pushbutton + indicator LED */
                fp_rect_t brc = head_channel_btn_rect(i, c);
                bool hbtn_down = (fp->pressed_head_bay == i && fp->pressed_head_subch == c);
                bool hled_on   = tek11801_get_head_led(m, i, c) || hbtn_down;
                draw_bevel_rect(rgb24, brc.x, brc.y, brc.w, brc.h,
                                hbtn_down ? 132 : 186, hbtn_down ? 138 : 190, hbtn_down ? 144 : 194,
                                hbtn_down);
                draw_led(rgb24, brc.x + 10, brc.y + 11, 3, hled_on, 64, 242, 112);
                char chlbl[16];
                snprintf(chlbl, sizeof(chlbl), "CH %d", i * 2 + c + 1);
                draw_text(rgb24, brc.x + 20, brc.y + 7, chlbl, 1, 30, 34, 40);
                if (hm == HEAD_SD24) {
                    draw_text(rgb24, mx + 26, brc.y + 25, "TDR", 1, 24, 96, 162);
                }
            }
            if (nch == 1) {
                /* Recessed blank lower plate on 1-channel heads (SD-20 / SD-32) */
                draw_bevel_rect(rgb24, mx + 10, my + 148, 62, 54, 156, 160, 164, true);
                draw_text(rgb24, mx + 20, my + 171, "1-CH", 1, 78, 84, 90);
            }

            /* Bottom metallic pull-release latch tab */
            draw_bevel_rect(rgb24, mx + 14, my + 220, 54, 18, 138, 144, 150, false);
            draw_text(rgb24, mx + 28, my + 226, "PULL", 1, 36, 40, 44);
        } else {
            /* Deep dark-charcoal empty plug-in slot (82x246 = exact 3.00:1 SD-24/SD-26 aspect ratio) */
            fill_rect(rgb24, sx + 10, by + 20, 82, 246, 22, 25, 28);
            draw_rect_outline(rgb24, sx + 10, by + 20, 82, 246,
                              bay_hover ? 80 : 12, bay_hover ? 168 : 14, bay_hover ? 228 : 16);
            /* Internal backplane multipin connector bar */
            fill_rect(rgb24, sx + 36, by + 62, 22, 162, 36, 40, 44);
            draw_rect_outline(rgb24, sx + 36, by + 62, 22, 162, 52, 56, 62);
            for (int p = 0; p < 12; p++) {
                fill_rect(rgb24, sx + 41, by + 72 + p * 12, 4, 4, 16, 18, 20);
                fill_rect(rgb24, sx + 49, by + 72 + p * 12, 4, 4, 16, 18, 20);
            }
            if (bay_hover) {
                draw_text(rgb24, sx + 22, by + 240, "+ HEAD", 1, 120, 196, 245);
            }
        }
    }

    /* 6. Right Lower: Trigger Input, Internal Clock Output & Calibrator Strip */
    draw_bevel_rect(rgb24, 776, 584, 568, 206, 178, 179, 175, true);
    draw_rect_outline(rgb24, 860, 614, 116, 146, 134, 136, 132);
    draw_bnc_jack(rgb24, 918, 700, "TRIGGER", "INPUT");
    draw_rect_outline(rgb24, 988, 614, 136, 146, 134, 136, 132);
    draw_bnc_jack(rgb24, 1056, 700, "INTERNAL CLOCK", "OUTPUT");
    draw_rect_outline(rgb24, 1136, 614, 194, 146, 134, 136, 132);
    draw_bnc_jack(rgb24, 1233, 700, "CALIBRATOR", NULL);

    /* Classic Tektronix serial number badge + VRTX/DSY/GRAT indicators */
    fill_rect(rgb24, 788, 740, 56, 16, 92, 96, 94);
    draw_text(rgb24, 794, 745, "B010131", 1, 224, 226, 220);

    bool vrtx_ok = m->exp.reached_vrtx_go;
    bool dsy_ok  = (m->dsy.diag_latch == 0x0300U) || m->dsy.reached_c_post;
    draw_led(rgb24, 798, 636, 4, vrtx_ok, 48, 210, 255);
    draw_text(rgb24, 808, 633, "VRTX", 1, 48, 52, 56);
    draw_led(rgb24, 798, 660, 4, dsy_ok, 240, 190, 40);
    draw_text(rgb24, 808, 657, "DSY", 1, 48, 52, 56);
    draw_text(rgb24, 788, 686, fp->show_graticule ? "GRAT:ON" : "GRAT:OF", 1, 56, 62, 66);

    /* 7. Bottom Compact Telemetry & Controls Status Strip */
    fill_rect(rgb24, 6, 804, PANEL_WIDTH - 12, 50, 24, 28, 32);
    draw_rect_outline(rgb24, 6, 804, PANEL_WIDTH - 12, 50, 56, 62, 68);

    char line1[160], line2[160];
    snprintf(line1, sizeof(line1),
             "EXP %04X:%04X BANK=%u LED=%02X VRTX=%d | DSY %04X:%04X DIAG=%04X VSYNC=%u | TBC LED=%04X | ACQM LED=%02X",
             m->exp.cpu.sregs[X86_SEG_CS], m->exp.cpu.ip,
             (unsigned)((m->exp.mmu_ctrl >> 2) & 3U), m->exp.diag_led,
             m->exp.reached_vrtx_go ? 1 : 0,
             m->dsy.cpu.sregs[X86_SEG_CS], m->dsy.cpu.ip, m->dsy.diag_latch, m->dsy.vsync_count,
             m->tbc.diag_leds, m->acqm.diag_led);

    const char *btn_str = (fp->last_btn_idx >= 0 && fp->last_btn_idx < EXP_FP_NUM_BUTTONS)
                          ? k_buttons[fp->last_btn_idx].label : "NONE";
    char touch_str[24];
    if (m->exp.touch_active) {
        snprintf(touch_str, sizeof(touch_str), "R%02d,C%02d", m->exp.touch_row, m->exp.touch_col);
    } else {
        snprintf(touch_str, sizeof(touch_str), "IDLE");
    }
    snprintf(line2, sizeof(line2),
             "TOUCH:%-7s  KNOB1:%02X  KNOB2:%02X  8279_LED:%02X  BTN:%-8s | KEYS: 1-6,T,SPC,A,H,S | F Fast | F5 Rst | G Grat | ESC",
             touch_str, m->exp.fp_enc[0] & 0x3FU, m->exp.fp_enc[1] & 0x3FU, leds_8279, btn_str);

    draw_text(rgb24, 18, 815, line1, 1, 108, 242, 188);
    draw_text(rgb24, 18, 834, line2, 1, 165, 198, 224);

    /* Discrete 1x-5x integer scale slider in bottom-right corner bar */
    {
        int cur_s = front_panel_clamp_scale(fp->ui_scale);
        draw_bevel_rect(rgb24, k_scale_rect.x, k_scale_rect.y,
                        k_scale_rect.w, k_scale_rect.h, 38, 46, 54, true);
        char slbl[24];
        snprintf(slbl, sizeof(slbl), "SCALE %dx", cur_s);
        draw_text(rgb24, k_scale_rect.x + 8, k_scale_rect.y + 4, slbl, 1, 178, 214, 240);
        /* Horizontal track */
        int track_y = k_scale_rect.y + 19;
        fill_rect(rgb24, k_scale_track_x0, track_y,
                  k_scale_track_step * (PANEL_SCALE_MAX - PANEL_SCALE_MIN), 3, 72, 86, 98);
        /* Discrete tick stops & 1x..5x labels */
        for (int s = PANEL_SCALE_MIN; s <= PANEL_SCALE_MAX; s++) {
            int tx = k_scale_track_x0 + (s - PANEL_SCALE_MIN) * k_scale_track_step;
            bool active = (s == cur_s);
            fill_rect(rgb24, tx - 1, track_y - 3, 3, 9,
                      active ? 90 : 120, active ? 236 : 138, active ? 168 : 154);
            char tlbl[4];
            snprintf(tlbl, sizeof(tlbl), "%dx", s);
            draw_text(rgb24, tx - 5, k_scale_rect.y + 27, tlbl, 1,
                      active ? 110 : 148, active ? 248 : 168, active ? 182 : 186);
        }
        /* Active slider thumb */
        int thumb_x = k_scale_track_x0 + (cur_s - PANEL_SCALE_MIN) * k_scale_track_step;
        draw_bevel_rect(rgb24, thumb_x - 6, track_y - 5, 13, 13, 86, 210, 152, false);
    }

    /* Clickable hardware RESET button next to FAST MODE in bottom emulator bar */
    bool reset_active = fp->reset_pressed || (fp->reset_flash_frames > 0);
    if (reset_active) {
        draw_bevel_rect(rgb24, k_reset_rect.x, k_reset_rect.y,
                        k_reset_rect.w, k_reset_rect.h, 206, 62, 50, true);
        draw_led(rgb24, k_reset_rect.x + 12, k_reset_rect.y + 19, 4, true, 255, 120, 80);
        draw_text(rgb24, k_reset_rect.x + 22, k_reset_rect.y + 9,  "RESET",   1, 255, 245, 235);
        draw_text(rgb24, k_reset_rect.x + 22, k_reset_rect.y + 22, "F5 / ^R", 1, 255, 224, 210);
    } else {
        uint8_t rr = fp->hover_reset ? 132 : 98;
        uint8_t rg = fp->hover_reset ?  48 : 38;
        uint8_t rb = fp->hover_reset ?  46 : 38;
        draw_bevel_rect(rgb24, k_reset_rect.x, k_reset_rect.y,
                        k_reset_rect.w, k_reset_rect.h, rr, rg, rb, false);
        draw_led(rgb24, k_reset_rect.x + 12, k_reset_rect.y + 19, 4, false, 255, 90, 70);
        draw_text(rgb24, k_reset_rect.x + 22, k_reset_rect.y + 9,  "RESET",   1, 238, 212, 208);
        draw_text(rgb24, k_reset_rect.x + 22, k_reset_rect.y + 22, "F5 / ^R", 1, 184, 146, 142);
    }

    /* Clickable FAST MODE toggle button on right side of bottom emulator bar */
    if (fp->fast_mode) {
        draw_bevel_rect(rgb24, k_fast_mode_rect.x, k_fast_mode_rect.y,
                        k_fast_mode_rect.w, k_fast_mode_rect.h, 214, 178, 36, true);
        draw_led(rgb24, k_fast_mode_rect.x + 12, k_fast_mode_rect.y + 19, 4, true, 90, 255, 120);
        draw_text(rgb24, k_fast_mode_rect.x + 22, k_fast_mode_rect.y + 9,  "FAST MODE", 1, 24, 28, 20);
        draw_text(rgb24, k_fast_mode_rect.x + 22, k_fast_mode_rect.y + 22, "ON  [F]",   1, 24, 28, 20);
    } else {
        draw_bevel_rect(rgb24, k_fast_mode_rect.x, k_fast_mode_rect.y,
                        k_fast_mode_rect.w, k_fast_mode_rect.h, 46, 54, 62, false);
        draw_led(rgb24, k_fast_mode_rect.x + 12, k_fast_mode_rect.y + 19, 4, false, 90, 255, 120);
        draw_text(rgb24, k_fast_mode_rect.x + 22, k_fast_mode_rect.y + 9,  "FAST MODE", 1, 188, 204, 218);
        draw_text(rgb24, k_fast_mode_rect.x + 22, k_fast_mode_rect.y + 22, "OFF [F]",   1, 132, 152, 168);
    }

    /* 8. Modal Sampling-Head Selector Popup Menu (drawn on top when open) */
    if (fp->popup_bay >= 0 && fp->popup_bay <= 3) {
        fp_rect_t pr = bay_popup_rect(fp->popup_bay);
        head_model_t cur_hm = tek11801_get_head(m, fp->popup_bay);
        /* Drop shadow */
        fill_rect(rgb24, pr.x + 4, pr.y + 4, pr.w, pr.h, 12, 16, 20);
        /* Menu body & Tek-blue header */
        fill_rect(rgb24, pr.x, pr.y, pr.w, pr.h, 30, 36, 44);
        draw_rect_outline(rgb24, pr.x, pr.y, pr.w, pr.h, 96, 168, 224);
        fill_rect(rgb24, pr.x + 1, pr.y + 1, pr.w - 2, BAY_POPUP_HDR_H - 1, 28, 96, 162);
        char hdr[48];
        snprintf(hdr, sizeof(hdr), "BAY M%d (CH %d/%d)",
                 fp->popup_bay + 1, fp->popup_bay * 2 + 1, fp->popup_bay * 2 + 2);
        draw_text(rgb24, pr.x + 10, pr.y + 8, hdr, 1, 240, 246, 252);

        for (int it = 0; it < BAY_POPUP_ITEMS; it++) {
            int ry = pr.y + BAY_POPUP_HDR_H + 4 + it * BAY_POPUP_ROW_H;
            bool is_cur = (k_bay_popup_items[it].model == cur_hm);
            bool is_hov = (fp->popup_hover == it);
            if (is_hov) {
                fill_rect(rgb24, pr.x + 4, ry, pr.w - 8, BAY_POPUP_ROW_H - 2, 46, 122, 192);
            } else if (is_cur) {
                fill_rect(rgb24, pr.x + 4, ry, pr.w - 8, BAY_POPUP_ROW_H - 2, 38, 66, 56);
            }
            if (is_cur) {
                draw_led(rgb24, pr.x + 13, ry + 11, 3, true, 76, 248, 134);
            }
            draw_text(rgb24, pr.x + 22, ry + 7, k_bay_popup_items[it].label, 1,
                      is_hov ? 255 : (is_cur ? 180 : 216),
                      is_hov ? 255 : (is_cur ? 255 : 226),
                      is_hov ? 255 : (is_cur ? 200 : 236));
        }
    }
}

int front_panel_dump_ppm(const front_panel_state_t *fp, const tek11801_t *m, const char *path) {
    if (!fp || !m || !path) return -1;
    size_t sz = (size_t)PANEL_WIDTH * PANEL_HEIGHT * 3;
    uint8_t *rgb = (uint8_t *)malloc(sz);
    if (!rgb) return -1;

    front_panel_render_rgb24(fp, m, rgb);

    FILE *f = fopen(path, "wb");
    if (!f) {
        free(rgb);
        return -1;
    }
    fprintf(f, "P6\n%d %d\n255\n", PANEL_WIDTH, PANEL_HEIGHT);
    size_t written = fwrite(rgb, 1, sz, f);
    fclose(f);
    free(rgb);

    if (written != sz) return -1;
    EMU_INFO("PANEL", "Dumped %dx%d front-panel PPM to '%s'", PANEL_WIDTH, PANEL_HEIGHT, path);
    return 0;
}

/* ============================================================================
 * Optional Interactive SDL2 Front-Panel Window
 * ============================================================================ */

#ifdef HAVE_SDL2

typedef struct {
    double   phase;
    double   freq_hz;
    double   env;
    bool     active;
    bool     muted;
    int      hold_samples;
    uint64_t last_trigger_count;
} beeper_audio_state_t;

struct front_panel_sdl {
    SDL_Window          *win;
    SDL_Renderer        *ren;
    SDL_Texture         *tex;
    uint8_t             *rgb24;
    int                  cur_scale;
    SDL_AudioDeviceID    audio_dev;
    beeper_audio_state_t audio;
};

static void beeper_audio_callback(void *userdata, Uint8 *stream, int len) {
    beeper_audio_state_t *st = (beeper_audio_state_t *)userdata;
    int16_t *out = (int16_t *)stream;
    int n = len / (int)sizeof(int16_t);
    const double sr = 44100.0;
    const double env_step = 1.0 / (0.002 * sr); /* 2 ms smooth ramp to eliminate pops */

    for (int i = 0; i < n; i++) {
        bool gate = !st->muted && (st->active || st->hold_samples > 0) && st->freq_hz > 20.0;
        if (st->hold_samples > 0) {
            st->hold_samples--;
        }
        if (gate) {
            if (st->env < 1.0) {
                st->env += env_step;
                if (st->env > 1.0) st->env = 1.0;
            }
        } else {
            if (st->env > 0.0) {
                st->env -= env_step;
                if (st->env < 0.0) st->env = 0.0;
            }
        }
        if (st->env > 0.0) {
            /* Soft-filtered 555 square/pulse tone (fundamental + odd 3rd harmonic) */
            double s1 = sin(st->phase);
            double s3 = sin(3.0 * st->phase) * 0.25;
            double sample = (s1 + s3) * 0.8 * st->env * 4200.0;
            out[i] = (int16_t)sample;
            st->phase += (2.0 * 3.14159265358979323846 * st->freq_hz) / sr;
            if (st->phase >= 2.0 * 3.14159265358979323846) {
                st->phase -= 2.0 * 3.14159265358979323846;
            }
        } else {
            out[i] = 0;
        }
    }
}

static void sdl_sync_beeper_audio(front_panel_sdl_t *sdl, const front_panel_state_t *fp, const tek11801_t *m) {
    if (!sdl || sdl->audio_dev == 0 || !fp || !m) return;
    SDL_LockAudioDevice(sdl->audio_dev);
    sdl->audio.muted  = fp->muted;
    sdl->audio.active = m->exp.beeper_active;
    if (m->exp.beeper_freq_hz > 0U) {
        sdl->audio.freq_hz = (double)m->exp.beeper_freq_hz;
    } else if (m->exp.beeper_last_tone != 0U) {
        sdl->audio.freq_hz = (double)board_exp_beeper_freq_hz(m->exp.beeper_last_tone);
    }
    if (m->exp.beeper_trigger_count != sdl->audio.last_trigger_count) {
        sdl->audio.last_trigger_count = m->exp.beeper_trigger_count;
        /* Hold at least ~22 ms (970 samples @ 44.1 kHz) so brief key clicks are crisp even in Fast Mode */
        if (sdl->audio.hold_samples < 970) {
            sdl->audio.hold_samples = 970;
        }
    }
    SDL_UnlockAudioDevice(sdl->audio_dev);
}

static void sdl_to_panel_coords(front_panel_sdl_t *sdl, int wx, int wy, int *px, int *py) {
    int s = sdl ? sdl->cur_scale : PANEL_SCALE_MIN;
    front_panel_window_to_panel(wx, wy, s, px, py);
}

static void sdl_sync_window_scale(front_panel_sdl_t *sdl, const front_panel_state_t *fp) {
    if (!sdl || !sdl->win || !fp) return;
    int s = front_panel_clamp_scale(fp->ui_scale);
    if (s != sdl->cur_scale) {
        SDL_SetWindowSize(sdl->win, PANEL_WIDTH * s, PANEL_HEIGHT * s);
        sdl->cur_scale = s;
    }
}

static int key_to_button(SDL_Keycode sym) {
    switch (sym) {
        case SDLK_1:     return 0;  /* WAVEFORM (0x30) */
        case SDLK_2:     return 1;  /* TRIGGER (0x31) */
        case SDLK_3:     return 2;  /* MEASURE (0x32) */
        case SDLK_4:     return 3;  /* STORE/RECALL (0x33) */
        case SDLK_5:     return 4;  /* ENHANCED ACCURACY (0x34) */
        case SDLK_t:
        case SDLK_c:     return 5;  /* TOUCH PANEL ON/OFF (0x35) */
        case SDLK_6:
        case SDLK_u:     return 6;  /* UTILITY (0x36) */
        case SDLK_SPACE: return 7;  /* RUN/STOP (0x38) */
        case SDLK_a:     return 8;  /* AUTOSET (0x39) */
        case SDLK_h:     return 9;  /* HARDCOPY (0x3A) */
        case SDLK_s:     return 10; /* SEQUENCE SETTING (0x3B) */
        case SDLK_e:     return 4;  /* ENHANCED ACCURACY alias */
        default:         return -1;
    }
}

front_panel_sdl_t *front_panel_sdl_create(const char *title, int scale) {
    scale = front_panel_clamp_scale(scale);
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        EMU_ERR("SDL2", "SDL_Init failed: %s", SDL_GetError());
        return NULL;
    }
    front_panel_sdl_t *s = (front_panel_sdl_t *)calloc(1, sizeof(*s));
    if (!s) return NULL;
    s->cur_scale = scale;

    /* Force nearest-neighbor texture scaling so 1x..5x integer scaling stays razor-sharp */
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0");

    s->win = SDL_CreateWindow(title,
                              SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                              PANEL_WIDTH * scale, PANEL_HEIGHT * scale,
                              SDL_WINDOW_SHOWN);
    if (!s->win) {
        EMU_ERR("SDL2", "SDL_CreateWindow failed: %s", SDL_GetError());
        free(s);
        return NULL;
    }
    s->ren = SDL_CreateRenderer(s->win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!s->ren) {
        s->ren = SDL_CreateRenderer(s->win, -1, SDL_RENDERER_SOFTWARE);
    }
    if (!s->ren) {
        EMU_ERR("SDL2", "SDL_CreateRenderer failed: %s", SDL_GetError());
        SDL_DestroyWindow(s->win);
        free(s);
        return NULL;
    }
    s->tex = SDL_CreateTexture(s->ren, SDL_PIXELFORMAT_RGB24,
                               SDL_TEXTUREACCESS_STREAMING,
                               PANEL_WIDTH, PANEL_HEIGHT);
    s->rgb24 = (uint8_t *)malloc((size_t)PANEL_WIDTH * PANEL_HEIGHT * 3);
    if (!s->tex || !s->rgb24) {
        EMU_ERR("SDL2", "Failed to allocate SDL texture/framebuffer");
        front_panel_sdl_destroy(s);
        return NULL;
    }

    /* Optional SDL2 audio for EXP 0x3800 555-timer beeper (gracefully silent if no audio device) */
    if (SDL_InitSubSystem(SDL_INIT_AUDIO) == 0) {
        SDL_AudioSpec want, have;
        memset(&want, 0, sizeof(want));
        want.freq     = 44100;
        want.format   = AUDIO_S16SYS;
        want.channels = 1;
        want.samples  = 512;
        want.callback = beeper_audio_callback;
        want.userdata = &s->audio;
        s->audio_dev = SDL_OpenAudioDevice(NULL, 0, &want, &have, 0);
        if (s->audio_dev != 0) {
            SDL_PauseAudioDevice(s->audio_dev, 0);
            EMU_INFO("SDL2", "Beeper audio initialized (%d Hz)", have.freq);
        } else {
            EMU_INFO("SDL2", "Audio device unavailable (%s); continuing silent", SDL_GetError());
        }
    }
    return s;
}

bool front_panel_sdl_poll(front_panel_sdl_t *sdl, front_panel_state_t *fp, tek11801_t *m) {
    SDL_Event ev;
    while (SDL_PollEvent(&ev)) {
        switch (ev.type) {
            case SDL_QUIT:
                return true;

            case SDL_KEYDOWN: {
                SDL_Keycode sym = ev.key.keysym.sym;
                if (sym == SDLK_ESCAPE) {
                    if (fp->popup_bay >= 0) {
                        fp->popup_bay   = -1;
                        fp->popup_hover = -1;
                        break;
                    }
                    return true;
                }
                if (ev.key.repeat == 0) {
                    int btn = key_to_button(sym);
                    if (btn >= 0) {
                        fp->last_btn_idx = btn;
                        board_exp_set_button(&m->exp, btn, true);
                    } else if (sym == SDLK_g) {
                        fp->show_graticule = !fp->show_graticule;
                    } else if (sym == SDLK_m) {
                        fp->muted = !fp->muted;
                    } else if (sym == SDLK_f || sym == SDLK_TAB) {
                        fp->fast_mode = !fp->fast_mode;
                    } else if (sym == SDLK_F5 || (sym == SDLK_r && (ev.key.keysym.mod & KMOD_CTRL))) {
                        front_panel_trigger_reset(fp, m);
                    }
                }
                /* Knob keyboard shortcuts (allow repeat for smooth turning) */
                if (sym == SDLK_LEFTBRACKET)  apply_knob_delta(fp, m, 0, -1);
                if (sym == SDLK_RIGHTBRACKET) apply_knob_delta(fp, m, 0,  1);
                if (sym == SDLK_SEMICOLON)    apply_knob_delta(fp, m, 1, -1);
                if (sym == SDLK_QUOTE)        apply_knob_delta(fp, m, 1,  1);
                if (sym == SDLK_MINUS)        apply_knob_delta(fp, m, 2, -1);
                if (sym == SDLK_EQUALS)       apply_knob_delta(fp, m, 2,  1);
                break;
            }

            case SDL_KEYUP: {
                int btn = key_to_button(ev.key.keysym.sym);
                if (btn >= 0) {
                    board_exp_set_button(&m->exp, btn, false);
                }
                break;
            }

            case SDL_MOUSEBUTTONDOWN: {
                int px, py;
                sdl_to_panel_coords(sdl, ev.button.x, ev.button.y, &px, &py);
                if (ev.button.button == SDL_BUTTON_LEFT) {
                    front_panel_mouse_down(fp, m, px, py);
                } else if (ev.button.button == SDL_BUTTON_RIGHT) {
                    front_panel_mouse_right_down(fp, m, px, py);
                }
                break;
            }

            case SDL_MOUSEMOTION: {
                int px, py;
                sdl_to_panel_coords(sdl, ev.motion.x, ev.motion.y, &px, &py);
                front_panel_mouse_move(fp, m, px, py);
                break;
            }

            case SDL_MOUSEBUTTONUP:
                if (ev.button.button == SDL_BUTTON_LEFT) {
                    int px, py;
                    sdl_to_panel_coords(sdl, ev.button.x, ev.button.y, &px, &py);
                    front_panel_mouse_up(fp, m, px, py);
                }
                break;

            case SDL_MOUSEWHEEL: {
                int mx = 0, my = 0, px = 0, py = 0;
                SDL_GetMouseState(&mx, &my);
                sdl_to_panel_coords(sdl, mx, my, &px, &py);
                front_panel_mouse_wheel(fp, m, px, py, ev.wheel.y);
                break;
            }

            default:
                break;
        }
        sdl_sync_window_scale(sdl, fp);
    }
    return false;
}

void front_panel_sdl_present(front_panel_sdl_t *sdl, front_panel_state_t *fp, const tek11801_t *m) {
    if (!sdl || !sdl->tex || !sdl->rgb24 || !fp || !m) return;
    sdl_sync_window_scale(sdl, fp);
    sdl_sync_beeper_audio(sdl, fp, m);
    if (!m->exp.touch_active && fp->touch_fade_frames > 0) {
        fp->touch_fade_frames--;
    }
    if (fp->reset_flash_frames > 0) {
        fp->reset_flash_frames--;
    }
    fp->frame_counter++;
    front_panel_render_rgb24(fp, m, sdl->rgb24);
    SDL_UpdateTexture(sdl->tex, NULL, sdl->rgb24, PANEL_WIDTH * 3);
    SDL_RenderClear(sdl->ren);
    SDL_RenderCopy(sdl->ren, sdl->tex, NULL, NULL);
    SDL_RenderPresent(sdl->ren);
}

void front_panel_sdl_destroy(front_panel_sdl_t *sdl) {
    if (!sdl) return;
    if (sdl->audio_dev != 0) {
        SDL_CloseAudioDevice(sdl->audio_dev);
        sdl->audio_dev = 0;
    }
    free(sdl->rgb24);
    if (sdl->tex) SDL_DestroyTexture(sdl->tex);
    if (sdl->ren) SDL_DestroyRenderer(sdl->ren);
    if (sdl->win) SDL_DestroyWindow(sdl->win);
    free(sdl);
    SDL_Quit();
}

#else

front_panel_sdl_t *front_panel_sdl_create(const char *title, int scale) {
    (void)title; (void)scale;
    EMU_WARN("SDL2", "Built without SDL2 support; use --panel-dump or --dump-ppm for headless output.");
    return NULL;
}
bool front_panel_sdl_poll(front_panel_sdl_t *sdl, front_panel_state_t *fp, tek11801_t *m) {
    (void)sdl; (void)fp; (void)m;
    return true;
}
void front_panel_sdl_present(front_panel_sdl_t *sdl, front_panel_state_t *fp, const tek11801_t *m) {
    (void)sdl; (void)fp; (void)m;
}
void front_panel_sdl_destroy(front_panel_sdl_t *sdl) { (void)sdl; }

#endif
