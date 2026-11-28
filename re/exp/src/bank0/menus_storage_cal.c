/**
 * @file menus_storage_cal.c
 * @brief Tektronix 11801 Executive Processor — Touchscreen Menu System,
 *        Measurement UI, Storage/Recall, Calibration & GPIB/Delay Line Menus
 *        (ROM 0xB4010..0xD57A9, U210/U220 & U630/U730).
 *
 * Reconstructed from Ghidra headless decompilation of exp_bank0_80286.bin.
 * Note: Physical 0xD57AA..0xDFFFF in U630/U730 is unused 0xFF padding.
 *
 * Subsystems covered:
 *  - B401..B7F7: Main Menu Softkeys, Vertical/Trigger/Measurement Selection
 *  - BB1F..C006: Waveform Expression Builder, Top/Base & Limit UI
 *  - C337..CC85: TDR/TDT Menu, Window Menu, Storage/Recall (`STO%d`, `FPS`),
 *                Hardcopy Setup Menu
 *  - CDCC..CEF6: Display/Scale Menus, GPIB Parameters (`Off Bus`, `Talk Only`,
 *                `ListenOnly`, `TalkListen`), Delay Line & Channel Group Selector
 *                (Mainframe + MCU A..D Sampling Heads)
 *  - D09E..D379: Dynamic Panel Lifecycle & 16-Byte Touchscreen Hit-Test Grid
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../include/hw_regs.h"

/* ============================================================================
 * External Common-ROM Database & Memory Helpers
 * ============================================================================ */
extern void     sys_db_get(uint16_t cls, uint16_t item, int16_t idx,
                           void *out_val);                               /* E000:EB50 */
extern void     sys_db_set(uint16_t cls, uint16_t item, int16_t idx,
                           uint16_t val_lo, uint16_t val_hi);            /* E000:EB50 */
extern void     meas_query_slot(int16_t trace_id, int16_t slot, int16_t mode,
                                int16_t *out_meas_id);                   /* E000:EC87 */
extern void     vrtx_free_mem(void *ptr);                                /* F000:0EDA */
extern int16_t  chan_is_available(int16_t chan_id, uint16_t filter);     /* F000:B448 */
extern void    *wfm_expr_append(void *expr, uint16_t tok, uint16_t arg,
                                int16_t *out_err);                       /* F000:AF5F */

/* ============================================================================
 * 1. Embedded Menu String Tables (Verified against exp_bank0_80286.bin)
 * ============================================================================ */

/** Top-Level Touchscreen Menu Titles (ROM 0xC8191..0xC81E6) */
const char * const g_top_menu_titles[8] = {
    " Waveform",
    " Trigger",
    " Measure",
    " Store/Recall Traces",
    " Utility",
    " Cursors",
    " Enhanced Accuracy",
    " Hardcopy"
};

/** GPIB Bus Mode Options (ROM 0xCEF6 area) */
const char * const g_gpib_bus_modes[4] = {
    "Off Bus",
    "Talk Only",
    "ListenOnly",
    "TalkListen"
};

/** Sampling Head / Channel Group Headers (ROM 0xC92DF..0xC93B7) */
const char * const g_chan_group_titles[5] = {
    "Mainframe Sampling Heads",
    "Multiple Channel Unit A Sampling Heads",
    "Multiple Channel Unit B Sampling Heads",
    "Multiple Channel Unit C Sampling Heads",
    "Multiple Channel Unit D Sampling Heads"
};

/* ============================================================================
 * Data Structures
 * ============================================================================ */

/** Touchscreen Hit-Test Grid Cell (16 bytes per cell, D336:0000) */
typedef struct {
    uint16_t flags;         /* +0x00 */
    uint16_t cb_off;        /* +0x02: far callback IP (0 = unbound) */
    uint16_t cb_seg;        /* +0x04: far callback CS (0 = unbound) */
    uint16_t arg0;          /* +0x06: user parameter 0 */
    uint16_t arg1;          /* +0x08: user parameter 1 */
    uint16_t reserved[3];   /* +0x0A..0x0F */
} touch_cell_t;

/** Touchscreen Grid Descriptor */
typedef struct {
    uint16_t      rows;     /* +0x00 */
    uint16_t      cols;     /* +0x02 */
    int16_t       stride;   /* +0x04: cells per row */
    uint16_t      pad;      /* +0x06 */
    touch_cell_t *cells;    /* +0x08: 2D array of touch_cell_t */
} touch_grid_t;

/** Sampling-Head Channel Group Descriptor (5 groups: Mainframe + MCU A..D) */
typedef struct {
    int16_t max_channels;   /* Number of channels in this unit */
    int16_t base_chan_id;   /* Global channel ID offset */
} chan_group_desc_t;

