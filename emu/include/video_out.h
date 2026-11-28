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

#define VIDEO_WIDTH   DSY_FB_COLS   /* 560 */
#define VIDEO_HEIGHT  DSY_FB_ROWS   /* 704 */

/* Render DSY Bit Plane 1, Bit Plane 2, Trace Plane + Color Map LUT into RGB24 buffer
 * (size VIDEO_WIDTH * VIDEO_HEIGHT * 3 bytes). Returns number of non-background pixels. */
uint32_t video_render_rgb24(const board_dsy_t *dsy, uint8_t *rgb24);

/* Write current DSY framebuffer to a binary P6 PPM image file. Returns 0 on success. */
int video_dump_ppm(const board_dsy_t *dsy, const char *path);

/* Optional interactive SDL2 display handle */
typedef struct video_sdl video_sdl_t;

video_sdl_t *video_sdl_create(const char *title, int scale);
void         video_sdl_present(video_sdl_t *sdl, const board_dsy_t *dsy);
bool         video_sdl_poll_quit(video_sdl_t *sdl);
void         video_sdl_destroy(video_sdl_t *sdl);

#endif /* TEK11801_VIDEO_OUT_H */
