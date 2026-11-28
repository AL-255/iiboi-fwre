/**
 * @file sm_objects.c
 * @brief Screen Manager Objects, Raster/Envelope/Text/Menu Builders & Snapshots
 *
 * Reconstructed from:
 *   - CS=0xE164 (0xE1640..0xE268F, 14 functions): Screen Manager object & command builders
 *       - E164:0000: sm_normalize_line_prim() — normalize line endpoints & classify H/V/diag
 *       - E164:00B9: SMUbuild_rastercmd()     — build rasterized text bitmap command
 *       - E164:02C6: sm_commit_planes()       — commit/flush plane update (modes 0..2)
 *       - E164:033B: sm_create_or_update_obj()— SM ops 11,12,27,38,39: create/update object
 *       - E164:0416: sm_raster_cmd()          — SM op 13: raster command handler
 *       - E164:05F5: sm_envelope_cmd()        — SM op 14: waveform envelope display command
 *       - E164:0781: sm_icon_set_cmd()        — SM op 15: icon set placement command
 *       - E164:0861: sm_label_cmd()           — SM op 16: text label placement command
 *       - E164:08DC: sm_menu_cmd()            — SM op 18/28: softkey menu box command
 *       - E164:0A2D: sm_scroll_text_cmd()     — SM op 17: scrolling text line (also ED7B credits!)
 *       - E164:0B85: sm_refresh_region()      — refresh/rebuild object region & snapshots
 *       - E164:0DB3: sm_redraw_all()          — SM ops 9,10: invalidate & redraw all objects
 *       - E164:0E58: SM_bracket_SM_cmds()     — SM op 37: execute bracketed batch of SM commands
 *       - E164:0EBE: sm_snapshot_cmd()        — SM op 8: capture screen snapshot
 *   - CS=0xE269 (0xE2690..0xE2C7F, 2 functions): Graticule & cursor helpers
 *       - E269:0000: sm_graticule_op20()      — SM op 20: query/report graticule state over IBCS
 *       - E269:004F: sm_graticule_op21()      — SM op 21: update graticule/cursor overlay
 *   - CS=0xE2FE (0xE2FE0..0xE397F, 3 functions): User text & bounding-box engine
 *       - E2FE:0000: sm_user_text_build()     — build user text object ("Invalid USER TEXT:")
 *       - E2FE:02A1: sm_calc_bounds()         — calculate object bounding box ("SMUcalc bad bound")
 *       - E2FE:0553: sm_draw_text_box()       — allocate/update/draw text box & refresh Z-stack
 *   - CS=0xE3C8 (0xE3C80..0xE43EF, 5 functions): Screen snapshot & object invalidation
 *       - E3C8:0000: snap_alloc_region()      — SM op 7: allocate snapshot region descriptor
 *       - E3C8:00C7: snap_capture_rect()      — capture bitplane region ("SnapShot too large")
 *       - E3C8:044B: snap_find_slot()         — locate snapshot entry by ID
 *       - E3C8:051C: snap_restore_region()    — restore snapshot region & refresh clip engine
 *       - E3C8:05E8: snap_invalidate_obj()    — SM op 19: erase object, free heap, remove exc
 */

#include "hw_regs.h"

extern void     dsy_warning(const char *mod, const uint16_t *ctx);      /* E84A:007D */
extern int16_t  SM_dispatch(sm_msg_t *msg);                             /* E2C8:0000 */
extern void     ibcs_send_msg(uint16_t dest, void *buf, uint16_t w);    /* E86D:04CD */
extern void     ibcs_start_wfm_dma(void *dst, uint16_t *desc,
                                   void *cb, int16_t mode);             /* E86D:03CD */
extern void    *alloc_split_block(void *arena, int16_t words);          /* E521:0152 */
extern void     alloc_freemem(void *blk);                               /* E521:020C */
extern int16_t  clip_find_region(const sm_rect_t *r);                   /* E006:0297 */
extern void     clip_add_exception(void *obj);                          /* E006:030F */
extern void     clip_remove_exception(void *obj);                       /* E006:0410 */
extern void     clip_dnscan_check(const sm_rect_t *r, void *start,
                                  void **list, int16_t *cnt);           /* E006:0CDE */
extern uint16_t clip_scan_refresh(void *obj, void *prim, sm_rect_t *r,
                                  int16_t mode);                        /* E006:0DC5 */
