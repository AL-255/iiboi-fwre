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
 * Front-Panel Layout Geometry (Tektronix 11801)
 * ============================================================================ */

typedef struct {
    const char *label;
    const char *key_hint;
    fp_rect_t   rect;
    uint8_t     accent_r, accent_g, accent_b;
    int         led_src; /* 0..7 = 8279 LED bit, 8..10 = fp_led_ctrl[0] bits 2..4 */
} fp_button_def_t;

static const fp_button_def_t k_buttons[EXP_FP_NUM_BUTTONS] = {
    /* Row 0: Major Menus */
    { "WAVEFORM", "1",   { 788,  84, 108, 46 },  30, 118, 178, 0 },
    { "TRIGGER",  "2",   { 906,  84, 108, 46 },  30, 118, 178, 1 },
    { "MEASURE",  "3",   {1024,  84, 108, 46 },  30, 118, 178, 2 },
    /* Row 1: System / Storage / Clear */
    { "UTILITY",  "4",   { 788, 140, 108, 46 },  30, 118, 178, 3 },
    { "STORE",    "5",   { 906, 140, 108, 46 },  30, 118, 178, 4 },
    { "CLR MENU", "C",   {1024, 140, 108, 46 },  88, 104, 122, 5 },
    /* Row 2: Quick Actions */
    { "AUTOSET",  "A",   { 788, 196, 108, 46 }, 196, 134,  34, 6 },
    { "HARDCOPY", "H",   { 906, 196, 108, 46 },  88, 104, 122, 7 },
    { "RUN/STOP", "SPC", {1024, 196, 108, 46 },  44, 152,  96, 8 },
    /* Row 3: Acquisition Mode */
    { "SINGLE",   "S",   { 788, 252, 108, 46 },  88, 104, 122, 9 },
    { "ENHANCED", "E",   { 906, 252, 108, 46 },  88, 104, 122, 10 }
};

typedef struct {
    const char *label;
    const char *port_tag;
    int         cx, cy, radius;
    fp_rect_t   dec_btn;
    fp_rect_t   inc_btn;
} fp_knob_def_t;

static const fp_knob_def_t k_knobs[3] = {
    { "KNOB 1",    "0x202C",  848, 398, 40, { 808, 452, 36, 22 }, { 852, 452, 36, 22 } },
    { "KNOB 2",    "0x202E",  976, 398, 40, { 936, 452, 36, 22 }, { 980, 452, 36, 22 } },
    { "INTENSITY", "CRT",    1088, 398, 28, {1056, 452, 30, 22 }, {1090, 452, 30, 22 } }
};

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
    fp->hover_btn      = -1;
    fp->pressed_btn    = -1;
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
    int col = (rx * EXP_TOUCH_COLS) / PANEL_CRT_W;
    int row = (ry * EXP_TOUCH_ROWS) / PANEL_CRT_H;
    if (col < 0) col = 0;
    if (col >= EXP_TOUCH_COLS) col = EXP_TOUCH_COLS - 1;
    if (row < 0) row = 0;
    if (row >= EXP_TOUCH_ROWS) row = EXP_TOUCH_ROWS - 1;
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
    }
}

void front_panel_mouse_move(front_panel_state_t *fp, tek11801_t *m, int x, int y) {
    if (!fp || !m) return;

    fp->hover_btn = front_panel_hit_button(x, y);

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
    fp->drag_knob = -1;
}

void front_panel_mouse_wheel(front_panel_state_t *fp, tek11801_t *m, int x, int y, int wheel_y) {
    if (!fp || !m || wheel_y == 0) return;
    int knob = front_panel_hit_knob(x, y);
    if (knob >= 0) {
        apply_knob_delta(fp, m, knob, wheel_y);
    }
}

/* ============================================================================
 * Software Front-Panel Renderer (1160x720 RGB24)
 * ============================================================================ */

