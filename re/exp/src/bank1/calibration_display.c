/**
 * @file calibration_display.c
 * @brief Tektronix 11801 Executive Processor — Bank 1 Display Panel Coordination,
 *        136-Entry Hardware/Calibration Feature Table & Module Revision Query.
 *
 * Physical ROM Regions:
 *   0x8AAD0 .. 0x8B26F (U620/U720): Display Panel Reconfiguration (8AAD:0000)
 *   0xB590B            (U612/U712): Operating hours / cal timer ("&%6.1fhrs")
 *   0xCF280 .. 0xD034F (U600/U700): Calibration & Display Scaling Helpers (CF28)
 *   0xD1940 .. 0xD1F5F (U600/U700): Class 43..46 — 136-Entry Hardware Feature &
 *                                   Calibration Descriptor Table (D194:0000..046C)
 *   0xD1F60 .. 0xD28FB (U600/U700): Hardware Module Firmware Revision Query &
 *                                   Verification (D1F6:0000, D1F6:029D, "%d.%02d")
 *   0xD28FC .. 0xDFFFF            : Unused ROM space (0xFF fill)
 *
 * Architecture: Intel 80286 Real Mode + VRTX/86 Rev. 3.04 RTOS.
 */

#include <stdint.h>
#include <stddef.h>
#include "../include/hw_regs.h"

/* ============================================================================
 * External Common ROM & Bank 1 Prototypes
 * ============================================================================ */
extern int16_t  ipc_recv(uint16_t qid, void *buf, ...);             /* F2EB:0000 (F2EB0) */
extern int16_t  ipc_send(uint16_t dest_q, const void *msg, ...);    /* F2EB:029D (F314D) */
extern void     display_lock_update(void);                          /* F1D1:0046 (F1D56) */
extern void     display_unlock_update(void);                        /* F1D1:006C (F1D7C) */
extern char    *sprintf_fmt(char *dst, const char *fmt, ...);       /* F8BE:0000 (F8BE0) */
extern void     memcpy_bytes(void *dst, const void *src, uint16_t n); /* F9A4:0000 (F9A40) */
extern void     strncpy_fixed(char *dst, const char *src, uint16_t n); /* F997:0001 (F9971) */
extern int16_t  strcmp_rom(const char *a, const char *b);           /* F818:0000 (F8180) */

extern void     ipc_send_display_sync(void);                        /* 847E:012C */
extern void     display_sync_state(void);                           /* 83AA:0211 */
extern void     ui_refresh_all_a(void);                             /* 8B27:002B */
extern void     ui_refresh_all_b(void);                             /* 8B27:00E9 */
extern void     param_class01_get(uint16_t obj, uint16_t attr, void *out); /* 9E98:0000 */
extern void     param_class02_get(uint16_t obj, uint16_t attr, void *out); /* A006:0000 */
extern void     param_class02_set(uint16_t obj, uint16_t attr, const void *in); /* A006:0255 */
extern void     param_class05_set(uint16_t obj, uint16_t attr, const void *in); /* 9CBA:0A91 */
extern void     param_class10_get(uint16_t obj, uint16_t attr, void *out); /* 9BE7:0000 */
extern void     param_class28_set(uint16_t obj, uint16_t attr, const void *in); /* A6B6:01D3 */
extern void     param_class35_set(uint16_t obj, uint16_t attr, const void *in); /* A927:0489 */
extern void     inst_state_begin_batch(void);                       /* A6B6:0BC3 */
extern void     inst_state_end_batch(void);                         /* A6B6:0AF5 */

/* ============================================================================
 * 1. Display Panel Reconfiguration Coordinator (8AAD:0000, phys 0x8AAD0)
 * ============================================================================
 * Atomically locks display updates, synchronizes Display Subsystem IPC 0xF00C,
 * resets active channel display attributes across all 8 waveform channels
 * (Classes 1, 2, 5, 10, 28, 35), and refreshes the front-panel UI.
 */
extern int16_t g_display_reconfig_busy; /* *piRam000806f0 */
extern int16_t g_active_channel_idx;    /* *piRam000806f4 */
extern int16_t g_batch_commit_flag;     /* *piRam000806fe */

void display_panel_reconfigure(void)
{
    int16_t  ch;
    int16_t  attr_idx;
    int16_t  cur_val;
    int16_t  state_val;
    uint16_t cursor_en;

    if (g_display_reconfig_busy == 1) {
        return;
    }

    display_lock_update();
    ipc_send_display_sync();
    inst_state_begin_batch();

    /* Reset active channel attributes (attr 10 -> 4, attrs 0x1C..0x23: 0xC -> 8) */
    ch = g_active_channel_idx;
    if (ch != -1) {
        int16_t mode_val = 4;
        int16_t reset_val = 8;
        param_class02_set((uint16_t)ch, 10U, &mode_val);
        for (attr_idx = 0; attr_idx < 8; attr_idx++) {
            param_class02_get((uint16_t)ch, (uint16_t)(attr_idx + 0x1C), &cur_val);
            if (cur_val == 0x0C) {
                param_class02_set((uint16_t)ch, (uint16_t)(attr_idx + 0x1C), &reset_val);
            }
        }
    }

    ui_refresh_all_a();
    ui_refresh_all_b();

    if (g_batch_commit_flag != 0) {
        inst_state_end_batch();
    }

    /* Reconcile all 8 waveform channels: Class 1 -> Class 2 / Class 10 -> Class 35 */
    for (ch = 0; ch < 8; ch++) {
        param_class01_get((uint16_t)ch, 1U, &cur_val);
        if (cur_val == 0) {
            uint16_t default_attr = 0U;
            param_class02_set((uint16_t)ch, 9U, &default_attr);
            param_class10_get((uint16_t)ch, 3U, &state_val);
            cursor_en = (state_val == 0) ? 1U : 0U;
            param_class35_set((uint16_t)ch, 0U, &cursor_en);
        }
    }

    display_unlock_update();
    display_sync_state();
}

/* ============================================================================
 * 2. 136-Entry Hardware & Calibration Descriptor Table (seg D194)
 * ============================================================================
 * Classes 43..46 in AAE8 dispatch to D194. The table holds 136 entries
 * (indices 0 .. 0x87), each carrying a 6-byte revision/tag string and a
 * 16-bit capability bitmask used for hardware option & calibration checks.
 */
#define HW_DESC_TABLE_LEN       136     /* 0x00 .. 0x87 */
#define HW_DESC_STR_LEN         6U

typedef struct {
    uint16_t flags_mask;    /* +0x00: Hardware/calibration capability bitmask */
    char     rev_str[6];    /* +0x02: 6-byte revision/ID string (e.g. "01.02") */
} hw_desc_entry_t;

extern const hw_desc_entry_t g_hw_desc_table[HW_DESC_TABLE_LEN];

/* D194:0000 (phys 0xD1940, calls=4) — Copy 6-byte hardware/cal revision tag */
void hw_desc_get_rev_string(int16_t idx, char *out_buf)
{
    if (idx >= 0 && idx < HW_DESC_TABLE_LEN) {
        strncpy_fixed(out_buf, g_hw_desc_table[idx].rev_str, HW_DESC_STR_LEN);
    }
}

/* D194:046C (phys 0xD1DAC, calls=1) — Iterate entries matching capability bitmask */
int16_t hw_desc_find_next_by_mask(const uint16_t *mask_ptr, int16_t *cursor)
{
    uint16_t mask = *mask_ptr;
    int16_t  idx  = *cursor;

    while (idx < HW_DESC_TABLE_LEN) {
        if ((mask & g_hw_desc_table[idx].flags_mask) != 0U) {
            *cursor = (int16_t)(idx + 1);
            return idx;
        }
        idx++;
    }

    *cursor = 0;
    return -1;
}

/* ============================================================================
 * 3. Hardware Module Firmware Revision Query & Verification (seg D1F6)
 * ============================================================================
 * Queries the Timebase/Hardware Controller (IPC 0xF00D) using opcodes:
 *   0x62 (98): Query Executive / Mainframe base firmware version
 *   0x63 (99): Query per-slot hardware module revision (34 slots, 0..0x21)
 * Formats each installed module ('Y' in presence map) as "%d.%02d" (0xD22D6)
 * and verifies against expected calibration/firmware compatibility strings.
 */
#define IPC_DEST_HW_REV_CTRL    0xF00DU
#define IPC_CMD_QUERY_BASE_REV  0x0062U
#define IPC_CMD_QUERY_MOD_REV   0x0063U
#define HW_MAX_MODULES          34      /* 0x22 hardware/plug-in slots */

static const char STR_FMT_FW_VERSION[]  = "%d.%02d";    /* 0xD22D6 */
static const char STR_FMT_CAL_HOURS[]   = "&%6.1fhrs";  /* 0xB590B */

extern uint16_t g_rev_reply_queue;              /* *puRam000d035a */
extern char     g_module_present[HW_MAX_MODULES]; /* iRam000d035e ('Y'=present) */
extern const char *g_expected_rev_base;         /* *piRam000d036a */
extern const char *g_expected_rev_aux;          /* *piRam000d036e */
extern const char *g_expected_rev_mod;          /* *piRam000d0372 */

extern void cal_commit_rev_line(uint16_t row_idx, const char *rev_str); /* D18C:003E */

/* D1F6:0000 (phys 0xD1F60, calls=1) — Query & format all installed module revisions */
int16_t cal_query_module_revisions(void)
{
    uint16_t req[3];
    uint16_t rsp[3];
    char     fmt_buf[26];
    int16_t  mod_idx;
    int16_t  installed_count = 0;
    int16_t  panel_height;

    /* 1. Query mainframe base firmware revision (opcode 0x62) */
    req[0] = IPC_CMD_QUERY_BASE_REV;
    req[1] = g_rev_reply_queue;
    ipc_send(IPC_DEST_HW_REV_CTRL, req);
    while (ipc_recv(g_rev_reply_queue, rsp) == 0) { /* wait for reply */ }
    sprintf_fmt(fmt_buf, STR_FMT_FW_VERSION, rsp[0], rsp[1]);
    cal_commit_rev_line(0U, fmt_buf);

    /* 2. Query all 34 hardware/sampling-head/plug-in slots marked 'Y' (opcode 0x63) */
    req[0] = IPC_CMD_QUERY_MOD_REV;
    req[1] = g_rev_reply_queue;
    for (mod_idx = 0; mod_idx < HW_MAX_MODULES; mod_idx++) {
        if (g_module_present[mod_idx] == 'Y') {
            installed_count++;
            req[2] = (uint16_t)(mod_idx * 4);
            ipc_send(IPC_DEST_HW_REV_CTRL, req);
            while (ipc_recv(g_rev_reply_queue, rsp) == 0) { /* wait */ }
            sprintf_fmt(fmt_buf, STR_FMT_FW_VERSION, rsp[0], rsp[1]);
            cal_commit_rev_line((uint16_t)installed_count, fmt_buf);
        }
    }

    /* 3. Compute revision table display height: clamp(count * 16 - 12, 32, 450) */
    panel_height = (int16_t)(installed_count * 16 - 12);
    if (panel_height < 32) {
        panel_height = 32;
    } else if (panel_height > 450) {
        panel_height = 450;
    }

    return panel_height;
}

/* D1F6:029D (phys 0xD21FD, calls=1) — Verify installed module revisions match table */
uint16_t cal_verify_module_revisions(void)
{
    char    rev_buf[6];
    int16_t mod_idx;

    hw_desc_get_rev_string(0, rev_buf);
    if (strcmp_rom(rev_buf, g_expected_rev_base) != 0) {
        return 0U;
    }

    hw_desc_get_rev_string(0x23, rev_buf);
    if (strcmp_rom(rev_buf, g_expected_rev_aux) != 0) {
        return 0U;
    }

    for (mod_idx = 0; mod_idx < HW_MAX_MODULES; mod_idx++) {
        if (g_module_present[mod_idx] == 'Y') {
            hw_desc_get_rev_string(mod_idx, rev_buf);
            if (strcmp_rom(rev_buf, g_expected_rev_mod) != 0) {
                return 0U;
            }
        }
    }

    return 1U;
}

/* Format operating hours / warm-up calibration timer string ("&%6.1fhrs") */
char *cal_format_operating_hours(char *dst, double hours)
{
    return sprintf_fmt(dst, STR_FMT_CAL_HOURS, hours);
}

/* ==================== FULL-COVERAGE BANK 1 DECOMPILATION ==================== */
#include "bank1_internal.h"

/* ============================================================================
 * 8AAD:022E (phys 0x8ACFE..0x8AEC5, size=456B)
 * Executive command opcode 9 handler: Display panel reconfiguration coordinator (ipc_send)
 * ============================================================================ */
uint16_t exec_cmd_009_disp_panel_ipc_send(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t rec_off = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8AADU;
    (void)cur_val; (void)slot_idx; (void)status; (void)data_reg;
    status = (uint16_t)(0x2U);
    slot_idx = (uint16_t)(0x1U);
    cur_val = (uint16_t)(0x0U);
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0144U));
    if ((acc) != (0x2U)) { goto L_0254; }
    goto L_03f0;
L_0254:;
    acc = meas_db_process_3(0x1U);
    if ((acc) != (0x1U)) { goto L_027d; }
    acc = rom_report_instrument_error(5U, 0x126U, acc, 0U, acc, 0xFFFFU);
    goto L_03f0;
L_027d:;
    acc = meas_db_coord(frame_bp - 0xe, 0x1130U, frame_bp - 0x10, 0x1130U, frame_bp - 0x12, 0x1130U);
    acc = rom_ipc_send(5U, 0xF00CU, 0x780U, 0x8AADU, 0x14U, 0x1U);
    acc = rom_display_lock_update(0U);
    acc = call_bank1_api(0x847EU, 0x012CU, msg_off, msg_seg, 0U, 0U); /* ipc_send_display_sync */
    acc = ui_panel_ipc_send();
    acc = rom_ipc_send(5U, 0xF00CU, 0x776U, 0x8AADU, 0xAU, 0x1U);
    acc = rom_ipc_send(5U, 0xF00CU, 0x738U, 0x8AADU, 0x3EU, 0x1U);
    acc = (uint16_t)(mem_rd16(0x2658U, 0x0000U));
    tmp_val = (uint16_t)(acc);
    inst_state_begin_batch();
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    step_cnt = (uint16_t)(acc);
    limit_val = (uint16_t)(0x0U);
L_0315:;
    if ((int16_t)(limit_val) > (int16_t)(0x7U)) { goto L_0358; }
    acc = (uint16_t)(limit_val);
    if ((acc) == (step_cnt)) { goto L_0339; }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8AADU, (uint16_t)(0x706))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x8AADU, (uint16_t)(0x702))));
    data_seg = (uint16_t)(mem_rd16(0x8AADU, (uint16_t)(0x704)));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg))) != (0x0U)) { goto L_033f; }
L_0339:;
    acc = (uint16_t)(frame_bp - 4);
    goto L_0343;
L_033f:;
    acc = (uint16_t)(frame_bp - 2);
L_0343:;
    acc = param_channel_cfg_set(limit_val, 0x9U, acc, 0U);
    limit_val = (uint16_t)((limit_val) + 1U);
    goto L_0315;
