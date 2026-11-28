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
 * 8AAD:022E (phys 0x8ACFE..0x8AEC5, size=456B, 176 insns)
 * ============================================================================ */
uint16_t b1_8aad_022e(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x8AADU, es = 0x8AADU, ss = 0x1130U, cs = 0x8AADU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x12U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x2U));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x1U));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6f0)));
    ds = b1_rd16(cs, (uint16_t)((0x6f0) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2U);
    if ((cmp_a) != (cmp_b)) goto L_0254;
    goto L_03f0;
L_0254:;
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a317_175b(); /* A317:175B */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_027d;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x126U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xE63AU, 0x0000U, ax, dx); /* ext_report_instrument_error */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_03f0;
L_027d:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x12);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a317_021f(); /* A317:021F */
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x14U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x780U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00CU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_call_far(0xF1D1U, 0x0046U, ax, dx);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_call_far(0x847EU, 0x012CU, ax, dx); /* ipc_send_display_sync */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_88f6_09ca(); /* 88F6:09CA */
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xAU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x776U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00CU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3EU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x738U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00CU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6fe)));
    ds = b1_rd16(cs, (uint16_t)((0x6fe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    ax = b1_a6b6_0bc3(); /* A6B6:0BC3 */
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x708)));
    ds = b1_rd16(cs, (uint16_t)((0x708) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0x0U));
L_0315:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))); cmp_b = (uint16_t)(0x7U);
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_0358;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc)));
    if ((cmp_a) == (cmp_b)) goto L_0339;
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x706))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x702)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x704)));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_033f;
L_0339:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    goto L_0343;
L_033f:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
L_0343:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x9U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))));
    ax = b1_a006_0255(); /* A006:0255 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0xa))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(cmp_a));
    goto L_0315;
L_0358:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x796U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_01d3(); /* A6B6:01D3 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_01d3(); /* A6B6:01D3 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a9ff_00de(); /* A9FF:00DE */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) == (cmp_b)) goto L_03a7;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))));
    ax = b1_a927_0489(); /* A927:0489 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_03a7:;
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8a6b_0352(); /* 8A6B:0352 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a9ff_00de(); /* A9FF:00DE */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_03d5;
    ax = b1_a6b6_0af5(); /* A6B6:0AF5 */
L_03d5:;
    ax = b1_call_far(0xF1D1U, 0x006CU, ax, dx);
    ax = b1_83aa_0211(); /* 83AA:0211 */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))));
    ax = b1_a317_02b1(); /* A317:02B1 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_03f0:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 8AAD:03F6 (phys 0x8AEC6..0x8AF0B, size=70B, 28 insns)
 * ============================================================================ */
uint16_t b1_8aad_03f6(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x8AADU, es = 0x8AADU, ss = 0x1130U, cs = 0x8AADU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x708)));
    ds = b1_rd16(cs, (uint16_t)((0x708) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x706))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x702)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x704)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0424;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_0427;
L_0424:;
    ax = (uint16_t)(0x1U);
L_0427:;
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_8aad_045b(); /* 8AAD:045B */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 8AAD:043C (phys 0x8AF0C..0x8AF2A, size=31B, 16 insns)
 * ============================================================================ */
uint16_t b1_8aad_043c(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x8AADU, es = 0x8AADU, ss = 0x1130U, cs = 0x8AADU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 6)));
    cmp_a = (uint16_t)((ax) - 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ds, (uint16_t)(di + 6), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8aad_045b(); /* 8AAD:045B */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 8AAD:045B (phys 0x8AF2B..0x8B10C, size=482B, 184 insns)
 * ============================================================================ */
uint16_t b1_8aad_045b(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x8AADU, es = 0x8AADU, ss = 0x1130U, cs = 0x8AADU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x10U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0x1U));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0474;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x7U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_048c;
L_0474:;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xFBU);
L_0480:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xE63AU, 0x0000U, ax, dx); /* ext_report_instrument_error */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_0637;
L_048c:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_04b4;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x10DU);
    goto L_0480;
L_04b4:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a317_021f(); /* A317:021F */
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_call_far(0xF1D1U, 0x0046U, ax, dx);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_04e2;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x2U));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0x0U));
    goto L_04ec;
L_04e2:;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x1U));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0x1U));
L_04ec:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x708)));
    ds = b1_rd16(cs, (uint16_t)((0x708) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    if ((cmp_a) != (cmp_b)) goto L_0575;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6f4)));
    ds = b1_rd16(cs, (uint16_t)((0x6f4) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    if ((cmp_a) != (cmp_b)) goto L_0575;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x6fc))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x6f8)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6fa)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp + 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_01d3(); /* A6B6:01D3 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp + 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a927_0489(); /* A927:0489 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp + 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    ax = b1_a9ff_00de(); /* A9FF:00DE */
L_0551:;
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))));
    ax = b1_8a6b_0352(); /* 8A6B:0352 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))));
L_056d:;
    ax = b1_a9ff_00de(); /* A9FF:00DE */
    goto L_05f9;
L_0575:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x6fc))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x6f8)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6fa)));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    if ((cmp_a) != (cmp_b)) goto L_05ae;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6f4)));
    ds = b1_rd16(cs, (uint16_t)((0x6f4) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    if ((cmp_a) == (cmp_b)) goto L_05ae;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp + 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a927_0489(); /* A927:0489 */
    goto L_0551;
L_05ae:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x6fc))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x6f8)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6fa)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) != (cmp_b)) goto L_05e9;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp + 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a927_0489(); /* A927:0489 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp + 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    goto L_056d;
L_05e9:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp + 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a927_0489(); /* A927:0489 */
L_05f9:;
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6f0)));
    ds = b1_rd16(cs, (uint16_t)((0x6f0) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2U);
    if ((cmp_a) != (cmp_b)) goto L_061c;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x9U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a006_0255(); /* A006:0255 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_061c:;
    ax = b1_call_far(0xF1D1U, 0x006CU, ax, dx);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))));
    ax = b1_a317_02b1(); /* A317:02B1 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_83aa_0211(); /* 83AA:0211 */
L_0637:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 8AAD:063D (phys 0x8B10D..0x8B1BE, size=178B, 79 insns)
 * ============================================================================ */
uint16_t b1_8aad_063d(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x8AADU, es = 0x8AADU, ss = 0x1130U, cs = 0x8AADU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0xFFFFU));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x1U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a9ff_00de(); /* A9FF:00DE */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a9ff_00de(); /* A9FF:00DE */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_01d3(); /* A6B6:01D3 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x794U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_01d3(); /* A6B6:01D3 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xBU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_01d3(); /* A6B6:01D3 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(0x0U));
L_06b2:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0x7U);
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_06d0;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    ax = b1_a927_0489(); /* A927:0489 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 6))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(cmp_a));
    goto L_06b2;
L_06d0:;
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2CU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x70CU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00CU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CF28:0000 (phys 0xCF280..0xCF2EF, size=112B, 46 insns)
 * ============================================================================ */
uint16_t b1_cf28_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCF28U, es = 0xCF28U, ss = 0x1130U, cs = 0xCF28U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x14U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2AU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12)));
    cmp_a = (uint16_t)((ax) - (0x4U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x5U);
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_0056;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_003c;
    case 1U: goto L_004c;
    case 2U: goto L_0056;
    case 3U: goto L_0056;
    case 4U: goto L_0056;
    case 5U: goto L_0044;
    default: break;
    }
L_003c:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x650)))); /* fld qword ptr cs:[0x650] */
    goto L_0052;
L_0044:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x658)))); /* fld qword ptr cs:[0x658] */
    goto L_0052;
L_004c:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x660)))); /* fld qword ptr cs:[0x660] */
L_0052:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0xc] */
    (void)b1_fpu_pop();
L_0056:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 4)))); /* fld dword ptr [bp - 4] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0xc] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x14] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr [bp - 0x14] */
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CF28:0070 (phys 0xCF2F0..0xCF357, size=104B, 42 insns)
 * ============================================================================ */
uint16_t b1_cf28_0070(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCF28U, es = 0xCF28U, ss = 0x1130U, cs = 0xCF28U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2AU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12)));
    cmp_a = (uint16_t)((ax) - (0x4U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x5U);
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_00c6;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_00ac;
    case 1U: goto L_00bc;
    case 2U: goto L_00c6;
    case 3U: goto L_00c6;
    case 4U: goto L_00c6;
    case 5U: goto L_00b4;
    default: break;
    }
L_00ac:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x650)))); /* fld qword ptr cs:[0x650] */
    goto L_00c2;
L_00b4:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x658)))); /* fld qword ptr cs:[0x658] */
    goto L_00c2;
L_00bc:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x660)))); /* fld qword ptr cs:[0x660] */
L_00c2:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0xc] */
    (void)b1_fpu_pop();
L_00c6:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0xc] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul dword ptr [bp - 4] */
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CF28:00D8 (phys 0xCF358..0xCF3A1, size=74B, 37 insns)
 * ============================================================================ */
uint16_t b1_cf28_00d8(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCF28U, es = 0xCF28U, ss = 0x1130U, cs = 0xCF28U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x10U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2BU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2CU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 4)))); /* fld dword ptr [bp - 4] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul dword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x10] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr [bp - 0x10] */
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CF28:0122 (phys 0xCF3A2..0xCF3EB, size=74B, 37 insns)
 * ============================================================================ */