static void draw_knob(uint8_t *buf, const fp_knob_def_t *k, float angle_rad,
                      const char *val_str, bool dragging) {
    /* Subtle shadow */
    fill_circle(buf, k->cx + 3, k->cy + 4, k->radius + 2, 22, 28, 34);
    /* Outer knurled bezel ring */
    fill_circle(buf, k->cx, k->cy, k->radius + 2, 42, 50, 60);
    for (int i = 0; i < 24; i++) {
        float a = (float)i * (6.2831853f / 24.0f);
        int kx = k->cx + (int)lroundf(cosf(a) * (float)(k->radius + 1));
        int ky = k->cy + (int)lroundf(sinf(a) * (float)(k->radius + 1));
        put_px(buf, kx, ky, 92, 106, 122);
    }
    /* Main knob body */
    uint8_t body = dragging ? 78 : 64;
    fill_circle(buf, k->cx, k->cy, k->radius - 2, body, (uint8_t)(body + 10), (uint8_t)(body + 20));
    /* Recessed inner cap */
    fill_circle(buf, k->cx, k->cy, k->radius - 11, 46, 55, 66);
    draw_circle_ring(buf, k->cx, k->cy, k->radius - 11, 1, 104, 118, 134, 180);

    /* Rotating dial pointer */
    int px = k->cx + (int)lroundf(cosf(angle_rad) * (float)(k->radius - 6));
    int py = k->cy + (int)lroundf(sinf(angle_rad) * (float)(k->radius - 6));
    int ix = k->cx + (int)lroundf(cosf(angle_rad) * 6.0f);
    int iy = k->cy + (int)lroundf(sinf(angle_rad) * 6.0f);
    draw_line(buf, ix, iy, px, py, 230, 245, 255, 2);
    fill_circle(buf, px, py, 3, 64, 215, 255);

    /* Labels above knob */
    int lbl_x = k->cx - (int)strlen(k->label) * 3;
    draw_text(buf, lbl_x, k->cy - k->radius - 24, k->label, 1, 215, 228, 240);
    int tag_x = k->cx - (int)strlen(k->port_tag) * 3;
    draw_text(buf, tag_x, k->cy - k->radius - 13, k->port_tag, 1, 125, 165, 195);

    /* [-] and [+] detent buttons below knob */
    draw_bevel_rect(buf, k->dec_btn.x, k->dec_btn.y, k->dec_btn.w, k->dec_btn.h, 58, 70, 84, false);
    draw_text(buf, k->dec_btn.x + k->dec_btn.w / 2 - 3, k->dec_btn.y + 7, "-", 1, 220, 232, 245);
    draw_bevel_rect(buf, k->inc_btn.x, k->inc_btn.y, k->inc_btn.w, k->inc_btn.h, 58, 70, 84, false);
    draw_text(buf, k->inc_btn.x + k->inc_btn.w / 2 - 3, k->inc_btn.y + 7, "+", 1, 220, 232, 245);

    /* Value readout below buttons */
    int vx = k->cx - (int)strlen(val_str) * 3;
    draw_text(buf, vx, k->dec_btn.y + 28, val_str, 1, 110, 230, 195);
}

