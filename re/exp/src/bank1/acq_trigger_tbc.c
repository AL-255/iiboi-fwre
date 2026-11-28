/**
 * @file acq_trigger_tbc.c
 * @brief Tektronix 11801 Executive Processor — Bank 1 Acquisition Control,
 *        Trigger Routing, Timebase Coordination & Waveform Pub/Sub Router.
 *
 * Physical ROM Regions:
 *   0xBB670 .. 0xBE79F (U612/U712): Class 21 (BB67), Class 22 (BB96 "seconds"),
 *                                   Class 23 (BC66 "Continuous"/"Stopped"/
 *                                   "A/E(%d)"/"Avg(%d)"/"Env(%d)"), Class 24 (BCC9)
 *   0xC38A0 .. 0xC52AF (U600/U700): Trigger Source & Timebase Validation (C38A)
 *   0xC7BF0 .. 0xC8D1F (U600/U700): Waveform Acquisition Pub/Sub Router (C7BF)
 *   0xD0350 .. 0xD106F (U600/U700): Timebase Stop/Sync & IPC 0x53 -> 0xF00D (D035)
 *
 * Architecture: Intel 80286 Real Mode + VRTX/86 Rev. 3.04 RTOS.
 */

#include <stdint.h>
#include <stddef.h>
#include "../include/hw_regs.h"

/* ============================================================================
 * External Common ROM & Bank 1 Prototypes
 * ============================================================================ */
extern int16_t  vrtx_sem_pend(uint16_t sem_id, uint16_t wait);      /* EFEB:04D7 (F0387) */
extern void     vrtx_sem_post(uint16_t sem_id);                     /* EFEB:0704 (F05B4) */
extern int16_t  ipc_send(uint16_t dest_q, const void *msg, ...);    /* F2EB:029D (F314D) */
extern char    *sprintf_fmt(char *dst, const char *fmt, ...);       /* F8BE:0000 (F8BE0) */
extern void     fatal_trap(void);                                   /* FFFF:0005 (FFFF5) */

extern void     param_class03_get(uint16_t obj, uint16_t attr, void *out); /* A196:0000 */
extern void     param_class22_get(uint16_t obj, uint16_t attr, void *out); /* BB96:0000 */
extern void     tbc_wait_stop_ack(void);                            /* 95BE:2F0A */

/* ============================================================================
 * 1. Acquisition Mode & Timebase Status Strings (ROM 0xBB90A, 0xBC61A..0xBC647)
 * ============================================================================ */
typedef enum {
    ACQ_MODE_CONTINUOUS = 0,    /* "Continuous" @ 0xBC61A */
    ACQ_MODE_STOPPED    = 1,    /* " Stopped  " @ 0xBC625 */
    ACQ_MODE_AVG_ENV    = 2,    /* "A/E(%d)"    @ 0xBC630 */
    ACQ_MODE_AVERAGE    = 3,    /* "Avg(%d)"    @ 0xBC638 */
    ACQ_MODE_ENVELOPE   = 4     /* "Env(%d)"    @ 0xBC640 */
} acq_mode_t;

static const char STR_ACQ_CONTINUOUS[] = "Continuous";  /* 0xBC61A */
static const char STR_ACQ_STOPPED[]    = " Stopped  ";  /* 0xBC625 */
static const char STR_ACQ_AE_FMT[]     = "A/E(%d)";     /* 0xBC630 */
static const char STR_ACQ_AVG_FMT[]    = "Avg(%d)";     /* 0xBC638 */
static const char STR_ACQ_ENV_FMT[]    = "Env(%d)";     /* 0xBC640 */
static const char STR_TIME_SECONDS[]   = "seconds";     /* 0xBB90A */

/* Format acquisition mode status label for Display Subsystem readout */
char *acq_format_mode_label(char *dst, acq_mode_t mode, int16_t count)
{
    switch (mode) {
    case ACQ_MODE_CONTINUOUS: return sprintf_fmt(dst, "%s", STR_ACQ_CONTINUOUS);
    case ACQ_MODE_STOPPED:    return sprintf_fmt(dst, "%s", STR_ACQ_STOPPED);
    case ACQ_MODE_AVG_ENV:    return sprintf_fmt(dst, STR_ACQ_AE_FMT, count);
    case ACQ_MODE_AVERAGE:    return sprintf_fmt(dst, STR_ACQ_AVG_FMT, count);
    case ACQ_MODE_ENVELOPE:   return sprintf_fmt(dst, STR_ACQ_ENV_FMT, count);
    default:                  return sprintf_fmt(dst, "%s", STR_ACQ_STOPPED);
    }
}

/* ============================================================================
 * 2. Trigger Source Lookup & Validation (seg C38A)
 * ============================================================================ */
extern uint16_t trig_apply_source_config(uint16_t src_type, uint16_t ch_idx); /* C38A:02B9 */

/* C38A:092B (phys 0xC41CB, calls=14) — Resolve trigger source from Class 3 & apply */
void trig_reconfigure_source(uint16_t trig_obj_id)
{
    uint16_t src_type = 0U;
    uint16_t ch_idx   = 0U;

    /* Query trigger source type and channel index from Class 3 (A196) */
    param_class03_get(trig_obj_id, 0U, &src_type);
    param_class03_get(trig_obj_id, 7U, &ch_idx);

    trig_apply_source_config(src_type, ch_idx);
}

/* ============================================================================
 * 3. Waveform Acquisition Pub/Sub Router (seg C7BF)
 * ============================================================================
 * Coordinates acquired waveform records from WCA/TBC to consumer VRTX tasks
 * (T16 Cursor Monitor, T19 Waveform Scheduler, T20 Auto-Measurement Engine).
 * Protected by mutex semaphore *puRam000c1108.
 */
#define WFM_ROUTER_MAX_STREAMS  16
#define WFM_ROUTER_MAX_SUBS     8

typedef struct {
    uint16_t src_id;
    uint16_t tag;
    uint16_t sub_queues[WFM_ROUTER_MAX_SUBS];
    uint8_t  sub_count;
} wfm_route_entry_t;

extern uint16_t          g_wfm_router_mutex;    /* *puRam000c1108 */
extern wfm_route_entry_t g_wfm_routes[WFM_ROUTER_MAX_STREAMS];

extern int16_t wfm_router_find_stream(uint16_t src_id, uint16_t tag); /* C7BF:0E34 */

/* C7BF:07EF (phys 0xC83DF, calls=11) — Publish waveform event to subscriber queue */
void wfm_router_publish(uint16_t src_id, uint16_t dest_queue, uint16_t tag)
{
    int16_t stream_idx;

    vrtx_sem_pend(g_wfm_router_mutex, 1U);

    stream_idx = wfm_router_find_stream(src_id, tag);
    if (stream_idx < 0) {
        vrtx_sem_post(g_wfm_router_mutex);
        fatal_trap();                   /* Unregistered waveform stream */
        return;
    }

    /* Forward notification packet to target task's IPC queue */
    {
        uint16_t notify_pkt[3];
        notify_pkt[0] = src_id;
        notify_pkt[1] = tag;
        notify_pkt[2] = (uint16_t)stream_idx;
        ipc_send(dest_queue, notify_pkt);
    }

    vrtx_sem_post(g_wfm_router_mutex);
}

/* ============================================================================
 * 4. Timebase Controller (TBC) Stop & Synchronize (seg D035)
 * ============================================================================
 * IPC destination 0xF00D is the Timebase / Acquisition Hardware Controller
 * queue. Opcode 0x53 commands an immediate acquisition halt prior to
 * reconfiguring timebase or calibration parameters.
 */
#define IPC_DEST_TBC_CTRL       0xF00DU
#define TBC_CMD_HALT_ACQ        0x0053U

/* D035:0000 (phys 0xD0350, calls=15) — Stop acquisition if running & sync TBC */
int16_t tbc_stop_and_sync(void)
{
    int16_t  acq_state = 0;
    uint16_t cmd       = TBC_CMD_HALT_ACQ;

    /* Query current acquisition run state from Class 22 (BB96) */
    param_class22_get(0U, 0U, &acq_state);

    if (acq_state != 1) {
        ipc_send(IPC_DEST_TBC_CTRL, &cmd);
        tbc_wait_stop_ack();
    }

    return acq_state;
}

/* ==================== FULL-COVERAGE BANK 1 DECOMPILATION ==================== */
#include "bank1_internal.h"

/* ============================================================================
 * C006:0000 (phys 0xC0060..0xC02B5, size=598B)
 * Executive command opcode 85 handler: Waveform main/vs label builder (copy_buf)
 * ============================================================================ */
uint16_t exec_cmd_085_wfm_label_copy_buf(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t attr_val = 0U;
    uint16_t cfg_word = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t entry_id = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t mask_bits = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC006U, ext_seg = 0xC006U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)msg_off; (void)msg_seg; (void)attr_val; (void)chan_idx; (void)flags; (void)limit_val; (void)mode_val; (void)range_hi; (void)range_lo; (void)rec_off; (void)rec_seg; (void)step_cnt; (void)tmp_val;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    status = (uint16_t)(acc);
    if ((int16_t)(status) < (int16_t)(0x1U)) { goto L_001d; }
    if ((int16_t)(status) <= (int16_t)(0xAU)) { goto L_002c; }
L_001d:;
    acc = (uint16_t)(0xFCU);
    goto L_0247;
L_002c:;
    acc = wfm_label_copy_buf(mem_rd16(0xC006U, (uint16_t)(0x105a)), mem_rd16(0xC006U, (uint16_t)(0x105c)), status, 0x1U);
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, (uint16_t)(0x1062))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC006U, (uint16_t)(0x105e))));
    data_seg = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(0x1060)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)));
    acc = (uint16_t)((acc) | (mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10))));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0067; }
    goto L_0221;
L_0067:;
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, (uint16_t)(0x1062))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC006U, (uint16_t)(0x105e))));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(cur_val);
    mask_bits = (uint16_t)(acc);
    cfg_word = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(0x2BECU);
    data_seg = 0x3C00U;
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)((acc) + (mem_rd16(0x3C00U, 0x2BECU)));
    data_reg = (uint16_t)((data_reg) + (mem_rd16(0x3C00U, 0x2BEEU)));
    if ((int16_t)(data_reg) >= (int16_t)(cfg_word)) { goto L_009c; }
    goto L_023b;
L_009c:;
    if ((int16_t)(cmp_lhs) > (int16_t)(cmp_rhs)) { goto L_00a6; }
    if ((uint16_t)(acc) > (uint16_t)(mask_bits)) { goto L_00a6; }
    goto L_023b;
L_00a6:;
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, (uint16_t)(0x1062))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC006U, (uint16_t)(0x105e))));
    data_seg = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(0x1060)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)));
    acc = (uint16_t)((acc) | (mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10))));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_00d5; }
    acc = (uint16_t)(status);
    range_hi = (uint16_t)(acc);
    acc = exec_cmd_087_readout_undef_copy_buf(frame_bp - 0x32, 0x1130U);
L_00d5:;
    acc = rom_switch_ram_bank(1U, 0x2U);
    entry_id = (uint16_t)(acc);
    acc = rom_memcpy_bytes(5U, mem_rd16(0x3C00U, 0x2CB6U), mem_rd16(0x3C00U, 0x2CB8U), mem_rd16(0xC006U, (uint16_t)(0x105a)), mem_rd16(0xC006U, (uint16_t)(0x105c)), cur_val);
    acc = rom_switch_ram_bank(1U, entry_id);
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, (uint16_t)(0x1062))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC006U, (uint16_t)(0x105e))));
    data_seg = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(0x1060)));
    acc = (uint16_t)(cur_val);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(acc));
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, (uint16_t)(0x1062))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xC006U, (uint16_t)(0x105e))));
    data_reg = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(0x1060)));
    mask_bits = (uint16_t)(acc);
    cfg_word = (uint16_t)(data_reg);
    acc = readout_undef_a_get_state(mem_rd16(0x3C00U, 0x2CB6U), mem_rd16(0x3C00U, 0x2CB8U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x38)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x38) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xe), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(data_reg));
    range_lo = (uint16_t)(0x53U);
    mode_val = (uint16_t)(0x65U);
    chan_idx = (uint16_t)(0x74U);
    rec_seg = (uint16_t)(0x74U);
    rec_off = (uint16_t)(0x69U);
    flags = (uint16_t)(0x6EU);
    attr_val = (uint16_t)(0x67U);
    step_cnt = (uint16_t)(0x20U);
    if ((int16_t)(status) >= (int16_t)(0xAU)) { goto L_0190; }
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) + (0x30U));
    limit_val = (uint16_t)((uint8_t)(acc & 0xFFU));
    tmp_val = (uint16_t)(0x20U);
    goto L_0198;
L_0190:;
    limit_val = (uint16_t)(0x31U);
    tmp_val = (uint16_t)(0x30U);
L_0198:;
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, (uint16_t)(0x1062))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xC006U, (uint16_t)(0x105e))));
    data_reg = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(0x1060)));
    base_reg = (uint16_t)(acc);
    acc = (uint16_t)(base_reg);
    acc = (uint16_t)((acc) + (0x1U));
    acc = rom_str_ncopy(5U, acc, data_reg, frame_bp - 0x10, 0x1130U, 0xAU);
    acc = readout_undef_process();
    src_reg = (uint16_t)(0x2CB6U);
    ext_seg = 0x3C00U;
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((acc) + (mem_rd16(0x3C00U, 0x2CB6U)));
    acc = readout_undef_a_get_state(acc, mem_rd16(0x3C00U, 0x2CB8U));
    mem_wr16(0x3C00U, 0x2CB6U, (uint16_t)(acc));
    mem_wr16(0x3C00U, 0x2CB8U, (uint16_t)(data_reg));
    acc = rom_switch_ram_bank(1U, 0x2U);
    entry_id = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    acc = rom_switch_ram_bank(1U, acc);
    dst_reg = (uint16_t)(0x2BECU);
    data_seg = 0x3C00U;
    acc = (uint16_t)(cur_val);
    mem_wr16(0x3C00U, 0x2BECU, (uint16_t)((mem_rd16(0x3C00U, 0x2BECU)) - (acc)));
    mem_wr16(0x3C00U, 0x2BEEU, (uint16_t)((mem_rd16(0x3C00U, 0x2BEEU)) - (data_reg)));
    goto L_0250;
L_0221:;
    dst_reg = (uint16_t)(0x2BECU);
    data_seg = 0x3C00U;
    acc = (uint16_t)(cur_val);
    if ((int16_t)(data_reg) > (int16_t)(mem_rd16(0x3C00U, 0x2BEEU))) { goto L_023b; }
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_0234; }
    goto L_00a6;
L_0234:;
    if ((uint16_t)(acc) >= (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)))) { goto L_023b; }
    goto L_00a6;
L_023b:;
    acc = (uint16_t)(0xFFU);
L_0247:;
    acc = rom_report_instrument_error(1U, acc);
L_0250:;
    return acc;
}

/* ============================================================================
 * C006:0256 (phys 0xC02B6..0xC0556, size=673B)
 * Executive command opcode 132 handler: Waveform main/vs label builder (copy_buf)
 * ============================================================================ */
uint16_t exec_cmd_132_wfm_label_copy_buf(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t attr_val = 0U;
    uint16_t cfg_word = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t dst_idx = 0U;
    uint16_t err_code = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t src_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC006U, ext_seg = 0xC006U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)msg_off; (void)msg_seg; (void)attr_val; (void)cfg_word; (void)chan_idx; (void)err_code; (void)flags; (void)mode_val; (void)range_hi; (void)range_lo; (void)rec_off; (void)rec_seg; (void)step_cnt;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    slot_idx = (uint16_t)(acc);
    if ((int16_t)(status) < (int16_t)(0x1U)) { goto L_0279; }
    if ((int16_t)(status) <= (int16_t)(0xAU)) { goto L_0288; }
L_0279:;
    acc = (uint16_t)(0xFCU);
    goto L_04e8;
L_0288:;
    acc = rom_memcpy_ds(5U, frame_bp - 0x3a, 0x1130U, mem_rd16(0xC006U, (uint16_t)(0x106c)), mem_rd16(0xC006U, (uint16_t)(0x106e)), 0x26U);
    acc = rom_sub_FAD2_0B60(2U, slot_idx, 0x1U);
    acc = wfm_label_copy_buf(mem_rd16(0xC006U, (uint16_t)(0x105a)), mem_rd16(0xC006U, (uint16_t)(0x105c)), status, 0x1U);
    cur_val = (uint16_t)(acc);
    acc = rom_memcpy_ds(5U, mem_rd16(0xC006U, (uint16_t)(0x106c)), mem_rd16(0xC006U, (uint16_t)(0x106e)), frame_bp - 0x3a, 0x1130U, 0x26U);
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, (uint16_t)(0x1062))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC006U, (uint16_t)(0x105e))));
    data_seg = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(0x1060)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)));
    acc = (uint16_t)((acc) | (mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10))));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0308; }
    goto L_04c2;
L_0308:;
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, (uint16_t)(0x1062))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC006U, (uint16_t)(0x105e))));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    tmp_val = (uint16_t)(acc);
    acc = (uint16_t)(cur_val);
    dst_idx = (uint16_t)(acc);
    src_idx = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(0x2BECU);
    data_seg = 0x3C00U;
    acc = (uint16_t)(tmp_val);
    acc = (uint16_t)((acc) + (mem_rd16(0x3C00U, 0x2BECU)));
    data_reg = (uint16_t)((data_reg) + (mem_rd16(0x3C00U, 0x2BEEU)));
    if ((int16_t)(data_reg) >= (int16_t)(src_idx)) { goto L_033d; }
    goto L_04dc;
L_033d:;
    if ((int16_t)(cmp_lhs) > (int16_t)(cmp_rhs)) { goto L_0347; }
    if ((uint16_t)(acc) > (uint16_t)(dst_idx)) { goto L_0347; }
    goto L_04dc;
L_0347:;
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, (uint16_t)(0x1062))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC006U, (uint16_t)(0x105e))));
    data_seg = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(0x1060)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)));
    acc = (uint16_t)((acc) | (mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10))));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0376; }
    acc = (uint16_t)(status);
    cfg_word = (uint16_t)(acc);
    acc = exec_cmd_087_readout_undef_copy_buf(frame_bp - 0x5c, 0x1130U);
L_0376:;
    acc = rom_switch_ram_bank(1U, 0x2U);
    limit_val = (uint16_t)(acc);
    acc = rom_memcpy_bytes(5U, mem_rd16(0x3C00U, 0x2CB6U), mem_rd16(0x3C00U, 0x2CB8U), mem_rd16(0xC006U, (uint16_t)(0x105a)), mem_rd16(0xC006U, (uint16_t)(0x105c)), cur_val);
    acc = rom_switch_ram_bank(1U, limit_val);
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, (uint16_t)(0x1062))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC006U, (uint16_t)(0x105e))));
    data_seg = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(0x1060)));
    acc = (uint16_t)(cur_val);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(acc));
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, (uint16_t)(0x1062))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xC006U, (uint16_t)(0x105e))));
    data_reg = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(0x1060)));
    dst_idx = (uint16_t)(acc);
    src_idx = (uint16_t)(data_reg);
    acc = readout_undef_a_get_state(mem_rd16(0x3C00U, 0x2CB6U), mem_rd16(0x3C00U, 0x2CB8U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x60)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x60) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xe), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(data_reg));
    err_code = (uint16_t)(0x53U);
    range_hi = (uint16_t)(0x65U);
    range_lo = (uint16_t)(0x74U);
    mode_val = (uint16_t)(0x74U);
    chan_idx = (uint16_t)(0x69U);
    rec_seg = (uint16_t)(0x6EU);
    rec_off = (uint16_t)(0x67U);
    flags = (uint16_t)(0x20U);
    if ((int16_t)(status) >= (int16_t)(0xAU)) { goto L_0431; }
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) + (0x30U));
    attr_val = (uint16_t)((uint8_t)(acc & 0xFFU));
    step_cnt = (uint16_t)(0x20U);
    goto L_0439;
L_0431:;
    attr_val = (uint16_t)(0x31U);
    step_cnt = (uint16_t)(0x30U);
L_0439:;
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, (uint16_t)(0x1062))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xC006U, (uint16_t)(0x105e))));
    data_reg = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(0x1060)));
    base_reg = (uint16_t)(acc);
    acc = (uint16_t)(base_reg);
    acc = (uint16_t)((acc) + (0x1U));
    acc = rom_str_ncopy(5U, acc, data_reg, frame_bp - 0x14, 0x1130U, 0xAU);
    acc = readout_undef_process();
    src_reg = (uint16_t)(0x2CB6U);
    ext_seg = 0x3C00U;
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((acc) + (mem_rd16(0x3C00U, 0x2CB6U)));
    acc = readout_undef_a_get_state(acc, mem_rd16(0x3C00U, 0x2CB8U));
    mem_wr16(0x3C00U, 0x2CB6U, (uint16_t)(acc));
    mem_wr16(0x3C00U, 0x2CB8U, (uint16_t)(data_reg));
    acc = rom_switch_ram_bank(1U, 0x2U);
    limit_val = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    acc = rom_switch_ram_bank(1U, acc);
    dst_reg = (uint16_t)(0x2BECU);
    data_seg = 0x3C00U;
    acc = (uint16_t)(cur_val);
    mem_wr16(0x3C00U, 0x2BECU, (uint16_t)((mem_rd16(0x3C00U, 0x2BECU)) - (acc)));
    mem_wr16(0x3C00U, 0x2BEEU, (uint16_t)((mem_rd16(0x3C00U, 0x2BEEU)) - (data_reg)));
    goto L_04f1;
L_04c2:;
    dst_reg = (uint16_t)(0x2BECU);
    data_seg = 0x3C00U;
    acc = (uint16_t)(cur_val);
    if ((int16_t)(data_reg) > (int16_t)(mem_rd16(0x3C00U, 0x2BEEU))) { goto L_04dc; }
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_04d5; }
    goto L_0347;
L_04d5:;
    if ((uint16_t)(acc) >= (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)))) { goto L_04dc; }
    goto L_0347;
L_04dc:;
    acc = (uint16_t)(0xFFU);
L_04e8:;
    acc = rom_report_instrument_error(1U, acc);
L_04f1:;
    return acc;
}

/* ============================================================================
 * C006:04F7 (phys 0xC0557..0xC0810, size=698B)
 * Waveform main/vs label builder: copy_buf (80287 FPU)
 * ============================================================================ */
uint16_t wfm_label_copy_buf(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC006U, ext_seg = 0xC006U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)cur_val; (void)limit_val; (void)step_cnt; (void)fp_acc; (void)fp_tmp;
    acc = (uint16_t)(buf_seg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)((uint8_t)(acc & 0xFFU)));
    status = (uint16_t)(0x0U);
L_050c:;
    if ((int16_t)(status) >= (int16_t)(0x8U)) { goto L_0543; }
    dst_reg = (uint16_t)(status);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (wfm_id));
    data_seg = (uint16_t)(buf_off);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x80), (uint16_t)(0x0U));
    dst_reg = (uint16_t)(status);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (wfm_id));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x70), (uint16_t)(0x0U));
    dst_reg = (uint16_t)(status);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (wfm_id));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1a0), (uint16_t)(0x0U));
    status = (uint16_t)((status) + 1U);
    goto L_050c;
L_0543:;
    acc = (uint16_t)(wfm_id);
    data_reg = (uint16_t)(buf_off);
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    acc = (uint16_t)(wfm_id);
    data_reg = (uint16_t)(buf_off);
    acc = (uint16_t)((acc) + (0x200U));
    mem_wr16(0x2792U, 0x0000U, (uint16_t)(acc));
    mem_wr16(0x2792U, 0x0002U, (uint16_t)(data_reg));
    status = (uint16_t)(0x0U);
L_0567:;
    if ((int16_t)(status) >= (int16_t)(0x88U)) { goto L_05c5; }
    dst_reg = (uint16_t)(status);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC006U, (uint16_t)(0x1074))));
    data_seg = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(0x1076)));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg))) == (0x0U)) { goto L_05af; }
    src_reg = (uint16_t)(status);
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)((src_reg) + (wfm_id));
    ext_seg = (uint16_t)(buf_off);
    acc = (uint16_t)(mem_rd16(0x2792U, 0x0000U));
    data_reg = (uint16_t)(mem_rd16(0x2792U, 0x0002U));
    acc = (uint16_t)((acc) - (tmp_val));
    mem_wr16(ext_seg, (uint16_t)(src_reg + 0x90), (uint16_t)(acc));
    acc = wfm_label_copy_buf_2(mem_rd16(0x2792U, 0x0000U), data_reg, status);
    goto L_05c0;
L_05af:;
    dst_reg = (uint16_t)(status);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (wfm_id));
    data_seg = (uint16_t)(buf_off);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x90), (uint16_t)(0x0U));
L_05c0:;
    status = (uint16_t)((status) + 1U);
    goto L_0567;
L_05c5:;
    if ((sample_cnt) != (0x1U)) { goto L_0624; }
    slot_idx = (uint16_t)(0x0U);
L_05d0:;
    if ((int16_t)(slot_idx) < (int16_t)(0x8U)) { goto L_05d9; }
    goto L_067a;
L_05d9:;
    acc = call_bank1_api(0xAAE8U, 0x0009U, acc, 0x1U, slot_idx, frame_bp - 0x10); /* param_db_get */
    if ((attr_val) != (0x0U)) { goto L_061f; }
    src_reg = (uint16_t)(slot_idx);
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)((src_reg) + (wfm_id));
    ext_seg = (uint16_t)(buf_off);
    acc = (uint16_t)(mem_rd16(0x2792U, 0x0000U));
    data_reg = (uint16_t)(mem_rd16(0x2792U, 0x0002U));
    acc = (uint16_t)((acc) - (tmp_val));
    mem_wr16(ext_seg, (uint16_t)(src_reg + 0x80), (uint16_t)(acc));
    acc = wfm_label_dispatch(mem_rd16(0x2792U, 0x0000U), data_reg, slot_idx);
L_061f:;
    slot_idx = (uint16_t)((slot_idx) + 1U);
    goto L_05d0;
L_0624:;
    slot_idx = (uint16_t)(0x0U);
L_0629:;
    if ((int16_t)(slot_idx) >= (int16_t)(0x8U)) { goto L_067a; }
    acc = (uint16_t)(slot_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, (uint16_t)(0x107c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC006U, (uint16_t)(0x1078))));
    data_seg = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(0x107a)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0x1U)) { goto L_0675; }
    src_reg = (uint16_t)(slot_idx);
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)((src_reg) + (wfm_id));
    ext_seg = (uint16_t)(buf_off);
    acc = (uint16_t)(mem_rd16(0x2792U, 0x0000U));
    data_reg = (uint16_t)(mem_rd16(0x2792U, 0x0002U));
    acc = (uint16_t)((acc) - (tmp_val));
    mem_wr16(ext_seg, (uint16_t)(src_reg + 0x80), (uint16_t)(acc));
    acc = wfm_label_copy_buf_3(mem_rd16(0x2792U, 0x0000U), data_reg, slot_idx);
L_0675:;
    slot_idx = (uint16_t)((slot_idx) + 1U);
    goto L_0629;
L_067a:;
    status = (uint16_t)(0x0U);
L_067f:;
    if ((int16_t)(status) >= (int16_t)(0x8U)) { goto L_06f9; }
    dst_reg = (uint16_t)(status);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC006U, (uint16_t)(0x107e))));
    data_seg = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(0x1080)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0x1U)) { goto L_06f4; }
    src_reg = (uint16_t)(status);
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)((src_reg) + (wfm_id));
    ext_seg = (uint16_t)(buf_off);
    acc = (uint16_t)(mem_rd16(0x2792U, 0x0000U));
    data_reg = (uint16_t)(mem_rd16(0x2792U, 0x0002U));
    acc = (uint16_t)((acc) - (tmp_val));
    mem_wr16(ext_seg, (uint16_t)(src_reg + 0x70), (uint16_t)(acc));
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, (uint16_t)(0x1086))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xC006U, (uint16_t)(0x1082))));
    acc = rom_memcpy_bytes(5U, mem_rd16(0x2792U, 0x0000U), mem_rd16(0x2792U, 0x0002U), acc, mem_rd16(0xC006U, (uint16_t)(0x1084)), 0x38U);
    acc = (uint16_t)(mem_rd16(0x2792U, 0x0000U));
    data_reg = (uint16_t)(mem_rd16(0x2792U, 0x0002U));
    step_cnt = (uint16_t)(acc);
    limit_val = (uint16_t)(data_reg);
    acc = (uint16_t)((acc) + (0x38U));
    mem_wr16(0x2792U, 0x0000U, (uint16_t)(acc));
    mem_wr16(0x2792U, 0x0002U, (uint16_t)(data_reg));
L_06f4:;
    status = (uint16_t)((status) + 1U);
    goto L_067f;
L_06f9:;
    dst_reg = (uint16_t)(0x16DAU);
    data_seg = 0x3C00U;
    fp_acc = mem_fpu_rd64(0x3C00U, 0x16DCU);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x35), (mem_fpu_rd64(0x3C00U, 0x16DCU)));
    dst_reg = (uint16_t)(0x16DAU);
    data_seg = 0x3C00U;
    fp_acc = mem_fpu_rd64(0x3C00U, 0x16F4U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x3d), (mem_fpu_rd64(0x3C00U, 0x16F4U)));
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x16DAU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x45), (uint16_t)(acc));
    dst_reg = (uint16_t)(0x16DAU);
    data_seg = 0x3C00U;
    fp_acc = mem_fpu_rd64(0x3C00U, 0x16FEU);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x47), (mem_fpu_rd64(0x3C00U, 0x16FEU)));
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x16FCU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x4f), (uint16_t)(acc));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0x3C00U, 0x18DEU)) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x22), (uint8_t)((uint8_t)(acc & 0xFFU)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0x3C00U, 0x18E0U)) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x23), (uint8_t)((uint8_t)(acc & 0xFFU)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0x3C00U, 0x18E2U)) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x24), (uint8_t)((uint8_t)(acc & 0xFFU)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0x3C00U, 0x18EEU)) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x25), (uint8_t)((uint8_t)(acc & 0xFFU)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0x3C00U, 0x18E4U)) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x26), (uint8_t)((uint8_t)(acc & 0xFFU)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0x3C00U, 0x18F0U)) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x27), (uint8_t)((uint8_t)(acc & 0xFFU)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0x3C00U, 0x18F2U)) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    return acc;
}

/* ============================================================================
 * B601:A801 (phys 0xC0811..0xC0A81, size=625B)
 * TBC message helper: copy_buf (80287 FPU)
 * ============================================================================ */
uint16_t tbc_msg_copy_buf(uint16_t trig_id, uint16_t src_type)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB601U, ext_seg = 0xB601U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_acc; (void)fp_tmp; (void)data_reg; (void)src_reg; (void)ext_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x30), (uint8_t)((uint8_t)(acc & 0xFFU)));
    acc = (uint16_t)(trig_id);
    acc = (uint16_t)((acc) + (0x28U));
    acc = param_cursor_pos_get(0U, 0x4U, acc, src_type);
    acc = (uint16_t)(trig_id);
    acc = (uint16_t)((acc) + (0x1B0U));
    acc = rom_memcpy_ds(5U, acc, src_type, mem_rd16(0xB601U, (uint16_t)(0x106c)), mem_rd16(0xB601U, (uint16_t)(0x106e)), 0x26U);
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0x9AF8U, 0x46DDU)) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 6), (uint8_t)((uint8_t)(acc & 0xFFU)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0xF9CAU, 0x0011U)) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 7), (uint8_t)((uint8_t)(acc & 0xFFU)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0x1CBFU, 0xB80EU)) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0xa), (uint8_t)((uint8_t)(acc & 0xFFU)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0x0C76U, 0xFF50U)) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 9), (uint8_t)((uint8_t)(acc & 0xFFU)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0x9A0AU, 0x76FFU)) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0xb), (uint8_t)((uint8_t)(acc & 0xFFU)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0xF8BEU, 0x006CU)) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 8), (uint8_t)((uint8_t)(acc & 0xFFU)));
    dst_reg = (uint16_t)(0xC483U);
    data_seg = 0x8910U;
    fp_acc = mem_fpu_rd32(0x8910U, 0xC483U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0xd), (mem_fpu_rd32(0x8910U, 0xC483U)));
    dst_reg = (uint16_t)(0xF046U);
    data_seg = 0x5689U;
    fp_acc = mem_fpu_rd32(0x5689U, 0xF046U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x11), (mem_fpu_rd32(0x5689U, 0xF046U)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0xF07EU, 0xC5F2U)) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x15), (uint8_t)((uint8_t)(acc & 0xFFU)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0x20FFU, 0x7D80U)) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x16), (uint8_t)((uint8_t)(acc & 0xFFU)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0x4EFFU, 0x0575U)) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0xc), (uint8_t)((uint8_t)(acc & 0xFFU)));
    acc = (uint16_t)(trig_id);
    acc = (uint16_t)((acc) + (0x17U));
    acc = rom_sub_EEB5_02D3(4U, mem_rd16(0x0BB8U, 0x50F4U), mem_rd16(0x0BB8U, 0x50F6U), acc, src_type);
    mem_wr16(0x0BB8U, 0x50F4U, (uint16_t)((mem_rd16(0x0BB8U, 0x50F4U)) + (acc)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0xFFF2U, 0xEBF0U)) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x19), (uint8_t)((uint8_t)(acc & 0xFFU)));
    dst_reg = (uint16_t)(0x76FFU);
    data_seg = 0x9A0AU;
    fp_acc = mem_fpu_rd32(0x9A0AU, 0x76FFU);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x1a), (mem_fpu_rd32(0x9A0AU, 0x76FFU)));
    acc = (uint16_t)(mem_rd16(0x76FFU, 0xF276U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x20), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(0x0003U, 0xB8F0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1e), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(0xF676U, 0xFF50U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB601U, (uint16_t)(0x107c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB601U, (uint16_t)(0x1078))));
    data_seg = (uint16_t)(mem_rd16(0xB601U, (uint16_t)(0x107a)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0x1U)) { goto L_a98f; }
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0xF676U, 0xFF50U)) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 5), (uint8_t)((uint8_t)(acc & 0xFFU)));
    goto L_a996;
L_a98f:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 5), (uint8_t)(0xFFU));
L_a996:;
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0x6700U, 0x009AU)) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x56), (uint8_t)((uint8_t)(acc & 0xFFU)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0x08C4U, 0x83BBU)) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x57), (uint8_t)((uint8_t)(acc & 0xFFU)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0x5F5DU, 0xE58BU)) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x58), (uint8_t)((uint8_t)(acc & 0xFFU)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0x5756U, 0xCB5EU)) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x59), (uint8_t)((uint8_t)(acc & 0xFFU)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0x83ECU, 0x8B55U)) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x5a), (uint8_t)((uint8_t)(acc & 0xFFU)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0x468BU, 0x04ECU)) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x5b), (uint8_t)((uint8_t)(acc & 0xFFU)));
    acc = (uint16_t)(trig_id);
    acc = (uint16_t)((acc) + (0x1D6U));
    acc = rom_memcpy_ds(5U, acc, src_type, mem_rd16(0xB601U, (uint16_t)(0x10fc)), mem_rd16(0xB601U, (uint16_t)(0x10fe)), 0x2AU);
    src_reg = (uint16_t)(0x1C68U);
    ext_seg = 0xF88BU;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(0xF88BU, 0x1C68U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x51), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(0x643EU, 0x032EU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x53), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(0x1E8EU, 0x2E1CU));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x55), (uint8_t)((uint8_t)(acc & 0xFFU)));
    acc = (uint16_t)(mem_rd16(0xD99BU, 0x1C66U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 3), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(0x0BB8U, 0x50F4U));
    data_reg = (uint16_t)(mem_rd16(0x0BB8U, 0x50F6U));
    acc = (uint16_t)((acc) - (trig_id));
    status = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 1), (uint16_t)(acc));
    acc = (uint16_t)(status);
    return acc;
}

/* ============================================================================
 * C006:0A22 (phys 0xC0A82..0xC0B01, size=128B)
 * Waveform main/vs label builder: copy_buf
 * ============================================================================ */
uint16_t wfm_label_copy_buf_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC006U, ext_seg = 0xC006U;
    acc = (uint16_t)(buf_seg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, (uint16_t)(0x1114))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xC006U, (uint16_t)(0x1110))));
    acc = rom_memcpy_ds(5U, wfm_id, buf_off, acc, mem_rd16(0xC006U, (uint16_t)(0x1112)), 0x28U);
    acc = (uint16_t)(buf_seg);
    { int16_t divisor = (int16_t)(mem_rd16(0xC006U, (uint16_t)(0x1116))); if (divisor != 0) { int32_t numer = ((int32_t)(int16_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, (uint16_t)(0x1114))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC006U, (uint16_t)(0x1110))));
    data_seg = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(0x1112)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xe), (uint16_t)(data_reg));
    src_reg = (uint16_t)(buf_seg);
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)((src_reg) + (mem_rd16(0xC006U, (uint16_t)(0x1074))));
    ext_seg = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(0x1076)));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x28), (uint16_t)(acc));
    acc = (uint16_t)(wfm_id);
    data_reg = (uint16_t)(buf_off);
    acc = (uint16_t)((acc) + (0x2AU));
    mem_wr16(0x2792U, 0x0000U, (uint16_t)(acc));
    mem_wr16(0x2792U, 0x0002U, (uint16_t)(data_reg));
    return acc;
}

/* ============================================================================
 * C006:0AA2 (phys 0xC0B02..0xC0D0F, size=526B)
 * Waveform main/vs label builder: copy_buf (80287 FPU)
 * ============================================================================ */
uint16_t wfm_label_copy_buf_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC006U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_acc; (void)fp_tmp;
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(buf_seg) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)((uint8_t)(acc & 0xFFU)));
    acc = (uint16_t)(buf_seg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, (uint16_t)(0x107c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC006U, (uint16_t)(0x1078))));
    data_seg = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(0x107a)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 2))) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 2), (uint8_t)((uint8_t)(acc & 0xFFU)));
    acc = (uint16_t)(buf_seg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, (uint16_t)(0x107c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC006U, (uint16_t)(0x1078))));
    data_seg = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(0x107a)));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 4)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 3), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 4)))));
    acc = (uint16_t)(buf_seg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, (uint16_t)(0x107c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC006U, (uint16_t)(0x1078))));
    data_seg = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(0x107a)));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 8)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 7), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 8)))));
    acc = (uint16_t)(buf_seg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, (uint16_t)(0x107c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC006U, (uint16_t)(0x1078))));
    data_seg = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(0x107a)));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xc)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0xb), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xc)))));
    acc = (uint16_t)(buf_seg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, (uint16_t)(0x107c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC006U, (uint16_t)(0x1078))));
    data_seg = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(0x107a)));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x10)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0xf), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x10)))));
    acc = (uint16_t)(buf_seg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, (uint16_t)(0x111c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC006U, (uint16_t)(0x1118))));
    data_seg = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(0x111a)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x14), (uint8_t)((uint8_t)(acc & 0xFFU)));
    acc = (uint16_t)(buf_seg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, (uint16_t)(0x111c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC006U, (uint16_t)(0x1118))));
    data_seg = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(0x111a)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x15), (uint8_t)((uint8_t)(acc & 0xFFU)));
    acc = (uint16_t)(buf_seg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, (uint16_t)(0x111c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC006U, (uint16_t)(0x1118))));
    data_seg = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(0x111a)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x22))) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 1), (uint8_t)((uint8_t)(acc & 0xFFU)));
    acc = (uint16_t)(buf_seg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, (uint16_t)(0x107c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC006U, (uint16_t)(0x1078))));
    data_seg = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(0x107a)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x14))) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x13), (uint8_t)((uint8_t)(acc & 0xFFU)));
    acc = (uint16_t)(buf_seg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, (uint16_t)(0x111c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xC006U, (uint16_t)(0x1118))));
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0x18U));
    acc = rom_memcpy_ds(5U, acc, buf_off, acc, mem_rd16(0xC006U, (uint16_t)(0x111a)), 0x62U);
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0x7AU));
    acc = param_cursor_cfg_get(buf_seg, 0x16U, acc, buf_off);
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0x7EU));
    acc = param_cursor_cfg_get(buf_seg, 0x17U, acc, buf_off);
    acc = wfm_label_copy_buf_4(wfm_id, buf_off, buf_seg);
    acc = (uint16_t)(buf_seg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, (uint16_t)(0x107c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xC006U, (uint16_t)(0x1078))));
    data_reg = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(0x107a)));
    base_reg = (uint16_t)(acc);
    acc = (uint16_t)(base_reg);
    acc = (uint16_t)((acc) + (0x16U));
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0x19EU));
    acc = rom_str_ncopy(5U, acc, buf_off, acc, data_reg, 0x37U);
    acc = (uint16_t)(wfm_id);
    data_reg = (uint16_t)(buf_off);
    acc = (uint16_t)((acc) + (0x19EU));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
