/**
 * @file hardcopy.c
 * @brief Hardcopy / Plotter Raster & Vector Export Engine (CS=0xE558)
 *
 * Reconstructed from CS=0xE558 (0xE5580..0xE6E1F, 17 functions):
 *   - E558:0000: hc_composite_trace_col()   — composite Bit Planes + 8 Trace Plane channels
 *   - E558:02BB: hc_walk_vector_objs()      — walk Z-order display list for vector export
 *   - E558:03F1: hc_emit_vector_cmd()       — emit vector/plotter command record
 *   - E558:071D: hc_format_text_cmd()       — format text/label primitive for plotter output
 *   - E558:09F4: hc_encode_primitive()      — encode a Screen Manager primitive into HC buffer
 *   - E558:0C51: hc_next_vector_packet()    — build next vector hardcopy packet (format == 3)
 *   - E558:0F3A: hardcopy_start()           — SM opcode 22: begin hardcopy capture session
 *   - E558:1176: hc_build_next_line()       — generate next raster scanline or vector packet
 *   - E558:147E: hardcopy_data()            — SM opcode 25: send next HC packet over IBCS
 *   - E558:15E7: hardcopy_abort()           — SM opcode 26: abort HC, free buffers, refresh
 *   - E558:1700: hc_rle_compress()          — run-length compress pixel pairs for IBCS TX
 *   - E558:176C: hc_extract_row_bits()      — extract horizontal row across 96-byte columns
 *   - E558:17A3: hc_unpack_col_bits()       — unpack 16-bit bitplane words to color bytes
 *   - E558:17D7: hc_threshold_mono()        — threshold color pixel words to monochrome bytes
 *   - E558:17FB: hc_normalize_trace_pairs() — normalize Trace Plane (min,max) pairs across 8 ch
 *   - E558:185C: hc_or_words()              — bitwise OR word array (dst[i] |= src[i])
 *   - E558:187D: hc_andnot_words()          — bitwise AND-NOT word array (dst[i] &= ~src[i])
 *
 * Embedded CS-relative error string (0xE6C58):
 *   - "Invalid hardcopy dataformat"
 */

#include "hw_regs.h"

extern void     dsy_warning(const char *mod, const uint16_t *ctx);      /* E84A:007D */
extern void     ibcs_send_msg(uint16_t dest, void *buf, uint16_t w);    /* E86D:04CD */
extern void    *alloc_split_block(void *arena, int16_t words);          /* E521:0152 */
extern void    *alloc_freemem(void *blk);                               /* E521:020C */
extern uint16_t clip_rect_test(const sm_rect_t *a, const sm_rect_t *b,
                               int16_t mode);                           /* E006:14D0 */
extern uint16_t clip_scan_refresh(void *obj, void *prim, sm_rect_t *r,
                                  int16_t mode);                        /* E006:0DC5 */
extern void     dsyuremove(int16_t buf_off, void *prim, sm_rect_t *c);  /* E966:0182 */
extern void     dsy_plane_restore(void *rect);                          /* E91D:0349 */
extern void     struct_copy_10(void *dst, const void *src);             /* F3F3:0000 */
extern void     trace_span_fill_asm(void *dst, uint16_t span_word);     /* E715:06BA */

extern void * const g_video_plane_ptrs[4];  /* EAAF:0000 */
extern void * const g_trace_plane_slots[8]; /* Trace Plane channel pointers */
extern const sm_rect_t g_graticule_rects[4];

/* Hardcopy session state in SRAM */
static uint16_t  g_hc_active_flags;      /* Bit 0: hardcopy session active */
static uint16_t  g_hc_format;            /* 0..2 = raster formats, 3 = vector */
static uint16_t  g_hc_orientation;       /* 0xFE = landscape (rows), 0xFF = portrait (cols) */
static uint16_t  g_hc_color_mode;        /* 2 or 3 = monochrome/dithered */
static int16_t   g_hc_is_mono;           /* 1 if color_mode is 2 or 3 */
static int16_t   g_hc_display_mode_copy;
static uint16_t  g_hc_line_width;        /* 0x228 (552) or 0x2C0 (704) */
static uint16_t  g_hc_out_len;
static int16_t   g_hc_cur_line;          /* Current scanline / column index */
static sm_rect_t g_hc_clip_rect;
static void     *g_hc_arena;             /* Dynamic arena for vector export */
static uint16_t *g_hc_next_pkt;          /* Pre-built next packet pointer */
static uint16_t  g_hc_line_buf[360];     /* Working scanline buffer */
static uint16_t  g_hc_tx_pkt[140];       /* IBCS TX reply packet */