void front_panel_render_rgb24(const front_panel_state_t *fp, const tek11801_t *m, uint8_t *rgb24) {
    if (!fp || !m || !rgb24) return;

    /* 1. Classic Tektronix 11801 Blue-Grey Chassis Background */
    fill_rect(rgb24, 0, 0, PANEL_WIDTH, PANEL_HEIGHT, 58, 70, 84);
    draw_bevel_rect(rgb24, 4, 4, PANEL_WIDTH - 8, PANEL_HEIGHT - 8, 60, 72, 86, false);

    /* 2. Top Brand Header Strip */
    fill_rect(rgb24, 8, 8, PANEL_WIDTH - 16, 36, 36, 45, 56);
    fill_rect(rgb24, 8, 42, PANEL_WIDTH - 16, 3, 0, 146, 206); /* Tektronix cyan-blue stripe */
    draw_text(rgb24, 24, 18, "TEKTRONIX", 2, 0, 186, 242);
    draw_text(rgb24, 148, 18, "11801", 2, 235, 244, 252);
    draw_text(rgb24, 230, 22, "DIGITAL SAMPLING OSCILLOSCOPE", 1, 175, 196, 214);

    /* Power / System Health LEDs in top-right */
    bool vrtx_ok = m->exp.reached_vrtx_go;
    bool dsy_ok  = (m->dsy.diag_latch == 0x0300U) || m->dsy.reached_c_post;
    draw_led(rgb24, 960, 26, 4, true, 48, 245, 130);
    draw_text(rgb24, 970, 23, "PWR", 1, 190, 210, 225);
    draw_led(rgb24, 1020, 26, 4, vrtx_ok, 48, 225, 255);
    draw_text(rgb24, 1030, 23, "VRTX", 1, 190, 210, 225);
    draw_led(rgb24, 1088, 26, 4, dsy_ok, 255, 205, 55);
    draw_text(rgb24, 1098, 23, "DSY", 1, 190, 210, 225);

    /* 3. Left: Recessed Tektronix CRT Bezel */
    draw_bevel_rect(rgb24, 18, 52, PANEL_CRT_W + 40, PANEL_CRT_H + 36, 34, 41, 50, true);
    draw_bevel_rect(rgb24, 28, 60, PANEL_CRT_W + 20, PANEL_CRT_H + 20, 20, 25, 31, true);
    draw_rect_outline(rgb24, PANEL_CRT_X - 2, PANEL_CRT_Y - 2, PANEL_CRT_W + 4, PANEL_CRT_H + 4, 10, 14, 18);

    /* Render live upright landscape 704x560 CRT into temporary buffer and blit */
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

    /* Subtle touchscreen bezel label under CRT */
    draw_text(rgb24, 38, PANEL_CRT_Y + PANEL_CRT_H + 6,
              "TOUCHSCREEN CRT (11x22 IR MATRIX -> 8279 0x3300/IR4)", 1, 140, 165, 185);

    /* 4. Right Upper: 11 Front-Panel Pushbuttons + Live EXP LEDs */
    draw_bevel_rect(rgb24, 774, 52, 370, 262, 46, 56, 68, true);
    draw_text(rgb24, 788, 62, "MAJOR MENUS & ACQUISITION", 1, 178, 204, 224);

    uint8_t leds_8279 = board_exp_get_8279_leds(&m->exp);
    uint8_t led_ctrl0 = m->exp.fp_led_ctrl[0];

    for (int i = 0; i < EXP_FP_NUM_BUTTONS; i++) {
        const fp_button_def_t *b = &k_buttons[i];
        bool pressed = (fp->pressed_btn == i) || ((m->exp.fp_btn_mask & (1U << i)) != 0);
        bool hovered = (fp->hover_btn == i);

        uint8_t br = pressed ? 44 : (hovered ? 76 : 64);
        uint8_t bg = pressed ? 54 : (hovered ? 88 : 76);
        uint8_t bb = pressed ? 66 : (hovered ? 102 : 90);
        draw_bevel_rect(rgb24, b->rect.x, b->rect.y, b->rect.w, b->rect.h, br, bg, bb, pressed);

        /* Top color accent bar */
        fill_rect(rgb24, b->rect.x + 3, b->rect.y + 3, b->rect.w - 6, 4,
                  b->accent_r, b->accent_g, b->accent_b);

        /* Live LED driven by EXP 8279 Display RAM (0x3300) or 0x2038 */
        bool led_on = false;
        if (b->led_src < 8) {
            led_on = (leds_8279 & (1U << b->led_src)) != 0;
        } else {
            led_on = (led_ctrl0 & (1U << (b->led_src - 6))) != 0;
        }
        draw_led(rgb24, b->rect.x + b->rect.w - 11, b->rect.y + 15, 3,
                 led_on || pressed, 64, 255, 140);

        /* Button text + keyboard shortcut */
        int dy = pressed ? 1 : 0;
        draw_text(rgb24, b->rect.x + 8, b->rect.y + 16 + dy, b->label, 1, 232, 240, 248);
        char hint[12];
        snprintf(hint, sizeof(hint), "[%s]", b->key_hint);
        draw_text(rgb24, b->rect.x + 8, b->rect.y + 31 + dy, hint, 1, 148, 174, 196);
    }

    /* Graticule toggle indicator in empty 12th slot */
    draw_bevel_rect(rgb24, 1024, 252, 108, 46, 52, 62, 74, true);
    draw_text(rgb24, 1034, 262, "GRATICULE", 1, 175, 198, 218);
    draw_text(rgb24, 1034, 278, fp->show_graticule ? "ON  [G]" : "OFF [G]", 1,
              fp->show_graticule ? 96 : 150, fp->show_graticule ? 240 : 160, 175);

    /* 5. Right Middle: Dual Rotary Encoders (0x202C/0x202E) + Intensity Knob */
    draw_bevel_rect(rgb24, 774, 324, 370, 196, 46, 56, 68, true);
    draw_text(rgb24, 788, 333, "ROTARY KNOBS (MOUSE WHEEL / DRAG / +/-)", 1, 178, 204, 224);

    char kbuf0[16], kbuf1[16], kbuf2[16];
    snprintf(kbuf0, sizeof(kbuf0), "0x%02X", m->exp.fp_enc[0] & 0x3FU);
    snprintf(kbuf1, sizeof(kbuf1), "0x%02X", m->exp.fp_enc[1] & 0x3FU);
    snprintf(kbuf2, sizeof(kbuf2), "%3u%%", (unsigned)((fp->crt_brightness * 100U) / 255U));

    float ang0 = -1.5707963f + ((float)(m->exp.fp_enc[0] & 0x3FU) / 64.0f) * 6.2831853f;
    float ang1 = -1.5707963f + ((float)(m->exp.fp_enc[1] & 0x3FU) / 64.0f) * 6.2831853f;
    float ang2 = -2.3561945f + ((float)fp->crt_brightness / 255.0f) * 4.7123889f;

    draw_knob(rgb24, &k_knobs[0], ang0, kbuf0, fp->drag_knob == 0);
    draw_knob(rgb24, &k_knobs[1], ang1, kbuf1, fp->drag_knob == 1);
    draw_knob(rgb24, &k_knobs[2], ang2, kbuf2, fp->drag_knob == 2);

    /* 6. Right Lower: 3 Sampling Head Plug-in Bays */
    draw_bevel_rect(rgb24, 774, 530, 370, 114, 46, 56, 68, true);
    draw_text(rgb24, 788, 539, "SAMPLING HEAD PLUG-IN BAYS", 1, 178, 204, 224);

    static const char * const bay_names[3] = { "CH1/M1", "CH2/M2", "CH3/M3" };
    static const char * const bay_heads[3] = { "SD-24",  "SD-26",  "SD-22"  };
    for (int i = 0; i < 3; i++) {
        int bx = 788 + i * 118;
        int by = 554;
        draw_bevel_rect(rgb24, bx, by, 108, 78, 34, 42, 52, true);
        draw_text(rgb24, bx + 8, by + 8, bay_names[i], 1, 200, 218, 234);
        draw_text(rgb24, bx + 8, by + 20, bay_heads[i], 1, 0, 192, 238);
        /* Virtual metallic SMA connector */
        fill_circle(rgb24, bx + 54, by + 52, 14, 150, 160, 172);
        fill_circle(rgb24, bx + 54, by + 52, 9, 198, 172, 92);
        fill_circle(rgb24, bx + 54, by + 52, 3, 28, 32, 38);
        /* Bay status LED driven by EXP LED latches / ACQM */
        bool bay_led = (i == 0) ? ((m->exp.fp_led_ctrl[1] & 0x80U) != 0 || m->acqm.reached_main)
                     : (i == 1) ? ((m->exp.fp_led_ctrl[2] & 0x0EU) != 0)
                     :            ((m->exp.diag_led & 0x40U) != 0);
        draw_led(rgb24, bx + 92, by + 13, 3, bay_led, 60, 240, 130);
    }

    /* 7. Bottom Compact Telemetry & Controls Status Bar */
    draw_bevel_rect(rgb24, 18, 654, PANEL_WIDTH - 36, 56, 18, 24, 32, true);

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
             "TOUCH:%-7s  KNOB1:%02X  KNOB2:%02X  8279_LED:%02X  BTN:%-8s  | KEYS: 1-5,C,A,H,SPC,S,E | [ ] ; ' Knobs | G Grat | ESC Quit",
             touch_str, m->exp.fp_enc[0] & 0x3FU, m->exp.fp_enc[1] & 0x3FU, leds_8279, btn_str);

    draw_text(rgb24, 28, 666, line1, 1, 108, 242, 188);
    draw_text(rgb24, 28, 686, line2, 1, 165, 198, 224);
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

