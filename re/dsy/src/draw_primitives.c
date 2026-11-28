/**
 * @file draw_primitives.c
 * @brief Low-Level Display Drawing Primitives (CS=0xE966..0xEA8C)
 *
 * Reconstructed from:
 *   - CS=0xE966 (0xE9660..0xE996F, 3 functions):
 *       - E966:0000: dsyuassert()           — assert/draw Screen Manager primitive (types 1..14)
 *       - E966:0182: dsyuremove()           — remove/erase Screen Manager primitive (types 1..14)
 *       - E966:028E: dsy_prim_clip_dispatch() — clip-test primitive & dispatch assert/remove
 *   - CS=0xE997 (0xE9970..0xE9BEF, 1 function):
 *       - E997:0000: dsy_draw_box_frame()   — draw bordered/shaded rectangle box
 *   - CS=0xE9BF (0xE9BF0..0xE9DEF, 1 function):
 *       - E9BF:0000: dsy_draw_raster_bitmap() — blit pre-rasterized bitmap primitive
 *   - CS=0xE9DF (0xE9DF0..0xEA03F, 1 function):
 *       - E9DF:0000: dsyuline()             — draw clipped horizontal/vertical/diagonal line
 *   - CS=0xEA04 (0xEA040..0xEA32F, 1 function):
 *       - EA04:0000: dsy_draw_text_row()    — render clipped ASCII text row using EAAF font
 *   - CS=0xEA33 (0xEA330..0xEA60F, 1 function):
 *       - EA33:0000: dsy_draw_glyph_run()   — render clipped glyph/symbol run
 *   - CS=0xEA61 (0xEA610..0xEA8BF, 1 function):
 *       - EA61:0000: dsy_draw_icon_bitmap() — render clipped icon bitmap from EAAF icon table
 *   - CS=0xEA8C (0xEA8C0..0xEAAEF, 2 functions):
 *       - EA8C:0000: dsy_fill_rect_planes() — solid/pattern rectangle fill across bit planes
 *       - EA8C:01B3: dsy_fill_rect_clipped()— clip rectangle via SMUrectXrect & fill
 */

#include "hw_regs.h"

extern void     dsy_warning(const char *mod, const uint16_t *ctx);      /* E84A:007D */
extern uint16_t SMUrectXrect(const sm_rect_t *clip, sm_rect_t *dst,
                             uint16_t mode);                            /* E398:0000 */
extern uint16_t clip_rect_test(const sm_rect_t *a, const sm_rect_t *b,
                               int16_t mode);                           /* E006:14D0 */
extern int16_t  clip_find_region(const sm_rect_t *r);                   /* E006:0297 */
extern void     clip_validate_copy(int16_t buf_off, const sm_rect_t *r,
                                   int16_t dir);                        /* E006:05AE */
extern void     yt_draw_segment(int16_t buf_off, void *slot,
                                sm_rect_t *clip);                       /* E43F:06B1 */
extern void     yt_erase_segment(int16_t buf_off, void *slot,
                                 sm_rect_t *clip);                      /* E43F:0B2E */
extern void     struct_copy_10(void *dst, const void *src);             /* F3F3:0000 */

/* Low-level 80186 assembly blitters (see disasm/asm_blitters.asm) */
extern void     asm_blit_vector(void *dst, const void *pts, uint16_t pat, uint16_t n);  /* E715:000E */
extern void     asm_blit_hline(void *dst, int16_t len, uint16_t pat);                   /* E715:060F */
extern void     asm_blit_vline(void *dst, int16_t len, uint16_t pat);                   /* E715:06BA */
extern void     asm_plane_blit_copy(void *dst, const void *src, int16_t w, int16_t h);  /* E78D:0042 */
extern void     asm_plane_blit_or(void *dst, const void *src, int16_t w, int16_t h);    /* E78D:008A */
extern void     asm_plane_blit_andnot(void *dst, const void *src, int16_t w, int16_t h);/* E78D:00E7 */
extern void     asm_glyph_blit_or(void *dst, const void *glyph, int16_t w, int16_t h);  /* E78D:012F */
extern void     asm_glyph_blit_clear(void *dst, const void *glyph, int16_t w, int16_t h);/* E78D:01A2 */
extern void     asm_rect_fill(void *dst, int16_t cols, int16_t rows, uint16_t pat);     /* E7BC:0000 */
extern void     asm_font_blit_row(void *dst, const char *str, int16_t len, uint8_t attr);/* E7C8:000C */
extern void     asm_icon_blit(void *dst, const void *icon, int16_t w, int16_t h,
                              uint16_t pat);                                             /* E806:0000 */

extern void * const g_video_plane_ptrs[4];  /* EAAF:0000 */

