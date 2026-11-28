/**
 * @file clip_engine.c
 * @brief Z-Order Display Compositor, Clip Exception Table & DnScan/UpScan Engine
 *
 * Reconstructed from CS=0xE006 (0xE0060..0xE163F, 15 functions):
 *   - E006:0000: clip_engine_init()       — init heap, 13 Z-layers, exception table, root bg
 *   - E006:0297: clip_find_region()       — compute off-screen scratch buffer offset for rect
 *   - E006:030F: clip_add_exception()     — insert object into sorted 8-entry clip exception list
 *   - E006:0410: clip_remove_exception()  — remove object from clip exception list
 *   - E006:04AF: clip_check_exceptions()  — clip/occlude rect against higher-priority exceptions
 *   - E006:05AE: clip_validate_copy()     — validate & blit rect between screen and scratch buf
 *   - E006:06E5: clip_render_primitive()  — clip primitive to object/rect, call dsyuassert/remove
 *   - E006:07CD: clip_redraw_below()      — redraw lower Z-order objects (bottom-to-top)
 *   - E006:08B4: clip_redraw_above()      — redraw higher Z-order objects (or copy from scratch)
 *   - E006:0A40: clip_erase_above()       — erase overlapping higher Z-order objects (top-to-bottom)
 *   - E006:0B15: clip_upscan()            — scan upward in Z-order for overlapping/erasable objs
 *   - E006:0CDE: clip_dnscan_check()      — scan downward in Z-order until opaque background
 *   - E006:0DC5: clip_scan_refresh()      — master Z-order dirty-rectangle compositor
 *   - E006:14D0: clip_rect_test()         — fast rectangle overlap/containment classifier (0x110F)
 *   - E006:1578: clip_bmc_register()      — BMC (Bit-Map Controller) registration helper
 *
 * Embedded CS-relative error strings (0xE14D4..0xE152F):
 *   - "Clip Exception Overflow"
 *   - "Bad copy region"
 *   - "DnScan underrun error"
 *   - "BMC registration"
 */

#include "hw_regs.h"

/* Screen Manager object node in SRAM (doubly linked in Z-order) */
typedef struct sm_obj {
    int16_t        layer_id;      /* +0x00: Z-order layer index (0..12) */
    int16_t        priority;      /* +0x02: Priority / sub-order */
    uint16_t       clip_mask;     /* +0x04: Last clip_rect_test() result */
    uint16_t       flags;         /* +0x06: Bit flags (bit 3=active, bit 4=clipped, bit 5=exception) */
    sm_rect_t      bounds;        /* +0x08..+0x11: Bounding box & plane mask */
    struct sm_obj *prev_below;    /* +0x12: Lower Z-order neighbor */
    struct sm_obj *next_above;    /* +0x16: Higher Z-order neighbor */
    void         **prim_head_ptr; /* +0x1A: Pointer to primitive list head */
    void          *prim_list;     /* +0x1E: Linked list of drawing primitives */
} sm_obj_t;

typedef struct prim_node {
    struct prim_node *next;       /* +0x00: Next primitive in object's list */
    uint16_t          type;       /* +0x04: Primitive type */
    sm_rect_t         bounds;     /* +0x06: Primitive bounding rectangle */
} prim_node_t;

/* External dependencies */
extern void     alloc_init(void *heap_desc);                            /* E521:0000 */
extern void     yt_clear_trace_plane(void);                             /* E43F:0C51 */
extern void     sm_commit_planes(uint16_t mode);                        /* E164:02C6 */
extern void     sm_refresh_region(void *obj, uint16_t flags);           /* E164:0B85 */
extern uint16_t SMUrectXrect(const sm_rect_t *clip, sm_rect_t *dst,
                             uint16_t mode);                            /* E398:0000 */
extern void     dsy_warning(const char *mod, const uint16_t *ctx);      /* E84A:007D */
extern void     dsyuassert(int16_t buf_off, void *prim, sm_rect_t *clip); /* E966:0000 */
extern void     dsyuremove(int16_t buf_off, void *prim, sm_rect_t *clip); /* E966:0182 */
extern void     plane_rect_copy_asm(void *dst, void *src,
                                    int16_t cols, int16_t rows);        /* E78D:0000 */