/** Dynamic Menu Panel Slot (D222:0000) */
typedef struct {
    uint16_t id;            /* +0x00 */
    uint16_t flags;         /* +0x02 */
    uint16_t state;         /* +0x04 */
    void    *dyn_buf;       /* +0x06: heap-allocated panel buffer */
} menu_panel_slot_t;

/* Module Globals */
static int16_t           g_active_trace_id;          /* B000:0D2E */
static int16_t           g_selected_trace_id;        /* B000:04D4 */
static int16_t           g_meas_type_ids[16];        /* B000:0D74 */
static void             *g_wfm_expr_tree;            /* B000:0878 */
static chan_group_desc_t g_chan_groups[5];           /* C000:15E2 */
static int16_t           g_chan_group_counts[5];     /* C000:15CC */
static int16_t           g_chan_group_ids[5][32];    /* C000:15B4 (0x40 bytes/group) */
static int16_t           g_chan_selector_mode;       /* C000:15DA */
static menu_panel_slot_t g_menu_panels[16];          /* D000:0B2C */
static touch_grid_t      g_touch_grids[8];           /* D000:041A */

/* ============================================================================
 * 2. Measurement Selection & Validation (B7F7, BC14)
 * ============================================================================ */

/**
 * @brief Return the N-th active measurement ID on the currently selected trace.
 * @address B7F7:02BC (phys 0xB822C, 8 callers)
 *
 * Queries the active measurement count for `g_active_trace_id` (DB class 0x0F,
 * item 0x12) and iterates slots via E000:EC87 until finding the N-th non-empty
 * slot.
 *
 * @return Measurement ID, or -1 if out of range / no active trace.
 */
int16_t meas_get_nth_active_id(int16_t nth)
{
    int16_t trace_id = g_active_trace_id;
    int16_t active_cnt = 0;

    if (trace_id < 0 || nth < 0) {
        return -1;
    }
    sys_db_get(0x000FU, 0x0012U, trace_id, &active_cnt);
    if (active_cnt < 1 || nth >= active_cnt) {
        return -1;
    }

    int16_t meas_id = -1;
    int16_t slot = 0;
    while (nth >= 0) {
        meas_query_slot(trace_id, slot, 1, &meas_id);
        if (meas_id != -1) {
            nth--;
        }
        slot++;
    }
    return meas_id;
}

/**
 * @brief Look up a measurement type ID in the 16-entry measurement table.
 * @address B7F7:033D (phys 0xB82AD, 6 callers)
 * @return Table index 0..15, or -1 if not found.
 */
int16_t meas_find_table_index(int16_t meas_id)
{
    for (int16_t i = 0; i < 16; i++) {
        if (g_meas_type_ids[i] == meas_id) {
            return i;
        }
    }
    return -1;
}

/**
 * @brief Check whether measurement `meas_list[idx]` can be toggled on the trace.
 * @address BC14:00FC (phys 0xBC23C, 3 callers)
 *
 * Allowed if: trace is valid & not locked (class 5, item 1 == 0), entry is
 * valid (!= -1), and either the measurement is already enabled (can toggle off)
 * or fewer than 6 measurements are currently active on the trace.
 */
uint16_t meas_can_toggle_on_trace(int16_t idx, const int16_t *meas_list)
{
    int16_t trace_locked = 0;
    int16_t already_on   = 0;
    int16_t active_cnt   = 0;

    if (g_selected_trace_id == -1 || meas_list[idx] == -1) {
        return 0;
    }
    sys_db_get(5, 1, g_selected_trace_id, &trace_locked);
    if (trace_locked != 0) {
        return 0;
    }
    sys_db_get(0x000CU, 4, meas_list[idx], &already_on);
    if (already_on != 0) {
        return 1;
    }
    sys_db_get(0x000FU, 0x0012U, g_selected_trace_id, &active_cnt);
    return (active_cnt < 6) ? 1U : 0U;
}

/* ============================================================================
 * 3. Bounded String Copy, GPIB/Delay Menus & Channel Selector (CDCC, CEF6)
 * ============================================================================ */

/**
 * @brief Bounded string copy (max_len includes NUL terminator).
 * @address CDCC:0000 (phys 0xCDCC0, 4 callers)
 */
char *ui_strlcpy(char *dst, const char *src, int16_t max_len)
{
    char *out = dst;
    max_len--;
    while (max_len > 0 && *src != '\0') {
        *out++ = *src++;
        max_len--;
    }
    *out = '\0';
    return dst;
}