/* Generic primitive descriptor passed to dsyuassert / dsyuremove */
typedef struct {
    uint16_t  type;        /* +0x00: Primitive type (1..14) */
    sm_rect_t bounds;      /* +0x02..+0x0B: Bounding box & plane mask */
    uint16_t  params[8];   /* +0x0C+: Type-specific payload */
} dsy_prim_t;

/* Forward declarations */
void    dsy_draw_box_frame(int16_t buf_off, const dsy_prim_t *prim, const sm_rect_t *clip, int16_t erase);
void    dsy_draw_raster_bitmap(int16_t buf_off, const dsy_prim_t *prim, const sm_rect_t *clip);
int16_t dsyuline(int16_t buf_off, const dsy_prim_t *prim, const sm_rect_t *clip);
void    dsy_draw_text_row(int16_t buf_off, const dsy_prim_t *prim, const sm_rect_t *clip);
void    dsy_draw_glyph_run(int16_t buf_off, const dsy_prim_t *prim, const sm_rect_t *clip);
void    dsy_draw_icon_bitmap(int16_t buf_off, const dsy_prim_t *prim, const sm_rect_t *clip);
void    dsy_fill_rect_planes(int16_t buf_off, const sm_rect_t *rect, uint8_t plane_attr);
void    dsy_fill_rect_clipped(int16_t buf_off, const dsy_prim_t *prim, const sm_rect_t *clip);

/* ============================================================================
 * CS=0xE966 — Primitive Assert/Remove Dispatchers (3 functions)
 * ============================================================================ */

/** E966:0000 — Assert (draw) a Screen Manager primitive onto Bit Planes 1 & 2 */
void dsyuassert(int16_t buf_off, void *prim_ptr, sm_rect_t *clip)
{
    const dsy_prim_t *prim = (const dsy_prim_t *)prim_ptr;

    switch (prim->type) {
    case 1:  /* Horizontal line */
    case 2:  /* Vertical line */
    case 3:  /* Diagonal vector */
        dsyuline(buf_off, prim, clip);
        break;
    case 4:  /* Solid/filled rectangle */
        dsy_fill_rect_clipped(buf_off, prim, clip);
        break;
    case 5:  /* YT waveform erase segment */
    case 7:
        yt_erase_segment(buf_off, (void *)prim, clip);
        break;
    case 6:  /* YT waveform draw segment */
    case 8:
        yt_draw_segment(buf_off, (void *)prim, clip);
        break;
    case 9:  /* Background box / frame */
    case 10:
        dsy_draw_box_frame(buf_off, prim, clip, 0);
        break;
    case 11: /* Pre-rasterized bitmap */
        dsy_draw_raster_bitmap(buf_off, prim, clip);
        break;
    case 12: /* Glyph / symbol run */
        dsy_draw_glyph_run(buf_off, prim, clip);
        break;
    case 13: /* Icon bitmap */
        dsy_draw_icon_bitmap(buf_off, prim, clip);
        break;
    case 14: /* ASCII text row */
        dsy_draw_text_row(buf_off, prim, clip);
        break;
    default:
        dsy_warning("dsyuassert", &prim->type);
        break;
    }
}

/** E966:0182 — Remove (erase) a Screen Manager primitive from Bit Planes 1 & 2 */
void dsyuremove(int16_t buf_off, void *prim_ptr, sm_rect_t *clip)
{
    const dsy_prim_t *prim = (const dsy_prim_t *)prim_ptr;

    switch (prim->type) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
        dsy_fill_rect_clipped(buf_off, prim, clip);
        break;
    case 5:
    case 6:
    case 7:
    case 8:
        yt_erase_segment(buf_off, (void *)prim, clip);
        break;
    default:
        dsy_warning("dsyuremove", &prim->type);
        break;
    }
}

/** E966:028E — Clip-test primitive bounds against clip rect and invoke assert/remove */
void dsy_prim_clip_dispatch(int16_t buf_off, dsy_prim_t *prim, sm_rect_t *clip, int16_t mode)
{
    if (clip != (sm_rect_t *)0) {
        uint16_t hit = clip_rect_test(clip, &prim->bounds, 0);
        if (hit == 0) {
            return;
        }
        if (hit == 0x110F) {
            clip = (sm_rect_t *)0;
        }
    }
    if (mode == 1) {
        dsyuassert(buf_off, prim, clip);
    } else {
        dsyuremove(buf_off, prim, clip);
    }
}

/* ============================================================================
 * CS=0xE997 — Box Frame Renderer (1 function)
 * ============================================================================ */