extern void     struct_copy_10(void *dst, const void *src);             /* F3F3:0000 */

/* SRAM globals owned by clip engine */
static sm_obj_t   g_z_layers[13];         /* 13 static Z-order layer sentinels */
static sm_obj_t  *g_exc_table[9];         /* Sorted clip exception list (max 8 + NULL) */
static int16_t    g_exc_count;            /* Active entries in g_exc_table */
static int16_t    g_clip_fast_mode;       /* Non-zero skips off-screen scratch copy */
static uint16_t   g_bmc_reg_state;        /* BMC registration state word */

extern void * const g_video_plane_ptrs[4]; /* EAAF:0000 */
extern void        *g_heap_init_desc;      /* ROM heap descriptor */
extern const int16_t g_layer_priorities[13]; /* E006:143A */

/* Forward declarations */
uint16_t clip_rect_test(const sm_rect_t *a, const sm_rect_t *b, int16_t mode);
uint16_t clip_scan_refresh(sm_obj_t *obj, void *prim, sm_rect_t *rect, int16_t mode);

/* ============================================================================
 * E006:0000 — clip_engine_init
 * ============================================================================ */
void clip_engine_init(void)
{
    alloc_init(&g_heap_init_desc);

    for (int i = 0; i < 13; i++) {
        g_z_layers[i].layer_id      = (int16_t)i;
        g_z_layers[i].priority      = g_layer_priorities[i];
        g_z_layers[i].flags         = 0xC000;
        memset_w(0, &g_z_layers[i].bounds, 4);
        g_z_layers[i].bounds.flags  = (uint16_t)((g_z_layers[i].bounds.flags & 0xFF0F) | 0x00F0);
        g_z_layers[i].prev_below    = (i > 0) ? &g_z_layers[i - 1] : (sm_obj_t *)0;
        g_z_layers[i].next_above    = (i < 12) ? &g_z_layers[i + 1] : (sm_obj_t *)0;
        g_z_layers[i].prim_head_ptr = &g_z_layers[i].prim_list;
        g_z_layers[i].prim_list     = (void *)0;
    }

    g_exc_count = 0;
    for (int i = 0; i < 9; i++) {
        g_exc_table[i] = (sm_obj_t *)0;
    }

    yt_clear_trace_plane();
    sm_commit_planes(0);
    g_clip_fast_mode = 0;
    sm_refresh_region((void *)0, 0);

    /* Mark root layer 0 active and perform initial full-screen scan refresh */
    g_z_layers[0].flags |= 0x0800;
    clip_scan_refresh((sm_obj_t *)0, (void *)0, (sm_rect_t *)0, 1);
}

/* ============================================================================
 * E006:0297 — clip_find_region
 * ============================================================================ */
int16_t clip_find_region(const sm_rect_t *rect)
{
    int16_t x_aligned = rect->x_min - (rect->x_min % 10);
    int16_t y_aligned = rect->y_min - (rect->y_min % 16);
    int16_t offset    = 0;

    if ((rect->y_max - y_aligned) < 49) {
        offset = (int16_t)(45 - (y_aligned / 16));
    } else if ((rect->x_max - x_aligned) < 11) {
        offset = (int16_t)((DSY_VISIBLE_COLS - x_aligned) * 48);
    }
    return (int16_t)(offset << 1);
}

/* ============================================================================
 * E006:030F — clip_add_exception
 * ============================================================================ */