uint16_t b1_cf28_0122(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCF28U, es = 0xCF28U, ss = 0x1130U, cs = 0xCF28U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x10U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2BU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x14U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12))));
    ax = b1_a261_0000(); /* A261:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 4)))); /* fld dword ptr [bp - 4] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul dword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x10] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr [bp - 0x10] */
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CF28:016C (phys 0xCF3EC..0xCF42D, size=66B, 33 insns)
 * ============================================================================ */
uint16_t b1_cf28_016c(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCF28U, es = 0xCF28U, ss = 0x1130U, cs = 0xCF28U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2BU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2CU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 4)))); /* fld dword ptr [bp - 4] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul dword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp + 0xa] */
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CF28:01AE (phys 0xCF42E..0xCF45B, size=46B, 25 insns)
 * ============================================================================ */
uint16_t b1_cf28_01ae(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCF28U, es = 0xCF28U, ss = 0x1130U, cs = 0xCF28U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2BU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 4)))); /* fld dword ptr [bp - 4] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp + 0x12] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp + 0xa] */
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CF28:01DC (phys 0xCF45C..0xCF4BD, size=98B, 47 insns)
 * ============================================================================ */
uint16_t b1_cf28_01dc(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCF28U, es = 0xCF28U, ss = 0x1130U, cs = 0xCF28U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x14U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2BU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2AU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2CU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0xc)))); /* fld dword ptr [bp - 0xc] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul dword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x14] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 4)))); /* fld dword ptr [bp - 4] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr [bp + 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x14] */
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CF28:023E (phys 0xCF4BE..0xCF4F7, size=58B, 31 insns)
 * ============================================================================ */
uint16_t b1_cf28_023e(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCF28U, es = 0xCF28U, ss = 0x1130U, cs = 0xCF28U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2BU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 4)))); /* fld dword ptr [bp - 4] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp + 0x12] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0xc] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr [bp + 0x1a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0xc] */
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CF28:0278 (phys 0xCF4F8..0xCF559, size=98B, 47 insns)
 * ============================================================================ */
uint16_t b1_cf28_0278(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCF28U, es = 0xCF28U, ss = 0x1130U, cs = 0xCF28U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x14U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2BU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2AU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2CU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0xc)))); /* fld dword ptr [bp - 0xc] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul dword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x14] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr [bp - 0x14] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub dword ptr [bp - 4] */
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CF28:02DA (phys 0xCF55A..0xCF5BB, size=98B, 47 insns)
 * ============================================================================ */
uint16_t b1_cf28_02da(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCF28U, es = 0xCF28U, ss = 0x1130U, cs = 0xCF28U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x14U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2BU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x13U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12))));
    ax = b1_a261_0000(); /* A261:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x14U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12))));
    ax = b1_a261_0000(); /* A261:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0xc)))); /* fld dword ptr [bp - 0xc] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul dword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x14] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr [bp - 0x14] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub dword ptr [bp - 4] */
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CF28:033C (phys 0xCF5BC..0xCF5FD, size=66B, 31 insns)
 * ============================================================================ */
uint16_t b1_cf28_033c(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCF28U, es = 0xCF28U, ss = 0x1130U, cs = 0xCF28U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x29U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) != (cmp_b)) goto L_0374;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_016c(); /* CF28:016C */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp + 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp + 0xa] */
    (void)b1_fpu_pop();
L_0374:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CF28:037E (phys 0xCF5FE..0xCF621, size=36B, 18 insns)
 * ============================================================================ */
uint16_t b1_cf28_037e(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCF28U, es = 0xCF28U, ss = 0x1130U, cs = 0xCF28U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x29U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12))));
    b1_fpu_misc(/* wait  */ 0U);
    return ax;
}

/* ============================================================================
 * CEF6:06C2 (phys 0xCF622..0xCF63F, size=30B, 13 insns)
 * ============================================================================ */
uint16_t b1_cef6_06c2(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCEF6U, es = 0xCEF6U, ss = 0x1130U, cs = 0xCEF6U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_00d8(); /* CF28:00D8 */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp + 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp + 0xa] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CF28:03C0 (phys 0xCF640..0xCF681, size=66B, 31 insns)
 * ============================================================================ */
uint16_t b1_cf28_03c0(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCF28U, es = 0xCF28U, ss = 0x1130U, cs = 0xCF28U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x29U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) != (cmp_b)) goto L_03f8;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_0122(); /* CF28:0122 */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp + 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp + 0xa] */
    (void)b1_fpu_pop();
L_03f8:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CF28:0402 (phys 0xCF682..0xCF6C3, size=66B, 31 insns)
 * ============================================================================ */
uint16_t b1_cf28_0402(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCF28U, es = 0xCF28U, ss = 0x1130U, cs = 0xCF28U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x28U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x7U);
    if ((cmp_a) == (cmp_b)) goto L_043a;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_0000(); /* CF28:0000 */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp + 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp + 0xa] */
    (void)b1_fpu_pop();
L_043a:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CF28:0444 (phys 0xCF6C4..0xCF705, size=66B, 31 insns)
 * ============================================================================ */
uint16_t b1_cf28_0444(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCF28U, es = 0xCF28U, ss = 0x1130U, cs = 0xCF28U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x28U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x7U);
    if ((cmp_a) == (cmp_b)) goto L_047c;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_0070(); /* CF28:0070 */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp + 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp + 0xa] */
    (void)b1_fpu_pop();
L_047c:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CF28:0486 (phys 0xCF706..0xCF747, size=66B, 31 insns)
 * ============================================================================ */
uint16_t b1_cf28_0486(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCF28U, es = 0xCF28U, ss = 0x1130U, cs = 0xCF28U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x29U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) != (cmp_b)) goto L_04be;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_01dc(); /* CF28:01DC */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp + 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp + 0xa] */
    (void)b1_fpu_pop();
L_04be:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CF28:04C8 (phys 0xCF748..0xCF789, size=66B, 31 insns)
 * ============================================================================ */
uint16_t b1_cf28_04c8(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCF28U, es = 0xCF28U, ss = 0x1130U, cs = 0xCF28U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x29U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) != (cmp_b)) goto L_0500;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_0278(); /* CF28:0278 */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp + 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp + 0xa] */
    (void)b1_fpu_pop();
L_0500:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CF28:050A (phys 0xCF78A..0xCF7CB, size=66B, 31 insns)
 * ============================================================================ */
uint16_t b1_cf28_050a(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCF28U, es = 0xCF28U, ss = 0x1130U, cs = 0xCF28U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x29U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) != (cmp_b)) goto L_0542;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_02da(); /* CF28:02DA */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp + 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp + 0xa] */
    (void)b1_fpu_pop();
L_0542:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CF28:054C (phys 0xCF7CC..0xCF84D, size=130B, 61 insns)
 * ============================================================================ */
uint16_t b1_cf28_054c(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCF28U, es = 0xCF28U, ss = 0x1130U, cs = 0xCF28U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x16U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x29U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) != (cmp_b)) goto L_05c4;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2BU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2AU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2CU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0xe)))); /* fld dword ptr [bp - 0xe] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul dword ptr [bp - 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x16), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x16] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 6)))); /* fld dword ptr [bp - 6] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr [bp + 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x16] */
    goto L_05c8;
L_05c4:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
L_05c8:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CF28:05CE (phys 0xCF84E..0xCF8CF, size=130B, 61 insns)
 * ============================================================================ */
uint16_t b1_cf28_05ce(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCF28U, es = 0xCF28U, ss = 0x1130U, cs = 0xCF28U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x16U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x29U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) != (cmp_b)) goto L_0646;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2BU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2AU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2CU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0xe)))); /* fld dword ptr [bp - 0xe] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul dword ptr [bp - 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x16), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x16] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr [bp - 0x16] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub dword ptr [bp - 6] */
    goto L_064a;
L_0646:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
L_064a:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CF8F:0000 (phys 0xCF8F0..0xCF9E1, size=242B, 98 insns)
 * ============================================================================ */
uint16_t b1_cf8f_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCF8FU, es = 0xCF8FU, ss = 0x1130U, cs = 0xCF8FU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8)));
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2AU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0xa)))); /* fld dword ptr [bp - 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr cs:[0x1e0] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_003f;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_003f;
    goto L_00ec;
L_003f:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0xa)))); /* fld dword ptr [bp - 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr cs:[0x1e8] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) < (uint16_t)(cmp_b)) goto L_0059;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_0059;
    goto L_00ec;
L_0059:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_aa85_0000(); /* AA85:0000 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_aad3_0035(); /* AAD3:0035 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x1f0)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1f2)));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fimul word ptr [bp - 0xc] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd dword ptr [bp - 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0xa), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0xa] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0xa)))); /* fld dword ptr [bp - 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr cs:[0x1e0] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) >= (uint16_t)(cmp_b)) goto L_00b8;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x1e0)))); /* fld qword ptr cs:[0x1e0] */
    goto L_00cf;
L_00b8:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0xa)))); /* fld dword ptr [bp - 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr cs:[0x1e8] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_00d3;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x1e8)))); /* fld qword ptr cs:[0x1e8] */
L_00cf:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0xa), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0xa] */
    (void)b1_fpu_pop();