/** E997:0000 — Draw bordered/filled box frame across selected bit planes */
void dsy_draw_box_frame(int16_t buf_off, const dsy_prim_t *prim,
                        const sm_rect_t *clip, int16_t erase)
{
    sm_rect_t r;
    memcpy_w(&r, &prim->bounds, 5);
    if (clip != (const sm_rect_t *)0) {
        SMUrectXrect(clip, &r, 1);
    }

    int16_t base_off = (int16_t)(buf_off + r.x_min * DSY_COL_STRIDE + (r.y_min / 8));
    int16_t w = (int16_t)(r.x_max - r.x_min);
    int16_t h = (int16_t)((r.y_max - r.y_min) / 8);

    for (int plane = 3; plane >= 0 && g_video_plane_ptrs[plane] != (void *)0; plane--) {
        uint8_t *dst = (uint8_t *)g_video_plane_ptrs[plane] + base_off;
        if (erase) {
            asm_plane_blit_andnot(dst, prim->params, w, h);
        } else {
            asm_plane_blit_or(dst, prim->params, w, h);
        }
    }
}

/* ============================================================================
 * CS=0xE9BF — Pre-Rasterized Bitmap Renderer (1 function)
 * ============================================================================ */

/** E9BF:0000 — Blit clipped pre-rasterized bitmap onto Bit Planes 1 & 2 */
void dsy_draw_raster_bitmap(int16_t buf_off, const dsy_prim_t *prim, const sm_rect_t *clip)
{
    sm_rect_t r;
    struct_copy_10(&r, &prim->bounds);
    if (clip != (const sm_rect_t *)0) {
        SMUrectXrect(clip, &r, 1);
    }

    int16_t base_off = (int16_t)(buf_off + r.x_min * DSY_COL_STRIDE + (r.y_min / 8));
    int16_t w = (int16_t)(r.x_max - r.x_min);
    int16_t h = (int16_t)((r.y_max - r.y_min) / 8);

    for (int plane = 3; plane >= 0 && g_video_plane_ptrs[plane] != (void *)0; plane--) {
        uint8_t *dst = (uint8_t *)g_video_plane_ptrs[plane] + base_off;
        if (((r.flags >> (plane + 4)) & 1U) == 0) {
            if (((r.flags >> plane) & 1U) != 0) {
                asm_glyph_blit_or(dst, prim->params, w, h);
            } else {
                asm_glyph_blit_clear(dst, prim->params, w, h);
            }
        }
    }
}

/* ============================================================================
 * CS=0xE9DF — Clipped Line Renderer: dsyuline (1 function)
 * ============================================================================ */

/** E9DF:0000 — Render clipped horizontal, vertical, or Bresenham diagonal line */
int16_t dsyuline(int16_t buf_off, const dsy_prim_t *prim, const sm_rect_t *clip)
{
    sm_rect_t r;
    memcpy_w(&r, &prim->bounds, 5);
    if (clip != (const sm_rect_t *)0) {
        SMUrectXrect(clip, &r, 1);
    }

    int16_t base_off = (int16_t)(buf_off + r.x_min * DSY_COL_STRIDE + (r.y_min / 8));
    int16_t dx = (int16_t)(r.x_max - r.x_min);
    int16_t dy = (int16_t)(r.y_max - r.y_min);

    for (int plane = 3; plane >= 0 && g_video_plane_ptrs[plane] != (void *)0; plane--) {
        uint8_t *dst = (uint8_t *)g_video_plane_ptrs[plane] + base_off;
        uint16_t pat = ((r.flags >> plane) & 1U) ? 0xFFFFU : 0x0000U;
        if (prim->type == 1) {
            asm_blit_hline(dst, dx, pat);
        } else if (prim->type == 2) {
            asm_blit_vline(dst, dy, pat);
        } else if (prim->type == 3) {
            asm_blit_vector(dst, &r, pat, 1);
        } else {
            dsy_warning("dsyuline", &prim->type);
            return 0;
        }
    }
    return 1;
}

/* ============================================================================
 * CS=0xEA04 — ASCII Text Row Renderer (1 function)
 * ============================================================================ */

/** EA04:0000 — Render clipped ASCII text row using EAAF:0E40 10x16 bitmap font */
void dsy_draw_text_row(int16_t buf_off, const dsy_prim_t *prim, const sm_rect_t *clip)
{
    sm_rect_t r;
    memcpy_w(&r, &prim->bounds, 5);
    if (clip != (const sm_rect_t *)0) {
        SMUrectXrect(clip, &r, 1);
    }

    int16_t scratch = clip_find_region(&r);
    if (scratch != 0) {
        clip_validate_copy(scratch, &r, 1);
    }

    int16_t base_off = (int16_t)(buf_off + scratch + r.x_min * DSY_COL_STRIDE + (r.y_min / 8));
    const char *str  = (const char *)&prim->params[1];
    int16_t len      = (int16_t)prim->params[0];

    for (int plane = 3; plane >= 0 && g_video_plane_ptrs[plane] != (void *)0; plane--) {
        uint8_t *dst = (uint8_t *)g_video_plane_ptrs[plane] + base_off;
        asm_font_blit_row(dst, str, len, (uint8_t)(r.flags & 0xFF));
    }

    if (scratch != 0) {
        clip_validate_copy(scratch, &r, 2);
    }
}