L_0c8a:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg))) == (0x0U)) { goto L_0c97; }
    slot_idx = (uint16_t)((slot_idx) + 1U);
    goto L_0c8a;
L_0c97:;
    slot_idx = (uint16_t)((slot_idx) + 1U);
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    mem_wr16(0x2792U, 0x0000U, (uint16_t)(acc));
    mem_wr16(0x2792U, 0x0002U, (uint16_t)(data_reg));
    return acc;
}

/* ============================================================================
 * C006:0CB0 (phys 0xC0D10..0xC0FDC, size=717B)
 * Waveform main/vs label builder: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t wfm_label_dispatch(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC006U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_acc; (void)fp_tmp;
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(buf_seg) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)((uint8_t)(acc & 0xFFU)));
    acc = (uint16_t)(buf_seg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, (uint16_t)(0x1122))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC006U, (uint16_t)(0x111e))));
    data_seg = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(0x1120)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x50))) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 2), (uint8_t)((uint8_t)(acc & 0xFFU)));
    acc = (uint16_t)(buf_seg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, (uint16_t)(0x107c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC006U, (uint16_t)(0x1078))));
    data_seg = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(0x107a)));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 4)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 3), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 4)))));
    acc = (uint16_t)(buf_seg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, (uint16_t)(0x107c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC006U, (uint16_t)(0x1078))));
    data_seg = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(0x107a)));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 8)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 7), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 8)))));
    acc = (uint16_t)(buf_seg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, (uint16_t)(0x107c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC006U, (uint16_t)(0x1078))));
    data_seg = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(0x107a)));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xc)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0xb), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xc)))));
    acc = (uint16_t)(buf_seg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, (uint16_t)(0x107c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC006U, (uint16_t)(0x1078))));
    data_seg = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(0x107a)));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x10)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0xf), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x10)))));
    acc = (uint16_t)(buf_seg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, (uint16_t)(0x111c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC006U, (uint16_t)(0x1118))));
    data_seg = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(0x111a)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x14), (uint8_t)((uint8_t)(acc & 0xFFU)));
    acc = (uint16_t)(buf_seg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, (uint16_t)(0x111c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC006U, (uint16_t)(0x1118))));
    data_seg = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(0x111a)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x15), (uint8_t)((uint8_t)(acc & 0xFFU)));
    acc = (uint16_t)(buf_seg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, (uint16_t)(0x111c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC006U, (uint16_t)(0x1118))));
    data_seg = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(0x111a)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x22))) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 1), (uint8_t)((uint8_t)(acc & 0xFFU)));
    acc = (uint16_t)(buf_seg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, (uint16_t)(0x107c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC006U, (uint16_t)(0x1078))));
    data_seg = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(0x107a)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x14))) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x13), (uint8_t)((uint8_t)(acc & 0xFFU)));
    acc = (uint16_t)(buf_seg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, (uint16_t)(0x111c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xC006U, (uint16_t)(0x1118))));
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0x18U));
    acc = rom_memcpy_ds(5U, acc, buf_off, acc, mem_rd16(0xC006U, (uint16_t)(0x111a)), 0x62U);
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0x7AU));
    acc = param_cursor_cfg_get(buf_seg, 0x16U, acc, buf_off);
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0x7EU));
    acc = param_cursor_cfg_get(buf_seg, 0x17U, acc, buf_off);
    acc = wfm_label_copy_buf_4(wfm_id, buf_off, buf_seg);
    acc = (uint16_t)(wfm_id);
    data_reg = (uint16_t)(buf_off);
    acc = (uint16_t)((acc) + (0x19EU));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0xAU, 0U, buf_seg, acc); /* param_db_get */
L_0e79:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg))) == (0x0U)) { goto L_0e86; }
    slot_idx = (uint16_t)((slot_idx) + 1U);
    goto L_0e79;
L_0e86:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg + 2))) != (0x1U)) { goto L_0ed0; }
    acc = rom_str_ncopy(5U, slot_idx, status, 0x1138U, 0xC006U, 0x4U);
    slot_idx = (uint16_t)((slot_idx) + (0x4U));
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0xAU, 0x1U, buf_seg, slot_idx); /* param_db_get */
L_0ec3:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg))) == (0x0U)) { goto L_0ed0; }
    slot_idx = (uint16_t)((slot_idx) + 1U);
    goto L_0ec3;
L_0ed0:;
    acc = rom_str_ncopy(5U, slot_idx, status, 0x113DU, 0xC006U, 0x4U);
    slot_idx = (uint16_t)((slot_idx) + (0x4U));
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0xAU, 0x4U, buf_seg, frame_bp - 6); /* param_db_get */
    acc = (uint16_t)(cur_val);
    if ((uint16_t)(acc) > (uint16_t)(0x8U)) { goto L_0f5e; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0f26;
    case 1U: goto L_0f43;
    case 2U: goto L_0f43;
    case 3U: goto L_0f43;
    case 4U: goto L_0f43;
    case 5U: goto L_0f43;
    case 6U: goto L_0f43;
    case 7U: goto L_0f43;
    case 8U: goto L_0f43;
    default: break;
    }
L_0f26:;
    acc = rom_str_ncopy(5U, slot_idx, status, 0x1142U, 0xC006U, 0x4U);
    slot_idx = (uint16_t)((slot_idx) + (0x4U));
    goto L_0f5e;
L_0f43:;
    acc = rom_str_ncopy(5U, slot_idx, status, 0x1147U, 0xC006U, 0x3U);
    slot_idx = (uint16_t)((slot_idx) + (0x3U));
L_0f5e:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    slot_idx = (uint16_t)((slot_idx) + 1U);
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    mem_wr16(0x2792U, 0x0000U, (uint16_t)(acc));
    mem_wr16(0x2792U, 0x0002U, (uint16_t)(data_reg));
    return acc;
}

/* ============================================================================
 * C006:0F7D (phys 0xC0FDD..0xC10B8, size=220B)
 * Waveform main/vs label builder: copy_buf
 * ============================================================================ */
uint16_t wfm_label_copy_buf_4(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, dst_reg = 0U;
    acc = (uint16_t)(buf_seg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, (uint16_t)(0x1128))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xC006U, (uint16_t)(0x1124))));
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0x80U));
    acc = rom_memcpy_ds(5U, acc, buf_off, acc, mem_rd16(0xC006U, (uint16_t)(0x1126)), 0x66U);
    status = (uint16_t)(0x0U);
L_0fb2:;
    if ((int16_t)(status) >= (int16_t)(0x6U)) { goto L_0ffe; }
    dst_reg = (uint16_t)(status);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(buf_seg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, (uint16_t)(0x112e))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xC006U, (uint16_t)(0x112a))));
    data_reg = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(0x112c)));
    acc = (uint16_t)((acc) + (dst_reg));
    acc = (uint16_t)(status);
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (wfm_id));
    data_reg = (uint16_t)(buf_off);
    base_reg = (uint16_t)(acc);
    acc = (uint16_t)(base_reg);
    acc = (uint16_t)((acc) + (0xE6U));
    acc = rom_memcpy_ds(5U, acc, data_reg, acc, data_reg, 0x4U);
    status = (uint16_t)((status) + 1U);
    goto L_0fb2;
L_0ffe:;
    status = (uint16_t)(0x0U);
L_1003:;
    if ((int16_t)(status) >= (int16_t)(0x10U)) { goto L_1053; }
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, (uint16_t)(0x1134))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    acc = (uint16_t)(buf_seg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, (uint16_t)(0x1136))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xC006U, (uint16_t)(0x1130))));
    data_reg = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(0x1132)));
    acc = (uint16_t)((acc) + (dst_reg));
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, (uint16_t)(0x1134))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (wfm_id));
    data_reg = (uint16_t)(buf_off);
    base_reg = (uint16_t)(acc);
    acc = (uint16_t)(base_reg);
    acc = (uint16_t)((acc) + (0xFEU));
    acc = rom_memcpy_ds(5U, acc, data_reg, acc, data_reg, 0xAU);
    status = (uint16_t)((status) + 1U);
    goto L_1003;
L_1053:;
    return acc;
}

/* ============================================================================
 * C11B:0000 (phys 0xC11B0..0xC121C, size=109B)
 * Executive command opcode 125 handler: Math expression helper A (process)
 * ============================================================================ */
uint16_t exec_cmd_125_wfm_expr_a_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC11BU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)msg_off; (void)msg_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1c)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1e)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = rom_sub_F98B_0077(5U, slot_idx, data_reg, mem_rd16(0xC11BU, (uint16_t)(0xd2)), mem_rd16(0xC11BU, (uint16_t)(0xd4)), 0x6U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_004c; }
    acc = rom_report_instrument_error(5U, 0xEFU, acc, 0U, acc, 0xFFFFU);
    goto L_0067;
L_004c:;
    acc = acq_record_query_param();
    slot_idx = (uint16_t)((slot_idx) + (0x6U));
    acc = acq_record_ipc_send(slot_idx, status, 0x1U);
L_0067:;
    return acc;
}

/* ============================================================================
 * C11B:006D (phys 0xC121D..0xC1280, size=100B)
 * Math expression helper A: process
 * ============================================================================ */
uint16_t wfm_expr_a_process(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, data_seg = 0xC11BU;
    (void)status;
    acc = rom_str_ncopy(5U, wfm_id, buf_off, mem_rd16(0xC11BU, (uint16_t)(0xd2)), mem_rd16(0xC11BU, (uint16_t)(0xd4)), 0x6U);
    acc = rom_str_len(2U, mem_rd16(0xC11BU, (uint16_t)(0xd2)), mem_rd16(0xC11BU, (uint16_t)(0xd4)));
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (wfm_id));
    data_seg = (uint16_t)(buf_off);
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    wfm_id = (uint16_t)((wfm_id) + (0x6U));
    acc = wfm_label_copy_buf(wfm_id, buf_off, 0U, 0x1U);
    acc = (uint16_t)((acc) + (0x6U));
    status = (uint16_t)(acc);
    return acc;
}

/* ============================================================================
 * C129:0000 (phys 0xC1290..0xC1412, size=387B)
 * Math expression token check: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t wfm_expr_b_fpu_calc(void)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC129U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_acc; (void)fp_tmp; (void)dst_reg; (void)data_seg;
    acc = exec_cmd_088_readout_undef_process(frame_bp - 0x22, 0x1130U);
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0000U));
    if ((acc) != (0xDEADU)) { goto L_002d; }
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0002U));
    if ((acc) == (0x2152U)) { goto L_005c; }
L_002d:;
    mem_wr16(0x3C00U, 0x0028U, (uint16_t)(0x1U));
    mem_wr16(0x3C00U, 0x002AU, (uint16_t)(0x0U));
    mem_wr16(0x3C00U, 0x002CU, (uint16_t)(0x0U));
    fp_acc = 0.0;
    dst_reg = (uint16_t)(0x0002U);
    data_seg = 0x1896U;
    mem_fpu_wr32(0x1896U, 0x0002U, (0.0));
    acc = exec_cmd_307_acq_main_eval();
    slot_idx = (uint16_t)(0x291U);
    goto L_00e5;
L_005c:;
    acc = rom_switch_ram_bank(1U, 0U);
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(0x292U);
    acc = (uint16_t)(mem_rd16(0x2000U, 0x0000U));
    if ((acc) != (0xDEADU)) { goto L_009f; }
    acc = (uint16_t)(mem_rd16(0x2000U, 0x0002U));
    if ((acc) != (0x2152U)) { goto L_009f; }
    acc = (uint16_t)(mem_rd16(0x2000U, 0x0004U));
    if ((acc) != (0xDEADU)) { goto L_009f; }
    acc = (uint16_t)(mem_rd16(0x2000U, 0x0006U));
    if ((acc) == (0x2152U)) { goto L_00bd; }
L_009f:;
    acc = rom_switch_ram_bank(1U, cur_val);
    acc = exec_cmd_307_acq_main_eval();
    acc = rom_switch_ram_bank(1U, 0U);
    cur_val = (uint16_t)(acc);
L_00bd:;
    acc = (uint16_t)(mem_rd16(0x2000U, 0x0004U));
    if ((acc) != (0xDEADU)) { goto L_00da; }
    acc = (uint16_t)(mem_rd16(0x2000U, 0x0006U));
    if ((acc) != (0xDEADU)) { goto L_00da; }
    slot_idx = (uint16_t)(0x299U);
L_00da:;
    acc = rom_switch_ram_bank(1U, cur_val);
L_00e5:;
    acc = rom_sub_E29D_0000(7U, slot_idx, acc, 0U, acc, acc, 0xFFFFU, 0xF000U);
    mem_wr16(0x3C00U, 0x0000U, (uint16_t)(0xDEADU));
    mem_wr16(0x3C00U, 0x0002U, (uint16_t)(0x2152U));
    mem_wr16(0x3C00U, 0x0004U, (uint16_t)(0xDEADU));
    mem_wr16(0x3C00U, 0x0006U, (uint16_t)(0x2152U));
    acc = rom_str_ncopy(5U, mem_rd16(0xC129U, (uint16_t)(0x26c)), mem_rd16(0xC129U, (uint16_t)(0x26e)), mem_rd16(0xC129U, (uint16_t)(0x270)), mem_rd16(0xC129U, (uint16_t)(0x272)), 0x5U);
    acc = rom_switch_ram_bank(1U, 0U);
    cur_val = (uint16_t)(acc);
    mem_wr16(0x2000U, 0x0000U, (uint16_t)(0xDEADU));
    mem_wr16(0x2000U, 0x0002U, (uint16_t)(0x2152U));
    mem_wr16(0x2000U, 0x0004U, (uint16_t)(0xDEADU));
    mem_wr16(0x2000U, 0x0006U, (uint16_t)(0x2152U));
    acc = rom_switch_ram_bank(1U, acc);
    return acc;
}

/* ============================================================================
 * C129:0183 (phys 0xC1413..0xC14CF, size=189B)
 * Math expression token check: eval
 * ============================================================================ */
uint16_t wfm_expr_b_eval(void)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    slot_idx = (uint16_t)(0x1U);
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0000U));
    if ((acc) != (0xDEADU)) { goto L_01e4; }
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0002U));
    if ((acc) != (0x2152U)) { goto L_01e4; }
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0004U));
    if ((acc) != (0xDEADU)) { goto L_01e4; }
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0006U));
    if ((acc) != (0x2152U)) { goto L_01e4; }
    acc = rom_sub_F98B_0077(5U, mem_rd16(0xC129U, (uint16_t)(0x26c)), mem_rd16(0xC129U, (uint16_t)(0x26e)), mem_rd16(0xC129U, (uint16_t)(0x270)), mem_rd16(0xC129U, (uint16_t)(0x272)), 0x5U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_01e9; }
L_01e4:;
    slot_idx = (uint16_t)(0x0U);
L_01e9:;
    acc = rom_switch_ram_bank(1U, 0U);
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x2000U, 0x0000U));
    if ((acc) != (0xDEADU)) { goto L_0227; }
    acc = (uint16_t)(mem_rd16(0x2000U, 0x0002U));
    if ((acc) != (0x2152U)) { goto L_0227; }
    acc = (uint16_t)(mem_rd16(0x2000U, 0x0004U));
    if ((acc) != (0xDEADU)) { goto L_0227; }
    acc = (uint16_t)(mem_rd16(0x2000U, 0x0006U));
    if ((acc) == (0x2152U)) { goto L_022c; }
L_0227:;
    slot_idx = (uint16_t)(0x0U);
L_022c:;
    acc = rom_switch_ram_bank(1U, status);
    acc = (uint16_t)(slot_idx);
    return acc;
}

/* ============================================================================
 * C151:0000 (phys 0xC1510..0xC15B5, size=166B)
 * Math expression helper C: copy_buf
 * ============================================================================ */
uint16_t wfm_expr_c_copy_buf(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t acc = 0U, cnt_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC151U, ext_seg = 0xC151U;
    (void)src_reg; (void)ext_seg;
    acc = rom_memcpy_ds(5U, wfm_id, buf_off, mem_rd16(0xC151U, (uint16_t)(0x280)), mem_rd16(0xC151U, (uint16_t)(0x282)), 0x20U);
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0x20U));
    acc = rom_memcpy_ds(5U, acc, buf_off, mem_rd16(0xC151U, (uint16_t)(0x284)), mem_rd16(0xC151U, (uint16_t)(0x286)), 0xAU);
    src_reg = (uint16_t)(0x016CU);
    ext_seg = 0x3C00U;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x016CU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x90), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(0xC151U, (uint16_t)(0x28c)));
    acc = (uint16_t)((acc) + (0x330U));
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0x2AU));
    acc = rom_memcpy_ds(5U, acc, buf_off, acc, mem_rd16(0xC151U, (uint16_t)(0x28e)), 0x66U);
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0x3C00U, 0x015EU)) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x92), (uint8_t)((uint8_t)(acc & 0xFFU)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0x3C00U, 0x0196U)) & 0xFFU));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x95), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x1C34U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x93), (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * C151:00A6 (phys 0xC15B6..0xC178E, size=473B)
 * Math expression helper C: copy_buf (80287 FPU)
 * ============================================================================ */
uint16_t wfm_expr_c_copy_buf_2(uint16_t wfm_id, uint16_t buf_off)
{
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC151U, ext_seg = 0xC151U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_val; (void)status; (void)fp_acc; (void)fp_tmp;
    acc = param_tdr_cal_set(acc, 0U, wfm_id, buf_off);
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0x2U));
    acc = param_tdr_cal_set(0U, 0x1U, acc, buf_off);
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0x4U));
    acc = param_tdr_cal_set(0U, 0x2U, acc, buf_off);
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0xCU));
    acc = param_tdr_cal_set(0U, 0x3U, acc, buf_off);
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0xEU));
    acc = param_tdr_cal_set(0U, 0x4U, acc, buf_off);
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0x10U));
    acc = param_tdr_cal_set(0U, 0x5U, acc, buf_off);
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0x18U));
    acc = param_tdr_cal_set(0U, 0x6U, acc, buf_off);
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0x1CU));
    acc = param_tdr_cal_set(0U, 0x8U, acc, buf_off);
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0x1EU));
    acc = param_tdr_cal_set(0U, 0x9U, acc, buf_off);
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0x20U));
    acc = param_tdr_cfg_set(acc, 0U, acc, buf_off);
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0x22U));
    acc = param_tdr_cfg_set(0U, 0x1U, acc, buf_off);
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0x24U));
    acc = param_tdr_cfg_set(0U, 0x2U, acc, buf_off);
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0x26U));
    acc = param_tdr_cfg_set(0U, 0x3U, acc, buf_off);
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0x2AU));
    acc = (uint16_t)(mem_rd16(0xC151U, (uint16_t)(0x28c)));
    acc = (uint16_t)((acc) + (0x330U));
    acc = rom_memcpy_ds(5U, acc, mem_rd16(0xC151U, (uint16_t)(0x28e)), acc, buf_off, 0x66U);
    if ((mem_rd8(0x1897U, 0x0000U)) != (0x30U)) { goto L_0222; }
    mem_wr16(0x3C00U, 0x016CU, (uint16_t)(0x0U));
    goto L_0231;
L_0222:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    dst_reg = (uint16_t)(0x016CU);
    data_seg = 0x3C00U;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x90)));
    mem_wr16(0x3C00U, 0x016CU, (uint16_t)(acc));
L_0231:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x95)));
    status = (uint16_t)(acc);
    acc = exec_cmd_321_disp_query_c_ipc_send(frame_bp - 0x22, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x92))) & 0xFFU));
    status = (uint16_t)(acc);
    acc = exec_cmd_164_disp_query_b_process(frame_bp - 0x22, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x93)));
    fp_val = ((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x93))));
    acc = exec_cmd_124_graticule_tick_ipc_send(frame_bp - 0x22, 0x1130U);
    return acc;
}

/* ============================================================================
 * C17B:0000 (phys 0xC17B0..0xC189C, size=237B)
 * Executive command opcode 171 handler: Math expression helper D (process)
 * ============================================================================ */
uint16_t exec_cmd_171_wfm_expr_d_process(void)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC17BU;
    (void)limit_val; (void)slot_idx; (void)data_reg;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0168U));
    if ((acc) != (0x1U)) { goto L_002c; }
    acc = (uint16_t)(0xF6U);
L_0020:;
    acc = rom_report_instrument_error(1U, acc);
    goto L_00e7;
L_002c:;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x016AU));
    status = (uint16_t)(acc);
    tmp_val = (uint16_t)(0x0U);
    cur_val = (uint16_t)(0x1U);
L_0040:;
    if ((int16_t)(cur_val) >= (int16_t)(0xBU)) { goto L_0091; }
    src_reg = (uint16_t)(status);
    src_reg = (uint16_t)((src_reg) + 1U);
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC17BU, (uint16_t)(0x146))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC17BU, (uint16_t)(0x142))));
    data_seg = (uint16_t)(mem_rd16(0xC17BU, (uint16_t)(0x144)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) & 0xFFU));
    if ((acc) != (src_reg)) { goto L_006d; }
    acc = (uint16_t)(cur_val);
    tmp_val = (uint16_t)(acc);
    goto L_0091;
L_006d:;
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC17BU, (uint16_t)(0x146))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC17BU, (uint16_t)(0x142))));
    data_seg = (uint16_t)(mem_rd16(0xC17BU, (uint16_t)(0x144)));
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg))) != (0x1U)) { goto L_008c; }
    acc = (uint16_t)(cur_val);
    tmp_val = (uint16_t)(acc);
L_008c:;
    cur_val = (uint16_t)((cur_val) + 1U);
    goto L_0040;
L_0091:;
    if ((tmp_val) != (0x0U)) { goto L_00a6; }
    acc = (uint16_t)(0xF7U);
    goto L_0020;
L_00a6:;
    acc = (uint16_t)(tmp_val);
    limit_val = (uint16_t)(acc);
    acc = exec_cmd_086_acq_record_ipc_send(frame_bp - 0x2a, 0x1130U);
    acc = (uint16_t)(tmp_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC17BU, (uint16_t)(0x146))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC17BU, (uint16_t)(0x142))));
    data_seg = (uint16_t)(mem_rd16(0xC17BU, (uint16_t)(0x144)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) & 0xFFU));
    slot_idx = (uint16_t)(acc);
    acc = param_inst_master_set(0U, 0x14U, frame_bp - 4, 0x1130U);
L_00e7:;
    return acc;
}

/* ============================================================================
 * C17B:00ED (phys 0xC189D..0xC18E8, size=76B)
 * Executive command opcode 170 handler: Math expression helper D (process)
 * ============================================================================ */
uint16_t exec_cmd_170_wfm_expr_d_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC17BU;
    if ((mem_rd16(0x3C00U, 0x016EU)) != (0x0U)) { goto L_011c; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 8))) != (0x0U)) { goto L_011c; }
    acc = rom_report_instrument_error(5U, 0xF7U, acc, 0U, acc, 0xFFFFU);
    goto L_0135;
L_011c:;
    acc = (uint16_t)(msg_off);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_inst_master_set(0U, 0x13U, acc, msg_seg);
L_0135:;
    return acc;
}

/* ============================================================================
 * C38A:0000 (phys 0xC38A0..0xC3961, size=194B)
 * Trigger source routing & validation: init_fields
 * ============================================================================ */
uint16_t trig_route_init_fields(void)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0xC38AU;
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_0007:;
    if ((int16_t)(src_reg) < (int16_t)(0x8U)) { goto L_000f; }
    goto L_0090;
L_000f:;
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC38AU, (uint16_t)(0x19a0))));
    data_seg = (uint16_t)(mem_rd16(0xC38AU, (uint16_t)(0x19a2)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x0U));
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC38AU, (uint16_t)(0x19a4))));
    data_seg = (uint16_t)(mem_rd16(0xC38AU, (uint16_t)(0x19a6)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x0U));
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC38AU, (uint16_t)(0x19a8))));
    data_seg = (uint16_t)(mem_rd16(0xC38AU, (uint16_t)(0x19aa)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x0U));
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC38AU, (uint16_t)(0x19ac))));
    data_seg = (uint16_t)(mem_rd16(0xC38AU, (uint16_t)(0x19ae)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x0U));
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC38AU, (uint16_t)(0x19b0))));
    data_seg = (uint16_t)(mem_rd16(0xC38AU, (uint16_t)(0x19b2)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x0U));
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0007;
L_0090:;
    mem_wr16(0x27EBU, 0x012CU, (uint16_t)(0x0U));
    mem_wr16(0x27EBU, 0x012EU, (uint16_t)(0x0U));
    mem_wr16(0x27EBU, 0x0130U, (uint16_t)(0x0U));
    mem_wr16(0x27EBU, 0x0132U, (uint16_t)(0x0U));
    mem_wr16(0x27EBU, 0x0124U, (uint16_t)(0x0U));
    mem_wr16(0x27EBU, 0x0122U, (uint16_t)(0xFFFFU));
    return acc;
}

/* ============================================================================
 * C38A:00C2 (phys 0xC3962..0xC3B58, size=503B)
 * Trigger source routing & validation: process
 * ============================================================================ */
uint16_t trig_route_process(uint16_t trig_id)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC38AU, ext_seg = 0xC38AU;
    src_reg = (uint16_t)(trig_id);
    mem_wr16(0x27EBU, 0x0000U, (uint16_t)(0xFFU));
    acc = trace_base_process_4();
    acc = param_trace_desc_get(src_reg, 0x2U, frame_bp - 2, 0x1130U);
    acc = param_trace_desc_get(src_reg, 0x3U, frame_bp - 4, 0x1130U);
    dst_reg = (uint16_t)(0x0130U);
    data_seg = 0x27EBU;
    acc = (uint16_t)((acc) - (acc));
    data_reg = (uint16_t)(acc);
    mem_wr16(0x27EBU, 0x0130U, (uint16_t)(acc));
    mem_wr16(0x27EBU, 0x0132U, (uint16_t)(acc));
    mem_wr16(0x27EBU, 0x012CU, (uint16_t)(acc));
    mem_wr16(0x27EBU, 0x012EU, (uint16_t)(data_reg));
    acc = (uint16_t)(src_reg);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    acc = (uint16_t)((acc) + (mem_rd16(0xC38AU, (uint16_t)(0x19cc))));
    data_reg = (uint16_t)(mem_rd16(0xC38AU, (uint16_t)(0x19ce)));
    mem_wr16(0x27EBU, 0x0134U, (uint16_t)(acc));
    mem_wr16(0x27EBU, 0x0136U, (uint16_t)(data_reg));
    mem_wr16(0x27EBU, 0x012AU, (uint16_t)(0x0U));
    acc = trig_apply_source_config_impl(status, slot_idx);
    cur_val = (uint16_t)(acc);
    base_reg = (uint16_t)(src_reg);
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x1U) & 15U)));
    base_reg = (uint16_t)((base_reg) + (mem_rd16(0xC38AU, (uint16_t)(0x19a0))));
    ext_seg = (uint16_t)(mem_rd16(0xC38AU, (uint16_t)(0x19a2)));
    acc = (uint16_t)(mem_rd16(0x27EBU, 0x012CU));
    data_reg = (uint16_t)(mem_rd16(0x27EBU, 0x012EU));
    mem_wr16(ext_seg, (uint16_t)(base_reg), (uint16_t)(acc));
    mem_wr16(ext_seg, (uint16_t)(base_reg + 2), (uint16_t)(data_reg));
    base_reg = (uint16_t)(src_reg);
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x1U) & 15U)));
    base_reg = (uint16_t)((base_reg) + (mem_rd16(0xC38AU, (uint16_t)(0x19a8))));
    ext_seg = (uint16_t)(mem_rd16(0xC38AU, (uint16_t)(0x19aa)));
    acc = (uint16_t)(mem_rd16(0x27EBU, 0x0130U));
    data_reg = (uint16_t)(mem_rd16(0x27EBU, 0x0132U));
    mem_wr16(ext_seg, (uint16_t)(base_reg), (uint16_t)(acc));
    mem_wr16(ext_seg, (uint16_t)(base_reg + 2), (uint16_t)(data_reg));
    if ((cur_val) != (0x0U)) { goto L_0198; }
L_0193:;
    acc = (uint16_t)((acc) - (acc));
    goto L_02b3;
L_0198:;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((base_reg) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x0U));
    base_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    ext_seg = mem_rd16(data_seg, (uint16_t)((dst_reg) + 2U));
    acc = (uint16_t)(mem_rd16(0x27EBU, 0x012CU));
    data_reg = (uint16_t)(mem_rd16(0x27EBU, 0x012EU));
    mem_wr16(ext_seg, (uint16_t)(base_reg + 4), (uint16_t)(acc));
    mem_wr16(ext_seg, (uint16_t)(base_reg + 6), (uint16_t)(data_reg));
    acc = param_trace_desc_get(src_reg, 0x15U, frame_bp - 4, 0x1130U);
    if ((slot_idx) != (0x2U)) { goto L_01dd; }
    goto L_02b0;
L_01dd:;
    acc = param_trace_desc_get(src_reg, 0x14U, frame_bp - 2, 0x1130U);
    dst_reg = (uint16_t)(0x0130U);
    data_seg = 0x27EBU;
    acc = (uint16_t)((acc) - (acc));
    data_reg = (uint16_t)(acc);
    mem_wr16(0x27EBU, 0x0130U, (uint16_t)(acc));
    mem_wr16(0x27EBU, 0x0132U, (uint16_t)(acc));
    mem_wr16(0x27EBU, 0x012CU, (uint16_t)(acc));
    mem_wr16(0x27EBU, 0x012EU, (uint16_t)(data_reg));
    acc = (uint16_t)(src_reg);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    acc = (uint16_t)((acc) + (mem_rd16(0xC38AU, (uint16_t)(0x19d4))));
    data_reg = (uint16_t)(mem_rd16(0xC38AU, (uint16_t)(0x19d6)));
    mem_wr16(0x27EBU, 0x0134U, (uint16_t)(acc));
    mem_wr16(0x27EBU, 0x0136U, (uint16_t)(data_reg));
    mem_wr16(0x27EBU, 0x012AU, (uint16_t)(0x1U));
    acc = trig_apply_source_config_impl(status, slot_idx);
    cur_val = (uint16_t)(acc);
    base_reg = (uint16_t)(src_reg);
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x1U) & 15U)));
    base_reg = (uint16_t)((base_reg) + (mem_rd16(0xC38AU, (uint16_t)(0x19a4))));
    ext_seg = (uint16_t)(mem_rd16(0xC38AU, (uint16_t)(0x19a6)));
    acc = (uint16_t)(mem_rd16(0x27EBU, 0x012CU));
    data_reg = (uint16_t)(mem_rd16(0x27EBU, 0x012EU));
    mem_wr16(ext_seg, (uint16_t)(base_reg), (uint16_t)(acc));
    mem_wr16(ext_seg, (uint16_t)(base_reg + 2), (uint16_t)(data_reg));
    base_reg = (uint16_t)(src_reg);
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x1U) & 15U)));
    base_reg = (uint16_t)((base_reg) + (mem_rd16(0xC38AU, (uint16_t)(0x19ac))));
    ext_seg = (uint16_t)(mem_rd16(0xC38AU, (uint16_t)(0x19ae)));
    acc = (uint16_t)(mem_rd16(0x27EBU, 0x0130U));
    data_reg = (uint16_t)(mem_rd16(0x27EBU, 0x0132U));
    mem_wr16(ext_seg, (uint16_t)(base_reg), (uint16_t)(acc));
    mem_wr16(ext_seg, (uint16_t)(base_reg + 2), (uint16_t)(data_reg));
    if ((cur_val) != (0x0U)) { goto L_0286; }
    goto L_0193;
L_0286:;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((base_reg) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x0U));
    base_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    ext_seg = mem_rd16(data_seg, (uint16_t)((dst_reg) + 2U));
    acc = (uint16_t)(mem_rd16(0x27EBU, 0x012CU));
    data_reg = (uint16_t)(mem_rd16(0x27EBU, 0x012EU));
    mem_wr16(ext_seg, (uint16_t)(base_reg + 4), (uint16_t)(acc));
    mem_wr16(ext_seg, (uint16_t)(base_reg + 6), (uint16_t)(data_reg));
L_02b0:;
    acc = (uint16_t)(0x1U);
L_02b3:;
    return acc;
}

/* ============================================================================
 * C38A:02B9 (phys 0xC3B59..0xC41CA, size=1650B)
 * Apply resolved trigger source type and channel index to hardware
 * ============================================================================ */
uint16_t trig_apply_source_config_impl(uint16_t trig_id, uint16_t src_type)
{
    uint16_t attr_val = 0U;
    uint16_t cfg_word = 0U;
    uint16_t chan_idx = 0U;
    uint16_t dst_idx = 0U;
    uint16_t entry_id = 0U;
    uint16_t err_code = 0U;
    uint16_t flags = 0U;
    uint16_t mask_bits = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t src_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC38AU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    src_reg = (uint16_t)(trig_id);
    if ((src_type) == (0x0U)) { goto L_02cd; }
    goto L_05f6;
L_02cd:;
    acc = param_trig_source_get(src_reg, 0x1U, frame_bp - 0x20, 0x1130U);
    acc = param_trig_source_get(src_reg, 0xCU, frame_bp - 0x1e, 0x1130U);
    acc = (uint16_t)(err_code);
    if ((uint16_t)(acc) > (uint16_t)(0x9U)) { goto L_0316; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_031c;
    case 1U: goto L_034c;
    case 2U: goto L_0358;
    case 3U: goto L_038e;
    case 4U: goto L_03c3;
    case 5U: goto L_03ec;
    case 6U: goto L_0415;
    case 7U: goto L_042e;
    case 8U: goto L_0447;
    case 9U: goto L_05c6;
    default: break;
    }
L_0316:;
    acc = (uint16_t)(0x1U);
    goto L_0925;
L_031c:;
    acc = call_bank1_api(0xC38AU, 0x092BU, src_reg, 0U, 0U, 0U); /* trig_reconfigure_source */
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_032c; }
    goto L_0923;
L_032c:;
    if ((range_hi) != (0x1U)) { goto L_0344; }
    acc = (uint16_t)(0x5U);
L_0338:;
    acc = trig_route_eval(acc, 0U, 0U);
L_033e:;
    goto L_091c;
L_0344:;
    acc = (uint16_t)(0x2U);
    goto L_0338;
L_034c:;
    acc = call_bank1_api(0xC38AU, 0x092BU, src_reg, 0U, 0U, 0U); /* trig_reconfigure_source */
    goto L_091c;
L_0358:;
    acc = call_bank1_api(0xC38AU, 0x092BU, src_reg, 0U, 0U, 0U); /* trig_reconfigure_source */
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0368; }
    goto L_0923;
L_0368:;
    acc = trig_route_process_2(src_reg);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0378; }
    goto L_0923;
L_0378:;
    if ((range_hi) != (0x1U)) { goto L_0386; }
    acc = (uint16_t)(0x4U);
    goto L_0338;
L_0386:;
    acc = (uint16_t)(0x1U);
    goto L_0338;
L_038e:;
    acc = call_bank1_api(0xC38AU, 0x092BU, src_reg, 0U, 0U, 0U); /* trig_reconfigure_source */
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_039e; }
    goto L_0923;
L_039e:;
    acc = trig_route_process_2(src_reg);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_03ae; }
    goto L_0923;
L_03ae:;
    if ((range_hi) != (0x1U)) { goto L_03bd; }
    acc = (uint16_t)(0x3U);
    goto L_0338;
L_03bd:;
    goto L_0338;
L_03c3:;
    acc = call_bank1_api(0xC38AU, 0x092BU, src_reg, 0U, 0U, 0U); /* trig_reconfigure_source */
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_03d3; }
    goto L_0923;
L_03d3:;
    acc = trig_route_process_2(src_reg);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_03e3; }
    goto L_0923;
L_03e3:;
    acc = (uint16_t)(0x6U);
    goto L_0338;
L_03ec:;
    acc = call_bank1_api(0xC38AU, 0x092BU, src_reg, 0U, 0U, 0U); /* trig_reconfigure_source */
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_03fc; }
    goto L_0923;
L_03fc:;
    acc = trig_route_process_2(src_reg);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_040c; }
    goto L_0923;
L_040c:;
    acc = (uint16_t)(0x7U);
    goto L_0338;
L_0415:;
    acc = call_bank1_api(0xC38AU, 0x092BU, src_reg, 0U, 0U, 0U); /* trig_reconfigure_source */
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0425; }
    goto L_0923;
L_0425:;
    acc = (uint16_t)(0x8U);
    goto L_0338;
L_042e:;
    acc = call_bank1_api(0xC38AU, 0x092BU, src_reg, 0U, 0U, 0U); /* trig_reconfigure_source */
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_043e; }
    goto L_0923;
L_043e:;
    acc = (uint16_t)(0x9U);
    goto L_0338;
L_0447:;
    acc = call_bank1_api(0xC38AU, 0x092BU, src_reg, 0U, 0U, 0U); /* trig_reconfigure_source */
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0457; }
    goto L_0923;
L_0457:;
    acc = rom_sub_F0BB_01A7(2U, mem_rd16(0x2887U, 0x0000U), 0x1AU);
    dst_idx = (uint16_t)(acc);
    src_idx = (uint16_t)(data_reg);
    acc = (uint16_t)((acc) | (data_reg));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0477; }
    goto L_0923;
L_0477:;
    acc = param_trig_source_get(src_reg, 0xAU, frame_bp - 2, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x2a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x2a) + 2U));
    acc = (uint16_t)(status);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x18), (uint16_t)(acc));
    if ((mem_rd16(0x27EBU, 0x012AU)) == (0x0U)) { goto L_049f; }
    goto L_0528;