L_00d3:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2AU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_01d3(); /* A6B6:01D3 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_8b27_00e9(); /* 8B27:00E9 */
L_00ec:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CF8F:00F2 (phys 0xCF9E2..0xCFACF, size=238B, 97 insns)
 * ============================================================================ */
uint16_t b1_cf8f_00f2(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCF8FU, es = 0xCF8FU, ss = 0x1130U, cs = 0xCF8FU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x2EU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8)));
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2BU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0xa)))); /* fld dword ptr [bp - 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr cs:[0x1f4] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_0131;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0131;
    goto L_01da;
L_0131:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0xa)))); /* fld dword ptr [bp - 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr cs:[0x1e8] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) < (uint16_t)(cmp_b)) goto L_014b;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_014b;
    goto L_01da;
L_014b:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_aa85_0000(); /* AA85:0000 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_aad3_0035(); /* AAD3:0035 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x1f0)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1f2)));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fimul word ptr [bp - 0xc] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd dword ptr [bp - 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0xa), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0xa] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0xa)))); /* fld dword ptr [bp - 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr cs:[0x1f4] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) >= (uint16_t)(cmp_b)) goto L_01aa;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x1f4)))); /* fld qword ptr cs:[0x1f4] */
    goto L_01c1;
L_01aa:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0xa)))); /* fld dword ptr [bp - 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr cs:[0x1e8] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_01c5;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x1e8)))); /* fld qword ptr cs:[0x1e8] */
L_01c1:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0xa), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0xa] */
    (void)b1_fpu_pop();
L_01c5:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0xa)))); /* fld dword ptr [bp - 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x1e), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x1e] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x2e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_ced3_01b2(); /* CED3:01B2 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_01da:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CF8F:0200 (phys 0xCFAF0..0xCFB8D, size=158B, 73 insns)
 * ============================================================================ */
uint16_t b1_cf8f_0200(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCF8FU, es = 0xCF8FU, ss = 0x1130U, cs = 0xCF8FU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x174)))); /* fld qword ptr cs:[0x174] */
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x170)));
    ds = b1_rd16(cs, (uint16_t)((0x170) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0xc), (uint32_t)((uint32_t)b1_fpu_top())); /* fst dword ptr [di + 0xc] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x174)))); /* fld qword ptr cs:[0x174] */
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x17c)));
    ds = b1_rd16(cs, (uint16_t)((0x17c) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fst dword ptr [di] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 8), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 8] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x180)))); /* fld qword ptr cs:[0x180] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 4), (uint32_t)((uint32_t)b1_fpu_top())); /* fst dword ptr [di + 4] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0xc), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0xc] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x18a))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x188))));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x29U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2AU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1CU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x144U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x49U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x18a))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x188))));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x29U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2AU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1CU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x144U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x49U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_86ec_02e7(); /* 86EC:02E7 */
    cmp_a = (uint16_t)((sp) + (0x30U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CF8F:029E (phys 0xCFB8E..0xCFC5E, size=209B, 94 insns)
 * ============================================================================ */
uint16_t b1_cf8f_029e(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCF8FU, es = 0xCF8FU, ss = 0x1130U, cs = 0xCF8FU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xBU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) != (cmp_b)) goto L_02c6;
    ax = b1_8821_0000(); /* 8821:0000 */
    goto L_0369;
L_02c6:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x18c)))); /* fld qword ptr cs:[0x18c] */
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x170)));
    ds = b1_rd16(cs, (uint16_t)((0x170) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 8), (uint32_t)((uint32_t)b1_fpu_top())); /* fst dword ptr [di + 8] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x14), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x14] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x174)))); /* fld qword ptr cs:[0x174] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fst dword ptr [di] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0xc), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0xc] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x194)))); /* fld qword ptr cs:[0x194] */
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x17c)));
    ds = b1_rd16(cs, (uint16_t)((0x17c) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fst dword ptr [di] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 8), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 8] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x180)))); /* fld qword ptr cs:[0x180] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 4), (uint32_t)((uint32_t)b1_fpu_top())); /* fst dword ptr [di + 4] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0xc), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0xc] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x19e))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x19c))));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x29U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2BU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1CU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x142U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x48U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x19e))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x19c))));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x29U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2BU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1CU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x142U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x48U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_86ec_02e7(); /* 86EC:02E7 */
    cmp_a = (uint16_t)((sp) + (0x30U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0369:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CFC9:0000 (phys 0xCFC90..0xCFCD4, size=69B, 31 insns)
 * ============================================================================ */
uint16_t b1_cfc9_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCFC9U, es = 0xCFC9U, ss = 0x1130U, cs = 0xCFC9U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x10U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(cs, (uint16_t)(0x668)))); /* fild word ptr cs:[0x668] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x10] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x660)))); /* fld qword ptr cs:[0x660] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub qword ptr cs:[0x658] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr [bp - 0x10] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)((ax) + (0x1F40U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF9CAU, 0x0020U, ax, dx); /* ext_fpu_load_i16 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr cs:[0x658] */
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CFC9:0045 (phys 0xCFCD5..0xCFCFE, size=42B, 22 insns)
 * ============================================================================ */
uint16_t b1_cfc9_0045(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCFC9U, es = 0xCFC9U, ss = 0x1130U, cs = 0xCFC9U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x5CU));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CFC9:006F (phys 0xCFCFF..0xCFDA4, size=166B, 74 insns)
 * ============================================================================ */
uint16_t b1_cfc9_006f(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCFC9U, es = 0xCFC9U, ss = 0x1130U, cs = 0xCFC9U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xEU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0x5DU));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x66a)));
    ds = b1_rd16(cs, (uint16_t)((0x66a) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x66a)));
    ds = b1_rd16(cs, (uint16_t)((0x66a) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xF5F3U, 0x0F3CU, ax, dx);
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_00d0;
L_00cb:;
    ax = (uint16_t)(0x8000U);
    goto L_010f;
L_00d0:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))); cmp_b = (uint16_t)(0x1F40U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_010c;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_00f0;
    ax = (uint16_t)(0xF000U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xE1U);
    goto L_0101;
L_00f0:;
    ax = (uint16_t)(0xF000U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xE2U);
L_0101:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xE29DU, 0x0000U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0xEU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_00cb;
L_010c:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
L_010f:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CFC9:0115 (phys 0xCFDA5..0xCFE1B, size=119B, 49 insns)
 * ============================================================================ */
uint16_t b1_cfc9_0115(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCFC9U, es = 0xCFC9U, ss = 0x1130U, cs = 0xCFC9U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x10U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x672))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x66e)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x670)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2BU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1e)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0165;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)(0U - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp + 0xa), (uint16_t)(ax));
L_0165:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_cfc9_0000(); /* CFC9:0000 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv dword ptr [bp - 4] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x10] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fld1  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr [bp - 0x10] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x14), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x14] */
    (void)b1_fpu_pop();
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CFC9:018C (phys 0xCFE1C..0xCFF33, size=280B, 115 insns)
 * ============================================================================ */
uint16_t b1_cfc9_018c(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCFC9U, es = 0xCFC9U, ss = 0x1130U, cs = 0xCFC9U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x20U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2BU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_ce83_0000(); /* CE83:0000 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0xc), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0xc] */
    (void)b1_fpu_pop();
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_ce83_0000(); /* CE83:0000 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub dword ptr [bp - 0xc] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 8), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 8] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 8)))); /* fld dword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr cs:[0x674] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_0241;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 8)))); /* fld dword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr cs:[0x67c] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) < (uint16_t)(cmp_b)) goto L_0241;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(cs, (uint16_t)(0x684)))); /* fild word ptr cs:[0x684] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x18), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x18] */
    (void)b1_fpu_pop();
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_ce83_0000(); /* CE83:0000 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub dword ptr [bp - 0xc] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr [bp - 0x18] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 8), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 8] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 8)))); /* fld dword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr cs:[0x674] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_0241;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 8)))); /* fld dword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr cs:[0x67c] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) < (uint16_t)(cmp_b)) goto L_0241;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fld1  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 8), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 8] */
    (void)b1_fpu_pop();
L_0241:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x68a))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x686)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x688)));
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(dx));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 8)))); /* fld dword ptr [bp - 8] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x10) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x58), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x58] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0xc)))); /* fld dword ptr [bp - 0xc] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv dword ptr [bp - 4] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x20), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x20] */
    (void)b1_fpu_pop();
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_ce83_0000(); /* CE83:0000 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub dword ptr [bp - 0xc] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr [bp - 0x20] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv dword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x18), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x18] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x10) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x54)))); /* fld dword ptr [di + 0x54] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr [bp - 0x18] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x50), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x50] */
    (void)b1_fpu_pop();
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CFC9:02A4 (phys 0xCFF34..0xCFF76, size=67B, 32 insns)
 * ============================================================================ */
uint16_t b1_cfc9_02a4(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCFC9U, es = 0xCFC9U, ss = 0x1130U, cs = 0xCFC9U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((si) - (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
L_02ae:;
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_02e1;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_9cba_1110(); /* 9CBA:1110 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_02de;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2U);
    if ((cmp_a) == (cmp_b)) goto L_02d5;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) != (cmp_b)) goto L_02de;
L_02d5:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_cfc9_018c(); /* CFC9:018C */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_02de:;
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    goto L_02ae;
L_02e1:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CFC9:02E7 (phys 0xCFF77..0xD0009, size=147B, 61 insns)
 * ============================================================================ */
uint16_t b1_cfc9_02e7(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCFC9U, es = 0xCFC9U, ss = 0x1130U, cs = 0xCFC9U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x40U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1c);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x29U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1c))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) == (cmp_b)) goto L_032d;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x68c)));
    ds = b1_rd16(cs, (uint16_t)((0x68c) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_032d;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1e))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0374;