void clip_add_exception(sm_obj_t *obj)
{
    if (obj == (sm_obj_t *)0 || g_exc_count == 8) {
        dsy_warning("Clip Exception Overflow", (const uint16_t *)obj);
        return;
    }

    int idx = 0;
    while (g_exc_table[idx] != (sm_obj_t *)0 &&
           g_exc_table[idx]->layer_id < obj->layer_id) {
        idx++;
    }
    while (g_exc_table[idx] != (sm_obj_t *)0 &&
           g_exc_table[idx]->layer_id == obj->layer_id &&
           g_exc_table[idx]->priority < obj->priority) {
        idx++;
    }

    if (g_exc_table[idx] == obj) {
        return; /* Already registered */
    }

    int tail_entries = g_exc_count - idx;
    g_exc_count++;
    if (tail_entries > 0) {
        memmove_w_rev(&g_exc_table[idx + 1], &g_exc_table[idx],
                      (uint16_t)(tail_entries * 2));
    }
    g_exc_table[idx] = obj;
    obj->flags |= 0x2000; /* Mark object as clip-exception active */
}

/* ============================================================================
 * E006:0410 — clip_remove_exception (symbols.json: clip_copy_rect)
 * ============================================================================ */
void clip_remove_exception(sm_obj_t *obj)
{
    int idx = 0;
    while (g_exc_table[idx] != (sm_obj_t *)0 && g_exc_table[idx] != obj) {
        idx++;
    }
    if (g_exc_table[idx] == obj) {
        int tail_entries = g_exc_count - idx;
        g_exc_count--;
        if (tail_entries > 0) {
            memcpy_w(&g_exc_table[idx], &g_exc_table[idx + 1],
                     (uint16_t)(tail_entries * 2));
        }
        obj->flags &= (uint16_t)~0x2000;
    }
}

/* ============================================================================
 * E006:04AF — clip_check_exceptions (sub_E006_04AF)
 * ============================================================================ */
int16_t clip_check_exceptions(const sm_obj_t *obj, sm_rect_t *rect)
{
    uint16_t visited_mask = 0;
    uint16_t prev_mask;

    do {
        prev_mask = visited_mask;
        for (int i = g_exc_count - 1; i >= 0; i--) {
            uint16_t bit = (uint16_t)(1U << i);
            if ((visited_mask & bit) != 0) {
                continue;
            }
            sm_obj_t *exc = g_exc_table[i];
            if (exc->layer_id < obj->layer_id ||
                (exc->layer_id == obj->layer_id && exc->priority <= obj->priority)) {
                break;
            }
            uint16_t hit = clip_rect_test(&exc->bounds, rect, 1);
            if (hit != 0) {
                if ((exc->flags & 0x0007) != 1 && hit == 0x110F) {
                    return 1; /* Fully occluded by higher-priority exception */
                }
                visited_mask |= bit;
                g_clip_fast_mode = 0;
                SMUrectXrect(&exc->bounds, rect, 1);
            }
        }
    } while (prev_mask != visited_mask);

    return 0;
}

/* ============================================================================
 * E006:05AE — clip_validate_copy
 * ============================================================================ */
void clip_validate_copy(int16_t buf_off, const sm_rect_t *rect, int16_t dir)
{
    if (buf_off != 0) {
        int16_t dx = (int16_t)(rect->x_max - rect->x_min);
        int16_t dy = (int16_t)(rect->y_max - rect->y_min);
        if ((dy > 48 || dx > 552) && (dx > 10 || dy > 704)) {
            dsy_warning("Bad copy region", (const uint16_t *)rect);
        }
    }

    int16_t base_off = (int16_t)(rect->x_min * DSY_COL_STRIDE + (rect->y_min / 8));
    int16_t cols     = (int16_t)(rect->x_max - rect->x_min);
    int16_t row_bytes = (int16_t)((rect->y_max - rect->y_min) / 8);

    if (buf_off == 0 || cols <= 0 || row_bytes <= 0) {
        return;
    }

    uint16_t plane_mask = (uint16_t)((rect->flags >> 4) & 0x0F);
    for (int plane = 3; plane >= 0; plane--) {
        uint8_t *plane_base = (uint8_t *)g_video_plane_ptrs[plane];
        if (plane_base == (uint8_t *)0) {
            break;
        }
        if (((plane_mask >> plane) & 1U) == 0) {
            uint8_t *src = (dir == 1) ? (plane_base + base_off)
                                      : (plane_base + base_off + buf_off);
            uint8_t *dst = (dir == 1) ? (plane_base + base_off + buf_off)
                                      : (plane_base + base_off);
            plane_rect_copy_asm(dst, src, cols, row_bytes);
        }
    }
}