L_049f:;
    acc = (uint16_t)(dst_idx);
    acc = (uint16_t)((acc) + (0x4U));
    acc = trace_desc_dispatch(status, 0x6U, acc, src_idx);
    acc = trace_desc_dispatch(status, 0x8U, dst_idx, src_idx);
    acc = (uint16_t)(dst_idx);
    acc = (uint16_t)((acc) + (0xCU));
    acc = trace_desc_dispatch(status, 0xAU, acc, src_idx);
    acc = (uint16_t)(dst_idx);
    acc = (uint16_t)((acc) + (0x8U));
    acc = trace_desc_dispatch(status, 0xCU, acc, src_idx);
    acc = (uint16_t)(dst_idx);
    acc = (uint16_t)((acc) + (0x14U));
    acc = trace_desc_dispatch(status, 0x10U, acc, src_idx);
    acc = (uint16_t)(dst_idx);
    acc = (uint16_t)((acc) + (0x10U));
    acc = (uint16_t)(0x11U);
    goto L_05ae;
L_0528:;
    acc = (uint16_t)(dst_idx);
    acc = (uint16_t)((acc) + (0x4U));
    acc = trace_desc_dispatch(status, 0x17U, acc, src_idx);
    acc = trace_desc_dispatch(status, 0x18U, dst_idx, src_idx);
    acc = (uint16_t)(dst_idx);
    acc = (uint16_t)((acc) + (0xCU));
    acc = trace_desc_dispatch(status, 0x19U, acc, src_idx);
    acc = (uint16_t)(dst_idx);
    acc = (uint16_t)((acc) + (0x8U));
    acc = trace_desc_dispatch(status, 0x1AU, acc, src_idx);
    acc = (uint16_t)(dst_idx);
    acc = (uint16_t)((acc) + (0x14U));
    acc = trace_desc_dispatch(status, 0x12U, acc, src_idx);
    acc = (uint16_t)(dst_idx);
    acc = (uint16_t)((acc) + (0x10U));
    acc = (uint16_t)(0x13U);
L_05ae:;
    acc = trace_desc_dispatch(status, acc, 0U, 0U);
    acc = (uint16_t)(0x10U);
    goto L_0913;
L_05c6:;
    acc = param_trig_source_get(src_reg, 0x2U, frame_bp - 0xe, 0x1130U);
    acc = param_ro_info_get(attr_val, 0xFU, frame_bp - 0x1a, 0x1130U);
    acc = call_far_rom(0xC38AU, (uint16_t)(mode_val), acc, 0U);
    goto L_033e;
L_05f6:;
    if ((src_type) == (0x1U)) { goto L_05ff; }
    goto L_0923;
L_05ff:;
    acc = param_math_dep_get(src_reg, 0x1U, frame_bp - 0x22, 0x1130U);
    acc = param_math_dep_get(src_reg, 0x2U, frame_bp - 0x10, 0x1130U);
    acc = (uint16_t)(entry_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x4U)) { goto L_062e; }
    goto L_0923;
L_062e:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_067d;
    case 1U: goto L_07fd;
    case 2U: goto L_065f;
    case 3U: goto L_0641;
    case 4U: goto L_065f;
    default: break;
    }
L_0641:;
    acc = math_dep_dispatch(src_reg, 0x3U, frame_bp - 0xa, 0x1130U);
    acc = (uint16_t)(0xBU);
    goto L_0913;
L_065f:;
    acc = math_dep_dispatch(src_reg, 0x4U, frame_bp - 6, 0x1130U);
    acc = (uint16_t)(0xAU);
    goto L_0913;
L_067d:;
    acc = rom_sub_F0BB_01A7(2U, mem_rd16(0x2887U, 0x0000U), 0x26U);
    mask_bits = (uint16_t)(acc);
    cfg_word = (uint16_t)(data_reg);
    acc = (uint16_t)((acc) | (data_reg));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_069d; }
    goto L_0923;
L_069d:;
    acc = (uint16_t)(mask_bits);
    acc = (uint16_t)((acc) + (0x20U));
    acc = math_dep_dispatch(src_reg, 0x5U, acc, data_reg);
    acc = param_math_dep_get(src_reg, 0x2U, frame_bp - 0x10, 0x1130U);
    acc = (uint16_t)(mask_bits);
    acc = (uint16_t)((acc) + (0x1AU));
    acc = trace_base_dispatch(flags, 0x6U, acc, cfg_word);
    acc = param_math_dep_get(src_reg, 0x8U, frame_bp - 0x1c, 0x1130U);
    acc = param_trace_base_get(flags, 0xFU, frame_bp - 0x12, 0x1130U);
    acc = param_trace_base_get(flags, 0x3U, frame_bp - 0xc, 0x1130U);
    acc = (uint16_t)(mask_bits);
    acc = (uint16_t)((acc) + (0x10U));
    acc = vertical_cfg_dispatch(step_cnt, 0x3U, acc, cfg_word);
    acc = (uint16_t)(mask_bits);
    acc = (uint16_t)((acc) + (0x14U));
    acc = vertical_cfg_dispatch(step_cnt, 0x8U, acc, cfg_word);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x26)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x26) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x18), (uint16_t)(0x0U));
    acc = (uint16_t)(step_cnt);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1e), (uint16_t)(acc));
    if ((rec_off) != (0x1U)) { goto L_07b3; }
    acc = param_trace_base_get(flags, 0xBU, frame_bp - 0x14, 0x1130U);
    acc = param_trace_base_get(flags, 0x10U, frame_bp - 0x16, 0x1130U);
    chan_idx = (uint16_t)((chan_idx) + 1U);
    acc = param_trace_base_set(flags, 0x10U, frame_bp - 0x16, 0x1130U);
    acc = (uint16_t)(chan_idx);
    if ((acc) != (rec_seg)) { goto L_07a9; }
    acc = (uint16_t)(0x1U);
    goto L_07ab;
L_07a9:;
    acc = (uint16_t)((acc) - (acc));
L_07ab:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x26)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x26) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x24), (uint16_t)(acc));
    goto L_07bb;
L_07b3:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x26)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x26) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x24), (uint16_t)(0x0U));
L_07bb:;
    if ((range_lo) == (0x1U)) { goto L_07c4; }
    goto L_090a;
L_07c4:;
    acc = (uint16_t)(mask_bits);
    acc = (uint16_t)((acc) + (0x4U));
    acc = vertical_cfg_dispatch(step_cnt, 0U, acc, cfg_word);
    acc = vertical_cfg_dispatch(step_cnt, 0x2U, mask_bits, cfg_word);
L_07ee:;
    acc = (uint16_t)(0xEU);
    goto L_0913;
L_07fd:;
    acc = param_math_dep_get(src_reg, 0x8U, frame_bp - 0x1c, 0x1130U);
    acc = rom_sub_F0BB_01A7(2U, mem_rd16(0x2887U, 0x0000U), 0x26U);
    mask_bits = (uint16_t)(acc);
    cfg_word = (uint16_t)(data_reg);
    acc = (uint16_t)((acc) | (data_reg));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_082f; }
    goto L_0923;
L_082f:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x26)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x26) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x24), (uint16_t)(0x0U));
    acc = (uint16_t)(mask_bits);
    acc = (uint16_t)((acc) + (0x20U));
    acc = math_dep_dispatch(src_reg, 0x5U, acc, data_reg);
    acc = (uint16_t)(mask_bits);
    acc = (uint16_t)((acc) + (0x1AU));
    acc = wfm_store_dispatch(flags, 0x2U, acc, cfg_word);
    acc = (uint16_t)(mask_bits);
    acc = (uint16_t)((acc) + (0x10U));
    acc = wfm_store_dispatch(flags, 0x13U, acc, cfg_word);
    acc = (uint16_t)(mask_bits);
    acc = (uint16_t)((acc) + (0x14U));
    acc = wfm_store_dispatch(flags, 0x14U, acc, cfg_word);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x26)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x26) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x18), (uint16_t)(0x1U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1e), (uint16_t)(0xFFFFU));
    if ((range_lo) != (0x1U)) { goto L_090a; }
    acc = (uint16_t)(mask_bits);
    acc = (uint16_t)((acc) + (0x4U));
    acc = wfm_store_dispatch(flags, 0x5U, acc, cfg_word);
    acc = wfm_store_dispatch(flags, 0x8U, mask_bits, cfg_word);
    acc = (uint16_t)(mask_bits);
    acc = (uint16_t)((acc) + (0xCU));
    acc = wfm_store_dispatch(flags, 0x9U, acc, cfg_word);
    acc = (uint16_t)(mask_bits);
    acc = (uint16_t)((acc) + (0x8U));
    acc = wfm_store_dispatch(flags, 0xAU, acc, cfg_word);
    goto L_07ee;
L_090a:;
    acc = (uint16_t)(0xFU);
L_0913:;
    acc = trig_route_eval(acc, 0U, 0U);
L_091c:;
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0923; }
    goto L_0316;
L_0923:;
    acc = (uint16_t)((acc) - (acc));
L_0925:;
    return acc;
}

/* ============================================================================
 * C38A:096E (phys 0xC420E..0xC4250, size=67B)
 * Trigger source routing & validation: process
 * ============================================================================ */
uint16_t trig_route_process_2(uint16_t trig_id)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, frame_bp = 0U;
    src_reg = (uint16_t)(trig_id);
    acc = param_trig_source_get(src_reg, 0x8U, frame_bp - 2, 0x1130U);
    acc = param_trig_source_get(src_reg, 0x9U, frame_bp - 4, 0x1130U);
    acc = trig_apply_source_config_impl(status, slot_idx);
    return acc;
}

/* ============================================================================
 * C38A:09B1 (phys 0xC4251..0xC426A, size=26B)
 * Trigger source routing & validation: get_state
 * ============================================================================ */
uint16_t trig_route_get_state(uint16_t trig_id, uint16_t src_type)
{
    uint16_t acc = 0U;
    acc = trig_route_coord(trig_id, src_type, 0U);
    return acc;
}

/* ============================================================================
 * C38A:09CB (phys 0xC426B..0xC4285, size=27B)
 * Trigger source routing & validation: get_state
 * ============================================================================ */
uint16_t trig_route_get_state_2(uint16_t trig_id, uint16_t src_type)
{
    uint16_t acc = 0U;
    acc = trig_route_coord(trig_id, src_type, 0x1U);
    return acc;
}

/* ============================================================================
 * C38A:09E6 (phys 0xC4286..0xC4335, size=176B)
 * Trigger source routing & validation: coord
 * ============================================================================ */
uint16_t trig_route_coord(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    acc = call_bank1_api(0xC38AU, 0x092BU, trig_id, 0U, 0U, 0U); /* trig_reconfigure_source */
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0a03; }
L_09fe:;
    acc = (uint16_t)((acc) - (acc));
    goto L_0a90;
L_0a03:;
    if ((chan_idx) == (0x0U)) { goto L_0a16; }
    acc = trig_route_process_2(src_reg);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_09fe; }
L_0a16:;
    acc = rom_sub_F0BB_01A7(2U, mem_rd16(0x2887U, 0x0000U), 0x12U);
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = (uint16_t)((acc) | (data_reg));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_09fe; }
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)((acc) + (0x4U));
    acc = trig_src_process(src_reg, 0x3U, acc, data_reg);
    acc = param_trig_source_get(src_reg, 0x4U, slot_idx, status);
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_ro_info_get(src_type, 0x5U, acc, status);
    acc = trig_route_eval(0x11U, slot_idx, status);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0a8d; }
    goto L_09fe;
L_0a8d:;
    acc = (uint16_t)(0x1U);
L_0a90:;
    return acc;
}

/* ============================================================================
 * C38A:0A96 (phys 0xC4336..0xC44D5, size=416B)
 * Trigger source routing & validation: coord
 * ============================================================================ */
uint16_t trig_route_coord_2(uint16_t trig_id, uint16_t src_type)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC38AU, ext_seg = 0xC38AU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)step_cnt;
    src_reg = (uint16_t)(trig_id);
    step_cnt = (uint16_t)(0x1U);
    acc = param_trig_source_get(src_reg, 0xAU, frame_bp - 6, 0x1130U);
    acc = call_bank1_api(0xC38AU, 0x092BU, src_reg, 0U, 0U, 0U); /* trig_reconfigure_source */
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0aca; }
L_0ac5:;
    acc = (uint16_t)((acc) - (acc));
    goto L_0c30;
L_0aca:;
    acc = rom_sub_F0BB_01A7(2U, mem_rd16(0x2887U, 0x0000U), 0x12U);
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(data_reg);
    acc = (uint16_t)((acc) | (data_reg));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0ac5; }
    acc = (uint16_t)(limit_val);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_ro_info_get(src_type, 0x5U, acc, data_reg);
    acc = (uint16_t)(limit_val);
    acc = (uint16_t)((acc) + (0x4U));
    acc = trig_src_process(src_reg, 0x3U, acc, tmp_val);
    acc = param_trig_source_get(src_reg, 0x4U, limit_val, tmp_val);
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((base_reg) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x1U));
    if ((src_type) == (0xCU)) { goto L_0b3f; }
    if ((src_type) != (0x1U)) { goto L_0b9d; }
L_0b3f:;
    acc = param_math_expr_get(0U, 0xBU, frame_bp - 2, 0x1130U);
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((base_reg) + 2U));
    acc = (uint16_t)(status);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(0x1U));
    acc = param_timebase_get(cur_val, 0x1U, frame_bp - 4, 0x1130U);
    acc = (uint16_t)(status);
    if ((int16_t)(acc) <= (int16_t)(slot_idx)) { goto L_0b93; }
    acc = param_timebase_set(cur_val, 0x1U, frame_bp - 2, 0x1130U);
L_0b93:;
    acc = (uint16_t)(0x6U);
    goto L_0bf4;
L_0b9d:;
    acc = param_math_expr_get(0U, 0xCU, frame_bp - 2, 0x1130U);
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((base_reg) + 2U));
    acc = (uint16_t)(status);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = param_timebase_get(cur_val, 0x7U, frame_bp - 4, 0x1130U);
    acc = (uint16_t)(status);
    if ((int16_t)(acc) <= (int16_t)(slot_idx)) { goto L_0bec; }
    acc = param_timebase_set(cur_val, 0x7U, frame_bp - 2, 0x1130U);
L_0bec:;
    acc = (uint16_t)(0xCU);
L_0bf4:;
    acc = param_timebase_set(cur_val, acc, 0U, 0U);
    acc = param_wfm_attr_set(cur_val, 0x11U, frame_bp - 0xc, 0x1130U);
    acc = trig_route_eval(0x11U, limit_val, tmp_val);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0c2d; }
    goto L_0ac5;
L_0c2d:;
    acc = (uint16_t)(0x1U);
L_0c30:;
    return acc;
}

/* ============================================================================
 * C38A:0C36 (phys 0xC44D6..0xC45C8, size=243B)
 * Trigger source routing & validation: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t trig_route_fpu_calc(uint16_t trig_id, uint16_t src_type)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC38AU, ext_seg = 0xC38AU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)limit_val; (void)slot_idx; (void)step_cnt; (void)fp_acc; (void)fp_tmp;
    acc = param_trig_source_get(trig_id, 0xAU, frame_bp - 2, 0x1130U);
    acc = call_bank1_api(0xC38AU, 0x092BU, trig_id, 0U, 0U, 0U); /* trig_reconfigure_source */
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0c66; }
L_0c61:;
    acc = (uint16_t)((acc) - (acc));
    goto L_0d23;
L_0c66:;
    acc = rom_sub_F0BB_01A7(2U, mem_rd16(0x2887U, 0x0000U), 0x12U);
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    acc = (uint16_t)((acc) | (data_reg));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0c61; }
    acc = (uint16_t)(tmp_val);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_ro_info_get(src_type, 0x5U, acc, data_reg);
    acc = (uint16_t)(tmp_val);
    acc = (uint16_t)((acc) + (0x4U));
    acc = trig_src_process(trig_id, 0x3U, acc, cur_val);
    acc = param_trig_source_get(trig_id, 0x4U, tmp_val, cur_val);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    step_cnt = (uint16_t)(acc);
    limit_val = (uint16_t)(data_reg);
    fp_acc = 0.0;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xc) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (0.0));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 4), (0.0));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(0x0U));
    slot_idx = (uint16_t)(0x1U);
    acc = param_wfm_attr_set(status, 0x12U, frame_bp - 4, 0x1130U);
    acc = trig_route_eval(0x11U, tmp_val, cur_val);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0d20; }
    goto L_0c61;
L_0d20:;
    acc = (uint16_t)(0x1U);
L_0d23:;
    return acc;
}

/* ============================================================================
 * C38A:0D29 (phys 0xC45C9..0xC46B8, size=240B)
 * Trigger source routing & validation: coord
 * ============================================================================ */
uint16_t trig_route_coord_3(uint16_t trig_id, uint16_t src_type)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    src_reg = (uint16_t)(trig_id);
    acc = rom_sub_F0BB_01A7(2U, mem_rd16(0x2887U, 0x0000U), 0x12U);
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = (uint16_t)((acc) | (data_reg));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0d54; }
    goto L_0e11;
L_0d54:;
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_ro_info_get(src_type, 0x5U, acc, data_reg);
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)((acc) + (0x4U));
    acc = trig_src_process(src_reg, 0x3U, acc, status);
    acc = param_trig_source_get(src_reg, 0x4U, slot_idx, status);
    acc = trig_route_eval(0xDU, 0U, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0e11; }
    acc = call_bank1_api(0xC38AU, 0x092BU, src_reg, 0U, 0U, 0U); /* trig_reconfigure_source */
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0e11; }
    acc = trig_route_eval(0xCU, 0U, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0e11; }
    acc = trig_route_eval(0xCU, 0U, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0e11; }
    acc = call_bank1_api(0xC38AU, 0x092BU, src_reg, 0U, 0U, 0U); /* trig_reconfigure_source */
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0e11; }
    acc = trig_route_eval(0xDU, 0U, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0e11; }
    acc = trig_route_eval(0x11U, slot_idx, status);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0e13; }
L_0e11:;
    acc = (uint16_t)((acc) - (acc));
L_0e13:;
    return acc;
}

/* ============================================================================
 * C38A:0E19 (phys 0xC46B9..0xC4B2F, size=1143B)
 * Trigger source routing & validation: fpu_compare (80287 FPU)
 * ============================================================================ */
uint16_t trig_route_fpu_compare(uint16_t trig_id, uint16_t src_type)
{
    uint16_t attr_val = 0U;
    uint16_t cfg_word = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t entry_id = 0U;
    uint16_t err_code = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t mask_bits = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC38AU, ext_seg = 0xC38AU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_acc; (void)fp_tmp;
    src_reg = (uint16_t)(trig_id);
    acc = param_trig_source_get(src_reg, 0x6U, frame_bp - 2, 0x1130U);
    acc = param_math_dep_get(status, 0x2U, frame_bp - 6, 0x1130U);
    acc = param_math_dep_get(status, 0x1U, frame_bp - 8, 0x1130U);
    acc = param_math_dep_get(status, 0x8U, frame_bp - 0x12, 0x1130U);
    if ((tmp_val) != (0x1U)) { goto L_0e8b; }
    acc = wfm_store_dispatch(cur_val, 0x1U, frame_bp - 0xe, 0x1130U);
    goto L_0e9c;
L_0e8b:;
    acc = trace_base_dispatch(cur_val, 0x4U, frame_bp - 0xe, 0x1130U);
L_0e9c:;
    acc = param_trig_source_get(src_reg, 0x8U, frame_bp - 4, 0x1130U);
    acc = param_trig_source_get(src_reg, 0x9U, frame_bp - 0x1c, 0x1130U);
    acc = (uint16_t)(mem_rd16(0xC38AU, (uint16_t)(0x19e0)));
    data_reg = (uint16_t)(mem_rd16(0xC38AU, (uint16_t)(0x19e2)));
    mem_wr16(0x27EBU, 0x0338U, (uint16_t)(acc));
    mem_wr16(0x27EBU, 0x033AU, (uint16_t)(data_reg));
    acc = (uint16_t)(mem_rd16(0xC38AU, (uint16_t)(0x19e8)));
    data_reg = (uint16_t)(mem_rd16(0xC38AU, (uint16_t)(0x19ea)));
    mem_wr16(0x27EBU, 0x033CU, (uint16_t)(acc));
    mem_wr16(0x27EBU, 0x033EU, (uint16_t)(data_reg));
    acc = trig_route_dispatch(slot_idx, range_hi);
    if ((src_type) == (0xAU)) { goto L_0f02; }
    goto L_10b4;
L_0f02:;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((base_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    flags = (uint16_t)(acc);
    if ((int16_t)(flags) < (int16_t)(0x3U)) { goto L_0f1c; }
    if ((int16_t)(flags) <= (int16_t)(0x3E7U)) { goto L_0f28; }
L_0f1c:;
    mem_wr16(0x27EBU, 0x0000U, (uint16_t)(0x118U));
    goto L_1288;
L_0f28:;
    if (((flags) & (0x1U)) != (0U)) { goto L_0f3e; }
    flags = (uint16_t)((flags) + 1U);
    if ((int16_t)(flags) <= (int16_t)(0x3E7U)) { goto L_0f3e; }
    flags = (uint16_t)(0x3E7U);
L_0f3e:;
    acc = trig_src_process(src_reg, 0x3U, frame_bp - 0x16, 0x1130U);
    acc = rom_sub_F0BB_01A7(2U, mem_rd16(0x2887U, 0x0000U), 0x26U);
    entry_id = (uint16_t)(acc);
    err_code = (uint16_t)(data_reg);
    acc = (uint16_t)((acc) | (data_reg));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0f70; }
    goto L_1288;
L_0f70:;
    acc = (uint16_t)(entry_id);
    acc = (uint16_t)((acc) + (0x20U));
    acc = math_dep_dispatch(status, 0x5U, acc, data_reg);
    acc = (uint16_t)(entry_id);
    acc = (uint16_t)((acc) + (0x1AU));
    acc = trig_src_process(src_reg, 0x3U, acc, err_code);
    if ((tmp_val) == (0x1U)) { goto L_0fa7; }
    goto L_1185;
L_0fa7:;
    acc = (uint16_t)(entry_id);
    acc = (uint16_t)((acc) + (0x4U));
    acc = wfm_store_dispatch(cur_val, 0x5U, acc, err_code);
    acc = wfm_store_dispatch(cur_val, 0x8U, entry_id, err_code);
    acc = (uint16_t)(entry_id);
    acc = (uint16_t)((acc) + (0xCU));
    acc = wfm_store_dispatch(cur_val, 0x9U, acc, err_code);
    acc = (uint16_t)(entry_id);
    acc = (uint16_t)((acc) + (0x8U));
    acc = wfm_store_dispatch(cur_val, 0xAU, acc, err_code);
    acc = (uint16_t)(entry_id);
    acc = (uint16_t)((acc) + (0x10U));
    acc = wfm_store_dispatch(cur_val, 0x13U, acc, err_code);
    acc = (uint16_t)(entry_id);
    acc = (uint16_t)((acc) + (0x14U));
    acc = wfm_store_dispatch(cur_val, 0x14U, acc, err_code);
    acc = wfm_store_dispatch(cur_val, 0x2U, frame_bp - 0x1a, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x20)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x20) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x18), (uint16_t)(0x1U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1e), (uint16_t)(0xFFFFU));
    if ((src_type) == (0xAU)) { goto L_1063; }
    goto L_10f4;
L_1063:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    acc = (uint16_t)(flags);
    acc = (uint16_t)((uint16_t)((int16_t)(acc) >> ((0x1U) & 15U)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x16)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x16) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x1a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x1a) + 2U));
    acc = cal_step_process_3(mem_rd16(data_seg, (uint16_t)(dst_reg)), mem_rd16(data_seg, (uint16_t)(dst_reg + 2)), mem_rd16(data_seg, (uint16_t)(dst_reg)), mem_rd16(data_seg, (uint16_t)(dst_reg + 2)), acc, mem_rd16(data_seg, (uint16_t)(dst_reg)));
L_1086:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x20)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x20) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x24), (uint16_t)(0x0U));
    if ((rec_off) == (0x1U)) { goto L_1097; }
    goto L_126f;
L_1097:;
    acc = trig_route_eval(0xEU, dst_reg, err_code);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_10ae; }
    goto L_1288;
L_10ae:;
    acc = (uint16_t)(0x1U);
    goto L_128a;
L_10b4:;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((base_reg) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    mask_bits = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))));
    fp_acc = (double)(int16_t)(mask_bits);
    cmp_lhs = (((double)(int16_t)(mask_bits)) < (mem_fpu_rd64_bits(mem_rd64(0xC38AU, (uint16_t)(0x19ec))))) ? 0U : ((((double)(int16_t)(mask_bits)) > (mem_fpu_rd64_bits(mem_rd64(0xC38AU, (uint16_t)(0x19ec))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) < (uint16_t)(cmp_rhs)) { goto L_10e8; }
    fp_acc = (double)(int16_t)(mask_bits);
    cmp_lhs = (((double)(int16_t)(mask_bits)) < (mem_fpu_rd64_bits(mem_rd64(0xC38AU, (uint16_t)(0x19f4))))) ? 0U : ((((double)(int16_t)(mask_bits)) > (mem_fpu_rd64_bits(mem_rd64(0xC38AU, (uint16_t)(0x19f4))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) > (uint16_t)(cmp_rhs)) { goto L_10e8; }
    goto L_0f3e;
L_10e8:;
    mem_wr16(0x27EBU, 0x0000U, (uint16_t)(0xD6U));
    goto L_1288;
L_10f4:;
    if ((mem_rd16(0x27EBU, 0x0124U)) != (0x0U)) { goto L_111e; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    acc = wfm_sched_q_process(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0xFFFFU);
    mem_wr16(0x27EBU, 0x0122U, (uint16_t)(acc));
    if ((int16_t)(mem_rd16(0x27EBU, 0x0122U)) >= (int16_t)(0x0U)) { goto L_111e; }
    goto L_1288;
L_111e:;
    acc = rom_sub_F117_05CB(1U, mem_rd16(0x27EBU, 0x0122U));
    mem_wr16(0x27EBU, 0x0126U, (uint16_t)(acc));
    mem_wr16(0x27EBU, 0x0128U, (uint16_t)(data_reg));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    fp_acc = (double)(int16_t)(mask_bits);
    acc = rom_fpu_check_exception(1U, mem_rd16(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x16)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x16) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x1a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x1a) + 2U));
    acc = cal_step_copy_buf(mem_rd16(data_seg, (uint16_t)(dst_reg)), mem_rd16(data_seg, (uint16_t)(dst_reg + 2)), mem_rd16(data_seg, (uint16_t)(dst_reg)), mem_rd16(data_seg, (uint16_t)(dst_reg + 2)), 0U);
    if ((mem_rd16(0x27EBU, 0x0124U)) == (0x0U)) { goto L_116a; }
    goto L_1086;
L_116a:;
    acc = rom_sub_F117_04C8(1U, mem_rd16(0x27EBU, 0x0122U));
    mem_wr16(0x27EBU, 0x0122U, (uint16_t)(0xFFFFU));
    goto L_1086;
L_1185:;
    if ((rec_off) == (0x1U)) { goto L_118e; }
    goto L_120f;
L_118e:;
    acc = param_trace_base_get(cur_val, 0x3U, frame_bp - 0xa, 0x1130U);
    acc = (uint16_t)(entry_id);
    acc = (uint16_t)((acc) + (0x4U));
    acc = vertical_cfg_dispatch(limit_val, 0U, acc, err_code);
    acc = vertical_cfg_dispatch(limit_val, 0x2U, entry_id, err_code);
    acc = (uint16_t)(entry_id);
    acc = (uint16_t)((acc) + (0x10U));
    acc = vertical_cfg_dispatch(limit_val, 0x3U, acc, err_code);
    acc = (uint16_t)(entry_id);
    acc = (uint16_t)((acc) + (0x14U));
    acc = vertical_cfg_dispatch(limit_val, 0x8U, acc, err_code);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x20)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x20) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x18), (uint16_t)(0x0U));
    acc = (uint16_t)(limit_val);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1e), (uint16_t)(acc));
L_120f:;
    acc = trace_base_dispatch(cur_val, 0x6U, frame_bp - 0x1a, 0x1130U);
    acc = param_math_dep_get(status, 0x7U, frame_bp - 0x22, 0x1130U);
    fp_acc = (double)(int16_t)(mask_bits);
    acc = rom_fpu_check_exception(1U, cfg_word);
    acc = (uint16_t)(flags);
    acc = (uint16_t)((uint16_t)((int16_t)(acc) >> ((0x1U) & 15U)));
    acc = trig_route_fpu_calc_2(src_type, range_lo, mode_val, chan_idx, rec_seg, acc, attr_val, step_cnt);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_126d; }
    goto L_1086;
L_126d:;
    goto L_1288;
L_126f:;
    acc = trig_route_eval(0xFU, entry_id, err_code);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_1288; }
    goto L_10ae;
L_1288:;
    acc = (uint16_t)((acc) - (acc));
L_128a:;
    return acc;
}

/* ============================================================================
 * C38A:1290 (phys 0xC4B30..0xC4BDC, size=173B)
 * Trigger source routing & validation: eval
 * ============================================================================ */
uint16_t trig_route_eval(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC38AU, ext_seg = 0xC38AU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    acc = rom_sub_F0BB_01A7(2U, mem_rd16(0x2887U, 0x0000U), 0xEU);
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = (uint16_t)((acc) | (data_reg));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_12b9; }
    acc = (uint16_t)((acc) - (acc));
    goto L_1337;
L_12b9:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(0x0U));
    acc = (uint16_t)(mem_rd16(0x27EBU, 0x0130U));
    data_reg = (uint16_t)(mem_rd16(0x27EBU, 0x0132U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(data_reg));
    acc = (uint16_t)(mem_rd16(0x27EBU, 0x0130U));
    acc = (uint16_t)((acc) | (mem_rd16(0x27EBU, 0x0132U)));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_12f9; }
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(data_reg));
L_12f9:;
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    mem_wr16(0x27EBU, 0x0130U, (uint16_t)(acc));
    mem_wr16(0x27EBU, 0x0132U, (uint16_t)(data_reg));
    acc = (uint16_t)(mem_rd16(0x27EBU, 0x012CU));
    acc = (uint16_t)((acc) | (mem_rd16(0x27EBU, 0x012EU)));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_1320; }
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    mem_wr16(0x27EBU, 0x012CU, (uint16_t)(acc));
    mem_wr16(0x27EBU, 0x012EU, (uint16_t)(data_reg));
L_1320:;
    acc = (uint16_t)(src_type);
    data_reg = (uint16_t)(chan_idx);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(data_reg));
    acc = (uint16_t)(trig_id);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = (uint16_t)(0x1U);
L_1337:;
    return acc;
}

/* ============================================================================
 * C38A:133D (phys 0xC4BDD..0xC4F14, size=824B)
 * Trigger source routing & validation: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t trig_route_dispatch(uint16_t trig_id, uint16_t src_type)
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
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC38AU, ext_seg = 0xC38AU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)flags; (void)limit_val; (void)rec_off; (void)step_cnt; (void)fp_tmp;
    if ((src_type) == (0x0U)) { goto L_134e; }
    goto L_160d;
L_134e:;
    acc = param_trig_source_get(trig_id, 0x1U, frame_bp - 4, 0x1130U);
    acc = param_trig_source_get(trig_id, 0xCU, frame_bp - 2, 0x1130U);
    acc = (uint16_t)(slot_idx);
    if ((uint16_t)(acc) <= (uint16_t)(0x7U)) { goto L_1381; }
    goto L_166f;
L_1381:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_139a;
    case 1U: goto L_13f6;
    case 2U: goto L_1404;
    case 3U: goto L_147c;
    case 4U: goto L_14ec;
    case 5U: goto L_152f;
    case 6U: goto L_1595;
    case 7U: goto L_15cf;
    default: break;
    }
L_139a:;
    acc = trig_route_process_3(trig_id);
    if ((status) != (0x1U)) { goto L_13d2; }
    acc = (uint16_t)(mem_rd16(0x27EBU, 0x0338U));
    data_reg = (uint16_t)(mem_rd16(0x27EBU, 0x033AU));
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    fp_acc = -(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
L_13cc:;
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (fp_acc));
    goto L_166f;
L_13d2:;
    acc = (uint16_t)(mem_rd16(0x27EBU, 0x033CU));
    data_reg = (uint16_t)(mem_rd16(0x27EBU, 0x033EU));
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)(0U - (acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
L_13f1:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_166f;
L_13f6:;
    acc = trig_route_process_3(trig_id);
    goto L_166f;
L_1404:;
    acc = trig_route_process_3(trig_id);
    acc = trig_route_process_4(trig_id);
    if ((status) != (0x1U)) { goto L_1450; }
    mem_wr16(0x27EBU, 0x0338U, (uint16_t)((mem_rd16(0x27EBU, 0x0338U)) - (0x4U)));
    acc = (uint16_t)(mem_rd16(0x27EBU, 0x0338U));
    data_reg = (uint16_t)(mem_rd16(0x27EBU, 0x033AU));
    rec_off = (uint16_t)(acc);
    flags = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 4)));
    attr_val = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 4))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))) - (double)(int16_t)(attr_val));
L_144a:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x12) + 2U));
    goto L_13cc;
L_1450:;
    mem_wr16(0x27EBU, 0x033CU, (uint16_t)((mem_rd16(0x27EBU, 0x033CU)) - (0x2U)));
    acc = (uint16_t)(mem_rd16(0x27EBU, 0x033CU));
    data_reg = (uint16_t)(mem_rd16(0x27EBU, 0x033EU));
    step_cnt = (uint16_t)(acc);
    limit_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    tmp_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)((acc) - (tmp_val));
L_1476:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xc) + 2U));
    goto L_13f1;
L_147c:;
    acc = trig_route_process_3(trig_id);
    acc = trig_route_process_4(trig_id);
    if ((status) != (0x1U)) { goto L_14c4; }
    mem_wr16(0x27EBU, 0x0338U, (uint16_t)((mem_rd16(0x27EBU, 0x0338U)) - (0x4U)));
    acc = (uint16_t)(mem_rd16(0x27EBU, 0x0338U));
    data_reg = (uint16_t)(mem_rd16(0x27EBU, 0x033AU));
    rec_off = (uint16_t)(acc);
    flags = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 4)));
    attr_val = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 4))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))) + (double)(int16_t)(attr_val));
    goto L_144a;
L_14c4:;
    mem_wr16(0x27EBU, 0x033CU, (uint16_t)((mem_rd16(0x27EBU, 0x033CU)) - (0x2U)));
    acc = (uint16_t)(mem_rd16(0x27EBU, 0x033CU));
    data_reg = (uint16_t)(mem_rd16(0x27EBU, 0x033EU));
    step_cnt = (uint16_t)(acc);
    limit_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    tmp_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)((acc) + (tmp_val));
    goto L_1476;
L_14ec:;
    acc = trig_route_process_3(trig_id);
    acc = trig_route_process_4(trig_id);
    mem_wr16(0x27EBU, 0x0338U, (uint16_t)((mem_rd16(0x27EBU, 0x0338U)) - (0x4U)));
    acc = (uint16_t)(mem_rd16(0x27EBU, 0x0338U));
    data_reg = (uint16_t)(mem_rd16(0x27EBU, 0x033AU));
    rec_off = (uint16_t)(acc);
    flags = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 4)));
    attr_val = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 4))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))) * (double)(int16_t)(attr_val));
    goto L_144a;
L_152f:;
    acc = trig_route_process_3(trig_id);
    acc = trig_route_process_4(trig_id);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    cmp_lhs = ((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))) < (mem_fpu_rd64_bits(mem_rd64(0xC38AU, (uint16_t)(0x1a00))))) ? 0U : (((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))) > (mem_fpu_rd64_bits(mem_rd64(0xC38AU, (uint16_t)(0x1a00))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((cmp_lhs) != (cmp_rhs)) { goto L_1568; }
L_155d:;
    mem_wr16(0x27EBU, 0x0338U, (uint16_t)((mem_rd16(0x27EBU, 0x0338U)) - (0x4U)));
    goto L_166f;
L_1568:;
    mem_wr16(0x27EBU, 0x0338U, (uint16_t)((mem_rd16(0x27EBU, 0x0338U)) - (0x4U)));
    acc = (uint16_t)(mem_rd16(0x27EBU, 0x0338U));
    data_reg = (uint16_t)(mem_rd16(0x27EBU, 0x033AU));
    rec_off = (uint16_t)(acc);
    flags = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 4)));
    attr_val = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 4))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))) / (double)(int16_t)(attr_val));
    goto L_144a;
L_1595:;
    acc = trig_route_process_3(trig_id);
    mem_wr16(0x27EBU, 0x0338U, (uint16_t)((mem_rd16(0x27EBU, 0x0338U)) + (0x4U)));
    acc = (uint16_t)(mem_rd16(0x27EBU, 0x0338U));
    data_reg = (uint16_t)(mem_rd16(0x27EBU, 0x033AU));
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    fp_acc = (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), ((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)))));
    mem_wr16(0x27EBU, 0x033CU, (uint16_t)((mem_rd16(0x27EBU, 0x033CU)) - (0x2U)));
    goto L_166f;
L_15cf:;
    acc = trig_route_process_3(trig_id);
    mem_wr16(0x27EBU, 0x033CU, (uint16_t)((mem_rd16(0x27EBU, 0x033CU)) + (0x2U)));
    acc = (uint16_t)(mem_rd16(0x27EBU, 0x033CU));
    data_reg = (uint16_t)(mem_rd16(0x27EBU, 0x033EU));
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_155d;
L_160d:;
    if ((src_type) != (0x1U)) { goto L_166f; }
    acc = param_math_dep_get(trig_id, 0x1U, frame_bp - 6, 0x1130U);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((acc) - (0x2U));
    if ((uint16_t)(acc) > (uint16_t)(0x2U)) { goto L_166f; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_1653;
    case 1U: goto L_1641;
    case 2U: goto L_1653;
    default: break;
    }
L_1641:;
    mem_wr16(0x27EBU, 0x033CU, (uint16_t)((mem_rd16(0x27EBU, 0x033CU)) + (0x2U)));
    acc = (uint16_t)(0x3U);
    goto L_1663;
L_1653:;
    mem_wr16(0x27EBU, 0x0338U, (uint16_t)((mem_rd16(0x27EBU, 0x0338U)) + (0x4U)));
    acc = (uint16_t)(0x4U);
L_1663:;
    acc = param_math_dep_get(trig_id, acc, 0U, 0U);
L_166f:;
    return acc;
}

/* ============================================================================
 * C38A:1675 (phys 0xC4F15..0xC4F57, size=67B)
 * Trigger source routing & validation: process
 * ============================================================================ */
uint16_t trig_route_process_3(uint16_t trig_id)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, frame_bp = 0U;
    src_reg = (uint16_t)(trig_id);
    acc = param_trig_source_get(src_reg, 0x6U, frame_bp - 2, 0x1130U);
    acc = param_trig_source_get(src_reg, 0x7U, frame_bp - 4, 0x1130U);
    acc = trig_route_dispatch(status, slot_idx);
    return acc;
}

/* ============================================================================
 * C38A:16B8 (phys 0xC4F58..0xC4F9A, size=67B)
 * Trigger source routing & validation: process
 * ============================================================================ */
uint16_t trig_route_process_4(uint16_t trig_id)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, frame_bp = 0U;
    src_reg = (uint16_t)(trig_id);
    acc = param_trig_source_get(src_reg, 0x8U, frame_bp - 2, 0x1130U);
    acc = param_trig_source_get(src_reg, 0x9U, frame_bp - 4, 0x1130U);
    acc = trig_route_dispatch(status, slot_idx);
    return acc;
}