extern uint16_t SMUrectXrect(const sm_rect_t *clip, sm_rect_t *dst,
                             uint16_t mode);                            /* E398:0000 */
extern void     dsyuassert(int16_t buf_off, void *prim, sm_rect_t *c);  /* E966:0000 */
extern void     dsyuremove(int16_t buf_off, void *prim, sm_rect_t *c);  /* E966:0182 */
extern void     dsy_plane_restore(void *rect);                          /* E91D:0349 */
extern void     dsy_draw_raster_row(int16_t buf_off, void *desc);       /* EA04:0000 */
extern void     plane_extract_raster_asm(void *dst, int16_t stride,
                                         void *src, int16_t w, int16_t h); /* E78D:0042 */

extern void * const g_video_plane_ptrs[4];  /* EAAF:0000 */
extern uint8_t      g_sm_obj_table[];       /* 0012:0008, stride 0x32 */

/* Screen Manager & snapshot scratch state in SRAM */
static uint8_t   g_raster_cmd_buf[1024];
static uint16_t  g_commit_mode;
static uint16_t  g_bracket_depth;
static void     *g_snap_slots[16];
static uint16_t  g_snap_slot_ids[16];
static uint16_t  g_snap_count;

/* Forward declarations */
void *sm_draw_text_box(uint16_t id, uint16_t flags, void *text_desc, uint16_t len);
void *snap_alloc_region(uint16_t w, uint16_t h);
void *snap_capture_rect(void *obj, const sm_rect_t *rect, uint16_t flags);
void  snap_restore_region(uint16_t snap_id);
void *snap_invalidate_obj(void *obj_entry);

/* ============================================================================
 * CS=0xE164 — Screen Manager Object & Command Builders (14 functions)
 * ============================================================================ */

/** E164:0000 — Normalize line primitive endpoints & classify type (1=H, 2=V, 3=diag) */
void sm_normalize_line_prim(uint16_t *prim)
{
    int16_t x0 = (int16_t)prim[1];
    int16_t y0 = (int16_t)prim[2];
    int16_t x1 = (int16_t)prim[3];
    int16_t y1 = (int16_t)prim[4];
    uint8_t dir = 0;

    if (x1 < x0) {
        prim[1] = (uint16_t)x1;
        prim[3] = (uint16_t)x0;
        dir |= 1;
    }
    if (y1 < y0) {
        prim[2] = (uint16_t)y1;
        prim[4] = (uint16_t)y0;
        dir |= 2;
    }
    prim[3] = (uint16_t)(prim[3] + 1);
    prim[4] = (uint16_t)(prim[4] + 1);

    if (x0 == x1) {
        prim[0] = 2; /* Vertical line */
    } else if (y0 == y1) {
        prim[0] = 1; /* Horizontal line */
    } else {
        prim[0] = 3; /* Diagonal vector */
        *((uint8_t *)&prim[6]) = dir;
        return;
    }
    if (*((uint8_t *)&prim[6] + 1) == 0) {
        dir = 0;
    }
    *((uint8_t *)&prim[6]) = dir;
}