/* Forward declarations */
void      hc_or_words(uint16_t *dst, const uint16_t *src, int16_t words);
void      hc_andnot_words(uint16_t *dst, const uint16_t *src, int16_t words);
void      hc_extract_row_bits(uint8_t *dst, const uint8_t *src, uint8_t src_mask,
                              uint8_t dst_bit, int16_t count);
void      hc_unpack_col_bits(uint8_t *dst, const uint16_t *src, uint8_t color_bit,
                             uint16_t pixel_count);
void      hc_threshold_mono(uint8_t *dst, const uint16_t *src, int16_t count);
void      hc_normalize_trace_pairs(uint16_t *trace_base, int16_t cols, int16_t channels);
uint16_t *hc_build_next_line(uint16_t *buf, int16_t pass);
void      hardcopy_abort(void);

/* ============================================================================
 * E558:0000 — hc_composite_trace_col (sub_E558_0000)
 * ============================================================================ */
void hc_composite_trace_col(void * const *planes, int16_t col_off_a, int16_t col_off_b,
                            int16_t trace_col, int16_t is_mono)
{
    uint16_t mask_buf[16];
    uint16_t aux_buf[16];
    uint16_t color_used[8];
    uint16_t color_planes[8][32];

    memset_w(0, mask_buf, 16);
    memset_w(0, color_used, 8);
    memset_w(0, color_planes, 256);

    for (int p = 3; p >= 0 && planes[p] != (void *)0; p--) {
        hc_or_words(mask_buf, (const uint16_t *)((const uint8_t *)planes[p] + col_off_a), 16);
        hc_or_words(aux_buf,  (const uint16_t *)((const uint8_t *)planes[p] + col_off_b), 16);
    }

    for (int ch = 7; ch >= 0; ch--) {
        const uint16_t *tp = (const uint16_t *)g_trace_plane_slots[ch] + trace_col;
        if (*tp != DSY_TRACE_IDLE_WORD) {
            uint16_t color = is_mono ? 4U : (uint16_t)((tp[1] >> 5) & 7U);
            color_used[color] = 1;
            trace_span_fill_asm(color_planes[color], *tp);
        }
    }

    for (uint16_t c = 7; c > 0; c--) {
        if (color_used[c] != 0) {
            hc_andnot_words(color_planes[c], mask_buf, 16);
            for (int p = 3; p >= 0 && planes[p] != (void *)0; p--) {
                if ((c & (1U << p)) != 0) {
                    hc_or_words((uint16_t *)((uint8_t *)planes[p] + col_off_a),
                                color_planes[c], 16);
                    hc_or_words((uint16_t *)((uint8_t *)planes[p] + col_off_b),
                                &color_planes[c][16], 16);
                }
            }
            hc_or_words(mask_buf, color_planes[c], 16);
        }
    }
}

/* ============================================================================
 * E558:02BB — hc_walk_vector_objs (sub_E558_02BB)
 * ============================================================================ */
uint16_t hc_walk_vector_objs(void *z_root)
{
    uint8_t *cur = (uint8_t *)z_root;
    while (cur != (uint8_t *)0) {
        cur = *(uint8_t **)(cur + 0x16);
        if (cur == (uint8_t *)0) {
            break;
        }
        uint8_t *prim = *(uint8_t **)(cur + 0x1E);
        while (prim != (uint8_t *)0) {
            uint16_t ptype = *(uint16_t *)(prim + 4);
            if (ptype >= 10 && ptype <= 14) {
                return ptype;
            }
            prim = *(uint8_t **)prim;
        }
    }
    return 0;
}

/* ============================================================================
 * E558:03F1 — hc_emit_vector_cmd (sub_E558_03F1)
 * ============================================================================ */
uint16_t hc_emit_vector_cmd(uint16_t *dst, const uint16_t *prim, uint16_t cmd_type)
{
    dst[0] = cmd_type;
    dst[1] = prim[1];
    dst[2] = prim[2];
    dst[3] = prim[3];
    dst[4] = prim[4];
    return 5;
}