/* ============================================================================
 * C38A:16FB (phys 0xC4F9B..0xC50DE, size=324B)
 * Trigger source routing & validation: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t trig_route_fpu_calc_2(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope, uint16_t mode, uint16_t flags, uint16_t aux_cfg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC38AU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)cur_val; (void)tmp_val; (void)fp_acc; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x22)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC38AU, (uint16_t)(0x19b0))));
    data_seg = (uint16_t)(mem_rd16(0xC38AU, (uint16_t)(0x19b2)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
L_1719:;
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = (uint16_t)((acc) | (data_reg));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_1737; }
    acc = (uint16_t)(slot_idx);
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x14)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x16)));
    goto L_1719;
L_1737:;
    if ((trig_id) != (0xBU)) { goto L_176f; }
    if ((mem_rd16(0x27EBU, 0x0124U)) != (0x0U)) { goto L_1768; }
    acc = wfm_sched_q_process(0x1400U, 0xFFFFU);
    mem_wr16(0x27EBU, 0x0122U, (uint16_t)(acc));
    if ((int16_t)(mem_rd16(0x27EBU, 0x0122U)) >= (int16_t)(0x0U)) { goto L_1768; }
L_1763:;
    acc = (uint16_t)((acc) - (acc));
    goto L_1839;
L_1768:;
    mem_wr16(0x27EBU, 0x0124U, (uint16_t)((mem_rd16(0x27EBU, 0x0124U)) + 1U));
L_176f:;
    acc = rom_sub_F0BB_01A7(2U, mem_rd16(0x2887U, 0x0000U), 0x18U);
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = (uint16_t)((acc) | (data_reg));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_17b2; }
    mem_wr16(0x27EBU, 0x0124U, (uint16_t)((mem_rd16(0x27EBU, 0x0124U)) - 1U));
    if ((mem_rd16(0x27EBU, 0x0124U)) != (0x0U)) { goto L_1763; }
    acc = rom_sub_F117_04C8(1U, mem_rd16(0x27EBU, 0x0122U));
    mem_wr16(0x27EBU, 0x0122U, (uint16_t)(0xFFFFU));
    goto L_1763;
L_17b2:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(trig_id);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = (uint16_t)(src_type);
    data_reg = (uint16_t)(chan_idx);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(data_reg));
    acc = (uint16_t)(level_val);
    data_reg = (uint16_t)(slope);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(data_reg));
    acc = (uint16_t)(mode);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(acc));
    acc = (uint16_t)(flags);
    data_reg = (uint16_t)(aux_cfg);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xe), (uint16_t)(data_reg));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x1130U, (uint16_t)(frame_bp + 0x1a)));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x10), (mem_fpu_rd64_bits(mem_rd64(0x1130U, (uint16_t)(frame_bp + 0x1a)))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x14), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x16), (uint16_t)(0x0U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x22)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC38AU, (uint16_t)(0x19b0))));
    data_seg = (uint16_t)(mem_rd16(0xC38AU, (uint16_t)(0x19b2)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)((acc) | (mem_rd16(data_seg, (uint16_t)(dst_reg + 2))));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_1827; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x22)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC38AU, (uint16_t)(0x19b0))));
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
    goto L_1836;
L_1827:;
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x14), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x16), (uint16_t)(data_reg));
L_1836:;
    acc = (uint16_t)(0x1U);
L_1839:;
    return acc;
}

/* ============================================================================
 * C38A:183F (phys 0xC50DF..0xC51A5, size=199B)
 * Trigger source routing & validation: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t trig_route_fpu_calc_3(uint16_t trig_id)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC38AU, ext_seg = 0xC38AU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)slot_idx; (void)status; (void)fp_acc; (void)fp_tmp;
    acc = (uint16_t)(mem_rd16(0x27EBU, 0x0122U));
    if ((acc) == (0xFFFFU)) { goto L_1866; }
    acc = rom_sub_F117_05CB(1U, acc);
    mem_wr16(0x27EBU, 0x0126U, (uint16_t)(acc));
    mem_wr16(0x27EBU, 0x0128U, (uint16_t)(data_reg));
L_1866:;
    dst_reg = (uint16_t)(trig_id);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC38AU, (uint16_t)(0x19b0))));
    data_seg = (uint16_t)(mem_rd16(0xC38AU, (uint16_t)(0x19b2)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
L_187c:;
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = (uint16_t)((acc) | (data_reg));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_1900; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) == (0xAU)) { goto L_1897; }
    if ((acc) == (0xBU)) { goto L_18c2; }
    goto L_18f4;
L_1897:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xc)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg + 0xc) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 6)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg + 6) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg + 2) + 2U));
    acc = cal_step_process_3(mem_rd16(data_seg, (uint16_t)(dst_reg)), mem_rd16(data_seg, (uint16_t)(dst_reg + 2)), mem_rd16(data_seg, (uint16_t)(dst_reg)), mem_rd16(data_seg, (uint16_t)(dst_reg + 2)), mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)), mem_rd16(data_seg, (uint16_t)(dst_reg)));
    goto L_18f4;
L_18c2:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xc)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg + 0xc) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x10)));
    acc = rom_fpu_check_exception(1U, mem_rd16(data_seg, (uint16_t)(dst_reg)));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 6)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg + 6) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg + 2) + 2U));
    acc = cal_step_copy_buf(mem_rd16(data_seg, (uint16_t)(dst_reg)), mem_rd16(data_seg, (uint16_t)(dst_reg + 2)), mem_rd16(data_seg, (uint16_t)(dst_reg)), mem_rd16(data_seg, (uint16_t)(dst_reg + 2)), 0U);
L_18f4:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x14)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x16)));
    goto L_187c;
L_1900:;
    return acc;
}

/* ============================================================================
 * C38A:1906 (phys 0xC51A6..0xC523E, size=153B)
 * Trigger source routing & validation: eval
 * ============================================================================ */
uint16_t trig_route_eval_2(uint16_t trig_id)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC38AU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)slot_idx;
    dst_reg = (uint16_t)(trig_id);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC38AU, (uint16_t)(0x19b0))));
    data_seg = (uint16_t)(mem_rd16(0xC38AU, (uint16_t)(0x19b2)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
L_1924:;
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = (uint16_t)((acc) | (data_reg));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_197f; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0xBU)) { goto L_195c; }
    mem_wr16(0x27EBU, 0x0124U, (uint16_t)((mem_rd16(0x27EBU, 0x0124U)) - 1U));
    if ((mem_rd16(0x27EBU, 0x0124U)) != (0x0U)) { goto L_195c; }
    acc = rom_sub_F117_04C8(1U, mem_rd16(0x27EBU, 0x0122U));
    mem_wr16(0x27EBU, 0x0122U, (uint16_t)(0xFFFFU));
L_195c:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x14)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x16)));
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    acc = rom_sub_F0BB_032A(2U, dst_reg, status);
    acc = (uint16_t)(tmp_val);
    data_reg = (uint16_t)(cur_val);
    goto L_1924;
L_197f:;
    dst_reg = (uint16_t)(trig_id);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC38AU, (uint16_t)(0x19b0))));
    data_seg = (uint16_t)(mem_rd16(0xC38AU, (uint16_t)(0x19b2)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x0U));
    return acc;
}

/* ============================================================================
 * C52B:0000 (phys 0xC52B0..0xC5775, size=1222B)
 * Trigger hardware programming: coord
 * ============================================================================ */
uint16_t trig_hw_coord(uint16_t trig_id)
{
    uint16_t attr_val = 0U;
    uint16_t cfg_word = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t entry_id = 0U;
    uint16_t err_code = 0U;
    uint16_t flags = 0U;
    uint16_t mask_bits = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, src_reg = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)attr_val; (void)range_lo;
    src_reg = (uint16_t)(trig_id);
    acc = param_trace_desc_get(src_reg, 0x1U, frame_bp - 0x1e, 0x1130U);
    acc = trig_tb_coord_2(src_reg, range_hi);
    status = (uint16_t)(acc);
    if ((status) == (0xFFFFU)) { goto L_0035; }
    goto L_0287;
L_0035:;
    acc = (uint16_t)(0x108U);
    goto L_04c0;
L_003b:;
    acc = param_wfm_attr_get(src_reg, 0x8U, frame_bp - 0x24, 0x1130U);
    if ((cfg_word) != (0x2U)) { goto L_0071; }
    acc = param_trace_state_get(src_reg, 0x3U, frame_bp - 0x26, 0x1130U);
    if ((mask_bits) != (0x1U)) { goto L_0071; }
    acc = (uint16_t)(0x9DU);
    goto L_04c0;
L_0071:;
    acc = trig_tb_coord(src_reg, range_hi);
    acc = trig_tb_dispatch(src_reg, range_hi);
    flags = (uint16_t)(0x0U);
    acc = param_math_expr_get(0U, 0x2U, frame_bp - 0x14, 0x1130U);
    acc = param_trace_desc_set(src_reg, 0xFU, frame_bp - 0x14, 0x1130U);
    if ((rec_off) == (0x1U)) { goto L_00c8; }
    acc = ll1_parser_process_9(src_reg);
    if ((acc) != (0x1U)) { goto L_00cd; }
L_00c8:;
    flags = (uint16_t)(0x1U);
L_00cd:;
    acc = param_trace_desc_set(src_reg, 0x20U, frame_bp - 0x12, 0x1130U);
    if ((flags) == (0x0U)) { goto L_00f7; }
    acc = (uint16_t)(mem_rd16(0x281FU, 0x0000U));
    if ((acc) != (0x1U)) { goto L_010e; }
    if ((range_hi) == (0x1U)) { goto L_010e; }
L_00f7:;
    range_lo = (uint16_t)(0x1U);
    acc = param_trace_desc_set(src_reg, 0xEU, frame_bp - 0x1c, 0x1130U);
L_010e:;
    acc = trig_tb_fpu_calc(src_reg, range_hi);
    acc = param_trace_desc_get(src_reg, 0x2U, frame_bp - 6, 0x1130U);
    acc = param_trace_desc_get(src_reg, 0x3U, frame_bp - 0x1a, 0x1130U);
    acc = param_wfm_attr_get(src_reg, 0xFU, frame_bp - 0x22, 0x1130U);
    acc = param_wfm_attr_get(src_reg, 0x10U, frame_bp - 0x20, 0x1130U);
    acc = param_wfm_attr_get(src_reg, 0x8U, frame_bp - 0x24, 0x1130U);
    if ((cfg_word) == (0x1U)) { goto L_017d; }
    goto L_0296;
L_017d:;
    acc = trace_desc_process(src_reg, cur_val);
    tmp_val = (uint16_t)(acc);
    acc = trace_base_dispatch(tmp_val, 0x6U, frame_bp - 0xc, 0x1130U);
    acc = param_channel_cfg_set(src_reg, 0x2CU, frame_bp - 0xc, 0x1130U);
    flags = (uint16_t)(0x0U);
    acc = param_math_dep_set(cur_val, 0x8U, frame_bp - 0x12, 0x1130U);
    acc = param_trace_desc_set(src_reg, 0x20U, frame_bp - 0x12, 0x1130U);
L_01dd:;
    acc = trig_route_process(src_reg);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_01f4; }
    acc = (uint16_t)(mem_rd16(0x27EBU, 0x0000U));
    goto L_04c0;
L_01f4:;
    acc = param_wfm_attr_get(src_reg, 0x11U, frame_bp - 0xe, 0x1130U);
    if ((step_cnt) != (0x1U)) { goto L_0222; }
    acc = trig_tb_process(src_reg, range_hi);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0222; }
    acc = (uint16_t)(0xF8U);
    goto L_04c0;
L_0222:;
    acc = trig_hw_dispatch_2(src_reg);
    acc = trig_hw_coord_5(src_reg, range_hi);
    attr_val = (uint16_t)(0x1U);
    acc = param_channel_cfg_set(src_reg, 0x28U, frame_bp - 0x10, 0x1130U);
    if ((cfg_word) == (0x2U)) { goto L_026b; }
    acc = wfm_sched_slot_ipc_send(src_reg, 0x1U);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_026b; }
    acc = (uint16_t)(0xF1U);
    goto L_04c0;
L_026b:;
    range_lo = (uint16_t)(0x0U);
    acc = param_wfm_attr_set(src_reg, 0x1U, frame_bp - 0x1c, 0x1130U);
    acc = (uint16_t)((acc) - (acc));
    goto L_04c0;
L_0287:;
    if ((status) == (0xFFFEU)) { goto L_0290; }
    goto L_003b;
L_0290:;
    acc = (uint16_t)(0x128U);
    goto L_04c0;
L_0296:;
    if ((err_code) == (0x1U)) { goto L_029f; }
    goto L_0347;
L_029f:;
    if ((entry_id) == (0x1U)) { goto L_02a8; }
    goto L_0347;
L_02a8:;
    acc = param_channel_cfg_get(src_reg, 0x4U, frame_bp - 4, 0x1130U);
    acc = wfm_sched_q_process(slot_idx, 0xFFFFU);
    rec_seg = (uint16_t)(acc);
    if ((int16_t)(rec_seg) >= (int16_t)(0x0U)) { goto L_02d8; }
L_02d2:;
    acc = (uint16_t)(0xFFU);
    goto L_04c0;
L_02d8:;
    acc = param_channel_cfg_set(src_reg, 0x3U, frame_bp - 0x16, 0x1130U);
    flags = (uint16_t)(0x0U);
    acc = param_math_dep_set(cur_val, 0x8U, frame_bp - 0x12, 0x1130U);
    acc = param_trace_desc_get(src_reg, 0x14U, frame_bp - 6, 0x1130U);
    acc = param_math_dep_set(cur_val, 0x8U, frame_bp - 0x12, 0x1130U);
    acc = param_trace_desc_set(src_reg, 0x20U, frame_bp - 0x12, 0x1130U);
    acc = trig_hw_coord_2(src_reg);
    goto L_01dd;
L_0347:;
    acc = param_channel_cfg_get(src_reg, 0x4U, frame_bp - 4, 0x1130U);
    acc = wfm_sched_q_process(slot_idx, 0xFFFFU);
    rec_seg = (uint16_t)(acc);
    if ((int16_t)(rec_seg) >= (int16_t)(0x0U)) { goto L_0374; }
    goto L_02d2;
L_0374:;
    acc = param_channel_cfg_set(src_reg, 0x3U, frame_bp - 0x16, 0x1130U);
    acc = trig_hw_process(src_reg, flags);
    acc = trig_hw_coord_2(src_reg);
    if ((range_hi) != (0x0U)) { goto L_0410; }
    acc = (uint16_t)(mem_rd16(0x281FU, 0x0000U));
    if ((acc) != (0x1U)) { goto L_03bf; }
    acc = wfm_sched_ctl_coord(src_reg);
    acc = trace_desc_fpu_calc_2(src_reg);
L_03bf:;
    acc = trig_hw_dispatch(cur_val, mode_val, flags);
    chan_idx = (uint16_t)(acc);
    if ((chan_idx) != (0xFFFFU)) { goto L_03ef; }
    goto L_04bd;
L_03dc:;
    acc = trig_hw_coord_3(src_reg);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_03ec; }
    goto L_01dd;
L_03ec:;
    goto L_02d2;
L_03ef:;
    if ((chan_idx) != (0x1U)) { goto L_03dc; }
    acc = (uint16_t)(0x2U);
L_03fc:;
    acc = trig_hw_coord_4(flags, src_reg, acc, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_03dc; }
    goto L_04bd;
L_0410:;
    if ((range_hi) != (0x1U)) { goto L_03dc; }
    acc = ll1_parser_process_10(src_reg, err_code, entry_id, rec_off);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0432; }
    acc = (uint16_t)(0xDDU);
    goto L_04c0;
L_0432:;
    acc = trig_hw_dispatch(cur_val, mode_val, flags);
    chan_idx = (uint16_t)(acc);
    if ((chan_idx) != (0xFFFFU)) { goto L_049f; }
    goto L_04bd;
L_044e:;
    acc = param_trace_desc_get(src_reg, 0x14U, frame_bp - 6, 0x1130U);
    acc = param_trace_desc_get(src_reg, 0x15U, frame_bp - 0x1a, 0x1130U);
    acc = trig_hw_dispatch(cur_val, mode_val, flags);
    chan_idx = (uint16_t)(acc);
    if ((chan_idx) == (0xFFFFU)) { goto L_04bd; }
    if ((chan_idx) == (0x1U)) { goto L_0495; }
    goto L_03dc;
L_0495:;
    acc = (uint16_t)(0x14U);
    goto L_03fc;
L_049f:;
    if ((chan_idx) != (0x1U)) { goto L_044e; }
    acc = trig_hw_coord_4(flags, src_reg, 0x2U, 0x3U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_044e; }
L_04bd:;
    acc = (uint16_t)(0xA0U);
L_04c0:;
    return acc;
}

/* ============================================================================
 * C52B:04C6 (phys 0xC5776..0xC57BA, size=69B)
 * Trigger hardware programming: process
 * ============================================================================ */
uint16_t trig_hw_process(uint16_t trig_id, uint16_t src_type)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)trig_id; (void)src_type; (void)status;
    status = (uint16_t)(0x0U);
L_04d1:;
    acc = param_db_dispatch(0x8U, 0x7U, frame_bp + 0xa, 0x1130U, frame_bp - 2, 0x1130U);
    src_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_0505; }
    acc = param_math_dep_set(src_reg, 0x8U, frame_bp + 0xc, 0x1130U);
    goto L_04d1;
L_0505:;
    return acc;
}

/* ============================================================================
 * C52B:050B (phys 0xC57BB..0xC5877, size=189B)
 * Trigger hardware programming: coord
 * ============================================================================ */
uint16_t trig_hw_coord_2(uint16_t trig_id)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)status; (void)tmp_val;
    acc = param_trace_desc_get(trig_id, 0x27U, frame_bp - 4, 0x1130U);
    status = (uint16_t)(0x0U);
L_052c:;
    acc = param_db_dispatch(0x8U, 0x7U, frame_bp + 0xa, 0x1130U, frame_bp - 2, 0x1130U);
    src_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_05c2; }
    acc = param_math_dep_get(src_reg, 0x1U, frame_bp - 0xc, 0x1130U);
    acc = param_math_dep_get(src_reg, 0x2U, frame_bp - 0xa, 0x1130U);
    if ((step_cnt) != (0x0U)) { goto L_0589; }
    acc = param_trace_base_get(limit_val, 0x4U, frame_bp - 6, 0x1130U);
    goto L_05a0;
L_0589:;
    if ((step_cnt) != (0x1U)) { goto L_05a3; }
    acc = param_wfm_store_get(limit_val, 0x1U, frame_bp - 6, 0x1130U);
L_05a0:;
L_05a3:;
    acc = (uint16_t)(cur_val);
    { int16_t divisor = (int16_t)(slot_idx); if (divisor != 0) { int32_t numer = ((int32_t)(int16_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    tmp_val = (uint16_t)(acc);
    acc = param_math_dep_set(src_reg, 0x5U, frame_bp - 8, 0x1130U);
    goto L_052c;
L_05c2:;
    return acc;
}

/* ============================================================================
 * C52B:05C8 (phys 0xC5878..0xC5B2C, size=693B)
 * Trigger hardware programming: coord
 * ============================================================================ */
uint16_t trig_hw_coord_3(uint16_t trig_id)
{
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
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
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)cur_val;
    acc = param_trace_desc_get(trig_id, 0x2U, frame_bp - 0xe, 0x1130U);
    acc = param_trace_desc_get(trig_id, 0x27U, frame_bp - 4, 0x1130U);
    cur_val = (uint16_t)(0x0U);
L_05fd:;
    acc = param_db_dispatch(0x3U, 0xAU, frame_bp + 0xa, 0x1130U, frame_bp - 6, 0x1130U);
    src_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_0620; }
    goto L_0875;
L_0620:;
    acc = param_trig_source_get(src_reg, 0x1U, frame_bp - 0x14, 0x1130U);
    if ((rec_seg) != (0x9U)) { goto L_05fd; }
    acc = param_trig_source_get(src_reg, 0x2U, frame_bp - 2, 0x1130U);
    acc = param_trig_source_get(src_reg, 0x5U, frame_bp - 0x10, 0x1130U);
    if ((int16_t)(flags) < (int16_t)(0x0U)) { goto L_0684; }
    acc = rom_sub_F117_04C8(1U, flags);
    flags = (uint16_t)(0xFFFFU);
    acc = param_trig_source_set(src_reg, 0x5U, frame_bp - 0x10, 0x1130U);
L_0684:;
    acc = param_trig_source_get(src_reg, 0x4U, frame_bp - 0xc, 0x1130U);
    acc = param_ro_info_get(status, 0x6U, frame_bp - 8, 0x1130U);
    acc = param_ro_info_get(status, 0x7U, frame_bp - 0x12, 0x1130U);
    if ((tmp_val) != (0x0U)) { goto L_06c7; }
    goto L_0792;
L_06c7:;
    if ((int16_t)(tmp_val) >= (int16_t)(0x0U)) { goto L_074c; }
    if ((rec_off) != (0x0U)) { goto L_070d; }
    acc = wfm_sched_q_process(slot_idx, 0xFFFFU);
    flags = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_06ef; }
L_06e9:;
    acc = (uint16_t)(0xFFFFU);
    goto L_0877;
L_06ef:;
    acc = rom_sub_F117_05CB(1U, flags);
    acc = rom_sub_F7DA_0028(4U, acc, data_reg, slot_idx, 0x8000U);
    goto L_073c;
L_070d:;
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = wfm_sched_q_process(acc, 0xFFFFU);
    flags = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_06e9; }
    acc = rom_sub_F117_05CB(1U, acc);
    acc = wfm_stream_fpu_calc(acc, data_reg, slot_idx);
L_073c:;
    acc = (uint16_t)(tmp_val);
    acc = (uint16_t)((acc) - 1U);
    acc = rom_sub_F7FE_0000(1U, acc);
    tmp_val = (uint16_t)(acc);
L_074c:;
    if ((int16_t)(tmp_val) > (int16_t)(0x0U)) { goto L_0755; }
    goto L_084e;
L_0755:;
    acc = (uint16_t)(step_cnt);
    acc = (uint16_t)((acc) | (limit_val));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0760; }
    goto L_084e;
L_0760:;
    if ((rec_off) != (0x0U)) { goto L_076b; }
    acc = (uint16_t)(tmp_val);
    goto L_0770;
L_076b:;
    acc = (uint16_t)(tmp_val);
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
L_0770:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = rom_sub_F0BB_01A7(2U, mem_rd16(0x2887U, 0x0000U), acc);
    step_cnt = (uint16_t)(acc);
    limit_val = (uint16_t)(data_reg);
    acc = (uint16_t)((acc) | (data_reg));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_078f; }
    goto L_084e;
L_078f:;
    goto L_06e9;
L_0792:;
    if ((status) == (0xAU)) { goto L_07a1; }
    if ((status) == (0xBU)) { goto L_07a1; }
    goto L_083f;
L_07a1:;
    acc = param_trig_source_get(src_reg, 0x6U, frame_bp - 0x16, 0x1130U);
    acc = param_math_dep_get(chan_idx, 0x2U, frame_bp - 0x18, 0x1130U);
    acc = param_math_dep_get(chan_idx, 0x1U, frame_bp - 0x1a, 0x1130U);
    if ((range_lo) != (0x1U)) { goto L_07f4; }
    acc = param_wfm_store_get(mode_val, 0x1U, frame_bp - 0x1c, 0x1130U);
    goto L_0805;
L_07f4:;
    acc = param_trace_base_get(mode_val, 0x4U, frame_bp - 0x1c, 0x1130U);
L_0805:;
    acc = wfm_sched_q_process(range_hi, 0xFFFFU);
    flags = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_0821; }
    goto L_06e9;
L_0821:;
    acc = rom_sub_F117_05CB(1U, flags);
    acc = rom_sub_F7DA_0028(4U, acc, data_reg, range_hi, 0x8000U);
    goto L_084e;
L_083f:;
    flags = (uint16_t)(0xFFFFU);
    step_cnt = (uint16_t)(0x0U);
    limit_val = (uint16_t)(0x0U);
L_084e:;
    acc = param_trig_source_set(src_reg, 0x5U, frame_bp - 0x10, 0x1130U);
    acc = param_trig_source_set(src_reg, 0x4U, frame_bp - 0xc, 0x1130U);
    goto L_05fd;
L_0875:;
    acc = (uint16_t)((acc) - (acc));
L_0877:;
    return acc;
}

/* ============================================================================
 * C52B:087D (phys 0xC5B2D..0xC614E, size=1570B)
 * Trigger hardware programming: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t trig_hw_dispatch(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx)
{
    uint16_t attr_val = 0U;
    uint16_t cfg_word = 0U;
    uint16_t col_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t dst_idx = 0U;
    uint16_t entry_id = 0U;
    uint16_t err_code = 0U;
    uint16_t limit_val = 0U;
    uint16_t mask_bits = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t row_idx = 0U;
    uint16_t slot_idx = 0U;
    uint16_t src_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tag_val = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, frame_bp = 0U;
    (void)cfg_word; (void)entry_id;
    src_reg = (uint16_t)(trig_id);
    entry_id = (uint16_t)(0x1U);
    cfg_word = (uint16_t)(0x0U);
    acc = (uint16_t)(0xFFFFU);
    limit_val = (uint16_t)(acc);
    step_cnt = (uint16_t)(acc);
    if ((src_type) == (0x0U)) { goto L_08a4; }
    goto L_0dee;
L_08a4:;
    acc = param_trig_source_get(src_reg, 0x1U, frame_bp - 0x1a, 0x1130U);
    acc = (uint16_t)(rec_off);
    if ((uint16_t)(acc) <= (uint16_t)(0x9U)) { goto L_08c1; }
    goto L_0e99;
L_08c1:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_08de;
    case 1U: goto L_08de;
    case 2U: goto L_0939;
    case 3U: goto L_0939;
    case 4U: goto L_0a2c;
    case 5U: goto L_0a2c;
    case 6U: goto L_0e99;
    case 7U: goto L_0e99;
    case 8U: goto L_0e99;
    case 9U: goto L_0ada;
    default: break;
    }
L_08de:;
    acc = param_trig_source_get(src_reg, 0x6U, frame_bp - 2, 0x1130U);
    acc = param_trig_source_get(src_reg, 0x7U, frame_bp - 0x1c, 0x1130U);
    acc = trig_hw_dispatch(status, rec_seg, chan_idx);
    range_lo = (uint16_t)(acc);
    if ((acc) != (0xFFFFU)) { goto L_0921; }
L_091b:;
    acc = (uint16_t)(0xFFFFU);
    goto L_0e99;
L_0921:;
    acc = param_trig_source_set(src_reg, 0xCU, frame_bp - 0x20, 0x1130U);
    acc = (uint16_t)(range_lo);
    goto L_0e99;
L_0939:;
    acc = param_trig_source_get(src_reg, 0x6U, frame_bp - 2, 0x1130U);
    acc = param_trig_source_get(src_reg, 0x7U, frame_bp - 0x1c, 0x1130U);
    acc = trig_hw_dispatch(status, rec_seg, chan_idx);
    range_lo = (uint16_t)(acc);
    if ((acc) == (0xFFFFU)) { goto L_091b; }
    acc = param_trig_source_get(src_reg, 0x9U, frame_bp - 0x1e, 0x1130U);
    acc = param_trig_source_get(src_reg, 0x8U, frame_bp - 4, 0x1130U);
    acc = trig_hw_dispatch(slot_idx, mode_val, chan_idx);
    range_hi = (uint16_t)(acc);
    if ((acc) != (0xFFFFU)) { goto L_09b6; }
    goto L_091b;
L_09b6:;
    if ((range_lo) != (0x0U)) { goto L_09d7; }
    if ((range_hi) != (0x0U)) { goto L_09d7; }
    acc = param_trig_source_set(src_reg, 0xCU, frame_bp - 0x20, 0x1130U);
    goto L_0e97;
L_09d7:;
    if ((range_hi) != (0x0U)) { goto L_09f6; }
    acc = trig_hw_process_2(0x6U, 0x1U, src_reg);
    if ((acc) != (0xFFFFU)) { goto L_09f6; }
    goto L_091b;
L_09f6:;
    if ((range_lo) != (0x0U)) { goto L_0a14; }
    acc = (uint16_t)((acc) - (acc));
L_09ff:;
    acc = trig_hw_process_2(0x6U, acc, 0U);
    if ((acc) != (0xFFFFU)) { goto L_0a14; }
    goto L_091b;
L_0a14:;
    acc = param_trig_source_set(src_reg, 0xCU, frame_bp - 0x26, 0x1130U);
L_0a26:;
    acc = (uint16_t)(0x1U);
    goto L_0e99;
L_0a2c:;
    acc = param_trig_source_get(src_reg, 0x6U, frame_bp - 2, 0x1130U);
    acc = param_trig_source_get(src_reg, 0x7U, frame_bp - 0x1c, 0x1130U);
    acc = trig_hw_dispatch(status, rec_seg, chan_idx);
    range_lo = (uint16_t)(acc);
    if ((acc) != (0xFFFFU)) { goto L_0a6c; }
    goto L_091b;
L_0a6c:;
    if ((range_lo) != (0x0U)) { goto L_0a8a; }
    acc = trig_hw_process_2(0x6U, 0U, src_reg);
    if ((acc) != (0xFFFFU)) { goto L_0a8a; }
    goto L_091b;
L_0a8a:;
    acc = param_trig_source_get(src_reg, 0x9U, frame_bp - 0x1e, 0x1130U);
    acc = param_trig_source_get(src_reg, 0x8U, frame_bp - 4, 0x1130U);
    acc = trig_hw_dispatch(slot_idx, mode_val, chan_idx);
    range_hi = (uint16_t)(acc);
    if ((acc) != (0xFFFFU)) { goto L_0aca; }
    goto L_091b;
L_0aca:;
    if ((range_hi) == (0x0U)) { goto L_0ad3; }
    goto L_0a14;
L_0ad3:;
    acc = (uint16_t)(0x1U);
    goto L_09ff;
L_0ada:;
    acc = param_trig_source_get(src_reg, 0x6U, frame_bp - 2, 0x1130U);
    acc = param_trig_source_get(src_reg, 0x7U, frame_bp - 0x1c, 0x1130U);
    acc = trig_hw_dispatch(status, rec_seg, chan_idx);
    range_lo = (uint16_t)(acc);
    if ((acc) != (0xFFFFU)) { goto L_0b1a; }
    goto L_091b;
L_0b1a:;
    acc = param_trig_source_get(src_reg, 0x9U, frame_bp - 0x1e, 0x1130U);
    if ((mode_val) == (0x2U)) { goto L_0b60; }
    acc = param_trig_source_get(src_reg, 0x8U, frame_bp - 4, 0x1130U);
    acc = trig_hw_dispatch(slot_idx, mode_val, chan_idx);
    range_hi = (uint16_t)(acc);
    if ((acc) != (0xFFFFU)) { goto L_0b60; }
    goto L_091b;
L_0b60:;
    acc = param_trig_source_get(src_reg, 0x2U, frame_bp - 6, 0x1130U);
    acc = param_ro_info_get(cur_val, 0x3U, frame_bp - 0xe, 0x1130U);
    acc = param_ro_info_get(cur_val, 0x1U, frame_bp - 0x18, 0x1130U);
    acc = param_ro_info_get(cur_val, 0x7U, frame_bp - 0x24, 0x1130U);
    if ((err_code) != (0x0U)) { goto L_0bdc; }
    acc = (uint16_t)(cur_val);
    limit_val = (uint16_t)(acc);
    acc = param_ro_info_get(limit_val, 0x8U, frame_bp - 0x2c, 0x1130U);
    goto L_0c02;
L_0bdc:;
    acc = (uint16_t)(cur_val);
    step_cnt = (uint16_t)(acc);
    acc = param_ro_info_get(step_cnt, 0x8U, frame_bp - 0x30, 0x1130U);
L_0c02:;
    acc = param_ro_info_get(0U, 0U, 0U, 0U);
    acc = param_ro_info_get(cur_val, 0xEU, frame_bp - 8, 0x1130U);
    acc = (uint16_t)(cur_val);
    if ((acc) == (tmp_val)) { goto L_0c96; }
    acc = param_ro_info_get(tmp_val, 0x7U, frame_bp - 0x24, 0x1130U);
    if ((err_code) != (0x0U)) { goto L_0c68; }
    acc = (uint16_t)(tmp_val);
    limit_val = (uint16_t)(acc);
    acc = param_ro_info_get(limit_val, 0x8U, frame_bp - 0x2c, 0x1130U);
    goto L_0c8e;
L_0c68:;
    acc = (uint16_t)(tmp_val);
    step_cnt = (uint16_t)(acc);
    acc = param_ro_info_get(step_cnt, 0x8U, frame_bp - 0x30, 0x1130U);
L_0c8e:;
    acc = param_ro_info_get(0U, 0U, 0U, 0U);
L_0c96:;
    if ((chan_idx) != (0x1U)) { goto L_0ca9; }
    if ((int16_t)(step_cnt) < (int16_t)(0x0U)) { goto L_0caf; }
L_0ca2:;
    tag_val = (uint16_t)(0x1U);
    goto L_0cb4;
L_0ca9:;
    if ((int16_t)(limit_val) < (int16_t)(0x0U)) { goto L_0ca2; }
L_0caf:;
    tag_val = (uint16_t)(0x0U);
L_0cb4:;
    if ((tag_val) != (0x0U)) { goto L_0cd2; }
    acc = param_trig_source_set(src_reg, 0xCU, frame_bp - 0x28, 0x1130U);
    acc = (uint16_t)(frame_bp - 0xa);
    goto L_0ce8;
L_0cd2:;
    acc = param_trig_source_set(src_reg, 0xCU, frame_bp - 0x26, 0x1130U);
    acc = (uint16_t)(frame_bp - 0xc);
L_0ce8:;
    acc = param_trig_source_set(src_reg, 0x2U, acc, 0U);
    if ((attr_val) != (0x1U)) { goto L_0d60; }
    if ((tag_val) != (0x0U)) { goto L_0d31; }
    acc = (uint16_t)(src_idx);
    if ((acc) != (range_lo)) { goto L_0d0d; }
    goto L_0e97;
L_0d0d:;
    if ((src_idx) == (0x0U)) { goto L_0d16; }
    goto L_0e27;
L_0d16:;
    acc = (uint16_t)((acc) - (acc));
L_0d19:;
    acc = (uint16_t)(0x7U);
L_0d1d:;
    acc = trig_hw_process_2(acc, 0U, 0U);
    if ((acc) == (0xFFFFU)) { goto L_0d2e; }
    goto L_0e97;
L_0d2e:;
    goto L_091b;
L_0d31:;
    acc = (uint16_t)(row_idx);
    if ((acc) != (range_lo)) { goto L_0d3c; }
    goto L_0a26;
L_0d3c:;
    if ((row_idx) == (0x0U)) { goto L_0d45; }
    goto L_0e31;
L_0d45:;
    acc = (uint16_t)((acc) - (acc));
L_0d48:;
    acc = trig_hw_process_2(0x7U, acc, 0U);
    if ((acc) != (0xFFFFU)) { goto L_0d5d; }
    goto L_091b;
L_0d5d:;
    goto L_0a26;
L_0d60:;
    if ((tag_val) != (0x0U)) { goto L_0daa; }
    acc = (uint16_t)(src_idx);
    if ((acc) == (range_lo)) { goto L_0d8f; }
    if ((src_idx) == (0x0U)) { goto L_0d77; }
    goto L_0e4c;
L_0d77:;
    acc = trig_hw_process_2(0x7U, 0U, src_reg);
    if ((acc) != (0xFFFFU)) { goto L_0d8f; }
    goto L_091b;
L_0d8f:;
    acc = (uint16_t)(dst_idx);
    if ((acc) != (range_hi)) { goto L_0d9a; }
    goto L_0e97;
L_0d9a:;
    if ((dst_idx) == (0x0U)) { goto L_0da3; }
    goto L_0e67;
L_0da3:;
    acc = (uint16_t)(0x1U);
    goto L_0d19;
L_0daa:;
    acc = (uint16_t)(row_idx);
    if ((acc) == (range_lo)) { goto L_0dd3; }
    if ((row_idx) == (0x0U)) { goto L_0dbb; }
    goto L_0e6d;
L_0dbb:;
    acc = trig_hw_process_2(0x7U, 0U, src_reg);
    if ((acc) != (0xFFFFU)) { goto L_0dd3; }
    goto L_091b;
L_0dd3:;
    acc = (uint16_t)(col_idx);
    if ((acc) != (range_hi)) { goto L_0dde; }
    goto L_0a26;
L_0dde:;
    if ((col_idx) == (0x0U)) { goto L_0de7; }
    goto L_0e88;
L_0de7:;
    acc = (uint16_t)(0x1U);
    goto L_0d48;
L_0dee:;
    if ((src_type) == (0x1U)) { goto L_0df7; }
    goto L_0e99;
L_0df7:;
    acc = param_math_dep_get(src_reg, 0x1U, frame_bp - 0x2a, 0x1130U);
    acc = (uint16_t)(mask_bits);
    if ((uint16_t)(acc) <= (uint16_t)(0x4U)) { goto L_0e14; }
    goto L_0e99;
L_0e14:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0e8e;
    case 1U: goto L_0e8e;
    case 2U: goto L_0a26;
    case 3U: goto L_0e97;
    case 4U: goto L_0a26;
    default: break;
    }
L_0e27:;
    acc = (uint16_t)((acc) - (acc));
L_0e2a:;
    acc = (uint16_t)(0x6U);
    goto L_0d1d;
L_0e31:;
    acc = (uint16_t)((acc) - (acc));
L_0e34:;
    acc = trig_hw_process_2(0x6U, acc, 0U);
    if ((acc) == (0xFFFFU)) { goto L_0e49; }
    goto L_0a26;
L_0e49:;
    goto L_091b;
L_0e4c:;
    acc = trig_hw_process_2(0x6U, 0U, src_reg);
    if ((acc) == (0xFFFFU)) { goto L_0e64; }
    goto L_0d8f;
L_0e64:;
    goto L_091b;
L_0e67:;
    acc = (uint16_t)(0x1U);
    goto L_0e2a;
L_0e6d:;
    acc = trig_hw_process_2(0x6U, 0U, src_reg);
    if ((acc) == (0xFFFFU)) { goto L_0e85; }
    goto L_0dd3;
L_0e85:;
    goto L_091b;
L_0e88:;
    acc = (uint16_t)(0x1U);
    goto L_0e34;
L_0e8e:;
    if ((chan_idx) != (0x1U)) { goto L_0e97; }
    goto L_0a26;
L_0e97:;
    acc = (uint16_t)((acc) - (acc));
L_0e99:;
    return acc;
}

/* ============================================================================
 * C52B:0E9F (phys 0xC614F..0xC6295, size=327B)
 * Trigger hardware programming: process
 * ============================================================================ */
uint16_t trig_hw_process_2(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx)
{
    uint16_t limit_val = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, src_reg = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)limit_val; (void)tmp_val;
    src_reg = (uint16_t)(chan_idx);
    acc = call_bank1_api(0xAAE8U, 0x026EU, 0x3U, 0U, 0U, 0U); /* param_db_batch_op */
    status = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_0ec3; }
    acc = (uint16_t)(0xFFFFU);
    goto L_0fe0;
L_0ec3:;
    if ((trig_id) != (0x7U)) { goto L_0ed0; }
    limit_val = (uint16_t)(0x0U);
    goto L_0ed5;
