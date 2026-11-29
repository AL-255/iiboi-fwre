/**
 * @file yt_waveform.c
 * @brief YT Waveform Rendering & First-Fit Coalescing Heap Allocator
 *
 * Reconstructed from:
 *   - CS=0xE43F (0xE43F0..0xE520F, 6 functions): YT Waveform & VRS Trace Plane engine
 *       - E43F:0000: yt_wfm_update()       — live YT waveform update (also called from IBCS ISR!)
 *       - E43F:02D4: yt_wfm_define()       — define/register YT waveform trace slot (SM op 30)
 *       - E43F:06B1: yt_draw_segment()     — clip & rasterize YT waveform segment
 *       - E43F:07FE: yt_wfm_erase()        — erase/update YT waveform trace slot (SM op 29)
 *       - E43F:0B2E: yt_erase_segment()    — clip & erase YT waveform segment
 *       - E43F:0C51: yt_clear_trace_plane()— initialize 8 YT trace descriptors & link to Z-list
 *
 * VRS Trace Plane (0x70000..0x7FFFF) Live Min/Max Vector Rendering Pipeline:
 *   1. EXP WCA sends SM_OP_YT_WFM_UPDATE (0x1F) over IBCS 0x0200; ibcs_rx_isr()
 *      fast-paths directly to yt_wfm_update() without waking dsymain().
 *   2. yt_wfm_update() calls ibcs_start_wfm_dma(), which writes DSY_CTRL1[2:0]
 *      and streams signed 16-bit samples via DMA0 from IBCS_WFM_ENC_PORT (0x0202).
 *   3. Hardware U622 + Attribute Encoder (U533D/U632/U635) transforms each word
 *      into VRS Trace Plane format (0x8000 -> 0x1000 idle; 9-bit/8-bit Y in
 *      bits [8:0]; +FS/-FS flags in [11:10]; CTRL1[2:0] color in [15:13]).
 *   4. U125 VRS scans all 8 waveform slots (0x70000 + slot*0x1000 + col*4) for
 *      each CRT column col = 0..559, drawing vertical min/max spans at
 *      fb_y = 144 + y_min .. 144 + y_max (clipped by slot 8 at 0x78000 + col*4)
 *      at BRIGHT P31 phosphor intensity.
 *   - CS=0xE521 (0xE5210..0xE557F, 4 functions): First-fit coalescing heap allocator
 *       - E521:0000: alloc_init()          — initialize SRAM free list from region descriptors
 *       - E521:0096: alloc_getmem()        — allocate 64-word aligned block (first-fit split)
 *       - E521:0152: alloc_split_block()   — sub-allocate from chained arena block ("alloc.getmem")
 *       - E521:020C: alloc_freemem()       — free block/chain & coalesce left/right neighbors
 */

#include "hw_regs.h"

extern void     dsy_warning(const char *mod, const uint16_t *ctx);      /* E84A:007D */
extern uint16_t SMUrectXrect(const sm_rect_t *clip, sm_rect_t *dst,
                             uint16_t mode);                            /* E398:0000 */
extern void     ibcs_arm_cmd_rx(void);                                  /* E86D:0000 */
extern void     ibcs_start_wfm_dma(void *dst, uint16_t *wfm_desc,
                                   void *cb, int16_t mode);             /* E86D:03CD */
extern void    *snap_invalidate_obj(void *obj);                         /* E3C8:05E8 */
extern void     clip_add_exception(void *obj);                          /* E006:030F */
extern uint16_t clip_rect_test(const sm_rect_t *a, const sm_rect_t *b,
                               int16_t mode);                           /* E006:14D0 */
extern uint16_t clip_scan_refresh(void *obj, void *prim, sm_rect_t *r,
                                  int16_t mode);                        /* E006:0DC5 */
extern void     struct_copy_10(void *dst, const void *src);             /* F3F3:0000 */
extern void     trace_blit_vec_asm(void *plane, void *trace_buf,
                                   uint16_t pattern, uint16_t len);     /* E715:000E */
extern void     trace_blit_asm(void *plane, void *trace_buf,
                               uint16_t pattern, uint16_t len);         /* E80F:0008 */