/* ============================================================================
 * E558:071D — hc_format_text_cmd (sub_E558_071D)
 * ============================================================================ */
uint16_t hc_format_text_cmd(uint8_t *dst, const uint8_t *src, uint16_t len)
{
    if (len > 0) {
        memcpy_b(dst, src, len);
    }
    return len;
}

/* ============================================================================
 * E558:09F4 — hc_encode_primitive (sub_E558_09F4)
 * ============================================================================ */
uint16_t *hc_encode_primitive(void *arena, uint16_t *out, const uint16_t *prim,
                              uint16_t *pkt_hdr, uint16_t mode)
{
    (void)arena;
    (void)pkt_hdr;
    uint16_t ptype = prim[0];
    if (ptype == 0x0C) {
        uint16_t n = hc_format_text_cmd((uint8_t *)out, (const uint8_t *)(prim + 6), prim[5]);
        return out + ((n + 1) >> 1);
    }
    uint16_t w = hc_emit_vector_cmd(out, prim, (uint16_t)(ptype | (mode << 8)));
    return out + w;
}

/* ============================================================================
 * E558:0C51 — hc_next_vector_packet (sub_E558_0C51)
 * ============================================================================ */
uint16_t *hc_next_vector_packet(uint16_t *buf, const sm_rect_t *clip)
{
    uint16_t *cur = buf + 1;
    if (g_hc_arena == (void *)0) {
        g_hc_arena = alloc_split_block((void *)0, 64);
    }
    if (clip != (const sm_rect_t *)0) {
        uint16_t dummy_prim[6] = { 0, 0, 0, 0, 0, 0 };
        if (clip_rect_test(clip, &g_hc_clip_rect, 0) != 0) {
            cur = hc_encode_primitive(g_hc_arena, cur, dummy_prim, g_hc_tx_pkt, 3);
        }
    }
    buf[0] = (uint16_t)((cur - (buf + 1)) & 0x0FFF);
    return (cur > buf + 1) ? buf : (uint16_t *)0;
}

/* ============================================================================
 * E558:0F3A — hardcopy_start (SM opcode 22 / 0x16)
 * ============================================================================ */
void hardcopy_start(sm_msg_t *msg)
{
    if ((g_hc_active_flags & 1U) != 0) {
        hardcopy_abort();
    }
    g_hc_active_flags |= 1U;

    g_hc_format            = msg->payload[0];
    g_hc_orientation       = msg->payload[1];
    g_hc_color_mode        = msg->param2;
    g_hc_display_mode_copy = 0;
    struct_copy_10(&g_hc_clip_rect, &msg->payload[2]);
    g_hc_arena             = (void *)0;
    g_hc_is_mono           = (g_hc_color_mode == 2 || g_hc_color_mode == 3) ? 1 : 0;

    if (g_hc_format != 3) {
        hc_normalize_trace_pairs((uint16_t *)g_trace_plane_slots[0], 0x228, 8);
        if (g_hc_orientation == 0xFE) {
            int16_t off_a = (int16_t)(g_graticule_rects[0].y_min / 8);
            int16_t off_b = (g_hc_display_mode_copy == 0)
                                ? (int16_t)(off_a + 0x20)
                                : (int16_t)(g_graticule_rects[1].y_min >> 3);
            g_hc_line_width = 0x228;
            g_hc_out_len    = 0x228;
            for (uint16_t col = 0; col < 0x450; col += 2) {
                hc_composite_trace_col(g_video_plane_ptrs, off_a, off_b,
                                       (int16_t)col, g_hc_is_mono);
                off_a = (int16_t)(off_a + DSY_COL_STRIDE);
                off_b = (int16_t)(off_b + DSY_COL_STRIDE);
            }
            g_hc_cur_line = 0x2C0;
        } else {
            g_hc_line_width = 0x2C0;
            g_hc_out_len    = 0x2C0;
            g_hc_cur_line   = -1;
        }
    }

    g_hc_next_pkt = hc_build_next_line(g_hc_line_buf, 0);
}

/* ============================================================================
 * E558:1176 — hc_build_next_line (sub_E558_1176)
 * ============================================================================ */