L_0ed0:;
    limit_val = (uint16_t)(0x1U);
L_0ed5:;
    acc = param_trig_source_set(status, 0x1U, frame_bp + 0xa, 0x1130U);
    acc = param_trig_source_set(status, 0xCU, frame_bp - 0xa, 0x1130U);
    acc = param_trig_source_get(src_reg, 0xAU, frame_bp - 4, 0x1130U);
    acc = param_trig_source_set(status, 0xAU, frame_bp - 4, 0x1130U);
    tmp_val = (uint16_t)(0x0U);
    if ((src_type) != (0x0U)) { goto L_0f6e; }
    acc = param_trig_source_get(src_reg, 0x6U, frame_bp - 4, 0x1130U);
    acc = param_trig_source_get(src_reg, 0x7U, frame_bp - 6, 0x1130U);
    acc = param_trig_source_set(src_reg, 0x6U, frame_bp - 2, 0x1130U);
    acc = (uint16_t)(0x7U);
    goto L_0fac;
L_0f6e:;
    acc = param_trig_source_get(src_reg, 0x8U, frame_bp - 4, 0x1130U);
    acc = param_trig_source_get(src_reg, 0x9U, frame_bp - 6, 0x1130U);
    acc = param_trig_source_set(src_reg, 0x8U, frame_bp - 2, 0x1130U);
    acc = (uint16_t)(0x9U);
L_0fac:;
    acc = param_trig_source_set(src_reg, acc, 0U, 0U);
    acc = param_trig_source_set(status, 0x6U, frame_bp - 4, 0x1130U);
    acc = param_trig_source_set(status, 0x7U, frame_bp - 6, 0x1130U);
    acc = (uint16_t)((acc) - (acc));
L_0fe0:;
    return acc;
}

/* ============================================================================
 * C52B:0FE6 (phys 0xC6296..0xC65E8, size=851B)
 * Trigger hardware programming: dispatch (jump-table dispatch)
 * ============================================================================ */
uint16_t trig_hw_dispatch_2(uint16_t trig_id)
{
    uint16_t attr_val = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t entry_id = 0U;
    uint16_t err_code = 0U;
    uint16_t flags = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC52BU;
    (void)step_cnt;
    acc = param_trace_desc_get(trig_id, 0x1U, frame_bp - 0x18, 0x1130U);
    if ((mode_val) != (0x1U)) { goto L_100b; }
    goto L_1333;
L_100b:;
    acc = param_trace_desc_get(trig_id, 0x3U, frame_bp - 0x10, 0x1130U);
    if ((flags) == (0x0U)) { goto L_1028; }
    goto L_1333;
L_1028:;
    step_cnt = (uint16_t)(0x1U);
    acc = (uint16_t)(trig_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC52BU, (uint16_t)(0x165e))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xC52BU, (uint16_t)(0x165a))));
    data_reg = (uint16_t)(mem_rd16(0xC52BU, (uint16_t)(0x165c)));
    entry_id = (uint16_t)(acc);
    err_code = (uint16_t)(data_reg);
    acc = param_trace_desc_get(trig_id, 0x2U, frame_bp - 2, 0x1130U);
    acc = param_trig_source_get(status, 0x1U, frame_bp - 0x16, 0x1130U);
    acc = (uint16_t)(chan_idx);
    if ((uint16_t)(acc) <= (uint16_t)(0x9U)) { goto L_1078; }
    goto L_1333;
L_1078:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_1095;
    case 1U: goto L_1333;
    case 2U: goto L_10ed;
    case 3U: goto L_10ed;
    case 4U: goto L_1333;
    case 5U: goto L_1333;
    case 6U: goto L_1333;
    case 7U: goto L_1333;
    case 8U: goto L_1333;
    case 9U: goto L_11f4;
    default: break;
    }
L_1095:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x20)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x20) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x2U));
    acc = param_trig_source_get(status, 0x7U, frame_bp - 0x12, 0x1130U);
    if ((rec_off) == (0x1U)) { goto L_10b9; }
    goto L_1333;
L_10b9:;
    acc = param_trig_source_get(status, 0x6U, frame_bp - 4, 0x1130U);
    acc = param_math_dep_get(slot_idx, 0x1U, frame_bp - 0x1a, 0x1130U);
    if ((range_lo) == (0x0U)) { goto L_10ea; }
    goto L_1333;
L_10ea:;
    goto L_12f2;
L_10ed:;
    if ((chan_idx) != (0x2U)) { goto L_10fc; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x20)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x20) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x1U));
    goto L_1103;
L_10fc:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x20)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x20) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
L_1103:;
    acc = param_trig_source_get(status, 0x7U, frame_bp - 0x12, 0x1130U);
    acc = param_trig_source_get(status, 0x9U, frame_bp - 0x14, 0x1130U);
    if ((rec_off) == (0x1U)) { goto L_1134; }
    goto L_1333;
L_1134:;
    if ((rec_seg) == (0x1U)) { goto L_113d; }
    goto L_1333;
L_113d:;
    acc = param_trig_source_get(status, 0x6U, frame_bp - 4, 0x1130U);
    acc = param_trig_source_get(status, 0x8U, frame_bp - 6, 0x1130U);
    acc = param_math_dep_get(slot_idx, 0x1U, frame_bp - 0x1a, 0x1130U);
    acc = param_math_dep_get(cur_val, 0x1U, frame_bp - 0x1c, 0x1130U);
    if ((range_lo) == (0x0U)) { goto L_1196; }
    goto L_1333;
L_1196:;
    if ((range_hi) == (0x0U)) { goto L_119f; }
    goto L_1333;
L_119f:;
    acc = param_math_dep_get(slot_idx, 0x2U, frame_bp - 8, 0x1130U);
    acc = (uint16_t)(entry_id);
    acc = (uint16_t)((acc) + (0x2U));
    acc = trace_base_dispatch(tmp_val, 0x6U, acc, err_code);
    acc = param_math_dep_get(cur_val, 0x2U, frame_bp - 0xa, 0x1130U);
    acc = (uint16_t)(entry_id);
    acc = (uint16_t)((acc) + (0x6U));
    goto L_1317;
L_11f4:;
    acc = param_trig_source_get(status, 0x2U, frame_bp - 0xe, 0x1130U);
    if ((attr_val) != (0xCU)) { goto L_1265; }
    acc = param_trig_source_get(status, 0x7U, frame_bp - 0x12, 0x1130U);
    if ((rec_off) == (0x1U)) { goto L_122b; }
    goto L_1333;
L_122b:;
    acc = param_trig_source_get(status, 0x6U, frame_bp - 4, 0x1130U);
    acc = param_math_dep_get(slot_idx, 0x1U, frame_bp - 0x1a, 0x1130U);
    if ((range_lo) == (0x0U)) { goto L_125c; }
    goto L_1333;
L_125c:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x20)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x20) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x4U));
    goto L_12c0;
L_1265:;
    if ((attr_val) == (0xDU)) { goto L_126e; }
    goto L_1333;
L_126e:;
    acc = param_trig_source_get(status, 0x7U, frame_bp - 0x12, 0x1130U);
    if ((rec_off) == (0x1U)) { goto L_128b; }
    goto L_1333;
L_128b:;
    acc = param_trig_source_get(status, 0x6U, frame_bp - 4, 0x1130U);
    acc = param_math_dep_get(slot_idx, 0x1U, frame_bp - 0x1a, 0x1130U);
    if ((range_lo) != (0x0U)) { goto L_1333; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x20)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x20) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x3U));
L_12c0:;
    acc = (uint16_t)(entry_id);
    acc = (uint16_t)((acc) + (0xAU));
    acc = param_trig_source_get(status, 0x4U, acc, err_code);
    acc = (uint16_t)(entry_id);
    acc = (uint16_t)((acc) + (0x6U));
    acc = trig_src_process(status, 0x3U, acc, err_code);
L_12f2:;
    acc = param_math_dep_get(slot_idx, 0x2U, frame_bp - 8, 0x1130U);
    acc = (uint16_t)(entry_id);
    acc = (uint16_t)((acc) + (0x2U));
L_1317:;
    acc = trace_base_dispatch(0U, 0U, 0U, 0U);
    acc = param_trace_desc_set(trig_id, 0x2DU, frame_bp - 0xc, 0x1130U);
L_1333:;
    return acc;
}

/* ============================================================================
 * C52B:1339 (phys 0xC65E9..0xC66DD, size=245B)
 * Trigger hardware programming: coord
 * ============================================================================ */
uint16_t trig_hw_coord_4(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)cur_val; (void)limit_val; (void)step_cnt;
    acc = call_bank1_api(0xAAE8U, 0x026EU, 0x3U, 0U, 0U, 0U); /* param_db_batch_op */
    status = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_135a; }
    acc = (uint16_t)(0xFFFFU);
    goto L_1428;
L_135a:;
    if ((trig_id) != (0x1U)) { goto L_1367; }
    cur_val = (uint16_t)(0x8U);
    goto L_136c;
L_1367:;
    cur_val = (uint16_t)(0x7U);
L_136c:;
    acc = param_trig_source_set(status, 0x1U, frame_bp - 6, 0x1130U);
    step_cnt = (uint16_t)(0x0U);
    acc = param_trig_source_set(status, 0xCU, frame_bp - 0xc, 0x1130U);
    acc = param_trig_source_set(status, 0xAU, frame_bp + 0xc, 0x1130U);
    acc = param_trace_desc_get(src_type, chan_idx, frame_bp - 4, 0x1130U);
    acc = param_trace_desc_get(src_type, level_val, frame_bp - 8, 0x1130U);
    acc = param_trace_desc_set(src_type, chan_idx, frame_bp - 2, 0x1130U);
    limit_val = (uint16_t)(0x0U);
    acc = param_trace_desc_set(src_type, level_val, frame_bp - 0xa, 0x1130U);
    acc = param_trig_source_set(status, 0x6U, frame_bp - 4, 0x1130U);
    acc = param_trig_source_set(status, 0x7U, frame_bp - 8, 0x1130U);
    acc = (uint16_t)((acc) - (acc));
L_1428:;
    return acc;
}

/* ============================================================================
 * C52B:142E (phys 0xC66DE..0xC66F1, size=20B)
 * Trigger hardware programming: get_state
 * ============================================================================ */
uint16_t trig_hw_get_state(uint16_t trig_id)
{
    uint16_t acc = 0U;
    acc = wfm_attr_coord(trig_id);
    return acc;
}

/* ============================================================================
 * C52B:1442 (phys 0xC66F2..0xC6794, size=163B)
 * Trigger hardware programming: process
 * ============================================================================ */
uint16_t trig_hw_process_3(uint16_t trig_id)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, src_reg = 0U, frame_bp = 0U;
    src_reg = (uint16_t)(trig_id);
    if ((int16_t)(src_reg) < (int16_t)(0x8U)) { goto L_1458; }
L_1452:;
    acc = (uint16_t)(0x1U);
    goto L_14df;
L_1458:;
    acc = param_trace_desc_get(src_reg, 0xFU, frame_bp - 0xa, 0x1130U);
    if ((limit_val) == (0x0U)) { goto L_1474; }
L_1470:;
    acc = (uint16_t)((acc) - (acc));
    goto L_14df;
L_1474:;
    acc = param_trace_desc_get(src_reg, 0x1U, frame_bp - 6, 0x1130U);
    if ((cur_val) == (0x1U)) { goto L_1470; }
    acc = param_wfm_attr_get(src_reg, 0x8U, frame_bp - 8, 0x1130U);
    if ((tmp_val) == (0x1U)) { goto L_1452; }
    if ((tmp_val) != (0x3U)) { goto L_1470; }
    acc = param_trace_desc_get(src_reg, 0x3U, frame_bp - 4, 0x1130U);
    if ((slot_idx) != (0x0U)) { goto L_1470; }
    acc = param_trace_desc_get(src_reg, 0x2U, frame_bp - 2, 0x1130U);
    acc = trig_hw_process_4(status);
L_14df:;
    return acc;
}

/* ============================================================================
 * C52B:14E5 (phys 0xC6795..0xC683F, size=171B)
 * Trigger hardware programming: process
 * ============================================================================ */
uint16_t trig_hw_process_4(uint16_t trig_id)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    acc = param_trig_source_get(trig_id, 0x1U, frame_bp - 2, 0x1130U);
    if ((status) != (0x9U)) { goto L_1550; }
    acc = param_trig_source_get(trig_id, 0x2U, frame_bp - 4, 0x1130U);
    acc = param_trig_source_get(trig_id, 0x7U, frame_bp - 6, 0x1130U);
    acc = param_trig_source_get(trig_id, 0x6U, frame_bp - 8, 0x1130U);
    acc = (uint16_t)(slot_idx);
    if ((acc) == (0xCU)) { goto L_1579; }
    if ((acc) == (0xDU)) { goto L_1579; }
L_1550:;
    acc = (uint16_t)((acc) - (acc));
    goto L_158a;
L_1554:;
    if ((cur_val) != (0x1U)) { goto L_1550; }
    acc = param_math_dep_get(tmp_val, 0x1U, frame_bp - 0xa, 0x1130U);
    if ((limit_val) != (0x0U)) { goto L_1550; }
    acc = (uint16_t)(0x1U);
    goto L_158a;
L_1579:;
    if ((cur_val) != (0x0U)) { goto L_1554; }
    acc = trig_hw_process_4(tmp_val);
L_158a:;
    return acc;
}

/* ============================================================================
 * C52B:1590 (phys 0xC6840..0xC68FC, size=189B)
 * Trigger hardware programming: coord
 * ============================================================================ */
uint16_t trig_hw_coord_5(uint16_t trig_id, uint16_t src_type)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, src_reg = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)status; (void)tmp_val;
    if ((src_type) != (0x1U)) { goto L_15a6; }
    status = (uint16_t)(0x2U);
    goto L_1633;
L_15a6:;
    status = (uint16_t)(0x0U);
    acc = param_timebase_get(trig_id, 0xCU, frame_bp - 6, 0x1130U);
    if ((cur_val) == (0x0U)) { goto L_15cc; }
L_15c5:;
    status = (uint16_t)(0x1U);
    goto L_1633;
L_15cc:;
    tmp_val = (uint16_t)(0x0U);
L_15d1:;
    acc = math_dep_find_stream(0x7U, frame_bp + 0xa, 0x1130U, frame_bp - 8, 0x1130U);
    src_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_1633; }
    acc = param_math_dep_get(src_reg, 0x1U, frame_bp - 0xc, 0x1130U);
    if ((step_cnt) != (0x1U)) { goto L_15d1; }
    acc = param_math_dep_get(src_reg, 0x2U, frame_bp - 0xa, 0x1130U);
    acc = param_wfm_store_get(limit_val, 0x15U, frame_bp - 4, 0x1130U);
    if ((slot_idx) != (0x1U)) { goto L_15d1; }
    goto L_15c5;
L_1633:;
    acc = param_wfm_attr_set(trig_id, 0x13U, frame_bp - 2, 0x1130U);
    return acc;
}

/* ============================================================================
 * C691:0000 (phys 0xC6910..0xC6A2D, size=286B)
 * Trigger timebase coupling: dispatch (jump-table dispatch)
 * ============================================================================ */
uint16_t trig_tb_dispatch(uint16_t trig_id, uint16_t src_type)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC691U, ext_seg = 0xC691U;
    (void)cur_val; (void)limit_val; (void)tmp_val; (void)base_reg; (void)ext_seg;
    src_reg = (uint16_t)(trig_id);
    mem_wr16(0x2820U, 0x0012U, (uint16_t)(0xFFFFU));
    acc = param_trace_desc_get(src_reg, 0x2U, frame_bp - 2, 0x1130U);
    acc = param_trace_desc_get(src_reg, 0x3U, frame_bp - 4, 0x1130U);
    acc = trig_tb_dispatch_4(status, slot_idx);
    base_reg = (uint16_t)(0x0012U);
    ext_seg = 0x2820U;
    dst_reg = (uint16_t)(0x000AU);
    data_seg = 0x2820U;
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x2820U, 0x0012U)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) & 0xFFU));
    limit_val = (uint16_t)(acc);
    cur_val = (uint16_t)(0x0U);
    acc = param_db_dispatch(0x15U, 0x2U, frame_bp - 0xa, 0x1130U, frame_bp - 6, 0x1130U);
    tmp_val = (uint16_t)(acc);
    acc = param_trace_desc_set(src_reg, 0x1BU, frame_bp - 8, 0x1130U);
    if ((src_type) == (0x1U)) { goto L_0096; }
    goto L_0118;
L_0096:;
    mem_wr16(0x2820U, 0x0012U, (uint16_t)(0xFFFFU));
    acc = param_trace_desc_get(src_reg, 0x14U, frame_bp - 2, 0x1130U);
    acc = param_trace_desc_get(src_reg, 0x15U, frame_bp - 4, 0x1130U);
    acc = trig_tb_dispatch_4(status, slot_idx);
    base_reg = (uint16_t)(0x0012U);
    ext_seg = 0x2820U;
    dst_reg = (uint16_t)(0x000AU);
    data_seg = 0x2820U;
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x2820U, 0x0012U)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) & 0xFFU));
    limit_val = (uint16_t)(acc);
    cur_val = (uint16_t)(0x0U);
    acc = param_db_dispatch(0x15U, 0x2U, frame_bp - 0xa, 0x1130U, frame_bp - 6, 0x1130U);
    tmp_val = (uint16_t)(acc);
    acc = param_trace_desc_set(src_reg, 0x1DU, frame_bp - 8, 0x1130U);
L_0118:;
    return acc;
}

/* ============================================================================
 * C691:011E (phys 0xC6A2E..0xC6BA9, size=380B)
 * Trigger timebase coupling: coord
 * ============================================================================ */
uint16_t trig_tb_coord(uint16_t trig_id, uint16_t src_type)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC691U, ext_seg = 0xC691U;
    (void)step_cnt; (void)ext_seg;
    src_reg = (uint16_t)(trig_id);
    acc = param_math_expr_get(0U, 0x7U, frame_bp - 8, 0x1130U);
    acc = param_wfm_attr_get(src_reg, 0x8U, frame_bp - 0xa, 0x1130U);
    if ((tmp_val) != (0x1U)) { goto L_0163; }
    if ((limit_val) == (0x1U)) { goto L_0163; }
    slot_idx = (uint16_t)(0x200U);
    goto L_0242;
L_0163:;
    mem_wr16(0x2820U, 0x0000U, (uint16_t)(0xFFFFU));
    acc = param_trace_desc_get(src_reg, 0x2U, frame_bp - 2, 0x1130U);
    acc = param_trace_desc_get(src_reg, 0x3U, frame_bp - 6, 0x1130U);
    acc = trig_tb_dispatch_5(status, cur_val);
    acc = (uint16_t)(mem_rd16(0x2820U, 0x0000U));
    step_cnt = (uint16_t)(acc);
    base_reg = (uint16_t)(0x0002U);
    data_seg = 0x2820U;
    base_reg = (uint16_t)((base_reg) + (acc));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(base_reg))) & 0xFFU));
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(mem_rd16(0xC691U, (uint16_t)(dst_reg + 0x119a)));
    slot_idx = (uint16_t)(acc);
    if ((src_type) != (0x1U)) { goto L_0242; }
    if ((slot_idx) == (0x200U)) { goto L_0242; }
    mem_wr16(0x2820U, 0x0000U, (uint16_t)(0xFFFFU));
    acc = param_trace_desc_get(src_reg, 0x14U, frame_bp - 2, 0x1130U);
    acc = param_trace_desc_get(src_reg, 0x15U, frame_bp - 6, 0x1130U);
    acc = trig_tb_dispatch_5(status, cur_val);
    acc = trig_tb_eval(0x400U);
    data_reg = (uint16_t)(acc);
    base_reg = (uint16_t)(0x0000U);
    ext_seg = 0x2820U;
    dst_reg = (uint16_t)(0x0002U);
    data_seg = 0x2820U;
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x2820U, 0x0000U)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) & 0xFFU));
    dst_reg = (uint16_t)(acc);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (data_reg));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0xC691U, (uint16_t)(dst_reg + 0x11a6))) & 0xFFU));
    slot_idx = (uint16_t)(acc);
    dst_reg = (uint16_t)(slot_idx);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(mem_rd16(0xC691U, (uint16_t)(dst_reg + 0x119a)));
    slot_idx = (uint16_t)(acc);
L_0242:;
    acc = param_trace_desc_set(src_reg, 0x27U, frame_bp - 4, 0x1130U);
    if ((slot_idx) != (0x1000U)) { goto L_0279; }
    slot_idx = (uint16_t)(0x1400U);
    tmp_val = (uint16_t)(0x1U);
    acc = param_channel_cfg_set(src_reg, 0x2DU, frame_bp - 8, 0x1130U);
    goto L_0282;
L_0279:;
    if ((src_type) != (0x1U)) { goto L_0282; }
    slot_idx = (uint16_t)(((uint16_t)(slot_idx) << ((0x1U) & 15U)));
L_0282:;
    acc = param_channel_cfg_set(src_reg, 0x4U, frame_bp - 4, 0x1130U);
    return acc;
}

/* ============================================================================
 * C691:029A (phys 0xC6BAA..0xC6DF0, size=583B)
 * Trigger timebase coupling: coord
 * ============================================================================ */
uint16_t trig_tb_coord_2(uint16_t trig_id, uint16_t src_type)
{
    uint16_t attr_val = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t mode_val = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, src_reg = 0U, frame_bp = 0U;
    (void)flags; (void)rec_off;
    src_reg = (uint16_t)(trig_id);
    flags = (uint16_t)(0x1U);
    rec_off = (uint16_t)(0x0U);
    mem_wr16(0x281FU, 0x0000U, (uint16_t)(0x1U));
    mem_wr16(0x2820U, 0x0016U, (uint16_t)(0x1U));
    mem_wr16(0x2820U, 0x0014U, (uint16_t)(0x0U));
    acc = param_trace_desc_get(src_reg, 0x2U, frame_bp - 4, 0x1130U);
    acc = param_trace_desc_get(src_reg, 0x3U, frame_bp - 6, 0x1130U);
    acc = trig_tb_dispatch_6(slot_idx, cur_val);
    if ((src_type) == (0x1U)) { goto L_034a; }
    acc = param_wfm_attr_set(src_reg, 0xFU, mem_rd16(0xC691U, (uint16_t)(0x117e)), mem_rd16(0xC691U, (uint16_t)(0x1180)));
    acc = param_wfm_attr_set(src_reg, 0x8U, mem_rd16(0xC691U, (uint16_t)(0x117e)), mem_rd16(0xC691U, (uint16_t)(0x1180)));
    acc = param_trace_desc_set(src_reg, 0x26U, mem_rd16(0xC691U, (uint16_t)(0x117a)), mem_rd16(0xC691U, (uint16_t)(0x117c)));
    goto L_04d9;
L_034a:;
    status = (uint16_t)(0x0U);
L_034f:;
    if ((int16_t)(status) >= (int16_t)(0x8U)) { goto L_0394; }
    acc = param_wfm_attr_get(status, 0x1U, frame_bp - 0x16, 0x1130U);
    acc = param_cursor_cfg_get(status, 0x19U, frame_bp - 0x18, 0x1130U);
    if ((chan_idx) != (0x0U)) { goto L_038f; }
    if ((mode_val) != (0x3U)) { goto L_038f; }
    acc = (uint16_t)(0xFFFEU);
    goto L_04db;
L_038f:;
    status = (uint16_t)((status) + 1U);
    goto L_034f;
L_0394:;
    acc = (uint16_t)(mem_rd16(0x2820U, 0x0014U));
    tmp_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x2820U, 0x0016U));
    attr_val = (uint16_t)(acc);
    mem_wr16(0x2820U, 0x0016U, (uint16_t)(0x1U));
    mem_wr16(0x2820U, 0x0014U, (uint16_t)(0x0U));
    acc = param_trace_desc_get(src_reg, 0x14U, frame_bp - 4, 0x1130U);
    acc = param_trace_desc_get(src_reg, 0x15U, frame_bp - 6, 0x1130U);
    acc = trig_tb_dispatch_6(slot_idx, cur_val);
    acc = param_wfm_attr_set(src_reg, 0xFU, frame_bp - 8, 0x1130U);
    acc = param_wfm_attr_set(src_reg, 0x10U, mem_rd16(0xC691U, (uint16_t)(0x117e)), mem_rd16(0xC691U, (uint16_t)(0x1180)));
    if ((tmp_val) != (0x2U)) { goto L_0422; }
    acc = (uint16_t)(mem_rd16(0x2820U, 0x0014U));
    if ((acc) == (0x2U)) { goto L_042b; }
L_0422:;
    mem_wr16(0x2820U, 0x0014U, (uint16_t)(0x3U));
L_042b:;
    acc = param_wfm_attr_set(src_reg, 0x8U, mem_rd16(0xC691U, (uint16_t)(0x117e)), mem_rd16(0xC691U, (uint16_t)(0x1180)));
    if ((mem_rd16(0x2820U, 0x0016U)) == (0x0U)) { goto L_0452; }
    if ((attr_val) != (0x0U)) { goto L_0458; }
L_0452:;
    acc = (uint16_t)(frame_bp - 0x12);
    goto L_045c;
L_0458:;
    acc = (uint16_t)(frame_bp - 0x10);
L_045c:;
    acc = param_trace_desc_set(src_reg, 0x26U, acc, 0U);
    rec_seg = (uint16_t)(0x0U);
    status = (uint16_t)(0x0U);
L_0474:;
    if ((int16_t)(status) >= (int16_t)(0x8U)) { goto L_04d9; }
    if ((src_reg) == (status)) { goto L_04d4; }
    step_cnt = (uint16_t)(0x0U);
    acc = param_trace_desc_get(status, 0x1U, frame_bp - 0xc, 0x1130U);
    if ((step_cnt) != (0x1U)) { goto L_04d4; }
    acc = (uint16_t)(mem_rd16(0x2820U, 0x0014U));
    if ((acc) != (0x3U)) { goto L_04af; }
L_04aa:;
    acc = (uint16_t)(0xFFFFU);
    goto L_04db;
L_04af:;
    acc = param_wfm_attr_get(status, 0x8U, frame_bp - 0xa, 0x1130U);
    if ((limit_val) == (0x3U)) { goto L_04aa; }
    if ((rec_seg) == (0x1U)) { goto L_04aa; }
    rec_seg = (uint16_t)(0x1U);
L_04d4:;
    status = (uint16_t)((status) + 1U);
    goto L_0474;
L_04d9:;
    acc = (uint16_t)((acc) - (acc));
L_04db:;
    return acc;
}

/* ============================================================================
 * C691:04E1 (phys 0xC6DF1..0xC6E9C, size=172B)
 * Trigger timebase coupling: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t trig_tb_fpu_calc(uint16_t trig_id, uint16_t src_type)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_acc; (void)fp_tmp;
    src_reg = (uint16_t)(trig_id);
    acc = param_trace_desc_get(src_reg, 0x20U, frame_bp - 6, 0x1130U);
    if ((cur_val) == (0x0U)) { goto L_0507; }
    goto L_0587;
L_0507:;
    acc = param_trace_desc_get(src_reg, 0x2U, frame_bp - 2, 0x1130U);
    acc = param_trace_desc_get(src_reg, 0x3U, frame_bp - 4, 0x1130U);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xC691U, (uint16_t)(0x1182)));
    acc = rom_fpu_check_exception(0U);
    acc = trig_tb_dispatch_3(slot_idx, status, 0U, 0U, 0U, 0U);
    if ((src_type) != (0x1U)) { goto L_0587; }
    acc = param_trace_desc_get(src_reg, 0x14U, frame_bp - 2, 0x1130U);
    acc = param_trace_desc_get(src_reg, 0x15U, frame_bp - 4, 0x1130U);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xC691U, (uint16_t)(0x1182)));
    acc = rom_fpu_check_exception(0U);
    acc = trig_tb_dispatch_3(slot_idx, status, 0U, 0U, 0U, 0U);
L_0587:;
    return acc;
}

/* ============================================================================
 * C691:058D (phys 0xC6E9D..0xC6F2E, size=146B)
 * Trigger timebase coupling: process
 * ============================================================================ */
uint16_t trig_tb_process(uint16_t trig_id, uint16_t src_type)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    src_reg = (uint16_t)(trig_id);
    acc = param_trace_desc_get(src_reg, 0x2U, frame_bp - 2, 0x1130U);
    acc = param_trace_desc_get(src_reg, 0x3U, frame_bp - 4, 0x1130U);
    acc = trig_tb_dispatch_2(slot_idx, status, 0x1U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_05d6; }
L_05d2:;
    acc = (uint16_t)((acc) - (acc));
    goto L_0619;
L_05d6:;
    if ((src_type) != (0x1U)) { goto L_0616; }
    acc = param_trace_desc_get(src_reg, 0x14U, frame_bp - 2, 0x1130U);
    acc = param_trace_desc_get(src_reg, 0x15U, frame_bp - 4, 0x1130U);
    acc = trig_tb_dispatch_2(slot_idx, status, 0x1U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_05d2; }
L_0616:;
    acc = (uint16_t)(0x1U);
L_0619:;
    return acc;
}

/* ============================================================================
 * C691:061F (phys 0xC6F2F..0xC70C2, size=404B)
 * Trigger timebase coupling: dispatch (jump-table dispatch)
 * ============================================================================ */
uint16_t trig_tb_dispatch_2(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx)
{
    uint16_t attr_val = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, dst_reg = 0U, frame_bp = 0U;
    if ((trig_id) != (0x1U)) { goto L_0650; }
    acc = param_math_dep_get(src_type, 0x1U, frame_bp - 0x10, 0x1130U);
    if ((flags) == (0x0U)) { goto L_064a; }
    goto L_07aa;
L_064a:;
    acc = (uint16_t)(0x1U);
    goto L_07ad;
L_0650:;
    acc = param_trig_source_get(src_type, 0x6U, frame_bp - 4, 0x1130U);
    acc = param_trig_source_get(src_type, 0x7U, frame_bp - 0xc, 0x1130U);
    acc = param_trig_source_get(src_type, 0x9U, frame_bp - 0xe, 0x1130U);
    if ((attr_val) == (0x2U)) { goto L_06a6; }
    acc = param_trig_source_get(src_type, 0x8U, frame_bp - 6, 0x1130U);
L_06a6:;
    acc = param_trig_source_get(src_type, 0x1U, frame_bp - 0xa, 0x1130U);
    acc = (uint16_t)(limit_val);
    if ((uint16_t)(acc) <= (uint16_t)(0x9U)) { goto L_06c5; }
    goto L_07ad;
L_06c5:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_06e2;
    case 1U: goto L_06e2;
    case 2U: goto L_06f6;
    case 3U: goto L_06f6;
    case 4U: goto L_06f6;
    case 5U: goto L_06f6;
    case 6U: goto L_06e2;
    case 7U: goto L_06e2;
    case 8U: goto L_06e2;
    case 9U: goto L_0731;
    default: break;
    }
L_06e2:;
L_06eb:;
    acc = trig_tb_dispatch_2(0U, 0U, 0U);
    goto L_07ad;
L_06f6:;
    if ((chan_idx) != (0x0U)) { goto L_0701; }
    dst_reg = (uint16_t)(0x1U);
    goto L_0703;
L_0701:;
    dst_reg = (uint16_t)((dst_reg) - (dst_reg));
L_0703:;
    acc = trig_tb_dispatch_2(step_cnt, slot_idx, chan_idx);
    if ((acc) != (dst_reg)) { goto L_0726; }
    if ((chan_idx) != (0x0U)) { goto L_0721; }
    goto L_064a;
L_0721:;
    acc = (uint16_t)((acc) - (acc));
    goto L_07ad;
L_0726:;
    goto L_06eb;
L_0731:;
    acc = param_trig_source_get(src_type, 0x2U, frame_bp - 2, 0x1130U);
    if ((status) == (0xCU)) { goto L_075d; }
    if ((status) == (0x1U)) { goto L_075d; }
    if ((status) == (0xDU)) { goto L_075d; }
    if ((status) != (0x3U)) { goto L_0762; }
L_075d:;
    chan_idx = (uint16_t)(0x0U);
L_0762:;
    if ((chan_idx) != (0x0U)) { goto L_076d; }
    dst_reg = (uint16_t)(0x1U);
    goto L_076f;
L_076d:;
    dst_reg = (uint16_t)((dst_reg) - (dst_reg));
L_076f:;
    acc = trig_tb_dispatch_2(step_cnt, slot_idx, chan_idx);
    if ((acc) != (dst_reg)) { goto L_078d; }
    if ((chan_idx) != (0x0U)) { goto L_0721; }
    goto L_064a;
L_078d:;
    acc = param_ro_info_get(status, 0x3U, frame_bp - 8, 0x1130U);
    if ((tmp_val) != (0x2U)) { goto L_07aa; }
    goto L_0726;
L_07aa:;
    acc = (uint16_t)(chan_idx);
L_07ad:;
    return acc;
}

/* ============================================================================
 * C691:07B3 (phys 0xC70C3..0xC7272, size=432B)
 * Trigger timebase coupling: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t trig_tb_dispatch_3(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope, uint16_t mode)
{
    uint16_t attr_val = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t rec_off = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)level_val; (void)slope; (void)mode; (void)fp_tmp;
    src_reg = (uint16_t)(src_type);
    if ((trig_id) != (0x1U)) { goto L_0818; }
    acc = param_math_dep_get(src_reg, 0x1U, frame_bp - 0x14, 0x1130U);
    if ((rec_off) == (0x0U)) { goto L_07e5; }
    if ((rec_off) == (0x1U)) { goto L_07e5; }
    goto L_095d;
L_07e5:;
    acc = param_math_dep_get(src_reg, 0x4U, frame_bp - 0xc, 0x1130U);
    fp_acc = (double)(int16_t)(chan_idx);
    fp_acc = ((double)(int16_t)(chan_idx) + (double)(int16_t)(limit_val));
    limit_val = (uint16_t)(int16_t)(fp_acc);
    acc = param_math_dep_set(src_reg, 0x4U, frame_bp - 0xc, 0x1130U);
    goto L_095d;
L_0818:;
    if ((trig_id) == (0x0U)) { goto L_0821; }
    goto L_095d;
L_0821:;
    acc = param_trig_source_get(src_reg, 0x6U, frame_bp - 4, 0x1130U);
    acc = param_trig_source_get(src_reg, 0x7U, frame_bp - 0x10, 0x1130U);
    acc = param_trig_source_get(src_reg, 0x9U, frame_bp - 0x12, 0x1130U);
    if ((flags) == (0x2U)) { goto L_086f; }
    acc = param_trig_source_get(src_reg, 0x8U, frame_bp - 6, 0x1130U);
L_086f:;
    acc = param_trig_source_get(src_reg, 0x1U, frame_bp - 0xe, 0x1130U);
    acc = (uint16_t)(step_cnt);
    if ((uint16_t)(acc) <= (uint16_t)(0x9U)) { goto L_088c; }
    goto L_095d;
L_088c:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_08a9;
    case 1U: goto L_08c1;
    case 2U: goto L_08c7;
    case 3U: goto L_08ea;
    case 4U: goto L_08ea;
    case 5U: goto L_08ea;
    case 6U: goto L_095d;
    case 7U: goto L_095d;
    case 8U: goto L_095d;
    case 9U: goto L_0903;
    default: break;
    }
L_08a9:;
    fp_acc = (double)(int16_t)(chan_idx);
    fp_acc = ((double)(int16_t)(chan_idx) * mem_fpu_rd64_bits(mem_rd64(0xC691U, (uint16_t)(0x118a))));
L_08b3:;
    acc = rom_fpu_check_exception(0U);
    goto L_0955;
L_08c1:;
    fp_acc = (double)(int16_t)(chan_idx);
    goto L_08b3;
L_08c7:;
    fp_acc = (double)(int16_t)(chan_idx);
    acc = rom_fpu_check_exception(0U);
    acc = trig_tb_dispatch_3(attr_val, slot_idx, 0U, 0U, 0U, 0U);
    fp_acc = (double)(int16_t)(chan_idx);
    fp_acc = ((double)(int16_t)(chan_idx) * mem_fpu_rd64_bits(mem_rd64(0xC691U, (uint16_t)(0x118a))));
    goto L_094a;
L_08ea:;
    fp_acc = (double)(int16_t)(chan_idx);
    acc = rom_fpu_check_exception(0U);
    acc = trig_tb_dispatch_3(attr_val, slot_idx, 0U, 0U, 0U, 0U);
    goto L_0946;
L_0903:;
    fp_acc = (double)(int16_t)(chan_idx);
    acc = rom_fpu_check_exception(0U);
    acc = trig_tb_dispatch_3(attr_val, slot_idx, 0U, 0U, 0U, 0U);
    acc = param_trig_source_get(src_reg, 0x2U, frame_bp - 2, 0x1130U);
    acc = param_ro_info_get(status, 0x3U, frame_bp - 8, 0x1130U);
    if ((tmp_val) != (0x2U)) { goto L_095d; }
L_0946:;
    fp_acc = (double)(int16_t)(chan_idx);
L_094a:;
    acc = rom_fpu_check_exception(0U);
L_0955:;
    acc = trig_tb_dispatch_3(0U, 0U, 0U, 0U, 0U, 0U);
L_095d:;
    return acc;
}

/* ============================================================================
 * C691:0963 (phys 0xC7273..0xC771A, size=1192B)
 * Trigger timebase coupling: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t trig_tb_dispatch_4(uint16_t trig_id, uint16_t src_type)
{
    uint16_t attr_val = 0U;
    uint16_t cfg_word = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t entry_id = 0U;
    uint16_t err_code = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t mask_bits = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC691U, ext_seg = 0xC691U;
    (void)cfg_word; (void)mask_bits; (void)ext_seg;
    src_reg = (uint16_t)(trig_id);
    if ((src_type) == (0x1U)) { goto L_0977; }
    goto L_0a62;
L_0977:;
    acc = param_math_dep_get(src_reg, 0x1U, frame_bp - 0x1a, 0x1130U);
    acc = (uint16_t)(range_lo);
    if ((uint16_t)(acc) <= (uint16_t)(0x4U)) { goto L_0994; }
    goto L_0e05;
L_0994:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_09c3;
    case 1U: goto L_0a05;
    case 2U: goto L_09a7;
    case 3U: goto L_09a7;
    case 4U: goto L_09a7;
    default: break;
    }
L_09a7:;
    mem_wr16(0x2820U, 0x0012U, (uint16_t)((mem_rd16(0x2820U, 0x0012U)) + 1U));
    base_reg = (uint16_t)(0x0012U);
    ext_seg = 0x2820U;
    dst_reg = (uint16_t)(0x000AU);
    data_seg = 0x2820U;
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x2820U, 0x0012U)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0xC691U, (uint16_t)(0x1192))) & 0xFFU));
    goto L_0e03;
L_09c3:;
    acc = param_math_dep_get(src_reg, 0x2U, frame_bp - 0xa, 0x1130U);
    acc = param_trace_base_get(limit_val, 0x2U, frame_bp - 0xc, 0x1130U);
    mem_wr16(0x2820U, 0x0012U, (uint16_t)((mem_rd16(0x2820U, 0x0012U)) + 1U));
    base_reg = (uint16_t)(0x0012U);
    ext_seg = 0x2820U;
    dst_reg = (uint16_t)(0x000AU);
    data_seg = 0x2820U;
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x2820U, 0x0012U)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0xC691U, (uint16_t)(0x1193))) & 0xFFU));
    goto L_0e03;
L_0a05:;
    acc = param_math_dep_get(src_reg, 0x2U, frame_bp - 0xa, 0x1130U);
    acc = param_wfm_store_get(limit_val, 0xBU, frame_bp - 0xe, 0x1130U);
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x15U, 0x2U, attr_val, frame_bp - 0x1c); /* param_db_get */
    mem_wr16(0x2820U, 0x0012U, (uint16_t)((mem_rd16(0x2820U, 0x0012U)) + 1U));
    base_reg = (uint16_t)(0x0012U);
    ext_seg = 0x2820U;
    dst_reg = (uint16_t)(0x000AU);
    data_seg = 0x2820U;
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x2820U, 0x0012U)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(range_hi) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    goto L_0e03;
L_0a62:;
    if ((src_type) == (0x0U)) { goto L_0a6b; }
    goto L_0e05;