L_0358:;
    acc = param_inst_master_set(0U, 0x1U, 0x796U, 0x8AADU);
    acc = param_inst_master_set(acc, 0U, frame_bp - 6, 0x1130U);
    acc = param_scale_a_set(acc, 0U, frame_bp - 0xc, 0x1130U);
    if ((step_cnt) == (0xFFFFU)) { goto L_03a7; }
    acc = param_cursor_cfg_set(step_cnt, 0U, frame_bp - 6, 0x1130U);
L_03a7:;
    acc = ui_status_process(0x1U);
    limit_val = (uint16_t)(acc);
    acc = param_scale_a_set(0x1U, 0U, frame_bp - 0xa, 0x1130U);
    if ((tmp_val) == (0x0U)) { goto L_03d5; }
    inst_state_end_batch();
L_03d5:;
    acc = rom_display_unlock_update(0U);
    display_sync_state();
    acc = meas_db_process_2(attr_val, flags, rec_off);
L_03f0:;
    return acc;
}

/* ============================================================================
 * 8AAD:03F6 (phys 0x8AEC6..0x8AF0B, size=70B)
 * Executive command opcode 64 handler: Display panel reconfiguration coordinator (process)
 * ============================================================================ */
uint16_t exec_cmd_064_disp_panel_process(void)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, data_seg = 0x8AADU;
    (void)slot_idx; (void)data_reg;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    status = (uint16_t)(acc);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8AADU, (uint16_t)(0x706))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x8AADU, (uint16_t)(0x702))));
    data_seg = (uint16_t)(mem_rd16(0x8AADU, (uint16_t)(0x704)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0x1U)) { goto L_0424; }
    acc = (uint16_t)((acc) - (acc));
    goto L_0427;
L_0424:;
    acc = (uint16_t)(0x1U);
L_0427:;
    slot_idx = (uint16_t)(acc);
    acc = disp_panel_coord(status, acc);
    return acc;
}

/* ============================================================================
 * 8AAD:043C (phys 0x8AF0C..0x8AF2A, size=31B)
 * Executive command opcode 65 handler: Display panel reconfiguration coordinator (get_state)
 * ============================================================================ */
uint16_t exec_cmd_065_disp_panel_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8AADU;
    (void)msg_off; (void)msg_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    acc = (uint16_t)((acc) - 1U);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(acc));
    acc = disp_panel_coord(acc, mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    return acc;
}

/* ============================================================================
 * 8AAD:045B (phys 0x8AF2B..0x8B10C, size=482B)
 * Display panel reconfiguration coordinator: coord
 * ============================================================================ */
uint16_t disp_panel_coord(uint16_t win_id, uint16_t elem_id)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8AADU;
    (void)cur_val; (void)slot_idx; (void)status; (void)data_reg;
    limit_val = (uint16_t)(0x1U);
    if ((int16_t)(win_id) < (int16_t)(0x0U)) { goto L_0474; }
    if ((int16_t)(win_id) <= (int16_t)(0x7U)) { goto L_048c; }
L_0474:;
    acc = (uint16_t)(0xFBU);
L_0480:;
    acc = rom_report_instrument_error(1U, acc);
    goto L_0637;
L_048c:;
    acc = param_wfm_attr_get(win_id, 0x1U, frame_bp - 0xa, 0x1130U);
    if ((limit_val) != (0x1U)) { goto L_04b4; }
    acc = (uint16_t)(0x10DU);
    goto L_0480;
L_04b4:;
    acc = meas_db_coord(frame_bp - 0xc, 0x1130U, frame_bp - 0xe, 0x1130U, frame_bp - 0x10, 0x1130U);
    acc = rom_display_lock_update(0U);
    if ((elem_id) != (0x1U)) { goto L_04e2; }
    status = (uint16_t)(0x2U);
    tmp_val = (uint16_t)(0x0U);
    goto L_04ec;
L_04e2:;
    status = (uint16_t)(0x1U);
    tmp_val = (uint16_t)(0x1U);
L_04ec:;
    dst_reg = (uint16_t)(0x0158U);
    data_seg = 0x3C00U;
    acc = (uint16_t)(win_id);
    if ((acc) != (mem_rd16(0x3C00U, 0x0158U))) { goto L_0575; }
    dst_reg = (uint16_t)(0x0142U);
    data_seg = 0x3C00U;
    acc = (uint16_t)(tmp_val);
    if ((acc) != (mem_rd16(0x3C00U, 0x0142U))) { goto L_0575; }
    acc = (uint16_t)(elem_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8AADU, (uint16_t)(0x6fc))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x8AADU, (uint16_t)(0x6f8))));
    data_seg = (uint16_t)(mem_rd16(0x8AADU, (uint16_t)(0x6fa)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    slot_idx = (uint16_t)(acc);
    acc = param_inst_master_set(acc, 0U, frame_bp + 0xc, 0x1130U);
    acc = param_cursor_cfg_set(win_id, 0U, frame_bp + 0xc, 0x1130U);
    acc = param_scale_a_set(elem_id, 0U, frame_bp + 0xa, 0x1130U);
L_0551:;
    acc = ui_status_process(tmp_val);
    cur_val = (uint16_t)(acc);
L_056d:;
    acc = param_scale_a_set(0U, 0U, 0U, 0U);
    goto L_05f9;
L_0575:;
    acc = (uint16_t)(tmp_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8AADU, (uint16_t)(0x6fc))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x8AADU, (uint16_t)(0x6f8))));
    data_seg = (uint16_t)(mem_rd16(0x8AADU, (uint16_t)(0x6fa)));
    acc = (uint16_t)(win_id);
    if ((acc) != (mem_rd16(data_seg, (uint16_t)(dst_reg)))) { goto L_05ae; }
    dst_reg = (uint16_t)(0x0142U);
    data_seg = 0x3C00U;
    acc = (uint16_t)(tmp_val);
    if ((acc) == (mem_rd16(0x3C00U, 0x0142U))) { goto L_05ae; }
    acc = param_cursor_cfg_set(win_id, 0U, frame_bp + 0xc, 0x1130U);
    goto L_0551;
L_05ae:;
    acc = (uint16_t)(elem_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8AADU, (uint16_t)(0x6fc))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x8AADU, (uint16_t)(0x6f8))));
    data_seg = (uint16_t)(mem_rd16(0x8AADU, (uint16_t)(0x6fa)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0xFFFFU)) { goto L_05e9; }
    acc = param_cursor_cfg_set(win_id, 0U, frame_bp + 0xc, 0x1130U);
    goto L_056d;
L_05e9:;
    acc = param_cursor_cfg_set(win_id, 0U, frame_bp + 0xc, 0x1130U);
L_05f9:;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0144U));
    if ((acc) != (0x2U)) { goto L_061c; }
    acc = param_channel_cfg_set(win_id, 0x9U, frame_bp - 2, 0x1130U);
L_061c:;
    acc = rom_display_unlock_update(0U);
    acc = meas_db_process_2(step_cnt, attr_val, flags);
    display_sync_state();
L_0637:;
    return acc;
}

/* ============================================================================
 * 8AAD:063D (phys 0x8B10D..0x8B1BE, size=178B)
 * Display panel reconfiguration coordinator: ipc_send
 * ============================================================================ */
uint16_t disp_panel_ipc_send(void)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)slot_idx; (void)status;
    status = (uint16_t)(0xFFFFU);
    slot_idx = (uint16_t)(0x1U);
    acc = param_scale_a_set(0x1U, 0U, frame_bp - 2, 0x1130U);
    acc = param_scale_a_set(acc, 0U, frame_bp - 2, 0x1130U);
    acc = param_inst_master_set(acc, 0U, frame_bp - 4, 0x1130U);
    acc = param_inst_master_set(0U, 0x1U, 0x794U, 0x8AADU);
    acc = param_inst_master_set(0U, 0xBU, frame_bp - 2, 0x1130U);
    cur_val = (uint16_t)(0x0U);
L_06b2:;
    if ((int16_t)(cur_val) > (int16_t)(0x7U)) { goto L_06d0; }
    acc = param_cursor_cfg_set(cur_val, 0U, frame_bp - 4, 0x1130U);
    cur_val = (uint16_t)((cur_val) + 1U);
    goto L_06b2;
L_06d0:;
    acc = rom_ipc_send(5U, 0xF00CU, 0x70CU, 0x8AADU, 0x2CU, 0x1U);
    return acc;
}

/* ============================================================================
 * CF28:0000 (phys 0xCF280..0xCF2EF, size=112B)
 * Calibration display scaling engine: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t cal_scale_dispatch(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)fp_tmp;
    acc = param_inst_master_get(0U, 0x2AU, frame_bp - 4, 0x1130U);
    acc = (uint16_t)(scale_idx);
    acc = (uint16_t)((acc) - (0x4U));
    if ((uint16_t)(acc) > (uint16_t)(0x5U)) { goto L_0056; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_003c;
    case 1U: goto L_004c;
    case 2U: goto L_0056;
    case 3U: goto L_0056;
    case 4U: goto L_0056;
    case 5U: goto L_0044;
    default: break;
    }
L_003c:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xCF28U, (uint16_t)(0x650)));
    goto L_0052;
L_0044:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xCF28U, (uint16_t)(0x658)));
    goto L_0052;
L_004c:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xCF28U, (uint16_t)(0x660)));
L_0052:;
    fp_val = (fp_acc);
L_0056:;
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) * fp_val);
    fp_scale = (fp_acc);
    fp_acc = (double)(int16_t)(wfm_id);
    fp_acc = ((double)(int16_t)(wfm_id) / fp_scale);
    return acc;
}

/* ============================================================================
 * CF28:0070 (phys 0xCF2F0..0xCF357, size=104B)
 * Calibration display scaling engine: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t cal_scale_dispatch_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)fp_tmp;
    acc = param_inst_master_get(0U, 0x2AU, frame_bp - 4, 0x1130U);
    acc = (uint16_t)(scale_idx);
    acc = (uint16_t)((acc) - (0x4U));
    if ((uint16_t)(acc) > (uint16_t)(0x5U)) { goto L_00c6; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_00ac;
    case 1U: goto L_00bc;
    case 2U: goto L_00c6;
    case 3U: goto L_00c6;
    case 4U: goto L_00c6;
    case 5U: goto L_00b4;
    default: break;
    }
L_00ac:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xCF28U, (uint16_t)(0x650)));
    goto L_00c2;
L_00b4:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xCF28U, (uint16_t)(0x658)));
    goto L_00c2;
L_00bc:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xCF28U, (uint16_t)(0x660)));
L_00c2:;
    fp_val = (fp_acc);
L_00c6:;
    fp_acc = (double)(int16_t)(wfm_id);
    fp_acc = ((double)(int16_t)(wfm_id) * fp_val);
    fp_acc = (fp_acc * (double)(int16_t)(status));
    return acc;
}

/* ============================================================================
 * CF28:00D8 (phys 0xCF358..0xCF3A1, size=74B)
 * Calibration display scaling engine: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t cal_scale_fpu_scale(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)fp_tmp;
    acc = param_inst_master_get(0U, 0x2BU, frame_bp - 4, 0x1130U);
    acc = param_cursor_cfg_get(scale_idx, 0x2CU, frame_bp - 8, 0x1130U);
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) * (double)(int16_t)(slot_idx));
    fp_val = (fp_acc);
    fp_acc = (double)(int16_t)(wfm_id);
    fp_acc = ((double)(int16_t)(wfm_id) / fp_val);
    return acc;
}

/* ============================================================================
 * CF28:0122 (phys 0xCF3A2..0xCF3EB, size=74B)
 * Calibration display scaling engine: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t cal_scale_fpu_scale_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)fp_tmp;
    acc = param_inst_master_get(0U, 0x2BU, frame_bp - 4, 0x1130U);
    acc = param_wfm_store_get(scale_idx, 0x14U, frame_bp - 8, 0x1130U);
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) * (double)(int16_t)(slot_idx));
    fp_val = (fp_acc);
    fp_acc = (double)(int16_t)(wfm_id);
    fp_acc = ((double)(int16_t)(wfm_id) / fp_val);
    return acc;
}

/* ============================================================================
 * CF28:016C (phys 0xCF3EC..0xCF42D, size=66B)
 * Calibration display scaling engine: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t cal_scale_fpu_scale_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)fp_tmp;
    acc = param_inst_master_get(0U, 0x2BU, frame_bp - 4, 0x1130U);
    acc = param_cursor_cfg_get(scale_idx, 0x2CU, frame_bp - 8, 0x1130U);
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) * (double)(int16_t)(slot_idx));
    fp_acc = (fp_acc * (double)(int16_t)(wfm_id));
    return acc;
}

/* ============================================================================
 * CF28:01AE (phys 0xCF42E..0xCF45B, size=46B)
 * Calibration display scaling engine: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t cal_scale_fpu_scale_4(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags, uint16_t aux_val)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)mode; (void)flags; (void)aux_val; (void)fp_tmp;
    acc = param_inst_master_get(0U, 0x2BU, frame_bp - 4, 0x1130U);
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) * (double)(int16_t)(scale_idx));
    fp_acc = (fp_acc * (double)(int16_t)(wfm_id));
    return acc;
}

/* ============================================================================
 * CF28:01DC (phys 0xCF45C..0xCF4BD, size=98B)
 * Calibration display scaling engine: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t cal_scale_fpu_scale_5(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    uint16_t cur_val = 0U;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)fp_tmp;
    acc = param_inst_master_get(0U, 0x2BU, frame_bp - 0xc, 0x1130U);
    acc = param_cursor_cfg_get(scale_idx, 0x2AU, frame_bp - 4, 0x1130U);
    acc = param_cursor_cfg_get(scale_idx, 0x2CU, frame_bp - 8, 0x1130U);
    fp_acc = (double)(int16_t)(cur_val);
    fp_acc = ((double)(int16_t)(cur_val) * (double)(int16_t)(slot_idx));
    fp_val = (fp_acc);
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) + (double)(int16_t)(wfm_id));
    fp_acc = (fp_acc * fp_val);
    return acc;
}

/* ============================================================================
 * CF28:023E (phys 0xCF4BE..0xCF4F7, size=58B)
 * Calibration display scaling engine: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t cal_scale_fpu_scale_6(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)fp_tmp;
    acc = param_inst_master_get(0U, 0x2BU, frame_bp - 4, 0x1130U);
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) * (double)(int16_t)(scale_idx));
    fp_val = (fp_acc);
    fp_acc = (double)(int16_t)(wfm_id);
    fp_acc = ((double)(int16_t)(wfm_id) + mem_fpu_rd64_bits(mem_rd64(0x1130U, (uint16_t)(frame_bp + 0x1a))));
    fp_acc = (fp_acc * fp_val);
    return acc;
}

/* ============================================================================
 * CF28:0278 (phys 0xCF4F8..0xCF559, size=98B)
 * Calibration display scaling engine: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t cal_scale_fpu_scale_7(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    uint16_t cur_val = 0U;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)fp_tmp;
    acc = param_inst_master_get(0U, 0x2BU, frame_bp - 0xc, 0x1130U);
    acc = param_cursor_cfg_get(scale_idx, 0x2AU, frame_bp - 4, 0x1130U);
    acc = param_cursor_cfg_get(scale_idx, 0x2CU, frame_bp - 8, 0x1130U);
    fp_acc = (double)(int16_t)(cur_val);
    fp_acc = ((double)(int16_t)(cur_val) * (double)(int16_t)(slot_idx));
    fp_val = (fp_acc);
    fp_acc = (double)(int16_t)(wfm_id);
    fp_acc = ((double)(int16_t)(wfm_id) / fp_val);
    fp_acc = (fp_acc - (double)(int16_t)(status));
    return acc;
}

/* ============================================================================
 * CF28:02DA (phys 0xCF55A..0xCF5BB, size=98B)
 * Calibration display scaling engine: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t cal_scale_fpu_scale_8(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    uint16_t cur_val = 0U;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)fp_tmp;
    acc = param_inst_master_get(0U, 0x2BU, frame_bp - 0xc, 0x1130U);
    acc = param_wfm_store_get(scale_idx, 0x13U, frame_bp - 4, 0x1130U);
    acc = param_wfm_store_get(scale_idx, 0x14U, frame_bp - 8, 0x1130U);
    fp_acc = (double)(int16_t)(cur_val);
    fp_acc = ((double)(int16_t)(cur_val) * (double)(int16_t)(slot_idx));
    fp_val = (fp_acc);
    fp_acc = (double)(int16_t)(wfm_id);
    fp_acc = ((double)(int16_t)(wfm_id) / fp_val);
    fp_acc = (fp_acc - (double)(int16_t)(status));
    return acc;
}

/* ============================================================================
 * CF28:033C (phys 0xCF5BC..0xCF5FD, size=66B)
 * Calibration display scaling engine: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t cal_scale_fpu_calc(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)fp_acc; (void)fp_tmp;
    acc = param_inst_master_get(0U, 0x29U, frame_bp - 2, 0x1130U);
    if ((status) != (0x3U)) { goto L_0374; }
    fp_acc = (double)(int16_t)(wfm_id);
    acc = rom_fpu_check_exception(2U, scale_idx, acc);
    acc = cal_scale_fpu_scale_3(0U, 0U, 0U, 0U, 0U);
    wfm_id = (uint16_t)(int16_t)((double)(int16_t)(wfm_id));
L_0374:;
    fp_acc = (double)(int16_t)(wfm_id);
    return acc;
}

/* ============================================================================
 * CF28:037E (phys 0xCF5FE..0xCF621, size=36B)
 * Calibration display scaling engine: get_state
 * ============================================================================ */