uint16_t *hc_build_next_line(uint16_t *buf, int16_t pass)
{
    if (buf == (uint16_t *)0) {
        return (uint16_t *)0;
    }

    if (pass == 0) {
        memset_w(0, buf, (uint16_t)((g_hc_line_width + 3) / 2));
    }

    if (g_hc_format == 3) {
        return hc_next_vector_packet(buf, &g_hc_clip_rect);
    }

    if (g_hc_orientation == 0xFE) {
        uint8_t src_mask;
        if (g_hc_color_mode == 3) {
            g_hc_cur_line -= 2;
            src_mask = (uint8_t)(3U << (g_hc_cur_line & 6));
        } else {
            g_hc_cur_line -= 1;
            src_mask = (uint8_t)(1U << (g_hc_cur_line & 7));
        }
        if (g_hc_cur_line < 0) {
            return (uint16_t *)0;
        }
        int16_t byte_off = (int16_t)(g_hc_cur_line / 8);
        uint8_t color_bit = 8;
        for (int p = 3; p >= 0 && g_video_plane_ptrs[p] != (void *)0; p--) {
            color_bit >>= 1;
            hc_extract_row_bits((uint8_t *)(buf + 1),
                                (const uint8_t *)g_video_plane_ptrs[p] + byte_off,
                                src_mask, color_bit, (int16_t)g_hc_line_width);
            if (g_hc_is_mono != 0) {
                break;
            }
        }
    } else {
        g_hc_cur_line++;
        if (g_hc_cur_line >= 0x228) {
            g_hc_cur_line = -1;
            return (uint16_t *)0;
        }
        uint16_t col_off = (uint16_t)(g_hc_cur_line * DSY_COL_STRIDE);
        uint8_t color_bit = 8;
        for (int p = 3; p >= 0 && g_video_plane_ptrs[p] != (void *)0; p--) {
            color_bit >>= 1;
            hc_unpack_col_bits((uint8_t *)(buf + 1),
                               (const uint16_t *)((const uint8_t *)g_video_plane_ptrs[p] + col_off),
                               color_bit, g_hc_line_width);
            if (g_hc_is_mono != 0) {
                break;
            }
        }
    }

    if (pass == 0 && g_hc_color_mode == 3) {
        if (g_hc_orientation == 0xFF) {
            hc_build_next_line(buf, 1);
        }
        hc_threshold_mono((uint8_t *)(buf + 1), buf + 1, (int16_t)g_hc_out_len);
    }

    buf[0] = (uint16_t)((buf[0] & 0xF000U) | (g_hc_out_len & 0x0FFFU));
    return buf;
}

/* ============================================================================
 * E558:147E — hardcopy_data (SM opcode 25 / 0x19)
 * ============================================================================ */
void hardcopy_data(sm_msg_t *msg)
{
    if (g_hc_next_pkt == (uint16_t *)0) {
        hardcopy_abort();
        g_hc_tx_pkt[2] &= 0xF000U;
    } else if (g_hc_format >= 4) {
        dsy_warning("Invalid hardcopy dataformat", &g_hc_format);
    }

    g_hc_tx_pkt[0] = msg->flags;
    g_hc_tx_pkt[1] = msg->param2;
    uint16_t words = (uint16_t)((((g_hc_tx_pkt[2] & 0x0FFFU) + 1U) >> 1) + 6U);
    ibcs_send_msg(msg->param2, g_hc_tx_pkt, words);

    g_hc_next_pkt = hc_build_next_line(g_hc_line_buf, 0);
}

/* ============================================================================
 * E558:15E7 — hardcopy_abort (SM opcode 26 / 0x1A)
 * ============================================================================ */
void hardcopy_abort(void)
{
    if (g_hc_active_flags == 0) {
        return;
    }
    g_hc_active_flags &= (uint16_t)~1U;
    if (g_hc_active_flags != 0) {
        return;
    }

    dsy_plane_restore((void *)0);
    g_hc_cur_line = -1;
    g_hc_next_pkt = (uint16_t *)0;
    g_hc_arena    = alloc_freemem(g_hc_arena);
    clip_scan_refresh((void *)0, (void *)0, (sm_rect_t *)0, 1);
}

/* ============================================================================
 * E558:1700 — hc_rle_compress (sub_E558_1700)
 * ============================================================================ */