L_0a6b:;
    acc = param_trig_source_get(src_reg, 0x6U, frame_bp - 4, 0x1130U);
    acc = param_trig_source_get(src_reg, 0x7U, frame_bp - 0x14, 0x1130U);
    acc = trig_tb_dispatch_4(slot_idx, rec_seg);
    acc = param_trig_source_get(src_reg, 0x9U, frame_bp - 0x18, 0x1130U);
    if ((mode_val) == (0x2U)) { goto L_0ad5; }
    acc = param_trig_source_get(src_reg, 0x8U, frame_bp - 6, 0x1130U);
    acc = trig_tb_dispatch_4(cur_val, mode_val);
L_0ad5:;
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x3U, 0x1U, src_reg, frame_bp - 0x12); /* param_db_get */
    acc = (uint16_t)(rec_off);
    if ((uint16_t)(acc) <= (uint16_t)(0x9U)) { goto L_0af6; }
    goto L_0e05;
L_0af6:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0e05;
    case 1U: goto L_0e05;
    case 2U: goto L_0b13;
    case 3U: goto L_0b13;
    case 4U: goto L_0b68;
    case 5U: goto L_0bbd;
    case 6U: goto L_0e05;
    case 7U: goto L_0e05;
    case 8U: goto L_0e05;
    case 9U: goto L_0c12;
    default: break;
    }
L_0b13:;
    mem_wr16(0x2820U, 0x0012U, (uint16_t)((mem_rd16(0x2820U, 0x0012U)) - 1U));
    acc = (uint16_t)(mem_rd16(0xC691U, (uint16_t)(0x116a)));
    data_reg = (uint16_t)(mem_rd16(0xC691U, (uint16_t)(0x116c)));
    acc = (uint16_t)((acc) + (mem_rd16(0x2820U, 0x0012U)));
    mask_bits = (uint16_t)(acc);
    cfg_word = (uint16_t)(data_reg);
    acc = (uint16_t)(mem_rd16(0x2820U, 0x0012U));
    entry_id = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x2820U, 0x0012U));
    err_code = (uint16_t)(acc);
    dst_reg = (uint16_t)(entry_id);
    dst_reg = (uint16_t)((dst_reg) + 1U);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC691U, (uint16_t)(0x116a))));
    data_seg = (uint16_t)(mem_rd16(0xC691U, (uint16_t)(0x116c)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0xC691U, (uint16_t)(0x116a)));
    dst_reg = (uint16_t)((dst_reg) + (err_code));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) & 0xFFU));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC691U, (uint16_t)(0x1194))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    base_reg = (uint16_t)((base_reg) + (cnt_reg));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x24)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x24) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0xC691U, (uint16_t)(base_reg + 0x11e6))) & 0xFFU));
    goto L_0e03;
L_0b68:;
    mem_wr16(0x2820U, 0x0012U, (uint16_t)((mem_rd16(0x2820U, 0x0012U)) - 1U));
    acc = (uint16_t)(mem_rd16(0xC691U, (uint16_t)(0x116a)));
    data_reg = (uint16_t)(mem_rd16(0xC691U, (uint16_t)(0x116c)));
    acc = (uint16_t)((acc) + (mem_rd16(0x2820U, 0x0012U)));
    mask_bits = (uint16_t)(acc);
    cfg_word = (uint16_t)(data_reg);
    acc = (uint16_t)(mem_rd16(0x2820U, 0x0012U));
    entry_id = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x2820U, 0x0012U));
    err_code = (uint16_t)(acc);
    dst_reg = (uint16_t)(entry_id);
    dst_reg = (uint16_t)((dst_reg) + 1U);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC691U, (uint16_t)(0x116a))));
    data_seg = (uint16_t)(mem_rd16(0xC691U, (uint16_t)(0x116c)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0xC691U, (uint16_t)(0x116a)));
    dst_reg = (uint16_t)((dst_reg) + (err_code));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) & 0xFFU));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC691U, (uint16_t)(0x1194))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    base_reg = (uint16_t)((base_reg) + (cnt_reg));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x24)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x24) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0xC691U, (uint16_t)(base_reg + 0x1238))) & 0xFFU));
    goto L_0e03;
L_0bbd:;
    mem_wr16(0x2820U, 0x0012U, (uint16_t)((mem_rd16(0x2820U, 0x0012U)) - 1U));
    acc = (uint16_t)(mem_rd16(0xC691U, (uint16_t)(0x116a)));
    data_reg = (uint16_t)(mem_rd16(0xC691U, (uint16_t)(0x116c)));
    acc = (uint16_t)((acc) + (mem_rd16(0x2820U, 0x0012U)));
    mask_bits = (uint16_t)(acc);
    cfg_word = (uint16_t)(data_reg);
    acc = (uint16_t)(mem_rd16(0x2820U, 0x0012U));
    entry_id = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x2820U, 0x0012U));
    err_code = (uint16_t)(acc);
    dst_reg = (uint16_t)(entry_id);
    dst_reg = (uint16_t)((dst_reg) + 1U);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC691U, (uint16_t)(0x116a))));
    data_seg = (uint16_t)(mem_rd16(0xC691U, (uint16_t)(0x116c)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0xC691U, (uint16_t)(0x116a)));
    dst_reg = (uint16_t)((dst_reg) + (err_code));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) & 0xFFU));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC691U, (uint16_t)(0x1194))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    base_reg = (uint16_t)((base_reg) + (cnt_reg));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x24)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x24) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0xC691U, (uint16_t)(base_reg + 0x128a))) & 0xFFU));
    goto L_0e03;
L_0c12:;
    acc = param_trig_source_get(src_reg, 0x2U, frame_bp - 2, 0x1130U);
    acc = param_ro_info_get(status, 0xCU, frame_bp - 0x16, 0x1130U);
    acc = param_ro_info_get(status, 0x3U, frame_bp - 8, 0x1130U);
    acc = (uint16_t)(chan_idx);
    if ((uint16_t)(acc) <= (uint16_t)(0xCU)) { goto L_0c57; }
    goto L_0de6;
L_0c57:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0c7a;
    case 1U: goto L_0cab;
    case 2U: goto L_0cc2;
    case 3U: goto L_0d19;
    case 4U: goto L_0d6d;
    case 5U: goto L_0dc2;
    case 6U: goto L_0dc9;
    case 7U: goto L_0dd0;
    case 8U: goto L_0de6;
    case 9U: goto L_0de6;
    case 10U: goto L_0de6;
    case 11U: goto L_0dde;
    case 12U: goto L_0dd7;
    default: break;
    }
L_0c7a:;
    if ((tmp_val) != (0x2U)) { goto L_0c9c; }
    dst_reg = (uint16_t)(mem_rd16(0x2820U, 0x0012U));
    dst_reg = (uint16_t)((dst_reg) - 1U);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC691U, (uint16_t)(0x116a))));
    data_seg = (uint16_t)(mem_rd16(0xC691U, (uint16_t)(0x116c)));
L_0c92:;
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    goto L_0de3;
L_0c9c:;
    base_reg = (uint16_t)(0x0012U);
    ext_seg = 0x2820U;
    dst_reg = (uint16_t)(0x000AU);
    data_seg = 0x2820U;
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x2820U, 0x0012U)));
    goto L_0c92;
L_0cab:;
    base_reg = (uint16_t)(0x0012U);
    ext_seg = 0x2820U;
    dst_reg = (uint16_t)(0x000AU);
    data_seg = 0x2820U;
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x2820U, 0x0012U)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    flags = (uint16_t)((uint8_t)(acc & 0xFFU));
L_0cc2:;
    mem_wr16(0x2820U, 0x0012U, (uint16_t)((mem_rd16(0x2820U, 0x0012U)) - 1U));
    acc = (uint16_t)(mem_rd16(0xC691U, (uint16_t)(0x116a)));
    data_reg = (uint16_t)(mem_rd16(0xC691U, (uint16_t)(0x116c)));
    acc = (uint16_t)((acc) + (mem_rd16(0x2820U, 0x0012U)));
    mask_bits = (uint16_t)(acc);
    cfg_word = (uint16_t)(data_reg);
    acc = (uint16_t)(mem_rd16(0x2820U, 0x0012U));
    entry_id = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x2820U, 0x0012U));
    err_code = (uint16_t)(acc);
    dst_reg = (uint16_t)(entry_id);
    dst_reg = (uint16_t)((dst_reg) + 1U);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC691U, (uint16_t)(0x116a))));
    data_seg = (uint16_t)(mem_rd16(0xC691U, (uint16_t)(0x116c)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0xC691U, (uint16_t)(0x116a)));
    dst_reg = (uint16_t)((dst_reg) + (err_code));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) & 0xFFU));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC691U, (uint16_t)(0x1194))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    base_reg = (uint16_t)((base_reg) + (cnt_reg));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x24)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x24) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0xC691U, (uint16_t)(base_reg + 0x1238))) & 0xFFU));
L_0d14:;
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)((uint8_t)(acc & 0xFFU)));
    goto L_0de6;
L_0d19:;
    mem_wr16(0x2820U, 0x0012U, (uint16_t)((mem_rd16(0x2820U, 0x0012U)) - 1U));
    acc = (uint16_t)(mem_rd16(0xC691U, (uint16_t)(0x116a)));
    data_reg = (uint16_t)(mem_rd16(0xC691U, (uint16_t)(0x116c)));
    acc = (uint16_t)((acc) + (mem_rd16(0x2820U, 0x0012U)));
    mask_bits = (uint16_t)(acc);
    cfg_word = (uint16_t)(data_reg);
    acc = (uint16_t)(mem_rd16(0x2820U, 0x0012U));
    entry_id = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x2820U, 0x0012U));
    err_code = (uint16_t)(acc);
    dst_reg = (uint16_t)(entry_id);
    dst_reg = (uint16_t)((dst_reg) + 1U);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC691U, (uint16_t)(0x116a))));
    data_seg = (uint16_t)(mem_rd16(0xC691U, (uint16_t)(0x116c)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0xC691U, (uint16_t)(0x116a)));
    dst_reg = (uint16_t)((dst_reg) + (err_code));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) & 0xFFU));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC691U, (uint16_t)(0x1194))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    base_reg = (uint16_t)((base_reg) + (cnt_reg));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x24)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x24) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0xC691U, (uint16_t)(base_reg + 0x128a))) & 0xFFU));
    goto L_0d14;
L_0d6d:;
    mem_wr16(0x2820U, 0x0012U, (uint16_t)((mem_rd16(0x2820U, 0x0012U)) - 1U));
    acc = (uint16_t)(mem_rd16(0xC691U, (uint16_t)(0x116a)));
    data_reg = (uint16_t)(mem_rd16(0xC691U, (uint16_t)(0x116c)));
    acc = (uint16_t)((acc) + (mem_rd16(0x2820U, 0x0012U)));
    mask_bits = (uint16_t)(acc);
    cfg_word = (uint16_t)(data_reg);
    acc = (uint16_t)(mem_rd16(0x2820U, 0x0012U));
    entry_id = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x2820U, 0x0012U));
    err_code = (uint16_t)(acc);
    dst_reg = (uint16_t)(entry_id);
    dst_reg = (uint16_t)((dst_reg) + 1U);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC691U, (uint16_t)(0x116a))));
    data_seg = (uint16_t)(mem_rd16(0xC691U, (uint16_t)(0x116c)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0xC691U, (uint16_t)(0x116a)));
    dst_reg = (uint16_t)((dst_reg) + (err_code));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) & 0xFFU));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC691U, (uint16_t)(0x1194))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    base_reg = (uint16_t)((base_reg) + (cnt_reg));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x24)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x24) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0xC691U, (uint16_t)(base_reg + 0x11e6))) & 0xFFU));
    goto L_0d14;
L_0dc2:;
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0xC691U, (uint16_t)(0x1196))) & 0xFFU));
    goto L_0de3;
L_0dc9:;
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0xC691U, (uint16_t)(0x1192))) & 0xFFU));
    goto L_0de3;
L_0dd0:;
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0xC691U, (uint16_t)(0x1193))) & 0xFFU));
    goto L_0de3;
L_0dd7:;
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0xC691U, (uint16_t)(0x1197))) & 0xFFU));
    goto L_0de3;
L_0dde:;
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0xC691U, (uint16_t)(0x1198))) & 0xFFU));
L_0de3:;
    flags = (uint16_t)((uint8_t)(acc & 0xFFU));
L_0de6:;
    if ((tmp_val) != (0x2U)) { goto L_0df3; }
    mem_wr16(0x2820U, 0x0012U, (uint16_t)((mem_rd16(0x2820U, 0x0012U)) - 1U));
L_0df3:;
    base_reg = (uint16_t)(0x0012U);
    ext_seg = 0x2820U;
    dst_reg = (uint16_t)(0x000AU);
    data_seg = 0x2820U;
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x2820U, 0x0012U)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(flags) & 0xFFU));
L_0e03:;
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)((uint8_t)(acc & 0xFFU)));
L_0e05:;
    return acc;
}

/* ============================================================================
 * C691:0E0B (phys 0xC771B..0xC78B6, size=412B)
 * Trigger timebase coupling: dispatch (jump-table dispatch)
 * ============================================================================ */
uint16_t trig_tb_dispatch_5(uint16_t trig_id, uint16_t src_type)
{
    uint16_t attr_val = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC691U, ext_seg = 0xC691U;
    (void)chan_idx; (void)rec_seg; (void)ext_seg;
    src_reg = (uint16_t)(trig_id);
    if ((src_type) == (0x1U)) { goto L_0e1f; }
    goto L_0ee0;
L_0e1f:;
    acc = param_math_dep_get(src_reg, 0x1U, frame_bp - 0xe, 0x1130U);
    acc = (uint16_t)(attr_val);
    if ((uint16_t)(acc) <= (uint16_t)(0x4U)) { goto L_0e3c; }
    goto L_0fa1;
L_0e3c:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0e6b;
    case 1U: goto L_0ebb;
    case 2U: goto L_0e4f;
    case 3U: goto L_0e4f;
    case 4U: goto L_0e4f;
    default: break;
    }
L_0e4f:;
    mem_wr16(0x2820U, 0x0000U, (uint16_t)((mem_rd16(0x2820U, 0x0000U)) + 1U));
    base_reg = (uint16_t)(0x0000U);
    ext_seg = 0x2820U;
    dst_reg = (uint16_t)(0x0002U);
    data_seg = 0x2820U;
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x2820U, 0x0000U)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0xC691U, (uint16_t)(0x1196))) & 0xFFU));
    goto L_0f9f;
L_0e6b:;
    acc = param_math_dep_get(src_reg, 0x2U, frame_bp - 8, 0x1130U);
    acc = param_trace_base_get(tmp_val, 0x4U, frame_bp - 6, 0x1130U);
L_0e8e:;
    mem_wr16(0x2820U, 0x0000U, (uint16_t)((mem_rd16(0x2820U, 0x0000U)) + 1U));
    acc = (uint16_t)(mem_rd16(0xC691U, (uint16_t)(0x1172)));
    data_reg = (uint16_t)(mem_rd16(0xC691U, (uint16_t)(0x1174)));
    acc = (uint16_t)((acc) + (mem_rd16(0x2820U, 0x0000U)));
    rec_off = (uint16_t)(acc);
    flags = (uint16_t)(data_reg);
    acc = trig_tb_eval(cur_val);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x12) + 2U));
    goto L_0f9f;
L_0ebb:;
    acc = param_math_dep_get(src_reg, 0x2U, frame_bp - 8, 0x1130U);
    acc = param_wfm_store_get(tmp_val, 0x1U, frame_bp - 6, 0x1130U);
    goto L_0e8e;
L_0ee0:;
    if ((src_type) == (0x0U)) { goto L_0ee9; }
    goto L_0fa1;
L_0ee9:;
    acc = param_trig_source_get(src_reg, 0x6U, frame_bp - 2, 0x1130U);
    acc = param_trig_source_get(src_reg, 0x7U, frame_bp - 0xa, 0x1130U);
    acc = trig_tb_dispatch_5(status, limit_val);
    acc = param_trig_source_get(src_reg, 0x9U, frame_bp - 0xc, 0x1130U);
    if ((step_cnt) == (0x2U)) { goto L_0fa1; }
    acc = param_trig_source_get(src_reg, 0x8U, frame_bp - 4, 0x1130U);
    acc = trig_tb_dispatch_5(slot_idx, step_cnt);
    mem_wr16(0x2820U, 0x0000U, (uint16_t)((mem_rd16(0x2820U, 0x0000U)) - 1U));
    acc = (uint16_t)(mem_rd16(0xC691U, (uint16_t)(0x1172)));
    data_reg = (uint16_t)(mem_rd16(0xC691U, (uint16_t)(0x1174)));
    acc = (uint16_t)((acc) + (mem_rd16(0x2820U, 0x0000U)));
    chan_idx = (uint16_t)(acc);
    rec_seg = (uint16_t)(data_reg);
    acc = (uint16_t)(mem_rd16(0x2820U, 0x0000U));
    rec_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x2820U, 0x0000U));
    flags = (uint16_t)(acc);
    dst_reg = (uint16_t)(0x0002U);
    data_seg = 0x2820U;
    dst_reg = (uint16_t)((dst_reg) + (rec_off));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) & 0xFFU));
    data_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(flags);
    dst_reg = (uint16_t)((dst_reg) + 1U);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC691U, (uint16_t)(0x1172))));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) & 0xFFU));
    base_reg = (uint16_t)(acc);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    base_reg = (uint16_t)(((uint16_t)(base_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    base_reg = (uint16_t)((base_reg) + (data_reg));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x16)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x16) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0xC691U, (uint16_t)(base_reg + 0x11a6))) & 0xFFU));
L_0f9f:;
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)((uint8_t)(acc & 0xFFU)));
L_0fa1:;
    return acc;
}

/* ============================================================================
 * C691:0FA7 (phys 0xC78B7..0xC7A22, size=364B)
 * Trigger timebase coupling: dispatch (jump-table dispatch)
 * ============================================================================ */
uint16_t trig_tb_dispatch_6(uint16_t trig_id, uint16_t src_type)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, frame_bp = 0U;
    src_reg = (uint16_t)(trig_id);
    if ((src_type) != (0x1U)) { goto L_1034; }
    acc = param_math_dep_get(src_reg, 0x1U, frame_bp - 0xe, 0x1130U);
    acc = (uint16_t)(attr_val);
    if ((uint16_t)(acc) <= (uint16_t)(0x4U)) { goto L_0fd5; }
    goto L_110d;
L_0fd5:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_101a;
    case 1U: goto L_0ff1;
    case 2U: goto L_0fe8;
    case 3U: goto L_0fe8;
    case 4U: goto L_0fe8;
    default: break;
    }
L_0fe8:;
    mem_wr16(0x281FU, 0x0000U, (uint16_t)(0x0U));
L_0ff1:;
    acc = (uint16_t)(mem_rd16(0x2820U, 0x0014U));
    if ((acc) == (0x1U)) { goto L_1002; }
    if ((acc) != (0x3U)) { goto L_100e; }
L_1002:;
    mem_wr16(0x2820U, 0x0014U, (uint16_t)(0x3U));
    goto L_110d;
L_100e:;
    mem_wr16(0x2820U, 0x0014U, (uint16_t)(0x2U));
    goto L_110d;
L_101a:;
    mem_wr16(0x281FU, 0x0000U, (uint16_t)(0x0U));
    if ((mem_rd16(0x2820U, 0x0014U)) != (0x0U)) { goto L_1002; }
    mem_wr16(0x2820U, 0x0014U, (uint16_t)(0x1U));
    goto L_110d;
L_1034:;
    if ((src_type) == (0x0U)) { goto L_103d; }
    goto L_110d;
L_103d:;
    mem_wr16(0x281FU, 0x0000U, (uint16_t)(0x0U));
    acc = param_trig_source_get(src_reg, 0x6U, frame_bp - 6, 0x1130U);
    acc = param_trig_source_get(src_reg, 0x7U, frame_bp - 0xa, 0x1130U);
    acc = trig_tb_dispatch_6(cur_val, limit_val);
    acc = param_trig_source_get(src_reg, 0x9U, frame_bp - 8, 0x1130U);
    if ((tmp_val) == (0x2U)) { goto L_10b0; }
    acc = param_trig_source_get(src_reg, 0x8U, frame_bp - 4, 0x1130U);
    acc = trig_tb_dispatch_6(slot_idx, tmp_val);
L_10b0:;
    acc = (uint16_t)(mem_rd16(0x2820U, 0x0014U));
    if ((acc) != (0x1U)) { goto L_10c0; }
    mem_wr16(0x2820U, 0x0014U, (uint16_t)(0x3U));
L_10c0:;
    acc = param_trig_source_get(src_reg, 0x1U, frame_bp - 0xc, 0x1130U);
    if ((step_cnt) != (0x9U)) { goto L_110d; }
    acc = param_trig_source_get(src_reg, 0x2U, frame_bp - 2, 0x1130U);
    acc = param_ro_info_get(status, 0xDU, frame_bp - 0x10, 0x1130U);
    if ((flags) != (0x0U)) { goto L_110d; }
    mem_wr16(0x2820U, 0x0016U, (uint16_t)(0x0U));
L_110d:;
    return acc;
}

/* ============================================================================
 * C691:1113 (phys 0xC7A23..0xC7A9F, size=125B)
 * Trigger timebase coupling: eval
 * ============================================================================ */
uint16_t trig_tb_eval(uint16_t trig_id)
{
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC691U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    acc = (uint16_t)(trig_id);
    base_reg = (uint16_t)(0x112CU);
    cnt_reg = (uint16_t)(0x6U);
L_1121:;
    base_reg = (uint16_t)((base_reg) + 1U);
    base_reg = (uint16_t)((base_reg) + 1U);
    cmp_lhs = (uint16_t)(acc); cmp_rhs = (uint16_t)(mem_rd16(0xC691U, (uint16_t)(base_reg)));
    if (--cnt_reg != 0U) { goto L_1121; }
    if ((cmp_lhs) != (cmp_rhs)) { goto L_1162; }
    mem_wr8(0x1130U, (uint16_t)(frame_bp + src_reg), (uint8_t)((mem_rd8(0x1130U, (uint16_t)(frame_bp + src_reg))) + ((uint8_t)(acc & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(src_reg))) + ((uint8_t)(acc & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg))) + ((uint8_t)(cnt_reg & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg))) + ((uint8_t)(data_reg & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(src_reg))) + ((uint8_t)(data_reg & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg))) + ((uint8_t)((acc >> 8) & 0xFFU))));
    src_reg = (uint16_t)((src_reg) + 1U);
    mem_wr16(0x1130U, (uint16_t)(frame_bp + dst_reg + 0x11), (uint16_t)((mem_rd16(0x1130U, (uint16_t)(frame_bp + dst_reg + 0x11))) + (cnt_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x11), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x11))) + (data_reg)));
    data_reg = (uint16_t)(acc);
    mem_wr16(data_seg, (uint16_t)(base_reg + 0x11), (uint16_t)((mem_rd16(data_seg, (uint16_t)(base_reg + 0x11))) + (base_reg)));
    acc = (uint16_t)(0x1U);
    goto L_1162;
    acc = (uint16_t)(0x2U);
    goto L_1162;
    acc = (uint16_t)(0x3U);
    goto L_1162;
    acc = (uint16_t)(0x4U);
    goto L_1162;
    acc = (uint16_t)(0x5U);
    goto L_1162;
    acc = (uint16_t)(0x6U);
L_1162:;
    return acc;
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(((uint8_t)(acc & 0xFFU)) + (mem_rd8(data_seg, (uint16_t)(base_reg + src_reg)))) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg))) & ((uint8_t)((cnt_reg >> 8) & 0xFFU))));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(((uint8_t)(acc & 0xFFU)) | (mem_rd8(data_seg, (uint16_t)(base_reg + src_reg)))) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg))) & ((uint8_t)((cnt_reg >> 8) & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg))) + ((uint8_t)(acc & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg))) & ((uint8_t)((cnt_reg >> 8) & 0xFFU))));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(((uint8_t)(acc & 0xFFU)) + (mem_rd8(data_seg, (uint16_t)(base_reg + src_reg)))) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg))) & ((uint8_t)((cnt_reg >> 8) & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg))) + ((uint8_t)(acc & 0xFFU))));
    data_seg = (uint16_t)(0U);
    mem_wr8(data_seg, (uint16_t)(0x2000), (uint8_t)((mem_rd8(data_seg, (uint16_t)(0x2000))) - ((uint8_t)(data_reg & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(src_reg))) - ((uint8_t)(data_reg & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg))) + ((uint8_t)((acc >> 8) & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg))) - ((uint8_t)(acc & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg))) + ((uint8_t)(acc & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg))) + ((uint8_t)(acc & 0xFFU))));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(((uint8_t)(acc & 0xFFU)) + ((uint8_t)((data_reg >> 8) & 0xFFU))) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg))) + ((uint8_t)(acc & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg))) + ((uint8_t)(acc & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg))) + ((uint8_t)(acc & 0xFFU))));
    return acc;
}

/* ============================================================================
 * C7BF:0000 (phys 0xC7BF0..0xC82E6, size=1783B)
 * Subscribe consumer IPC queue to waveform router stream
 * ============================================================================ */
uint16_t wfm_router_subscribe_impl(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt)
{
    uint16_t attr_val = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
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
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC7BFU, ext_seg = 0xC7BFU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)attr_val; (void)chan_idx; (void)cur_val; (void)err_code; (void)limit_val; (void)rec_off; (void)rec_seg; (void)slot_idx; (void)status; (void)step_cnt; (void)tmp_val; (void)data_reg;
    if ((sample_cnt) == (0x1U)) { goto L_0019; }
    if ((sample_cnt) == (0x0U)) { goto L_0019; }
    acc = rom_fatal_trap(0U);
L_0019:;
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x2822U, 0x0002U), 0x1U);
    acc = wfm_router_find_stream_impl(wfm_id, sample_cnt);
    src_reg = (uint16_t)(acc);
    if ((buf_seg) == (0x1U)) { goto L_004b; }
    if ((buf_seg) == (0x2U)) { goto L_004b; }
    goto L_0327;
L_004b:;
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_0052; }
    goto L_0201;
L_0052:;
    range_hi = (uint16_t)(0x0U);
L_0057:;
    if ((int16_t)(range_hi) >= (int16_t)(0x4U)) { goto L_00c1; }
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(range_hi);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    data_seg = (uint16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x110e)));
    dst_reg = (uint16_t)((dst_reg) + (base_reg));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    if ((acc) != (buf_off)) { goto L_00bc; }
    acc = (uint16_t)(range_hi);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    dst_reg = (uint16_t)((dst_reg) + (cnt_reg));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa))) + 1U));
    acc = (uint16_t)(range_hi);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    dst_reg = (uint16_t)((dst_reg) + (cnt_reg));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc))) + 1U));
    goto L_06e2;
L_00bc:;
    range_hi = (uint16_t)((range_hi) + 1U);
    goto L_0057;
L_00c1:;
    range_hi = (uint16_t)(0x0U);
L_00c6:;
    if ((int16_t)(range_hi) >= (int16_t)(0x4U)) { goto L_00f5; }
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(range_hi);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    data_seg = (uint16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x110e)));
    dst_reg = (uint16_t)((dst_reg) + (base_reg));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    if ((acc) == (0xF000U)) { goto L_00f5; }
    range_hi = (uint16_t)((range_hi) + 1U);
    goto L_00c6;
L_00f5:;
    if ((int16_t)(range_hi) < (int16_t)(0x4U)) { goto L_00fe; }
    goto L_06e2;
L_00fe:;
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(range_hi);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    data_seg = (uint16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x110e)));
    dst_reg = (uint16_t)((dst_reg) + (base_reg));
    acc = (uint16_t)(buf_off);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(acc));
    acc = (uint16_t)(range_hi);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    dst_reg = (uint16_t)((dst_reg) + (cnt_reg));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(0x1U));
    acc = (uint16_t)(range_hi);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    dst_reg = (uint16_t)((dst_reg) + (cnt_reg));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(0x0U));
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    if ((acc) != (0x2U)) { goto L_01db; }
    if ((buf_seg) != (0x1U)) { goto L_01db; }
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(0x2U));
    acc = (uint16_t)(range_hi);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    dst_reg = (uint16_t)((dst_reg) + (cnt_reg));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(0x2U));
    cur_val = (uint16_t)(0x2U);
    acc = (uint16_t)(wfm_id);
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x26)));
    status = (uint16_t)(acc);
L_01d0:;
    acc = wfm_router_ipc_send_3(0U, 0U, 0U);
    goto L_06e2;
L_01db:;
    acc = (uint16_t)(range_hi);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    data_seg = (uint16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x110e)));
    dst_reg = (uint16_t)((dst_reg) + (cnt_reg));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(0x1U));
    goto L_06e2;
L_0201:;
    if ((sample_cnt) == (0x1U)) { goto L_020a; }
    goto L_06dd;
L_020a:;
    acc = (uint16_t)(src_reg);
    acc = (uint16_t)(0U - (acc));
    acc = (uint16_t)((acc) - 1U);
    src_reg = (uint16_t)(acc);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    data_seg = (uint16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x110e)));
    acc = (uint16_t)(sample_cnt);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0xAU) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    acc = (uint16_t)((acc) + (wfm_id));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0xF00DU));
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(0x1U));
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    acc = (uint16_t)(buf_off);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(acc));
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(0x1U));
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(0x1U));
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(0x0U));
    err_code = (uint16_t)(0x1U);
    acc = param_trace_base_set(wfm_id, 0x5U, frame_bp - 0x2c, 0x1130U);
    chan_idx = (uint16_t)(0x5U);
    acc = (uint16_t)(wfm_id);
    rec_seg = (uint16_t)(acc);
    attr_val = (uint16_t)(0x20U);
    acc = (uint16_t)(wfm_id);
    step_cnt = (uint16_t)(acc);
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x2822U, 0x0000U), 0x1U);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x24, 0x1130U, 0x10U, 0U);
    acc = (uint16_t)(frame_bp - 0x10);
L_0308:;
    acc = rom_ipc_send(2U, 0xF00DU, acc);
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x2822U, 0x0000U));
    goto L_06e2;
L_0327:;
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_032e; }
    goto L_06dd;
L_032e:;
    range_hi = (uint16_t)(0x0U);
L_0333:;
    if ((int16_t)(range_hi) < (int16_t)(0x4U)) { goto L_033c; }
    goto L_04a4;
L_033c:;
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(range_hi);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    data_seg = (uint16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x110e)));
    dst_reg = (uint16_t)((dst_reg) + (base_reg));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    if ((acc) == (buf_off)) { goto L_0363; }
    goto L_049e;
L_0363:;
    acc = (uint16_t)(range_hi);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    dst_reg = (uint16_t)((dst_reg) + (cnt_reg));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)));
    if ((int16_t)(acc) <= (int16_t)(0x1U)) { goto L_0402; }
    acc = (uint16_t)(range_hi);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    dst_reg = (uint16_t)((dst_reg) + (cnt_reg));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa))) - 1U));
    dst_reg = (uint16_t)(range_hi);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    base_reg = (uint16_t)((base_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    ext_seg = (uint16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x110e)));
    base_reg = (uint16_t)((base_reg) + (dst_reg));
    acc = (uint16_t)(range_hi);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    dst_reg = (uint16_t)((dst_reg) + (cnt_reg));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)));
    if ((acc) == (mem_rd16(ext_seg, (uint16_t)(base_reg + 0xc)))) { goto L_03e1; }
    goto L_049e;
L_03e1:;
    acc = (uint16_t)(range_hi);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    dst_reg = (uint16_t)((dst_reg) + (cnt_reg));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(0x1U));
    goto L_049e;
L_0402:;
    acc = (uint16_t)(range_hi);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    data_seg = (uint16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x110e)));
    dst_reg = (uint16_t)((dst_reg) + (cnt_reg));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)));
    if ((acc) != (0x1U)) { goto L_049e; }
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(range_hi);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    dst_reg = (uint16_t)((dst_reg) + (base_reg));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(0xF000U));
    acc = (uint16_t)(range_hi);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    dst_reg = (uint16_t)((dst_reg) + (cnt_reg));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(0x0U));
    acc = (uint16_t)(range_hi);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    dst_reg = (uint16_t)((dst_reg) + (cnt_reg));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(0x0U));
    acc = (uint16_t)(range_hi);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    dst_reg = (uint16_t)((dst_reg) + (cnt_reg));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(0xFFFFU));
L_049e:;
    range_hi = (uint16_t)((range_hi) + 1U);
    goto L_0333;
L_04a4:;
    mode_val = (uint16_t)(0x0U);
    range_lo = (uint16_t)(0x0U);
    range_hi = (uint16_t)(0x0U);
L_04b3:;
    if ((int16_t)(range_hi) >= (int16_t)(0x4U)) { goto L_0512; }
    acc = (uint16_t)(range_hi);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    data_seg = (uint16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x110e)));
    dst_reg = (uint16_t)((dst_reg) + (cnt_reg));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    if ((acc) != (0x2U)) { goto L_04e4; }
    mode_val = (uint16_t)((mode_val) + 1U);
    goto L_050d;
L_04e4:;
    acc = (uint16_t)(range_hi);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    data_seg = (uint16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x110e)));
    dst_reg = (uint16_t)((dst_reg) + (cnt_reg));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    if ((acc) != (0x1U)) { goto L_050d; }
    range_lo = (uint16_t)((range_lo) + 1U);
L_050d:;
    range_hi = (uint16_t)((range_hi) + 1U);
    goto L_04b3;
L_0512:;
    if ((mode_val) == (0x0U)) { goto L_051b; }
    goto L_06e2;
L_051b:;
    if ((int16_t)(range_lo) > (int16_t)(0x0U)) { goto L_0524; }
    goto L_05d0;
L_0524:;
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    data_seg = (uint16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x110e)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    if ((acc) != (0x1U)) { goto L_0542; }
    goto L_06e2;
L_0542:;
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(0x1U));
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    if ((acc) != (0xF00DU)) { goto L_05a7; }
    chan_idx = (uint16_t)(0x5U);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)((acc) - (0x400U));
    rec_seg = (uint16_t)(acc);
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x2822U, 0x0000U), 0x1U);
    acc = (uint16_t)(frame_bp - 0x24);
    goto L_0308;
L_05a7:;
    limit_val = (uint16_t)(0x1U);
    acc = (uint16_t)(wfm_id);
    tmp_val = (uint16_t)(acc);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    data_seg = (uint16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x110e)));
L_05ca:;
    goto L_01d0;
L_05d0:;
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    data_seg = (uint16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x110e)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    if ((acc) == (0xF00DU)) { goto L_05ee; }
    goto L_068e;
L_05ee:;
    rec_off = (uint16_t)(0x1FU);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)((acc) - (0x400U));
    flags = (uint16_t)(acc);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0xFFFFU));
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0xF000U));
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(0x0U));
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x26), (uint16_t)(0x0U));
    err_code = (uint16_t)(0x0U);
    acc = param_trace_base_set(flags, 0x5U, frame_bp - 0x2c, 0x1130U);
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x2822U, 0x0000U), 0x1U);
    acc = (uint16_t)(frame_bp - 0x14);
    goto L_0308;
L_068e:;
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    data_seg = (uint16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x110e)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    if ((acc) == (0x1U)) { goto L_06e2; }
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(0x1U));
    limit_val = (uint16_t)(0x1U);
    acc = (uint16_t)(wfm_id);
    tmp_val = (uint16_t)(acc);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    goto L_05ca;
L_06dd:;
    acc = rom_fatal_trap(0U);
L_06e2:;
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x2822U, 0x0002U));
    return acc;
}

/* ============================================================================
 * C7BF:06F7 (phys 0xC82E7..0xC83DE, size=248B)
 * Unsubscribe consumer IPC queue from all waveform router streams
 * ============================================================================ */
uint16_t wfm_router_unsubscribe_all_impl(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC7BFU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)slot_idx; (void)status; (void)data_reg;
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x2822U, 0x0002U), 0x1U);
    acc = wfm_router_find_stream_impl(wfm_id, 0U);
    src_reg = (uint16_t)(acc);
    if ((buf_seg) != (0x1U)) { goto L_0792; }
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_072f; }
    goto L_07da;
L_072f:;
    acc = (uint16_t)(src_reg);
    acc = (uint16_t)(0U - (acc));
    acc = (uint16_t)((acc) - 1U);
    src_reg = (uint16_t)(acc);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    data_seg = (uint16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x110e)));
    acc = (uint16_t)(wfm_id);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    acc = (uint16_t)(buf_off);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(acc));
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(0x1U));
    slot_idx = (uint16_t)(0x1U);
    acc = (uint16_t)(wfm_id);
    status = (uint16_t)(acc);
    acc = wfm_router_ipc_send_3(buf_off, frame_bp - 6, 0x1130U);
    goto L_07da;
L_0792:;
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_07d5; }
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    data_seg = (uint16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x110e)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0xFFFFU));
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0xF000U));
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(0x0U));
    goto L_07da;
L_07d5:;
    acc = rom_fatal_trap(0U);
L_07da:;
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x2822U, 0x0002U));
    return acc;
}

/* ============================================================================
 * C7BF:0A07 (phys 0xC85F7..0xC8833, size=573B)
 * Waveform acquisition pub/sub router: ipc_send
 * ============================================================================ */
uint16_t wfm_router_ipc_send(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC7BFU, ext_seg = 0xC7BFU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)slot_idx; (void)status; (void)data_reg;
    step_cnt = (uint16_t)(0x0U);
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x2822U, 0x0002U), 0x1U);
    limit_val = (uint16_t)(0x0U);
L_0a2c:;
    acc = (uint16_t)(limit_val);
    if ((int16_t)(acc) < (int16_t)(wfm_id)) { goto L_0a37; }
    goto L_0be2;
L_0a37:;
    dst_reg = (uint16_t)(limit_val);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (buf_off));
    data_seg = (uint16_t)(buf_seg);
    acc = wfm_router_find_stream_impl(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0x1U);
    src_reg = (uint16_t)(acc);
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_0a59; }
    goto L_0bd7;
L_0a59:;
    attr_val = (uint16_t)(0x0U);
    tmp_val = (uint16_t)(0x0U);
L_0a63:;
    if ((int16_t)(tmp_val) < (int16_t)(0x4U)) { goto L_0a6c; }
    goto L_0b1d;