L_032d:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a1e9_03c0(); /* A1E9:03C0 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_cfc9_03b6(); /* CFC9:03B6 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_0369;
    b1_wr16(ss, (uint16_t)(bp - 0x38), (uint16_t)(0x1U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x40);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_ceb7_0000(); /* CEB7:0000 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0369:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_cfc9_018c(); /* CFC9:018C */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0374:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CFC9:037A (phys 0xD000A..0xD0045, size=60B, 26 insns)
 * ============================================================================ */
uint16_t b1_cfc9_037a(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCFC9U, es = 0xCFC9U, ss = 0x1130U, cs = 0xCFC9U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x1CU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1c);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a1e9_0524(); /* A1E9:0524 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1c);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_cfc9_03b6(); /* CFC9:03B6 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    ax = b1_cfc9_02a4(); /* CFC9:02A4 */
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CFC9:03B6 (phys 0xD0046..0xD00A7, size=98B, 38 insns)
 * ============================================================================ */
uint16_t b1_cfc9_03b6(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCFC9U, es = 0xCFC9U, ss = 0x1130U, cs = 0xCFC9U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
    cmp_a = (uint16_t)((si) - (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
L_03c5:;
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_040f;
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp + 0xe)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_cfc9_006f(); /* CFC9:006F */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x8000U);
    if ((cmp_a) != (cmp_b)) goto L_03f5;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x1U));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x0U));
L_03f5:;
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp + 0xe)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_cfc9_0115(); /* CFC9:0115 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    goto L_03c5;
L_040f:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CFC9:0418 (phys 0xD00A8..0xD00FF, size=88B, 37 insns)
 * ============================================================================ */
uint16_t b1_cfc9_0418(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCFC9U, es = 0xCFC9U, ss = 0x1130U, cs = 0xCFC9U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x1CU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1c);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a1e9_0524(); /* A1E9:0524 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    cmp_a = (uint16_t)((si) - (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
L_0432:;
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0465;
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (bp)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ds = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di - 0x1c)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x672))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x66e)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x670)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x12))));
    ax = b1_cfc9_0115(); /* CFC9:0115 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    goto L_0432;
L_0465:;
    ax = b1_cfc9_02a4(); /* CFC9:02A4 */
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CFC9:0470 (phys 0xD0100..0xD01E9, size=234B, 98 insns)
 * ============================================================================ */
uint16_t b1_cfc9_0470(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCFC9U, es = 0xCFC9U, ss = 0x1130U, cs = 0xCFC9U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x2EU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_cfc9_0115(); /* CFC9:0115 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    ax = b1_a1e9_02d3(); /* A1E9:02D3 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(ax));
    cmp_a = (uint16_t)((si) - (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
L_049b:;
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12)));
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_04a3;
    goto L_0554;
L_04a3:;
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (bp)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ds = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di - 0x10)));
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_04ba;
    goto L_0545;
L_04ba:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x16);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x20U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x16))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0545;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14))));
    ax = b1_ce83_0000(); /* CE83:0000 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x2e), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x2e] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14))));
    ax = b1_ce83_0000(); /* CE83:0000 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub qword ptr [bp - 0x2e] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x26), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x26] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x26] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0x1e), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0x1e] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0x1e)))); /* fld dword ptr [bp - 0x1e] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsubr dword ptr [bp - 0x1a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0x1a), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0x1a] */
    (void)b1_fpu_pop();
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14))));
    ax = b1_d107_015d(); /* D107:015D */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0545:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14))));
    ax = b1_cfc9_018c(); /* CFC9:018C */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    goto L_049b;
L_0554:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CFC9:055A (phys 0xD01EA..0xD0229, size=64B, 29 insns)
 * ============================================================================ */
uint16_t b1_cfc9_055a(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCFC9U, es = 0xCFC9U, ss = 0x1130U, cs = 0xCFC9U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    ax = (uint16_t)(((uint16_t)(ax) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x690)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x692)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0587;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    goto L_058e;
L_0587:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 4)))); /* fld dword ptr [di + 4] */
L_058e:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di] */
    (void)b1_fpu_pop();
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CFC9:059A (phys 0xD022A..0xD026F, size=70B, 32 insns)
 * ============================================================================ */
uint16_t b1_cfc9_059a(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCFC9U, es = 0xCFC9U, ss = 0x1130U, cs = 0xCFC9U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    ax = (uint16_t)(((uint16_t)(ax) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x690)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x692)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_05cd;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di] */
    (void)b1_fpu_pop();
    goto L_05da;
L_05cd:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 4), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 4] */
    (void)b1_fpu_pop();
L_05da:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CFC9:05E0 (phys 0xD0270..0xD029E, size=47B, 22 insns)
 * ============================================================================ */
uint16_t b1_cfc9_05e0(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCFC9U, es = 0xCFC9U, ss = 0x1130U, cs = 0xCFC9U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0603;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x698U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_call_far(0xF98BU, 0x00A0U, ax, dx); /* ext_str_copy */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
    goto L_060b;
L_0603:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_wr8(ds, (uint16_t)(di), (uint8_t)(0x0U));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_060b:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CFC9:060F (phys 0xD029F..0xD02E6, size=72B, 30 insns)
 * ============================================================================ */
uint16_t b1_cfc9_060f(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCFC9U, es = 0xCFC9U, ss = 0x1130U, cs = 0xCFC9U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0624;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_wr8(ds, (uint16_t)(di), (uint8_t)(0x0U));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_0653;
L_0624:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x694)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x696)));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x69DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_call_far(0xF8BEU, 0x0000U, ax, dx); /* ext_sprintf_a */
    cmp_a = (uint16_t)((sp) + (0x10U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
L_0653:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CFC9:06B0 (phys 0xD0340..0xD0348, size=9B, 8 insns)
 * ============================================================================ */
uint16_t b1_cfc9_06b0(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCFC9U, es = 0xCFC9U, ss = 0x1130U, cs = 0xCFC9U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * D107:0000 (phys 0xD1070..0xD1089, size=26B, 14 insns)
 * ============================================================================ */
uint16_t b1_d107_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xD107U, es = 0xD107U, ss = 0x1130U, cs = 0xD107U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_d107_0035(); /* D107:0035 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * D107:001A (phys 0xD108A..0xD10A4, size=27B, 14 insns)
 * ============================================================================ */
uint16_t b1_d107_001a(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xD107U, es = 0xD107U, ss = 0x1130U, cs = 0xD107U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_d107_0035(); /* D107:0035 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * D107:0035 (phys 0xD10A5..0xD11CC, size=296B, 118 insns)
 * ============================================================================ */
uint16_t b1_d107_0035(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xD107U, es = 0xD107U, ss = 0x1130U, cs = 0xD107U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 6)));
    cmp_a = (uint16_t)((ax) - 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    si = (uint16_t)(ax);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x10)))); /* fld qword ptr [di + 0x10] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 6), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 6] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_d035_07d5(); /* D035:07D5 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_005e;
    goto L_0157;
L_005e:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x20U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_008e;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF9U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xE63AU, 0x0000U, ax, dx); /* ext_report_instrument_error */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_0157;
L_008e:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_9cba_1b1b(); /* 9CBA:1B1B */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_00b1;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 6)))); /* fld dword ptr [bp - 6] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_0486(); /* CF28:0486 */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 6), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 6] */
    (void)b1_fpu_pop();
L_00b1:;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 6)))); /* fld dword ptr [bp - 6] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr cs:[0x6d4] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) >= (uint16_t)(cmp_b)) goto L_00d6;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x6d4)))); /* fld qword ptr cs:[0x6d4] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 6), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 6] */
    (void)b1_fpu_pop();
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x1U));
L_00d6:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 6)))); /* fld dword ptr [bp - 6] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr cs:[0x6dc] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_00f6;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x6dc)))); /* fld qword ptr cs:[0x6dc] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 6), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 6] */
    (void)b1_fpu_pop();
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x1U));
L_00f6:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_011c;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0110;
    ax = (uint16_t)(0x13A5U);
    goto L_0113;
L_0110:;
    ax = (uint16_t)(0x13C9U);
L_0113:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xE63AU, 0x0000U, ax, dx); /* ext_report_instrument_error */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_011c:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_d035_082f(); /* D035:082F */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0130;
    ax = (uint16_t)(0x6U);
    goto L_0133;
L_0130:;
    ax = (uint16_t)(0x17U);
L_0133:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_d107_015d(); /* D107:015D */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0152;
    ax = b1_8b27_002b(); /* 8B27:002B */
    goto L_0157;
L_0152:;
    ax = b1_8b27_00e9(); /* 8B27:00E9 */
L_0157:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * D107:015D (phys 0xD11CD..0xD1222, size=86B, 34 insns)
 * ============================================================================ */