uint16_t cal_scale_get_state(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)wfm_id; (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)scale_idx; (void)cmp_lhs; (void)cmp_rhs;
    acc = param_inst_master_get(0U, 0x29U, frame_bp - 2, 0x1130U);
    cmp_lhs = (uint16_t)(status); cmp_rhs = (uint16_t)(0x3U);
    return acc;
}

/* ============================================================================
 * CEF6:06C2 (phys 0xCF622..0xCF63F, size=30B)
 * Calibration auxiliary helper: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t cal_aux_fpu_calc(uint16_t wfm_id)
{
    uint16_t acc = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_acc; (void)fp_tmp;
    fp_acc = (double)(int16_t)(wfm_id);
    acc = rom_fpu_check_exception(0U);
    acc = cal_scale_fpu_scale(0U, 0U, 0U, 0U, 0U);
    wfm_id = (uint16_t)(int16_t)((double)(int16_t)(wfm_id));
    fp_acc = (double)(int16_t)(wfm_id);
    return acc;
}

/* ============================================================================
 * CF28:03C0 (phys 0xCF640..0xCF681, size=66B)
 * Calibration display scaling engine: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t cal_scale_fpu_calc_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)fp_acc; (void)fp_tmp;
    acc = param_inst_master_get(0U, 0x29U, frame_bp - 2, 0x1130U);
    if ((status) != (0x3U)) { goto L_03f8; }
    fp_acc = (double)(int16_t)(wfm_id);
    acc = rom_fpu_check_exception(2U, scale_idx, acc);
    acc = cal_scale_fpu_scale_2(0U, 0U, 0U, 0U, 0U);
    wfm_id = (uint16_t)(int16_t)((double)(int16_t)(wfm_id));
L_03f8:;
    fp_acc = (double)(int16_t)(wfm_id);
    return acc;
}

/* ============================================================================
 * CF28:0402 (phys 0xCF682..0xCF6C3, size=66B)
 * Calibration display scaling engine: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t cal_scale_fpu_calc_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)fp_acc; (void)fp_tmp;
    acc = param_inst_master_get(0U, 0x28U, frame_bp - 2, 0x1130U);
    if ((status) == (0x7U)) { goto L_043a; }
    fp_acc = (double)(int16_t)(wfm_id);
    acc = rom_fpu_check_exception(2U, status, acc);
    acc = cal_scale_dispatch(0U, 0U, 0U, 0U, 0U);
    wfm_id = (uint16_t)(int16_t)((double)(int16_t)(wfm_id));
L_043a:;
    fp_acc = (double)(int16_t)(wfm_id);
    return acc;
}

/* ============================================================================
 * CF28:0444 (phys 0xCF6C4..0xCF705, size=66B)
 * Calibration display scaling engine: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t cal_scale_fpu_calc_4(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)fp_acc; (void)fp_tmp;
    acc = param_inst_master_get(0U, 0x28U, frame_bp - 2, 0x1130U);
    if ((status) == (0x7U)) { goto L_047c; }
    fp_acc = (double)(int16_t)(wfm_id);
    acc = rom_fpu_check_exception(2U, status, acc);
    acc = cal_scale_dispatch_2(0U, 0U, 0U, 0U, 0U);
    wfm_id = (uint16_t)(int16_t)((double)(int16_t)(wfm_id));
L_047c:;
    fp_acc = (double)(int16_t)(wfm_id);
    return acc;
}

/* ============================================================================
 * CF28:0486 (phys 0xCF706..0xCF747, size=66B)
 * Calibration display scaling engine: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t cal_scale_fpu_calc_5(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)fp_acc; (void)fp_tmp;
    acc = param_inst_master_get(0U, 0x29U, frame_bp - 2, 0x1130U);
    if ((status) != (0x3U)) { goto L_04be; }
    fp_acc = (double)(int16_t)(wfm_id);
    acc = rom_fpu_check_exception(2U, scale_idx, acc);
    acc = cal_scale_fpu_scale_5(0U, 0U, 0U, 0U, 0U);
    wfm_id = (uint16_t)(int16_t)((double)(int16_t)(wfm_id));
L_04be:;
    fp_acc = (double)(int16_t)(wfm_id);
    return acc;
}

/* ============================================================================
 * CF28:04C8 (phys 0xCF748..0xCF789, size=66B)
 * Calibration display scaling engine: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t cal_scale_fpu_calc_6(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)fp_acc; (void)fp_tmp;
    acc = param_inst_master_get(0U, 0x29U, frame_bp - 2, 0x1130U);
    if ((status) != (0x3U)) { goto L_0500; }
    fp_acc = (double)(int16_t)(wfm_id);
    acc = rom_fpu_check_exception(2U, scale_idx, acc);
    acc = cal_scale_fpu_scale_7(0U, 0U, 0U, 0U, 0U);
    wfm_id = (uint16_t)(int16_t)((double)(int16_t)(wfm_id));
L_0500:;
    fp_acc = (double)(int16_t)(wfm_id);
    return acc;
}

/* ============================================================================
 * CF28:050A (phys 0xCF78A..0xCF7CB, size=66B)
 * Calibration display scaling engine: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t cal_scale_fpu_calc_7(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)fp_acc; (void)fp_tmp;
    acc = param_inst_master_get(0U, 0x29U, frame_bp - 2, 0x1130U);
    if ((status) != (0x3U)) { goto L_0542; }
    fp_acc = (double)(int16_t)(wfm_id);
    acc = rom_fpu_check_exception(2U, scale_idx, acc);
    acc = cal_scale_fpu_scale_8(0U, 0U, 0U, 0U, 0U);
    wfm_id = (uint16_t)(int16_t)((double)(int16_t)(wfm_id));
L_0542:;
    fp_acc = (double)(int16_t)(wfm_id);
    return acc;
}

/* ============================================================================
 * CF28:054C (phys 0xCF7CC..0xCF84D, size=130B)
 * Calibration display scaling engine: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t cal_scale_fpu_scale_9(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    uint16_t cur_val = 0U;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)fp_tmp;
    acc = param_inst_master_get(0U, 0x29U, frame_bp - 2, 0x1130U);
    if ((status) != (0x3U)) { goto L_05c4; }
    acc = param_inst_master_get(0U, 0x2BU, frame_bp - 0xe, 0x1130U);
    acc = param_cursor_cfg_get(scale_idx, 0x2AU, frame_bp - 6, 0x1130U);
    acc = param_cursor_cfg_get(scale_idx, 0x2CU, frame_bp - 0xa, 0x1130U);
    fp_acc = (double)(int16_t)(tmp_val);
    fp_acc = ((double)(int16_t)(tmp_val) * (double)(int16_t)(cur_val));
    fp_val = (fp_acc);
    fp_acc = (double)(int16_t)(slot_idx);
    fp_acc = ((double)(int16_t)(slot_idx) + (double)(int16_t)(wfm_id));
    fp_acc = (fp_acc * fp_val);
    goto L_05c8;
L_05c4:;
    fp_acc = (double)(int16_t)(wfm_id);
L_05c8:;
    return acc;
}

/* ============================================================================
 * CF28:05CE (phys 0xCF84E..0xCF8CF, size=130B)
 * Calibration display scaling engine: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t cal_scale_fpu_scale_10(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    uint16_t cur_val = 0U;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)fp_tmp;
    acc = param_inst_master_get(0U, 0x29U, frame_bp - 2, 0x1130U);
    if ((status) != (0x3U)) { goto L_0646; }
    acc = param_inst_master_get(0U, 0x2BU, frame_bp - 0xe, 0x1130U);
    acc = param_cursor_cfg_get(scale_idx, 0x2AU, frame_bp - 6, 0x1130U);
    acc = param_cursor_cfg_get(scale_idx, 0x2CU, frame_bp - 0xa, 0x1130U);
    fp_acc = (double)(int16_t)(tmp_val);
    fp_acc = ((double)(int16_t)(tmp_val) * (double)(int16_t)(cur_val));
    fp_val = (fp_acc);
    fp_acc = (double)(int16_t)(wfm_id);
    fp_acc = ((double)(int16_t)(wfm_id) / fp_val);
    fp_acc = (fp_acc - (double)(int16_t)(slot_idx));
    goto L_064a;
L_0646:;
    fp_acc = (double)(int16_t)(wfm_id);
L_064a:;
    return acc;
}

/* ============================================================================
 * CF8F:0000 (phys 0xCF8F0..0xCF9E1, size=242B)
 * Executive command opcode 324 handler: Calibration offset & gain adjuster (fpu_scale)
 * ============================================================================ */