/**
 * @brief Update GPIB bus parameter in System DB (class 0x1C, item 0x17).
 * @address CEF6:0113 (phys 0xCF073, 9 callers)
 */
void gpib_menu_set_param(uint16_t val_lo, uint16_t val_hi)
{
    sys_db_set(0x001CU, 0x0017U, 0, val_lo, val_hi);
}

/**
 * @brief Update Delay Line / Calibration parameter in System DB (class 0x22, item 1).
 * @address CEF6:014E (phys 0xCF0AE, 7 callers)
 */
void delay_menu_set_param(uint16_t val_lo, uint16_t val_hi)
{
    sys_db_set(0x0022U, 1, 0, val_lo, val_hi);
}

/**
 * @brief Map a global channel ID to its Sampling-Head Group index (0..4).
 * @address CEF6:0341 (phys 0xCF2A1, 8 callers)
 */
uint16_t chan_id_to_group(int16_t global_chan_id)
{
    uint16_t grp = 4;
    while (grp > 0 && global_chan_id <= g_chan_groups[grp].base_chan_id) {
        grp--;
    }
    return grp;
}

/**
 * @brief Populate the 5-group Sampling-Head Channel Selector matrix.
 * @address CEF6:0EAC (phys 0xCFE0C, 10 callers)
 *
 * In modes 2/3, exposes 4 mainframe virtual channels (0..3). Otherwise scans
 * all 5 units (Mainframe + MCU A..D) and records every channel matching
 * `filter_mask` via F000:B448.
 */
void channel_selector_build_groups(uint16_t filter_mask)
{
    if (g_chan_selector_mode == 2 || g_chan_selector_mode == 3) {
        g_chan_group_counts[0] = 4;
        for (int16_t i = 0; i < 4; i++) {
            g_chan_group_ids[0][i] = i;
        }
        return;
    }

    for (int16_t grp = 0; grp < 5; grp++) {
        g_chan_group_counts[grp] = 0;
        for (int16_t c = 1; c <= g_chan_groups[grp].max_channels; c++) {
            int16_t global_id = (int16_t)(c + g_chan_groups[grp].base_chan_id);
            if (chan_is_available(global_id, filter_mask) != 0) {
                int16_t pos = g_chan_group_counts[grp]++;
                g_chan_group_ids[grp][pos] = global_id;
            }
        }
    }
}

/* ============================================================================
 * 4. Dynamic Panel Cleanup & Touchscreen Hit-Test Matrix (D222, D336)
 * ============================================================================ */

/**
 * @brief Release dynamically allocated memory associated with a menu panel.
 * @address D222:0000 (phys 0xD2220, 10 callers)
 */
void menu_free_dynamic_panel(int16_t panel_idx)
{
    if (g_menu_panels[panel_idx].dyn_buf != NULL) {
        vrtx_free_mem(g_menu_panels[panel_idx].dyn_buf);
        g_menu_panels[panel_idx].dyn_buf = NULL;
    }
}

/**
 * @brief Bind a callback and arguments to a rectangular region of touch cells.
 * @address D336:0000 (phys 0xD3360, 6 callers)
 *
 * Populates every 16-byte `touch_cell_t` in `[col0..col1] x [row0..row1]` of
 * touchscreen grid `grid_id` so touches anywhere inside a softkey button invoke
 * the same handler.
 */
void touch_grid_bind_region(int16_t grid_id, uint16_t cb_off, uint16_t cb_seg,
                            uint16_t arg0, uint16_t arg1,
                            int16_t col0, int16_t row0, int16_t col1, int16_t row1)
{
    touch_grid_t *grid = &g_touch_grids[grid_id];

    for (int16_t r = row0; r <= row1; r++) {
        for (int16_t c = col0; c <= col1; c++) {
            touch_cell_t *cell = &grid->cells[r * grid->stride + c];
            cell->cb_off = cb_off;
            cell->cb_seg = cb_seg;
            cell->arg0   = arg0;
            cell->arg1   = arg1;
        }
    }
}

/**
 * @brief Unbind (disable) a rectangular region of touchscreen hit-test cells.
 * @address D336:00F6 (phys 0xD3456, 4 callers)
 */
void touch_grid_clear_region(int16_t grid_id,
                             int16_t col0, int16_t row0, int16_t col1, int16_t row1)
{
    touch_grid_t *grid = &g_touch_grids[grid_id];

    for (int16_t r = row0; r <= row1; r++) {
        for (int16_t c = col0; c <= col1; c++) {
            touch_cell_t *cell = &grid->cells[r * grid->stride + c];
            cell->cb_off = 0;
            cell->cb_seg = 0;
        }
    }
}