extern void     trace_erase_asm(void *plane, void *trace_buf,
                                uint16_t stride, uint16_t pattern,
                                uint16_t count);                        /* E80F:011E */
extern void     trace_bounds_y_asm(int16_t *bounds, void *buf,
                                   uint16_t len);                       /* E80F:01C5 */
extern void     trace_bounds_x_asm(int16_t *bounds, void *buf,
                                   uint16_t len);                       /* E80F:0246 */

extern void * const g_video_plane_ptrs[4]; /* EAAF:0000 */
extern const sm_rect_t g_graticule_rects[4]; /* EAAF:0010 */

/* ============================================================================
 * CS=0xE521 — First-Fit Coalescing Heap Allocator ("alloc.getmem")
 * ============================================================================ */
typedef struct alloc_blk {
    int16_t           size_words;  /* +0: >0 free, <0 allocated */
    int16_t           avail_words; /* +2: remaining words for sub-allocation */
    struct alloc_blk *next;        /* +4: far pointer to next block */
} alloc_blk_t;

typedef struct alloc_region_desc {
    void    *base;
    int16_t  size_words;
} alloc_region_desc_t;

static alloc_blk_t *g_free_list_head; /* 00A6:0000 */

/**
 * @brief Initialize the SRAM heap free list from a NULL-terminated array of
 *        memory region descriptors (E521:0000).
 */
void alloc_init(const alloc_region_desc_t *desc)
{
    g_free_list_head = (alloc_blk_t *)desc->base;
    alloc_blk_t *first = (alloc_blk_t *)phys_to_far(far_to_phys((uint8_t *)desc->base + 8));

    g_free_list_head->size_words = -1; /* Sentinel head (never coalesced) */
    g_free_list_head->next       = first;

    int16_t size_words = (int16_t)(desc->size_words - 4);
    alloc_blk_t *cur = first;

    for (;;) {
        cur->size_words = size_words;
        desc++;
        if (desc->base == (void *)0) {
            break;
        }
        alloc_blk_t *nxt = (alloc_blk_t *)phys_to_far(far_to_phys(desc->base));
        cur->next  = nxt;
        cur        = nxt;
        size_words = desc->size_words;
    }
    cur->next = (alloc_blk_t *)0;
}

/**
 * @brief Allocate a 64-word-aligned block from the free list (E521:0096).
 */
alloc_blk_t *alloc_getmem(int16_t req_words)
{
    int16_t chunks = (int16_t)((req_words + 0x43) / 0x40);
    int16_t need   = (int16_t)(chunks * 0x40);

    alloc_blk_t *prev = g_free_list_head;
    alloc_blk_t *cur  = prev->next;

    while (cur != (alloc_blk_t *)0 && cur->size_words < need) {
        prev = cur;
        cur  = cur->next;
    }
    if (cur == (alloc_blk_t *)0) {
        return (alloc_blk_t *)0;
    }

    if (cur->size_words == need) {
        prev->next = cur->next;
    } else {
        cur->size_words = (int16_t)(cur->size_words - need);
        cur = (alloc_blk_t *)((uint16_t *)cur + cur->size_words);
        cur->size_words = need;
    }

    cur->next        = (alloc_blk_t *)0;
    cur->avail_words = (int16_t)(cur->size_words - 4);
    cur->size_words  = (int16_t)(-cur->size_words);
    return cur;
}

/**
 * @brief Sub-allocate `words` from an existing arena chain, growing via
 *        alloc_getmem() if needed (E521:0152). Emits "alloc.getmem" on OOM.
 */
void *alloc_split_block(void *arena_payload, int16_t words)
{
    if (arena_payload == (void *)0) {
        alloc_blk_t *blk = alloc_getmem(words);
        return (blk != (alloc_blk_t *)0) ? ((uint8_t *)blk + 8) : (void *)0;
    }

    alloc_blk_t **head_slot = (alloc_blk_t **)((uint8_t *)arena_payload - 4);
    alloc_blk_t  *blk       = *head_slot;

    if (blk == (alloc_blk_t *)0 || blk->avail_words < words) {
        alloc_blk_t *fresh = alloc_getmem(words);
        if (fresh == (alloc_blk_t *)0) {
            dsy_warning("alloc.getmem", (const uint16_t *)0);
            return (void *)0;
        }
        fresh->next = blk;
        *head_slot  = fresh;
        blk         = fresh;
    }

    blk->avail_words = (int16_t)(blk->avail_words - words);
    return (uint8_t *)blk + 8 + (blk->avail_words * 2);
}