uint16_t exec_cmd_324_cal_offset_fpu_scale(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCF8FU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    tmp_val = (uint16_t)(acc);
    acc = param_inst_master_get(0U, 0x2AU, frame_bp - 0xa, 0x1130U);
    fp_acc = (double)(int16_t)(cur_val);
    cmp_lhs = (((double)(int16_t)(cur_val)) < (mem_fpu_rd64_bits(mem_rd64(0xCF8FU, (uint16_t)(0x1e0))))) ? 0U : ((((double)(int16_t)(cur_val)) > (mem_fpu_rd64_bits(mem_rd64(0xCF8FU, (uint16_t)(0x1e0))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) > (uint16_t)(cmp_rhs)) { goto L_003f; }
    if ((int16_t)(tmp_val) >= (int16_t)(0x0U)) { goto L_003f; }
    goto L_00ec;
L_003f:;
    fp_acc = (double)(int16_t)(cur_val);
    cmp_lhs = (((double)(int16_t)(cur_val)) < (mem_fpu_rd64_bits(mem_rd64(0xCF8FU, (uint16_t)(0x1e8))))) ? 0U : ((((double)(int16_t)(cur_val)) > (mem_fpu_rd64_bits(mem_rd64(0xCF8FU, (uint16_t)(0x1e8))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) < (uint16_t)(cmp_rhs)) { goto L_0059; }
    if ((int16_t)(tmp_val) <= (int16_t)(0x0U)) { goto L_0059; }
    goto L_00ec;
L_0059:;
    acc = scale_b_eval(0U, frame_bp - 4, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = param_scale_c_get(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0x1U, frame_bp - 6, 0x1130U);
    dst_reg = (uint16_t)(slot_idx);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCF8FU, (uint16_t)(0x1f0))));
    data_seg = (uint16_t)(mem_rd16(0xCF8FU, (uint16_t)(0x1f2)));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))) * (double)(int16_t)(tmp_val));
    fp_acc = (fp_acc + (double)(int16_t)(cur_val));
    cur_val = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(cur_val);
    cmp_lhs = (((double)(int16_t)(cur_val)) < (mem_fpu_rd64_bits(mem_rd64(0xCF8FU, (uint16_t)(0x1e0))))) ? 0U : ((((double)(int16_t)(cur_val)) > (mem_fpu_rd64_bits(mem_rd64(0xCF8FU, (uint16_t)(0x1e0))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_00b8; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xCF8FU, (uint16_t)(0x1e0)));
    goto L_00cf;
L_00b8:;
    fp_acc = (double)(int16_t)(cur_val);
    cmp_lhs = (((double)(int16_t)(cur_val)) < (mem_fpu_rd64_bits(mem_rd64(0xCF8FU, (uint16_t)(0x1e8))))) ? 0U : ((((double)(int16_t)(cur_val)) > (mem_fpu_rd64_bits(mem_rd64(0xCF8FU, (uint16_t)(0x1e8))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_00d3; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xCF8FU, (uint16_t)(0x1e8)));
L_00cf:;
    cur_val = (uint16_t)(int16_t)(fp_acc);
L_00d3:;
    acc = param_inst_master_set(0U, 0x2AU, frame_bp - 0xa, 0x1130U);
    acc = ui_refresh_all_secondary();
L_00ec:;
    return acc;
}

/* ============================================================================
 * CF8F:00F2 (phys 0xCF9E2..0xCFACF, size=238B)
 * Executive command opcode 322 handler: Calibration offset & gain adjuster (fpu_scale)
 * ============================================================================ */
uint16_t exec_cmd_322_cal_offset_fpu_scale(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCF8FU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)fp_val; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    tmp_val = (uint16_t)(acc);
    acc = param_inst_master_get(0U, 0x2BU, frame_bp - 0xa, 0x1130U);
    fp_acc = (double)(int16_t)(cur_val);
    cmp_lhs = (((double)(int16_t)(cur_val)) < (mem_fpu_rd64_bits(mem_rd64(0xCF8FU, (uint16_t)(0x1f4))))) ? 0U : ((((double)(int16_t)(cur_val)) > (mem_fpu_rd64_bits(mem_rd64(0xCF8FU, (uint16_t)(0x1f4))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) > (uint16_t)(cmp_rhs)) { goto L_0131; }
    if ((int16_t)(tmp_val) >= (int16_t)(0x0U)) { goto L_0131; }
    goto L_01da;
L_0131:;
    fp_acc = (double)(int16_t)(cur_val);
    cmp_lhs = (((double)(int16_t)(cur_val)) < (mem_fpu_rd64_bits(mem_rd64(0xCF8FU, (uint16_t)(0x1e8))))) ? 0U : ((((double)(int16_t)(cur_val)) > (mem_fpu_rd64_bits(mem_rd64(0xCF8FU, (uint16_t)(0x1e8))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) < (uint16_t)(cmp_rhs)) { goto L_014b; }
    if ((int16_t)(tmp_val) <= (int16_t)(0x0U)) { goto L_014b; }
    goto L_01da;
L_014b:;
    acc = scale_b_eval(0U, frame_bp - 4, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = param_scale_c_get(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0x1U, frame_bp - 6, 0x1130U);
    dst_reg = (uint16_t)(slot_idx);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCF8FU, (uint16_t)(0x1f0))));
    data_seg = (uint16_t)(mem_rd16(0xCF8FU, (uint16_t)(0x1f2)));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))) * (double)(int16_t)(tmp_val));
    fp_acc = (fp_acc + (double)(int16_t)(cur_val));
    cur_val = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(cur_val);
    cmp_lhs = (((double)(int16_t)(cur_val)) < (mem_fpu_rd64_bits(mem_rd64(0xCF8FU, (uint16_t)(0x1f4))))) ? 0U : ((((double)(int16_t)(cur_val)) > (mem_fpu_rd64_bits(mem_rd64(0xCF8FU, (uint16_t)(0x1f4))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_01aa; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xCF8FU, (uint16_t)(0x1f4)));
    goto L_01c1;
L_01aa:;
    fp_acc = (double)(int16_t)(cur_val);
    cmp_lhs = (((double)(int16_t)(cur_val)) < (mem_fpu_rd64_bits(mem_rd64(0xCF8FU, (uint16_t)(0x1e8))))) ? 0U : ((((double)(int16_t)(cur_val)) > (mem_fpu_rd64_bits(mem_rd64(0xCF8FU, (uint16_t)(0x1e8))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_01c5; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xCF8FU, (uint16_t)(0x1e8)));
L_01c1:;
    cur_val = (uint16_t)(int16_t)(fp_acc);
L_01c5:;
    fp_acc = (double)(int16_t)(cur_val);
    fp_val = ((double)(int16_t)(cur_val));
    acc = exec_cmd_334_dsp_env_fpu_compare(frame_bp - 0x2e, 0x1130U);
L_01da:;
    return acc;
}

/* ============================================================================
 * CF8F:0200 (phys 0xCFAF0..0xCFB8D, size=158B)
 * Calibration offset & gain adjuster: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t cal_offset_fpu_calc(void)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCF8FU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_acc; (void)fp_tmp; (void)src_reg; (void)dst_reg; (void)frame_bp; (void)data_seg;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xCF8FU, (uint16_t)(0x174)));
    dst_reg = (uint16_t)(0x8B08U);
    data_seg = 0xFA7EU;
    mem_fpu_wr32(0xFA7EU, 0x8B14U, (mem_fpu_rd64_bits(mem_rd64(0xCF8FU, (uint16_t)(0x174)))));
    mem_fpu_wr32(0xFA7EU, 0x8B08U, (mem_fpu_rd64_bits(mem_rd64(0xCF8FU, (uint16_t)(0x174)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xCF8FU, (uint16_t)(0x174)));
    dst_reg = (uint16_t)(0x2E01U);
    data_seg = 0x1E8EU;
    mem_fpu_wr32(0x1E8EU, 0x2E01U, (mem_fpu_rd64_bits(mem_rd64(0xCF8FU, (uint16_t)(0x174)))));
    mem_fpu_wr32(0x1E8EU, 0x2E09U, (mem_fpu_rd64_bits(mem_rd64(0xCF8FU, (uint16_t)(0x174)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xCF8FU, (uint16_t)(0x180)));
    mem_fpu_wr32(0x1E8EU, 0x2E05U, (mem_fpu_rd64_bits(mem_rd64(0xCF8FU, (uint16_t)(0x180)))));
    mem_fpu_wr32(0x1E8EU, 0x2E0DU, (mem_fpu_rd64_bits(mem_rd64(0xCF8FU, (uint16_t)(0x180)))));
    acc = ui_notify_init_fields(0x49U, 0x144U, 0x1CU, 0x2AU, 0U, 0x29U, acc, 0U);
    frame_bp = (uint16_t)(0x1U);
    dst_reg = (uint16_t)(0U);
    src_reg = (uint16_t)(mem_rd16(0xCF8FU, (uint16_t)(0x188)));
    return acc;
}

/* ============================================================================
 * CF8F:029E (phys 0xCFB8E..0xCFC5E, size=209B)
 * Calibration offset & gain adjuster: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t cal_offset_fpu_calc_2(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCF8FU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_acc; (void)fp_tmp; (void)dst_reg; (void)data_seg;
    acc = param_inst_master_get(0U, 0xBU, frame_bp - 2, 0x1130U);
    if ((status) != (0xFFFFU)) { goto L_02c6; }
    acc = ui_menu_update_param();
    goto L_0369;
L_02c6:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xCF8FU, (uint16_t)(0x18c)));
    dst_reg = (uint16_t)(0x8B08U);
    data_seg = 0xFA7EU;
    mem_fpu_wr32(0xFA7EU, 0x8B10U, (mem_fpu_rd64_bits(mem_rd64(0xCF8FU, (uint16_t)(0x18c)))));
    mem_fpu_wr32(0xFA7EU, 0x8B1CU, (mem_fpu_rd64_bits(mem_rd64(0xCF8FU, (uint16_t)(0x18c)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xCF8FU, (uint16_t)(0x174)));
    mem_fpu_wr32(0xFA7EU, 0x8B08U, (mem_fpu_rd64_bits(mem_rd64(0xCF8FU, (uint16_t)(0x174)))));
    mem_fpu_wr32(0xFA7EU, 0x8B14U, (mem_fpu_rd64_bits(mem_rd64(0xCF8FU, (uint16_t)(0x174)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xCF8FU, (uint16_t)(0x194)));
    dst_reg = (uint16_t)(0x2E01U);
    data_seg = 0x1E8EU;
    mem_fpu_wr32(0x1E8EU, 0x2E01U, (mem_fpu_rd64_bits(mem_rd64(0xCF8FU, (uint16_t)(0x194)))));
    mem_fpu_wr32(0x1E8EU, 0x2E09U, (mem_fpu_rd64_bits(mem_rd64(0xCF8FU, (uint16_t)(0x194)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xCF8FU, (uint16_t)(0x180)));
    mem_fpu_wr32(0x1E8EU, 0x2E05U, (mem_fpu_rd64_bits(mem_rd64(0xCF8FU, (uint16_t)(0x180)))));
    mem_fpu_wr32(0x1E8EU, 0x2E0DU, (mem_fpu_rd64_bits(mem_rd64(0xCF8FU, (uint16_t)(0x180)))));
    acc = ui_notify_init_fields(0x48U, 0x142U, 0x1CU, 0x2BU, 0U, 0x29U, acc, 0U);
L_0369:;
    return acc;
}

/* ============================================================================
 * CFC9:0000 (phys 0xCFC90..0xCFCD4, size=69B)
 * Calibration display class (Class 41): fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t cal_disp_fpu_scale(uint16_t wfm_id)
{
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t acc = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp;
    fp_acc = (double)(int16_t)(mem_rd16(0xCFC9U, (uint16_t)(0x668)));
    fp_scale = ((double)(int16_t)(mem_rd16(0xCFC9U, (uint16_t)(0x668))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xCFC9U, (uint16_t)(0x660)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xCFC9U, (uint16_t)(0x660))) - mem_fpu_rd64_bits(mem_rd64(0xCFC9U, (uint16_t)(0x658))));
    fp_acc = (fp_acc / fp_scale);
    fp_val = (fp_acc);
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0x1F40U));
    acc = rom_fpu_load_i16(1U, acc);
    fp_acc = (fp_acc * fp_val);
    fp_acc = (fp_acc + mem_fpu_rd64_bits(mem_rd64(0xCFC9U, (uint16_t)(0x658))));
    return acc;
}

/* ============================================================================
 * CFC9:0045 (phys 0xCFCD5..0xCFCFE, size=42B)
 * Calibration display class (Class 41): ipc_send
 * ============================================================================ */
uint16_t cal_disp_ipc_send(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)status;
    status = (uint16_t)(0x5CU);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 2, 0x1130U, 0x2U, 0x1U);
    return acc;
}

/* ============================================================================
 * CFC9:006F (phys 0xCFCFF..0xCFDA4, size=166B)
 * Calibration display class (Class 41): ipc_send
 * ============================================================================ */
uint16_t cal_disp_ipc_send_2(uint16_t win_id, uint16_t elem_id)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)cur_val; (void)slot_idx; (void)status; (void)tmp_val;
    tmp_val = (uint16_t)(0x5DU);
    acc = (uint16_t)(mem_rd16(0x264BU, 0x0010U));
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(elem_id);
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(win_id);
    status = (uint16_t)(acc);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 8, 0x1130U, 0x8U, 0x1U);
    acc = rom_sub_F5F3_0F3C(5U, mem_rd16(0x264BU, 0x0010U), frame_bp - 0xe, 0x1130U, 0x6U, 0x1U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_00d0; }
L_00cb:;
    acc = (uint16_t)(0x8000U);
    goto L_010f;
L_00d0:;
    if ((int16_t)(limit_val) <= (int16_t)(0x1F40U)) { goto L_010c; }
    if ((win_id) == (0x0U)) { goto L_00f0; }
    acc = (uint16_t)(0xE1U);
    goto L_0101;
L_00f0:;
    acc = (uint16_t)(0xE2U);
L_0101:;
    acc = rom_sub_E29D_0000(1U, acc);
    goto L_00cb;
L_010c:;
    acc = (uint16_t)(limit_val);
L_010f:;
    return acc;
}

/* ============================================================================
 * CFC9:0115 (phys 0xCFDA5..0xCFE1B, size=119B)
 * Calibration display class (Class 41): fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t cal_disp_fpu_scale_2(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t cur_val = 0U;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCFC9U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)cur_val; (void)slot_idx; (void)fp_tmp;
    acc = (uint16_t)(buf_off);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCFC9U, (uint16_t)(0x672))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xCFC9U, (uint16_t)(0x66e))));
    data_reg = (uint16_t)(mem_rd16(0xCFC9U, (uint16_t)(0x670)));
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(wfm_id);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x12), (uint16_t)(acc));
    acc = param_inst_master_get(0U, 0x2BU, frame_bp - 4, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1e)));
    if ((acc) != (0x1U)) { goto L_0165; }
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)(0U - (acc));
    wfm_id = (uint16_t)(acc);
L_0165:;
    acc = cal_disp_fpu_scale(wfm_id);
    fp_acc = (fp_acc / (double)(int16_t)(status));
    fp_val = (fp_acc);
    fp_acc = 1.0;
    fp_acc = (1.0 + fp_val);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x14), (fp_acc));
    return acc;
}

/* ============================================================================
 * CFC9:018C (phys 0xCFE1C..0xCFF33, size=280B)
 * Calibration display class (Class 41): fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t cal_disp_fpu_scale_3(uint16_t wfm_id)
{
    uint16_t cur_val = 0U;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCFC9U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)limit_val; (void)tmp_val; (void)fp_tmp;
    acc = param_inst_master_get(0U, 0x2BU, frame_bp - 4, 0x1130U);
    acc = dsp_max_dispatch(wfm_id, 0U, 0U);
    cur_val = (uint16_t)(int16_t)(fp_acc);
    acc = dsp_max_dispatch(wfm_id, 0x2U, 0U);
    fp_acc = (fp_acc - (double)(int16_t)(cur_val));
    slot_idx = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(slot_idx);
    cmp_lhs = (((double)(int16_t)(slot_idx)) < (mem_fpu_rd64_bits(mem_rd64(0xCFC9U, (uint16_t)(0x674))))) ? 0U : ((((double)(int16_t)(slot_idx)) > (mem_fpu_rd64_bits(mem_rd64(0xCFC9U, (uint16_t)(0x674))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) > (uint16_t)(cmp_rhs)) { goto L_0241; }
    fp_acc = (double)(int16_t)(slot_idx);
    cmp_lhs = (((double)(int16_t)(slot_idx)) < (mem_fpu_rd64_bits(mem_rd64(0xCFC9U, (uint16_t)(0x67c))))) ? 0U : ((((double)(int16_t)(slot_idx)) > (mem_fpu_rd64_bits(mem_rd64(0xCFC9U, (uint16_t)(0x67c))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) < (uint16_t)(cmp_rhs)) { goto L_0241; }
    fp_acc = (double)(int16_t)(mem_rd16(0xCFC9U, (uint16_t)(0x684)));
    fp_val = ((double)(int16_t)(mem_rd16(0xCFC9U, (uint16_t)(0x684))));
    acc = dsp_max_dispatch(wfm_id, 0x3U, 0U);
    fp_acc = (fp_acc - (double)(int16_t)(cur_val));
    fp_acc = (fp_acc / fp_val);
    slot_idx = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(slot_idx);
    cmp_lhs = (((double)(int16_t)(slot_idx)) < (mem_fpu_rd64_bits(mem_rd64(0xCFC9U, (uint16_t)(0x674))))) ? 0U : ((((double)(int16_t)(slot_idx)) > (mem_fpu_rd64_bits(mem_rd64(0xCFC9U, (uint16_t)(0x674))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) > (uint16_t)(cmp_rhs)) { goto L_0241; }
    fp_acc = (double)(int16_t)(slot_idx);
    cmp_lhs = (((double)(int16_t)(slot_idx)) < (mem_fpu_rd64_bits(mem_rd64(0xCFC9U, (uint16_t)(0x67c))))) ? 0U : ((((double)(int16_t)(slot_idx)) > (mem_fpu_rd64_bits(mem_rd64(0xCFC9U, (uint16_t)(0x67c))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) < (uint16_t)(cmp_rhs)) { goto L_0241; }
    fp_acc = 1.0;
    slot_idx = (uint16_t)(int16_t)(1.0);
L_0241:;
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCFC9U, (uint16_t)(0x68a))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xCFC9U, (uint16_t)(0x686))));
    data_reg = (uint16_t)(mem_rd16(0xCFC9U, (uint16_t)(0x688)));
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(data_reg);
    fp_acc = (double)(int16_t)(slot_idx);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x10) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x58), ((double)(int16_t)(slot_idx)));
    fp_acc = (double)(int16_t)(cur_val);
    fp_acc = ((double)(int16_t)(cur_val) / (double)(int16_t)(status));
    fp_scale = (fp_acc);
    acc = dsp_max_dispatch(wfm_id, 0x1U, 0U);
    fp_acc = (fp_acc - (double)(int16_t)(cur_val));
    fp_acc = (fp_acc + fp_scale);
    fp_acc = (fp_acc / (double)(int16_t)(slot_idx));
    fp_val = (fp_acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x10) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x54)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x54))) + fp_val);
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x50), (fp_acc));
    return acc;
}

/* ============================================================================
 * CFC9:02A4 (phys 0xCFF34..0xCFF76, size=67B)
 * Calibration display class (Class 41): process
 * ============================================================================ */
uint16_t cal_disp_process(void)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCFC9U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_02ae:;
    if ((int16_t)(src_reg) >= (int16_t)(0x8U)) { goto L_02e1; }
    acc = trace_desc_eval(src_reg, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_02de; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    if ((acc) == (0x2U)) { goto L_02d5; }
    if ((acc) != (0x3U)) { goto L_02de; }
L_02d5:;
    acc = cal_disp_fpu_scale_3(src_reg);
L_02de:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_02ae;
L_02e1:;
    return acc;
}

/* ============================================================================
 * CFC9:02E7 (phys 0xCFF77..0xD0009, size=147B)
 * Calibration display class (Class 41): coord
 * ============================================================================ */