uint16_t b1_d107_015d(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xD107U, es = 0xD107U, ss = 0x1130U, cs = 0xD107U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x6e8))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    si = (uint16_t)(ax);
    cmp_a = (uint16_t)((si) + (b1_rd16(cs, (uint16_t)(0x6e4)))); cmp_b = 0U; si = (uint16_t)(cmp_a);
    es = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6e6)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(es, (uint16_t)(si + 2), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr es:[si + 2] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_d035_06cd(); /* D035:06CD */
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9cba_0a91(); /* 9CBA:0A91 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * D107:01B3 (phys 0xD1223..0xD135E, size=316B, 114 insns)
 * ============================================================================ */
uint16_t b1_d107_01b3(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xD107U, es = 0xD107U, ss = 0x1130U, cs = 0xD107U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x14U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0208;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6ea)));
    ds = b1_rd16(cs, (uint16_t)((0x6ea) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2U);
    if ((cmp_a) != (cmp_b)) goto L_0208;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x1U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    ax = (uint16_t)(0x16U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x16))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x14))));
    ax = (uint16_t)(0x17U);
    goto L_022d;
L_0208:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x16))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x14))));
    ax = (uint16_t)(0x6U);
L_022d:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x18))); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) != (cmp_b)) goto L_0264;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    cmp_a = (uint16_t)(b1_rd16(es, (uint16_t)(si))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_024d;
    di = (uint16_t)(0x3U);
    goto L_0250;
L_024d:;
    di = (uint16_t)(0x1U);
L_0250:;
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x6ee)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6f0)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    b1_wr16(ss, (uint16_t)(bp + 0x18), (uint16_t)(ax));
L_0264:;
    ax = (uint16_t)(0x64U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x6f2))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    si = (uint16_t)(ax);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x6e8))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x6e4)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6e6)));
    cmp_a = (uint16_t)((di) + (si)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_af86_10eb(); /* AF86:10EB */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x12CU);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_02a8;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x12CU));
    goto L_02b4;
L_02a8:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x2454U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_02b4;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x2454U));
L_02b4:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x18))); cmp_b = (uint16_t)(0x2U);
    if ((cmp_a) != (cmp_b)) goto L_02c2;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x6f4)))); /* fld qword ptr cs:[0x6f4] */
    goto L_02c8;
L_02c2:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x6fc)))); /* fld qword ptr cs:[0x6fc] */
L_02c8:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x14] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_af86_0fba(); /* AF86:0FBA */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr [bp - 0x14] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di] */
    (void)b1_fpu_pop();
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * D107:02EF (phys 0xD135F..0xD1438, size=218B, 86 insns)
 * ============================================================================ */
uint16_t b1_d107_02ef(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xD107U, es = 0xD107U, ss = 0x1130U, cs = 0xD107U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x10U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x704)));
    ds = b1_rd16(cs, (uint16_t)((0x704) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0312;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_wr8(ds, (uint16_t)(di), (uint8_t)(((uint8_t)(ax & 0xFFU))));
    /* cwde  */
    goto L_03c3;
L_0312:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_d107_01b3(); /* D107:01B3 */
    cmp_a = (uint16_t)((sp) + (0x10U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9cba_1b1b(); /* 9CBA:1B1B */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_0356;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0x10)))); /* fld dword ptr [bp - 0x10] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_04c8(); /* CF28:04C8 */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0x10), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0x10] */
    (void)b1_fpu_pop();
L_0356:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0x10)))); /* fld dword ptr [bp - 0x10] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x726U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_call_far(0xF8BEU, 0x006CU, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x10U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp + 0xa), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp + 0xc), (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0388;
    ax = (uint16_t)(0x1DU);
    goto L_038b;
L_0388:;
    ax = (uint16_t)(0x1CU);
L_038b:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    ax = b1_bb67_0000(); /* BB67:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))));
    ax = b1_bb67_0000(); /* BB67:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
L_03c3:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * D107:03C9 (phys 0xD1439..0xD156F, size=311B, 121 insns)
 * ============================================================================ */
uint16_t b1_d107_03c9(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xD107U, es = 0xD107U, ss = 0x1130U, cs = 0xD107U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x16U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8)));
    cmp_a = (uint16_t)(0U - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x704)));
    ds = b1_rd16(cs, (uint16_t)((0x704) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) != (cmp_b)) goto L_03ef;
    goto L_04fa;
L_03ef:;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_d107_01b3(); /* D107:01B3 */
    cmp_a = (uint16_t)((sp) + (0x10U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 2)))); /* fild word ptr [bp - 2] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x16), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x16] */
    (void)b1_fpu_pop();
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0435;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0xe)))); /* fld dword ptr [bp - 0xe] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv dword ptr [bp - 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub qword ptr cs:[0x708] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF82BU, 0x0000U, ax, dx);
    goto L_044d;
L_0435:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0xe)))); /* fld dword ptr [bp - 0xe] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv dword ptr [bp - 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr cs:[0x708] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF8BBU, 0x0000U, ax, dx);
L_044d:;
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr [bp - 0x16] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x16), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x16] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0xa)))); /* fld dword ptr [bp - 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x16] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0xe), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0xe] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0xe)))); /* fld dword ptr [bp - 0xe] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr cs:[0x6d4] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) >= (uint16_t)(cmp_b)) goto L_047d;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x6d4)))); /* fld qword ptr cs:[0x6d4] */
    goto L_0494;
L_047d:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0xe)))); /* fld dword ptr [bp - 0xe] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr cs:[0x6dc] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0498;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x6dc)))); /* fld qword ptr cs:[0x6dc] */
L_0494:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0xe), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0xe] */
    (void)b1_fpu_pop();
L_0498:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x6e8))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    si = (uint16_t)(ax);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x6f2))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x6e4)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6e6)));
    cmp_a = (uint16_t)((di) + (si)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0xe)))); /* fld dword ptr [bp - 0xe] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 2), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 2] */
    (void)b1_fpu_pop();
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_04e1;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_9cba_0a91(); /* 9CBA:0A91 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_8b27_002b(); /* 8B27:002B */
    goto L_04fa;
L_04e1:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x17U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_9cba_0a91(); /* 9CBA:0A91 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_8b27_00e9(); /* 8B27:00E9 */
L_04fa:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * D107:0500 (phys 0xD1570..0xD15A0, size=49B, 21 insns)
 * ============================================================================ */
uint16_t b1_d107_0500(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xD107U, es = 0xD107U, ss = 0x1130U, cs = 0xD107U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x6e8))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    si = (uint16_t)(ax);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x6f2))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x6e4)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6e6)));
    cmp_a = (uint16_t)((di) + (si)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xe)))); /* fld qword ptr [bp + 0xe] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 2), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 2] */
    (void)b1_fpu_pop();
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * D107:0531 (phys 0xD15A1..0xD1610, size=112B, 40 insns)
 * ============================================================================ */
uint16_t b1_d107_0531(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xD107U, es = 0xD107U, ss = 0x1130U, cs = 0xD107U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x704)));
    ds = b1_rd16(cs, (uint16_t)((0x704) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) == (cmp_b)) goto L_059b;
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x714))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x710)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x712)));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(ds, (uint16_t)(di + 0x4c)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0x32U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_0577;
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(0x32U));
L_0577:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0xFFCEU);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0582;
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(0xFFCEU));
L_0582:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1FU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a927_0489(); /* A927:0489 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_8b27_002b(); /* 8B27:002B */
L_059b:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * D107:05A1 (phys 0xD1611..0xD1742, size=306B, 123 insns)
 * ============================================================================ */
uint16_t b1_d107_05a1(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xD107U, es = 0xD107U, ss = 0x1130U, cs = 0xD107U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc)));
    cmp_a = (uint16_t)((ax) + (0xFFFFU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_d035_07d5(); /* D035:07D5 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_05c5;
    goto L_06cd;
L_05c5:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x20U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9be7_0000(); /* 9BE7:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0613;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0613;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_062b;
L_0613:;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF9U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xE63AU, 0x0000U, ax, dx); /* ext_report_instrument_error */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_06cd;
L_062b:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x10)))); /* fld qword ptr [di + 0x10] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr cs:[0x716] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0661;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x13A9U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xE63AU, 0x0000U, ax, dx); /* ext_report_instrument_error */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x716)))); /* fld qword ptr cs:[0x716] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x10), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x10] */
    (void)b1_fpu_pop();
L_0661:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x10)))); /* fld qword ptr [di + 0x10] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr cs:[0x71e] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) >= (uint16_t)(cmp_b)) goto L_0697;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x13A9U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xE63AU, 0x0000U, ax, dx); /* ext_report_instrument_error */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x71e)))); /* fld qword ptr cs:[0x71e] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x10), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x10] */
    (void)b1_fpu_pop();
L_0697:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x10)))); /* fld qword ptr [di + 0x10] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr cs:[0x6fc] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF9CAU, 0x0083U, ax, dx); /* ext_fpu_trunc_to_int */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1FU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a927_0489(); /* A927:0489 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_8b27_002b(); /* 8B27:002B */
L_06cd:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * D17A:0000 (phys 0xD17A0..0xD17D0, size=49B, 21 insns)
 * ============================================================================ */
uint16_t b1_d17a_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xD17AU, es = 0xD17AU, ss = 0x1130U, cs = 0xD17AU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    ax = (uint16_t)(si);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x106))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x102)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x104)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF98BU, 0x00C1U, ax, dx); /* ext_str_ncopy */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * D17A:0031 (phys 0xD17D1..0xD17F5, size=37B, 16 insns)
 * ============================================================================ */