L_0a6c:;
    acc = (uint16_t)(mem_rd16(0x2878U, 0x0006U));
    flags = (uint16_t)(acc);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(tmp_val);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    data_seg = (uint16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x110e)));
    dst_reg = (uint16_t)((dst_reg) + (base_reg));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    if ((acc) != (flags)) { goto L_0b17; }
    attr_val = (uint16_t)(0x1U);
    acc = (uint16_t)(tmp_val);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    dst_reg = (uint16_t)((dst_reg) + (cnt_reg));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc))) + 1U));
    dst_reg = (uint16_t)(tmp_val);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    base_reg = (uint16_t)((base_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    ext_seg = (uint16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x110e)));
    base_reg = (uint16_t)((base_reg) + (dst_reg));
    acc = (uint16_t)(tmp_val);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    dst_reg = (uint16_t)((dst_reg) + (cnt_reg));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    if ((int16_t)(acc) < (int16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg + 0xa)))) { goto L_0b17; }
    acc = (uint16_t)(tmp_val);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    dst_reg = (uint16_t)((dst_reg) + (cnt_reg));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(0x1U));
L_0b17:;
    tmp_val = (uint16_t)((tmp_val) + 1U);
    goto L_0a63;
L_0b1d:;
    if ((attr_val) != (0x0U)) { goto L_0b28; }
    acc = rom_fatal_trap(0U);
L_0b28:;
    cur_val = (uint16_t)(0x0U);
    tmp_val = (uint16_t)(0x0U);
L_0b32:;
    if ((int16_t)(tmp_val) >= (int16_t)(0x4U)) { goto L_0b6a; }
    acc = (uint16_t)(tmp_val);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    data_seg = (uint16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x110e)));
    dst_reg = (uint16_t)((dst_reg) + (cnt_reg));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    if ((acc) != (0x2U)) { goto L_0b65; }
    cur_val = (uint16_t)(0x1U);
    goto L_0b6a;
L_0b65:;
    tmp_val = (uint16_t)((tmp_val) + 1U);
    goto L_0b32;
L_0b6a:;
    if ((cur_val) != (0x0U)) { goto L_0bdc; }
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    data_seg = (uint16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x110e)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    if ((acc) == (0xF000U)) { goto L_0bd7; }
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(0x1U));
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    if ((acc) != (0xF00DU)) { goto L_0bd7; }
    base_reg = (uint16_t)(frame_bp);
    ext_seg = (uint16_t)(0x1130U);
    base_reg = (uint16_t)((base_reg) + (step_cnt));
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)((acc) - (0x400U));
    mem_wr8(ext_seg, (uint16_t)(base_reg - 0xc), (uint8_t)((uint8_t)(acc & 0xFFU)));
    step_cnt = (uint16_t)((step_cnt) + 1U);
    goto L_0bdc;
L_0bd7:;
    acc = rom_fatal_trap(0U);
L_0bdc:;
    limit_val = (uint16_t)((limit_val) + 1U);
    goto L_0a2c;
L_0be2:;
    if ((int16_t)(step_cnt) <= (int16_t)(0x0U)) { goto L_0c2f; }
    slot_idx = (uint16_t)(0x5U);
    acc = (uint16_t)(step_cnt);
    acc = (uint16_t)(0U - (acc));
    status = (uint16_t)(acc);
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x2822U, 0x0000U), 0x1U);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x10, 0x1130U, 0x10U, 0U);
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x2822U, 0x0000U));
L_0c2f:;
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x2822U, 0x0002U));
    return acc;
}

/* ============================================================================
 * C7BF:0C44 (phys 0xC8834..0xC8A23, size=496B)
 * Waveform acquisition pub/sub router: process
 * ============================================================================ */
uint16_t wfm_router_process(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC7BFU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)cur_val; (void)limit_val; (void)slot_idx; (void)status; (void)tmp_val; (void)data_reg;
    attr_val = (uint16_t)(0x0U);
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x2822U, 0x0002U), 0x1U);
    acc = wfm_router_find_stream_impl(wfm_id, buf_seg);
    src_reg = (uint16_t)(acc);
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_0c7b; }
    goto L_0e1f;
L_0c7b:;
    step_cnt = (uint16_t)(0x0U);
L_0c80:;
    if ((int16_t)(step_cnt) < (int16_t)(0x4U)) { goto L_0c89; }
    goto L_0d9f;
L_0c89:;
    acc = (uint16_t)(step_cnt);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    data_seg = (uint16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x110e)));
    dst_reg = (uint16_t)((dst_reg) + (cnt_reg));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    if ((acc) == (0x1U)) { goto L_0cb2; }
    goto L_0d6e;
L_0cb2:;
    acc = (uint16_t)(step_cnt);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    dst_reg = (uint16_t)((dst_reg) + (cnt_reg));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(0x2U));
    acc = (uint16_t)(step_cnt);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    dst_reg = (uint16_t)((dst_reg) + (cnt_reg));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(0x0U));
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    acc = (uint16_t)(buf_off);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x26), (uint16_t)(acc));
    cur_val = (uint16_t)(0x2U);
    acc = (uint16_t)(wfm_id);
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(buf_off);
    status = (uint16_t)(acc);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(step_cnt);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    dst_reg = (uint16_t)((dst_reg) + (base_reg));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    if ((acc) == (0xF000U)) { goto L_0d99; }
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(0x2U));
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(step_cnt);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    dst_reg = (uint16_t)((dst_reg) + (base_reg));
    acc = wfm_router_ipc_send_3(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)), frame_bp - 6, 0x1130U);
    goto L_0d94;
L_0d6e:;
    acc = (uint16_t)(step_cnt);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    data_seg = (uint16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x110e)));
    dst_reg = (uint16_t)((dst_reg) + (cnt_reg));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    if ((acc) != (0x2U)) { goto L_0d99; }
L_0d94:;
    attr_val = (uint16_t)(0x1U);
L_0d99:;
    step_cnt = (uint16_t)((step_cnt) + 1U);
    goto L_0c80;
L_0d9f:;
    if ((attr_val) != (0x0U)) { goto L_0e1f; }
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    data_seg = (uint16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x110e)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(0x1U));
    limit_val = (uint16_t)(0x1U);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    tmp_val = (uint16_t)(acc);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    if ((acc) == (0xF00DU)) { goto L_0e1f; }
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    if ((acc) == (0xF000U)) { goto L_0e1f; }
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    acc = wfm_router_ipc_send_3(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)), frame_bp - 0xc, 0x1130U);
L_0e1f:;
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x2822U, 0x0002U));
    return acc;
}

/* ============================================================================
 * C7BF:0E34 (phys 0xC8A24..0xC8AAD, size=138B)
 * Look up waveform stream index by source ID and tag
 * ============================================================================ */
uint16_t wfm_router_find_stream_impl(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, cnt_reg = 0U, data_reg = 0U, dst_reg = 0U, data_seg = 0xC7BFU;
    (void)data_reg;
    slot_idx = (uint16_t)(0xFFFFU);
    acc = (uint16_t)(buf_off);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0xAU) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    acc = (uint16_t)((acc) + (wfm_id));
    cur_val = (uint16_t)(acc);
    status = (uint16_t)(0x0U);
L_0e53:;
    if ((int16_t)(status) >= (int16_t)(0x14U)) { goto L_0ea5; }
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    data_seg = (uint16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x110e)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (cur_val)) { goto L_0e79; }
    acc = (uint16_t)(status);
    goto L_0eb8;
L_0e79:;
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    data_seg = (uint16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x110e)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0xFFFFU)) { goto L_0ea0; }
    if ((slot_idx) != (0xFFFFU)) { goto L_0ea0; }
    acc = (uint16_t)(status);
    slot_idx = (uint16_t)(acc);
L_0ea0:;
    status = (uint16_t)((status) + 1U);
    goto L_0e53;
L_0ea5:;
    if ((slot_idx) == (0xFFFFU)) { goto L_0eb3; }
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)(0U - (acc));
    acc = (uint16_t)((acc) - 1U);
    goto L_0eb8;
L_0eb3:;
    acc = rom_fatal_trap(0U);
L_0eb8:;
    return acc;
}

/* ============================================================================
 * C7BF:0EBE (phys 0xC8AAE..0xC8ACD, size=32B)
 * Waveform acquisition pub/sub router: set_state
 * ============================================================================ */
uint16_t wfm_router_set_state(void)
{
    uint16_t acc = 0U;
    acc = rom_ipc_queue_create_b(2U, 0x47U, 0x1U);
    mem_wr16(0x2822U, 0x0000U, (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * C7BF:0EDE (phys 0xC8ACE..0xC8AED, size=32B)
 * Waveform acquisition pub/sub router: set_state
 * ============================================================================ */
uint16_t wfm_router_set_state_2(void)
{
    uint16_t acc = 0U;
    acc = rom_ipc_queue_create_b(2U, 0x46U, 0x1U);
    mem_wr16(0x2822U, 0x0002U, (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * C7BF:0EFE (phys 0xC8AEE..0xC8C19, size=300B)
 * Initialize waveform acquisition pub/sub router table and mutex
 * ============================================================================ */
void wfm_router_init(void)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0xC7BFU;
    (void)data_reg;
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x2822U, 0x0000U));
    mem_wr16(0x2822U, 0x0004U, (uint16_t)(0x1U));
    status = (uint16_t)(0x0U);
L_0f23:;
    if ((int16_t)(status) < (int16_t)(0x14U)) { goto L_0f2c; }
    goto L_1015;
L_0f2c:;
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    data_seg = (uint16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x110e)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0xFFFFU));
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0xF000U));
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(0x0U));
    slot_idx = (uint16_t)(0x0U);
L_0f71:;
    if ((int16_t)(slot_idx) >= (int16_t)(0x4U)) { goto L_0ff6; }
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    src_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(slot_idx);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    data_seg = (uint16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x110e)));
    dst_reg = (uint16_t)((dst_reg) + (src_reg));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(0xF000U));
    src_reg = (uint16_t)(slot_idx);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    src_reg = (uint16_t)(((uint16_t)(src_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    dst_reg = (uint16_t)((dst_reg) + (src_reg));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(0x0U));
    src_reg = (uint16_t)(slot_idx);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    src_reg = (uint16_t)(((uint16_t)(src_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    dst_reg = (uint16_t)((dst_reg) + (src_reg));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(0x0U));
    src_reg = (uint16_t)(slot_idx);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    src_reg = (uint16_t)(((uint16_t)(src_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    dst_reg = (uint16_t)((dst_reg) + (src_reg));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(0xFFFFU));
    slot_idx = (uint16_t)((slot_idx) + 1U);
    goto L_0f71;
L_0ff6:;
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x1110))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC7BFU, (uint16_t)(0x110c))));
    data_seg = (uint16_t)(mem_rd16(0xC7BFU, (uint16_t)(0x110e)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x26), (uint16_t)(0x0U));
    status = (uint16_t)((status) + 1U);
    goto L_0f23;
L_1015:;
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x2822U, 0x0002U));
    return;
}

/* ============================================================================
 * C7BF:102A (phys 0xC8C1A..0xC8C6C, size=83B)
 * Waveform acquisition pub/sub router: ipc_send
 * ============================================================================ */
uint16_t wfm_router_ipc_send_2(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC7BFU;
    acc = (uint16_t)(mem_rd16(0x2822U, 0x0004U));
    if ((acc) != (0x1U)) { goto L_1052; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = wfm_router_process(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)), mem_rd16(data_seg, (uint16_t)(dst_reg + 6)), 0x1U);
    goto L_1079;
L_1052:;
    if ((mem_rd16(0x2822U, 0x0004U)) != (0x0U)) { goto L_1079; }
    acc = rom_ipc_send(5U, mem_rd16(0x264BU, 0x0010U), wfm_id, buf_off, 0x8U, 0x1U);
L_1079:;
    return acc;
}

/* ============================================================================
 * C7BF:107D (phys 0xC8C6D..0xC8CCC, size=96B)
 * Waveform acquisition pub/sub router: process
 * ============================================================================ */
uint16_t wfm_router_process_2(uint16_t wfm_id)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)wfm_id; (void)cur_val;
    cur_val = (uint16_t)(0x0U);
L_108a:;
    acc = math_dep_find_stream(0x7U, frame_bp + 0xa, 0x1130U, frame_bp - 6, 0x1130U);
    src_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_10d5; }
    acc = param_math_dep_get(src_reg, 0x1U, frame_bp - 4, 0x1130U);
    if ((slot_idx) != (0x0U)) { goto L_108a; }
    acc = param_math_dep_get(src_reg, 0x2U, frame_bp - 2, 0x1130U);
    acc = (uint16_t)(status);
    goto L_10d7;
L_10d5:;
    acc = (uint16_t)(src_reg);
L_10d7:;
    return acc;
}

/* ============================================================================
 * C7BF:10DD (phys 0xC8CCD..0xC8CF6, size=42B)
 * Waveform acquisition pub/sub router: ipc_send
 * ============================================================================ */
uint16_t wfm_router_ipc_send_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t acc = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    acc = rom_ipc_send(5U, wfm_id, buf_off, buf_seg, 0x6U, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_1103; }
    acc = rom_fatal_trap(0U);
L_1103:;
    return acc;
}

/* ============================================================================
 * C8D2:0000 (phys 0xC8D20..0xC9168, size=1097B)
 * Waveform stream delivery manager: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t wfm_stream_dispatch(uint16_t wfm_id)
{
    uint16_t attr_val = 0U;
    uint16_t cfg_word = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t entry_id = 0U;
    uint16_t err_code = 0U;
    uint16_t flags = 0U;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t mask_bits = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t src_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC8D2U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)cfg_word; (void)chan_idx; (void)entry_id; (void)flags; (void)mask_bits; (void)rec_seg; (void)src_idx; (void)fp_tmp;
    acc = param_channel_cfg_get(wfm_id, 0x1U, frame_bp - 4, 0x1130U);
    acc = param_trace_desc_get(wfm_id, 0x27U, mem_rd16(0xC8D2U, (uint16_t)(0xc28)), mem_rd16(0xC8D2U, (uint16_t)(0xc2a)));
    acc = param_trace_desc_get(wfm_id, 0x2DU, frame_bp - 0x28, 0x1130U);
    if ((rec_off) != (0x0U)) { goto L_0052; }
    goto L_01f5;
L_0052:;
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC8D2U, (uint16_t)(0xc30))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xC8D2U, (uint16_t)(0xc2c))));
    data_reg = (uint16_t)(mem_rd16(0xC8D2U, (uint16_t)(0xc2e)));
    chan_idx = (uint16_t)(acc);
    rec_seg = (uint16_t)(data_reg);
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x2c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x2c) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg)));
    if ((uint16_t)(acc) <= (uint16_t)(0x4U)) { goto L_0077; }
    goto L_0425;
L_0077:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_008a;
    case 1U: goto L_00d0;
    case 2U: goto L_0112;
    case 3U: goto L_0141;
    case 4U: goto L_019f;
    default: break;
    }
L_008a:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x2c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x2c) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + 6)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + 8)));
    fp_val = (double)(acc);
    cfg_word = (uint16_t)(data_reg);
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3a) + 2U));
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x2c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x2c) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + 2)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + 4)));
    entry_id = (uint16_t)(acc);
    err_code = (uint16_t)(data_reg);
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x36)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x36) + 2U));
    acc = dsp_fir_init_fields(mem_rd16(0x2855U, 0x018AU), slot_idx, status, mem_rd16(data_seg, (uint16_t)(base_reg)), mem_rd16(data_seg, (uint16_t)(base_reg + 2)), mem_rd16(data_seg, (uint16_t)(base_reg)), mem_rd16(data_seg, (uint16_t)(base_reg + 2)));
L_00ca:;
    goto L_0425;
L_00d0:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x2c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x2c) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + 6)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + 8)));
    fp_val = (double)(acc);
    cfg_word = (uint16_t)(data_reg);
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3a) + 2U));
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x2c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x2c) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + 2)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + 4)));
    entry_id = (uint16_t)(acc);
    err_code = (uint16_t)(data_reg);
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x36)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x36) + 2U));
    acc = dsp_fir_init_fields_2(mem_rd16(0x2855U, 0x018AU), slot_idx, status, mem_rd16(data_seg, (uint16_t)(base_reg)), mem_rd16(data_seg, (uint16_t)(base_reg + 2)), mem_rd16(data_seg, (uint16_t)(base_reg)), mem_rd16(data_seg, (uint16_t)(base_reg + 2)));
    goto L_00ca;
L_0112:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x2c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x2c) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + 2)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + 4)));
    entry_id = (uint16_t)(acc);
    err_code = (uint16_t)(data_reg);
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x36)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x36) + 2U));
    acc = dsp_fir_eval(mem_rd16(0x2855U, 0x018AU), slot_idx, status, mem_rd16(data_seg, (uint16_t)(base_reg)), mem_rd16(data_seg, (uint16_t)(base_reg + 2)));
L_013b:;
    goto L_0425;
L_0141:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x2c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x2c) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + 0xa)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + 0xc)));
    entry_id = (uint16_t)(acc);
    err_code = (uint16_t)(data_reg);
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x36)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x36) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + 2)));
    if ((acc) != (0x1U)) { goto L_0174; }
    acc = rom_sub_F7DA_0028(4U, slot_idx, status, mem_rd16(0x2855U, 0x018AU), 0x8000U);
L_0174:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x2c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x2c) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + 2)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + 4)));
    entry_id = (uint16_t)(acc);
    err_code = (uint16_t)(data_reg);
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x36)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x36) + 2U));
    acc = dsp_fir_eval_3(mem_rd16(0x2855U, 0x018AU), slot_idx, status, mem_rd16(data_seg, (uint16_t)(base_reg)), mem_rd16(data_seg, (uint16_t)(base_reg + 2)));
    goto L_013b;
L_019f:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x2c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x2c) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + 0xa)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + 0xc)));
    src_idx = (uint16_t)(acc);
    mask_bits = (uint16_t)(data_reg);
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3e) + 2U));
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x2c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x2c) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + 0xa)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + 0xc)));
    fp_val = (double)(acc);
    cfg_word = (uint16_t)(data_reg);
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3a) + 2U));
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x2c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x2c) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + 2)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + 4)));
    entry_id = (uint16_t)(acc);
    err_code = (uint16_t)(data_reg);
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x36)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x36) + 2U));
    acc = dsp_fir_eval_2(mem_rd16(0x2855U, 0x018AU), slot_idx, status, mem_rd16(data_seg, (uint16_t)(base_reg)), mem_rd16(data_seg, (uint16_t)(base_reg + 2)), mem_rd16(data_seg, (uint16_t)(base_reg + 2)), mem_rd16(data_seg, (uint16_t)(base_reg + 4)), 0U);
    goto L_00ca;
L_01f5:;
    acc = (uint16_t)(mem_rd16(0x2855U, 0x018AU));
    cur_val = (uint16_t)(acc);
    base_reg = (uint16_t)(0x018EU);
    data_seg = 0x2855U;
    acc = (uint16_t)(wfm_id);
    mem_wr16(0x2855U, 0x018EU, (uint16_t)(acc));
    acc = param_trace_desc_get(wfm_id, 0x1U, frame_bp - 0x2e, 0x1130U);
    acc = param_wfm_attr_get(wfm_id, 0x8U, frame_bp - 0x30, 0x1130U);
    if ((range_lo) != (0x3U)) { goto L_026a; }
    acc = param_trace_state_get(wfm_id, 0x3U, frame_bp - 0x32, 0x1130U);
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x1FU, 0x3U, range_hi, mem_rd16(0xC8D2U, (uint16_t)(0xc36))); /* param_db_get */
    goto L_027d;
L_026a:;
    acc = wfm_stream_fpu_calc_2(wfm_id);
    base_reg = (uint16_t)(0x0192U);
    data_seg = 0x2855U;
    mem_fpu_wr64(0x2855U, 0x0192U, (fp_acc));
L_027d:;
    base_reg = (uint16_t)(0x0192U);
    data_seg = 0x2855U;
    fp_acc = mem_fpu_rd64(0x2855U, 0x0192U);
    fp_val = (mem_fpu_rd64(0x2855U, 0x0192U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xC8D2U, (uint16_t)(0xc3e)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xC8D2U, (uint16_t)(0xc3e))) * fp_val);
    base_reg = (uint16_t)(0x019AU);
    data_seg = 0x2855U;
    mem_fpu_wr64(0x2855U, 0x019AU, (fp_acc));
    acc = trig_route_fpu_calc_3(wfm_id);
    dst_reg = (uint16_t)((dst_reg) - (dst_reg));
    acc = param_trace_desc_get(wfm_id, 0xEU, mem_rd16(0xC8D2U, (uint16_t)(0xc46)), mem_rd16(0xC8D2U, (uint16_t)(0xc48)));
    acc = (uint16_t)(dst_reg);
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (slot_idx));
    data_reg = (uint16_t)(status);
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(data_reg);
    acc = (uint16_t)(mem_rd16(0x2855U, 0x018EU));
    err_code = (uint16_t)(acc);
    base_reg = (uint16_t)(err_code);
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x1U) & 15U)));
    base_reg = (uint16_t)((base_reg) + (mem_rd16(0xC8D2U, (uint16_t)(0xc4a))));
    data_seg = (uint16_t)(mem_rd16(0xC8D2U, (uint16_t)(0xc4c)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + 2)));
    attr_val = (uint16_t)(acc);
    step_cnt = (uint16_t)(data_reg);
    acc = (uint16_t)(mode_val);
    if ((uint16_t)(acc) <= (uint16_t)(0x3U)) { goto L_0302; }
    goto L_0425;
L_0302:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0313;
    case 1U: goto L_0358;
    case 2U: goto L_0425;
    case 3U: goto L_0313;
    default: break;
    }
L_0313:;
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_0315:;
    if ((int16_t)(src_reg) < (int16_t)(cur_val)) { goto L_031d; }
    goto L_0425;
L_031d:;
    acc = (uint16_t)(limit_val);
    data_reg = (uint16_t)(tmp_val);
    limit_val = (uint16_t)((limit_val) + (0x2U));
    entry_id = (uint16_t)(acc);
    err_code = (uint16_t)(data_reg);
    acc = wfm_stream_dispatch_2(mem_rd16(0xC8D2U, (uint16_t)(0xc4e)), mem_rd16(0xC8D2U, (uint16_t)(0xc50)), mem_rd16(0xC8D2U, (uint16_t)(0xc52)), mem_rd16(0xC8D2U, (uint16_t)(0xc54)), attr_val, step_cnt, src_reg);
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x36)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x36) + 2U));
    mem_wr16(data_seg, (uint16_t)(base_reg), (uint16_t)(acc));
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0315;
L_0358:;
    mem_wr16(0x2855U, 0x0218U, (uint16_t)(0x0U));
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_0363:;
    if ((int16_t)(src_reg) < (int16_t)(cur_val)) { goto L_036b; }
    goto L_0425;
L_036b:;
    acc = (uint16_t)(mem_rd16(0x2855U, 0x0218U));
    mem_wr16(0x2855U, 0x0218U, (uint16_t)((mem_rd16(0x2855U, 0x0218U)) + 1U));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (slot_idx));
    data_reg = (uint16_t)(status);
    cfg_word = (uint16_t)(acc);
    entry_id = (uint16_t)(data_reg);
    cnt_reg = (uint16_t)(mem_rd16(0x2855U, 0x018EU));
    acc = (uint16_t)(cnt_reg);
    err_code = (uint16_t)(acc);
    base_reg = (uint16_t)(err_code);
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x1U) & 15U)));
    base_reg = (uint16_t)((base_reg) + (mem_rd16(0xC8D2U, (uint16_t)(0xc5a))));
    data_seg = (uint16_t)(mem_rd16(0xC8D2U, (uint16_t)(0xc5c)));
    acc = wfm_stream_dispatch_2(mem_rd16(0xC8D2U, (uint16_t)(0xc4e)), mem_rd16(0xC8D2U, (uint16_t)(0xc50)), mem_rd16(0xC8D2U, (uint16_t)(0xc52)), mem_rd16(0xC8D2U, (uint16_t)(0xc54)), mem_rd16(data_seg, (uint16_t)(base_reg)), mem_rd16(data_seg, (uint16_t)(base_reg + 2)), src_reg);
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x38)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x38) + 2U));
    mem_wr16(data_seg, (uint16_t)(base_reg), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(0x2855U, 0x0218U));
    mem_wr16(0x2855U, 0x0218U, (uint16_t)((mem_rd16(0x2855U, 0x0218U)) + 1U));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (slot_idx));
    data_reg = (uint16_t)(status);
    cfg_word = (uint16_t)(acc);
    entry_id = (uint16_t)(data_reg);
    cnt_reg = (uint16_t)(mem_rd16(0x2855U, 0x018EU));
    acc = (uint16_t)(cnt_reg);
    err_code = (uint16_t)(acc);
    base_reg = (uint16_t)(err_code);
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x1U) & 15U)));
    base_reg = (uint16_t)((base_reg) + (mem_rd16(0xC8D2U, (uint16_t)(0xc4a))));
    data_seg = (uint16_t)(mem_rd16(0xC8D2U, (uint16_t)(0xc4c)));
    acc = wfm_stream_dispatch_2(mem_rd16(0xC8D2U, (uint16_t)(0xc4e)), mem_rd16(0xC8D2U, (uint16_t)(0xc50)), mem_rd16(0xC8D2U, (uint16_t)(0xc52)), mem_rd16(0xC8D2U, (uint16_t)(0xc54)), mem_rd16(data_seg, (uint16_t)(base_reg)), mem_rd16(data_seg, (uint16_t)(base_reg + 2)), src_reg);
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x38)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x38) + 2U));
    mem_wr16(data_seg, (uint16_t)(base_reg), (uint16_t)(acc));
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0363;
L_0425:;
    acc = call_bank1_api(0xCAD3U, 0x0987U, 0U, 0U, 0U, 0U); /* wfm_sched_advance */
    flags = (uint16_t)(0x1U);
    acc = param_wfm_attr_set(wfm_id, 0xAU, frame_bp - 0x26, 0x1130U);
    return acc;
}

/* ============================================================================
 * C8D2:0449 (phys 0xC9169..0xC94C8, size=864B)
 * Waveform stream delivery manager: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t wfm_stream_dispatch_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags)
{
    uint16_t attr_val = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC8D2U, ext_seg = 0xC8D2U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)cur_val; (void)limit_val; (void)status; (void)step_cnt; (void)tmp_val; (void)fp_tmp;
    attr_val = (uint16_t)(0x0U);
L_0456:;
    acc = (uint16_t)(scale_idx);
    acc = (uint16_t)((acc) | (mode));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0461; }
    goto L_079e;
L_0461:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((uint16_t)(acc) <= (uint16_t)(0x11U)) { goto L_046e; }
    goto L_078c;
L_046e:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_049b;
    case 1U: goto L_04b0;
    case 2U: goto L_04c1;
    case 3U: goto L_04ce;
    case 4U: goto L_04e2;
    case 5U: goto L_04f2;
    case 6U: goto L_04fd;
    case 7U: goto L_050d;
    case 8U: goto L_06c2;
    case 9U: goto L_06e0;
    case 10U: goto L_051d;
    case 11U: goto L_0530;
    case 12U: goto L_075b;
    case 13U: goto L_0778;
    case 14U: goto L_0545;
    case 15U: goto L_05ca;
    case 16U: goto L_06fe;
    case 17U: goto L_0635;
    default: break;
    }
L_049b:;
    wfm_id = (uint16_t)((wfm_id) - (0x2U));
    acc = dsp_acc_eval(wfm_id, buf_off);
L_04aa:;
    goto L_078c;
L_04b0:;
    wfm_id = (uint16_t)((wfm_id) - (0x2U));
    acc = dsp_acc_eval_2(wfm_id, buf_off);
    goto L_04aa;
L_04c1:;
    acc = dsp_acc_get_state(wfm_id, buf_off);
    goto L_04aa;
L_04ce:;
    buf_seg = (uint16_t)((buf_seg) - (0x4U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 4)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 4))) + mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))));
L_04dc:;
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (fp_acc));
    goto L_078c;
L_04e2:;
    buf_seg = (uint16_t)((buf_seg) - (0x4U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 4)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))) - mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 4))));
    goto L_04dc;
L_04f2:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    fp_acc = -(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))));
    goto L_04dc;
L_04fd:;
    buf_seg = (uint16_t)((buf_seg) - (0x4U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 4)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 4))) * mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))));
    goto L_04dc;
L_050d:;
    buf_seg = (uint16_t)((buf_seg) - (0x4U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 4)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))) / mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 4))));
    goto L_04dc;
L_051d:;
    buf_seg = (uint16_t)((buf_seg) + (0x4U));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg + 2) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
L_052b:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    goto L_04dc;
L_0530:;
    wfm_id = (uint16_t)((wfm_id) + (0x2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    src_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    ext_seg = mem_rd16(data_seg, (uint16_t)((dst_reg + 2) + 2U));
L_053a:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_078c;
L_0545:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    buf_seg = (uint16_t)((buf_seg) + (0x4U));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x20)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg + 0x20) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0x1U)) { goto L_0592; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    base_reg = (uint16_t)(slot_idx);
    src_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + 0x1a)));
    ext_seg = mem_rd16(data_seg, (uint16_t)((base_reg + 0x1a) + 2U));
    dst_reg = (uint16_t)(flags);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(ext_seg, (uint16_t)(src_reg))));
    data_seg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)));
L_0586:;
    acc = boxcar_fpu_scale(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0U, 0U, 0U, 0U);
    goto L_052b;
L_0592:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x1a)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg + 0x1a) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    rec_seg = (uint16_t)(acc);
    rec_off = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    src_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x20)));
    ext_seg = mem_rd16(data_seg, (uint16_t)((dst_reg + 0x20) + 2U));
    acc = (uint16_t)(flags);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (rec_seg));
    data_seg = (uint16_t)(rec_off);
    goto L_0586;
L_05ca:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    wfm_id = (uint16_t)((wfm_id) + (0x2U));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x20)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg + 0x20) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0x1U)) { goto L_0607; }
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x1a)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg + 0x1a) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    rec_seg = (uint16_t)(acc);
    rec_off = (uint16_t)(data_reg);
    src_reg = (uint16_t)(flags);
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)((src_reg) + (acc));
    ext_seg = (uint16_t)(rec_off);
    goto L_053a;
L_0607:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x1a)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg + 0x1a) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    chan_idx = (uint16_t)(acc);
    rec_seg = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x20)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg + 0x20) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    rec_off = (uint16_t)(acc);
    acc = (uint16_t)(flags);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(rec_off); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    src_reg = (uint16_t)(acc);
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)((src_reg) + (chan_idx));
    ext_seg = (uint16_t)(rec_seg);
    goto L_053a;
L_0635:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    step_cnt = (uint16_t)(acc);
    limit_val = (uint16_t)(data_reg);
    acc = (uint16_t)(wfm_id);
    data_reg = (uint16_t)(buf_off);
    mem_wr16(0x2855U, 0x0186U, (uint16_t)(acc));
    mem_wr16(0x2855U, 0x0188U, (uint16_t)(data_reg));
    acc = (uint16_t)(buf_seg);
    data_reg = (uint16_t)(sample_cnt);
    mem_wr16(0x2855U, 0x0100U, (uint16_t)(acc));
    mem_wr16(0x2855U, 0x0102U, (uint16_t)(data_reg));
    acc = (uint16_t)(scale_idx);
    data_reg = (uint16_t)(mode);
    mem_wr16(0x2855U, 0x01A2U, (uint16_t)(acc));
    mem_wr16(0x2855U, 0x01A4U, (uint16_t)(data_reg));
    dst_reg = (uint16_t)(0x018CU);
    data_seg = 0x2855U;
    acc = (uint16_t)(flags);
    mem_wr16(0x2855U, 0x018CU, (uint16_t)(acc));
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xc)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xc) + 2U));
    acc = call_far_rom(0xC8D2U, (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg + 8))), acc, 0U);
    acc = (uint16_t)(mem_rd16(0x2855U, 0x0186U));
    data_reg = (uint16_t)(mem_rd16(0x2855U, 0x0188U));
    wfm_id = (uint16_t)(acc);
    buf_off = (uint16_t)(data_reg);
    acc = (uint16_t)(mem_rd16(0x2855U, 0x0100U));
    data_reg = (uint16_t)(mem_rd16(0x2855U, 0x0102U));
    buf_seg = (uint16_t)(acc);
    sample_cnt = (uint16_t)(data_reg);
    acc = (uint16_t)(mem_rd16(0x2855U, 0x01A2U));
    data_reg = (uint16_t)(mem_rd16(0x2855U, 0x01A4U));
    scale_idx = (uint16_t)(acc);
    mode = (uint16_t)(data_reg);
    acc = (uint16_t)(mem_rd16(0x2855U, 0x018CU));
    flags = (uint16_t)(acc);
    goto L_078c;
L_06c2:;
    buf_seg = (uint16_t)((buf_seg) + (0x4U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = dsp_scale_fpu_calc(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (fp_acc));
    wfm_id = (uint16_t)((wfm_id) - (0x2U));
    goto L_078c;
L_06e0:;
    wfm_id = (uint16_t)((wfm_id) + (0x2U));
    acc = dsp_scale_fpu_calc_2(buf_seg, sample_cnt);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
L_06f7:;
    buf_seg = (uint16_t)((buf_seg) - (0x4U));
    goto L_078c;
L_06fe:;
    wfm_id = (uint16_t)((wfm_id) + (0x2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = boxcar_fpu_scale_2(buf_seg, sample_cnt, mem_rd16(data_seg, (uint16_t)(dst_reg + 4)), mem_rd16(data_seg, (uint16_t)(dst_reg + 6)), mem_rd16(data_seg, (uint16_t)(dst_reg)), mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    if ((mem_rd16(0x2855U, 0x01A6U)) != (0x0U)) { goto L_06f7; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = dsp_scale_fpu_compare(buf_seg, sample_cnt, mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10)), mem_rd16(data_seg, (uint16_t)(dst_reg + 0x12)), mem_rd16(data_seg, (uint16_t)(dst_reg + 0x14)), mem_rd16(data_seg, (uint16_t)(dst_reg + 0x16)));
    goto L_06f7;
L_075b:;
    if ((attr_val) == (0x0U)) { goto L_0766; }
L_0761:;
    attr_val = (uint16_t)((attr_val) + 1U);
    goto L_078c;
L_0766:;
    acc = (uint16_t)(mem_rd16(0x2855U, 0x018AU));
    acc = (uint16_t)((acc) - 1U);
    if ((int16_t)(acc) <= (int16_t)(flags)) { goto L_0761; }
    flags = (uint16_t)((flags) + 1U);
    goto L_078c;
L_0778:;
    if ((attr_val) != (0x0U)) { goto L_0789; }
    if ((int16_t)(flags) <= (int16_t)(0x0U)) { goto L_0789; }
    flags = (uint16_t)((flags) - 1U);
    goto L_078c;
L_0789:;
    attr_val = (uint16_t)((attr_val) - 1U);
L_078c:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    scale_idx = (uint16_t)(acc);
    mode = (uint16_t)(data_reg);
    goto L_0456;
L_079e:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    return acc;
}

/* ============================================================================
 * C8D2:07A9 (phys 0xC94C9..0xC9541, size=121B)
 * Waveform stream delivery manager: process
 * ============================================================================ */
uint16_t wfm_stream_process(uint16_t wfm_id)
{
    uint16_t acc = 0U, dst_reg = 0U, data_seg = 0xC8D2U;
    dst_reg = (uint16_t)(wfm_id);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC8D2U, (uint16_t)(0xc4a))));
    data_seg = (uint16_t)(mem_rd16(0xC8D2U, (uint16_t)(0xc4c)));
    acc = wfm_stream_eval(mem_rd16(data_seg, (uint16_t)(dst_reg)), mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    dst_reg = (uint16_t)(wfm_id);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC8D2U, (uint16_t)(0xc4a))));
    data_seg = (uint16_t)(mem_rd16(0xC8D2U, (uint16_t)(0xc4c)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x0U));
    dst_reg = (uint16_t)(wfm_id);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC8D2U, (uint16_t)(0xc5a))));
    data_seg = (uint16_t)(mem_rd16(0xC8D2U, (uint16_t)(0xc5c)));
    acc = wfm_stream_eval(mem_rd16(data_seg, (uint16_t)(dst_reg)), mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    dst_reg = (uint16_t)(wfm_id);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC8D2U, (uint16_t)(0xc5a))));
    data_seg = (uint16_t)(mem_rd16(0xC8D2U, (uint16_t)(0xc5c)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x0U));
    return acc;
}

/* ============================================================================
 * C8D2:0822 (phys 0xC9542..0xC9597, size=86B)
 * Waveform stream delivery manager: eval
 * ============================================================================ */
uint16_t wfm_stream_eval(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC8D2U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
L_082a:;
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) | (buf_off));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0872; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((int16_t)(acc) < (int16_t)(0xEU)) { goto L_0856; }
    acc = rom_sub_F0BB_032A(2U, mem_rd16(data_seg, (uint16_t)(dst_reg + 2)), mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
L_0856:;
    acc = rom_sub_F0BB_032A(2U, wfm_id, buf_off);
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    wfm_id = (uint16_t)(acc);
    buf_off = (uint16_t)(data_reg);
    goto L_082a;
L_0872:;
    return acc;
}

/* ============================================================================
 * C8D2:0878 (phys 0xC9598..0xC9665, size=206B)
 * Waveform stream delivery manager: process
 * ============================================================================ */
uint16_t wfm_stream_process_2(uint16_t wfm_id)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC8D2U, ext_seg = 0xC8D2U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)wfm_id; (void)slot_idx;
    slot_idx = (uint16_t)(0x0U);
L_0885:;
    acc = trig_src_dispatch(0xAU, frame_bp + 0xa, 0x1130U, frame_bp - 4, 0x1130U);
    src_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_08a4; }
    goto L_0940;
L_08a4:;
    acc = param_trig_source_get(src_reg, 0x1U, frame_bp - 0xc, 0x1130U);
    if ((limit_val) != (0x9U)) { goto L_0885; }
    acc = param_trig_source_get(src_reg, 0x4U, frame_bp - 0xa, 0x1130U);
    acc = param_trig_source_get(src_reg, 0x2U, frame_bp - 2, 0x1130U);
    if ((status) == (0x1U)) { goto L_08ec; }
    if ((status) != (0xCU)) { goto L_091a; }
L_08ec:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    if ((int16_t)(acc) >= (int16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)))) { goto L_08ff; }
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 2))) + 1U));
    goto L_0902;
L_08ff:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
L_0902:;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    cur_val = (uint16_t)(acc);
    acc = rom_sub_F7F8_0018(0U);
    { int16_t divisor = (int16_t)(cur_val); if (divisor != 0) { int32_t numer = ((int32_t)(int16_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(data_reg));
    goto L_0885;
L_091a:;
    if ((status) == (0x3U)) { goto L_0929; }
    if ((status) == (0xDU)) { goto L_0929; }
    goto L_0885;
L_0929:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    if ((int16_t)(acc) < (int16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)))) { goto L_093a; }
    goto L_0885;
L_093a:;
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 2))) + 1U));
    goto L_0885;
L_0940:;
    return acc;
}

/* ============================================================================
 * C8D2:0946 (phys 0xC9666..0xC97C6, size=353B)
 * Waveform stream delivery manager: dispatch (jump-table dispatch)
 * ============================================================================ */
uint16_t wfm_stream_dispatch_3(uint16_t wfm_id)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC8D2U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)slot_idx;
    slot_idx = (uint16_t)(0x0U);