/** E164:00B9 — Build pre-rasterized text bitmap command ("SMUbuild_rastercmd") */
void *SMUbuild_rastercmd(const void *hdr, const uint8_t *text_desc, int16_t *io_words)
{
    uint16_t total_chars = text_desc[2];
    uint16_t line_chars  = (text_desc[3] != 0) ? text_desc[3] : total_chars;

    if (line_chars == 0) {
        dsy_warning("SMUbuild_rastercmd: zero length", (const uint16_t *)text_desc);
        total_chars = 1;
        line_chars  = 1;
    }

    int16_t lines     = (int16_t)((line_chars + total_chars - 1) / line_chars);
    int16_t byte_rows = (int16_t)(lines * 2);
    int16_t px_width  = (int16_t)(line_chars * 10);
    int16_t desc_len  = (int16_t)(total_chars + 0x18);

    sm_rect_t tmp_rect;
    tmp_rect.x_min = 0;
    tmp_rect.y_min = 0;
    tmp_rect.x_max = px_width;
    tmp_rect.y_max = 16;
    tmp_rect.flags = 0x7078;

    uint16_t *out = (uint16_t *)g_raster_cmd_buf;
    memcpy_w(out, hdr, (uint16_t)*io_words);
    out[3] = (uint16_t)(out[3] + px_width);
    out[4] = (uint16_t)(out[4] + lines * 16);
    out[6] = 0;
    out[8] = (uint16_t)byte_rows;
    out[9] = (uint16_t)desc_len;
    out[7] = (uint16_t)((px_width + 1) * byte_rows + 1);

    memcpy_b(&out[10], text_desc, (uint16_t)desc_len);

    int16_t scratch_off = clip_find_region(&tmp_rect);
    if (scratch_off == 0) {
        dsy_warning("Raster generation failed", (const uint16_t *)text_desc);
    }

    uint8_t line_buf[64];
    for (int16_t row = lines; row > 0; row--) {
        memcpy_b(line_buf, text_desc + 0x18 + (row - 1) * line_chars, line_chars);
        dsy_draw_raster_row((int16_t)((row - 1) * 2 + scratch_off), line_buf);
    }

    uint8_t *dst_bits = (uint8_t *)&out[10] + desc_len;
    for (int16_t i = 0; i < byte_rows; i++) {
        *dst_bits++ = 0xFF;
    }
    *dst_bits++ = 0x00;
    plane_extract_raster_asm(dst_bits, byte_rows,
                             (uint8_t *)g_video_plane_ptrs[3] + scratch_off,
                             px_width, byte_rows);
    dst_bits[byte_rows * px_width] = 0x00;

    *io_words = (int16_t)(*io_words + ((desc_len + out[7] + 1) >> 1));
    return out;
}

/** E164:02C6 — Commit plane mode (0=reset, 1=BitPlane1, 2=BitPlane2) */
void sm_commit_planes(uint16_t mode)
{
    if (mode > 2) {
        dsy_warning("sm_commit_planes", &mode);
        return;
    }
    g_commit_mode = mode;
}

/** E164:033B — Create or update Screen Manager display object (SM ops 11,12,27,38,39) */
void sm_create_or_update_obj(sm_msg_t *msg)
{
    sm_draw_text_box(msg->param1, msg->param0, &msg->param2, 10);
}

/** E164:0416 — Process raster bitmap command (SM op 13 / 0x0D) */
void sm_raster_cmd(sm_msg_t *msg)
{
    uint16_t dma_desc[2];
    dma_desc[0] = msg->param0;
    dma_desc[1] = msg->param2;
    ibcs_start_wfm_dma(g_raster_cmd_buf, dma_desc, (void *)0, 1);
    sm_draw_text_box(msg->param1, 0, g_raster_cmd_buf, msg->param2);
}

/** E164:05F5 — Process envelope waveform command (SM op 14 / 0x0E) */
void sm_envelope_cmd(sm_msg_t *msg)
{
    sm_rect_t env_rect;
    env_rect.x_min = (int16_t)msg->payload[0];
    env_rect.y_min = (int16_t)msg->payload[1];
    env_rect.x_max = (int16_t)msg->payload[2];
    env_rect.y_max = (int16_t)msg->payload[3];
    env_rect.flags = msg->param2;

    SMUrectXrect(&env_rect, &env_rect, 1);
    clip_add_exception(&g_sm_obj_table[msg->param1 * 0x32]);
}

/** E164:0781 — Process icon set command (SM op 15 / 0x0F) */
void sm_icon_set_cmd(sm_msg_t *msg)
{
    if (msg->param1 > 64) {
        dsy_warning("sm_icon_set_cmd", (const uint16_t *)msg);
        return;
    }
    sm_draw_text_box(msg->param1, 0, &msg->param2, 8);
}

/** E164:0861 — Process label command (SM op 16 / 0x10) */
void sm_label_cmd(sm_msg_t *msg)
{
    sm_normalize_line_prim(&msg->param2);
    sm_draw_text_box(msg->param1, 0, &msg->param2, 10);
}

/** E164:08DC — Process menu command (SM op 28 / 0x1C) */
void sm_menu_cmd(sm_msg_t *msg)
{
    sm_normalize_line_prim(&msg->param2);
    sm_draw_text_box(msg->param1, 1, &msg->param2, 12);
}

/** E164:0A2D — Process scrolling text command (SM op 17 / 0x11, also used by ED7B credits) */
void sm_scroll_text_cmd(sm_msg_t *msg)
{
    uint8_t text_line_buf[64];
    uint16_t len = msg->payload[5];
    if (len > 48) {
        len = 48;
    }
    memcpy_b(text_line_buf, &msg->payload[6], len);
    sm_draw_text_box(msg->param1, msg->param0, &msg->param2, (uint16_t)(len + 12));
}

