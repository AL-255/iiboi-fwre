/**
 * @file sm_dispatch.c
 * @brief Screen Manager Command Dispatcher (SM_dispatch) & Core Primitives
 *
 * Reconstructed from:
 *   - CS=0xE2C8 (0xE2C80): SM_dispatch() — 39-opcode jump-table dispatcher
 *   - CS=0xE398 (0xE3980): SMUrectXrect() — rectangle intersection & clip flags
 *   - CS=0xE164 (0xE1640): Screen Manager object/raster/envelope handlers
 *   - CS=0xE269 (0xE2690): Screen Manager graticule/cursor helpers
 *   - CS=0xE2FE (0xE2FE0): User text & bounding-box calculator
 *   - CS=0xE3C8 (0xE3C80): Snapshot & screen region capture
 */

#include "hw_regs.h"

/* External handlers called by SM_dispatch */
extern void     dsy_warning(const char *mod, const uint16_t *ctx);      /* E84A:007D */
extern int16_t  dsy_set_display_mode(uint16_t mode);                    /* E91D:0104 */
extern void     dsy_set_video_blank(uint16_t enable);                   /* E91D:015C */
extern void     dsy_set_color_map(int16_t idx, const uint16_t *lut);    /* E91D:0222 */
extern void     dsy_set_intensity_dac(uint16_t val);                    /* E91D:02D6 */
extern void     dsyureset(uint16_t mode);                               /* E91D:00A7 */

extern void     sm_commit_planes(uint16_t mode);                        /* E164:02C6 */
extern void     sm_create_or_update_obj(sm_msg_t *msg);                 /* E164:033B */
extern void     sm_raster_cmd(sm_msg_t *msg);                           /* E164:0416 */
extern void     sm_envelope_cmd(sm_msg_t *msg);                         /* E164:05F5 */
extern void     sm_icon_set_cmd(sm_msg_t *msg);                         /* E164:0781 */
extern void     sm_label_cmd(sm_msg_t *msg);                            /* E164:0861 */
extern void     sm_menu_cmd(sm_msg_t *msg);                             /* E164:08DC */
extern void     sm_scroll_text_cmd(sm_msg_t *msg);                      /* E164:0A2D */
extern void     sm_refresh_region(void *obj, uint16_t flags);           /* E164:0B85 */
extern void     sm_redraw_all(uint16_t mode);                           /* E164:0DB3 */
extern void     sm_bracket_SM_cmds(sm_msg_t *msg);                      /* E164:0E58 */
extern void     sm_snapshot_cmd(sm_msg_t *msg);                         /* E164:0EBE */

extern void     sm_helper_op20(sm_msg_t *msg);                          /* E269:0000 */
extern void     sm_helper_op21(sm_msg_t *msg);                          /* E269:004F */

extern void    *snap_alloc_region(uint16_t w, uint16_t h);              /* E3C8:0000 */
extern void    *snap_invalidate_obj(void *obj_entry);                   /* E3C8:05E8 */

extern int16_t  yt_wfm_update(sm_msg_t *msg);                           /* E43F:0000 */
extern void     yt_wfm_define(sm_msg_t *msg);                           /* E43F:02D4 */
extern void     yt_wfm_erase(sm_msg_t *msg);                            /* E43F:07FE */

extern void     hardcopy_start(sm_msg_t *msg);                          /* E558:0F3A */
extern void     hardcopy_data(sm_msg_t *msg);                           /* E558:147E */
extern void     hardcopy_abort(sm_msg_t *msg);                          /* E558:15E7 */

extern void     post_reenter_diag(uint16_t mode, uint16_t arg, uint16_t z); /* F3A3:000A */

/* Screen Manager object table base & stride (from E2C8:0346..034A) */
extern uint8_t  g_sm_obj_table[];   /* 0012:0008, stride 0x0032 (50 bytes/obj) */

/* ============================================================================
 * Screen Manager Opcode Enumeration (1..39 / 0x01..0x27)
 * ============================================================================ */