/* ============================================================================
 * E006:06E5 — clip_render_primitive (sub_E006_06E5)
 * ============================================================================ */
void clip_render_primitive(int16_t buf_off, const sm_obj_t *obj,
                           prim_node_t *prim, sm_rect_t *clip, int16_t mode)
{
    sm_rect_t merged;
    sm_rect_t *active_clip = clip;

    if (obj != (const sm_obj_t *)0 && (obj->flags & 0x0100) != 0) {
        if (active_clip == (sm_rect_t *)0) {
            active_clip = (sm_rect_t *)&obj->bounds;
        } else {
            struct_copy_10(&merged, &obj->bounds);
            SMUrectXrect(active_clip, &merged, 0);
            active_clip = &merged;
        }
    }

    if (active_clip != (sm_rect_t *)0) {
        uint16_t hit = clip_rect_test(active_clip, &prim->bounds, 0);
        if (hit == 0) {
            return; /* Completely outside clip rectangle */
        }
        if (hit == 0x110F) {
            active_clip = (sm_rect_t *)0; /* Completely inside; no clipping needed */
        }
    }

    if (mode == 1) {
        dsyuassert(buf_off, &prim->type, active_clip);
    } else {
        dsyuremove(buf_off, &prim->type, active_clip);
    }
}

/* ============================================================================
 * E006:07CD — clip_redraw_below (sub_E006_07CD)
 * ============================================================================ */
sm_obj_t *clip_redraw_below(int16_t buf_off, sm_rect_t *clip,
                            sm_obj_t **list, int16_t count)
{
    sm_obj_t *cur = list[10]; /* Overflow anchor pointer */

    while (count > 10 && cur != (sm_obj_t *)0) {
        if (cur->clip_mask != 0) {
            for (prim_node_t *p = (prim_node_t *)cur->prim_list; p != (prim_node_t *)0; p = p->next) {
                clip_render_primitive(buf_off, cur, p, clip, 1);
            }
            count--;
        }
        cur = cur->next_above;
    }

    for (int i = 0; i < count; i++) {
        sm_obj_t *o = list[i];
        for (prim_node_t *p = (prim_node_t *)o->prim_list; p != (prim_node_t *)0; p = p->next) {
            clip_render_primitive(buf_off, o, p, clip, 1);
        }
    }
    return (count > 0) ? list[count - 1] : (sm_obj_t *)0;
}

/* ============================================================================
 * E006:08B4 — clip_redraw_above (sub_E006_08B4)
 * ============================================================================ */
sm_obj_t *clip_redraw_above(int16_t buf_off, sm_rect_t *clip,
                            sm_obj_t **list, int16_t count, int16_t force_draw)
{
    int can_copy = (buf_off != 0 && force_draw == 0);
    int limit    = (count > 10) ? 10 : count;

    for (int i = 0; i < limit; i++) {
        sm_obj_t *o = list[i];
        if (!can_copy || (o->clip_mask & 0x1105) != 0x1105) {
            for (prim_node_t *p = (prim_node_t *)o->prim_list; p != (prim_node_t *)0; p = p->next) {
                clip_render_primitive(buf_off, o, p, clip, 1);
            }
        } else {
            sm_rect_t tmp;
            struct_copy_10(&tmp, &o->bounds);
            if (SMUrectXrect(clip, &tmp, 1) != 0) {
                clip_validate_copy(buf_off, &tmp, 1);
            }
        }
    }

    sm_obj_t *cur = (limit > 0) ? list[limit - 1] : (sm_obj_t *)0;
    int rem = count - limit;
    while (rem > 0 && cur != (sm_obj_t *)0) {
        cur = cur->next_above;
        if (cur != (sm_obj_t *)0 && cur->clip_mask != 0) {
            for (prim_node_t *p = (prim_node_t *)cur->prim_list; p != (prim_node_t *)0; p = p->next) {
                clip_render_primitive(buf_off, cur, p, clip, 1);
            }
            rem--;
        }
    }
    return cur;
}