uint16_t b1_d17a_0031(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xD17AU, es = 0xD17AU, ss = 0x1130U, cs = 0xD17AU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0xBU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x10a))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x108))));
    ax = b1_call_far(0xF98BU, 0x00C1U, ax, dx); /* ext_str_ncopy */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * D17A:0056 (phys 0xD17F6..0xD18A1, size=172B, 58 insns)
 * ============================================================================ */
uint16_t b1_d17a_0056(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xD17AU, es = 0xD17AU, ss = 0x1130U, cs = 0xD17AU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x110))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x10c)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x10e)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x7U);
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_00fc;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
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
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 4), (uint16_t)(dx));
    goto L_00fc;
L_00aa:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x34), (uint16_t)(ax));
    goto L_00fc;
L_00b8:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x32), (uint16_t)(ax));
    goto L_00fc;
L_00c6:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x2e), (uint16_t)(ax));
    goto L_00fc;
L_00d4:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x30), (uint16_t)(ax));
    goto L_00fc;
L_00e2:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x36), (uint16_t)(ax));
    goto L_00fc;
L_00f0:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x38), (uint16_t)(ax));
L_00fc:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * D18C:0000 (phys 0xD18C0..0xD18FD, size=62B, 26 insns)
 * ============================================================================ */
uint16_t b1_d18c_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xD18CU, es = 0xD18CU, ss = 0x1130U, cs = 0xD18CU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_0013;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0026;
    goto L_003a;
L_0013:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    ax = b1_call_far(0xD194U, 0x0000U, ax, dx); /* hw_desc_get_rev_string */
    goto L_0037;
L_0026:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    ax = b1_d194_0031(); /* D194:0031 */
L_0037:;
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_003a:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * D18C:003E (phys 0xD18FE..0xD193B, size=62B, 26 insns)
 * ============================================================================ */
uint16_t b1_d18c_003e(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xD18CU, es = 0xD18CU, ss = 0x1130U, cs = 0xD18CU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_0051;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0064;
    goto L_0078;
L_0051:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    ax = b1_d17a_0000(); /* D17A:0000 */
    goto L_0075;
L_0064:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    ax = b1_d17a_0031(); /* D17A:0031 */
L_0075:;
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0078:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * D194:0031 (phys 0xD1971..0xD19BF, size=79B, 30 insns)
 * ============================================================================ */
uint16_t b1_d194_0031(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xD194U, es = 0xD194U, ss = 0x1130U, cs = 0xD194U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(0x44U);
    if ((cmp_a) != (cmp_b)) goto L_004d;
    ax = (uint16_t)(b1_rd16(cs, (uint16_t)(0x578)));
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x57a)));
    goto L_005e;
L_004d:;
    ax = (uint16_t)(si);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x580))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x57c)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x57e)));
L_005e:;
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    ax = (uint16_t)(0xBU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    ax = b1_call_far(0xF98BU, 0x00C1U, ax, dx); /* ext_str_ncopy */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * D194:0080 (phys 0xD19C0..0xD19F9, size=58B, 25 insns)
 * ============================================================================ */
uint16_t b1_d194_0080(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xD194U, es = 0xD194U, ss = 0x1130U, cs = 0xD194U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ax = (uint16_t)(0x9U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(si);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x580))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x57c)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x57e)));
    bx = (uint16_t)(ax);
    cx = (uint16_t)(dx);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cx));
    ax = (uint16_t)(bx);
    cmp_a = (uint16_t)((ax) + (0xBU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    ax = b1_call_far(0xF98BU, 0x00C1U, ax, dx); /* ext_str_ncopy */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * D194:00BA (phys 0xD19FA..0xD1DAB, size=946B, 348 insns)
 * ============================================================================ */
uint16_t b1_d194_00ba(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xD194U, es = 0xD194U, ss = 0x1130U, cs = 0xD194U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x14U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x586))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x582)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x584)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x21U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_00e5;
    goto L_0466;
L_00e5:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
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
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(dx));
    goto L_0466;
L_0146:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ds, (uint16_t)(si + 0x3b)));
    cmp_a = (uint16_t)((di) & (0xFU)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (si)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 6)))); /* fld dword ptr [di + 6] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 8), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 8] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(ds, (uint16_t)(si + 0x3b)));
    cmp_a = (uint16_t)((di) & (0xFU)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (si)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0xa)))); /* fld dword ptr [di + 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub dword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x14] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(cs, (uint16_t)(0x588)))); /* fild word ptr cs:[0x588] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr [bp - 0x14] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0xc), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0xc] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x34))));
L_018b:;
    ax = b1_call_far(0xF9CAU, 0x0028U, ax, dx); /* ext_fpu_load_u16 */
L_0190:;
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv dword ptr [bp - 0xc] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd dword ptr [bp - 8] */
    goto L_0460;
L_019e:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x3a)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x4U) & 0xFFU));
    ax = (uint16_t)(((uint16_t)(ax) >> ((((uint8_t)(cx & 0xFFU))) & 15U)));
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) & (0xFU)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 4)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 6)))); /* fld dword ptr [di + 6] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 8), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 8] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x3a)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x4U) & 0xFFU));
    ax = (uint16_t)(((uint16_t)(ax) >> ((((uint8_t)(cx & 0xFFU))) & 15U)));
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) & (0xFU)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 4)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0xa)))); /* fld dword ptr [di + 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub dword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x14] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(cs, (uint16_t)(0x588)))); /* fild word ptr cs:[0x588] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr [bp - 0x14] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0xc), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0xc] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x32))));
    goto L_018b;
L_01f6:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ds, (uint16_t)(si + 0x3a)));
    cmp_a = (uint16_t)((di) & (0xFU)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (si)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 6)))); /* fld dword ptr [di + 6] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 8), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 8] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(ds, (uint16_t)(si + 0x3a)));
    cmp_a = (uint16_t)((di) & (0xFU)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (si)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0xa)))); /* fld dword ptr [di + 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub dword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x14] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(cs, (uint16_t)(0x58a)))); /* fild word ptr cs:[0x58a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr [bp - 0x14] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0xc), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0xc] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x2e))));
    goto L_018b;
L_023e:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ds, (uint16_t)(si + 0x3a)));
    cmp_a = (uint16_t)((di) & (0xFU)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (si)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 6)))); /* fld dword ptr [di + 6] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 8), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 8] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(ds, (uint16_t)(si + 0x3a)));
    cmp_a = (uint16_t)((di) & (0xFU)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (si)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0xa)))); /* fld dword ptr [di + 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub dword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x14] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(cs, (uint16_t)(0x58a)))); /* fild word ptr cs:[0x58a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr [bp - 0x14] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0xc), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0xc] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x30))));
    goto L_018b;
L_0286:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x3b)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x4U) & 0xFFU));
    ax = (uint16_t)(((uint16_t)(ax) >> ((((uint8_t)(cx & 0xFFU))) & 15U)));
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) & (0xFU)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 4)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 6)))); /* fld dword ptr [di + 6] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 8), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 8] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x3b)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x4U) & 0xFFU));
    ax = (uint16_t)(((uint16_t)(ax) >> ((((uint8_t)(cx & 0xFFU))) & 15U)));
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) & (0xFU)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 4)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0xa)))); /* fld dword ptr [di + 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub dword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x14] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(cs, (uint16_t)(0x58c)))); /* fild word ptr cs:[0x58c] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr [bp - 0x14] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0xc), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0xc] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x36)));
    cmp_a = (uint16_t)((ax) + (0xFF80U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    goto L_018b;
L_02e3:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x3b)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x4U) & 0xFFU));
    ax = (uint16_t)(((uint16_t)(ax) >> ((((uint8_t)(cx & 0xFFU))) & 15U)));
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) & (0xFU)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 4)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 6)))); /* fld dword ptr [di + 6] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 8), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 8] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x3b)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x4U) & 0xFFU));
    ax = (uint16_t)(((uint16_t)(ax) >> ((((uint8_t)(cx & 0xFFU))) & 15U)));
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) & (0xFU)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 4)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0xa)))); /* fld dword ptr [di + 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub dword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x14] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(cs, (uint16_t)(0x58e)))); /* fild word ptr cs:[0x58e] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr [bp - 0x14] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0xc), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0xc] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x38)));
    cmp_a = (uint16_t)((ax) - (0x7FU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF9CAU, 0x0020U, ax, dx); /* ext_fpu_load_i16 */
    goto L_0190;
L_0345:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ds, (uint16_t)(si + 0x3b)));
L_034b:;
    cmp_a = (uint16_t)((di) & (0xFU)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (si)); cmp_b = 0U; di = (uint16_t)(cmp_a);
L_0355:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 6)))); /* fld dword ptr [di + 6] */
    goto L_0460;
L_035c:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ds, (uint16_t)(si + 0x3b)));
L_0362:;
    cmp_a = (uint16_t)((di) & (0xFU)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (si)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    goto L_045c;
L_036f:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x3a)));
L_0375:;
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x4U) & 0xFFU));
    ax = (uint16_t)(((uint16_t)(ax) >> ((((uint8_t)(cx & 0xFFU))) & 15U)));
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) & (0xFU)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 4)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    goto L_0355;
L_0388:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x3a)));
    goto L_044b;
L_0391:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ds, (uint16_t)(si + 0x3a)));
    goto L_034b;
L_0399:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ds, (uint16_t)(si + 0x3a)));
    goto L_0362;