/**
 * @brief Free an allocated block (or chain of blocks) and coalesce with
 *        adjacent free blocks in address order (E521:020C).
 */
void alloc_freemem(alloc_blk_t *blk)
{
    if (blk == (alloc_blk_t *)0) {
        return;
    }

    /* Normalize far pointer via phys_to_far (E6FC:0023) */
    blk = (alloc_blk_t *)phys_to_far(far_to_phys(blk));
    alloc_blk_t *chain_next = blk->next;

    while (blk != (alloc_blk_t *)0) {
        blk->size_words = (int16_t)(-blk->size_words);

        alloc_blk_t *prev = g_free_list_head;
        while (prev->next != (alloc_blk_t *)0 && prev->next < blk) {
            prev = prev->next;
        }

        alloc_blk_t *right = prev->next;
        if (right != (alloc_blk_t *)0 &&
            (uint16_t *)blk + blk->size_words == (uint16_t *)right) {
            blk->size_words = (int16_t)(blk->size_words + right->size_words);
            blk->next = right->next;
        } else {
            blk->next = right;
        }

        if ((uint16_t *)prev + prev->size_words == (uint16_t *)blk) {
            prev->size_words = (int16_t)(prev->size_words + blk->size_words);
            prev->next = blk->next;
        } else {
            prev->next = blk;
        }

        blk = chain_next;
        if (blk != (alloc_blk_t *)0) {
            blk = (alloc_blk_t *)phys_to_far(far_to_phys(blk));
            chain_next = blk->next;
        }
    }
}

/* ============================================================================
 * CS=0xE43F — YT Waveform Management & Trace Plane Rendering
 * ============================================================================ */

typedef struct yt_slot {
    uint16_t  layer_id;       /* +0x00 */
    uint16_t  slot_idx;       /* +0x02 */
    uint16_t  clip_mask;      /* +0x04 */
    uint16_t  flags;          /* +0x06 */
    sm_rect_t bounds;         /* +0x08..+0x11 */
    struct yt_slot *prev;     /* +0x12 */
    struct yt_slot *next;     /* +0x16 */
    void     *prim_head;      /* +0x1A */
    void     *prim_list;      /* +0x1E */
    uint16_t  prim_type;      /* +0x26 */
    sm_rect_t prim_bounds;    /* +0x28..+0x31 */
    void     *trace_buf;      /* +0x32: Far pointer into Trace Plane 0x7000 */
    uint16_t  record_len;     /* +0x36: Waveform sample count */
    uint16_t  cached_hdr[16]; /* +0x38: Cached last message header */
    uint16_t  dma_desc[2];    /* +0x62: [0]=channel/flags, [1]=word count */
    uint8_t   graticule_id;   /* +0xA2 */
    uint8_t   trace_mode;     /* +0xA3 */
} yt_slot_t;

static yt_slot_t g_yt_slots[8];          /* 8 hardware waveform trace slots */
static volatile int16_t g_wfm_dma_done;  /* Set by ibcs_wfm_isr */
static int16_t   g_yt_suspend_a;
static int16_t   g_yt_suspend_b;
static uint8_t   g_trace_ctrl_shadow;

extern void * const g_trace_plane_slots[8]; /* Far pointers into 0x7000:xxxx */

/**
 * @brief Process live YT waveform update packet (E43F:0000, SM opcode 31 / 0x1F).
 *
 * Invoked either directly from ibcs_rx_isr() (E86D:013E) for low-latency
 * updates or via SM_dispatch() (E2C8:007E). Validates record/segment lengths
 * ("improper YT wfm length:", "Insufficient YT seg lngth", "Excess YT seg lngth"),
 * updates Trace Plane descriptors, and starts DMA0 waveform reception.
 */