L_0953:;
    acc = trig_src_dispatch(0xAU, frame_bp + 0xa, 0x1130U, frame_bp - 4, 0x1130U);
    src_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_0972; }
    goto L_0aa1;
L_0972:;
    acc = param_trig_source_get(src_reg, 0x1U, frame_bp - 0x12, 0x1130U);
    if ((flags) != (0x9U)) { goto L_0953; }
    acc = param_trig_source_get(src_reg, 0x2U, frame_bp - 2, 0x1130U);
    acc = param_trig_source_get(src_reg, 0x4U, frame_bp - 0xa, 0x1130U);
    acc = param_trig_source_get(src_reg, 0x3U, frame_bp - 0xe, 0x1130U);
    acc = param_trace_desc_get(wfm_id, 0x27U, frame_bp - 0x10, 0x1130U);
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) - 1U);
    if ((uint16_t)(acc) > (uint16_t)(0xCU)) { goto L_0a46; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0a00;
    case 1U: goto L_0a46;
    case 2U: goto L_0a23;
    case 3U: goto L_0a46;
    case 4U: goto L_0a3e;
    case 5U: goto L_0a46;
    case 6U: goto L_0a46;
    case 7U: goto L_0a46;
    case 8U: goto L_0a46;
    case 9U: goto L_0a46;
    case 10U: goto L_0a46;
    case 11U: goto L_0a00;
    case 12U: goto L_0a23;
    default: break;
    }
L_0a00:;
    acc = wfm_stream_process_3(wfm_id, 0xBU, 0x1U, tmp_val, cur_val);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(0x0U));
    goto L_0a46;
L_0a23:;
    acc = wfm_stream_process_3(wfm_id, 0xCU, 0x7U, tmp_val, cur_val);
    goto L_0a46;
L_0a3e:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(0x0U));
L_0a46:;
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) - 1U);
    if ((uint16_t)(acc) <= (uint16_t)(0xCU)) { goto L_0a52; }
    goto L_0953;
L_0a52:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0a75;
    case 1U: goto L_0953;
    case 2U: goto L_0a75;
    case 3U: goto L_0953;
    case 4U: goto L_0953;
    case 5U: goto L_0953;
    case 6U: goto L_0953;
    case 7U: goto L_0953;
    case 8U: goto L_0953;
    case 9U: goto L_0953;
    case 10U: goto L_0953;
    case 11U: goto L_0a89;
    case 12U: goto L_0a89;
    default: break;
    }
L_0a75:;
    acc = wfm_stream_fpu_calc(step_cnt, limit_val, attr_val);
    goto L_0953;
L_0a89:;
    acc = rom_sub_F7DA_0028(4U, step_cnt, limit_val, attr_val, 0x8000U);
    goto L_0953;
L_0aa1:;
    return acc;
}

/* ============================================================================
 * C8D2:0AA7 (phys 0xC97C7..0xC9809, size=67B)
 * Waveform stream delivery manager: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t wfm_stream_fpu_calc(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC8D2U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)slot_idx; (void)status; (void)fp_acc; (void)fp_tmp;
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_0ab1:;
    if ((int16_t)(src_reg) >= (int16_t)(buf_seg)) { goto L_0ae4; }
    acc = (uint16_t)(wfm_id);
    data_reg = (uint16_t)(buf_off);
    wfm_id = (uint16_t)((wfm_id) + (0x4U));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    fp_acc = mem_fpu_rd32_bits(mem_rd32(0xC8D2U, (uint16_t)(0xc6e)));
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F9CA_00C9(0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0ab1;
L_0ae4:;
    return acc;
}

/* ============================================================================
 * C8D2:0AEA (phys 0xC980A..0xC984B, size=66B)
 * Waveform stream delivery manager: process
 * ============================================================================ */
uint16_t wfm_stream_process_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC8D2U;
    (void)sample_cnt; (void)scale_idx;
    acc = param_math_expr_get(0U, buf_off, frame_bp - 2, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    acc = (uint16_t)(status);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = param_timebase_set(wfm_id, buf_seg, frame_bp - 2, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x1U));
    return acc;
}

/* ============================================================================
 * C8D2:0B2C (phys 0xC984C..0xC98C6, size=123B)
 * Waveform stream delivery manager: process
 * ============================================================================ */
uint16_t wfm_stream_process_4(uint16_t wfm_id)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC8D2U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)wfm_id; (void)slot_idx;
    slot_idx = (uint16_t)(0x0U);
L_0b39:;
    acc = trig_src_dispatch(0xAU, frame_bp + 0xa, 0x1130U, frame_bp - 4, 0x1130U);
    src_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_0ba1; }
    acc = param_trig_source_get(src_reg, 0x1U, frame_bp - 0xa, 0x1130U);
    if ((tmp_val) != (0x9U)) { goto L_0b39; }
    acc = param_trig_source_get(src_reg, 0x2U, frame_bp - 2, 0x1130U);
    if ((status) != (0x5U)) { goto L_0b39; }
    acc = param_trig_source_get(src_reg, 0x4U, frame_bp - 8, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(0x0U));
    goto L_0b39;
L_0ba1:;
    return acc;
}

/* ============================================================================
 * C8D2:0BA7 (phys 0xC98C7..0xC9946, size=128B)
 * Waveform stream delivery manager: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t wfm_stream_fpu_calc_2(uint16_t wfm_id)
{
    uint16_t cur_val = 0U;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)wfm_id; (void)status; (void)fp_acc; (void)fp_tmp;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xC8D2U, (uint16_t)(0xc72)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(0xC8D2U, (uint16_t)(0xc72))));
    status = (uint16_t)(0x0U);
L_0bbe:;
    acc = math_dep_find_stream(0x7U, frame_bp + 0xa, 0x1130U, frame_bp - 2, 0x1130U);
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_0c1d; }
    acc = param_math_dep_get(slot_idx, 0x1U, frame_bp - 8, 0x1130U);
    if ((tmp_val) != (0x1U)) { goto L_0bbe; }
    acc = param_math_dep_get(slot_idx, 0x2U, frame_bp - 6, 0x1130U);
    acc = param_wfm_store_get(cur_val, 0xFU, frame_bp - 0x10, 0x1130U);
L_0c1d:;
    fp_acc = fp_val;
    return acc;
}

/* ============================================================================
 * D035:004E (phys 0xD039E..0xD03BA, size=29B)
 * Timebase stop/sync IPC (opcode 0x53 -> 0xF00D): get_state
 * ============================================================================ */
uint16_t tbc_sync_get_state(uint16_t trig_id)
{
    uint16_t acc = 0U, frame_bp = 0U;
    (void)trig_id;
    acc = param_timebase_set(0U, 0xDU, frame_bp + 0xa, 0x1130U);
    return acc;
}

/* ============================================================================
 * D035:006B (phys 0xD03BB..0xD06CA, size=784B)
 * Timebase stop/sync IPC (opcode 0x53 -> 0xF00D): fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t tbc_sync_fpu_scale(uint16_t trig_id, uint16_t src_type)
{
    uint16_t attr_val = 0U;
    uint16_t buf_len = 0U;
    uint16_t chan_idx = 0U;
    uint16_t col_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t dst_idx = 0U;
    uint16_t entry_id = 0U;
    uint16_t err_code = 0U;
    uint16_t flags = 0U;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t hdr_word = 0U;
    uint16_t limit_val = 0U;
    uint16_t mask_bits = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t row_idx = 0U;
    uint16_t slot_idx = 0U;
    uint16_t src_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tag_val = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xD035U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_len; (void)chan_idx; (void)hdr_word; (void)range_hi; (void)tmp_val; (void)fp_tmp;
    acc = (uint16_t)(trig_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD035U, (uint16_t)(0x87c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xD035U, (uint16_t)(0x878))));
    data_reg = (uint16_t)(mem_rd16(0xD035U, (uint16_t)(0x87a)));
    buf_len = (uint16_t)(acc);
    hdr_word = (uint16_t)(data_reg);
    if ((src_type) != (0x0U)) { goto L_00a2; }
    row_idx = (uint16_t)(0x9U);
    col_idx = (uint16_t)(0xFU);
    tag_val = (uint16_t)(0x29U);
    goto L_00b1;
L_00a2:;
    row_idx = (uint16_t)(0xAU);
    col_idx = (uint16_t)(0x10U);
    tag_val = (uint16_t)(0x28U);
L_00b1:;
    slot_idx = (uint16_t)(0x0U);
    status = (uint16_t)(0x0U);
    tmp_val = (uint16_t)(0x0U);
    cur_val = (uint16_t)(0x1U);
    limit_val = (uint16_t)(0x1U);
    acc = param_trace_desc_get(trig_id, 0x20U, frame_bp - 0xc, 0x1130U);
    acc = param_wfm_attr_get(trig_id, col_idx, frame_bp - 0x34, 0x1130U);
    acc = param_trace_state_get(trig_id, 0x3U, frame_bp - 0x36, 0x1130U);
    acc = param_trace_desc_get(trig_id, 0x1U, frame_bp - 0x38, 0x1130U);
    chan_idx = (uint16_t)(0x0U);
L_011e:;
    acc = math_dep_find_stream(0x7U, frame_bp + 0xa, 0x1130U, frame_bp - 0x2a, 0x1130U);
    mode_val = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_013e; }
    goto L_0259;
L_013e:;
    acc = param_math_dep_get(mode_val, 0x1U, frame_bp - 0x32, 0x1130U);
    acc = param_math_dep_get(mode_val, row_idx, frame_bp - 0xe, 0x1130U);
    acc = param_math_dep_get(mode_val, 0x2U, frame_bp - 0x2e, 0x1130U);
    if ((err_code) != (0x0U)) { goto L_0193; }
    if ((attr_val) == (0x0U)) { goto L_0193; }
    acc = (uint16_t)(mode_val);
    range_hi = (uint16_t)(acc);
    slot_idx = (uint16_t)(0x1U);
    goto L_0259;
L_0193:;
    if ((err_code) == (0x1U)) { goto L_019c; }
    goto L_0251;
L_019c:;
    if ((attr_val) != (0x0U)) { goto L_01a5; }
    goto L_0251;
L_01a5:;
    acc = param_wfm_store_get(range_lo, 0x6U, frame_bp - 0x16, 0x1130U);
    acc = param_wfm_store_get(range_lo, 0x10U, frame_bp - 0x26, 0x1130U);
    acc = param_wfm_store_get(range_lo, 0x12U, frame_bp - 0x28, 0x1130U);
    if ((status) != (0x0U)) { goto L_020b; }
    if ((rec_seg) != (0x3U)) { goto L_01f4; }
    tmp_val = (uint16_t)(0x1U);
    goto L_0235;
L_01f4:;
    status = (uint16_t)(0x1U);
    fp_acc = (double)(int16_t)(rec_off);
    flags = (uint16_t)(int16_t)((double)(int16_t)(rec_off));
    fp_acc = fp_scale;
    fp_val = (fp_scale);
    goto L_0235;
L_020b:;
    fp_acc = (double)(int16_t)(flags);
    cmp_lhs = (((double)(int16_t)(flags)) < ((double)(int16_t)(rec_off))) ? 0U : ((((double)(int16_t)(flags)) > ((double)(int16_t)(rec_off))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0221; }
    cur_val = (uint16_t)(0x0U);
    goto L_0235;
L_0221:;
    fp_acc = fp_scale;
    cmp_lhs = ((fp_scale) < (fp_val)) ? 0U : (((fp_scale) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0235; }
    limit_val = (uint16_t)(0x0U);
L_0235:;
    if ((rec_seg) != (0x4U)) { goto L_0240; }
    cur_val = (uint16_t)(0x0U);
L_0240:;
    if ((rec_seg) == (0x5U)) { goto L_0249; }
    goto L_011e;
L_0249:;
    limit_val = (uint16_t)(0x0U);
    goto L_011e;
L_0251:;
    tmp_val = (uint16_t)(0x1U);
    goto L_011e;
L_0259:;
    if ((entry_id) == (0x2U)) { goto L_026b; }
    if ((entry_id) != (0x3U)) { goto L_0270; }
    if ((step_cnt) != (0x1U)) { goto L_0270; }
L_026b:;
    range_hi = (uint16_t)(0xFFFFU);
L_0270:;
    acc = param_trace_desc_set(trig_id, tag_val, frame_bp - 0x30, 0x1130U);
    if ((mask_bits) != (0x0U)) { goto L_0290; }
    src_idx = (uint16_t)(0x7U);
    goto L_02a4;
L_0290:;
    acc = param_trace_desc_get(trig_id, 0x1DU, frame_bp - 0x3a, 0x1130U);
L_02a4:;
    if ((entry_id) == (0x2U)) { goto L_02ad; }
    goto L_034e;
L_02ad:;
    if ((cur_val) != (0x0U)) { goto L_0305; }
    acc = param_trace_desc_get(trig_id, 0x27U, frame_bp - 0x3c, 0x1130U);
    acc = (uint16_t)(dst_idx);
    { int16_t divisor = (int16_t)(mem_rd16(0xD035U, (uint16_t)(0x87e))); if (divisor != 0) { int32_t numer = ((int32_t)(int16_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    dst_idx = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x46)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x46) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x2e), (uint16_t)(0x4U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xD035U, (uint16_t)(0x880)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x32), (mem_fpu_rd64_bits(mem_rd64(0xD035U, (uint16_t)(0x880)))));
    fp_acc = (double)(int16_t)(dst_idx);
    fp_acc = ((double)(int16_t)(dst_idx) * mem_fpu_rd64_bits(mem_rd64(0xD035U, (uint16_t)(0x888))));
    fp_offset = (fp_acc);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xD035U, (uint16_t)(0x880)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xD035U, (uint16_t)(0x880))) / fp_offset);
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x3a), (fp_acc));
L_0301:;
    acc = (uint16_t)((acc) - (acc));
    goto L_036f;
L_0305:;
    if ((limit_val) != (0x0U)) { goto L_0320; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x46)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x46) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x2e), (uint16_t)(0x5U));
    acc = (uint16_t)(src_idx);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x4a), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x4e), (uint16_t)(0x0U));
    goto L_0375;
L_0320:;
    if ((status) != (0x1U)) { goto L_0330; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x46)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x46) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x2e), (uint16_t)(0x2U));
    goto L_036c;
L_0330:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x46)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x46) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x2e), (uint16_t)(0x3U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xD035U, (uint16_t)(0x890)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x3a), (mem_fpu_rd64_bits(mem_rd64(0xD035U, (uint16_t)(0x890)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xD035U, (uint16_t)(0x880)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x32), (mem_fpu_rd64_bits(mem_rd64(0xD035U, (uint16_t)(0x880)))));
    goto L_0301;
L_034e:;
    if ((status) != (0x1U)) { goto L_0364; }
    if ((slot_idx) != (0x1U)) { goto L_0364; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x46)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x46) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x2e), (uint16_t)(0x1U));
    goto L_036c;
L_0364:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x46)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x46) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x2e), (uint16_t)(0x0U));
L_036c:;
    acc = (uint16_t)(src_idx);
L_036f:;
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x4e), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x4a), (uint16_t)(acc));
L_0375:;
    return acc;
}

/* ============================================================================
 * D035:037B (phys 0xD06CB..0xD08BC, size=498B)
 * Executive command opcode 4 handler: Timebase stop/sync IPC (opcode 0x53 -> 0xF00D) (coord)
 * ============================================================================ */
uint16_t exec_cmd_004_tbc_sync_coord(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t attr_val = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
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
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xD035U, ext_seg = 0xD035U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)msg_off; (void)msg_seg; (void)limit_val; (void)src_reg; (void)ext_seg;
    if ((mem_rd16(0x265EU, 0x006CU)) != (0x0U)) { goto L_039e; }
    mode_val = (uint16_t)(0x9U);
    range_lo = (uint16_t)(0xFU);
    range_hi = (uint16_t)(0x29U);
    goto L_03ad;
L_039e:;
    mode_val = (uint16_t)(0xAU);
    range_lo = (uint16_t)(0x10U);
    range_hi = (uint16_t)(0x28U);
L_03ad:;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    status = (uint16_t)(acc);
    limit_val = (uint16_t)(0x0U);
    acc = param_trace_desc_get(status, range_hi, frame_bp - 4, 0x1130U);
    if ((slot_idx) == (0xFFFFU)) { goto L_03db; }
    if ((slot_idx) != (0xFFFDU)) { goto L_03e2; }
L_03db:;
    slot_idx = (uint16_t)(0x0U);
    goto L_03e5;
L_03e2:;
    slot_idx = (uint16_t)((slot_idx) + 1U);
L_03e5:;
    acc = math_dep_find_stream(0x7U, frame_bp - 2, 0x1130U, frame_bp - 4, 0x1130U);
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_0475; }
    acc = param_math_dep_get(cur_val, 0x1U, frame_bp - 0x10, 0x1130U);
    acc = param_math_dep_get(cur_val, mode_val, frame_bp - 0xc, 0x1130U);
    if ((flags) != (0x0U)) { goto L_03e5; }
    if ((step_cnt) == (0x0U)) { goto L_03e5; }
    acc = param_math_dep_get(cur_val, 0x2U, frame_bp - 8, 0x1130U);
    acc = param_trace_desc_set(status, range_hi, frame_bp - 6, 0x1130U);
    acc = param_trace_desc_set(status, 0x1EU, frame_bp - 6, 0x1130U);
    limit_val = (uint16_t)(0x1U);
L_0475:;
    if ((int16_t)(cur_val) < (int16_t)(0x0U)) { goto L_047e; }
    goto L_054d;
L_047e:;
    acc = param_trace_desc_get(status, 0x20U, frame_bp - 0xe, 0x1130U);
    acc = param_wfm_attr_get(status, range_lo, frame_bp - 0x12, 0x1130U);
    if ((rec_off) == (0x2U)) { goto L_04b7; }
    if ((rec_off) != (0x3U)) { goto L_04ce; }
    if ((attr_val) != (0x1U)) { goto L_04ce; }
L_04b7:;
    cur_val = (uint16_t)(0xFFFFU);
L_04bc:;
    acc = param_trace_desc_set(status, range_hi, frame_bp - 6, 0x1130U);
    goto L_0536;
L_04ce:;
    acc = param_trace_state_get(status, 0x3U, frame_bp - 0x14, 0x1130U);
    acc = param_trace_desc_get(status, 0x1U, frame_bp - 0x16, 0x1130U);
    if ((rec_seg) != (0x1U)) { goto L_0509; }
    if ((chan_idx) == (0x1U)) { goto L_0509; }
    cur_val = (uint16_t)(0xFFFDU);
    goto L_04bc;
L_0509:;
    if ((mem_rd16(0x265EU, 0x006CU)) != (0x0U)) { goto L_0517; }
    acc = (uint16_t)((acc) - (acc));
    goto L_051a;
L_0517:;
    acc = (uint16_t)(0x1U);
L_051a:;
    acc = tbc_sync_fpu_scale(status, acc);
    acc = param_trace_desc_get(status, range_hi, frame_bp - 6, 0x1130U);
L_0536:;
    acc = param_trace_desc_set(status, 0x1EU, frame_bp - 6, 0x1130U);
L_054d:;
    src_reg = (uint16_t)(0x006CU);
    ext_seg = 0x265EU;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(0x265EU, 0x006CU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(acc));
    ui_notify_change();
    return acc;
}

/* ============================================================================
 * D035:056D (phys 0xD08BD..0xD0A1C, size=352B)
 * Timebase stop/sync IPC (opcode 0x53 -> 0xF00D): fpu_compare (80287 FPU)
 * ============================================================================ */
uint16_t tbc_sync_fpu_compare(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xD035U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)status; (void)fp_acc; (void)fp_tmp; (void)data_reg;
    if ((trig_id) != (0xFFFFU)) { goto L_0580; }
L_057b:;
    acc = (uint16_t)((acc) - (acc));
    goto L_06c7;
L_0580:;
    if ((src_type) != (0x0U)) { goto L_0592; }
    step_cnt = (uint16_t)(0x9U);
    attr_val = (uint16_t)(0x4U);
    goto L_059c;
L_0592:;
    step_cnt = (uint16_t)(0xAU);
    attr_val = (uint16_t)(0x6U);
L_059c:;
    status = (uint16_t)(0x0U);
    flags = (uint16_t)(0x0U);
L_05a6:;
    acc = math_dep_find_stream(0x7U, frame_bp + 0xa, 0x1130U, frame_bp - 2, 0x1130U);
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_05c6; }
    goto L_06c4;
L_05c6:;
    acc = param_math_dep_get(cur_val, 0x1U, frame_bp - 0xa, 0x1130U);
    acc = param_math_dep_get(cur_val, 0x2U, frame_bp - 4, 0x1130U);
    acc = param_math_dep_get(cur_val, step_cnt, frame_bp - 0x12, 0x1130U);
    if ((rec_off) != (0x1U)) { goto L_05a6; }
    if ((limit_val) != (0x0U)) { goto L_0668; }
    acc = param_trace_base_get(slot_idx, 0x3U, frame_bp - 8, 0x1130U);
    if ((flags) != (0x0U)) { goto L_064a; }
    acc = (uint16_t)(tmp_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD035U, (uint16_t)(0x8a4))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xD035U, (uint16_t)(0x8a0))));
    data_seg = (uint16_t)(mem_rd16(0xD035U, (uint16_t)(0x8a2)));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 4)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 4)))));
    flags = (uint16_t)(0x1U);
L_064a:;
    acc = (uint16_t)(tmp_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD035U, (uint16_t)(0x8a4))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xD035U, (uint16_t)(0x8a0))));
    data_seg = (uint16_t)(mem_rd16(0xD035U, (uint16_t)(0x8a2)));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 4)));
    rec_seg = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 4))));
    goto L_06ad;
L_0668:;
    acc = param_wfm_store_get(slot_idx, attr_val, frame_bp - 0x16, 0x1130U);
    if ((flags) != (0x0U)) { goto L_069a; }
    acc = param_wfm_store_get(slot_idx, attr_val, chan_idx, level_val);
    flags = (uint16_t)(0x1U);
L_069a:;
    acc = param_wfm_store_get(slot_idx, attr_val, frame_bp - 0x16, 0x1130U);
L_06ad:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = (double)(int16_t)(rec_seg);
    cmp_lhs = (((double)(int16_t)(rec_seg)) < (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))))) ? 0U : ((((double)(int16_t)(rec_seg)) > (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((cmp_lhs) != (cmp_rhs)) { goto L_06c1; }
    goto L_05a6;
L_06c1:;
    goto L_057b;
L_06c4:;
    acc = (uint16_t)(flags);
L_06c7:;
    return acc;
}

/* ============================================================================
 * D035:06CD (phys 0xD0A1D..0xD0B24, size=264B)
 * Timebase stop/sync IPC (opcode 0x53 -> 0xF00D): fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t tbc_sync_fpu_scale_2(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope, uint16_t mode)
{
    double fp_max = 0.0;
    double fp_min = 0.0;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0xD035U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)chan_idx; (void)level_val; (void)slope; (void)fp_tmp; (void)data_reg;
    acc = (uint16_t)(mode);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD035U, (uint16_t)(0x8ac))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)(trig_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD035U, (uint16_t)(0x8aa))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xD035U, (uint16_t)(0x8a6))));
    data_seg = (uint16_t)(mem_rd16(0xD035U, (uint16_t)(0x8a8)));
    dst_reg = (uint16_t)((dst_reg) + (cnt_reg));
    acc = exec_wfm_cmd_eval_2(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    src_reg = (uint16_t)(acc);
    fp_acc = 0.0;
    cmp_lhs = ((0.0) < ((double)(int16_t)(src_type))) ? 0U : (((0.0) > ((double)(int16_t)(src_type))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_0714; }
    acc = (uint16_t)(0x1U);
    goto L_0716;
L_0714:;
    acc = (uint16_t)((acc) - (acc));
L_0716:;
    status = (uint16_t)(acc);
    acc = rom_fpu_load_i16(1U, src_reg);
    fp_acc = (fp_acc - mem_fpu_rd64_bits(mem_rd64(0xD035U, (uint16_t)(0x8b6))));
    acc = rom_fpu_check_exception(0U);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xD035U, (uint16_t)(0x8ae)));
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F9E6_00B4(0U);
    fp_offset = (mem_fpu_rd64_bits(mem_rd64(0xD035U, (uint16_t)(0x8ae))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xD035U, (uint16_t)(0x8be)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xD035U, (uint16_t)(0x8be))) * fp_offset);
    fp_val = (fp_acc);
    acc = rom_fpu_load_i16(1U, src_reg);
    fp_max = (fp_acc);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xD035U, (uint16_t)(0x8b6)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xD035U, (uint16_t)(0x8b6))) - fp_max);
    acc = rom_fpu_check_exception(0U);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xD035U, (uint16_t)(0x8ae)));
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F9E6_00B4(0U);
    fp_min = (mem_fpu_rd64_bits(mem_rd64(0xD035U, (uint16_t)(0x8ae))));
    if ((status) == (0x0U)) { goto L_0794; }
    fp_acc = fp_val;
    fp_acc = -(fp_val);
    goto L_0798;
L_0794:;
    fp_acc = fp_val;
L_0798:;
    fp_acc = (fp_acc + (double)(int16_t)(src_type));
    fp_acc = (fp_acc * fp_min);
    fp_scale = (fp_acc);
    if ((status) == (0x0U)) { goto L_07ba; }
    fp_acc = fp_scale;
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F82B_0000(0U);
    goto L_07c8;
L_07ba:;
    fp_acc = fp_scale;
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F8BB_0000(0U);
L_07c8:;
    fp_acc = (fp_acc * fp_offset);
    return acc;
}

/* ============================================================================
 * D035:07D5 (phys 0xD0B25..0xD0B7E, size=90B)
 * Timebase stop/sync IPC (opcode 0x53 -> 0xF00D): process
 * ============================================================================ */
uint16_t tbc_sync_process(uint16_t trig_id)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    src_reg = (uint16_t)(trig_id);
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_07e7; }
    if ((int16_t)(src_reg) <= (int16_t)(0x7U)) { goto L_0801; }
L_07e7:;
    acc = (uint16_t)(0xFBU);
L_07f3:;
    acc = rom_report_instrument_error(1U, acc);
    acc = (uint16_t)(0x1U);
    goto L_0829;
L_0801:;
    acc = param_wfm_attr_get(src_reg, 0x1U, frame_bp - 2, 0x1130U);
    if ((status) == (0x0U)) { goto L_0827; }
    acc = (uint16_t)(0x10DU);
    goto L_07f3;
L_0827:;
    acc = (uint16_t)((acc) - (acc));
L_0829:;
    return acc;
}

/* ============================================================================
 * D035:082F (phys 0xD0B7F..0xD0BC6, size=72B)
 * Timebase stop/sync IPC (opcode 0x53 -> 0xF00D): coord
 * ============================================================================ */
uint16_t tbc_sync_coord(uint16_t trig_id)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, frame_bp = 0U;
    src_reg = (uint16_t)(trig_id);
    acc = wfm_attr_ipc_send_2();
    acc = param_trace_desc_get(src_reg, 0xEU, frame_bp - 2, 0x1130U);
    if ((status) != (0x0U)) { goto L_086c; }
    status = (uint16_t)(0x1U);
    acc = param_trace_desc_set(src_reg, 0xEU, frame_bp - 2, 0x1130U);
L_086c:;
    acc = wfm_attr_eval_3();
    return acc;
}

/* ============================================================================
 * D0C2:0000 (phys 0xD0C20..0xD0C39, size=26B)
 * Executive command opcode 27 handler: Timebase controller IPC command builder (get_state)
 * ============================================================================ */
uint16_t exec_cmd_027_tbc_cmd_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U;
    acc = tbc_cmd_fpu_compare(msg_off, msg_seg, 0U);
    return acc;
}

/* ============================================================================
 * D0C2:001A (phys 0xD0C3A..0xD0C54, size=27B)
 * Executive command opcode 340 handler: Timebase controller IPC command builder (get_state)
 * ============================================================================ */
uint16_t exec_cmd_340_tbc_cmd_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U;
    acc = tbc_cmd_fpu_compare(msg_off, msg_seg, 0x1U);
    return acc;
}

/* ============================================================================
 * D0C2:0035 (phys 0xD0C55..0xD0DF6, size=418B)
 * Timebase controller IPC command builder: fpu_compare (80287 FPU)
 * ============================================================================ */
uint16_t tbc_cmd_fpu_compare(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xD0C2U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)trig_id; (void)src_type; (void)limit_val; (void)fp_tmp; (void)data_reg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    acc = (uint16_t)((acc) - 1U);
    status = (uint16_t)(acc);
    acc = tbc_sync_process(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0057; }
    goto L_01d1;
L_0057:;
    acc = param_trace_desc_get(status, 0x20U, frame_bp - 0x12, 0x1130U);
    if ((step_cnt) != (0x0U)) { goto L_0089; }
    acc = rom_report_instrument_error(5U, 0xF9U, acc, 0U, acc, 0xFFFFU);
    goto L_01d1;
L_0089:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    cur_val = (uint16_t)(int16_t)(mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    acc = trace_desc_coord_4(status);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_00bb; }
    fp_acc = (double)(int16_t)(cur_val);
    acc = rom_fpu_check_exception(1U, status);
    acc = cal_scale_fpu_calc(0U, 0U, 0U, 0U, 0U);
    cur_val = (uint16_t)(int16_t)((double)(int16_t)(cur_val));
L_00bb:;
    slot_idx = (uint16_t)(0x0U);
    fp_acc = (double)(int16_t)(cur_val);
    cmp_lhs = (((double)(int16_t)(cur_val)) < (mem_fpu_rd64_bits(mem_rd64(0xD0C2U, (uint16_t)(0x420))))) ? 0U : ((((double)(int16_t)(cur_val)) > (mem_fpu_rd64_bits(mem_rd64(0xD0C2U, (uint16_t)(0x420))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_00d9; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xD0C2U, (uint16_t)(0x420)));
    goto L_00f0;
L_00d9:;
    fp_acc = (double)(int16_t)(cur_val);
    cmp_lhs = (((double)(int16_t)(cur_val)) < (mem_fpu_rd64_bits(mem_rd64(0xD0C2U, (uint16_t)(0x428))))) ? 0U : ((((double)(int16_t)(cur_val)) > (mem_fpu_rd64_bits(mem_rd64(0xD0C2U, (uint16_t)(0x428))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_00f9; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xD0C2U, (uint16_t)(0x428)));
L_00f0:;
    cur_val = (uint16_t)(int16_t)(fp_acc);
    slot_idx = (uint16_t)(0x1U);
L_00f9:;
    if ((slot_idx) == (0x0U)) { goto L_011f; }
    if ((chan_idx) != (0x0U)) { goto L_0113; }
    acc = (uint16_t)(0x13A4U);
    goto L_0116;
L_0113:;
    acc = (uint16_t)(0x13C8U);
L_0116:;
    acc = rom_report_instrument_error(1U, acc);
L_011f:;
    acc = tbc_sync_coord(status);
    fp_acc = (double)(int16_t)(cur_val);
    acc = rom_fpu_check_exception(2U, frame_bp - 0xc, 0x1130U);
    acc = tbc_cmd_fpu_calc(status, chan_idx, 0U, 0U, 0U, 0U, 0U, 0U);
    if ((chan_idx) != (0x0U)) { goto L_0156; }
    acc = (uint16_t)(0x4U);
    goto L_0159;
L_0156:;
    acc = (uint16_t)(0x16U);
L_0159:;
    acc = param_trace_desc_set(status, acc, 0U, 0U);
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD0C2U, (uint16_t)(0x436))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    src_reg = (uint16_t)(acc);
    acc = (uint16_t)(chan_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD0C2U, (uint16_t)(0x434))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xD0C2U, (uint16_t)(0x430))));
    data_seg = (uint16_t)(mem_rd16(0xD0C2U, (uint16_t)(0x432)));
    dst_reg = (uint16_t)((dst_reg) + (src_reg));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 2)));
    acc = rom_fpu_check_exception(1U, chan_idx);
    acc = tbc_sync_fpu_scale_2(status, 0U, 0U, 0U, 0U, 0U);
    limit_val = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 2))));
    if ((chan_idx) != (0x0U)) { goto L_01b0; }
    acc = (uint16_t)(0x6U);
    goto L_01b3;
L_01b0:;
    acc = (uint16_t)(0x17U);
L_01b3:;
    acc = param_trace_desc_set(status, acc, 0U, 0U);
    if ((chan_idx) != (0x0U)) { goto L_01cc; }
    acc = ui_refresh_all_primary();
    goto L_01d1;
L_01cc:;
    acc = ui_refresh_all_secondary();
L_01d1:;
    return acc;
}

/* ============================================================================
 * D0C2:01D7 (phys 0xD0DF7..0xD0E12, size=28B)
 * Timebase controller IPC command builder: set_state
 * ============================================================================ */
uint16_t tbc_cmd_set_state(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xD0C2U;
    (void)trig_id; (void)src_type;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    if ((chan_idx) == (0x1U)) { goto L_01ed; }
    acc = (uint16_t)(0x1U);
    goto L_01ef;
L_01ed:;
    acc = (uint16_t)((acc) - (acc));
L_01ef:;
    return acc;
}

/* ============================================================================
 * D0C2:01F3 (phys 0xD0E13..0xD0FC1, size=431B)
 * Executive command opcode 26 handler: Timebase controller IPC command builder (fpu_calc)
 * ============================================================================ */
uint16_t exec_cmd_026_tbc_cmd_fpu_calc(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t rec_off = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xD0C2U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)limit_val; (void)step_cnt; (void)fp_tmp; (void)data_reg;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    status = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    acc = (uint16_t)(0U - (acc));
    tmp_val = (uint16_t)(acc);
    if ((status) != (0xFFFFU)) { goto L_0219; }
    goto L_039c;
L_0219:;
    acc = param_trace_desc_get(status, 0x1U, frame_bp - 0x1a, 0x1130U);
    if ((flags) != (0x1U)) { goto L_0244; }
    acc = (uint16_t)(mem_rd16(0x265EU, 0x006CU));
    if ((acc) != (0x2U)) { goto L_0244; }
    acc = (uint16_t)(0x1U);
    goto L_0246;
L_0244:;
    acc = (uint16_t)((acc) - (acc));
L_0246:;
    slot_idx = (uint16_t)(acc);
    if ((slot_idx) == (0x0U)) { goto L_0254; }
    dst_reg = (uint16_t)(0x2U);
    goto L_0256;
L_0254:;
    dst_reg = (uint16_t)((dst_reg) - (dst_reg));
L_0256:;
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xD0C2U, (uint16_t)(0x440))));
    data_seg = (uint16_t)(mem_rd16(0xD0C2U, (uint16_t)(0x442)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    rec_off = (uint16_t)(acc);
    if ((rec_off) != (0x2U)) { goto L_0275; }
    acc = (uint16_t)(0x1U);
    goto L_0278;
L_0275:;
    acc = (uint16_t)(0x64U);
L_0278:;
    acc = (uint16_t)(slot_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD0C2U, (uint16_t)(0x434))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    src_reg = (uint16_t)(acc);
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD0C2U, (uint16_t)(0x436))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xD0C2U, (uint16_t)(0x430))));
    data_seg = (uint16_t)(mem_rd16(0xD0C2U, (uint16_t)(0x432)));
    dst_reg = (uint16_t)((dst_reg) + (src_reg));
    acc = exec_wfm_cmd_eval(mem_rd16(data_seg, (uint16_t)(dst_reg)), tmp_val, acc);
    cur_val = (uint16_t)(acc);
    if ((int16_t)(cur_val) >= (int16_t)(0x12CU)) { goto L_02b7; }
    cur_val = (uint16_t)(0x12CU);
    goto L_02c3;
L_02b7:;
    if ((int16_t)(cur_val) <= (int16_t)(0x2454U)) { goto L_02c3; }
    cur_val = (uint16_t)(0x2454U);
L_02c3:;
    acc = (uint16_t)(slot_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD0C2U, (uint16_t)(0x434))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    src_reg = (uint16_t)(acc);
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD0C2U, (uint16_t)(0x436))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xD0C2U, (uint16_t)(0x430))));
    data_seg = (uint16_t)(mem_rd16(0xD0C2U, (uint16_t)(0x432)));
    dst_reg = (uint16_t)((dst_reg) + (src_reg));
    acc = (uint16_t)(cur_val);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = exec_wfm_cmd_fpu_scale_4(cur_val, 0U, frame_bp - 0x18, 0x1130U);
    limit_val = (uint16_t)(int16_t)(fp_acc);
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD0C2U, (uint16_t)(0x436))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    src_reg = (uint16_t)(acc);
    acc = (uint16_t)(slot_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD0C2U, (uint16_t)(0x434))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xD0C2U, (uint16_t)(0x430))));
    data_seg = (uint16_t)(mem_rd16(0xD0C2U, (uint16_t)(0x432)));
    dst_reg = (uint16_t)((dst_reg) + (src_reg));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 2)));
    acc = rom_fpu_check_exception(1U, slot_idx);
    acc = tbc_sync_fpu_scale_2(status, 0U, 0U, 0U, 0U, 0U);
    step_cnt = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 2))));
    if ((slot_idx) != (0x0U)) { goto L_036f; }
    acc = param_trace_desc_set(status, 0x6U, frame_bp - 0x10, 0x1130U);
    acc = param_trace_desc_set(status, 0x4U, frame_bp - 0xc, 0x1130U);
    acc = ui_refresh_all_primary();
    goto L_039c;
L_036f:;
    acc = param_trace_desc_set(status, 0x17U, frame_bp - 0x10, 0x1130U);
    acc = param_trace_desc_set(status, 0x16U, frame_bp - 0xc, 0x1130U);
    acc = ui_refresh_all_secondary();
L_039c:;
    return acc;
}

/* ============================================================================
 * D0C2:03A2 (phys 0xD0FC2..0xD103E, size=125B)
 * Timebase controller IPC command builder: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t tbc_cmd_fpu_calc(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope, uint16_t mode, uint16_t flags, uint16_t aux_cfg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xD0C2U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)level_val; (void)slope; (void)mode; (void)flags; (void)aux_cfg; (void)fp_tmp; (void)data_reg;
    fp_acc = (double)(int16_t)(chan_idx);
    acc = rom_fpu_check_exception(1U, 0U);
    acc = exec_wfm_cmd_fpu_scale_5(0U, 0U, 0U, 0U, 0U);
    status = (uint16_t)(acc);
    if ((int16_t)(status) <= (int16_t)(0x2454U)) { goto L_03cf; }
    status = (uint16_t)(0x2454U);
    goto L_03db;
L_03cf:;
    if ((int16_t)(status) >= (int16_t)(0x12CU)) { goto L_03db; }
    status = (uint16_t)(0x12CU);
L_03db:;
    acc = exec_wfm_cmd_fpu_scale_4(status, 0U, frame_bp - 0xa, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x16)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x16) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (fp_acc));
    acc = (uint16_t)(src_type);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD0C2U, (uint16_t)(0x434))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    src_reg = (uint16_t)(acc);
    acc = (uint16_t)(trig_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD0C2U, (uint16_t)(0x436))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xD0C2U, (uint16_t)(0x430))));
    data_seg = (uint16_t)(mem_rd16(0xD0C2U, (uint16_t)(0x432)));
    dst_reg = (uint16_t)((dst_reg) + (src_reg));
    acc = (uint16_t)(status);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    return acc;
}