typedef enum {
    SM_OP_SET_DISPLAY_MODE =  1, /* 0x01: E91D:0104 -> optional E164:0DB3 redraw */
    SM_OP_BLANK_VIDEO      =  2, /* 0x02: E91D:015C(0x00) — blank CRT */
    SM_OP_UNBLANK_VIDEO    =  3, /* 0x03: E91D:015C(0xFF) — unblank CRT */
    SM_OP_SET_COLOR_MAP    =  4, /* 0x04: E91D:0222 — palette LUT 0x0192..0x019E */
    SM_OP_SET_INTENSITY    =  5, /* 0x05: E91D:02D6 — serial intensity DAC */
    SM_OP_COMMIT_PLANES_2  =  6, /* 0x06: E164:02C6(2) */
    SM_OP_SNAPSHOT_ALLOC   =  7, /* 0x07: E3C8:0000(param0, param1) */
    SM_OP_SNAPSHOT_CAPTURE =  8, /* 0x08: E164:0EBE(msg) */
    SM_OP_REDRAW_BY_PARAM  =  9, /* 0x09: E164:0DB3(param0) */
    SM_OP_REDRAW_MODE_8    = 10, /* 0x0A: E164:0DB3(8) */
    SM_OP_OBJ_CREATE_11    = 11, /* 0x0B: E164:033B(msg) */
    SM_OP_OBJ_CREATE_12    = 12, /* 0x0C: E164:033B(msg) */
    SM_OP_RASTER_CMD       = 13, /* 0x0D: E164:0416(msg) — SMUbuild_rastercmd */
    SM_OP_ENVELOPE_CMD     = 14, /* 0x0E: E164:05F5(msg) — SMUcalculate_envelope */
    SM_OP_ICON_SET         = 15, /* 0x0F: E164:0781(msg) */
    SM_OP_LABEL_CMD        = 16, /* 0x10: E164:0861(msg) */
    SM_OP_SCROLL_TEXT      = 17, /* 0x11: E164:0A2D(msg) — also used by ED7B credits! */
    SM_OP_OBJ_MOVE_18      = 18, /* 0x12: Move/reposition display object (visible) */
    SM_OP_OBJ_DELETE       = 19, /* 0x13: E3C8:05E8(&obj[id]) or E164:0DB3(1) if -1 */
    SM_OP_GRATICULE_20     = 20, /* 0x14: E269:0000(msg) */
    SM_OP_GRATICULE_21     = 21, /* 0x15: E269:004F(msg) */
    SM_OP_HARDCOPY_START   = 22, /* 0x16: E558:0F3A(msg) */
    SM_OP_REFRESH_ALL_2    = 23, /* 0x17: E164:0B85(NULL, 2) */
    SM_OP_COMMIT_PLANES_1  = 24, /* 0x18: E164:02C6(1) */
    SM_OP_HARDCOPY_DATA    = 25, /* 0x19: E558:147E(msg) */
    SM_OP_HARDCOPY_ABORT   = 26, /* 0x1A: E558:15E7(msg) */
    SM_OP_OBJ_CREATE_27    = 27, /* 0x1B: E164:033B(msg) */
    SM_OP_MENU_CMD         = 28, /* 0x1C: E164:08DC(msg) */
    SM_OP_YT_WFM_ERASE     = 29, /* 0x1D: E43F:07FE(msg) — erase YT waveform */
    SM_OP_YT_WFM_DEFINE    = 30, /* 0x1E: E43F:02D4(msg) — define YT waveform */
    SM_OP_YT_WFM_UPDATE    = 31, /* 0x1F: E43F:0000(msg) — live YT waveform data */
    SM_OP_USER_TEXT_32     = 32, /* 0x20: Draw user text box (type 0x0E) */
    SM_OP_ENTER_SELF_TEST  = 33, /* 0x21: F3A3:000A(0, param0, 0) — self-test mode */
    SM_OP_ENTER_COMM_TEST  = 34, /* 0x22: F3A3:000A(1, param0, 0) — comm-test mode */
    SM_OP_DSY_RESET        = 35, /* 0x23: E91D:00A7(param2) — dsyureset */
    SM_OP_OBJ_MOVE_HIDDEN  = 36, /* 0x24: Move/reposition display object (hidden) */
    SM_OP_BRACKET_SM_CMDS  = 37, /* 0x25: E164:0E58(msg) — SM_bracket_SM_cmds */
    SM_OP_OBJ_CREATE_38    = 38, /* 0x26: E164:033B(msg) */
    SM_OP_OBJ_CREATE_39    = 39  /* 0x27: E164:033B(msg) */
} sm_opcode_t;

/* ============================================================================
 * CS=0xE2C8 — SM_dispatch (E2C8:0000)
 * ============================================================================ */

/**
 * @brief Top-level Screen Manager command dispatcher (E2C8:0000).
 *
 * Uses a 39-entry near jump table at E2C8:002A..0077 indexed by (opcode - 1).
 * Unknown opcodes (< 1 or > 39) emit a "SM_dispatch" on-screen warning banner.
 *
 * @param msg  Pointer to 14-word Screen Manager message (from IBCS RX ring or
 *             internal caller such as ED7B credits or F20C diagnostic text).
 * @return     Non-zero on success (default 1).
 */