L_03a1:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x3d)));
    goto L_0375;
L_03a9:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x3d)));
    goto L_044b;
L_03b2:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ds, (uint16_t)(si + 0x3f)));
    goto L_034b;
L_03ba:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ds, (uint16_t)(si + 0x3f)));
    goto L_0362;
L_03c2:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x3e)));
    goto L_0375;
L_03ca:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x3e)));
    goto L_044b;
L_03d2:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ds, (uint16_t)(si + 0x3d)));
    goto L_034b;
L_03db:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ds, (uint16_t)(si + 0x3d)));
    goto L_0362;
L_03e4:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ds, (uint16_t)(si + 0x3e)));
    goto L_034b;
L_03ed:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ds, (uint16_t)(si + 0x3e)));
    goto L_0362;
L_03f6:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ds, (uint16_t)(si + 0x3c)));
    goto L_034b;
L_03ff:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ds, (uint16_t)(si + 0x3c)));
    goto L_0362;
L_0408:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x3b)));
    goto L_0375;
L_0411:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x3b)));
    goto L_044b;
L_0419:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x3c)));
    goto L_0375;
L_0422:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x3c)));
    goto L_044b;
L_042a:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ds, (uint16_t)(si + 0x40)));
    goto L_034b;
L_0433:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ds, (uint16_t)(si + 0x40)));
    goto L_0362;
L_043c:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x3f)));
    goto L_0375;
L_0445:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x3f)));
L_044b:;
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x4U) & 0xFFU));
    ax = (uint16_t)(((uint16_t)(ax) >> ((((uint8_t)(cx & 0xFFU))) & 15U)));
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) & (0xFU)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 4)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
L_045c:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0xa)))); /* fld dword ptr [di + 0xa] */
L_0460:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di] */
    (void)b1_fpu_pop();
L_0466:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * D1ED:0000 (phys 0xD1ED0..0xD1F45, size=118B, 40 insns)
 * ============================================================================ */
uint16_t b1_d1ed_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xD1EDU, es = 0xD1EDU, ss = 0x1130U, cs = 0xD1EDU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((si) - (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
    ax = (uint16_t)(0xDEU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x78))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x76))));
    ax = b1_call_far(0xF7DEU, 0x006FU, ax, dx); /* ext_memset_bytes */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0xBU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x7c))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x7a))));
    ax = b1_call_far(0xF7DEU, 0x006FU, ax, dx); /* ext_memset_bytes */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x2288U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x80))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x7e))));
    ax = b1_call_far(0xF7DEU, 0x006FU, ax, dx); /* ext_memset_bytes */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x550U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x84))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x82))));
    ax = b1_call_far(0xF7DEU, 0x006FU, ax, dx); /* ext_memset_bytes */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_call_far(0xD1F6U, 0x0000U, ax, dx); /* cal_query_module_revisions */
    ax = b1_d22e_0000(); /* D22E:0000 */
    ax = b1_d272_0000(); /* D272:0000 */
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * D22E:0000 (phys 0xD22E0..0xD236F, size=144B, 61 insns)
 * ============================================================================ */
uint16_t b1_d22e_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xD22EU, es = 0xD22EU, ss = 0x1130U, cs = 0xD22EU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x50U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x4a), (uint16_t)(0x66U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x424)));
    ds = b1_rd16(cs, (uint16_t)((0x424) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 0x48), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 0x4e), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x50), (uint16_t)(0x65U));
    b1_wr16(ss, (uint16_t)(bp - 0x4c), (uint16_t)(0xFFFFU));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x50);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_003e:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x46U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x46);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x424)));
    ds = b1_rd16(cs, (uint16_t)((0x424) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xF2EBU, 0x0000U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_003e;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x44))); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) == (cmp_b)) goto L_008a;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x4a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x46);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_d22e_0090(); /* D22E:0090 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_003e;
L_008a:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * D22E:0090 (phys 0xD2370..0xD2702, size=915B, 305 insns)
 * ============================================================================ */
uint16_t b1_d22e_0090(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xD22EU, es = 0xD22EU, ss = 0x1130U, cs = 0xD22EU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x18U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    b1_wr16(ss, (uint16_t)(bp - 0x16), (uint16_t)(ax));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x42c))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x428)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x42a)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(bx + 4)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 6)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 4), (uint16_t)(dx));
    cmp_a = (uint16_t)((si) - (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
L_00d6:;
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(0x5U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_00de;
    goto L_033e;
L_00de:;
    ax = (uint16_t)(si);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x42e))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(ss, (uint16_t)(bp + 0xa)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)((ax) + (0xAU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x14) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_00ff;
    goto L_033a;
L_00ff:;
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ds, (uint16_t)(di + 6))) & 0xFFU));
    /* cwde  */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF9CAU, 0x0020U, ax, dx); /* ext_fpu_load_i16 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x430)))); /* fld qword ptr cs:[0x430] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF9E6U, 0x00B4U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x10U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x10] */
    (void)b1_fpu_pop();
    bx = (uint16_t)(si);
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    bx = (uint16_t)(((uint16_t)(bx) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((bx) + (b1_rd16(ss, (uint16_t)(bp - 4)))); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    es = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x14) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 2)))); /* fild word ptr [di + 2] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x10] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(es, (uint16_t)(bx + 6), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr es:[bx + 6] */
    (void)b1_fpu_pop();
    bx = (uint16_t)(si);
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    bx = (uint16_t)(((uint16_t)(bx) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((bx) + (b1_rd16(ss, (uint16_t)(bp - 4)))); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 4)))); /* fild word ptr [di + 4] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x10] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(es, (uint16_t)(bx + 0xa), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr es:[bx + 0xa] */
    (void)b1_fpu_pop();
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)((ax) - 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xBU);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0165;
    goto L_033a;
L_0165:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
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
    ax = (uint16_t)(si);
    cmp_a = (uint16_t)((ax) & (0xFU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di + 0x3a))) & (0xFFF0U)); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di + 0x3a), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di + 0x3a))) | (ax)); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di + 0x3a), (uint16_t)(cmp_a));
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x14) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(bx + 8)));
    b1_wr16(ds, (uint16_t)(di + 0x30), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(bx + 0xa)));
    b1_wr16(ds, (uint16_t)(di + 0x2e), (uint16_t)(ax));
    goto L_033a;
L_01aa:;
    ax = (uint16_t)(si);
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x4U) & 0xFFU));
    ax = (uint16_t)(((uint16_t)(ax) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((ax) & (0xF0U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di + 0x3a))) & (0xFF0FU)); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di + 0x3a), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di + 0x3a))) | (ax)); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di + 0x3a), (uint16_t)(cmp_a));
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x14) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(bx + 8)));
    b1_wr16(ds, (uint16_t)(di + 0x32), (uint16_t)(ax));
    goto L_033a;
L_01cb:;
    ax = (uint16_t)(si);
    cmp_a = (uint16_t)((ax) & (0xFU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di + 0x3b))) & (0xFFF0U)); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di + 0x3b), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di + 0x3b))) | (ax)); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di + 0x3b), (uint16_t)(cmp_a));
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x14) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(bx + 8)));
    b1_wr16(ds, (uint16_t)(di + 0x34), (uint16_t)(ax));
    goto L_033a;
L_01e8:;
    ax = (uint16_t)(si);
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x4U) & 0xFFU));
    ax = (uint16_t)(((uint16_t)(ax) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((ax) & (0xF0U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di + 0x3b))) & (0xFF0FU)); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di + 0x3b), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di + 0x3b))) | (ax)); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di + 0x3b), (uint16_t)(cmp_a));
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x14) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(bx + 8)));
    b1_wr16(ds, (uint16_t)(di + 0x36), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(bx + 0xa)));
    b1_wr16(ds, (uint16_t)(di + 0x38), (uint16_t)(ax));
    goto L_033a;
L_0210:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x16)));
    cmp_a = (uint16_t)((ax) & (0xFFFEU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x42c))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x428)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x42a)));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di))) & (0x1000U)); cmp_b = 0U;
    if ((cmp_a) == (cmp_b)) goto L_0271;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x16)));
    cmp_a = (uint16_t)((ax) & (0xFFFEU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) + 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x42c))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x428)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di))) & (0x1000U)); cmp_b = 0U;
    if ((cmp_a) == (cmp_b)) goto L_0271;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x16)));
    cmp_a = (uint16_t)((ax) & (0xFFFEU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x42c))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x428)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di))) & (0xC00U)); cmp_b = 0U;
    if ((cmp_a) == (cmp_b)) goto L_0271;
L_025e:;
    ax = (uint16_t)(si);
    cmp_a = (uint16_t)((ax) & (0xFU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di + 0x3c))) & (0xFFF0U)); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di + 0x3c), (uint16_t)(cmp_a));
L_026b:;
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di + 0x3c))) | (ax)); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di + 0x3c), (uint16_t)(cmp_a));
    goto L_033a;
L_0271:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x16)));
    cmp_a = (uint16_t)((ax) & (0xFFFEU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x42c))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x428)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x42a)));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di))) & (0x1000U)); cmp_b = 0U;
    if ((cmp_a) == (cmp_b)) goto L_02a7;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x16)));
    cmp_a = (uint16_t)((ax) & (0xFFFEU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) + 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x42c))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x428)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di))) & (0x1000U)); cmp_b = 0U;
    if ((cmp_a) == (cmp_b)) goto L_025e;