uint8_t *hc_rle_compress(uint16_t *dst_pkt, const uint16_t *src_pkt)
{
    uint16_t pairs = (uint16_t)(((src_pkt[0] & 0x0FFFU) + 1U) >> 1);
    const uint16_t *in = src_pkt + 2;
    uint8_t *out = (uint8_t *)(dst_pkt + 1);
    uint8_t cur_val = (uint8_t)(((src_pkt[1] >> 8) << 3) | (src_pkt[1] & 0xFF));

    while (pairs != 0) {
        uint16_t run = 0;
        uint8_t next_val = cur_val;
        do {
            next_val = (uint8_t)(((*in >> 8) << 3) | (*in & 0xFF));
            in++;
            run++;
            pairs--;
        } while (pairs != 0 && next_val == cur_val);

        *out++ = cur_val;
        cur_val = next_val;
        if (run < 4) {
            out[-1] |= (uint8_t)(run << 6);
        } else {
            if ((run >> 8) != 0) {
                *out++ = (uint8_t)(run >> 8);
            }
            *out++ = (uint8_t)(run & 0xFF);
        }
    }

    dst_pkt[0] = (uint16_t)(out - (uint8_t *)(dst_pkt + 1));
    return out;
}

/* ============================================================================
 * E558:176C — hc_extract_row_bits (sub_E558_176C)
 * ============================================================================ */
void hc_extract_row_bits(uint8_t *dst, const uint8_t *src, uint8_t src_mask,
                         uint8_t dst_bit, int16_t count)
{
    for (int16_t i = 0; i < count; i++) {
        if ((src[i * DSY_COL_STRIDE] & src_mask) != 0) {
            dst[i] |= dst_bit;
        } else if (i == count - 1) {
            dst[i] &= (uint8_t)~dst_bit;
        }
    }
}

/* ============================================================================
 * E558:17A3 — hc_unpack_col_bits (sub_E558_17A3)
 * ============================================================================ */
void hc_unpack_col_bits(uint8_t *dst, const uint16_t *src, uint8_t color_bit,
                        uint16_t pixel_count)
{
    while (pixel_count > 0) {
        uint16_t bits = (pixel_count < 16) ? pixel_count : 16;
        uint16_t word = *src++;
        pixel_count = (uint16_t)(pixel_count - bits);
        for (uint16_t b = 0; b < bits; b++) {
            if ((word & 1U) != 0) {
                *dst |= color_bit;
            }
            word >>= 1;
            dst++;
        }
    }
}

/* ============================================================================
 * E558:17D7 — hc_threshold_mono (sub_E558_17D7)
 * ============================================================================ */
void hc_threshold_mono(uint8_t *dst, const uint16_t *src, int16_t count)
{
    for (int16_t i = 0; i < count; i++) {
        dst[i] = (src[i] != 0) ? 1 : 0;
    }
}

/* ============================================================================
 * E558:17FB — hc_normalize_trace_pairs (sub_E558_17FB)
 * ============================================================================ */
void hc_normalize_trace_pairs(uint16_t *trace_base, int16_t cols, int16_t channels)
{
    for (int16_t ch = 0; ch < channels; ch++) {
        uint16_t *p = trace_base + (ch * 0x800);
        for (int16_t c = 0; c < cols; c++, p += 2) {
            uint16_t w0 = p[0];
            uint16_t w1 = p[1];
            if ((w0 & 0x1000U) == 0 && (w1 & 0x1000U) == 0 &&
                (w1 & 0xE000U) != 0 && (w0 & w1 & 0x0C00U) == 0) {
                if ((w1 & 0x01FFU) < (w0 & 0x01FFU)) {
                    p[0] = w1;
                    p[1] = w0;
                }
            } else {
                p[0] = DSY_TRACE_IDLE_WORD;
            }
        }
    }
}

/* ============================================================================
 * E558:185C — hc_or_words (sub_E558_185C)
 * ============================================================================ */
void hc_or_words(uint16_t *dst, const uint16_t *src, int16_t words)
{
    for (int16_t i = words - 1; i >= 0; i--) {
        dst[i] |= src[i];
    }
}

/* ============================================================================
 * E558:187D — hc_andnot_words (sub_E558_187D)
 * ============================================================================ */
void hc_andnot_words(uint16_t *dst, const uint16_t *src, int16_t words)
{
    for (int16_t i = 0; i < words; i++) {
        dst[i] &= (uint16_t)~src[i];
    }
}