uint16_t cal_disp_coord(uint16_t win_id)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)limit_val;
    acc = param_inst_master_get(0U, 0x29U, frame_bp - 0x1c, 0x1130U);
    acc = param_inst_master_get(0U, 0x2DU, frame_bp - 0x1e, 0x1130U);
    if ((cur_val) == (0x3U)) { goto L_032d; }
    if ((mem_rd16(0x3C00U, 0x1F52U)) != (0x0U)) { goto L_032d; }
    if ((tmp_val) != (0x0U)) { goto L_0374; }
L_032d:;
    acc = math_dep_process(win_id, frame_bp - 0x1a, 0x1130U);
    status = (uint16_t)(acc);
    acc = cal_disp_process_3(0U, status, frame_bp - 0x1a, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0369; }
    limit_val = (uint16_t)(0x1U);
    acc = exec_cmd_313_dsp_peak_coord(frame_bp - 0x40, 0x1130U);
L_0369:;
    acc = cal_disp_fpu_scale_3(win_id);
L_0374:;
    return acc;
}

/* ============================================================================
 * CFC9:037A (phys 0xD000A..0xD0045, size=60B)
 * Calibration display class (Class 41): process
 * ============================================================================ */
uint16_t cal_disp_process_2(uint16_t win_id)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    acc = math_dep_eval_3(frame_bp - 0x1c, 0x1130U);
    status = (uint16_t)(acc);
    acc = cal_disp_process_3(win_id, status, frame_bp - 0x1c, 0x1130U);
    slot_idx = (uint16_t)(acc);
    acc = cal_disp_process();
    acc = (uint16_t)(slot_idx);
    return acc;
}

/* ============================================================================
 * CFC9:03B6 (phys 0xD0046..0xD00A7, size=98B)
 * Calibration display class (Class 41): process
 * ============================================================================ */
uint16_t cal_disp_process_3(uint16_t win_id, uint16_t elem_id, uint16_t pos_x, uint16_t pos_y)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0xCFC9U;
    status = (uint16_t)(0x0U);
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_03c5:;
    if ((int16_t)(src_reg) >= (int16_t)(elem_id)) { goto L_040f; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (pos_x));
    data_seg = (uint16_t)(pos_y);
    acc = cal_disp_ipc_send_2(win_id, mem_rd16(data_seg, (uint16_t)(dst_reg)));
    slot_idx = (uint16_t)(acc);
    if ((slot_idx) != (0x8000U)) { goto L_03f5; }
    status = (uint16_t)(0x1U);
    slot_idx = (uint16_t)(0x0U);
L_03f5:;
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (pos_x));
    data_seg = (uint16_t)(pos_y);
    acc = cal_disp_fpu_scale_2(slot_idx, mem_rd16(data_seg, (uint16_t)(dst_reg)));
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_03c5;
L_040f:;
    acc = (uint16_t)(status);
    return acc;
}

/* ============================================================================
 * CFC9:0418 (phys 0xD00A8..0xD00FF, size=88B)
 * Calibration display class (Class 41): process
 * ============================================================================ */
uint16_t cal_disp_process_4(void)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCFC9U;
    (void)slot_idx; (void)data_reg;
    acc = math_dep_eval_3(frame_bp - 0x1c, 0x1130U);
    status = (uint16_t)(acc);
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_0432:;
    if ((int16_t)(src_reg) >= (int16_t)(status)) { goto L_0465; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (frame_bp));
    data_seg = (uint16_t)(0x1130U);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg - 0x1c)));
    slot_idx = (uint16_t)(acc);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCFC9U, (uint16_t)(0x672))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCFC9U, (uint16_t)(0x66e))));
    data_seg = (uint16_t)(mem_rd16(0xCFC9U, (uint16_t)(0x670)));
    acc = cal_disp_fpu_scale_2(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x12)), acc);
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0432;
L_0465:;
    acc = cal_disp_process();
    return acc;
}

/* ============================================================================
 * CFC9:0470 (phys 0xD0100..0xD01E9, size=234B)
 * Calibration display class (Class 41): fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t cal_disp_fpu_scale_4(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    uint16_t cur_val = 0U;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCFC9U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)sample_cnt; (void)scale_idx; (void)fp_tmp;
    acc = cal_disp_fpu_scale_2(wfm_id, buf_off);
    acc = math_dep_eval_2(buf_off, frame_bp - 0x10, 0x1130U);
    slot_idx = (uint16_t)(acc);
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_049b:;
    if ((int16_t)(src_reg) < (int16_t)(slot_idx)) { goto L_04a3; }
    goto L_0554;
L_04a3:;
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (frame_bp));
    data_seg = (uint16_t)(0x1130U);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg - 0x10)));
    cur_val = (uint16_t)(acc);
    if ((buf_seg) != (0x0U)) { goto L_04ba; }
    goto L_0545;
L_04ba:;
    acc = param_trace_desc_get(cur_val, 0x20U, frame_bp - 0x16, 0x1130U);
    if ((tmp_val) != (0x1U)) { goto L_0545; }
    acc = dsp_max_dispatch(cur_val, 0U, 0U);
    fp_scale = (fp_acc);
    acc = dsp_max_dispatch(cur_val, 0x4U, buf_off);
    fp_acc = (fp_acc - fp_scale);
    fp_val = (fp_acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))) * fp_val);
    step_cnt = (uint16_t)(int16_t)(fp_acc);
    acc = param_trace_desc_get(cur_val, 0x6U, frame_bp - 0x1a, 0x1130U);
    fp_acc = (double)(int16_t)(step_cnt);
    fp_acc = ((double)(int16_t)(limit_val) - (double)(int16_t)(step_cnt));
    limit_val = (uint16_t)(int16_t)(fp_acc);
    acc = cal_verify_fpu_calc(cur_val, frame_bp - 0x1a, 0x1130U, 0U, 0x6U);
L_0545:;
    acc = cal_disp_fpu_scale_3(cur_val);
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_049b;
L_0554:;
    return acc;
}

/* ============================================================================
 * CFC9:055A (phys 0xD01EA..0xD0229, size=64B)
 * Parameter DB Class 41 (cal_display) GET handler
 * ============================================================================ */
uint16_t param_cal_display_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, cnt_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCFC9U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)val_off; (void)val_seg; (void)slot_idx; (void)status; (void)fp_tmp;
    acc = (uint16_t)(attr_id);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    acc = (uint16_t)((acc) + (mem_rd16(0xCFC9U, (uint16_t)(0x690))));
    data_reg = (uint16_t)(mem_rd16(0xCFC9U, (uint16_t)(0x692)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    if ((obj_id) != (0x0U)) { goto L_0587; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    goto L_058e;
L_0587:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 4)));
L_058e:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (fp_acc));
    return acc;
}

/* ============================================================================
 * CFC9:059A (phys 0xD022A..0xD026F, size=70B)
 * Parameter DB Class 41 (cal_display) SET handler
 * ============================================================================ */
uint16_t param_cal_display_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, cnt_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCFC9U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)val_off; (void)val_seg; (void)slot_idx; (void)status; (void)fp_acc; (void)fp_tmp;
    acc = (uint16_t)(attr_id);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    acc = (uint16_t)((acc) + (mem_rd16(0xCFC9U, (uint16_t)(0x690))));
    data_reg = (uint16_t)(mem_rd16(0xCFC9U, (uint16_t)(0x692)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    if ((obj_id) != (0x0U)) { goto L_05cd; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
    goto L_05da;
L_05cd:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 4), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
L_05da:;
    return acc;
}

/* ============================================================================
 * CFC9:05E0 (phys 0xD0270..0xD029E, size=47B)
 * Calibration display class (Class 41): eval
 * ============================================================================ */
uint16_t cal_disp_eval(uint16_t win_id, uint16_t elem_id, uint16_t pos_x)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCFC9U;
    if ((pos_x) != (0x0U)) { goto L_0603; }
    acc = rom_str_copy(4U, win_id, elem_id, 0x698U, 0xCFC9U);
    acc = (uint16_t)(0x1U);
    goto L_060b;
L_0603:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    acc = (uint16_t)((acc) - (acc));
L_060b:;
    return acc;
}

/* ============================================================================
 * CFC9:060F (phys 0xD029F..0xD02E6, size=72B)
 * Calibration display class (Class 41): format_str (80287 FPU)
 * ============================================================================ */
uint16_t cal_disp_format_str(uint16_t win_id, uint16_t elem_id, uint16_t pos_x)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCFC9U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_acc; (void)fp_tmp;
    if ((pos_x) != (0x1U)) { goto L_0624; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    acc = (uint16_t)((acc) - (acc));
    goto L_0653;
L_0624:;
    dst_reg = (uint16_t)(pos_x);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCFC9U, (uint16_t)(0x694))));
    data_seg = (uint16_t)(mem_rd16(0xCFC9U, (uint16_t)(0x696)));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    acc = rom_fpu_check_exception(0U);
    acc = rom_sprintf_fmt(4U, win_id, elem_id, 0x69DU, 0xCFC9U);
    acc = (uint16_t)(0x1U);
L_0653:;
    return acc;
}

/* ============================================================================
 * CFC9:06B0 (phys 0xD0340..0xD0348, size=9B)
 * Calibration display class (Class 41): get_state
 * ============================================================================ */
uint16_t cal_disp_get_state(void)
{
    uint16_t acc = 0U;
    return acc;
}

/* ============================================================================
 * D107:0000 (phys 0xD1070..0xD1089, size=26B)
 * Executive command opcode 29 handler: Calibration verification & limits (get_state)
 * ============================================================================ */
uint16_t exec_cmd_029_cal_verify_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U;
    acc = cal_verify_fpu_compare(msg_off, msg_seg, 0U);
    return acc;
}

/* ============================================================================
 * D107:001A (phys 0xD108A..0xD10A4, size=27B)
 * Executive command opcode 339 handler: Calibration verification & limits (get_state)
 * ============================================================================ */
uint16_t exec_cmd_339_cal_verify_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U;
    acc = cal_verify_fpu_compare(msg_off, msg_seg, 0x1U);
    return acc;
}

/* ============================================================================
 * D107:0035 (phys 0xD10A5..0xD11CC, size=296B)
 * Calibration verification & limits: fpu_compare (80287 FPU)
 * ============================================================================ */
uint16_t cal_verify_fpu_compare(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xD107U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)wfm_id; (void)buf_off; (void)fp_acc; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    acc = (uint16_t)((acc) - 1U);
    src_reg = (uint16_t)(acc);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    slot_idx = (uint16_t)(int16_t)(mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    acc = tbc_sync_process(src_reg);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_005e; }
    goto L_0157;
L_005e:;
    acc = param_trace_desc_get(src_reg, 0x20U, frame_bp - 8, 0x1130U);
    if ((cur_val) == (0x1U)) { goto L_008e; }
    acc = rom_report_instrument_error(5U, 0xF9U, acc, 0U, acc, 0xFFFFU);
    goto L_0157;
L_008e:;
    acc = trace_desc_coord_4(src_reg);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_00b1; }
    fp_acc = (double)(int16_t)(slot_idx);
    acc = rom_fpu_check_exception(1U, src_reg);
    acc = cal_scale_fpu_calc_5(0U, 0U, 0U, 0U, 0U);
    slot_idx = (uint16_t)(int16_t)((double)(int16_t)(slot_idx));
