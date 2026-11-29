#ifndef TEK11801_FRONT_PANEL_H
#define TEK11801_FRONT_PANEL_H

#include <stdint.h>
#include <stdbool.h>
#include "machine.h"
#include "video_out.h"

/* ============================================================================
 * Tektronix 11801 Interactive Front-Panel GUI (Software RGB24 + Optional SDL2)
 *
 * Renders the full Tektronix 11801 Digital Sampling Oscilloscope front panel:
 *   - Recessed 560x704 portrait CRT (exact 1:1 integer scale, Color Map LUT + DAC)
 *   - Working 11x22 infrared touchscreen (click/drag on CRT -> 8279 + Master IR4)
 *   - 11 tactile front-panel pushbuttons + live backlit indicators (8279 + 0x2038..0x203C)
 *   - 2 stacked primary rotary encoders (0x202C/0x202E + Slave2 IR0) + CRT Intensity knob
 *   - 4 vertical sampling-head plug-in bays (CH1/2..CH7/8) + live CPU/POST/input status bar
 * ============================================================================ */

#define PANEL_WIDTH   1360
#define PANEL_HEIGHT  860

/* CRT active viewport geometry within the 1360x860 front panel (1:1 integer scale) */
#define PANEL_CRT_X   36
#define PANEL_CRT_Y   70
#define PANEL_CRT_W   VIDEO_CRT_W   /* 560 */
#define PANEL_CRT_H   VIDEO_CRT_H   /* 704 */

#define PANEL_SCALE_MIN  1
#define PANEL_SCALE_MAX  5

typedef struct {
    int x, y, w, h;
} fp_rect_t;

typedef struct {
    /* Interactive UI state */
    uint8_t   crt_brightness;       /* 0..255 (default 210) */
    bool      show_graticule;       /* Toggleable faint CRT graticule */
    bool      fast_mode;            /* Unthrottled full-speed execution toggle */
    bool      muted;                /* Mute SDL2 audible beeper output */
    int       ui_scale;             /* Discrete integer window scale (1..5) */
    bool      drag_scale;           /* Mouse dragging integer scale slider */
    bool      hover_reset;          /* Mouse hovering over RESET button */
    bool      reset_pressed;        /* Mouse holding RESET button */
    uint32_t  reset_flash_frames;   /* Brief visual feedback after reset */
    int       hover_btn;            /* -1 or 0..10 */
    int       hover_bay;            /* -1 or 0..3 (module bays M1..M4) */
    int       popup_bay;            /* -1 or 0..3 (open module selector popup) */
    int       popup_hover;          /* -1 or 0..5 (hovered popup option) */
    int       pressed_head_bay;     /* -1 or 0..3 (held module front-panel channel btn) */
    int       pressed_head_subch;   /* -1 or 0..1 */
    int       pressed_btn;          /* -1 or 0..10 (mouse hold) */
    int       drag_knob;            /* -1 = none, 0 = Knob 1, 1 = Knob 2, 2 = Intensity */
    int       drag_last_x;
    int       drag_last_y;
    int       drag_accum;
    bool      touch_dragging;
    int       touch_px_x;           /* Last CRT touch pixel X (0..PANEL_CRT_W-1) */
    int       touch_px_y;           /* Last CRT touch pixel Y (0..PANEL_CRT_H-1) */
    uint32_t  touch_fade_frames;    /* Visual touch feedback persistence */
    int       last_btn_idx;         /* Last pressed button index for status bar */
    uint32_t  frame_counter;
} front_panel_state_t;

/* Initialize front-panel UI state with defaults */
void front_panel_init(front_panel_state_t *fp);

/* Hit-test & input dispatch helpers (usable both from SDL2 events and unit tests) */
bool front_panel_crt_pixel_to_grid(int panel_x, int panel_y, int *out_row, int *out_col);
int  front_panel_hit_button(int panel_x, int panel_y);
int  front_panel_hit_knob(int panel_x, int panel_y);
int  front_panel_hit_knob_step(int panel_x, int panel_y, int *out_delta);
int          front_panel_hit_module_bay(int panel_x, int panel_y);
int          front_panel_hit_head_button(const tek11801_t *m, int panel_x, int panel_y, int *out_subch);
int          front_panel_hit_bay_popup(const front_panel_state_t *fp, int panel_x, int panel_y);
head_model_t front_panel_popup_item_model(int item_idx);
bool         front_panel_hit_fast_mode(int panel_x, int panel_y);
bool front_panel_hit_reset(int panel_x, int panel_y);
bool front_panel_hit_scale_slider(int panel_x, int panel_y, int *out_scale);
int  front_panel_clamp_scale(int scale);
void front_panel_set_scale(front_panel_state_t *fp, int scale);
void front_panel_window_to_panel(int win_x, int win_y, int scale, int *out_px, int *out_py);

/* Trigger a clean full-system hardware reset while preserving user UI toggles */
void front_panel_trigger_reset(front_panel_state_t *fp, tek11801_t *m);

/* Feed synthetic pointer/wheel events into the front panel & live emulator hardware */
void front_panel_mouse_down(front_panel_state_t *fp, tek11801_t *m, int x, int y);
void front_panel_mouse_right_down(front_panel_state_t *fp, tek11801_t *m, int x, int y);
void front_panel_mouse_move(front_panel_state_t *fp, tek11801_t *m, int x, int y);
void front_panel_mouse_up(front_panel_state_t *fp, tek11801_t *m, int x, int y);
void front_panel_mouse_wheel(front_panel_state_t *fp, tek11801_t *m, int x, int y, int wheel_y);

/* Pure software render of the full 1160x720 front panel + live CRT into RGB24 buffer */
void front_panel_render_rgb24(const front_panel_state_t *fp, const tek11801_t *m, uint8_t *rgb24);

/* Headless PPM snapshot of the complete front panel + live CRT (works without SDL2/X11) */
int  front_panel_dump_ppm(const front_panel_state_t *fp, const tek11801_t *m, const char *path);

/* Optional interactive SDL2 front-panel window */
typedef struct front_panel_sdl front_panel_sdl_t;

front_panel_sdl_t *front_panel_sdl_create(const char *title, int scale);
bool               front_panel_sdl_poll(front_panel_sdl_t *sdl, front_panel_state_t *fp, tek11801_t *m);
void               front_panel_sdl_present(front_panel_sdl_t *sdl, front_panel_state_t *fp, const tek11801_t *m);
void               front_panel_sdl_destroy(front_panel_sdl_t *sdl);

#endif /* TEK11801_FRONT_PANEL_H */