int16_t yt_wfm_update(sm_msg_t *msg)
{
    uint8_t   slot_idx = (uint8_t)(msg->param0 & 0x07);
    int16_t   mode     = (int16_t)msg->param2;
    uint16_t  rec_len  = (uint16_t)(msg->payload[0] * 2);
    int16_t   seg_cnt  = (int16_t)msg->payload[1];
    yt_slot_t *slot    = &g_yt_slots[slot_idx];

    if ((slot->flags & 0x0800) != 0 &&
        memcmp_w(&msg->opcode, slot->cached_hdr, (uint16_t)(seg_cnt + 8)) == 0) {
        /* Unchanged header: fast-path directly to waveform DMA */
        g_trace_ctrl_shadow = slot->trace_mode;
        ibcs_start_wfm_dma(slot->trace_buf, slot->dma_desc, (void *)0, mode);
        return 1;
    }

    slot->record_len = rec_len;
    if (rec_len != 0x0400) {
        dsy_warning("improper YT wfm length:", (const uint16_t *)msg);
    }

    if (((slot->flags & 0x0800) != 0 && ((slot->flags >> 3) & 7) != 1) ||
        (mode < 1 && mode != (int16_t)slot->cached_hdr[3])) {
        snap_invalidate_obj(slot);
    }

    memcpy_w(slot->cached_hdr, &msg->opcode, (uint16_t)(seg_cnt + 8));
    slot->flags = (uint16_t)((slot->flags & 0xFFC7) | 0x0808);
    slot->trace_buf = g_trace_plane_slots[slot_idx];

    /* Accumulate segment lengths and validate against total record length */
    uint16_t accum = 0;
    for (int i = 0; i < seg_cnt && accum < rec_len; i++) {
        uint16_t seg_len = (uint16_t)(((msg->payload[2 + i] & 0x0FFF) + 1) * 2);
        accum = (uint16_t)(accum + seg_len);
    }
    if (accum < rec_len) {
        dsy_warning("Insufficient YT seg lngth", (const uint16_t *)msg);
    } else if (accum > rec_len) {
        dsy_warning("Excess YT seg lngth", (const uint16_t *)msg);
    }

    if (mode == 1 && ((msg->param0 >> 8) & 0xC0) == 0) {
        slot->trace_mode ^= 0x08;
    }
    g_trace_ctrl_shadow = slot->trace_mode;
    ibcs_start_wfm_dma(slot->trace_buf, slot->dma_desc, (void *)0, mode);
    return 1;
}

/**
 * @brief Define/register a YT waveform trace slot (E43F:02D4, SM opcode 30 / 0x1E).
 */
void yt_wfm_define(sm_msg_t *msg)
{
    uint8_t    slot_idx = (uint8_t)(msg->param0 & 0x07);
    uint8_t    grat_id  = (uint8_t)((msg->param0 >> 8) & 0x0F);
    uint8_t    plane_m  = (uint8_t)((msg->payload[2] >> 12) & 0x0F);
    uint8_t    is_xy    = (uint8_t)(((msg->param0 >> 12) & 0x03) == 1);
    yt_slot_t *slot     = &g_yt_slots[slot_idx];
    sm_rect_t  old_bounds;
    int        had_prev = 0;

    slot->graticule_id = grat_id;
    slot->trace_buf    = g_trace_plane_slots[slot_idx];
    slot->record_len   = msg->payload[0];

    if ((slot->flags & 0x0800) != 0) {
        if (((slot->flags >> 3) & 7) == 3) {
            memcpy_w(&old_bounds, &slot->bounds, 5);
            had_prev = 1;
        } else {
            snap_invalidate_obj(slot);
        }
    }

    slot->dma_desc[0] = 0;
    slot->dma_desc[1] = (uint16_t)(slot->record_len << 1);
    g_wfm_dma_done    = 0;
    ibcs_start_wfm_dma(slot->trace_buf, slot->dma_desc, (void *)&g_wfm_dma_done, 1);
    while (g_wfm_dma_done == 0) {
        /* wait for DMA0 completion */
    }

    uint8_t attr = (uint8_t)(((~plane_m & 0x0F) << 4) | plane_m);
    slot->bounds.flags = (uint16_t)((attr << 8) | attr);
    if (is_xy) {
        slot->bounds.flags |= 0xF000;
    }

    if (g_yt_suspend_a != 0 || g_yt_suspend_b != 0) {
        if (had_prev && clip_rect_test(&old_bounds, &slot->bounds, 0) == 0) {
            snap_invalidate_obj(slot);
        }
        slot->prim_type = 8;
        return;
    }

    slot->flags = (uint16_t)((slot->flags & 0xFFC7) | 0x2818);
    memcpy_w(&slot->bounds, &g_graticule_rects[grat_id], 4);
    slot->prim_type = 6;

    /* Compute tight vertical/horizontal bounding box via ASM helpers */
    trace_bounds_y_asm(&slot->bounds.y_min, (uint8_t *)slot->trace_buf + 2, slot->record_len);
    if (grat_id == 0) {
        trace_bounds_y_asm(&slot->bounds.x_min, slot->trace_buf, slot->record_len);
    } else {
        trace_bounds_x_asm(&slot->bounds.x_min, slot->trace_buf, slot->record_len);
    }

    if (!had_prev) {
        clip_add_exception(slot);
    }
    memcpy_w(&slot->prim_bounds, &slot->bounds, 5);

    if (had_prev) {
        if (clip_rect_test(&slot->bounds, &old_bounds, 0) != 0) {
            SMUrectXrect(&slot->bounds, &old_bounds, 0);
            clip_scan_refresh(slot, (void *)0, &old_bounds, 1);
            return;
        }
        clip_scan_refresh((void *)0, (void *)0, &old_bounds, 1);
    }
    clip_scan_refresh(slot, (void *)0, (sm_rect_t *)0, 1);
}