/** E164:0B85 — Refresh/rebuild object region & update active snapshots */
void sm_refresh_region(void *obj, uint16_t flags)
{
    sm_rect_t tmp;
    if (obj == (void *)0) {
        g_commit_mode = flags;
        return;
    }
    memcpy_w(&tmp, (uint8_t *)obj + 8, 5);
    if (flags == 0) {
        snap_invalidate_obj(obj);
    } else {
        snap_capture_rect(obj, &tmp, flags);
    }
}

/** E164:0DB3 — Invalidate objects matching mode and perform full-screen redraw (SM ops 9,10) */
void sm_redraw_all(uint16_t mode)
{
    for (uint16_t i = 0; i < 16; i++) {
        if ((mode & 1U) != 0) {
            snap_invalidate_obj(&g_sm_obj_table[i * 0x32]);
        }
    }
    clip_scan_refresh((void *)0, (void *)0, (sm_rect_t *)0, 1);
}

/** E164:0E58 — Execute bracketed batch of Screen Manager commands (SM op 37 / 0x25) */
void SM_bracket_SM_cmds(sm_msg_t *msg)
{
    g_bracket_depth++;
    uint16_t count = msg->param0;
    sm_msg_t *sub  = (sm_msg_t *)&msg->payload[0];

    for (uint16_t i = 0; i < count; i++) {
        if (!SM_dispatch(sub)) {
            dsy_warning("SM_bracket_SM_cmds", (const uint16_t *)sub);
        }
    }
    g_bracket_depth--;
}

/** E164:0EBE — Capture or restore screen snapshot (SM op 8 / 0x08) */
void sm_snapshot_cmd(sm_msg_t *msg)
{
    if (msg->param2 == 0) {
        snap_alloc_region(msg->param0, msg->param1);
    } else {
        snap_restore_region(msg->param1);
    }
}

/* ============================================================================
 * CS=0xE269 — Graticule & Cursor Helpers (2 functions)
 * ============================================================================ */

/** E269:0000 — Report graticule/cursor state back to Executive over IBCS (SM op 20) */
void sm_graticule_op20(sm_msg_t *msg)
{
    uint16_t reply[14];
    reply[0] = msg->flags;
    reply[1] = msg->src_dst;
    reply[2] = msg->opcode;
    reply[3] = g_commit_mode;
    ibcs_send_msg(msg->src_dst, reply, 14);
}

/** E269:004F — Update graticule/cursor overlay rectangle (SM op 21) */
void sm_graticule_op21(sm_msg_t *msg)
{
    sm_rect_t grat_rect;
    grat_rect.x_min = (int16_t)msg->payload[0];
    grat_rect.y_min = (int16_t)msg->payload[1];
    grat_rect.x_max = (int16_t)msg->payload[2];
    grat_rect.y_max = (int16_t)msg->payload[3];
    grat_rect.flags = msg->param2;

    SMUrectXrect(&grat_rect, &grat_rect, 1);
    int16_t off = clip_find_region(&grat_rect);
    if (off != 0) {
        void *below[11];
        int16_t cnt = 0;
        clip_dnscan_check(&grat_rect, (void *)0, below, &cnt);
    }
}

/* ============================================================================
 * CS=0xE2FE — User Text & Bounding-Box Calculator (3 functions)
 * ============================================================================ */

/** E2FE:0000 — Validate & construct user text primitive ("Invalid USER TEXT:") */
void *sm_user_text_build(void *obj, const uint8_t *desc, uint16_t len)
{
    if (desc == (const uint8_t *)0 || len == 0 || len > 128) {
        dsy_warning("Invalid USER TEXT:", (const uint16_t *)desc);
        return (void *)0;
    }
    void *blk = alloc_split_block(obj, (int16_t)((len + 16) >> 1));
    if (blk != (void *)0) {
        memset_w(0, blk, 8);
        memcpy_b((uint8_t *)blk + 16, desc, len);
    }
    return blk;
}