L_02a7:;
    ax = (uint16_t)(si);
    cmp_a = (uint16_t)((ax) & (0xFU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di + 0x3f))) & (0xFFF0U)); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di + 0x3f), (uint16_t)(cmp_a));
L_02b4:;
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di + 0x3f))) | (ax)); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di + 0x3f), (uint16_t)(cmp_a));
    goto L_033a;
L_02ba:;
    ax = (uint16_t)(si);
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x4U) & 0xFFU));
    ax = (uint16_t)(((uint16_t)(ax) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((ax) & (0xF0U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di + 0x3c))) & (0xFF0FU)); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di + 0x3c), (uint16_t)(cmp_a));
    goto L_026b;
L_02cd:;
    ax = (uint16_t)(si);
    cmp_a = (uint16_t)((ax) & (0xFU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di + 0x3d))) & (0xFFF0U)); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di + 0x3d), (uint16_t)(cmp_a));
L_02da:;
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di + 0x3d))) | (ax)); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di + 0x3d), (uint16_t)(cmp_a));
    goto L_033a;
L_02df:;
    ax = (uint16_t)(si);
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x4U) & 0xFFU));
    ax = (uint16_t)(((uint16_t)(ax) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((ax) & (0xF0U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di + 0x3d))) & (0xFF0FU)); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di + 0x3d), (uint16_t)(cmp_a));
    goto L_02da;
L_02f2:;
    ax = (uint16_t)(si);
    cmp_a = (uint16_t)((ax) & (0xFU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di + 0x3e))) & (0xFFF0U)); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di + 0x3e), (uint16_t)(cmp_a));
L_02ff:;
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di + 0x3e))) | (ax)); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di + 0x3e), (uint16_t)(cmp_a));
    goto L_033a;
L_0304:;
    ax = (uint16_t)(si);
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x4U) & 0xFFU));
    ax = (uint16_t)(((uint16_t)(ax) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((ax) & (0xF0U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di + 0x3e))) & (0xFF0FU)); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di + 0x3e), (uint16_t)(cmp_a));
    goto L_02ff;
L_0317:;
    ax = (uint16_t)(si);
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x4U) & 0xFFU));
    ax = (uint16_t)(((uint16_t)(ax) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((ax) & (0xF0U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di + 0x3f))) & (0xFF0FU)); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di + 0x3f), (uint16_t)(cmp_a));
    goto L_02b4;
L_032a:;
    ax = (uint16_t)(si);
    cmp_a = (uint16_t)((ax) & (0xFU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di + 0x40))) & (0xFFF0U)); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di + 0x40), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di + 0x40))) | (ax)); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di + 0x40), (uint16_t)(cmp_a));
L_033a:;
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    goto L_00d6;
L_033e:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x16))) & (0x1U)); cmp_b = 0U;
    if ((cmp_a) != (cmp_b)) goto L_0348;
    goto L_041d;
L_0348:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x16)));
    cmp_a = (uint16_t)((ax) & (0xFFFEU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x42c))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x428)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x42a)));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di))) & (0x1000U)); cmp_b = 0U;
    if ((cmp_a) != (cmp_b)) goto L_0368;
    goto L_041d;
L_0368:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x16)));
    cmp_a = (uint16_t)((ax) & (0xFFFEU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) + 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x42c))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x428)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di))) & (0x1000U)); cmp_b = 0U;
    if ((cmp_a) == (cmp_b)) goto L_0384;
    goto L_041d;
L_0384:;
    cmp_a = (uint16_t)((si) - (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
L_0386:;
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(0x5U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_03a3;
    ax = (uint16_t)(si);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x42e))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp + 0xa)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_03a3;
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    goto L_0386;
L_03a3:;
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(0x5U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_03ad;
    ax = b1_call_far(0xFFFFU, 0x0005U, ax, dx); /* ext_fatal_panic_vector */
L_03ad:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x16)));
    cmp_a = (uint16_t)((ax) - 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x42c))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x428)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x42a)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x3c)));
    cmp_a = (uint16_t)((ax) & (0xFU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x18), (uint16_t)(ax));
    bx = (uint16_t)(si);
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    bx = (uint16_t)(((uint16_t)(bx) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((bx) + (b1_rd16(ss, (uint16_t)(bp - 4)))); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    es = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x18)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 8)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 6)))); /* fld dword ptr [di + 6] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(es, (uint16_t)(bx + 6), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr es:[bx + 6] */
    (void)b1_fpu_pop();
    bx = (uint16_t)(si);
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    bx = (uint16_t)(((uint16_t)(bx) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((bx) + (b1_rd16(ss, (uint16_t)(bp - 4)))); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x18)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 8)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0xa)))); /* fld dword ptr [di + 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(es, (uint16_t)(bx + 0xa), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr es:[bx + 0xa] */
    (void)b1_fpu_pop();
    ax = (uint16_t)(si);
    cmp_a = (uint16_t)((ax) & (0xFU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di + 0x3c))) & (0xFFF0U)); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di + 0x3c), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di + 0x3c))) | (ax)); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di + 0x3c), (uint16_t)(cmp_a));
L_041d:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * D272:0000 (phys 0xD2720..0xD28CB, size=428B, 154 insns)
 * ============================================================================ */
uint16_t b1_d272_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xD272U, es = 0xD272U, ss = 0x1130U, cs = 0xD272U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x30U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1ac)));
    ds = b1_rd16(cs, (uint16_t)((0x1ac) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xDEADU);
    if ((cmp_a) != (cmp_b)) goto L_0032;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1b0)));
    ds = b1_rd16(cs, (uint16_t)((0x1b0) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2152U);
    if ((cmp_a) != (cmp_b)) goto L_0032;
    ax = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1b4)));
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1b6)));
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(dx));
    goto L_0049;
L_0032:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1b4)));
    ds = b1_rd16(cs, (uint16_t)((0x1b4) + 2U));
    b1_wr8(ds, (uint16_t)(di), (uint8_t)(0x0U));
    ax = (uint16_t)(bp - 0x2f);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    dx = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(dx));
    b1_wr8(ss, (uint16_t)(bp - 0x2f), (uint8_t)(0x0U));
L_0049:;
    ax = (uint16_t)(0xBU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x1ba))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x1b8))));
    ax = b1_call_far(0xF98BU, 0x00C1U, ax, dx); /* ext_str_ncopy */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1bc)));
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1be)));
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(dx));
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(0x0U));
    b1_wr16(ss, (uint16_t)(bp - 0x2e), (uint16_t)(0x64U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c0)));
    ds = b1_rd16(cs, (uint16_t)((0x1c0) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 0x2c), (uint16_t)(ax));
L_0089:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10))); cmp_b = (uint16_t)(0x44U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0092;
    goto L_01a6;
L_0092:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10)));
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) + 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
L_00a1:;
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_00a9;
    goto L_01a0;
L_00a9:;
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(0x88U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_00b2;
    goto L_019c;
L_00b2:;
    ax = (uint16_t)(si);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x1c8))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x1c4)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c6)));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_00cd;
    goto L_019c;
L_00cd:;
    b1_wr16(ss, (uint16_t)(bp - 0x2a), (uint16_t)(si));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x2e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_00e8:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x14U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x28);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c0)));
    ds = b1_rd16(cs, (uint16_t)((0x1c0) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xF2EBU, 0x0000U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_00e8;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x1ca))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(ss, (uint16_t)(bp - 0xe)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc)));
    cmp_a = (uint16_t)((ax) + (0xBU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(dx));
L_0123:;
    di = (uint16_t)(bp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ds = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 2)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ds, (uint16_t)(di - 0x24))) & 0xFFU));
    b1_wr8(ss, (uint16_t)(bp - 0x30), (uint8_t)(((uint8_t)(ax & 0xFFU))));
    /* cwde  */
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x20U);
    if ((cmp_a) == (cmp_b)) goto L_014c;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_014c;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xa) + 2U));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0xa))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(cmp_a));
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ss, (uint16_t)(bp - 0x30))) & 0xFFU));
    b1_wr8(ds, (uint16_t)(di), (uint8_t)(((uint8_t)(ax & 0xFFU))));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 2))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(cmp_a));
    goto L_0123;
L_014c:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xa) + 2U));
    b1_wr8(ds, (uint16_t)(di), (uint8_t)(0x0U));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x1ca))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(ss, (uint16_t)(bp - 0xe)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc)));
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(dx));
L_016b:;
    di = (uint16_t)(bp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ds = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 2)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ds, (uint16_t)(di - 0x1c))) & 0xFFU));
    b1_wr8(ss, (uint16_t)(bp - 0x30), (uint8_t)(((uint8_t)(ax & 0xFFU))));
    /* cwde  */
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x20U);
    if ((cmp_a) == (cmp_b)) goto L_0194;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0194;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xa) + 2U));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0xa))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(cmp_a));
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ss, (uint16_t)(bp - 0x30))) & 0xFFU));
    b1_wr8(ds, (uint16_t)(di), (uint8_t)(((uint8_t)(ax & 0xFFU))));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 2))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(cmp_a));
    goto L_016b;
L_0194:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xa) + 2U));
    b1_wr8(ds, (uint16_t)(di), (uint8_t)(0x0U));
    goto L_01a0;
L_019c:;
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    goto L_00a1;
L_01a0:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x10))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(cmp_a));
    goto L_0089;
L_01a6:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}