struct front_panel_sdl {
    SDL_Window   *win;
    SDL_Renderer *ren;
    SDL_Texture  *tex;
    uint8_t      *rgb24;
};

static void sdl_to_panel_coords(front_panel_sdl_t *sdl, int wx, int wy, int *px, int *py) {
    int ww = PANEL_WIDTH, wh = PANEL_HEIGHT;
    if (sdl && sdl->win) {
        SDL_GetWindowSize(sdl->win, &ww, &wh);
    }
    if (ww <= 0) ww = PANEL_WIDTH;
    if (wh <= 0) wh = PANEL_HEIGHT;
    *px = (wx * PANEL_WIDTH) / ww;
    *py = (wy * PANEL_HEIGHT) / wh;
}

static int key_to_button(SDL_Keycode sym) {
    switch (sym) {
        case SDLK_1:     return 0;  /* WAVEFORM */
        case SDLK_2:     return 1;  /* TRIGGER */
        case SDLK_3:     return 2;  /* MEASURE */
        case SDLK_4:     return 3;  /* UTILITY */
        case SDLK_5:     return 4;  /* STORE */
        case SDLK_c:     return 5;  /* CLR MENU */
        case SDLK_a:     return 6;  /* AUTOSET */
        case SDLK_h:     return 7;  /* HARDCOPY */
        case SDLK_SPACE: return 8;  /* RUN/STOP */
        case SDLK_s:     return 9;  /* SINGLE */
        case SDLK_e:     return 10; /* ENHANCED */
        default:         return -1;
    }
}

