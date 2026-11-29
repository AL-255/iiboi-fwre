#ifndef TEK11801_VIDEO_OUT_H
#define TEK11801_VIDEO_OUT_H

#include <stdint.h>
#include <stdbool.h>
#include "board_dsy.h"

/* ============================================================================
 * Display Subsystem Framebuffer Renderer (PPM Dump + Optional SDL2 Window)
 *
 * Tektronix 11801 uses a vertical-scan CRT:
 *   560 vertical scan columns (horizontal X = 0..559)
 *   704 pixels per column     (vertical   Y = 0..703)
 * Each bit plane has stride 0x60 (96 bytes = 768 bits) per column.
 * ============================================================================ */

#define VIDEO_WIDTH   DSY_FB_COLS   /* 560 native horizontal scan columns */
#define VIDEO_HEIGHT  DSY_FB_ROWS   /* 704 native vertical dots per column */

/* Exact 1:1 integer-scaled Tektronix 11801 portrait CRT viewport (560x704 native,
 * zero fractional resampling so every bitmap glyph stroke and graticule dot is 1:1). */
#define VIDEO_CRT_W   VIDEO_WIDTH   /* 560 */
#define VIDEO_CRT_H   VIDEO_HEIGHT  /* 704 */

/* Render DSY Bit Plane 1, Bit Plane 2, Trace Plane + Color Map LUT + CRT Intensity
 * into native 560x704 upright RGB24 buffer. Returns number of non-background pixels. */
uint32_t video_render_rgb24(const board_dsy_t *dsy, uint8_t *rgb24);

/* Render DSY CRT into an aspect-correct RGB24 viewport (e.g. 448x564 portrait) with upright
 * left-to-right orientation, Color Map LUT, CRT Intensity DAC, user brightness (0..255),
 * and subtle Tektronix CRT phosphor/graticule aesthetics. Returns active pixel count. */
uint32_t video_render_crt_landscape(const board_dsy_t *dsy, uint8_t *rgb24,
                                    int dst_w, int dst_h,
                                    uint8_t user_brightness, bool show_graticule);

/* Write current DSY framebuffer to a binary P6 PPM image file. Returns 0 on success. */
int video_dump_ppm(const board_dsy_t *dsy, const char *path);

/* Optional interactive SDL2 display handle */
typedef struct video_sdl video_sdl_t;

video_sdl_t *video_sdl_create(const char *title, int scale);
void         video_sdl_present(video_sdl_t *sdl, const board_dsy_t *dsy);
bool         video_sdl_poll_quit(video_sdl_t *sdl);
void         video_sdl_destroy(video_sdl_t *sdl);

#endif /* TEK11801_VIDEO_OUT_H */