/* ============================================================================
 * E006:0A40 — clip_erase_above (sub_E006_0A40)
 * ============================================================================ */
sm_obj_t *clip_erase_above(int16_t buf_off, sm_rect_t *clip,
                           sm_obj_t **list, int16_t count)
{
    sm_obj_t *top = (count <= 10) ? list[count - 1] : list[10];

    if (count > 10) {
        sm_obj_t *cur = top;
        while (count > 10 && cur != (sm_obj_t *)0) {
            if (cur->clip_mask != 0 && (cur->flags & 0x0400) != 0) {
                clip_render_primitive(buf_off, cur, (prim_node_t *)cur->prim_list, clip, 2);
                count--;
            }
            cur = cur->prev_below;
        }
    }

    while (count > 0) {
        count--;
        sm_obj_t *o = list[count];
        clip_render_primitive(buf_off, o, (prim_node_t *)o->prim_list, clip, 2);
    }
    return top;
}

/* ============================================================================
 * E006:0B15 — clip_upscan (sub_E006_0B15)
 * ============================================================================ */
void clip_upscan(sm_rect_t *rect, sm_obj_t *start,
                 sm_obj_t **above_list, int16_t *above_cnt,
                 sm_obj_t **erase_list, int16_t *erase_cnt)
{
    int16_t a_cnt = 0;
    int16_t e_cnt = *erase_cnt;
    sm_obj_t *last_above = (sm_obj_t *)0;
    sm_obj_t *last_erase = (sm_obj_t *)0;
    sm_obj_t *cur = start;

    while (cur != (sm_obj_t *)0) {
        cur = cur->next_above;
        if (cur == (sm_obj_t *)0) {
            break;
        }
        uint16_t hit = clip_rect_test(&cur->bounds, rect, 1);
        cur->clip_mask = hit;
        if (hit == 0) {
            continue;
        }
        if (a_cnt < 10) {
            above_list[a_cnt] = cur;
        } else {
            last_above = cur;
        }
        a_cnt++;

        if ((cur->flags & 0x0400) != 0) {
            if (e_cnt < 10) {
                erase_list[e_cnt] = cur;
            } else {
                last_erase = cur;
            }
            e_cnt++;
        }
        if (hit == 0x110F) {
            break; /* Completely occluded by opaque layer above */
        }
    }

    *erase_cnt = e_cnt;
    erase_list[10] = (e_cnt <= 10 && e_cnt > 0) ? erase_list[e_cnt - 1] : last_erase;
    *above_cnt = a_cnt;
    above_list[10] = (a_cnt <= 10 && a_cnt > 0) ? above_list[a_cnt - 1] : last_above;
}

/* ============================================================================
 * E006:0CDE — clip_dnscan_check
 * ============================================================================ */
void clip_dnscan_check(const sm_rect_t *rect, sm_obj_t *start,
                       sm_obj_t **below_list, int16_t *below_cnt)
{
    int16_t count = 0;
    sm_obj_t *cur = start;

    if (cur == &g_z_layers[0]) {
        *below_cnt = 0;
        return;
    }

    while (cur != (sm_obj_t *)0) {
        cur = cur->prev_below;
        if (cur == (sm_obj_t *)0) {
            break;
        }
        if ((cur->flags & 0x0007) == 1) {
            cur->clip_mask = 0;
            continue;
        }
        uint16_t hit = clip_rect_test(&cur->bounds, rect, 1);
        cur->clip_mask = hit;
        if (hit == 0) {
            continue;
        }
        count++;
        if (count <= 10) {
            below_list[10 - count] = cur;
        }
        if (hit == 0x110F) {
            break; /* Reached opaque background covering entire dirty rect */
        }
        if (cur == &g_z_layers[0]) {
            dsy_warning("DnScan underrun error", (const uint16_t *)0);
            break;
        }
    }
    *below_cnt = count;
}

/* ============================================================================
 * E006:0DC5 — clip_scan_refresh
 * ============================================================================ */