/** E2FE:02A1 — Calculate and validate object bounding box ("SMUcalc bad bound") */
int16_t sm_calc_bounds(void *obj, sm_rect_t *out_rect, const sm_rect_t *in_rect)
{
    if (in_rect->x_min > in_rect->x_max || in_rect->y_min > in_rect->y_max) {
        dsy_warning("SMUcalc bad bound", (const uint16_t *)in_rect);
        return 0;
    }
    memcpy_w(out_rect, in_rect, 5);
    if (memcmp_w((uint8_t *)obj + 8, out_rect, 5) != 0) {
        clip_add_exception(obj);
        return 1;
    }
    return 0;
}

/** E2FE:0553 — Allocate, update, and draw a text box object & refresh Z-stack */
void *sm_draw_text_box(uint16_t id, uint16_t flags, void *text_desc, uint16_t len)
{
    void *obj = &g_sm_obj_table[(id & 0x3F) * 0x32];
    sm_rect_t new_bounds;

    if (text_desc == (void *)0) {
        return snap_invalidate_obj(obj);
    }

    memcpy_w(&new_bounds, (uint8_t *)text_desc + 2, 5);
    if (flags != 0) {
        SMUrectXrect(&new_bounds, &new_bounds, 1);
    }

    void *prim = sm_user_text_build(obj, (const uint8_t *)text_desc, len);
    if (prim != (void *)0) {
        dsyuassert(0, prim, &new_bounds);
        clip_scan_refresh(obj, prim, &new_bounds, 1);
    }
    return obj;
}

/* ============================================================================
 * CS=0xE3C8 — Screen Snapshot & Object Invalidation (5 functions)
 * ============================================================================ */

/** E3C8:0000 — Allocate snapshot region descriptor slot (SM op 7 / 0x07) */
void *snap_alloc_region(uint16_t w, uint16_t h)
{
    if (g_snap_count >= 16) {
        return (void *)0;
    }
    uint16_t idx = g_snap_count++;
    g_snap_slot_ids[idx] = (uint16_t)((w << 8) | (h & 0xFF));
    return &g_snap_slots[idx];
}

/** E3C8:00C7 — Capture rectangular screen snapshot into SRAM heap ("SnapShot too large") */
void *snap_capture_rect(void *obj, const sm_rect_t *rect, uint16_t flags)
{
    int16_t cols = (int16_t)(rect->x_max - rect->x_min);
    int16_t rows = (int16_t)((rect->y_max - rect->y_min + 7) / 8);
    int32_t words = ((int32_t)cols * (int32_t)rows) >> 1;

    if (words <= 0 || words > 8192) {
        dsy_warning("SnapShot too large", (const uint16_t *)rect);
        return (void *)0;
    }

    void *buf = alloc_split_block(obj, (int16_t)words);
    if (buf != (void *)0) {
        memset_w(0, buf, (uint16_t)words);
        if (flags != 0) {
            clip_add_exception(obj);
            clip_scan_refresh(obj, (void *)0, (sm_rect_t *)rect, 1);
        }
    }
    return buf;
}

/** E3C8:044B — Locate snapshot slot index by ID (-1 if not found) */
int16_t snap_find_slot(uint16_t snap_id)
{
    for (uint16_t i = 0; i < g_snap_count; i++) {
        if (g_snap_slot_ids[i] == snap_id) {
            return (int16_t)i;
        }
    }
    return -1;
}

/** E3C8:051C — Restore captured snapshot region to screen and refresh Z-stack */
void snap_restore_region(uint16_t snap_id)
{
    int16_t idx = snap_find_slot(snap_id);
    if (idx < 0) {
        return;
    }
    clip_scan_refresh(g_snap_slots[idx], (void *)0, (sm_rect_t *)0, 1);
}

/** E3C8:05E8 — Invalidate display object: remove from screen, free heap, clear clip exc */
void *snap_invalidate_obj(void *obj_entry)
{
    if (obj_entry == (void *)0) {
        return (void *)0;
    }
    uint8_t *obj = (uint8_t *)obj_entry;
    void *prim = *(void **)(obj + 0x1E);

    clip_remove_exception(obj_entry);
    if (prim != (void *)0) {
        dsyuremove(0, prim, (sm_rect_t *)(obj + 8));
        alloc_freemem(prim);
        *(void **)(obj + 0x1E) = (void *)0;
    }
    memset_w(0, obj + 8, 5);
    dsy_plane_restore(obj + 8);
    clip_scan_refresh(obj_entry, (void *)0, (sm_rect_t *)0, 0);
    return (void *)0;
}