L_00b1:;
    status = (uint16_t)(0x0U);
    fp_acc = (double)(int16_t)(slot_idx);
    cmp_lhs = (((double)(int16_t)(slot_idx)) < (mem_fpu_rd64_bits(mem_rd64(0xD107U, (uint16_t)(0x6d4))))) ? 0U : ((((double)(int16_t)(slot_idx)) > (mem_fpu_rd64_bits(mem_rd64(0xD107U, (uint16_t)(0x6d4))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_00d6; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xD107U, (uint16_t)(0x6d4)));
    slot_idx = (uint16_t)(int16_t)(mem_fpu_rd64_bits(mem_rd64(0xD107U, (uint16_t)(0x6d4))));
    status = (uint16_t)(0x1U);
L_00d6:;
    fp_acc = (double)(int16_t)(slot_idx);
    cmp_lhs = (((double)(int16_t)(slot_idx)) < (mem_fpu_rd64_bits(mem_rd64(0xD107U, (uint16_t)(0x6dc))))) ? 0U : ((((double)(int16_t)(slot_idx)) > (mem_fpu_rd64_bits(mem_rd64(0xD107U, (uint16_t)(0x6dc))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_00f6; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xD107U, (uint16_t)(0x6dc)));
    slot_idx = (uint16_t)(int16_t)(mem_fpu_rd64_bits(mem_rd64(0xD107U, (uint16_t)(0x6dc))));
    status = (uint16_t)(0x1U);
L_00f6:;
    if ((status) == (0x0U)) { goto L_011c; }
    if ((buf_seg) != (0x0U)) { goto L_0110; }
    acc = (uint16_t)(0x13A5U);
    goto L_0113;
L_0110:;
    acc = (uint16_t)(0x13C9U);
L_0113:;
    acc = rom_report_instrument_error(1U, acc);
L_011c:;
    acc = tbc_sync_coord(src_reg);
    if ((buf_seg) != (0x0U)) { goto L_0130; }
    acc = (uint16_t)(0x6U);
    goto L_0133;
L_0130:;
    acc = (uint16_t)(0x17U);
L_0133:;
    acc = cal_verify_fpu_calc(src_reg, frame_bp - 6, 0x1130U, buf_seg, acc);
    if ((buf_seg) != (0x0U)) { goto L_0152; }
    acc = ui_refresh_all_primary();
    goto L_0157;
L_0152:;
    acc = ui_refresh_all_secondary();
L_0157:;
    return acc;
}

/* ============================================================================
 * D107:015D (phys 0xD11CD..0xD1222, size=86B)
 * Calibration verification & limits: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t cal_verify_fpu_calc(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xD107U, ext_seg = 0xD107U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_off; (void)fp_acc; (void)fp_tmp; (void)data_reg;
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD107U, (uint16_t)(0x6e8))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    src_reg = (uint16_t)(acc);
    src_reg = (uint16_t)((src_reg) + (mem_rd16(0xD107U, (uint16_t)(0x6e4))));
    ext_seg = (uint16_t)(mem_rd16(0xD107U, (uint16_t)(0x6e6)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    mem_fpu_wr32(ext_seg, (uint16_t)(src_reg + 2), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    acc = rom_fpu_check_exception(1U, sample_cnt);
    acc = tbc_sync_fpu_scale_2(wfm_id, 0U, 0U, 0U, 0U, 0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
    acc = param_trace_desc_set(wfm_id, scale_idx, dst_reg, buf_seg);
    return acc;
}

/* ============================================================================
 * D107:01B3 (phys 0xD1223..0xD135E, size=316B)
 * Calibration verification & limits: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t cal_verify_fpu_scale(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags, uint16_t aux_val)
{
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xD107U, ext_seg = 0xD107U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_off; (void)buf_seg; (void)mode; (void)flags; (void)fp_tmp; (void)data_reg;
    acc = param_trace_desc_get(wfm_id, 0x1U, frame_bp - 4, 0x1130U);
    if ((slot_idx) != (0x1U)) { goto L_0208; }
    acc = (uint16_t)(mem_rd16(0x265EU, 0x006CU));
    if ((acc) != (0x2U)) { goto L_0208; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x1U));
    acc = param_trace_desc_get(wfm_id, 0x16U, sample_cnt, scale_idx);
    acc = (uint16_t)(0x17U);
    goto L_022d;
L_0208:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    acc = param_trace_desc_get(wfm_id, 0x4U, sample_cnt, scale_idx);
    acc = (uint16_t)(0x6U);
L_022d:;
    acc = param_trace_desc_get(wfm_id, acc, 0U, 0U);
    if ((aux_val) != (0xFFFFU)) { goto L_0264; }
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    if ((mem_rd16(ext_seg, (uint16_t)(src_reg))) == (0x0U)) { goto L_024d; }
    dst_reg = (uint16_t)(0x3U);
    goto L_0250;
L_024d:;
    dst_reg = (uint16_t)(0x1U);
L_0250:;
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xD107U, (uint16_t)(0x6ee))));
    data_seg = (uint16_t)(mem_rd16(0xD107U, (uint16_t)(0x6f0)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    aux_val = (uint16_t)(acc);
L_0264:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD107U, (uint16_t)(0x6f2))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    src_reg = (uint16_t)(acc);
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD107U, (uint16_t)(0x6e8))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xD107U, (uint16_t)(0x6e4))));
    data_seg = (uint16_t)(mem_rd16(0xD107U, (uint16_t)(0x6e6)));
    dst_reg = (uint16_t)((dst_reg) + (src_reg));
    acc = exec_wfm_cmd_eval(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0U, 0x64U);
    status = (uint16_t)(acc);
    if ((int16_t)(status) >= (int16_t)(0x12CU)) { goto L_02a8; }
    status = (uint16_t)(0x12CU);
    goto L_02b4;
L_02a8:;
    if ((int16_t)(status) <= (int16_t)(0x2454U)) { goto L_02b4; }
    status = (uint16_t)(0x2454U);
L_02b4:;
    if ((aux_val) != (0x2U)) { goto L_02c2; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xD107U, (uint16_t)(0x6f4)));
    goto L_02c8;
L_02c2:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xD107U, (uint16_t)(0x6fc)));
L_02c8:;
    fp_val = (fp_acc);
    acc = exec_wfm_cmd_fpu_scale_4(status, 0U, frame_bp - 0xc, 0x1130U);
    fp_acc = (fp_acc / fp_val);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (fp_acc));
    return acc;
}

/* ============================================================================
 * D107:02EF (phys 0xD135F..0xD1438, size=218B)
 * Calibration verification & limits: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t cal_verify_fpu_calc_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xD107U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_acc; (void)fp_tmp;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    status = (uint16_t)(acc);
    if ((buf_seg) != (0x1U)) { goto L_0312; }
    acc = (uint16_t)((acc) - (acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)((uint8_t)(acc & 0xFFU)));
    goto L_03c3;
L_0312:;
    acc = cal_verify_fpu_scale(status, frame_bp - 4, 0x1130U, frame_bp - 0x10, 0x1130U, frame_bp - 0xc, 0x1130U, buf_seg);
    acc = trace_desc_coord_4(status);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0356; }
    fp_acc = (double)(int16_t)(step_cnt);
    acc = rom_fpu_check_exception(1U, status);
    acc = cal_scale_fpu_calc_6(0U, 0U, 0U, 0U, 0U);
    step_cnt = (uint16_t)(int16_t)((double)(int16_t)(step_cnt));
L_0356:;
    fp_acc = (double)(int16_t)(step_cnt);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sprintf_endptr(4U, wfm_id, buf_off, 0x726U, 0xD107U);
    wfm_id = (uint16_t)(acc);
    buf_off = (uint16_t)(data_reg);
    if ((slot_idx) == (0x0U)) { goto L_0388; }
    acc = (uint16_t)(0x1DU);
    goto L_038b;
L_0388:;
    acc = (uint16_t)(0x1CU);
L_038b:;
    acc = param_trace_desc_get(status, acc, 0U, 0U);
    acc = param_acq_ctrl_get(cur_val, 0x2U, frame_bp - 8, 0x1130U);
    acc = param_acq_ctrl_get(tmp_val, 0x3U, wfm_id, buf_off);
    acc = (uint16_t)(0x1U);
L_03c3:;
    return acc;
}

/* ============================================================================
 * D107:03C9 (phys 0xD1439..0xD156F, size=311B)
 * Executive command opcode 28 handler: Calibration verification & limits (fpu_scale)
 * ============================================================================ */
uint16_t exec_cmd_028_cal_verify_fpu_scale(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xD107U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)fp_tmp; (void)data_reg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    acc = (uint16_t)(0U - (acc));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    slot_idx = (uint16_t)(acc);
    if ((slot_idx) != (0xFFFFU)) { goto L_03ef; }
    goto L_04fa;
L_03ef:;
    acc = cal_verify_fpu_scale(slot_idx, frame_bp - 6, 0x1130U, frame_bp - 0xa, 0x1130U, frame_bp - 0xe, 0x1130U, 0xFFFFU);
    fp_acc = (double)(int16_t)(status);
    fp_val = ((double)(int16_t)(status));
    if ((int16_t)(status) >= (int16_t)(0x0U)) { goto L_0435; }
    fp_acc = (double)(int16_t)(limit_val);
    fp_acc = ((double)(int16_t)(limit_val) / (double)(int16_t)(tmp_val));
    fp_acc = (fp_acc - mem_fpu_rd64_bits(mem_rd64(0xD107U, (uint16_t)(0x708))));
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F82B_0000(0U);
    goto L_044d;
L_0435:;
    fp_acc = (double)(int16_t)(limit_val);
    fp_acc = ((double)(int16_t)(limit_val) / (double)(int16_t)(tmp_val));
    fp_acc = (fp_acc + mem_fpu_rd64_bits(mem_rd64(0xD107U, (uint16_t)(0x708))));
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F8BB_0000(0U);
L_044d:;
    fp_acc = (fp_acc + fp_val);
    fp_val = (fp_acc);
    fp_acc = (double)(int16_t)(tmp_val);
    fp_acc = ((double)(int16_t)(tmp_val) * fp_val);
    limit_val = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(limit_val);
    cmp_lhs = (((double)(int16_t)(limit_val)) < (mem_fpu_rd64_bits(mem_rd64(0xD107U, (uint16_t)(0x6d4))))) ? 0U : ((((double)(int16_t)(limit_val)) > (mem_fpu_rd64_bits(mem_rd64(0xD107U, (uint16_t)(0x6d4))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_047d; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xD107U, (uint16_t)(0x6d4)));
    goto L_0494;
L_047d:;
    fp_acc = (double)(int16_t)(limit_val);
    cmp_lhs = (((double)(int16_t)(limit_val)) < (mem_fpu_rd64_bits(mem_rd64(0xD107U, (uint16_t)(0x6dc))))) ? 0U : ((((double)(int16_t)(limit_val)) > (mem_fpu_rd64_bits(mem_rd64(0xD107U, (uint16_t)(0x6dc))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_0498; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xD107U, (uint16_t)(0x6dc)));
L_0494:;
    limit_val = (uint16_t)(int16_t)(fp_acc);
L_0498:;
    acc = (uint16_t)(slot_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD107U, (uint16_t)(0x6e8))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    src_reg = (uint16_t)(acc);
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD107U, (uint16_t)(0x6f2))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xD107U, (uint16_t)(0x6e4))));
    data_seg = (uint16_t)(mem_rd16(0xD107U, (uint16_t)(0x6e6)));
    dst_reg = (uint16_t)((dst_reg) + (src_reg));
    fp_acc = (double)(int16_t)(limit_val);
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 2), ((double)(int16_t)(limit_val)));
    if ((cur_val) != (0x0U)) { goto L_04e1; }
    acc = param_trace_desc_set(slot_idx, 0x6U, frame_bp - 0xe, 0x1130U);
    acc = ui_refresh_all_primary();
    goto L_04fa;
L_04e1:;
    acc = param_trace_desc_set(slot_idx, 0x17U, frame_bp - 0xe, 0x1130U);
    acc = ui_refresh_all_secondary();
L_04fa:;
    return acc;
}

/* ============================================================================
 * D107:0500 (phys 0xD1570..0xD15A0, size=49B)
 * Calibration verification & limits: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t cal_verify_fpu_calc_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode)
{
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0xD107U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)sample_cnt; (void)scale_idx; (void)mode; (void)fp_acc; (void)fp_tmp; (void)data_reg;
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD107U, (uint16_t)(0x6e8))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    src_reg = (uint16_t)(acc);
    acc = (uint16_t)(buf_off);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD107U, (uint16_t)(0x6f2))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xD107U, (uint16_t)(0x6e4))));
    data_seg = (uint16_t)(mem_rd16(0xD107U, (uint16_t)(0x6e6)));
    dst_reg = (uint16_t)((dst_reg) + (src_reg));
    fp_acc = (double)(int16_t)(buf_seg);
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 2), ((double)(int16_t)(buf_seg)));
    return acc;
}

/* ============================================================================
 * D107:0531 (phys 0xD15A1..0xD1610, size=112B)
 * Executive command opcode 104 handler: Calibration verification & limits (process)
 * ============================================================================ */
uint16_t exec_cmd_104_cal_verify_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xD107U;
    (void)msg_off; (void)msg_seg; (void)data_reg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    status = (uint16_t)(acc);
    if ((status) == (0xFFFFU)) { goto L_059b; }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD107U, (uint16_t)(0x714))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xD107U, (uint16_t)(0x710))));
    data_seg = (uint16_t)(mem_rd16(0xD107U, (uint16_t)(0x712)));
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)((acc) + (mem_rd16(data_seg, (uint16_t)(dst_reg + 0x4c))));
    cur_val = (uint16_t)(acc);
    if ((int16_t)(cur_val) <= (int16_t)(0x32U)) { goto L_0577; }
    cur_val = (uint16_t)(0x32U);
L_0577:;
    if ((int16_t)(cur_val) >= (int16_t)(0xFFCEU)) { goto L_0582; }
    cur_val = (uint16_t)(0xFFCEU);
L_0582:;
    acc = param_cursor_cfg_set(status, 0x1FU, frame_bp - 6, 0x1130U);
    acc = ui_refresh_all_primary();
L_059b:;
    return acc;
}

/* ============================================================================
 * D107:05A1 (phys 0xD1611..0xD1742, size=306B)
 * Executive command opcode 180 handler: Calibration verification & limits (fpu_scale)
 * ============================================================================ */
uint16_t exec_cmd_180_cal_verify_fpu_scale(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xD107U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)slot_idx; (void)fp_acc; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = (uint16_t)((acc) + (0xFFFFU));
    status = (uint16_t)(acc);
    acc = tbc_sync_process(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_05c5; }
    goto L_06cd;
L_05c5:;
    acc = param_trace_desc_get(status, 0x20U, frame_bp - 8, 0x1130U);
    acc = param_trace_state_get(status, 0x3U, frame_bp - 6, 0x1130U);
    acc = param_trace_desc_get(status, 0x1U, frame_bp - 0xa, 0x1130U);
    if ((tmp_val) == (0x1U)) { goto L_0613; }
    if ((limit_val) == (0x1U)) { goto L_0613; }
    if ((cur_val) == (0x1U)) { goto L_062b; }
L_0613:;
    acc = rom_report_instrument_error(5U, 0xF9U, acc, 0U, acc, 0xFFFFU);
    goto L_06cd;
L_062b:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    cmp_lhs = ((mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)))) < (mem_fpu_rd64_bits(mem_rd64(0xD107U, (uint16_t)(0x716))))) ? 0U : (((mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)))) > (mem_fpu_rd64_bits(mem_rd64(0xD107U, (uint16_t)(0x716))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_0661; }
    acc = rom_report_instrument_error(5U, 0x13A9U, acc, 0U, acc, 0xFFFFU);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xD107U, (uint16_t)(0x716)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x10), (mem_fpu_rd64_bits(mem_rd64(0xD107U, (uint16_t)(0x716)))));
L_0661:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    cmp_lhs = ((mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)))) < (mem_fpu_rd64_bits(mem_rd64(0xD107U, (uint16_t)(0x71e))))) ? 0U : (((mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)))) > (mem_fpu_rd64_bits(mem_rd64(0xD107U, (uint16_t)(0x71e))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_0697; }
    acc = rom_report_instrument_error(5U, 0x13A9U, acc, 0U, acc, 0xFFFFU);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xD107U, (uint16_t)(0x71e)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x10), (mem_fpu_rd64_bits(mem_rd64(0xD107U, (uint16_t)(0x71e)))));
L_0697:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))) * mem_fpu_rd64_bits(mem_rd64(0xD107U, (uint16_t)(0x6fc))));
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    slot_idx = (uint16_t)(acc);
    acc = param_cursor_cfg_set(status, 0x1FU, frame_bp - 4, 0x1130U);
    acc = ui_refresh_all_primary();
L_06cd:;
    return acc;
}

/* ============================================================================
 * D17A:0000 (phys 0xD17A0..0xD17D0, size=49B)
 * Hardware descriptor table setter (Class 46): eval
 * ============================================================================ */
uint16_t hw_table_eval(uint16_t slot_id, uint16_t mod_idx, uint16_t cal_code, uint16_t buf_off)
{
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U;
    (void)mod_idx; (void)data_reg;
    src_reg = (uint16_t)(slot_id);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD17AU, (uint16_t)(0x106))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xD17AU, (uint16_t)(0x102))));
    acc = rom_str_ncopy(5U, acc, mem_rd16(0xD17AU, (uint16_t)(0x104)), cal_code, buf_off, 0x6U);
    return acc;
}

/* ============================================================================
 * D17A:0031 (phys 0xD17D1..0xD17F5, size=37B)
 * Hardware descriptor table setter (Class 46): get_state
 * ============================================================================ */
uint16_t hw_table_get_state(uint16_t slot_id, uint16_t mod_idx, uint16_t cal_code, uint16_t buf_off)
{
    uint16_t acc = 0U;
    (void)slot_id; (void)mod_idx;
    acc = rom_str_ncopy(5U, mem_rd16(0xD17AU, (uint16_t)(0x108)), mem_rd16(0xD17AU, (uint16_t)(0x10a)), cal_code, buf_off, 0xBU);
    return acc;
}

/* ============================================================================
 * D17A:0056 (phys 0xD17F6..0xD18A1, size=172B)
 * Parameter DB Class 46 (hw_table) SET handler
 * ============================================================================ */
uint16_t param_hw_table_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xD17AU, ext_seg = 0xD17AU;
    (void)val_off; (void)val_seg; (void)slot_idx; (void)status;
    acc = (uint16_t)(attr_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD17AU, (uint16_t)(0x110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xD17AU, (uint16_t)(0x10c))));
    data_reg = (uint16_t)(mem_rd16(0xD17AU, (uint16_t)(0x10e)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) > (uint16_t)(0x7U)) { goto L_00fc; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0097;
    case 1U: goto L_00fc;
    case 2U: goto L_00aa;
    case 3U: goto L_00b8;
    case 4U: goto L_00c6;
    case 5U: goto L_00d4;
    case 6U: goto L_00f0;
    case 7U: goto L_00e2;
    default: break;
    }
L_0097:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(data_reg));
    goto L_00fc;
L_00aa:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x34), (uint16_t)(acc));
    goto L_00fc;
L_00b8:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x32), (uint16_t)(acc));
    goto L_00fc;