uint16_t clip_scan_refresh(sm_obj_t *obj, void *prim, sm_rect_t *rect, int16_t mode)
{
    sm_rect_t dirty;
    sm_obj_t *above_list[11];
    sm_obj_t *erase_list[11];
    sm_obj_t *below_list[11];
    int16_t   above_cnt = 0;
    int16_t   erase_cnt = 0;
    int16_t   below_cnt = 0;
    int16_t   buf_off   = 0;

    if (rect != (sm_rect_t *)0) {
        struct_copy_10(&dirty, rect);
    } else if (obj != (sm_obj_t *)0) {
        struct_copy_10(&dirty, &obj->bounds);
    } else {
        dirty.x_min = 0; dirty.y_min = 0;
        dirty.x_max = DSY_VISIBLE_COLS; dirty.y_max = DSY_VISIBLE_ROWS;
        dirty.flags = 0x00F0;
    }

    if (obj != (sm_obj_t *)0 && clip_check_exceptions(obj, &dirty)) {
        return 0; /* Fully occluded by higher-priority clip exception */
    }

    sm_obj_t *anchor = (obj != (sm_obj_t *)0) ? obj : &g_z_layers[0];
    clip_upscan(&dirty, anchor, above_list, &above_cnt, erase_list, &erase_cnt);
    clip_dnscan_check(&dirty, anchor, below_list, &below_cnt);

    if (g_clip_fast_mode != 0) {
        erase_cnt = 0;
    }

    int total_ops = below_cnt + erase_cnt + above_cnt + (prim != (void *)0 ? 1 : 0);
    if (total_ops >= 2) {
        buf_off = clip_find_region(&dirty);
    }

    if (buf_off != 0 && g_clip_fast_mode == 0) {
        clip_validate_copy(buf_off, &dirty, 1); /* Save screen -> scratch */
    }

    if (erase_cnt > 0) {
        clip_erase_above(buf_off, &dirty, erase_list, erase_cnt);
    }
    if (below_cnt > 0) {
        int start_idx = (below_cnt < 10) ? (10 - below_cnt) : 0;
        clip_redraw_below(buf_off, &dirty, &below_list[start_idx], below_cnt);
    }
    if (prim != (void *)0) {
        clip_render_primitive(buf_off, obj, (prim_node_t *)prim, &dirty, (mode != 0) ? 1 : 2);
    }
    if (above_cnt > 0) {
        clip_redraw_above(buf_off, &dirty, above_list, above_cnt, 0);
    }
    if (buf_off != 0) {
        clip_validate_copy(buf_off, &dirty, 2); /* Restore scratch -> screen */
    }

    return 1;
}

/* ============================================================================
 * E006:14D0 — clip_rect_test (sub_E006_14D0)
 * ============================================================================ */
uint16_t clip_rect_test(const sm_rect_t *a, const sm_rect_t *b, int16_t mode)
{
    uint16_t mask = 0;

    if (a->x_max <= b->x_min || b->x_max <= a->x_min ||
        a->y_max <= b->y_min || b->y_max <= a->y_min) {
        return 0; /* Disjoint */
    }

    if (a->x_min <= b->x_min) mask |= 0x0001;
    if (a->y_min <= b->y_min) mask |= 0x0002;
    if (a->x_max >= b->x_max) mask |= 0x0004;
    if (a->y_max >= b->y_max) mask |= 0x0008;

    if (mode != 0 && ((a->flags & b->flags & 0x00F0) == 0)) {
        return 0;
    }

    if (mask == 0x000F) {
        return 0x110F; /* Rectangle `a` fully contains `b` */
    }
    return (uint16_t)(mask | 0x1000);
}

/* ============================================================================
 * E006:1578 — clip_bmc_register (sub_E006_1578)
 * ============================================================================ */
void clip_bmc_register(uint16_t bmc_id, uint16_t flags)
{
    if (bmc_id > 7) {
        dsy_warning("BMC registration", &bmc_id);
        return;
    }
    g_bmc_reg_state = (uint16_t)((g_bmc_reg_state & (uint16_t)~(1U << bmc_id)) |
                                 ((flags ? 1U : 0U) << bmc_id));
}