/**
 * @brief Clip & rasterize a YT waveform segment onto Bit Planes 1 & 2 (E43F:06B1).
 */
void yt_draw_segment(int16_t buf_off, yt_slot_t *slot, sm_rect_t *clip)
{
    if (g_yt_suspend_a != 0 || g_yt_suspend_b != 0) {
        return;
    }

    SMUrectXrect(clip, &slot->prim_bounds, 1);
    const sm_rect_t *grat = &g_graticule_rects[slot->graticule_id & 3];
    int16_t base_off = (int16_t)(buf_off + grat->x_min * DSY_COL_STRIDE + (grat->y_min / 8));
    uint8_t plane_attr = (uint8_t)(slot->prim_bounds.flags & 0xFF);

    for (int plane = 3; plane >= 0; plane--) {
        uint8_t *plane_base = (uint8_t *)g_video_plane_ptrs[plane];
        if (plane_base == (uint8_t *)0) {
            break;
        }
        uint16_t sel = (uint16_t)((0x11U << plane) & plane_attr);
        if (sel < 0x10) {
            uint16_t pattern = (sel == 0) ? 0x0000 : 0xFFFF;
            if (slot->trace_mode == 1) {
                trace_blit_vec_asm(plane_base + base_off, slot->trace_buf,
                                   pattern, (uint16_t)(slot->record_len - 1));
            } else {
                trace_blit_asm(plane_base + base_off, slot->trace_buf,
                               pattern, slot->record_len);
            }
        }
    }
    slot->prim_type = 8;
}

/**
 * @brief Erase / replace a YT waveform trace slot (E43F:07FE, SM opcode 29 / 0x1D).
 */