front_panel_sdl_t *front_panel_sdl_create(const char *title, int scale) {
    if (scale < 1) scale = 1;
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        EMU_ERR("SDL2", "SDL_Init failed: %s", SDL_GetError());
        return NULL;
    }
    front_panel_sdl_t *s = (front_panel_sdl_t *)calloc(1, sizeof(*s));
    if (!s) return NULL;

    s->win = SDL_CreateWindow(title,
                              SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                              PANEL_WIDTH * scale, PANEL_HEIGHT * scale,
                              SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    if (!s->win) {
        EMU_ERR("SDL2", "SDL_CreateWindow failed: %s", SDL_GetError());
        free(s);
        return NULL;
    }
    s->ren = SDL_CreateRenderer(s->win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!s->ren) {
        s->ren = SDL_CreateRenderer(s->win, -1, SDL_RENDERER_SOFTWARE);
    }
    s->tex = SDL_CreateTexture(s->ren, SDL_PIXELFORMAT_RGB24,
                               SDL_TEXTUREACCESS_STREAMING,
                               PANEL_WIDTH, PANEL_HEIGHT);
    s->rgb24 = (uint8_t *)malloc((size_t)PANEL_WIDTH * PANEL_HEIGHT * 3);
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
                if (sym == SDLK_ESCAPE) return true;
                if (ev.key.repeat == 0) {
                    int btn = key_to_button(sym);
                    if (btn >= 0) {
                        fp->last_btn_idx = btn;
                        board_exp_set_button(&m->exp, btn, true);
                    } else if (sym == SDLK_g) {
                        fp->show_graticule = !fp->show_graticule;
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

            case SDL_MOUSEBUTTONDOWN:
                if (ev.button.button == SDL_BUTTON_LEFT) {
                    int px, py;
                    sdl_to_panel_coords(sdl, ev.button.x, ev.button.y, &px, &py);
                    front_panel_mouse_down(fp, m, px, py);
                }
                break;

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
    }
    return false;
}

void front_panel_sdl_present(front_panel_sdl_t *sdl, front_panel_state_t *fp, const tek11801_t *m) {
    if (!sdl || !sdl->tex || !sdl->rgb24 || !fp || !m) return;
    if (!m->exp.touch_active && fp->touch_fade_frames > 0) {
        fp->touch_fade_frames--;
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