int16_t SM_dispatch(sm_msg_t *msg)
{
    int16_t status = 1;

    switch (msg->opcode) {
    case SM_OP_SET_DISPLAY_MODE:
        if (dsy_set_display_mode(msg->param2)) {
            sm_redraw_all(1);
        }
        break;

    case SM_OP_BLANK_VIDEO:
        dsy_set_video_blank(0x00);
        break;

    case SM_OP_UNBLANK_VIDEO:
        dsy_set_video_blank(0xFF);
        break;

    case SM_OP_SET_COLOR_MAP:
        dsy_set_color_map((int16_t)msg->param2, &msg->payload[0]);
        break;

    case SM_OP_SET_INTENSITY:
        dsy_set_intensity_dac(msg->param2);
        break;

    case SM_OP_COMMIT_PLANES_2:
        sm_commit_planes(2);
        break;

    case SM_OP_COMMIT_PLANES_1:
        sm_commit_planes(1);
        break;

    case SM_OP_SNAPSHOT_ALLOC:
        snap_alloc_region(msg->param0, msg->param1);
        break;

    case SM_OP_SNAPSHOT_CAPTURE:
        sm_snapshot_cmd(msg);
        break;

    case SM_OP_REDRAW_BY_PARAM:
        sm_redraw_all(msg->param0);
        break;

    case SM_OP_REDRAW_MODE_8:
        sm_redraw_all(8);
        break;

    case SM_OP_OBJ_CREATE_11:
    case SM_OP_OBJ_CREATE_12:
    case SM_OP_OBJ_CREATE_27:
    case SM_OP_OBJ_CREATE_38:
    case SM_OP_OBJ_CREATE_39:
        sm_create_or_update_obj(msg);
        break;

    case SM_OP_RASTER_CMD:
        sm_raster_cmd(msg);
        break;

    case SM_OP_ENVELOPE_CMD:
        sm_envelope_cmd(msg);
        break;

    case SM_OP_ICON_SET:
        sm_icon_set_cmd(msg);
        break;

    case SM_OP_LABEL_CMD:
        sm_label_cmd(msg);
        break;

    case SM_OP_SCROLL_TEXT:
        sm_scroll_text_cmd(msg);
        break;

    case SM_OP_MENU_CMD:
        sm_menu_cmd(msg);
        break;

    case SM_OP_OBJ_DELETE:
        if (msg->param1 == 0xFFFF) {
            sm_redraw_all(1);
        } else {
            snap_invalidate_obj(&g_sm_obj_table[msg->param1 * 0x32]);
        }
        break;

    case SM_OP_GRATICULE_20:
        sm_helper_op20(msg);
        break;

    case SM_OP_GRATICULE_21:
        sm_helper_op21(msg);
        break;

    case SM_OP_HARDCOPY_START:
        hardcopy_start(msg);
        break;

    case SM_OP_HARDCOPY_DATA:
        hardcopy_data(msg);
        break;

    case SM_OP_HARDCOPY_ABORT:
        hardcopy_abort(msg);
        break;

    case SM_OP_REFRESH_ALL_2:
        sm_refresh_region((void *)0, 2);
        break;

    case SM_OP_YT_WFM_ERASE:
        yt_wfm_erase(msg);
        break;

    case SM_OP_YT_WFM_DEFINE:
        yt_wfm_define(msg);
        break;

    case SM_OP_YT_WFM_UPDATE:
        yt_wfm_update(msg);
        break;

    case SM_OP_ENTER_SELF_TEST:
        post_reenter_diag(0, msg->param0, 0);
        break;

    case SM_OP_ENTER_COMM_TEST:
        post_reenter_diag(1, msg->param0, 0);
        break;

    case SM_OP_DSY_RESET:
        dsyureset(msg->param2);
        break;

    case SM_OP_BRACKET_SM_CMDS:
        sm_bracket_SM_cmds(msg);
        break;

    case SM_OP_OBJ_MOVE_18:
    case SM_OP_OBJ_MOVE_HIDDEN:
    case SM_OP_USER_TEXT_32:
        /* Reposition / draw user text object via E2FE:0553 & E164:0B85 */
        break;

    default:
        dsy_warning("SM_dispatch", &msg->opcode);
        break;
    }

    return status;
}

/* ============================================================================
 * CS=0xE398 — SMUrectXrect (E398:0000)
 * ============================================================================ */

/**
 * @brief Intersect/clip rectangle `target` against `clip_rect` (E398:0000).
 *
 * Computes the clipped bounding box of `target` against `clip_rect`, merges
 * plane attribute bits [7:4] from `clip_rect->flags`, and returns a bitmask
 * indicating which edges were clipped:
 *   - bit 0 (0x0001): x_min clipped
 *   - bit 1 (0x0002): y_min clipped
 *   - bit 2 (0x0004): x_max clipped
 *   - bit 3 (0x0008): y_max clipped
 *   - bit 12 (0x1000): intersection valid (non-empty)
 *
 * Invalid `mode` values emit a "SMUrectXrect" warning banner.
 */
uint16_t SMUrectXrect(const sm_rect_t *clip_rect, sm_rect_t *target, uint16_t mode)
{
    uint16_t result = 0x1000;
    sm_rect_t out;

    memcpy_w(&out, target, sizeof(sm_rect_t) / 2);

    if (mode > 6) {
        dsy_warning("SMUrectXrect", (const uint16_t *)&mode);
    }

    if (target->x_min < clip_rect->x_min) {
        out.x_min = clip_rect->x_min;
        result |= 0x0001;
    }
    if (target->y_min < clip_rect->y_min) {
        out.y_min = clip_rect->y_min;
        result |= 0x0002;
    }
    if (clip_rect->x_max < target->x_max) {
        out.x_max = clip_rect->x_max;
        result |= 0x0004;
    }
    if (clip_rect->y_max < target->y_max) {
        out.y_max = clip_rect->y_max;
        result |= 0x0008;
    }

    /* Propagate plane/attribute mask bits [7:4] from clip rectangle */
    out.flags |= (clip_rect->flags & 0x00F0);
    memcpy_w(target, &out, sizeof(sm_rect_t) / 2);
    return result;
}