L_00c6:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x2e), (uint16_t)(acc));
    goto L_00fc;
L_00d4:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x30), (uint16_t)(acc));
    goto L_00fc;
L_00e2:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x36), (uint16_t)(acc));
    goto L_00fc;
L_00f0:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x38), (uint16_t)(acc));
L_00fc:;
    return acc;
}

/* ============================================================================
 * D18C:0000 (phys 0xD18C0..0xD18FD, size=62B)
 * Hardware option capability check: process
 * ============================================================================ */
uint16_t hw_opt_process(uint16_t slot_id, uint16_t mod_idx, uint16_t cal_code, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t acc = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    acc = (uint16_t)(slot_id);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0013; }
    if ((acc) == (0x1U)) { goto L_0026; }
    goto L_003a;
L_0013:;
    acc = call_bank1_api(0xD194U, 0x0000U, cal_code, mod_idx, buf_off, buf_seg); /* hw_desc_get_rev_string */
    goto L_0037;
L_0026:;
    acc = param_hw_desc_a_get(cal_code, mod_idx, buf_off, buf_seg);
L_0037:;
L_003a:;
    return acc;
}

/* ============================================================================
 * D18C:003E (phys 0xD18FE..0xD193B, size=62B)
 * Hardware option capability check: process
 * ============================================================================ */
uint16_t hw_opt_process_2(uint16_t slot_id, uint16_t mod_idx, uint16_t cal_code, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t acc = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    acc = (uint16_t)(slot_id);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0051; }
    if ((acc) == (0x1U)) { goto L_0064; }
    goto L_0078;
L_0051:;
    acc = hw_table_eval(cal_code, mod_idx, buf_off, buf_seg);
    goto L_0075;
L_0064:;
    acc = hw_table_get_state(cal_code, mod_idx, buf_off, buf_seg);
L_0075:;
L_0078:;
    return acc;
}

/* ============================================================================
 * D194:0031 (phys 0xD1971..0xD19BF, size=79B)
 * Parameter DB Class 43 (hw_desc_a) GET handler
 * ============================================================================ */
uint16_t param_hw_desc_a_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U;
    (void)obj_id; (void)status;
    src_reg = (uint16_t)(attr_id);
    if ((src_reg) != (0x44U)) { goto L_004d; }
    acc = (uint16_t)(mem_rd16(0xD194U, (uint16_t)(0x578)));
    data_reg = (uint16_t)(mem_rd16(0xD194U, (uint16_t)(0x57a)));
    goto L_005e;
L_004d:;
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD194U, (uint16_t)(0x580))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xD194U, (uint16_t)(0x57c))));
    data_reg = (uint16_t)(mem_rd16(0xD194U, (uint16_t)(0x57e)));
L_005e:;
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = rom_str_ncopy(5U, val_off, val_seg, slot_idx, data_reg, 0xBU);
    return acc;
}

/* ============================================================================
 * D194:0080 (phys 0xD19C0..0xD19F9, size=58B)
 * Parameter DB Class 45 (hw_desc_c) GET handler
 * ============================================================================ */
uint16_t param_hw_desc_c_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U;
    (void)obj_id;
    src_reg = (uint16_t)(attr_id);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD194U, (uint16_t)(0x580))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xD194U, (uint16_t)(0x57c))));
    data_reg = (uint16_t)(mem_rd16(0xD194U, (uint16_t)(0x57e)));
    base_reg = (uint16_t)(acc);
    acc = (uint16_t)(base_reg);
    acc = (uint16_t)((acc) + (0xBU));
    acc = rom_str_ncopy(5U, val_off, val_seg, acc, data_reg, 0x9U);
    return acc;
}

/* ============================================================================
 * D194:00BA (phys 0xD19FA..0xD1DAB, size=946B)
 * Parameter DB Class 46 (hw_table) GET handler
 * ============================================================================ */
uint16_t param_hw_table_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t cur_val = 0U;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xD194U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)val_off; (void)val_seg; (void)status; (void)fp_tmp;
    acc = (uint16_t)(attr_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD194U, (uint16_t)(0x586))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xD194U, (uint16_t)(0x582))));
    data_reg = (uint16_t)(mem_rd16(0xD194U, (uint16_t)(0x584)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x21U)) { goto L_00e5; }
    goto L_0466;
L_00e5:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0132;
    case 1U: goto L_0466;
    case 2U: goto L_0146;
    case 3U: goto L_019e;
    case 4U: goto L_01f6;
    case 5U: goto L_023e;
    case 6U: goto L_02e3;
    case 7U: goto L_0286;
    case 8U: goto L_0345;
    case 9U: goto L_035c;
    case 10U: goto L_036f;
    case 11U: goto L_0388;
    case 12U: goto L_0391;
    case 13U: goto L_0399;
    case 14U: goto L_03a1;
    case 15U: goto L_03a9;
    case 16U: goto L_03b2;
    case 17U: goto L_03ba;
    case 18U: goto L_03c2;
    case 19U: goto L_03ca;
    case 20U: goto L_03d2;
    case 21U: goto L_03db;
    case 22U: goto L_03e4;
    case 23U: goto L_03ed;
    case 24U: goto L_03f6;
    case 25U: goto L_03ff;
    case 26U: goto L_0408;
    case 27U: goto L_0411;
    case 28U: goto L_0419;
    case 29U: goto L_0422;
    case 30U: goto L_042a;
    case 31U: goto L_0433;
    case 32U: goto L_043c;
    case 33U: goto L_0445;
    default: break;
    }
L_0132:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
    goto L_0466;
L_0146:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_reg + 0x3b)));
    dst_reg = (uint16_t)((dst_reg) & (0xFU));
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (src_reg));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 6)));
    cur_val = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 6))));
    dst_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_reg + 0x3b)));
    dst_reg = (uint16_t)((dst_reg) & (0xFU));
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (src_reg));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xa)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xa))) - (double)(int16_t)(cur_val));
    fp_val = (fp_acc);
    fp_acc = (double)(int16_t)(mem_rd16(0xD194U, (uint16_t)(0x588)));
    fp_acc = ((double)(int16_t)(mem_rd16(0xD194U, (uint16_t)(0x588))) / fp_val);
    tmp_val = (uint16_t)(int16_t)(fp_acc);
    dst_reg = (uint16_t)(slot_idx);
L_018b:;
    acc = rom_fpu_load_u16(0U);
L_0190:;
    fp_acc = (fp_acc / (double)(int16_t)(tmp_val));
    fp_acc = (fp_acc + (double)(int16_t)(cur_val));
    goto L_0460;
L_019e:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3a)));
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x4U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) >> (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) & (0xFU));
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (slot_idx));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 6)));
    cur_val = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 6))));
    dst_reg = (uint16_t)(slot_idx);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3a)));
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x4U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) >> (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) & (0xFU));
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (slot_idx));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xa)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xa))) - (double)(int16_t)(cur_val));
    fp_val = (fp_acc);
    fp_acc = (double)(int16_t)(mem_rd16(0xD194U, (uint16_t)(0x588)));
    fp_acc = ((double)(int16_t)(mem_rd16(0xD194U, (uint16_t)(0x588))) / fp_val);
    tmp_val = (uint16_t)(int16_t)(fp_acc);
    dst_reg = (uint16_t)(slot_idx);
    goto L_018b;
L_01f6:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_reg + 0x3a)));
    dst_reg = (uint16_t)((dst_reg) & (0xFU));
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (src_reg));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 6)));
    cur_val = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 6))));
    dst_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_reg + 0x3a)));
    dst_reg = (uint16_t)((dst_reg) & (0xFU));
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (src_reg));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xa)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xa))) - (double)(int16_t)(cur_val));
    fp_val = (fp_acc);
    fp_acc = (double)(int16_t)(mem_rd16(0xD194U, (uint16_t)(0x58a)));
    fp_acc = ((double)(int16_t)(mem_rd16(0xD194U, (uint16_t)(0x58a))) / fp_val);
    tmp_val = (uint16_t)(int16_t)(fp_acc);
    dst_reg = (uint16_t)(slot_idx);
    goto L_018b;
L_023e:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_reg + 0x3a)));
    dst_reg = (uint16_t)((dst_reg) & (0xFU));
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (src_reg));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 6)));
    cur_val = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 6))));
    dst_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_reg + 0x3a)));
    dst_reg = (uint16_t)((dst_reg) & (0xFU));
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (src_reg));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xa)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xa))) - (double)(int16_t)(cur_val));
    fp_val = (fp_acc);
    fp_acc = (double)(int16_t)(mem_rd16(0xD194U, (uint16_t)(0x58a)));
    fp_acc = ((double)(int16_t)(mem_rd16(0xD194U, (uint16_t)(0x58a))) / fp_val);
    tmp_val = (uint16_t)(int16_t)(fp_acc);
    dst_reg = (uint16_t)(slot_idx);
    goto L_018b;
L_0286:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3b)));
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x4U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) >> (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) & (0xFU));
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (slot_idx));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 6)));
    cur_val = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 6))));
    dst_reg = (uint16_t)(slot_idx);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3b)));
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x4U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) >> (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) & (0xFU));
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (slot_idx));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xa)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xa))) - (double)(int16_t)(cur_val));
    fp_val = (fp_acc);
    fp_acc = (double)(int16_t)(mem_rd16(0xD194U, (uint16_t)(0x58c)));
    fp_acc = ((double)(int16_t)(mem_rd16(0xD194U, (uint16_t)(0x58c))) / fp_val);
    tmp_val = (uint16_t)(int16_t)(fp_acc);
    dst_reg = (uint16_t)(slot_idx);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x36)));
    acc = (uint16_t)((acc) + (0xFF80U));
    goto L_018b;
L_02e3:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3b)));
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x4U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) >> (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) & (0xFU));
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (slot_idx));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 6)));
    cur_val = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 6))));
    dst_reg = (uint16_t)(slot_idx);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3b)));
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x4U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) >> (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) & (0xFU));
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (slot_idx));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xa)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xa))) - (double)(int16_t)(cur_val));
    fp_val = (fp_acc);
    fp_acc = (double)(int16_t)(mem_rd16(0xD194U, (uint16_t)(0x58e)));
    fp_acc = ((double)(int16_t)(mem_rd16(0xD194U, (uint16_t)(0x58e))) / fp_val);
    tmp_val = (uint16_t)(int16_t)(fp_acc);
    dst_reg = (uint16_t)(slot_idx);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x38)));
    acc = (uint16_t)((acc) - (0x7FU));
    acc = rom_fpu_load_i16(1U, acc);
    goto L_0190;
L_0345:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_reg + 0x3b)));
L_034b:;
    dst_reg = (uint16_t)((dst_reg) & (0xFU));
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (src_reg));
L_0355:;
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 6)));
    goto L_0460;
L_035c:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_reg + 0x3b)));
L_0362:;
    dst_reg = (uint16_t)((dst_reg) & (0xFU));
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (src_reg));
    goto L_045c;
L_036f:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3a)));
L_0375:;
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x4U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) >> (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) & (0xFU));
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (slot_idx));
    goto L_0355;
L_0388:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3a)));
    goto L_044b;
L_0391:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_reg + 0x3a)));
    goto L_034b;
L_0399:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_reg + 0x3a)));
    goto L_0362;
L_03a1:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3d)));
    goto L_0375;
L_03a9:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3d)));
    goto L_044b;
L_03b2:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_reg + 0x3f)));
    goto L_034b;
L_03ba:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_reg + 0x3f)));
    goto L_0362;
L_03c2:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3e)));
    goto L_0375;
L_03ca:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3e)));
    goto L_044b;
L_03d2:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_reg + 0x3d)));
    goto L_034b;
L_03db:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_reg + 0x3d)));
    goto L_0362;
L_03e4:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_reg + 0x3e)));
    goto L_034b;
L_03ed:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_reg + 0x3e)));
    goto L_0362;
L_03f6:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_reg + 0x3c)));
    goto L_034b;
L_03ff:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_reg + 0x3c)));
    goto L_0362;
L_0408:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3b)));
    goto L_0375;
L_0411:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3b)));
    goto L_044b;
L_0419:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3c)));
    goto L_0375;
L_0422:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3c)));
    goto L_044b;
L_042a:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_reg + 0x40)));
    goto L_034b;
L_0433:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_reg + 0x40)));
    goto L_0362;
L_043c:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3f)));
    goto L_0375;
L_0445:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3f)));
L_044b:;
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x4U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) >> (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) & (0xFU));
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (slot_idx));
L_045c:;
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xa)));
L_0460:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (fp_acc));
L_0466:;
    return acc;
}

/* ============================================================================
 * D1ED:0000 (phys 0xD1ED0..0xD1F45, size=118B)
 * Calibration slot lookup: copy_buf
 * ============================================================================ */
uint16_t cal_slot_copy_buf(void)
{
    uint16_t acc = 0U, src_reg = 0U;
    src_reg = (uint16_t)((src_reg) - (src_reg));
    acc = rom_memset_bytes(4U, mem_rd16(0xD1EDU, (uint16_t)(0x76)), mem_rd16(0xD1EDU, (uint16_t)(0x78)), src_reg, 0xDEU);
    acc = rom_memset_bytes(4U, mem_rd16(0xD1EDU, (uint16_t)(0x7a)), mem_rd16(0xD1EDU, (uint16_t)(0x7c)), src_reg, 0xBU);
    acc = rom_memset_bytes(4U, mem_rd16(0xD1EDU, (uint16_t)(0x7e)), mem_rd16(0xD1EDU, (uint16_t)(0x80)), src_reg, 0x2288U);
    acc = rom_memset_bytes(4U, mem_rd16(0xD1EDU, (uint16_t)(0x82)), mem_rd16(0xD1EDU, (uint16_t)(0x84)), src_reg, 0x550U);
    acc = call_bank1_api(0xD1F6U, 0x0000U, 0U, 0U, 0U, 0U); /* cal_query_module_revisions */
    acc = cal_rev_fmt_ipc_send();
    acc = cal_rev_chk_ipc_send();
    return acc;
}

/* ============================================================================
 * D22E:0000 (phys 0xD22E0..0xD236F, size=144B)
 * Hardware revision formatter: ipc_send
 * ============================================================================ */
uint16_t cal_rev_fmt_ipc_send(void)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)attr_val; (void)cur_val; (void)limit_val; (void)step_cnt; (void)tmp_val;
    tmp_val = (uint16_t)(0x66U);
    acc = (uint16_t)(mem_rd16(0x1896U, 0x0000U));
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x1896U, 0x0000U));
    step_cnt = (uint16_t)(acc);
    attr_val = (uint16_t)(0x65U);
    limit_val = (uint16_t)(0xFFFFU);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x50, 0x1130U, 0x6U, 0U);
L_003e:;
    acc = rom_ipc_recv(5U, mem_rd16(0x1896U, 0x0000U), frame_bp - 0x46, 0x1130U, 0x46U, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_003e; }
    if ((status) == (0xFFFFU)) { goto L_008a; }
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x4a, 0x1130U, 0x4U, 0U);
    acc = cal_rev_fmt_dispatch(frame_bp - 0x46, 0x1130U);
    goto L_003e;
L_008a:;
    return acc;
}