/* ============================================================================
 * CS=0xEA33 — Glyph / Character Run Renderer (1 function)
 * ============================================================================ */

/** EA33:0000 — Render clipped glyph run onto Bit Planes 1 & 2 */
void dsy_draw_glyph_run(int16_t buf_off, const dsy_prim_t *prim, const sm_rect_t *clip)
{
    sm_rect_t r;
    uint8_t local_glyphs[64];

    memcpy_w(&r, &prim->bounds, 5);
    if (clip != (const sm_rect_t *)0) {
        SMUrectXrect(clip, &r, 1);
    }
    memcpy_b(local_glyphs, prim->params, 32);

    int16_t base_off = (int16_t)(buf_off + r.x_min * DSY_COL_STRIDE + (r.y_min / 8));
    int16_t w = (int16_t)(r.x_max - r.x_min);
    int16_t h = (int16_t)((r.y_max - r.y_min) / 8);

    for (int plane = 3; plane >= 0 && g_video_plane_ptrs[plane] != (void *)0; plane--) {
        uint8_t *dst = (uint8_t *)g_video_plane_ptrs[plane] + base_off;
        if (((r.flags >> plane) & 1U) != 0) {
            asm_glyph_blit_or(dst, local_glyphs, w, h);
        } else {
            asm_glyph_blit_clear(dst, local_glyphs, w, h);
        }
    }
}

/* ============================================================================
 * CS=0xEA61 — Icon Bitmap Renderer (1 function)
 * ============================================================================ */

/** EA61:0000 — Render clipped icon bitmap from EAAF icon table onto Bit Planes */
void dsy_draw_icon_bitmap(int16_t buf_off, const dsy_prim_t *prim, const sm_rect_t *clip)
{
    sm_rect_t r;
    uint8_t icon_buf[64];

    memcpy_w(&r, &prim->bounds, 5);
    if (clip != (const sm_rect_t *)0) {
        SMUrectXrect(clip, &r, 1);
    }
    memcpy_b(icon_buf, prim->params, 32);

    int16_t base_off = (int16_t)(buf_off + r.x_min * DSY_COL_STRIDE + (r.y_min / 8));
    int16_t w = (int16_t)(r.x_max - r.x_min);
    int16_t h = (int16_t)((r.y_max - r.y_min) / 8);

    for (int plane = 3; plane >= 0 && g_video_plane_ptrs[plane] != (void *)0; plane--) {
        uint8_t *dst = (uint8_t *)g_video_plane_ptrs[plane] + base_off;
        uint16_t pat = ((r.flags >> plane) & 1U) ? 0xFFFFU : 0x0000U;
        asm_icon_blit(dst, icon_buf, w, h, pat);
    }
}

/* ============================================================================
 * CS=0xEA8C — Rectangle Fill Primitives (2 functions)
 * ============================================================================ */

/** EA8C:0000 — Fill rectangle across bit planes according to plane_attr mask */
void dsy_fill_rect_planes(int16_t buf_off, const sm_rect_t *rect, uint8_t plane_attr)
{
    int16_t base_off = (int16_t)(buf_off + rect->x_min * DSY_COL_STRIDE + (rect->y_min / 8));
    int16_t cols     = (int16_t)(rect->x_max - rect->x_min);
    int16_t rows     = (int16_t)((rect->y_max - rect->y_min) / 8);

    for (int plane = 3; plane >= 0 && g_video_plane_ptrs[plane] != (void *)0; plane--) {
        uint16_t sel = (uint16_t)((0x11U << plane) & plane_attr);
        if (sel < 0x10) {
            uint16_t pat = (sel == 0) ? 0x0000U : 0xFFFFU;
            asm_rect_fill((uint8_t *)g_video_plane_ptrs[plane] + base_off, cols, rows, pat);
        }
    }
}

/** EA8C:01B3 — Clip rectangle via SMUrectXrect and fill across bit planes */
void dsy_fill_rect_clipped(int16_t buf_off, const dsy_prim_t *prim, const sm_rect_t *clip)
{
    sm_rect_t r;
    memcpy_w(&r, &prim->bounds, 5);
    if (clip != (const sm_rect_t *)0) {
        SMUrectXrect(clip, &r, 1);
    }
    dsy_fill_rect_planes(buf_off, &r, (uint8_t)(r.flags & 0xFF));
}