void yt_wfm_erase(sm_msg_t *msg)
{
    uint8_t    slot_idx = (uint8_t)(msg->param0 & 0x07);
    uint8_t    grat_id  = (uint8_t)((msg->param0 >> 8) & 0x0F);
    int16_t    mode     = (int16_t)msg->param2;
    yt_slot_t *slot     = &g_yt_slots[slot_idx];
    sm_rect_t  old_bounds;
    int        had_prev = 0;

    slot->graticule_id = grat_id;
    slot->trace_buf    = g_trace_plane_slots[slot_idx];
    slot->record_len   = msg->payload[0];
    slot->dma_desc[0]  = 0;
    slot->dma_desc[1]  = slot->record_len;

    if ((slot->flags & 0x0800) != 0) {
        if (((slot->flags >> 3) & 7) == 2) {
            memcpy_w(&old_bounds, &slot->bounds, 5);
            had_prev = 1;
        } else {
            snap_invalidate_obj(slot);
        }
    }

    if (mode < 1 && (!had_prev || (int16_t)slot->cached_hdr[0] != mode)) {
        memset_w(DSY_TRACE_IDLE_WORD, slot->trace_buf, 0x0800);
        slot->cached_hdr[0] = (uint16_t)mode;
    }

    g_wfm_dma_done = 0;
    ibcs_start_wfm_dma(slot->trace_buf, slot->dma_desc, (void *)&g_wfm_dma_done, mode);
    while (g_wfm_dma_done == 0) {
        /* spin */
    }

    if (g_yt_suspend_a != 0 || g_yt_suspend_b != 0) {
        if (had_prev && clip_rect_test(&old_bounds, &slot->bounds, 0) == 0) {
            snap_invalidate_obj(slot);
        }
        slot->prim_type = 7;
        return;
    }

    slot->flags = (uint16_t)((slot->flags & 0xFFC7) | 0x2810);
    memcpy_w(&slot->bounds, &g_graticule_rects[grat_id], 4);
    memcpy_w(&slot->prim_bounds, &slot->bounds, 5);
    if (!had_prev) {
        clip_add_exception(slot);
    }
    slot->prim_type = 5;

    if (had_prev) {
        if (clip_rect_test(&slot->bounds, &old_bounds, 0) != 0) {
            SMUrectXrect(&slot->bounds, &old_bounds, 0);
            clip_scan_refresh(slot, (void *)0, &old_bounds, 1);
            return;
        }
        clip_scan_refresh((void *)0, (void *)0, &old_bounds, 1);
    }
    clip_scan_refresh(slot, (void *)0, (sm_rect_t *)0, 1);
}

/**
 * @brief Clip & erase a YT waveform segment from Bit Planes 1 & 2 (E43F:0B2E).
 */
void yt_erase_segment(int16_t buf_off, yt_slot_t *slot, sm_rect_t *clip)
{
    if (g_yt_suspend_a != 0 || g_yt_suspend_b != 0) {
        return;
    }

    SMUrectXrect(clip, &slot->prim_bounds, 1);
    const sm_rect_t *grat = &g_graticule_rects[slot->graticule_id & 3];
    int16_t  base_off   = (int16_t)(buf_off + grat->x_min * DSY_COL_STRIDE + (grat->y_min / 8));
    uint16_t step       = (uint16_t)((slot->record_len + 0x1FF) >> 9);
    uint8_t  plane_attr = (uint8_t)(slot->prim_bounds.flags & 0xFF);

    for (int plane = 3; plane >= 0; plane--) {
        uint8_t *plane_base = (uint8_t *)g_video_plane_ptrs[plane];
        if (plane_base == (uint8_t *)0) {
            break;
        }
        uint16_t sel = (uint16_t)((0x11U << plane) & plane_attr);
        if (sel < 0x10) {
            uint16_t pattern = (sel == 0) ? 0x0000 : 0xFFFF;
            trace_erase_asm(plane_base + base_off, slot->trace_buf,
                            step, pattern, (uint16_t)((step << 9) / step));
        }
    }
    slot->prim_type = 7;
}

/**
 * @brief Reset all 8 YT trace descriptors and clear hardware Trace Plane (E43F:0C51).
 */
void yt_clear_trace_plane(void)
{
    uint16_t default_flags = 0x8201;

    for (int i = 0; i < 8; i++) {
        g_yt_slots[i].layer_id  = 1;
        g_yt_slots[i].slot_idx  = (uint16_t)i;
        struct_copy_10(&g_yt_slots[i].flags, &default_flags);
        g_yt_slots[i].prev      = (i > 0) ? &g_yt_slots[i - 1] : (yt_slot_t *)0;
        g_yt_slots[i].next      = (i < 7) ? &g_yt_slots[i + 1] : (yt_slot_t *)0;
        g_yt_slots[i].prim_head = &g_yt_slots[i].prim_list;
        g_yt_slots[i].prim_list = (void *)0;
        memset_w(0, &g_yt_slots[i].bounds, 5);
        memset_w(0, &g_yt_slots[i].prim_bounds, 5);
    }

    memset_w(DSY_TRACE_IDLE_WORD, (void *)0x70000000UL, 0x4000);
    memset_w(DSY_TRACE_IDLE_WORD, (void *)0x70008000UL, 0x0460);
}