/* ============================================================================
 * D22E:0090 (phys 0xD2370..0xD2702, size=915B)
 * Hardware revision formatter: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t cal_rev_fmt_dispatch(uint16_t win_id, uint16_t elem_id)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xD22EU, ext_seg = 0xD22EU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)cur_val; (void)limit_val; (void)step_cnt; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    attr_val = (uint16_t)(acc);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD22EU, (uint16_t)(0x42c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xD22EU, (uint16_t)(0x428))));
    data_reg = (uint16_t)(mem_rd16(0xD22EU, (uint16_t)(0x42a)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg + 4)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(data_reg));
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_00d6:;
    if ((int16_t)(src_reg) < (int16_t)(0x5U)) { goto L_00de; }
    goto L_033e;
L_00de:;
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD22EU, (uint16_t)(0x42e))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (win_id));
    data_reg = (uint16_t)(elem_id);
    acc = (uint16_t)((acc) + (0xAU));
    step_cnt = (uint16_t)(acc);
    limit_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x14)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x14) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg))) != (0x0U)) { goto L_00ff; }
    goto L_033a;
L_00ff:;
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 6))) & 0xFFU));
    acc = rom_fpu_load_i16(1U, acc);
    acc = rom_fpu_check_exception(0U);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xD22EU, (uint16_t)(0x430)));
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F9E6_00B4(0U);
    fp_val = (mem_fpu_rd64_bits(mem_rd64(0xD22EU, (uint16_t)(0x430))));
    base_reg = (uint16_t)(src_reg);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    base_reg = (uint16_t)(((uint16_t)(base_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    base_reg = (uint16_t)((base_reg) + (slot_idx));
    ext_seg = (uint16_t)(status);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x14)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x14) + 2U));
    fp_acc = (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    fp_acc = ((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2))) * fp_val);
    mem_fpu_wr32(ext_seg, (uint16_t)(base_reg + 6), (fp_acc));
    base_reg = (uint16_t)(src_reg);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    base_reg = (uint16_t)(((uint16_t)(base_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    base_reg = (uint16_t)((base_reg) + (slot_idx));
    fp_acc = (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    fp_acc = ((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4))) * fp_val);
    mem_fpu_wr32(ext_seg, (uint16_t)(base_reg + 0xa), (fp_acc));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)((acc) - 1U);
    if ((uint16_t)(acc) <= (uint16_t)(0xBU)) { goto L_0165; }
    goto L_033a;
L_0165:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0186;
    case 1U: goto L_01aa;
    case 2U: goto L_01cb;
    case 3U: goto L_01e8;
    case 4U: goto L_0210;
    case 5U: goto L_02ba;
    case 6U: goto L_02cd;
    case 7U: goto L_02df;
    case 8U: goto L_02f2;
    case 9U: goto L_0304;
    case 10U: goto L_0317;
    case 11U: goto L_032a;
    default: break;
    }
L_0186:;
    acc = (uint16_t)(src_reg);
    acc = (uint16_t)((acc) & (0xFU));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x3a), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3a))) & (0xFFF0U)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x3a), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3a))) | (acc)));
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x14)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x14) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg + 8)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x30), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg + 0xa)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x2e), (uint16_t)(acc));
    goto L_033a;
L_01aa:;
    acc = (uint16_t)(src_reg);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x4U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    acc = (uint16_t)((acc) & (0xF0U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x3a), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3a))) & (0xFF0FU)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x3a), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3a))) | (acc)));
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x14)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x14) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg + 8)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x32), (uint16_t)(acc));
    goto L_033a;
L_01cb:;
    acc = (uint16_t)(src_reg);
    acc = (uint16_t)((acc) & (0xFU));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x3b), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3b))) & (0xFFF0U)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x3b), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3b))) | (acc)));
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x14)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x14) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg + 8)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x34), (uint16_t)(acc));
    goto L_033a;
L_01e8:;
    acc = (uint16_t)(src_reg);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x4U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    acc = (uint16_t)((acc) & (0xF0U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x3b), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3b))) & (0xFF0FU)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x3b), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3b))) | (acc)));
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x14)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x14) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg + 8)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x36), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg + 0xa)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x38), (uint16_t)(acc));
    goto L_033a;
L_0210:;
    acc = (uint16_t)(attr_val);
    acc = (uint16_t)((acc) & (0xFFFEU));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD22EU, (uint16_t)(0x42c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xD22EU, (uint16_t)(0x428))));
    data_seg = (uint16_t)(mem_rd16(0xD22EU, (uint16_t)(0x42a)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x1000U)) == (0U)) { goto L_0271; }
    acc = (uint16_t)(attr_val);
    acc = (uint16_t)((acc) & (0xFFFEU));
    acc = (uint16_t)((acc) + 1U);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD22EU, (uint16_t)(0x42c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xD22EU, (uint16_t)(0x428))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x1000U)) == (0U)) { goto L_0271; }
    acc = (uint16_t)(attr_val);
    acc = (uint16_t)((acc) & (0xFFFEU));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD22EU, (uint16_t)(0x42c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xD22EU, (uint16_t)(0x428))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0xC00U)) == (0U)) { goto L_0271; }
L_025e:;
    acc = (uint16_t)(src_reg);
    acc = (uint16_t)((acc) & (0xFU));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x3c), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3c))) & (0xFFF0U)));
L_026b:;
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x3c), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3c))) | (acc)));
    goto L_033a;
L_0271:;
    acc = (uint16_t)(attr_val);
    acc = (uint16_t)((acc) & (0xFFFEU));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD22EU, (uint16_t)(0x42c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xD22EU, (uint16_t)(0x428))));
    data_seg = (uint16_t)(mem_rd16(0xD22EU, (uint16_t)(0x42a)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x1000U)) == (0U)) { goto L_02a7; }
    acc = (uint16_t)(attr_val);
    acc = (uint16_t)((acc) & (0xFFFEU));
    acc = (uint16_t)((acc) + 1U);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD22EU, (uint16_t)(0x42c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xD22EU, (uint16_t)(0x428))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x1000U)) == (0U)) { goto L_025e; }
L_02a7:;
    acc = (uint16_t)(src_reg);
    acc = (uint16_t)((acc) & (0xFU));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x3f), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3f))) & (0xFFF0U)));
L_02b4:;
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x3f), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3f))) | (acc)));
    goto L_033a;
L_02ba:;
    acc = (uint16_t)(src_reg);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x4U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    acc = (uint16_t)((acc) & (0xF0U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x3c), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3c))) & (0xFF0FU)));
    goto L_026b;
L_02cd:;
    acc = (uint16_t)(src_reg);
    acc = (uint16_t)((acc) & (0xFU));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x3d), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3d))) & (0xFFF0U)));
L_02da:;
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x3d), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3d))) | (acc)));
    goto L_033a;
L_02df:;
    acc = (uint16_t)(src_reg);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x4U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    acc = (uint16_t)((acc) & (0xF0U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x3d), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3d))) & (0xFF0FU)));
    goto L_02da;
L_02f2:;
    acc = (uint16_t)(src_reg);
    acc = (uint16_t)((acc) & (0xFU));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x3e), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3e))) & (0xFFF0U)));
L_02ff:;
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x3e), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3e))) | (acc)));
    goto L_033a;
L_0304:;
    acc = (uint16_t)(src_reg);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x4U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    acc = (uint16_t)((acc) & (0xF0U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x3e), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3e))) & (0xFF0FU)));
    goto L_02ff;
L_0317:;
    acc = (uint16_t)(src_reg);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x4U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    acc = (uint16_t)((acc) & (0xF0U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x3f), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3f))) & (0xFF0FU)));
    goto L_02b4;
L_032a:;
    acc = (uint16_t)(src_reg);
    acc = (uint16_t)((acc) & (0xFU));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x40), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x40))) & (0xFFF0U)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x40), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x40))) | (acc)));
L_033a:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_00d6;
L_033e:;
    if (((attr_val) & (0x1U)) != (0U)) { goto L_0348; }
    goto L_041d;
L_0348:;
    acc = (uint16_t)(attr_val);
    acc = (uint16_t)((acc) & (0xFFFEU));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD22EU, (uint16_t)(0x42c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xD22EU, (uint16_t)(0x428))));
    data_seg = (uint16_t)(mem_rd16(0xD22EU, (uint16_t)(0x42a)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x1000U)) != (0U)) { goto L_0368; }
    goto L_041d;
L_0368:;
    acc = (uint16_t)(attr_val);
    acc = (uint16_t)((acc) & (0xFFFEU));
    acc = (uint16_t)((acc) + 1U);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD22EU, (uint16_t)(0x42c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xD22EU, (uint16_t)(0x428))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x1000U)) == (0U)) { goto L_0384; }
    goto L_041d;
L_0384:;
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_0386:;
    if ((int16_t)(src_reg) >= (int16_t)(0x5U)) { goto L_03a3; }
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD22EU, (uint16_t)(0x42e))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (win_id));
    data_seg = (uint16_t)(elem_id);
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa))) == (0x0U)) { goto L_03a3; }
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0386;
L_03a3:;
    if ((int16_t)(src_reg) < (int16_t)(0x5U)) { goto L_03ad; }
    acc = rom_fatal_trap(0U);
L_03ad:;
    acc = (uint16_t)(attr_val);
    acc = (uint16_t)((acc) - 1U);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD22EU, (uint16_t)(0x42c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xD22EU, (uint16_t)(0x428))));
    data_reg = (uint16_t)(mem_rd16(0xD22EU, (uint16_t)(0x42a)));
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3c)));
    acc = (uint16_t)((acc) & (0xFU));
    flags = (uint16_t)(acc);
    base_reg = (uint16_t)(src_reg);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    base_reg = (uint16_t)(((uint16_t)(base_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    base_reg = (uint16_t)((base_reg) + (slot_idx));
    ext_seg = (uint16_t)(status);
    dst_reg = (uint16_t)(flags);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (tmp_val));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 6)));
    mem_fpu_wr32(ext_seg, (uint16_t)(base_reg + 6), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 6)))));
    base_reg = (uint16_t)(src_reg);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    base_reg = (uint16_t)(((uint16_t)(base_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    base_reg = (uint16_t)((base_reg) + (slot_idx));
    dst_reg = (uint16_t)(flags);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (tmp_val));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xa)));
    mem_fpu_wr32(ext_seg, (uint16_t)(base_reg + 0xa), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xa)))));
    acc = (uint16_t)(src_reg);
    acc = (uint16_t)((acc) & (0xFU));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x3c), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3c))) & (0xFFF0U)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x3c), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3c))) | (acc)));
L_041d:;
    return acc;
}

/* ============================================================================
 * D272:0000 (phys 0xD2720..0xD28CB, size=428B)
 * Hardware revision checksum/validation: ipc_send
 * ============================================================================ */
uint16_t cal_rev_chk_ipc_send(void)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t entry_id = 0U;
    uint16_t err_code = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xD272U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)err_code; (void)mode_val; (void)range_hi; (void)range_lo; (void)tmp_val;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0000U));
    if ((acc) != (0xDEADU)) { goto L_0032; }
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0002U));
    if ((acc) != (0x2152U)) { goto L_0032; }
    acc = (uint16_t)(mem_rd16(0xD272U, (uint16_t)(0x1b4)));
    data_reg = (uint16_t)(mem_rd16(0xD272U, (uint16_t)(0x1b6)));
    rec_seg = (uint16_t)(acc);
    rec_off = (uint16_t)(data_reg);
    goto L_0049;
L_0032:;
    mem_wr8(0x3C00U, 0x0018U, (uint8_t)(0x0U));
    acc = (uint16_t)(frame_bp - 0x2f);
    data_reg = (uint16_t)(0x1130U);
    rec_seg = (uint16_t)(acc);
    rec_off = (uint16_t)(data_reg);
    err_code = (uint16_t)(0x0U);
L_0049:;
    acc = rom_str_ncopy(5U, mem_rd16(0xD272U, (uint16_t)(0x1b8)), mem_rd16(0xD272U, (uint16_t)(0x1ba)), rec_seg, rec_off, 0xBU);
    acc = (uint16_t)(mem_rd16(0xD272U, (uint16_t)(0x1bc)));
    data_reg = (uint16_t)(mem_rd16(0xD272U, (uint16_t)(0x1be)));
    attr_val = (uint16_t)(acc);
    step_cnt = (uint16_t)(data_reg);
    flags = (uint16_t)(0x0U);
    range_hi = (uint16_t)(0x64U);
    acc = (uint16_t)(mem_rd16(0x1896U, 0x0000U));
    range_lo = (uint16_t)(acc);
L_0089:;
    if ((int16_t)(flags) < (int16_t)(0x44U)) { goto L_0092; }
    goto L_01a6;
L_0092:;
    acc = (uint16_t)(flags);
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)((acc) + 1U);
    cur_val = (uint16_t)(acc);
    src_reg = (uint16_t)(slot_idx);
L_00a1:;
    if ((int16_t)(src_reg) <= (int16_t)(cur_val)) { goto L_00a9; }
    goto L_01a0;
L_00a9:;
    if ((int16_t)(src_reg) < (int16_t)(0x88U)) { goto L_00b2; }
    goto L_019c;
L_00b2:;
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD272U, (uint16_t)(0x1c8))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xD272U, (uint16_t)(0x1c4))));
    data_seg = (uint16_t)(mem_rd16(0xD272U, (uint16_t)(0x1c6)));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg))) != (0x0U)) { goto L_00cd; }
    goto L_019c;
L_00cd:;
    mode_val = (uint16_t)(src_reg);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x2e, 0x1130U, 0x6U, 0U);
L_00e8:;
    acc = rom_ipc_recv(5U, mem_rd16(0x1896U, 0x0000U), frame_bp - 0x28, 0x1130U, 0x14U, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_00e8; }
    status = (uint16_t)(0x0U);
    acc = (uint16_t)(flags);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD272U, (uint16_t)(0x1ca))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (attr_val));
    data_reg = (uint16_t)(step_cnt);
    acc = (uint16_t)((acc) + (0xBU));
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(data_reg);
L_0123:;
    dst_reg = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(0x1130U);
    dst_reg = (uint16_t)((dst_reg) + (status));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg - 0x24))) & 0xFFU));
    entry_id = (uint16_t)((uint8_t)(acc & 0xFFU));
    if ((acc) == (0x20U)) { goto L_014c; }
    if ((int16_t)(status) >= (int16_t)(0x8U)) { goto L_014c; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    limit_val = (uint16_t)((limit_val) + 1U);
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(entry_id) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)((uint8_t)(acc & 0xFFU)));
    status = (uint16_t)((status) + 1U);
    goto L_0123;
L_014c:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    status = (uint16_t)(0x0U);
    acc = (uint16_t)(flags);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD272U, (uint16_t)(0x1ca))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (attr_val));
    data_reg = (uint16_t)(step_cnt);
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(data_reg);
L_016b:;
    dst_reg = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(0x1130U);
    dst_reg = (uint16_t)((dst_reg) + (status));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg - 0x1c))) & 0xFFU));
    entry_id = (uint16_t)((uint8_t)(acc & 0xFFU));
    if ((acc) == (0x20U)) { goto L_0194; }
    if ((int16_t)(status) >= (int16_t)(0x8U)) { goto L_0194; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    limit_val = (uint16_t)((limit_val) + 1U);
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(entry_id) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)((uint8_t)(acc & 0xFFU)));
    status = (uint16_t)((status) + 1U);
    goto L_016b;
L_0194:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    goto L_01a0;
L_019c:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_00a1;
L_01a0:;
    flags = (uint16_t)((flags) + 1U);
    goto L_0089;
L_01a6:;
    return acc;
}
