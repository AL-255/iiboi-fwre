/**
 * @file cal_dsp_boxcar.c
 * @brief Tektronix 11801 Executive Processor — Bank 1: Calibration Manager (C99A), Sliding-Window Boxcar Accumulators (CDF5) & DSP Helpers (CD00..CF27).
 *
 * Physical ROM Region : 0xC99A0 .. 0xCF256 (90 functions)
 * Architecture        : Intel 80286 Real Mode + Intel 80287 FPU
 * Compiler            : Intel iC-86 (large memory model)
 */

#include "bank1_internal.h"
/* ============================================================================
 * C99A:0000 (phys 0xC99A0..0xC9A61, size=194B)
 * Executive command opcode 328 handler: Calibration manager & sequence controller (process)
 * ============================================================================ */
uint16_t exec_cmd_328_cal_mgr_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC99AU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x2BB4U));
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_002c; }
    if ((acc) == (0x1U)) { goto L_001b; }
    goto L_00bc;
L_001b:;
    acc = cal_mgr_ipc_send(msg_off, msg_seg);
    goto L_00bc;
L_002c:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1c)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1e)));
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    status = (uint16_t)(acc);
L_0041:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(status);
    if ((uint16_t)(acc) > (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)))) { goto L_00bc; }
    acc = param_wfm_store_get(status, 0xDU, frame_bp - 4, 0x1130U);
    if ((slot_idx) != (0x1U)) { goto L_00b7; }
    acc = (uint16_t)(tmp_val);
    acc = (uint16_t)((acc) + (0x10U));
    acc = param_wfm_store_get(status, 0x2U, acc, cur_val);
    acc = (uint16_t)(tmp_val);
    acc = (uint16_t)((acc) + (0xEU));
    acc = param_wfm_store_get(status, 0x1U, acc, cur_val);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(status);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(acc));
    acc = rom_sub_EEB5_01B1(2U, dst_reg, cur_val);
    acc = rom_sub_ECF2_00AE(0U);
    if ((acc) == (0x1U)) { goto L_00bc; }
L_00b7:;
    status = (uint16_t)((status) + 1U);
    goto L_0041;
L_00bc:;
    return acc;
}

/* ============================================================================
 * C99A:00C2 (phys 0xC9A62..0xC9BB1, size=336B)
 * Calibration manager & sequence controller: ipc_send
 * ============================================================================ */
uint16_t cal_mgr_ipc_send(uint16_t slot_id, uint16_t mod_idx)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC99AU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)attr_val; (void)step_cnt;
    acc = cal_mgr_ipc_send_3(slot_id, mod_idx);
    if ((acc) != (0x1U)) { goto L_00e0; }
    goto L_020c;
L_00e0:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1c)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1e)));
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(data_reg);
L_00f5:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(status);
    if ((uint16_t)(acc) > (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)))) { goto L_016e; }
    if ((int16_t)(status) >= (int16_t)(0x8U)) { goto L_016e; }
    acc = param_wfm_attr_get(status, 0x1U, frame_bp - 6, 0x1130U);
    if ((cur_val) != (0x0U)) { goto L_0169; }
    acc = (uint16_t)(limit_val);
    acc = (uint16_t)((acc) + (0x10U));
    acc = param_channel_cfg_get(status, 0x2U, acc, tmp_val);
    acc = rom_sub_E93E_018D(1U, status);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xe), (uint16_t)(acc));
    acc = (uint16_t)(status);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(acc));
    acc = rom_sub_EEB5_01B1(2U, dst_reg, tmp_val);
    acc = rom_sub_ECF2_00AE(0U);
    if ((acc) != (0x1U)) { goto L_0169; }
    goto L_01fe;
L_0169:;
    status = (uint16_t)((status) + 1U);
    goto L_00f5;
L_016e:;
    acc = param_timebase_get(0U, 0xDU, frame_bp - 4, 0x1130U);
    if ((slot_idx) != (0x1U)) { goto L_01a5; }
    step_cnt = (uint16_t)(0x54U);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0xc, 0x1130U, 0x2U, 0U);
L_01a5:;
    if ((int16_t)(status) < (int16_t)(0x8U)) { goto L_01db; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(status);
    if ((uint16_t)(acc) > (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)))) { goto L_01db; }
    acc = cal_mgr_ipc_send_2(dst_reg, mod_idx, 0x1U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_01db; }
    acc = cal_mgr_ipc_send_2(slot_id, mod_idx, 0U);
L_01db:;
    if ((slot_idx) != (0x1U)) { goto L_01fe; }
    attr_val = (uint16_t)(0x53U);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0xe, 0x1130U, 0x2U, 0U);
L_01fe:;
    acc = cal_mgr_ipc_send_4(slot_id, mod_idx);
L_020c:;
    return acc;
}

/* ============================================================================
 * C99A:0212 (phys 0xC9BB2..0xCA135, size=1412B)
 * Calibration manager & sequence controller: ipc_send
 * ============================================================================ */
uint16_t cal_mgr_ipc_send_2(uint16_t slot_id, uint16_t mod_idx, uint16_t cal_code)
{
    uint16_t attr_val = 0U;
    uint16_t buf_len = 0U;
    uint16_t cfg_word = 0U;
    uint16_t chan_idx = 0U;
    uint16_t chk_val = 0U;
    uint16_t col_idx = 0U;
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
    uint16_t row_idx = 0U;
    uint16_t slot_idx = 0U;
    uint16_t src_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC99AU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)slot_id; (void)mod_idx; (void)cfg_word; (void)entry_id; (void)err_code; (void)mode_val; (void)range_hi; (void)range_lo;
    src_reg = (uint16_t)(cal_code);
    slot_idx = (uint16_t)(0x0U);
    dst_reg = (uint16_t)((dst_reg) - (dst_reg));
L_0225:;
    if ((int16_t)(dst_reg) >= (int16_t)(0xEU)) { goto L_0255; }
    acc = (uint16_t)(dst_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC99AU, (uint16_t)(0xa62))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    base_reg = (uint16_t)((base_reg) + (frame_bp));
    data_seg = (uint16_t)(0x1130U);
    mem_wr16(data_seg, (uint16_t)(base_reg - 0x194), (uint16_t)(0xFFFFU));
    acc = (uint16_t)(dst_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC99AU, (uint16_t)(0xa62))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    cnt_reg = (uint16_t)(acc);
    base_reg = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(0x1130U);
    base_reg = (uint16_t)((base_reg) + (cnt_reg));
    mem_wr16(data_seg, (uint16_t)(base_reg - 0x192), (uint16_t)(0xFFFFU));
    dst_reg = (uint16_t)((dst_reg) + 1U);
    goto L_0225;
L_0255:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + 0xc)));
    if ((uint16_t)(acc) > (uint16_t)(0x8U)) { goto L_0267; }
    cur_val = (uint16_t)(0x8U);
    goto L_0270;
L_0267:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + 0xc)));
    cur_val = (uint16_t)(acc);
L_0270:;
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_028a; }
    acc = param_math_expr_get(0U, 0xBU, frame_bp - 0xa, 0x1130U);
    goto L_028f;
L_028a:;
    limit_val = (uint16_t)(0x1U);
L_028f:;
    status = (uint16_t)(0x0U);
L_0294:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(cur_val);
    if ((uint16_t)(acc) <= (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + 0xe)))) { goto L_02a2; }
    goto L_0426;
L_02a2:;
    if ((src_reg) == (0x1U)) { goto L_02b0; }
    if ((int16_t)(status) < (int16_t)(0xEU)) { goto L_02b0; }
    goto L_0426;
L_02b0:;
    acc = acq_main_copy_buf(cur_val, frame_bp - 0xec, 0x1130U, 0U);
    if ((acc) == (0x1U)) { goto L_02cc; }
    goto L_0420;
L_02cc:;
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(row_idx) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    if ((src_reg) == (cnt_reg)) { goto L_02da; }
    goto L_0420;
L_02da:;
    acc = cal_mgr_fpu_calc(frame_bp - 0xec, 0x1130U);
    tmp_val = (uint16_t)(acc);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC99AU, (uint16_t)(0xa68))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    base_reg = (uint16_t)((base_reg) + (mem_rd16(0xC99AU, (uint16_t)(0xa64))));
    data_seg = (uint16_t)(mem_rd16(0xC99AU, (uint16_t)(0xa66)));
    if (((mem_rd16(data_seg, (uint16_t)(base_reg))) & (0x100U)) != (0U)) { goto L_0305; }
    goto L_0420;
L_0305:;
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_030c; }
    goto L_03e2;
L_030c:;
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(col_idx) & 0xFFU));
    acc = param_probe_cfg_get(acc, 0U, frame_bp - 0xc, 0x1130U);
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC99AU, (uint16_t)(0xa62))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)(frame_bp);
    data_reg = (uint16_t)(0x1130U);
    acc = (uint16_t)((acc) + (cnt_reg));
    chk_val = (uint16_t)(acc);
    buf_len = (uint16_t)(data_reg);
    acc = wfm_sched_q_process(step_cnt, 0xFU);
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x198)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x198) + 2U));
    mem_wr16(data_seg, (uint16_t)(base_reg - 0x192), (uint16_t)(acc));
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_0361; }
    if ((int16_t)(status) > (int16_t)(0x0U)) { goto L_035e; }
    goto L_0778;
L_035e:;
    goto L_0426;
L_0361:;
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC99AU, (uint16_t)(0xa62))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    base_reg = (uint16_t)((base_reg) + (frame_bp));
    data_seg = (uint16_t)(0x1130U);
    acc = (uint16_t)(cur_val);
    mem_wr16(data_seg, (uint16_t)(base_reg - 0x194), (uint16_t)(acc));
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC99AU, (uint16_t)(0xa62))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)(frame_bp);
    data_reg = (uint16_t)(0x1130U);
    acc = (uint16_t)((acc) + (cnt_reg));
    chk_val = (uint16_t)(acc);
    buf_len = (uint16_t)(data_reg);
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC99AU, (uint16_t)(0xa62))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    cnt_reg = (uint16_t)(acc);
    base_reg = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(0x1130U);
    base_reg = (uint16_t)((base_reg) + (cnt_reg));
    acc = rom_sub_F117_05CB(1U, mem_rd16(data_seg, (uint16_t)(base_reg - 0x192)));
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x198)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x198) + 2U));
    mem_wr16(data_seg, (uint16_t)(base_reg - 0x18c), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(base_reg - 0x18a), (uint16_t)(data_reg));
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC99AU, (uint16_t)(0xa62))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    cnt_reg = (uint16_t)(acc);
    base_reg = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(0x1130U);
    base_reg = (uint16_t)((base_reg) + (cnt_reg));
    mem_wr16(data_seg, (uint16_t)(base_reg - 0x190), (uint16_t)(0x1U));
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC99AU, (uint16_t)(0xa62))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    cnt_reg = (uint16_t)(acc);
    base_reg = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(0x1130U);
    base_reg = (uint16_t)((base_reg) + (cnt_reg));
    mem_wr16(data_seg, (uint16_t)(base_reg - 0x18e), (uint16_t)(0x1U));
L_03e2:;
    if ((status) != (0x0U)) { goto L_0405; }
    err_code = (uint16_t)(0x2U);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x2a, 0x1130U, 0x2U, 0U);
L_0405:;
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(col_idx) & 0xFFU));
    acc = wfm_sched_slot_ipc_send_2(cur_val, acc, tmp_val, 0x1U);
    status = (uint16_t)((status) + 1U);
L_0420:;
    cur_val = (uint16_t)((cur_val) + 1U);
    goto L_0294;
L_0426:;
    if ((int16_t)(status) <= (int16_t)(0x0U)) { goto L_048e; }
    range_hi = (uint16_t)(0x5U);
    range_lo = (uint16_t)(0xCU);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x28, 0x1130U, 0x10U, 0U);
    range_lo = (uint16_t)(0xDU);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x28, 0x1130U, 0x10U, 0U);
    cfg_word = (uint16_t)(0x3U);
    acc = (uint16_t)(limit_val);
    entry_id = (uint16_t)(acc);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x2e, 0x1130U, 0x4U, 0U);
L_048e:;
    if ((src_reg) == (0x1U)) { goto L_04a3; }
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_04a8; }
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((acc) - 1U);
    if ((acc) != (mem_rd16(data_seg, (uint16_t)(base_reg + 0xe)))) { goto L_04a8; }
L_04a3:;
    slot_idx = (uint16_t)(0x1U);
L_04a8:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + 0x1c)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + 0x1e)));
    mode_val = (uint16_t)(acc);
    chan_idx = (uint16_t)(data_reg);
L_04b7:;
    if ((int16_t)(status) > (int16_t)(0x0U)) { goto L_04c0; }
    goto L_075d;
L_04c0:;
    acc = rom_ipc_recv(5U, mem_rd16(0x264BU, 0x0010U), frame_bp - 0x36, 0x1130U, 0x8U, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0504; }
    acc = rom_sub_ECF2_00AE(0U);
    if ((acc) != (0x1U)) { goto L_04fd; }
L_04e9:;
    acc = cal_mgr_eval(frame_bp - 0x194, 0x1130U);
    acc = (uint16_t)(0x1U);
    goto L_0790;
L_04fd:;
    acc = rom_vrtx_task_yield(0U);
    goto L_04c0;
L_0504:;
    acc = (uint16_t)(src_idx);
    acc = (uint16_t)((acc) + (0xFFFCU));
    attr_val = (uint16_t)(acc);
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0547; }
    dst_reg = (uint16_t)((dst_reg) - (dst_reg));
L_0513:;
    if ((int16_t)(dst_reg) >= (int16_t)(0xEU)) { goto L_0531; }
    acc = (uint16_t)(dst_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC99AU, (uint16_t)(0xa62))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    base_reg = (uint16_t)((base_reg) + (frame_bp));
    data_seg = (uint16_t)(0x1130U);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg - 0x194)));
    if ((acc) == (attr_val)) { goto L_0531; }
    dst_reg = (uint16_t)((dst_reg) + 1U);
    goto L_0513;
L_0531:;
    if ((dst_reg) != (0xEU)) { goto L_0547; }
    acc = cal_mgr_eval(frame_bp - 0x194, 0x1130U);
    goto L_078d;
L_0547:;
    acc = acq_main_copy_buf(attr_val, frame_bp - 0xec, 0x1130U, 0U);
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(col_idx) & 0xFFU));
    acc = param_probe_cfg_get(acc, 0U, frame_bp - 0xc, 0x1130U);
    if ((mask_bits) != (0xCU)) { goto L_0589; }
    base_reg = (uint16_t)(0x0002U);
    data_seg = 0x2877U;
L_057c:;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + 2)));
    rec_seg = (uint16_t)(acc);
    rec_off = (uint16_t)(data_reg);
    goto L_059b;
L_0589:;
    if ((mask_bits) != (0xDU)) { goto L_0596; }
    base_reg = (uint16_t)(0x0008U);
    data_seg = 0x2877U;
    goto L_057c;
L_0596:;
    acc = rom_fatal_trap(0U);
L_059b:;
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_05a2; }
    goto L_063f;
L_05a2:;
    acc = (uint16_t)(dst_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC99AU, (uint16_t)(0xa62))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    cnt_reg = (uint16_t)(acc);
    base_reg = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(0x1130U);
    base_reg = (uint16_t)((base_reg) + (cnt_reg));
    acc = (uint16_t)(limit_val);
    if ((int16_t)(acc) > (int16_t)(mem_rd16(data_seg, (uint16_t)(base_reg - 0x190)))) { goto L_05bf; }
    acc = (uint16_t)(0x1U);
    goto L_05c1;
L_05bf:;
    acc = (uint16_t)((acc) - (acc));
L_05c1:;
    acc = (uint16_t)(dst_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC99AU, (uint16_t)(0xa62))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    cnt_reg = (uint16_t)(acc);
    base_reg = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(0x1130U);
    base_reg = (uint16_t)((base_reg) + (cnt_reg));
    acc = (uint16_t)(dst_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC99AU, (uint16_t)(0xa62))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    cnt_reg = (uint16_t)(acc);
    base_reg = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(0x1130U);
    base_reg = (uint16_t)((base_reg) + (cnt_reg));
    acc = (uint16_t)(dst_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC99AU, (uint16_t)(0xa62))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    cnt_reg = (uint16_t)(acc);
    base_reg = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(0x1130U);
    base_reg = (uint16_t)((base_reg) + (cnt_reg));
    acc = dsp_fir_eval_2(step_cnt, mem_rd16(data_seg, (uint16_t)(base_reg - 0x18c)), mem_rd16(data_seg, (uint16_t)(base_reg - 0x18a)), rec_seg, rec_off, mem_rd16(data_seg, (uint16_t)(base_reg - 0x190)), mem_rd16(data_seg, (uint16_t)(base_reg - 0x18e)), acc);
    acc = (uint16_t)(dst_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC99AU, (uint16_t)(0xa62))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    cnt_reg = (uint16_t)(acc);
    base_reg = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(0x1130U);
    base_reg = (uint16_t)((base_reg) + (cnt_reg));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg - 0x190)));
    flags = (uint16_t)(acc);
    acc = (uint16_t)(dst_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC99AU, (uint16_t)(0xa62))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    cnt_reg = (uint16_t)(acc);
    base_reg = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(0x1130U);
    base_reg = (uint16_t)((base_reg) + (cnt_reg));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg - 0x18c)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg - 0x18a)));
    goto L_064a;
L_063f:;
    flags = (uint16_t)(0x1U);
    acc = (uint16_t)(rec_seg);
    data_reg = (uint16_t)(rec_off);
L_064a:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x18)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x18) + 2U));
    mem_wr16(data_seg, (uint16_t)(base_reg + 0x10), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(base_reg + 0x12), (uint16_t)(data_reg));
    acc = (uint16_t)(flags);
    if ((int16_t)(acc) < (int16_t)(limit_val)) { goto L_06cf; }
    acc = (uint16_t)(attr_val);
    mem_wr16(data_seg, (uint16_t)(base_reg + 0xa), (uint16_t)(acc));
    acc = (uint16_t)(step_cnt);
    mem_wr16(data_seg, (uint16_t)(base_reg + 0xe), (uint16_t)(acc));
    acc = rom_sub_EEB5_01B1(2U, base_reg, chan_idx);
    acc = rom_sub_ECF2_00AE(0U);
    if ((acc) != (0x1U)) { goto L_0680; }
    goto L_04e9;
L_0680:;
    status = (uint16_t)((status) - 1U);
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_068a; }
    goto L_073c;
L_068a:;
    acc = (uint16_t)(dst_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC99AU, (uint16_t)(0xa62))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    cnt_reg = (uint16_t)(acc);
    base_reg = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(0x1130U);
    base_reg = (uint16_t)((base_reg) + (cnt_reg));
    acc = rom_sub_F117_04C8(1U, mem_rd16(data_seg, (uint16_t)(base_reg - 0x192)));
    acc = (uint16_t)(dst_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC99AU, (uint16_t)(0xa62))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    cnt_reg = (uint16_t)(acc);
    base_reg = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(0x1130U);
    base_reg = (uint16_t)((base_reg) + (cnt_reg));
    mem_wr16(data_seg, (uint16_t)(base_reg - 0x192), (uint16_t)(0xFFFFU));
    acc = (uint16_t)(dst_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC99AU, (uint16_t)(0xa62))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    base_reg = (uint16_t)((base_reg) + (frame_bp));
    data_seg = (uint16_t)(0x1130U);
    mem_wr16(data_seg, (uint16_t)(base_reg - 0x194), (uint16_t)(0xFFFFU));
    goto L_073c;
L_06cf:;
    acc = (uint16_t)(flags);
    if ((int16_t)(acc) >= (int16_t)(limit_val)) { goto L_073c; }
    acc = (uint16_t)(dst_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC99AU, (uint16_t)(0xa62))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    cnt_reg = (uint16_t)(acc);
    base_reg = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(0x1130U);
    base_reg = (uint16_t)((base_reg) + (cnt_reg));
    mem_wr16(data_seg, (uint16_t)(base_reg - 0x190), (uint16_t)((mem_rd16(data_seg, (uint16_t)(base_reg - 0x190))) + 1U));
    acc = (uint16_t)(dst_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC99AU, (uint16_t)(0xa62))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    cnt_reg = (uint16_t)(acc);
    base_reg = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(0x1130U);
    base_reg = (uint16_t)((base_reg) + (cnt_reg));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg - 0x18e)));
    chk_val = (uint16_t)(acc);
    base_reg = (uint16_t)(chk_val);
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(mem_rd16(0xC99AU, (uint16_t)(base_reg + 0xa86)));
    buf_len = (uint16_t)(acc);
    acc = (uint16_t)(dst_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC99AU, (uint16_t)(0xa62))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    cnt_reg = (uint16_t)(acc);
    base_reg = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(0x1130U);
    base_reg = (uint16_t)((base_reg) + (cnt_reg));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg - 0x190)));
    if ((acc) != (buf_len)) { goto L_073c; }
    acc = (uint16_t)(dst_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC99AU, (uint16_t)(0xa62))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    cnt_reg = (uint16_t)(acc);
    base_reg = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(0x1130U);
    base_reg = (uint16_t)((base_reg) + (cnt_reg));
    mem_wr16(data_seg, (uint16_t)(base_reg - 0x18e), (uint16_t)((mem_rd16(data_seg, (uint16_t)(base_reg - 0x18e))) + 1U));
L_073c:;
    acc = (uint16_t)(mask_bits);
    range_lo = (uint16_t)(acc);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x28, 0x1130U, 0x10U, 0U);
    goto L_04b7;
L_075d:;
    if ((slot_idx) != (0x0U)) { goto L_0766; }
    goto L_028f;
L_0766:;
    acc = cal_mgr_eval(frame_bp - 0x194, 0x1130U);
    acc = (uint16_t)((acc) - (acc));
    goto L_0790;
L_0778:;
    acc = rom_report_instrument_error(5U, 0xFFU, acc, 0U, acc, 0xFFFFU);
L_078d:;
    acc = (uint16_t)(0xFFFFU);
L_0790:;
    return acc;
}

/* ============================================================================
 * C99A:0796 (phys 0xCA136..0xCA1BC, size=135B)
 * Calibration manager & sequence controller: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t cal_mgr_fpu_calc(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC99AU, ext_seg = 0xC99AU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)slot_idx; (void)fp_acc; (void)fp_tmp; (void)ext_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) & 0xFFU));
    base_reg = (uint16_t)(0x7B5U);
    cnt_reg = (uint16_t)(0xAU);
L_07aa:;
    base_reg = (uint16_t)((base_reg) + 1U);
    base_reg = (uint16_t)((base_reg) + 1U);
    cmp_lhs = (uint16_t)(acc); cmp_rhs = (uint16_t)(mem_rd16(0xC99AU, (uint16_t)(base_reg)));
    if (--cnt_reg != 0U) { goto L_07aa; }
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0800; }
    cnt_reg = (uint16_t)((cnt_reg) + 1U);
    mem_wr8(0x1130U, (uint16_t)(frame_bp + src_reg), (uint8_t)((mem_rd8(0x1130U, (uint16_t)(frame_bp + src_reg))) + ((uint8_t)(acc & 0xFFU))));
    base_reg = (uint16_t)((base_reg) + 1U);
    mem_wr8(data_seg, (uint16_t)(src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(src_reg))) + ((uint8_t)(acc & 0xFFU))));
    frame_bp = (uint16_t)((frame_bp) - 1U);
    mem_wr8(data_seg, (uint16_t)(base_reg + dst_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + dst_reg))) + ((uint8_t)((acc >> 8) & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(dst_reg))) + ((uint8_t)((cnt_reg >> 8) & 0xFFU))));
    outb(0x7U, (uint8_t)(acc & 0xFFU));
    acc = inw(data_reg);
    ext_seg = (uint16_t)(0U);
    ext_seg = (uint16_t)(0U);
    int_enable();
    ext_seg = (uint16_t)(0U);
    fp_acc = (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(base_reg)));
    outb(0x7U, (uint8_t)(acc & 0xFFU));
    acc = inw(data_reg);
    ext_seg = (uint16_t)(0U);
    ext_seg = (uint16_t)(0U);
    int_enable();
    ext_seg = (uint16_t)(0U);
    fp_acc = (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(base_reg)));
    status = (uint16_t)(0xFFFFU);
    goto L_0800;
    status = (uint16_t)(0x7U);
    goto L_0800;
    status = (uint16_t)(0x27U);
    goto L_0800;
    status = (uint16_t)(0x47U);
    goto L_0800;
    status = (uint16_t)(0x67U);
L_0800:;
    wfm_id = (uint16_t)((wfm_id) + 1U);
    acc = rom_sub_F818_0000(2U, wfm_id, buf_off);
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)((acc) + (status));
    return acc;
}

/* ============================================================================
 * C99A:081D (phys 0xCA1BD..0xCA251, size=149B)
 * Calibration manager & sequence controller: ipc_send
 * ============================================================================ */
uint16_t cal_mgr_ipc_send_3(uint16_t slot_id, uint16_t mod_idx)
{
    uint16_t slot_idx = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)slot_idx;
    acc = cal_mgr_process(slot_id, mod_idx, 0x1U);
L_0837:;
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x2822U, 0x0000U), 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0863; }
    acc = rom_sub_ECF2_00AE(0U);
    if ((acc) != (0x1U)) { goto L_085c; }
    acc = (uint16_t)(0x1U);
    goto L_08ac;
L_085c:;
    acc = rom_vrtx_task_yield(0U);
    goto L_0837;
L_0863:;
    slot_idx = (uint16_t)(0x1U);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 4, 0x1130U, 0x2U, 0U);
L_0880:;
    acc = rom_ipc_recv(5U, mem_rd16(0x264BU, 0x0010U), frame_bp - 2, 0x1130U, acc, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0880; }
    tbc_wait_stop_ack();
    mem_wr16(0x2822U, 0x0004U, (uint16_t)(0x0U));
    acc = (uint16_t)((acc) - (acc));
L_08ac:;
    return acc;
}

/* ============================================================================
 * C99A:08B2 (phys 0xCA252..0xCA2C1, size=112B)
 * Calibration manager & sequence controller: ipc_send
 * ============================================================================ */
uint16_t cal_mgr_ipc_send_4(uint16_t slot_id, uint16_t mod_idx)
{
    uint16_t slot_idx = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)slot_idx;
    slot_idx = (uint16_t)(0x4U);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 4, 0x1130U, 0x2U, 0U);
L_08d7:;
    acc = rom_ipc_recv(5U, mem_rd16(0x264BU, 0x0010U), frame_bp - 2, 0x1130U, acc, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_08d7; }
    mem_wr16(0x2822U, 0x0004U, (uint16_t)(0x1U));
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x2822U, 0x0000U));
    acc = cal_mgr_process(slot_id, mod_idx, 0U);
    return acc;
}

/* ============================================================================
 * C99A:0922 (phys 0xCA2C2..0xCA338, size=119B)
 * Calibration manager & sequence controller: process
 * ============================================================================ */
uint16_t cal_mgr_process(uint16_t slot_id, uint16_t mod_idx, uint16_t cal_code)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC99AU;
    (void)slot_id; (void)mod_idx; (void)slot_idx;
    acc = (uint16_t)(cal_code);
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(0x0U);
L_0935:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(status);
    if ((uint16_t)(acc) > (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)))) { goto L_0993; }
    if ((int16_t)(status) >= (int16_t)(0x8U)) { goto L_0993; }
    acc = param_wfm_attr_get(status, 0x1U, frame_bp - 6, 0x1130U);
    if ((cur_val) != (0x0U)) { goto L_098e; }
    acc = param_wfm_attr_get(status, 0x8U, frame_bp - 8, 0x1130U);
    if ((tmp_val) != (0x3U)) { goto L_098e; }
    acc = param_wfm_attr_set(status, 0x4U, frame_bp - 4, 0x1130U);
L_098e:;
    status = (uint16_t)((status) + 1U);
    goto L_0935;
L_0993:;
    return acc;
}

/* ============================================================================
 * C99A:0999 (phys 0xCA339..0xCA379, size=65B)
 * Calibration manager & sequence controller: eval
 * ============================================================================ */
uint16_t cal_mgr_eval(uint16_t slot_id, uint16_t mod_idx)
{
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0xC99AU;
    (void)data_reg;
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_09a0:;
    if ((int16_t)(src_reg) >= (int16_t)(0xEU)) { goto L_09d6; }
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC99AU, (uint16_t)(0xa62))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (slot_id));
    data_seg = (uint16_t)(mod_idx);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    if ((acc) == (0xFFFFU)) { goto L_09d3; }
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC99AU, (uint16_t)(0xa62))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (slot_id));
    acc = rom_sub_F117_04C8(1U, mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
L_09d3:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_09a0;
L_09d6:;
    return acc;
}

/* ============================================================================
 * C99A:09DA (phys 0xCA37A..0xCA3FD, size=132B)
 * Initialize calibration manager state and slot descriptors
 * ============================================================================ */
void cal_mgr_init(void)
{
    uint16_t acc = 0U, data_reg = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    acc = (uint16_t)(0xFFFFU);
    mem_wr16(0x2877U, 0x0006U, (uint16_t)(acc));
    mem_wr16(0x2877U, 0x0000U, (uint16_t)(acc));
    acc = wfm_sched_q_process(0x1400U, 0xCU);
    mem_wr16(0x2877U, 0x0000U, (uint16_t)(acc));
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_0a20; }
    acc = rom_sub_F117_05CB(1U, acc);
    mem_wr16(0x2877U, 0x0002U, (uint16_t)(acc));
    mem_wr16(0x2877U, 0x0004U, (uint16_t)(data_reg));
    goto L_0a25;
L_0a20:;
    acc = rom_fatal_trap(0U);
L_0a25:;
    acc = wfm_sched_q_process(0x1400U, 0xDU);
    mem_wr16(0x2877U, 0x0006U, (uint16_t)(acc));
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_0a55; }
    acc = rom_sub_F117_05CB(1U, acc);
    mem_wr16(0x2877U, 0x0008U, (uint16_t)(acc));
    mem_wr16(0x2877U, 0x000AU, (uint16_t)(data_reg));
    goto L_0a5a;
L_0a55:;
    acc = rom_fatal_trap(0U);
L_0a5a:;
    return;
}

/* ============================================================================
 * CA44:0000 (phys 0xCA440..0xCA47B, size=60B)
 * Calibration step executor: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t cal_step_fpu_calc(void)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCA44U, ext_seg = 0xCA44U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)slot_idx; (void)status; (void)fp_acc; (void)fp_tmp;
    acc = (uint16_t)(mem_rd16(0x2855U, 0x0100U));
    data_reg = (uint16_t)(mem_rd16(0x2855U, 0x0102U));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F8B7_0000(0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
    return acc;
}

/* ============================================================================
 * CA44:003C (phys 0xCA47C..0xCA4DF, size=100B)
 * Calibration step executor: process
 * ============================================================================ */
uint16_t cal_step_process(void)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCA44U, ext_seg = 0xCA44U;
    (void)cur_val; (void)status; (void)tmp_val;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 4)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg + 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(0x2855U, 0x018CU));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (slot_idx));
    acc = dsp_acc_eval_3(acc, data_reg, mem_rd16(0x2855U, 0x0186U), mem_rd16(0x2855U, 0x0188U), mem_rd16(data_seg, (uint16_t)(dst_reg + 2)), mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    mem_wr16(0x2855U, 0x0190U, (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * CA44:00A0 (phys 0xCA4E0..0xCA629, size=330B)
 * Calibration step executor: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t cal_step_fpu_scale(void)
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
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCA44U, ext_seg = 0xCA44U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)limit_val; (void)tmp_val; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(data_reg);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xc)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xc) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 4)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg + 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = (uint16_t)(mem_rd16(0x2855U, 0x018CU));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (slot_idx));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    if ((acc) != (0x1U)) { goto L_012f; }
    acc = dsp_acc_eval_5(mem_rd16(0x2855U, 0x0100U), mem_rd16(0x2855U, 0x0102U), slot_idx, data_reg);
    acc = dsp_scale_fpu_calc_4(mem_rd16(0x2855U, 0x0100U), mem_rd16(0x2855U, 0x0102U));
    step_cnt = (uint16_t)(acc);
    if ((step_cnt) == (0x1U)) { goto L_0123; }
    acc = (uint16_t)(0x1U);
    goto L_0125;
L_0123:;
    acc = (uint16_t)((acc) - (acc));
L_0125:;
    mem_wr16(0x2855U, 0x0190U, (uint16_t)(acc));
    goto L_01e4;
L_012f:;
    acc = dsp_scale_fpu_calc_4(mem_rd16(0x2855U, 0x0100U), mem_rd16(0x2855U, 0x0102U));
    step_cnt = (uint16_t)(acc);
    if ((step_cnt) == (0x1U)) { goto L_014f; }
    acc = (uint16_t)(0x1U);
    goto L_0151;
L_014f:;
    acc = (uint16_t)((acc) - (acc));
L_0151:;
    mem_wr16(0x2855U, 0x0190U, (uint16_t)(acc));
    acc = dsp_acc_eval_5(slot_idx, status, frame_bp - 8, 0x1130U);
    acc = dsp_scale_fpu_calc_4(frame_bp - 8, 0x1130U);
    attr_val = (uint16_t)(acc);
    if ((attr_val) != (0x3U)) { goto L_01b5; }
    if ((step_cnt) != (0x3U)) { goto L_01b5; }
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xc)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xc) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    flags = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))) - (double)(int16_t)(cur_val));
    fp_acc = (fp_acc / (double)(int16_t)(flags));
    fp_val = (fp_acc);
    fp_acc = (double)(int16_t)(cur_val);
    fp_acc = ((double)(int16_t)(cur_val) + fp_val);
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (fp_acc));
L_01b5:;
    if ((step_cnt) == (0x1U)) { goto L_01cd; }
    goto L_01dc;
L_01cd:;
L_01dc:;
    acc = dsp_acc_eval_5(0U, 0U, 0U, 0U);
L_01e4:;
    return acc;
}

/* ============================================================================
 * CA44:01EA (phys 0xCA62A..0xCA6D2, size=169B)
 * Calibration step executor: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t cal_step_fpu_scale_2(void)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCA44U, ext_seg = 0xCA44U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)attr_val; (void)cur_val; (void)slot_idx; (void)status; (void)step_cnt; (void)tmp_val; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    cur_val = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg - 4)));
    tmp_val = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg - 4))));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    mem_wr16(0x2855U, 0x0100U, (uint16_t)((mem_rd16(0x2855U, 0x0100U)) - (0x4U)));
    acc = (uint16_t)(mem_rd16(0x2855U, 0x0100U));
    data_reg = (uint16_t)(mem_rd16(0x2855U, 0x0102U));
    attr_val = (uint16_t)(acc);
    step_cnt = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(0x019AU);
    data_seg = 0x2855U;
    fp_acc = mem_fpu_rd64(0x2855U, 0x019AU);
    fp_val = (mem_fpu_rd64(0x2855U, 0x019AU));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    limit_val = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 4)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 4))) - (double)(int16_t)(limit_val));
    fp_acc = (fp_acc / fp_val);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x20)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x20) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (fp_acc));
    if ((mem_rd16(0x2855U, 0x018CU)) == (0x0U)) { goto L_0279; }
    src_reg = (uint16_t)(0x018CU);
    ext_seg = 0x2855U;
    acc = (uint16_t)(mem_rd16(0x2855U, 0x018AU));
    acc = (uint16_t)((acc) - 1U);
    if ((acc) != (mem_rd16(0x2855U, 0x018CU))) { goto L_028d; }
L_0279:;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xCA44U, (uint16_t)(0x898)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xCA44U, (uint16_t)(0x898))) * mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (fp_acc));
L_028d:;
    return acc;
}

/* ============================================================================
 * CA44:0293 (phys 0xCA6D3..0xCA73E, size=108B)
 * Calibration step executor: process
 * ============================================================================ */
uint16_t cal_step_process_2(void)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCA44U, ext_seg = 0xCA44U;
    (void)cur_val; (void)status; (void)tmp_val;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 4)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg + 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = (uint16_t)(mem_rd16(0x2855U, 0x018CU));
    acc = (uint16_t)((acc) & (0x1U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(0x2855U, 0x018CU));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (slot_idx));
    acc = dsp_acc_eval_4(acc, data_reg, mem_rd16(0x2855U, 0x0186U), mem_rd16(0x2855U, 0x0188U), mem_rd16(data_seg, (uint16_t)(dst_reg + 2)), acc);
    mem_wr16(0x2855U, 0x0190U, (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * CA44:02FF (phys 0xCA73F..0xCA91F, size=481B)
 * Calibration step executor: fpu_compare (80287 FPU)
 * ============================================================================ */
uint16_t cal_step_fpu_compare(void)
{
    uint16_t attr_val = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCA44U, ext_seg = 0xCA44U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)cur_val; (void)tmp_val; (void)fp_acc; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 4)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg + 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    if ((acc) != (0x1U)) { goto L_035a; }
    acc = (uint16_t)(mem_rd16(0x2855U, 0x018CU));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (slot_idx));
    acc = dsp_acc_eval_5(mem_rd16(0x2855U, 0x0100U), mem_rd16(0x2855U, 0x0102U), acc, data_reg);
L_035a:;
    if (((mem_rd16(0x2855U, 0x018CU)) & (0x1U)) != (0U)) { goto L_037c; }
    acc = (uint16_t)(mem_rd16(0x2855U, 0x018CU));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (slot_idx));
    data_reg = (uint16_t)(status);
    chan_idx = (uint16_t)(acc);
    rec_seg = (uint16_t)(data_reg);
    acc = (uint16_t)(mem_rd16(0x2855U, 0x018CU));
    acc = (uint16_t)((acc) + 1U);
    goto L_0396;
L_037c:;
    acc = (uint16_t)(mem_rd16(0x2855U, 0x018CU));
    acc = (uint16_t)((acc) - 1U);
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (slot_idx));
    data_reg = (uint16_t)(status);
    chan_idx = (uint16_t)(acc);
    rec_seg = (uint16_t)(data_reg);
    acc = (uint16_t)(mem_rd16(0x2855U, 0x018CU));
L_0396:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (slot_idx));
    data_reg = (uint16_t)(status);
    range_lo = (uint16_t)(acc);
    mode_val = (uint16_t)(data_reg);
    acc = dsp_scale_fpu_calc_4(mem_rd16(0x2855U, 0x0100U), mem_rd16(0x2855U, 0x0102U));
    attr_val = (uint16_t)(acc);
    if ((attr_val) == (0x1U)) { goto L_03c6; }
    acc = (uint16_t)(0x1U);
    goto L_03c8;
L_03c6:;
    acc = (uint16_t)((acc) - (acc));
L_03c8:;
    mem_wr16(0x2855U, 0x0190U, (uint16_t)(acc));
    acc = dsp_acc_eval_5(range_lo, mode_val, frame_bp - 0x12, 0x1130U);
    acc = dsp_scale_fpu_calc_4(frame_bp - 0x12, 0x1130U);
    limit_val = (uint16_t)(acc);
    if ((attr_val) != (0x3U)) { goto L_0416; }
    if ((limit_val) != (0x3U)) { goto L_0416; }
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    cmp_lhs = ((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))) < ((double)(int16_t)(flags))) ? 0U : (((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))) > ((double)(int16_t)(flags))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_0442; }
    goto L_042a;
L_0416:;
    dst_reg = (uint16_t)(limit_val);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (attr_val));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    if ((mem_rd16(0xCA44U, (uint16_t)(dst_reg + 0x8d0))) == (0x0U)) { goto L_0442; }
L_042a:;
    acc = dsp_acc_eval_5(mem_rd16(0x2855U, 0x0100U), mem_rd16(0x2855U, 0x0102U), range_lo, mode_val);
L_0442:;
    acc = dsp_acc_eval_5(chan_idx, rec_seg, frame_bp - 0x16, 0x1130U);
    acc = dsp_scale_fpu_calc_4(frame_bp - 0x16, 0x1130U);
    step_cnt = (uint16_t)(acc);
    if ((attr_val) != (0x3U)) { goto L_0489; }
    if ((step_cnt) != (0x3U)) { goto L_0489; }
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    cmp_lhs = ((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))) < ((double)(int16_t)(rec_off))) ? 0U : (((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))) > ((double)(int16_t)(rec_off))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_04b5; }
    goto L_049d;
L_0489:;
    dst_reg = (uint16_t)(step_cnt);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (attr_val));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    if ((mem_rd16(0xCA44U, (uint16_t)(dst_reg + 0x8b0))) == (0x0U)) { goto L_04b5; }
L_049d:;
    acc = dsp_acc_eval_5(mem_rd16(0x2855U, 0x0100U), mem_rd16(0x2855U, 0x0102U), chan_idx, rec_seg);
L_04b5:;
    acc = (uint16_t)(mem_rd16(0x2855U, 0x018CU));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (slot_idx));
    acc = dsp_acc_eval_5(acc, status, mem_rd16(0x2855U, 0x0100U), mem_rd16(0x2855U, 0x0102U));
    return acc;
}

/* ============================================================================
 * CA44:04E0 (phys 0xCA920..0xCA95B, size=60B)
 * Calibration step executor: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t cal_step_fpu_calc_2(void)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCA44U, ext_seg = 0xCA44U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)slot_idx; (void)status; (void)fp_acc; (void)fp_tmp;
    acc = (uint16_t)(mem_rd16(0x2855U, 0x0100U));
    data_reg = (uint16_t)(mem_rd16(0x2855U, 0x0102U));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F9E6_00A0(0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
    return acc;
}

/* ============================================================================
 * CA44:051C (phys 0xCA95C..0xCAADA, size=383B)
 * Calibration step executor: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t cal_step_fpu_scale_3(void)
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
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCA44U, ext_seg = 0xCA44U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)chan_idx; (void)err_code; (void)flags; (void)limit_val; (void)mode_val; (void)range_hi; (void)rec_off; (void)slot_idx; (void)status; (void)step_cnt; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    flags = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 4)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg + 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    rec_seg = (uint16_t)(acc);
    rec_off = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    acc = (uint16_t)((acc) + (0x4U));
    step_cnt = (uint16_t)(acc);
    limit_val = (uint16_t)(data_reg);
    acc = (uint16_t)(tmp_val);
    data_reg = (uint16_t)(cur_val);
    acc = (uint16_t)((acc) + (0x8U));
    mode_val = (uint16_t)(acc);
    chan_idx = (uint16_t)(data_reg);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x1c)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x1c) + 2U));
    acc = (uint16_t)(mem_rd16(0x2855U, 0x018CU));
    if ((int16_t)(acc) >= (int16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)))) { goto L_05ae; }
    acc = (uint16_t)(mem_rd16(0x2855U, 0x018CU));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (rec_seg));
    goto L_068d;
L_05ae:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x1c)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x1c) + 2U));
    acc = (uint16_t)(mem_rd16(0x2855U, 0x018CU));
    if ((acc) == (mem_rd16(ext_seg, (uint16_t)(src_reg)))) { goto L_05c0; }
    goto L_0695;
L_05c0:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x1c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x1c) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg))) + 1U));
    acc = dsp_scale_fpu_calc_4(mem_rd16(0x2855U, 0x0100U), mem_rd16(0x2855U, 0x0102U));
    range_lo = (uint16_t)(acc);
    if ((mem_rd16(0x2855U, 0x018CU)) != (0x0U)) { goto L_0619; }
    if ((range_lo) == (0x3U)) { goto L_05ef; }
    fp_acc = 0.0;
    goto L_0600;
L_05ef:;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))) / mem_fpu_rd64_bits(mem_rd64(0xCA44U, (uint16_t)(0x898))));
L_0600:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xc) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (fp_acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (fp_acc));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    fp_acc = 0.0;
    goto L_066d;
L_0619:;
    if ((range_lo) != (0x3U)) { goto L_0670; }
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))) / mem_fpu_rd64_bits(mem_rd64(0xCA44U, (uint16_t)(0x898))));
    attr_val = (uint16_t)(int16_t)(fp_acc);
    acc = (uint16_t)(mem_rd16(0x2855U, 0x0100U));
    data_reg = (uint16_t)(mem_rd16(0x2855U, 0x0102U));
    err_code = (uint16_t)(acc);
    range_hi = (uint16_t)(data_reg);
    src_reg = (uint16_t)(0x0192U);
    ext_seg = 0x2855U;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xc) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))) + (double)(int16_t)(attr_val));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    fp_acc = (fp_acc + mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (fp_acc));
    fp_acc = (fp_acc * mem_fpu_rd64(0x2855U, 0x0192U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x22)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x22) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (fp_acc));
    fp_acc = (double)(int16_t)(attr_val);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xc) + 2U));
L_066d:;
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (fp_acc));
L_0670:;
    acc = (uint16_t)(mem_rd16(0x2855U, 0x018CU));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (rec_seg));
L_068d:;
    acc = dsp_acc_eval_5(0U, 0U, 0U, 0U);
L_0695:;
    return acc;
}

/* ============================================================================
 * CA44:069B (phys 0xCAADB..0xCAB16, size=60B)
 * Calibration step executor: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t cal_step_fpu_calc_3(void)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCA44U, ext_seg = 0xCA44U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)slot_idx; (void)status; (void)fp_acc; (void)fp_tmp;
    acc = (uint16_t)(mem_rd16(0x2855U, 0x0100U));
    data_reg = (uint16_t)(mem_rd16(0x2855U, 0x0102U));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F9E6_008C(0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
    return acc;
}

/* ============================================================================
 * CA44:06D7 (phys 0xCAB17..0xCAB52, size=60B)
 * Calibration step executor: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t cal_step_fpu_calc_4(void)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCA44U, ext_seg = 0xCA44U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)slot_idx; (void)status; (void)fp_acc; (void)fp_tmp;
    acc = (uint16_t)(mem_rd16(0x2855U, 0x0100U));
    data_reg = (uint16_t)(mem_rd16(0x2855U, 0x0102U));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F9E6_0078(0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
    return acc;
}

/* ============================================================================
 * CA44:0713 (phys 0xCAB53..0xCAB83, size=49B)
 * Calibration step executor: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t cal_step_fpu_calc_5(void)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCA44U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)slot_idx; (void)status; (void)fp_tmp;
    acc = (uint16_t)(mem_rd16(0x2855U, 0x0100U));
    data_reg = (uint16_t)(mem_rd16(0x2855U, 0x0102U));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = dsp_scale_fpu_calc_3(mem_rd16(0x2855U, 0x0100U), mem_rd16(0x2855U, 0x0102U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (fp_acc));
    return acc;
}

/* ============================================================================
 * CA44:0744 (phys 0xCAB84..0xCABB9, size=54B)
 * Calibration step executor: process
 * ============================================================================ */
uint16_t cal_step_process_3(uint16_t slot_id, uint16_t mod_idx, uint16_t cal_code, uint16_t buf_off, uint16_t buf_seg, uint16_t flags)
{
    uint16_t acc = 0U;
    acc = (uint16_t)(buf_seg);
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    if ((int16_t)(acc) < (int16_t)(flags)) { goto L_075c; }
    acc = (uint16_t)(flags);
    acc = (uint16_t)((acc) - 1U);
    acc = (uint16_t)((uint16_t)((int16_t)(acc) >> ((0x1U) & 15U)));
    buf_seg = (uint16_t)(acc);
L_075c:;
    acc = call_bank1_api(0x951BU, 0x08C1U, slot_id, mod_idx, cal_code, buf_off); /* wfm_boxcar_smooth */
    return acc;
}

/* ============================================================================
 * CA44:077A (phys 0xCABBA..0xCAC75, size=188B)
 * Calibration step executor: copy_buf (80287 FPU)
 * ============================================================================ */
uint16_t cal_step_copy_buf(uint16_t slot_id, uint16_t mod_idx, uint16_t cal_code, uint16_t buf_off, uint16_t buf_seg)
{
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCA44U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp; (void)dst_reg; (void)data_seg;
    dst_reg = (uint16_t)(0x0192U);
    data_seg = 0x2855U;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xCA44U, (uint16_t)(0x8a4)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xCA44U, (uint16_t)(0x8a4))) * mem_fpu_rd64(0x2855U, 0x0192U));
    fp_scale = (fp_acc);
    fp_acc = (double)(int16_t)(buf_seg);
    fp_acc = ((double)(int16_t)(buf_seg) / fp_scale);
    fp_val = (fp_acc);
    cmp_lhs = ((fp_acc) < ((double)(int16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x1a))))) ? 0U : (((fp_acc) > ((double)(int16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x1a))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_07b4; }
    acc = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x1a)));
    acc = (uint16_t)((acc) - 1U);
    status = (uint16_t)(acc);
    goto L_07d2;
L_07b4:;
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F7CB_002F(0U);
    status = (uint16_t)(acc);
    if (((status) & (0x1U)) != (0U)) { goto L_07d2; }
    status = (uint16_t)((status) + 1U);
L_07d2:;
    if ((int16_t)(status) < (int16_t)(0x2U)) { goto L_0819; }
    status = (uint16_t)((uint16_t)((int16_t)(status) >> ((0x1U) & 15U)));
    acc = call_bank1_api(0x951BU, 0x08C1U, slot_id, mod_idx, mem_rd16(0x27EBU, 0x0126U), mem_rd16(0x27EBU, 0x0128U)); /* wfm_boxcar_smooth */
    acc = call_bank1_api(0x951BU, 0x08C1U, mem_rd16(0x27EBU, 0x0126U), mem_rd16(0x27EBU, 0x0128U), cal_code, buf_off); /* wfm_boxcar_smooth */
    goto L_0830;
L_0819:;
    acc = rom_memcpy_words(5U, cal_code, buf_off, slot_id, mod_idx, mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x1a)));
L_0830:;
    return acc;
}

/* ============================================================================
 * CA44:0836 (phys 0xCAC76..0xCACB1, size=60B)
 * Calibration step executor: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t cal_step_fpu_calc_6(void)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCA44U, ext_seg = 0xCA44U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)slot_idx; (void)status; (void)fp_acc; (void)fp_tmp;
    acc = (uint16_t)(mem_rd16(0x2855U, 0x0100U));
    data_reg = (uint16_t)(mem_rd16(0x2855U, 0x0102U));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F9E6_00D4(0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
    return acc;
}

/* ============================================================================
 * CA44:0872 (phys 0xCACB2..0xCACBA, size=9B)
 * Calibration step executor: get_state
 * ============================================================================ */
uint16_t cal_step_get_state(void)
{
    uint16_t acc = 0U;
    return acc;
}

/* ============================================================================
 * CCBC:04A9 (phys 0xCD069..0xCD081, size=25B)
 * Waveform scheduler DSP dispatch: get_state
 * ============================================================================ */
uint16_t wfm_sched_dsp_get_state(uint16_t wfm_id)
{
    uint16_t acc = 0U, src_reg = 0U;
    src_reg = (uint16_t)(wfm_id);
    if ((src_reg) != (0x1000U)) { goto L_04bc; }
    acc = (uint16_t)(0x1400U);
    goto L_04be;
L_04bc:;
    acc = (uint16_t)(src_reg);
L_04be:;
    return acc;
}

/* ============================================================================
 * CCBC:04C2 (phys 0xCD082..0xCD0DA, size=89B)
 * Waveform scheduler DSP dispatch: process
 * ============================================================================ */
uint16_t wfm_sched_dsp_process(uint16_t wfm_id)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCCBCU;
    (void)wfm_id;
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_04c9:;
    if ((int16_t)(src_reg) >= (int16_t)(mem_rd16(0x2884U, 0x002CU))) { goto L_0517; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCCBCU, (uint16_t)(0x544))));
    data_seg = (uint16_t)(mem_rd16(0xCCBCU, (uint16_t)(0x546)));
    acc = param_wfm_attr_set(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0x4U, frame_bp + 0xa, 0x1130U);
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCCBCU, (uint16_t)(0x544))));
    data_seg = (uint16_t)(mem_rd16(0xCCBCU, (uint16_t)(0x546)));
    acc = param_wfm_attr_set(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0x2U, frame_bp + 0xa, 0x1130U);
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_04c9;
L_0517:;
    return acc;
}

/* ============================================================================
 * CCBC:051B (phys 0xCD0DB..0xCD0FE, size=36B)
 * Waveform scheduler DSP dispatch: get_state
 * ============================================================================ */
uint16_t wfm_sched_dsp_get_state_2(uint16_t wfm_id)
{
    uint16_t acc = 0U;
    acc = trace_base_process_3(wfm_id);
    acc = channel_cfg_eval_3();
    acc = wfm_sched_dsp_process(0U);
    return acc;
}

/* ============================================================================
 * CD11:0000 (phys 0xCD110..0xCD49D, size=910B)
 * DSP window/averaging label & filter: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t dsp_win_fpu_calc(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t attr_val = 0U;
    uint16_t cfg_word = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t mask_bits = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCD11U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)attr_val; (void)flags; (void)range_lo; (void)fp_acc; (void)fp_tmp; (void)data_reg;
    src_reg = (uint16_t)(wfm_id);
    acc = param_trace_state_get(src_reg, 0x4U, frame_bp - 0x30, 0x1130U);
    if ((rec_seg) == (0x0U)) { goto L_0037; }
    acc = rom_sub_F98B_0000(4U, buf_off, buf_seg, 0x7B4U, 0xCD11U);
L_0037:;
    acc = param_cursor_cfg_get(src_reg, 0U, frame_bp - 0x34, 0x1130U);
    acc = param_trace_desc_get(src_reg, 0x1U, frame_bp - 0x32, 0x1130U);
    acc = param_trace_state_get(src_reg, 0U, frame_bp - 0x88, 0x1130U);
    acc = param_channel_cfg_get(src_reg, 0x7U, frame_bp - 0x3c, 0x1130U);
    acc = param_trace_desc_get(src_reg, 0xEU, frame_bp - 8, 0x1130U);
    acc = param_trace_desc_get(src_reg, 0xFU, frame_bp - 0xc, 0x1130U);
    if ((step_cnt) != (0x1U)) { goto L_00bb; }
    acc = trace_desc_process_4(src_reg);
    if ((acc) != (0x1U)) { goto L_00bb; }
    tmp_val = (uint16_t)(0x1U);
L_00bb:;
    acc = param_trace_desc_get(src_reg, 0x4U, frame_bp - 0x40, 0x1130U);
    acc = param_trace_desc_get(src_reg, 0x6U, frame_bp - 0x44, 0x1130U);
    acc = rom_display_lock_update(0U);
    acc = meas_db_coord(frame_bp - 2, 0x1130U, frame_bp - 4, 0x1130U, frame_bp - 6, 0x1130U);
    acc = param_trace_state_set(src_reg, 0U, buf_off, buf_seg);
    if ((mem_rd16(0x264BU, 0x0034U)) == (0x0U)) { goto L_0188; }
    if ((rec_seg) == (0x0U)) { goto L_0130; }
    acc = rom_sub_F98B_0000(4U, frame_bp - 0x88, 0x1130U, 0x7B4U, 0xCD11U);
L_0130:;
    acc = param_trace_state_set(src_reg, 0U, frame_bp - 0x88, 0x1130U);
    range_lo = (uint16_t)(0x0U);
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0144U));
    if ((acc) != (0x2U)) { goto L_0164; }
    if ((mode_val) != (0x0U)) { goto L_015e; }
    acc = (uint16_t)(0x1U);
    goto L_0161;
L_015e:;
    acc = (uint16_t)(0x2U);
L_0161:;
    range_lo = (uint16_t)(acc);
L_0164:;
    acc = param_channel_cfg_set(src_reg, 0x9U, frame_bp - 0x36, 0x1130U);
    acc = param_trace_desc_set(src_reg, 0x1U, frame_bp - 0x32, 0x1130U);
L_0188:;
    acc = param_channel_cfg_set(src_reg, 0x7U, frame_bp - 0x3c, 0x1130U);
    acc = tbc_sync_fpu_scale(src_reg, 0U);
    acc = param_trace_desc_get(src_reg, 0x29U, frame_bp - 0x3a, 0x1130U);
    acc = param_trace_desc_set(src_reg, 0x1EU, frame_bp - 0x3a, 0x1130U);
    range_hi = (uint16_t)(0x1U);
    acc = param_trace_desc_set(src_reg, 0x21U, frame_bp - 0x38, 0x1130U);
    acc = param_trace_desc_set(src_reg, 0x1FU, frame_bp - 0x38, 0x1130U);
    acc = meas_db_needs_recalc_impl(src_reg);
    if ((acc) != (0x1U)) { goto L_020a; }
    meas_db_recalc();
L_020a:;
    if ((chan_idx) != (0x3U)) { goto L_0222; }
    acc = param_trace_desc_set(src_reg, 0x1U, frame_bp - 0x32, 0x1130U);
L_0222:;
    acc = (uint16_t)(src_reg);
    acc = (uint16_t)((acc) + 1U);
    flags = (uint16_t)(acc);
    acc = (uint16_t)(mode_val);
    attr_val = (uint16_t)(acc);
    acc = exec_cmd_065_disp_panel_get_state(frame_bp - 0x2e, 0x1130U);
    if ((tmp_val) != (0x1U)) { goto L_0253; }
    acc = param_trace_desc_set(src_reg, 0xEU, frame_bp - 8, 0x1130U);
L_0253:;
    acc = param_trace_desc_set(src_reg, 0x4U, frame_bp - 0x40, 0x1130U);
    acc = param_trace_desc_set(src_reg, 0x6U, frame_bp - 0x44, 0x1130U);
    fp_acc = (double)(int16_t)(cfg_word);
    acc = rom_fpu_check_exception(2U, frame_bp - 0x48, 0x1130U);
    acc = tbc_cmd_fpu_calc(src_reg, 0U, 0U, 0U, 0U, 0U, 0U, 0U);
    fp_acc = (double)(int16_t)(mask_bits);
    acc = rom_fpu_check_exception(0U);
    acc = cal_verify_fpu_calc_3(src_reg, 0U, 0U, 0U, 0U, 0U);
    acc = meas_db_process_2(status, slot_idx, cur_val);
    acc = param_wfm_attr_get(src_reg, 0x8U, frame_bp - 0xa, 0x1130U);
    if ((limit_val) != (0x3U)) { goto L_02e6; }
    range_hi = (uint16_t)(0x0U);
    acc = param_wfm_attr_set(src_reg, 0x4U, frame_bp - 0x38, 0x1130U);
L_02e6:;
    if ((rec_seg) != (0x0U)) { goto L_0329; }
    range_hi = (uint16_t)(0x0U);
L_02f1:;
    if ((int16_t)(range_hi) >= (int16_t)(0x8U)) { goto L_0352; }
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCD11U, (uint16_t)(0x7ae))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(range_hi);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCD11U, (uint16_t)(0x7aa))));
    data_seg = (uint16_t)(mem_rd16(0xCD11U, (uint16_t)(0x7ac)));
    dst_reg = (uint16_t)((dst_reg) + (cnt_reg));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10)));
    if ((acc) != (0x1U)) { goto L_0324; }
    acc = trig_ext_fpu_scale(range_hi);
L_0324:;
    range_hi = (uint16_t)((range_hi) + 1U);
    goto L_02f1;
L_0329:;
    rec_seg = (uint16_t)((rec_seg) - 1U);
    acc = param_scale_engine_get(rec_seg, 0U, frame_bp - 0x50, 0x1130U);
    acc = param_scale_engine_set(rec_seg, 0U, frame_bp - 0x50, 0x1130U);
L_0352:;
    acc = (uint16_t)(mem_rd16(0x265EU, 0x006CU));
    flags = (uint16_t)(acc);
    ui_notify_change();
    acc = rom_display_unlock_update(0U);
    range_hi = (uint16_t)(0x1U);
    acc = param_acq_display_set(0x23U, 0x3U, frame_bp - 0x38, 0x1130U);
    return acc;
}

/* ============================================================================
 * CD11:038E (phys 0xCD49E..0xCD59D, size=256B)
 * DSP window/averaging label & filter: process
 * ============================================================================ */
uint16_t dsp_win_process(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCD11U;
    (void)cur_val; (void)tmp_val;
    acc = (uint16_t)(frame_bp - 0x44);
    data_reg = (uint16_t)(0x1130U);
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = param_trace_state_get(wfm_id, 0U, acc, data_reg);
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_03b3:;
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)((dst_reg) + (slot_idx));
    data_seg = (uint16_t)(status);
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg))) != (0x28U)) { goto L_03c3; }
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_03b3;
L_03c3:;
    if ((sample_cnt) != (0x1U)) { goto L_03ee; }
    acc = (uint16_t)(src_reg);
    acc = (uint16_t)((acc) + (slot_idx));
    acc = rom_str_ncopy(5U, acc, status, buf_off, buf_seg, 0x4U);
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    goto L_0475;
L_03ee:;
    step_cnt = (uint16_t)(0x32U);
    acc = param_trace_state_get(wfm_id, 0x4U, frame_bp - 0xa, 0x1130U);
    if ((limit_val) == (0x0U)) { goto L_041d; }
    acc = rom_str_len(2U, 0x7B4U, 0xCD11U);
    step_cnt = (uint16_t)((step_cnt) - (acc));
L_041d:;
    acc = rom_str_len(2U, slot_idx, status);
    if ((int16_t)(acc) <= (int16_t)(step_cnt)) { goto L_0447; }
    acc = rom_report_instrument_error(5U, 0xE4U, acc, 0U, acc, 0xFFFFU);
    goto L_0488;
L_0447:;
    acc = rom_str_ncopy(5U, frame_bp - 0x48, 0x1130U, buf_off, buf_seg, 0x4U);
    acc = rom_sub_F98B_0000(4U, frame_bp - 0x48, 0x1130U, 0x7BCU, 0xCD11U);
    acc = (uint16_t)(frame_bp - 0x48);
    data_reg = (uint16_t)(0x1130U);
L_0475:;
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    acc = dsp_win_fpu_calc(wfm_id, acc, data_reg);
L_0488:;
    return acc;
}

/* ============================================================================
 * CD11:048E (phys 0xCD59E..0xCD60A, size=109B)
 * DSP window/averaging label & filter: process
 * ============================================================================ */
uint16_t dsp_win_process_2(uint16_t wfm_id)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCD11U;
    acc = param_trace_state_get(wfm_id, 0U, frame_bp - 0x3c, 0x1130U);
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_04ab:;
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)((dst_reg) + (frame_bp));
    data_seg = (uint16_t)(0x1130U);
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg - 0x3c))) != (0x28U)) { goto L_04ba; }
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_04ab;
L_04ba:;
    acc = (uint16_t)(src_reg);
    acc = (uint16_t)((acc) + (0x4U));
    acc = (uint16_t)((acc) + (frame_bp));
    data_reg = (uint16_t)(0x1130U);
    acc = (uint16_t)((acc) - (0x3CU));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = rom_str_len(2U, acc, data_reg);
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) - 1U);
    dst_reg = (uint16_t)((dst_reg) - (src_reg));
    dst_reg = (uint16_t)((dst_reg) + (slot_idx));
    data_seg = (uint16_t)(status);
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    acc = dsp_win_fpu_calc(wfm_id, slot_idx, status);
    return acc;
}

/* ============================================================================
 * CD11:04FB (phys 0xCD60B..0xCD6F7, size=237B)
 * DSP window/averaging label & filter: process
 * ============================================================================ */
uint16_t dsp_win_process_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    acc = param_trace_desc_get(wfm_id, 0x2U, frame_bp - 2, 0x1130U);
    acc = param_trace_desc_get(wfm_id, 0x3U, frame_bp - 8, 0x1130U);
    if ((tmp_val) != (0x0U)) { goto L_056c; }
    acc = param_trig_source_get(status, 0x1U, frame_bp - 0xa, 0x1130U);
    if ((limit_val) != (0x9U)) { goto L_0570; }
    acc = param_trig_source_get(status, 0x2U, frame_bp - 4, 0x1130U);
    acc = (uint16_t)(slot_idx);
    if ((acc) == (buf_off)) { goto L_05df; }
    if ((acc) == (buf_seg)) { goto L_05df; }
L_056c:;
    acc = (uint16_t)((acc) - (acc));
    goto L_05e2;
L_0570:;
    if ((limit_val) != (0x8U)) { goto L_056c; }
    acc = param_trig_source_get(status, 0x6U, frame_bp - 6, 0x1130U);
    acc = param_trig_source_get(status, 0x7U, frame_bp - 8, 0x1130U);
    if ((tmp_val) != (0x0U)) { goto L_056c; }
    acc = param_trig_source_get(cur_val, 0x1U, frame_bp - 0xa, 0x1130U);
    if ((limit_val) != (0x9U)) { goto L_056c; }
    acc = param_trig_source_get(cur_val, 0x2U, frame_bp - 4, 0x1130U);
    acc = (uint16_t)(slot_idx);
    if ((acc) == (buf_off)) { goto L_05df; }
    if ((acc) != (buf_seg)) { goto L_056c; }
L_05df:;
    acc = (uint16_t)(0x1U);
L_05e2:;
    return acc;
}

/* ============================================================================
 * CD11:05E8 (phys 0xCD6F8..0xCD75A, size=99B)
 * DSP window/averaging label & filter: process
 * ============================================================================ */
uint16_t dsp_win_process_4(uint16_t wfm_id)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    acc = param_wfm_attr_get(wfm_id, 0x1U, frame_bp - 2, 0x1130U);
    if ((status) != (0x0U)) { goto L_0643; }
    acc = param_trace_desc_get(wfm_id, 0x1U, frame_bp - 6, 0x1130U);
    if ((cur_val) == (0x1U)) { goto L_0643; }
    acc = param_wfm_attr_get(wfm_id, 0x8U, frame_bp - 4, 0x1130U);
    if ((slot_idx) == (0x2U)) { goto L_0643; }
    acc = (uint16_t)(0x1U);
    goto L_0645;
L_0643:;
    acc = (uint16_t)((acc) - (acc));
L_0645:;
    return acc;
}

/* ============================================================================
 * CD11:064B (phys 0xCD75B..0xCD77F, size=37B)
 * DSP window/averaging label & filter: get_state
 * ============================================================================ */
uint16_t dsp_win_get_state(uint16_t wfm_id)
{
    uint16_t acc = 0U;
    acc = dsp_win_get_state_6(wfm_id);
    acc = dsp_win_process(wfm_id, 0x7BEU, 0xCD11U, acc);
    return acc;
}

/* ============================================================================
 * CD11:0670 (phys 0xCD780..0xCD7A4, size=37B)
 * DSP window/averaging label & filter: get_state
 * ============================================================================ */
uint16_t dsp_win_get_state_2(uint16_t wfm_id)
{
    uint16_t acc = 0U;
    acc = dsp_win_get_state_5(wfm_id);
    acc = dsp_win_process(wfm_id, 0x7C3U, 0xCD11U, acc);
    return acc;
}

/* ============================================================================
 * CD11:0695 (phys 0xCD7A5..0xCD7B8, size=20B)
 * DSP window/averaging label & filter: get_state
 * ============================================================================ */
uint16_t dsp_win_get_state_3(uint16_t wfm_id)
{
    uint16_t acc = 0U;
    acc = dsp_win_process_2(wfm_id);
    return acc;
}

/* ============================================================================
 * CD11:06A9 (phys 0xCD7B9..0xCD7CC, size=20B)
 * DSP window/averaging label & filter: get_state
 * ============================================================================ */
uint16_t dsp_win_get_state_4(uint16_t wfm_id)
{
    uint16_t acc = 0U;
    acc = dsp_win_process_2(wfm_id);
    return acc;
}

/* ============================================================================
 * CD11:06BD (phys 0xCD7CD..0xCD7E8, size=28B)
 * DSP window/averaging label & filter: get_state
 * ============================================================================ */
uint16_t dsp_win_get_state_5(uint16_t wfm_id)
{
    uint16_t acc = 0U;
    acc = dsp_win_process_3(wfm_id, 0xCU, 0x1U);
    return acc;
}

/* ============================================================================
 * CD11:06D9 (phys 0xCD7E9..0xCD804, size=28B)
 * DSP window/averaging label & filter: get_state
 * ============================================================================ */
uint16_t dsp_win_get_state_6(uint16_t wfm_id)
{
    uint16_t acc = 0U;
    acc = dsp_win_process_3(wfm_id, 0xDU, 0x3U);
    return acc;
}

/* ============================================================================
 * CD11:06F5 (phys 0xCD805..0xCD818, size=20B)
 * DSP window/averaging label & filter: get_state
 * ============================================================================ */
uint16_t dsp_win_get_state_7(uint16_t wfm_id)
{
    uint16_t acc = 0U;
    acc = dsp_win_process_4(wfm_id);
    return acc;
}

/* ============================================================================
 * CD11:0709 (phys 0xCD819..0xCD82C, size=20B)
 * DSP window/averaging label & filter: get_state
 * ============================================================================ */
uint16_t dsp_win_get_state_8(uint16_t wfm_id)
{
    uint16_t acc = 0U;
    acc = dsp_win_process_4(wfm_id);
    return acc;
}

/* ============================================================================
 * CD11:071D (phys 0xCD82D..0xCD86E, size=66B)
 * DSP window/averaging label & filter: coord
 * ============================================================================ */
uint16_t dsp_win_coord(uint16_t wfm_id)
{
    uint16_t acc = 0U;
    acc = dsp_win_get_state_5(wfm_id);
    if ((acc) != (0x1U)) { goto L_073f; }
    acc = dsp_win_process_2(wfm_id);
    goto L_075b;
L_073f:;
    acc = dsp_win_get_state_6(wfm_id);
    acc = dsp_win_process(wfm_id, 0x7C8U, 0xCD11U, acc);
L_075b:;
    return acc;
}

/* ============================================================================
 * CD11:075F (phys 0xCD86F..0xCD8B0, size=66B)
 * DSP window/averaging label & filter: coord
 * ============================================================================ */
uint16_t dsp_win_coord_2(uint16_t wfm_id)
{
    uint16_t acc = 0U;
    acc = dsp_win_get_state_6(wfm_id);
    if ((acc) != (0x1U)) { goto L_0781; }
    acc = dsp_win_process_2(wfm_id);
    goto L_079d;
L_0781:;
    acc = dsp_win_get_state_5(wfm_id);
    acc = dsp_win_process(wfm_id, 0x7CDU, 0xCD11U, acc);
L_079d:;
    return acc;
}

/* ============================================================================
 * CD8F:0040 (phys 0xCD930..0xCD9C7, size=152B)
 * DSP FIR/convolution kernel: init_fields
 * ============================================================================ */
uint16_t dsp_fir_init_fields(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCD8FU, ext_seg = 0xCD8FU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)scale_idx; (void)mode; (void)flags; (void)cur_val; (void)slot_idx; (void)status; (void)tmp_val;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x14)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x14) + 2U));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    data_reg = (uint16_t)(ext_seg);
    cur_val = (uint16_t)(data_reg);
    tmp_val = (uint16_t)(src_reg);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    data_reg = (uint16_t)(ext_seg);
    status = (uint16_t)(data_reg);
    slot_idx = (uint16_t)(src_reg);
    cnt_reg = (uint16_t)(wfm_id);
    if ((cnt_reg) == (0x0U)) { goto L_00d2; }
L_0069:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    (void)int_disable();
    base_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)((dst_reg) + 1U);
    dst_reg = (uint16_t)((dst_reg) + 1U);
    src_reg = (uint16_t)((src_reg) + 1U);
    src_reg = (uint16_t)((src_reg) + 1U);
    slot_idx = (uint16_t)(src_reg);
    acc = (uint16_t)(data_reg);
    acc = (uint16_t)((acc) + 1U);
    if ((int16_t)(acc) <= (int16_t)(0x8002U)) { goto L_009f; }
    acc = (uint16_t)(base_reg);
    acc = (uint16_t)((acc) + 1U);
    if ((int16_t)(acc) <= (int16_t)(0x8002U)) { goto L_00be; }
    acc = (uint16_t)(base_reg);
    acc = (uint16_t)((acc) + (data_reg));
    if (((int32_t)(int16_t)(cmp_lhs) - (int32_t)(int16_t)(cmp_rhs) == (int16_t)((cmp_lhs) - (cmp_rhs)))) { goto L_00c5; }
    if ((uint16_t)(cmp_lhs) < (uint16_t)(cmp_rhs)) { goto L_0099; }
    acc = (uint16_t)(0x7FFFU);
    goto L_00c5;
L_0099:;
    acc = (uint16_t)(0x8001U);
    goto L_00c5;
L_009f:;
    acc = (uint16_t)((acc) ^ (0x8000U));
    base_reg = (uint16_t)((base_reg) + 1U);
    if ((int16_t)(base_reg) <= (int16_t)(0x8002U)) { goto L_00ac; }
    base_reg = (uint16_t)(0x8003U);
L_00ac:;
    base_reg = (uint16_t)((base_reg) & (0x3U));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)((base_reg) + (acc));
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(mem_rd16(0xCD8FU, (uint16_t)(base_reg)));
    goto L_00c5;
L_00be:;
    base_reg = (uint16_t)(acc);
    acc = (uint16_t)(0x3U);
    goto L_00ac;
L_00c5:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    mem_wr16(ext_seg, (uint16_t)(src_reg), (uint16_t)(acc));
    src_reg = (uint16_t)((src_reg) + 1U);
    src_reg = (uint16_t)((src_reg) + 1U);
    tmp_val = (uint16_t)(src_reg);
    if (--cnt_reg != 0U) { goto L_0069; }
L_00d2:;
    return acc;
}

/* ============================================================================
 * CD8F:00D8 (phys 0xCD9C8..0xCDA60, size=153B)
 * DSP FIR/convolution kernel: init_fields
 * ============================================================================ */
uint16_t dsp_fir_init_fields_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCD8FU, ext_seg = 0xCD8FU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)scale_idx; (void)mode; (void)flags; (void)cur_val; (void)slot_idx; (void)status; (void)tmp_val;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x14)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x14) + 2U));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    data_reg = (uint16_t)(ext_seg);
    cur_val = (uint16_t)(data_reg);
    tmp_val = (uint16_t)(src_reg);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    data_reg = (uint16_t)(ext_seg);
    status = (uint16_t)(data_reg);
    slot_idx = (uint16_t)(src_reg);
    cnt_reg = (uint16_t)(wfm_id);
    if ((cnt_reg) == (0x0U)) { goto L_016b; }
L_0101:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    (void)int_disable();
    base_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)((dst_reg) + 1U);
    dst_reg = (uint16_t)((dst_reg) + 1U);
    src_reg = (uint16_t)((src_reg) + 1U);
    src_reg = (uint16_t)((src_reg) + 1U);
    slot_idx = (uint16_t)(src_reg);
    acc = (uint16_t)(data_reg);
    acc = (uint16_t)((acc) + 1U);
    if ((int16_t)(acc) <= (int16_t)(0x8002U)) { goto L_0137; }
    acc = (uint16_t)(base_reg);
    acc = (uint16_t)((acc) + 1U);
    if ((int16_t)(acc) <= (int16_t)(0x8002U)) { goto L_0157; }
    acc = (uint16_t)(base_reg);
    acc = (uint16_t)((acc) - (data_reg));
    if (((int32_t)(int16_t)(cmp_lhs) - (int32_t)(int16_t)(cmp_rhs) == (int16_t)((cmp_lhs) - (cmp_rhs)))) { goto L_015e; }
    if ((uint16_t)(cmp_lhs) < (uint16_t)(cmp_rhs)) { goto L_0131; }
    acc = (uint16_t)(0x8001U);
    goto L_015e;
L_0131:;
    acc = (uint16_t)(0x7FFFU);
    goto L_015e;
L_0137:;
    acc = (uint16_t)((acc) ^ (0x8000U));
    base_reg = (uint16_t)((base_reg) + 1U);
    if ((int16_t)(base_reg) <= (int16_t)(0x8002U)) { goto L_0144; }
    base_reg = (uint16_t)(0x8003U);
L_0144:;
    base_reg = (uint16_t)((base_reg) & (0x3U));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)((base_reg) + (acc));
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(mem_rd16(0xCD8FU, (uint16_t)(base_reg + 0x20)));
    goto L_015e;
L_0157:;
    base_reg = (uint16_t)(acc);
    acc = (uint16_t)(0x3U);
    goto L_0144;
L_015e:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    mem_wr16(ext_seg, (uint16_t)(src_reg), (uint16_t)(acc));
    src_reg = (uint16_t)((src_reg) + 1U);
    src_reg = (uint16_t)((src_reg) + 1U);
    tmp_val = (uint16_t)(src_reg);
    if (--cnt_reg != 0U) { goto L_0101; }
L_016b:;
    return acc;
}

/* ============================================================================
 * CD8F:0171 (phys 0xCDA61..0xCDA86, size=38B)
 * DSP FIR/convolution kernel: eval
 * ============================================================================ */
uint16_t dsp_fir_eval(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    uint16_t acc = 0U, cnt_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCD8FU, ext_seg = 0xCD8FU;
    (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)scale_idx;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    cnt_reg = (uint16_t)(wfm_id);
    if ((cnt_reg) == (0x0U)) { goto L_0191; }
L_0184:;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)(0U - (acc));
    mem_wr16(ext_seg, (uint16_t)(src_reg), (uint16_t)(acc));
    dst_reg = (uint16_t)((dst_reg) + 1U);
    dst_reg = (uint16_t)((dst_reg) + 1U);
    src_reg = (uint16_t)((src_reg) + 1U);
    src_reg = (uint16_t)((src_reg) + 1U);
    if (--cnt_reg != 0U) { goto L_0184; }
L_0191:;
    return acc;
}

/* ============================================================================
 * CD8F:0197 (phys 0xCDA87..0xCDB05, size=127B)
 * DSP FIR/convolution kernel: eval
 * ============================================================================ */
uint16_t dsp_fir_eval_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags, uint16_t aux_val)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCD8FU, ext_seg = 0xCD8FU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)scale_idx; (void)aux_val;
    status = (uint16_t)(0x0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    cnt_reg = (uint16_t)(wfm_id);
    if ((cnt_reg) == (0x0U)) { goto L_020d; }
    if ((mode) == (0x1U)) { goto L_01fa; }
L_01b8:;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    if ((acc) == (0x8000U)) { goto L_01f1; }
    base_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((base_reg) == (0x8000U)) { goto L_01ec; }
    acc = (uint16_t)((acc) - (base_reg));
    if (((int32_t)(int16_t)(cmp_lhs) - (int32_t)(int16_t)(cmp_rhs) != (int16_t)((cmp_lhs) - (cmp_rhs)))) { goto L_01d0; }
    goto L_01d3;
L_01d0:;
    data_reg = (uint16_t)(~(data_reg));
L_01d3:;
    if ((data_reg) != (0x0U)) { goto L_01e1; }
    acc = (uint16_t)((acc) + (flags));
    data_reg = (uint16_t)((data_reg) + (0x0U));
    goto L_01e7;
L_01e1:;
    acc = (uint16_t)((acc) - (flags));
    data_reg = (uint16_t)((data_reg) - (0x0U));
L_01e7:;
    { int16_t divisor = (int16_t)(mode); if (divisor != 0) { int32_t numer = ((int32_t)(int16_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    acc = (uint16_t)((acc) + (base_reg));
L_01ec:;
    status = (uint16_t)((status) + 1U);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
L_01f1:;
    dst_reg = (uint16_t)((dst_reg) + 1U);
    dst_reg = (uint16_t)((dst_reg) + 1U);
    src_reg = (uint16_t)((src_reg) + 1U);
    src_reg = (uint16_t)((src_reg) + 1U);
    if (--cnt_reg != 0U) { goto L_01b8; }
    goto L_020d;
L_01fa:;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    if ((acc) == (0x8000U)) { goto L_0207; }
    status = (uint16_t)((status) + 1U);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
L_0207:;
    dst_reg = (uint16_t)((dst_reg) + 1U);
    dst_reg = (uint16_t)((dst_reg) + 1U);
    src_reg = (uint16_t)((src_reg) + 1U);
    src_reg = (uint16_t)((src_reg) + 1U);
    if (--cnt_reg != 0U) { goto L_01fa; }
L_020d:;
    acc = (uint16_t)(status);
    return acc;
}

/* ============================================================================
 * CD8F:0216 (phys 0xCDB06..0xCDB61, size=92B)
 * DSP FIR/convolution kernel: eval
 * ============================================================================ */
uint16_t dsp_fir_eval_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCD8FU, ext_seg = 0xCD8FU;
    (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)scale_idx;
    status = (uint16_t)(0x0U);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    cnt_reg = (uint16_t)(wfm_id);
    if ((cnt_reg) == (0x0U)) { goto L_0269; }
L_0231:;
    base_reg = (uint16_t)(cnt_reg);
    base_reg = (uint16_t)((base_reg) & (0x1U));
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(0U - (base_reg));
    data_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    if ((data_reg) == (0x8000U)) { goto L_0263; }
    status = (uint16_t)((status) + 1U);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + dst_reg + 2)));
    if ((acc) == (0x8000U)) { goto L_0253; }
    if ((int16_t)(data_reg) >= (int16_t)(acc)) { goto L_0256; }
L_0253:;
    mem_wr16(data_seg, (uint16_t)(base_reg + dst_reg + 2), (uint16_t)(data_reg));
L_0256:;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + dst_reg)));
    if ((acc) == (0x8000U)) { goto L_0261; }
    if ((int16_t)(data_reg) <= (int16_t)(acc)) { goto L_0263; }
L_0261:;
    mem_wr16(data_seg, (uint16_t)(base_reg + dst_reg), (uint16_t)(data_reg));
L_0263:;
    dst_reg = (uint16_t)((dst_reg) + 1U);
    dst_reg = (uint16_t)((dst_reg) + 1U);
    src_reg = (uint16_t)((src_reg) + 1U);
    src_reg = (uint16_t)((src_reg) + 1U);
    if (--cnt_reg != 0U) { goto L_0231; }
L_0269:;
    acc = (uint16_t)(status);
    return acc;
}

/* ============================================================================
 * CDB7:0040 (phys 0xCDBB0..0xCDC0E, size=95B)
 * DSP sample accumulator: eval
 * ============================================================================ */
uint16_t dsp_acc_eval(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCDB7U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)wfm_id; (void)buf_off;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    base_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    cnt_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)(cnt_reg);
    acc = (uint16_t)((acc) + 1U);
    if ((int16_t)(acc) <= (int16_t)(0x8002U)) { goto L_0071; }
    acc = (uint16_t)(base_reg);
    acc = (uint16_t)((acc) + 1U);
    if ((int16_t)(acc) <= (int16_t)(0x8002U)) { goto L_0090; }
    acc = (uint16_t)(base_reg);
    acc = (uint16_t)((acc) + (cnt_reg));
    if (((int32_t)(int16_t)(cmp_lhs) - (int32_t)(int16_t)(cmp_rhs) == (int16_t)((cmp_lhs) - (cmp_rhs)))) { goto L_0097; }
    if ((uint16_t)(cmp_lhs) < (uint16_t)(cmp_rhs)) { goto L_006b; }
    acc = (uint16_t)(0x7FFFU);
    goto L_0097;
L_006b:;
    acc = (uint16_t)(0x8001U);
    goto L_0097;
L_0071:;
    acc = (uint16_t)((acc) ^ (0x8000U));
    base_reg = (uint16_t)((base_reg) + 1U);
    if ((int16_t)(base_reg) <= (int16_t)(0x8002U)) { goto L_007e; }
    base_reg = (uint16_t)(0x8003U);
L_007e:;
    base_reg = (uint16_t)((base_reg) & (0x3U));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)((base_reg) + (acc));
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(mem_rd16(0xCDB7U, (uint16_t)(base_reg)));
    goto L_0097;
L_0090:;
    base_reg = (uint16_t)(acc);
    acc = (uint16_t)(0x3U);
    goto L_007e;
L_0097:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * CDB7:009F (phys 0xCDC0F..0xCDC6E, size=96B)
 * DSP sample accumulator: eval
 * ============================================================================ */
uint16_t dsp_acc_eval_2(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCDB7U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)wfm_id; (void)buf_off;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    base_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    cnt_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)(cnt_reg);
    acc = (uint16_t)((acc) + 1U);
    if ((int16_t)(acc) <= (int16_t)(0x8002U)) { goto L_00d0; }
    acc = (uint16_t)(base_reg);
    acc = (uint16_t)((acc) + 1U);
    if ((int16_t)(acc) <= (int16_t)(0x8002U)) { goto L_00f0; }
    acc = (uint16_t)(cnt_reg);
    acc = (uint16_t)((acc) - (base_reg));
    if (((int32_t)(int16_t)(cmp_lhs) - (int32_t)(int16_t)(cmp_rhs) == (int16_t)((cmp_lhs) - (cmp_rhs)))) { goto L_00f7; }
    if ((uint16_t)(cmp_lhs) < (uint16_t)(cmp_rhs)) { goto L_00ca; }
    acc = (uint16_t)(0x8001U);
    goto L_00f7;
L_00ca:;
    acc = (uint16_t)(0x7FFFU);
    goto L_00f7;
L_00d0:;
    acc = (uint16_t)((acc) ^ (0x8000U));
    base_reg = (uint16_t)((base_reg) + 1U);
    if ((int16_t)(base_reg) <= (int16_t)(0x8002U)) { goto L_00dd; }
    base_reg = (uint16_t)(0x8003U);
L_00dd:;
    base_reg = (uint16_t)((base_reg) & (0x3U));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)((base_reg) + (acc));
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(mem_rd16(0xCDB7U, (uint16_t)(base_reg + 0x20)));
    goto L_00f7;
L_00f0:;
    base_reg = (uint16_t)(acc);
    acc = (uint16_t)(0x3U);
    goto L_00dd;
L_00f7:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * CDB7:00FF (phys 0xCDC6F..0xCDC82, size=20B)
 * DSP sample accumulator: get_state
 * ============================================================================ */
uint16_t dsp_acc_get_state(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCDB7U;
    (void)wfm_id; (void)buf_off;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)(0U - (acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * CDB7:0113 (phys 0xCDC83..0xCDCEE, size=108B)
 * DSP sample accumulator: eval
 * ============================================================================ */
uint16_t dsp_acc_eval_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode)
{
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCDB7U, ext_seg = 0xCDB7U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)wfm_id; (void)buf_off; (void)buf_seg; (void)sample_cnt;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    base_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    if ((scale_idx) == (0x1U)) { goto L_0172; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) == (0x8000U)) { goto L_0172; }
    if ((base_reg) == (0x8000U)) { goto L_016b; }
    base_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    acc = (uint16_t)((acc) - (base_reg));
    if (((int32_t)(int16_t)(cmp_lhs) - (int32_t)(int16_t)(cmp_rhs) != (int16_t)((cmp_lhs) - (cmp_rhs)))) { goto L_0141; }
    goto L_0144;
L_0141:;
    data_reg = (uint16_t)(~(data_reg));
L_0144:;
    if ((data_reg) != (0x0U)) { goto L_0152; }
    acc = (uint16_t)((acc) + (mode));
    data_reg = (uint16_t)((data_reg) + (0x0U));
    goto L_0158;
L_0152:;
    acc = (uint16_t)((acc) - (mode));
    data_reg = (uint16_t)((data_reg) - (0x0U));
L_0158:;
    { int16_t divisor = (int16_t)(scale_idx); if (divisor != 0) { int32_t numer = ((int32_t)(int16_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    base_reg = (uint16_t)((base_reg) + (acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(base_reg));
    mem_wr16(ext_seg, (uint16_t)(src_reg), (uint16_t)(base_reg));
    acc = (uint16_t)(0x1U);
L_0165:;
    return acc;
L_016b:;
    mem_wr16(ext_seg, (uint16_t)(src_reg), (uint16_t)(acc));
    acc = (uint16_t)((acc) - (acc));
    goto L_0165;
L_0172:;
    acc = (uint16_t)((acc) - (acc));
    if ((base_reg) == (0x8000U)) { goto L_017b; }
    acc = (uint16_t)((acc) + 1U);
L_017b:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(base_reg));
    goto L_0165;
    return acc;
}

/* ============================================================================
 * CDB7:017F (phys 0xCDCEF..0xCDD58, size=106B)
 * DSP sample accumulator: eval
 * ============================================================================ */
uint16_t dsp_acc_eval_4(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode)
{
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCDB7U, ext_seg = 0xCDB7U;
    (void)wfm_id; (void)buf_off; (void)buf_seg; (void)sample_cnt;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    cnt_reg = (uint16_t)(mode);
    dst_reg = (uint16_t)((dst_reg) - (cnt_reg));
    dst_reg = (uint16_t)((dst_reg) - (cnt_reg));
    acc = (uint16_t)((acc) - (acc));
    cnt_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    if ((cnt_reg) == (0x8000U)) { goto L_019f; }
    acc = (uint16_t)(0x1U);
L_019f:;
    data_reg = (uint16_t)(scale_idx);
    if ((data_reg) == (0x1U)) { goto L_01e2; }
    base_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    if ((base_reg) == (0x8000U)) { goto L_01ba; }
    if ((cnt_reg) == (0x8000U)) { goto L_01bd; }
    if ((int16_t)(base_reg) >= (int16_t)(cnt_reg)) { goto L_01bd; }
L_01ba:;
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(cnt_reg));
L_01bd:;
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((data_reg) == (0x8000U)) { goto L_01cf; }
    if ((cnt_reg) == (0x8000U)) { goto L_01d1; }
    if ((int16_t)(data_reg) <= (int16_t)(cnt_reg)) { goto L_01d1; }
L_01cf:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(cnt_reg));
L_01d1:;
    if ((mode) == (0x1U)) { goto L_01d9; }
    data_reg = (uint16_t)(base_reg);
L_01d9:;
    mem_wr16(ext_seg, (uint16_t)(src_reg), (uint16_t)(data_reg));
L_01dc:;
    return acc;
L_01e2:;
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(cnt_reg));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(cnt_reg));
    goto L_01dc;
    return acc;
}

/* ============================================================================
 * CDB7:01E9 (phys 0xCDD59..0xCDD77, size=31B)
 * DSP sample accumulator: eval
 * ============================================================================ */
uint16_t dsp_acc_eval_5(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCDB7U, ext_seg = 0xCDB7U;
    (void)wfm_id; (void)buf_off; (void)buf_seg; (void)sample_cnt;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    mem_wr16(ext_seg, (uint16_t)(src_reg), (uint16_t)(acc));
    dst_reg = (uint16_t)((dst_reg) + 1U);
    dst_reg = (uint16_t)((dst_reg) + 1U);
    src_reg = (uint16_t)((src_reg) + 1U);
    src_reg = (uint16_t)((src_reg) + 1U);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    mem_wr16(ext_seg, (uint16_t)(src_reg), (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * CDD8:006C (phys 0xCDDEC..0xCDE30, size=69B)
 * DSP fixed-point scaling: fpu_compare (80287 FPU)
 * ============================================================================ */
uint16_t dsp_scale_fpu_compare(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, frame_bp = 0U, data_seg = 0xCDD8U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)wfm_id; (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)scale_idx; (void)mode; (void)cmp_lhs; (void)cmp_rhs; (void)fp_tmp;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 6) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(base_reg)));
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    cmp_lhs = ((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(base_reg)))) < (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(base_reg))))) ? 0U : (((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(base_reg)))) > (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(base_reg))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = fpu_status_word();
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) & (0x4500U));
    if ((acc) != (0x0U)) { goto L_0091; }
    mem_fpu_wr32(data_seg, (uint16_t)(base_reg), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(base_reg)))));
L_0091:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    cmp_lhs = ((fp_acc) < (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(base_reg))))) ? 0U : (((fp_acc) > (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(base_reg))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = fpu_status_word();
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) & (0x4500U));
    if ((acc) != (0x100U)) { goto L_00aa; }
    mem_fpu_wr32(data_seg, (uint16_t)(base_reg), (fp_acc));
L_00aa:;
    fp_acc = fp_acc;
    return acc;
}

/* ============================================================================
 * CDD8:00B1 (phys 0xCDE31..0xCDE55, size=37B)
 * DSP fixed-point scaling: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t dsp_scale_fpu_calc(uint16_t wfm_id)
{
    uint16_t acc = 0U, base_reg = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_acc; (void)fp_tmp;
    base_reg = (uint16_t)(wfm_id);
    base_reg = (uint16_t)((base_reg) + 1U);
    if ((int16_t)(base_reg) <= (int16_t)(0x8002U)) { goto L_00c4; }
    fp_acc = (double)(int16_t)(wfm_id);
    goto L_00d2;
L_00c4:;
    base_reg = (uint16_t)((base_reg) & (0x3U));
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x2U) & 15U)));
    base_reg = (uint16_t)((base_reg) + (0x0U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(0xCDD8U, (uint16_t)(base_reg)));
L_00d2:;
    return acc;
}

/* ============================================================================
 * CDD8:00D6 (phys 0xCDE56..0xCDEC4, size=111B)
 * DSP fixed-point scaling: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t dsp_scale_fpu_calc_2(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, frame_bp = 0U, data_seg = 0xCDD8U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)wfm_id; (void)buf_off; (void)fp_tmp;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 6) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(base_reg)));
    acc = fpu_status_word();
    acc = (uint16_t)(status);
    base_reg = (uint16_t)((base_reg & 0xFF00U) | ((uint16_t)((uint8_t)((acc >> 8) & 0xFFU)) & 0xFFU));
    base_reg = (uint16_t)((base_reg) & (0x7U));
    acc = (uint16_t)((acc & 0x00FFU) | (((uint16_t)(((uint8_t)((acc >> 8) & 0xFFU)) & (0x40U)) & 0xFFU) << 8));
    acc = (uint16_t)((acc & 0x00FFU) | (((uint16_t)(((uint16_t)((uint8_t)((acc >> 8) & 0xFFU)) >> ((0x3U) & 15U))) & 0xFFU) << 8));
    base_reg = (uint16_t)((base_reg & 0xFF00U) | ((uint16_t)(((uint8_t)(base_reg & 0xFFU)) | ((uint8_t)((acc >> 8) & 0xFFU))) & 0xFFU));
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x1U) & 15U)));
    goto L_0141;
    status = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(base_reg))));
    acc = (uint16_t)(status);
    if ((acc) != (0x8000U)) { goto L_0141; }
    acc = (uint16_t)((acc) + 1U);
    goto L_0141;
    status = (uint16_t)(int16_t)(fp_acc);
    acc = (uint16_t)(status);
    if ((acc) != (0x8000U)) { goto L_0141; }
    acc = (uint16_t)((acc) - 1U);
    goto L_0141;
    fp_acc = fp_acc;
    acc = (uint16_t)(0x8001U);
    goto L_0141;
    fp_acc = fp_acc;
    acc = (uint16_t)(0x7FFFU);
    goto L_0141;
    fp_acc = fp_acc;
    acc = (uint16_t)(0x0U);
    goto L_0141;
    fp_acc = fp_acc;
    acc = (uint16_t)(0x8000U);
L_0141:;
    return acc;
}

/* ============================================================================
 * CDD8:0145 (phys 0xCDEC5..0xCDEE1, size=29B)
 * DSP fixed-point scaling: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t dsp_scale_fpu_calc_3(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, frame_bp = 0U, data_seg = 0xCDD8U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)wfm_id; (void)buf_off; (void)fp_acc; (void)fp_tmp;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 6) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(base_reg)));
    acc = fpu_status_word();
    acc = (uint16_t)(status);
    base_reg = (uint16_t)((base_reg & 0xFF00U) | ((uint16_t)((uint8_t)((acc >> 8) & 0xFFU)) & 0xFFU));
    base_reg = (uint16_t)((base_reg) & (0x7U));
    return acc;
}

/* ============================================================================
 * CDCC:0222 (phys 0xCDEE2..0xCDEEF, size=14B)
 * DSP sample clamp/clip helper: get_state
 * ============================================================================ */
uint16_t dsp_clip_get_state(void)
{
    uint16_t acc = 0U, base_reg = 0U;
    acc = (uint16_t)((acc & 0x00FFU) | (((uint16_t)(((uint8_t)((acc >> 8) & 0xFFU)) & (0x40U)) & 0xFFU) << 8));
    acc = (uint16_t)((acc & 0x00FFU) | (((uint16_t)(((uint16_t)((uint8_t)((acc >> 8) & 0xFFU)) >> ((0x3U) & 15U))) & 0xFFU) << 8));
    base_reg = (uint16_t)((base_reg & 0xFF00U) | ((uint16_t)(((uint8_t)(base_reg & 0xFFU)) | ((uint8_t)((acc >> 8) & 0xFFU))) & 0xFFU));
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x1U) & 15U)));
    return acc;
}

/* ============================================================================
 * CDD8:0197 (phys 0xCDF17..0xCDF48, size=50B)
 * DSP fixed-point scaling: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t dsp_scale_fpu_calc_4(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, frame_bp = 0U, data_seg = 0xCDD8U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)wfm_id; (void)buf_off; (void)fp_acc; (void)fp_tmp;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 6) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(base_reg)));
    acc = fpu_status_word();
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(base_reg)));
    acc = (uint16_t)(status);
    base_reg = (uint16_t)((base_reg & 0xFF00U) | ((uint16_t)((uint8_t)((acc >> 8) & 0xFFU)) & 0xFFU));
    base_reg = (uint16_t)((base_reg) & (0x7U));
    acc = (uint16_t)((acc & 0x00FFU) | (((uint16_t)(((uint8_t)((acc >> 8) & 0xFFU)) & (0x40U)) & 0xFFU) << 8));
    acc = (uint16_t)((acc & 0x00FFU) | (((uint16_t)(((uint16_t)((uint8_t)((acc >> 8) & 0xFFU)) >> ((0x3U) & 15U))) & 0xFFU) << 8));
    base_reg = (uint16_t)((base_reg & 0xFF00U) | ((uint16_t)(((uint8_t)(base_reg & 0xFFU)) | ((uint8_t)((acc >> 8) & 0xFFU))) & 0xFFU));
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(mem_rd16(0xCDD8U, (uint16_t)(base_reg + 0x4c)));
    return acc;
}

/* ============================================================================
 * CDF5:005E (phys 0xCDFAE..0xCDFDF, size=50B)
 * Sliding-window boxcar accumulator: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t boxcar_fpu_scale(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    uint16_t acc = 0U, base_reg = 0U, frame_bp = 0U, data_seg = 0xCDF5U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)scale_idx; (void)fp_tmp;
    base_reg = (uint16_t)(wfm_id);
    base_reg = (uint16_t)((base_reg) + 1U);
    if ((int16_t)(base_reg) <= (int16_t)(0x8002U)) { goto L_007d; }
    fp_acc = (double)(int16_t)(wfm_id);
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    fp_acc = ((double)(int16_t)(wfm_id) * mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(base_reg))));
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 8) + 2U));
    fp_acc = (fp_acc + mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(base_reg))));
    goto L_008c;
L_007d:;
    base_reg = (uint16_t)((base_reg) & (0x3U));
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x2U) & 15U)));
    base_reg = (uint16_t)((base_reg) + (0x8U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(0xCDF5U, (uint16_t)(base_reg)));
L_008c:;
    return acc;
}

/* ============================================================================
 * CDF5:0090 (phys 0xCDFE0..0xCE019, size=58B)
 * Sliding-window boxcar accumulator: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t boxcar_fpu_scale_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, frame_bp = 0U, data_seg = 0xCDF5U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)wfm_id; (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)scale_idx; (void)mode; (void)fp_tmp; (void)src_reg;
    src_reg = (uint16_t)(0x1EU);
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 6) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(base_reg)));
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(base_reg))) - mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(base_reg))));
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = (fp_acc / mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(base_reg))));
    acc = fpu_status_word();
    acc = (uint16_t)(status);
    base_reg = (uint16_t)((base_reg & 0xFF00U) | ((uint16_t)((uint8_t)((acc >> 8) & 0xFFU)) & 0xFFU));
    base_reg = (uint16_t)((base_reg) & (0x7U));
    acc = (uint16_t)((acc & 0x00FFU) | (((uint16_t)(((uint8_t)((acc >> 8) & 0xFFU)) & (0x40U)) & 0xFFU) << 8));
    acc = (uint16_t)((acc & 0x00FFU) | (((uint16_t)(((uint16_t)((uint8_t)((acc >> 8) & 0xFFU)) >> ((0x3U) & 15U))) & 0xFFU) << 8));
    base_reg = (uint16_t)((base_reg & 0xFF00U) | ((uint16_t)(((uint8_t)(base_reg & 0xFFU)) | ((uint8_t)((acc >> 8) & 0xFFU))) & 0xFFU));
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x1U) & 15U)));
    return acc;
}

/* ============================================================================
 * CDF5:010E (phys 0xCE05E..0xCE094, size=55B)
 * Sliding-window boxcar accumulator: eval
 * ============================================================================ */
uint16_t boxcar_eval(uint16_t wfm_id)
{
    uint16_t acc = 0U, base_reg = 0U, stack_sp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)wfm_id;
    base_reg = (uint16_t)(stack_sp);
    acc = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(base_reg + 4)));
    base_reg = (uint16_t)(acc);
    base_reg = (uint16_t)((base_reg) + 1U);
    if ((int16_t)(base_reg) <= (int16_t)(0x8002U)) { goto L_0131; }
    if ((int16_t)(acc) >= (int16_t)(0x7F80U)) { goto L_012d; }
    acc = (uint16_t)((acc) + (0x8080U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)((acc >> 8) & 0xFFU)) & 0xFFU));
    acc = (uint16_t)((acc & 0x00FFU) | (((uint16_t)(0x0U) & 0xFFU) << 8));
    acc = (uint16_t)((acc) + (0x2U));
    return acc;
L_012d:;
    acc = (uint16_t)(0x102U);
    return acc;
L_0131:;
    if ((cmp_lhs) == (cmp_rhs)) { goto L_013d; }
    if ((base_reg) == (0x8001U)) { goto L_0141; }
    acc = (uint16_t)(0x103U);
    return acc;
L_013d:;
    acc = (uint16_t)(0x1U);
    return acc;
L_0141:;
    acc = (uint16_t)(0x0U);
    return acc;
}

/* ============================================================================
 * CDF5:0145 (phys 0xCE095..0xCE0B9, size=37B)
 * Sliding-window boxcar accumulator: get_state
 * ============================================================================ */
uint16_t boxcar_get_state(uint16_t wfm_id)
{
    uint16_t acc = 0U, base_reg = 0U, stack_sp = 0U;
    (void)wfm_id;
    base_reg = (uint16_t)(stack_sp);
    acc = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(base_reg + 4)));
    if ((int16_t)(acc) >= (int16_t)(0x102U)) { goto L_015d; }
    if ((int16_t)(acc) <= (int16_t)(0x2U)) { goto L_0160; }
    acc = (uint16_t)((acc) - (0x82U));
    acc = (uint16_t)((acc & 0x00FFU) | (((uint16_t)((uint8_t)(acc & 0xFFU)) & 0xFFU) << 8));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(0x0U) & 0xFFU));
    return acc;
L_015d:;
    acc = (uint16_t)((acc) - (0xFFU));
L_0160:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0xCDF5U, (uint16_t)(base_reg + 0x14)));
    return acc;
}

/* ============================================================================
 * CDF5:016A (phys 0xCE0BA..0xCE0E5, size=44B)
 * Sliding-window boxcar accumulator: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t boxcar_fpu_scale_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    uint16_t acc = 0U, base_reg = 0U, frame_bp = 0U, data_seg = 0xCDF5U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)scale_idx; (void)fp_tmp;
    base_reg = (uint16_t)(wfm_id);
    if ((base_reg) == (0x8000U)) { goto L_0188; }
    fp_acc = (double)(int16_t)(wfm_id);
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    fp_acc = ((double)(int16_t)(wfm_id) * mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(base_reg))));
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 8) + 2U));
    fp_acc = (fp_acc + mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(base_reg))));
    goto L_0192;
L_0188:;
    base_reg = (uint16_t)(0x8U);
    base_reg = (uint16_t)((base_reg) + (0x4U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(0xCDF5U, (uint16_t)(base_reg)));
L_0192:;
    return acc;
}

/* ============================================================================
 * CDF5:0196 (phys 0xCE0E6..0xCE102, size=29B)
 * Sliding-window boxcar accumulator: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t boxcar_fpu_scale_4(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags, uint16_t aux_val)
{
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, frame_bp = 0U, data_seg = 0xCDF5U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)scale_idx; (void)mode; (void)flags; (void)aux_val; (void)fp_tmp; (void)src_reg;
    src_reg = (uint16_t)(0x3EU);
    fp_acc = (double)(int16_t)(wfm_id);
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = ((double)(int16_t)(wfm_id) - mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(base_reg))));
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    fp_acc = (fp_acc / mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(base_reg))));
    return acc;
}

/* ============================================================================
 * CDF5:01B3 (phys 0xCE103..0xCE157, size=85B)
 * Sliding-window boxcar accumulator: process
 * ============================================================================ */
uint16_t boxcar_process(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags, uint16_t aux_val)
{
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, stack_sp = 0U, data_seg = 0xCDF5U, ext_seg = 0xCDF5U;
    (void)wfm_id; (void)buf_off; (void)sample_cnt; (void)scale_idx; (void)mode; (void)flags; (void)aux_val;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x14)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x14) + 2U));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_reg)));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x18)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x18) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_reg)));
    cnt_reg = (uint16_t)(buf_seg);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    frame_bp = (uint16_t)(acc);
L_01ce:;
    mem_block_op(ext_seg, dst_reg, data_seg, src_reg, cnt_reg); /* lodsw */
    if ((int16_t)(acc) > (int16_t)(data_reg)) { goto L_01fb; }
L_01d3:;
    if ((int16_t)(acc) < (int16_t)(frame_bp)) { goto L_01ff; }
L_01d7:;
    acc = boxcar_eval(acc);
    base_reg = (uint16_t)(acc);
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x1U) & 15U)));
    mem_wr16(ext_seg, (uint16_t)(base_reg + dst_reg), (uint16_t)((mem_rd16(ext_seg, (uint16_t)(base_reg + dst_reg))) + 1U));
    if (--cnt_reg != 0U) { goto L_01ce; }
    acc = (uint16_t)(frame_bp);
    frame_bp = (uint16_t)(stack_sp);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x18)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x18) + 2U));
    mem_wr16(data_seg, (uint16_t)(src_reg), (uint16_t)(acc));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x14)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x14) + 2U));
    mem_wr16(data_seg, (uint16_t)(src_reg), (uint16_t)(data_reg));
    return acc;
L_01fb:;
    data_reg = (uint16_t)(acc);
    goto L_01d3;
L_01ff:;
    if ((acc) == (0x8000U)) { goto L_01d7; }
    frame_bp = (uint16_t)(acc);
    goto L_01d7;
    return acc;
}

/* ============================================================================
 * CDF5:0208 (phys 0xCE158..0xCE174, size=29B)
 * Sliding-window boxcar accumulator: get_state
 * ============================================================================ */
uint16_t boxcar_get_state_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t acc = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCDF5U, ext_seg = 0xCDF5U;
    (void)wfm_id; (void)buf_off;
    cnt_reg = (uint16_t)(buf_seg);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    data_reg = (uint16_t)((data_reg) - (data_reg));
L_0216:;
    mem_block_op(ext_seg, dst_reg, data_seg, src_reg, cnt_reg); /* lodsw */
    if ((acc) == (0x0U)) { goto L_021d; }
    data_reg = (uint16_t)((data_reg) + 1U);
L_021d:;
    if (--cnt_reg != 0U) { goto L_0216; }
    acc = (uint16_t)(data_reg);
    return acc;
}

/* ============================================================================
 * CDF5:0225 (phys 0xCE175..0xCE1A1, size=45B)
 * Sliding-window boxcar accumulator: eval
 * ============================================================================ */
uint16_t boxcar_eval_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCDF5U, ext_seg = 0xCDF5U;
    (void)wfm_id; (void)buf_off;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    cnt_reg = (uint16_t)(buf_seg);
    base_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_reg)));
    data_reg = (uint16_t)(src_reg);
    data_reg = (uint16_t)((data_reg) + (0x2U));
L_0238:;
    mem_block_op(ext_seg, dst_reg, data_seg, src_reg, cnt_reg); /* lodsw */
    if ((uint16_t)(acc) > (uint16_t)(base_reg)) { goto L_024a; }
    if (--cnt_reg != 0U) { goto L_0238; }
L_023f:;
    acc = (uint16_t)(data_reg);
    acc = (uint16_t)((acc) - (0x2U));
    data_reg = (uint16_t)(data_seg);
    return acc;
L_024a:;
    base_reg = (uint16_t)(acc);
    data_reg = (uint16_t)(src_reg);
    if (--cnt_reg != 0U) { goto L_0238; }
    goto L_023f;
    return acc;
}

/* ============================================================================
 * CDF5:0252 (phys 0xCE1A2..0xCE217, size=118B)
 * Execute inner sliding-window boxcar moving-average loop
 * ============================================================================ */
uint16_t boxcar_slide_core_impl(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags, uint16_t aux_val)
{
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0xCDF5U, ext_seg = 0xCDF5U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    data_seg = (uint16_t)(buf_off);
    ext_seg = (uint16_t)(sample_cnt);
    base_reg = (uint16_t)(scale_idx);
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x1U) & 15U)));
    cnt_reg = (uint16_t)(mode);
    dst_reg = (uint16_t)(flags);
L_0268:;
    src_reg = (uint16_t)(wfm_id);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_reg)));
    cnt_reg = (uint16_t)((cnt_reg) - (acc));
    dst_reg = (uint16_t)((dst_reg) - (data_reg));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + src_reg)));
    cnt_reg = (uint16_t)((cnt_reg) + (acc));
    dst_reg = (uint16_t)((dst_reg) + (data_reg));
    src_reg = (uint16_t)((src_reg) + (0x2U));
    wfm_id = (uint16_t)(src_reg);
    dst_reg = (uint16_t)((dst_reg) | (dst_reg));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_02a9; }
    acc = (uint16_t)(dst_reg);
    data_reg = (uint16_t)((data_reg) - (data_reg));
    src_reg = (uint16_t)(scale_idx);
    { uint16_t divisor = (uint16_t)(src_reg); if (divisor != 0U) { uint32_t numer = ((uint32_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    acc = (uint16_t)(cnt_reg);
    { uint16_t divisor = (uint16_t)(src_reg); if (divisor != 0U) { uint32_t numer = ((uint32_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
L_0290:;
    src_reg = (uint16_t)(buf_seg);
    mem_wr16(ext_seg, (uint16_t)(src_reg), (uint16_t)(acc));
    src_reg = (uint16_t)((src_reg) + (0x2U));
    buf_seg = (uint16_t)(src_reg);
    aux_val = (uint16_t)((aux_val) - 1U);
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0268; }
    acc = (uint16_t)(cnt_reg);
    data_reg = (uint16_t)(dst_reg);
    return acc;
L_02a9:;
    cnt_reg = (uint16_t)(0U - (cnt_reg));
    dst_reg = (uint16_t)((dst_reg) + (0x0U));
    dst_reg = (uint16_t)(0U - (dst_reg));
    acc = (uint16_t)(dst_reg);
    data_reg = (uint16_t)((data_reg) - (data_reg));
    src_reg = (uint16_t)(scale_idx);
    { uint16_t divisor = (uint16_t)(src_reg); if (divisor != 0U) { uint32_t numer = ((uint32_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    acc = (uint16_t)(cnt_reg);
    { uint16_t divisor = (uint16_t)(src_reg); if (divisor != 0U) { uint32_t numer = ((uint32_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    acc = (uint16_t)(0U - (acc));
    cnt_reg = (uint16_t)(0U - (cnt_reg));
    dst_reg = (uint16_t)((dst_reg) + (0x0U));
    dst_reg = (uint16_t)(0U - (dst_reg));
    goto L_0290;
    return acc;
}

/* ============================================================================
 * CDF5:02C8 (phys 0xCE218..0xCE29A, size=131B)
 * Initialize leading-edge sliding-window boxcar accumulator
 * ============================================================================ */
uint16_t boxcar_init_edge_impl(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCDF5U, ext_seg = 0xCDF5U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)wfm_id; (void)buf_off; (void)buf_seg; (void)sample_cnt;
    acc = (uint16_t)(scale_idx);
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc) + 1U);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    base_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_reg)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(base_reg); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    { uint16_t swap_tmp = (uint16_t)(base_reg); base_reg = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    dst_reg = (uint16_t)(data_reg);
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
L_02e7:;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_reg)));
    src_reg = (uint16_t)((src_reg) + (0x2U));
    base_reg = (uint16_t)((base_reg) + (acc));
    dst_reg = (uint16_t)((dst_reg) + (data_reg));
    if (--cnt_reg != 0U) { goto L_02e7; }
    cnt_reg = (uint16_t)(dst_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
L_02f8:;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_reg)));
    src_reg = (uint16_t)((src_reg) + (0x2U));
    base_reg = (uint16_t)((base_reg) + (acc));
    cnt_reg = (uint16_t)((cnt_reg) + (data_reg));
    base_reg = (uint16_t)((base_reg) - (slot_idx));
    cnt_reg = (uint16_t)((cnt_reg) - (status));
    cnt_reg = (uint16_t)((cnt_reg) | (cnt_reg));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_032d; }
    acc = (uint16_t)(cnt_reg);
    data_reg = (uint16_t)((data_reg) - (data_reg));
    { uint16_t divisor = (uint16_t)(mode); if (divisor != 0U) { uint32_t numer = ((uint32_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    acc = (uint16_t)(base_reg);
    { uint16_t divisor = (uint16_t)(mode); if (divisor != 0U) { uint32_t numer = ((uint32_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
L_0318:;
    mem_wr16(ext_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    dst_reg = (uint16_t)((dst_reg) + (0x2U));
    scale_idx = (uint16_t)((scale_idx) - 1U);
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_02f8; }
    acc = (uint16_t)(base_reg);
    data_reg = (uint16_t)(cnt_reg);
    return acc;
L_032d:;
    base_reg = (uint16_t)(0U - (base_reg));
    cnt_reg = (uint16_t)((cnt_reg) + (0x0U));
    cnt_reg = (uint16_t)(0U - (cnt_reg));
    acc = (uint16_t)(cnt_reg);
    data_reg = (uint16_t)((data_reg) - (data_reg));
    { uint16_t divisor = (uint16_t)(mode); if (divisor != 0U) { uint32_t numer = ((uint32_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    acc = (uint16_t)(base_reg);
    { uint16_t divisor = (uint16_t)(mode); if (divisor != 0U) { uint32_t numer = ((uint32_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    acc = (uint16_t)(0U - (acc));
    base_reg = (uint16_t)(0U - (base_reg));
    cnt_reg = (uint16_t)((cnt_reg) + (0x0U));
    cnt_reg = (uint16_t)(0U - (cnt_reg));
    goto L_0318;
    return acc;
}

/* ============================================================================
 * CDF5:034B (phys 0xCE29B..0xCE30F, size=117B)
 * Finalize trailing-edge sliding-window boxcar accumulator
 * ============================================================================ */
uint16_t boxcar_finish_edge_impl(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags, uint16_t aux_val)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCDF5U, ext_seg = 0xCDF5U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)wfm_id; (void)buf_off; (void)buf_seg; (void)sample_cnt;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    base_reg = (uint16_t)(src_reg);
    acc = (uint16_t)(scale_idx);
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)((base_reg) + (acc));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    base_reg = (uint16_t)(flags);
    cnt_reg = (uint16_t)(aux_val);
L_0371:;
    base_reg = (uint16_t)((base_reg) + (slot_idx));
    cnt_reg = (uint16_t)((cnt_reg) + (status));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_reg)));
    src_reg = (uint16_t)((src_reg) + (0x2U));
    base_reg = (uint16_t)((base_reg) - (acc));
    cnt_reg = (uint16_t)((cnt_reg) - (data_reg));
    cnt_reg = (uint16_t)((cnt_reg) | (cnt_reg));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_03a2; }
    acc = (uint16_t)(cnt_reg);
    data_reg = (uint16_t)((data_reg) - (data_reg));
    { uint16_t divisor = (uint16_t)(mode); if (divisor != 0U) { uint32_t numer = ((uint32_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    acc = (uint16_t)(base_reg);
    { uint16_t divisor = (uint16_t)(mode); if (divisor != 0U) { uint32_t numer = ((uint32_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
L_0391:;
    mem_wr16(ext_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    dst_reg = (uint16_t)((dst_reg) + (0x2U));
    scale_idx = (uint16_t)((scale_idx) - 1U);
    if ((int16_t)(cmp_lhs) > (int16_t)(cmp_rhs)) { goto L_0371; }
    return acc;
L_03a2:;
    base_reg = (uint16_t)(0U - (base_reg));
    cnt_reg = (uint16_t)((cnt_reg) + (0x0U));
    cnt_reg = (uint16_t)(0U - (cnt_reg));
    acc = (uint16_t)(cnt_reg);
    data_reg = (uint16_t)((data_reg) - (data_reg));
    { uint16_t divisor = (uint16_t)(mode); if (divisor != 0U) { uint32_t numer = ((uint32_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    acc = (uint16_t)(base_reg);
    { uint16_t divisor = (uint16_t)(mode); if (divisor != 0U) { uint32_t numer = ((uint32_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    acc = (uint16_t)(0U - (acc));
    base_reg = (uint16_t)(0U - (base_reg));
    cnt_reg = (uint16_t)((cnt_reg) + (0x0U));
    cnt_reg = (uint16_t)(0U - (cnt_reg));
    goto L_0391;
    return acc;
}

/* ============================================================================
 * CDF5:03C3 (phys 0xCE313..0xCE58E, size=636B)
 * Sliding-window boxcar accumulator: init_fields
 * ============================================================================ */
uint16_t boxcar_init_fields(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags)
{
    uint16_t attr_val = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t mode_val = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, stack_sp = 0U, data_seg = 0xCDF5U, ext_seg = 0xCDF5U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)buf_off; (void)sample_cnt; (void)scale_idx; (void)mode; (void)cur_val;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    base_reg = (uint16_t)(flags);
    cmp_lhs = (uint16_t)(src_reg); cmp_rhs = (uint16_t)(base_reg);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_reg)));
    rec_off = (uint16_t)(acc);
    acc = (uint16_t)(stack_sp);
    acc = (uint16_t)((acc) - (0x2U));
    chan_idx = (uint16_t)(acc);
    cnt_reg = (uint16_t)(buf_seg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x1a)));
L_03e8:;
    if ((src_reg) == (base_reg)) { goto L_03f9; }
    src_reg = (uint16_t)((src_reg) + (dst_reg));
    if ((uint16_t)(src_reg) <= (uint16_t)(cnt_reg)) { goto L_03f5; }
    src_reg = (uint16_t)(wfm_id);
L_03f5:;
    goto L_03e8;
L_03f9:;
    acc = (uint16_t)(stack_sp);
    acc = (uint16_t)((acc) - (0x2U));
    mode_val = (uint16_t)(acc);
    data_reg = (uint16_t)(0xFFC0U);
    cnt_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x1e)));
    data_reg = (uint16_t)(((uint16_t)(data_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    if ((mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x1c))) != (0x200U)) { goto L_0453; }
    ext_seg = (uint16_t)(rec_off);
    src_reg = (uint16_t)((src_reg) - (src_reg));
    dst_reg = (uint16_t)(mode_val);
L_0419:;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    acc = (uint16_t)((acc) & (data_reg));
    base_reg = (uint16_t)(chan_idx);
L_0421:;
    data_seg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(base_reg)));
    cnt_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_reg)));
    cnt_reg = (uint16_t)((cnt_reg) & (data_reg));
    if ((cnt_reg) == (acc)) { goto L_043f; }
    base_reg = (uint16_t)((base_reg) - (0x2U));
    if ((base_reg) != (dst_reg)) { goto L_0421; }
    src_reg = (uint16_t)((src_reg) + (0x2U));
    if ((src_reg) != (0x400U)) { goto L_0419; }
    goto L_044d;
L_043f:;
    mem_wr16(ext_seg, (uint16_t)(src_reg), (uint16_t)(0x8000U));
    src_reg = (uint16_t)((src_reg) + (0x2U));
    if ((src_reg) != (0x400U)) { goto L_0419; }
L_044d:;
    return acc;
L_0453:;
    data_seg = (uint16_t)(rec_off);
    src_reg = (uint16_t)((src_reg) - (src_reg));
    acc = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x1c)));
    cnt_reg = (uint16_t)(acc);
    cnt_reg = (uint16_t)(((uint16_t)(cnt_reg) >> ((0x2U) & 15U)));
L_0460:;
    mem_wr16(data_seg, (uint16_t)(src_reg), (uint16_t)((mem_rd16(data_seg, (uint16_t)(src_reg))) & (data_reg)));
    mem_wr16(data_seg, (uint16_t)(src_reg + 2), (uint16_t)((mem_rd16(data_seg, (uint16_t)(src_reg + 2))) & (data_reg)));
    mem_wr16(data_seg, (uint16_t)(src_reg + 4), (uint16_t)((mem_rd16(data_seg, (uint16_t)(src_reg + 4))) & (data_reg)));
    mem_wr16(data_seg, (uint16_t)(src_reg + 6), (uint16_t)((mem_rd16(data_seg, (uint16_t)(src_reg + 6))) & (data_reg)));
    src_reg = (uint16_t)((src_reg) + (0x8U));
    if (--cnt_reg != 0U) { goto L_0460; }
    status = (uint16_t)(data_reg);
    cnt_reg = (uint16_t)(0x2U);
    if ((acc) == (0x400U)) { goto L_048e; }
    cnt_reg = (uint16_t)(0x4U);
    if ((acc) == (0x800U)) { goto L_048e; }
    cnt_reg = (uint16_t)(0xAU);
    if ((acc) == (0x1400U)) { goto L_048e; }
    acc = (uint16_t)(0x1004U);
L_048e:;
    slot_idx = (uint16_t)(cnt_reg);
    data_reg = (uint16_t)((data_reg) - (data_reg));
    { uint16_t divisor = (uint16_t)(cnt_reg); if (divisor != 0U) { uint32_t numer = ((uint32_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    cur_val = (uint16_t)(acc);
    cnt_reg = (uint16_t)((cnt_reg) - 1U);
    cnt_reg = (uint16_t)(((uint16_t)(cnt_reg) << ((0x1U) & 15U)));
    limit_val = (uint16_t)(cnt_reg);
    cnt_reg = (uint16_t)((cnt_reg) + (0x2U));
    step_cnt = (uint16_t)(cnt_reg);
    { uint32_t prod = (uint32_t)acc * (uint32_t)(cnt_reg); acc = (uint16_t)prod; data_reg = (uint16_t)(prod >> 16); }
    attr_val = (uint16_t)(acc);
    data_seg = (uint16_t)(rec_off);
    src_reg = (uint16_t)((src_reg) - (src_reg));
    data_reg = (uint16_t)(limit_val);
L_04b1:;
    dst_reg = (uint16_t)(src_reg);
    cnt_reg = (uint16_t)((cnt_reg) - (cnt_reg));
L_04b5:;
    mem_block_op(ext_seg, dst_reg, data_seg, src_reg, cnt_reg); /* lodsw */
    base_reg = (uint16_t)(cnt_reg);
    base_reg = (uint16_t)((base_reg) + (0x2U));
L_04bb:;
    if ((mem_rd16(data_seg, (uint16_t)(base_reg + dst_reg))) != (acc)) { goto L_04c3; }
    mem_wr16(data_seg, (uint16_t)(base_reg + dst_reg), (uint16_t)(0x8000U));
L_04c3:;
    base_reg = (uint16_t)((base_reg) + (0x2U));
    if ((int16_t)(base_reg) <= (int16_t)(data_reg)) { goto L_04bb; }
    cnt_reg = (uint16_t)((cnt_reg) + (0x2U));
    if ((int16_t)(cnt_reg) < (int16_t)(data_reg)) { goto L_04b5; }
    src_reg = (uint16_t)((src_reg) + (0x2U));
    if ((src_reg) != (attr_val)) { goto L_04b1; }
    data_reg = (uint16_t)(status);
    acc = (uint16_t)(attr_val);
    acc = (uint16_t)((acc) - (step_cnt));
    rec_seg = (uint16_t)(acc);
    ext_seg = (uint16_t)(rec_off);
    src_reg = (uint16_t)((src_reg) - (src_reg));
    dst_reg = (uint16_t)(src_reg);
    if ((mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x1c))) != (0x400U)) { goto L_0541; }
L_04f3:;
    acc = (uint16_t)(slot_idx);
    tmp_val = (uint16_t)(acc);
L_04f9:;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    if ((acc) != (0x8000U)) { goto L_0514; }
L_0501:;
    src_reg = (uint16_t)((src_reg) + (0x2U));
    tmp_val = (uint16_t)((tmp_val) - 1U);
    if ((int16_t)(cmp_lhs) > (int16_t)(cmp_rhs)) { goto L_04f9; }
    dst_reg = (uint16_t)((dst_reg) + (step_cnt));
    if ((uint16_t)(src_reg) <= (uint16_t)(rec_seg)) { goto L_04f3; }
    goto L_044d;
L_0514:;
    src_reg = (uint16_t)(mode_val);
    base_reg = (uint16_t)(chan_idx);
L_051b:;
    data_seg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(base_reg)));
    cnt_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    cnt_reg = (uint16_t)((cnt_reg) & (data_reg));
    if ((cnt_reg) == (acc)) { goto L_0539; }
    cnt_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    cnt_reg = (uint16_t)((cnt_reg) & (data_reg));
    if ((cnt_reg) == (acc)) { goto L_0539; }
    base_reg = (uint16_t)((base_reg) - (0x2U));
    if ((base_reg) != (src_reg)) { goto L_051b; }
    goto L_0501;
L_0539:;
    mem_wr16(ext_seg, (uint16_t)(src_reg), (uint16_t)(0x8000U));
    goto L_0501;
L_0541:;
    if ((mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x1c))) != (0x800U)) { goto L_05a8; }
L_0548:;
    acc = (uint16_t)(slot_idx);
    tmp_val = (uint16_t)(acc);
L_054e:;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    if ((acc) != (0x8000U)) { goto L_0569; }
L_0556:;
    src_reg = (uint16_t)((src_reg) + (0x2U));
    tmp_val = (uint16_t)((tmp_val) - 1U);
    if ((int16_t)(cmp_lhs) > (int16_t)(cmp_rhs)) { goto L_054e; }
    dst_reg = (uint16_t)((dst_reg) + (step_cnt));
    if ((uint16_t)(src_reg) <= (uint16_t)(rec_seg)) { goto L_0548; }
    goto L_044d;
L_0569:;
    src_reg = (uint16_t)(mode_val);
    base_reg = (uint16_t)(chan_idx);
L_0570:;
    data_seg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(base_reg)));
    cnt_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    cnt_reg = (uint16_t)((cnt_reg) & (data_reg));
    if ((cnt_reg) == (acc)) { goto L_05a0; }
    cnt_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    cnt_reg = (uint16_t)((cnt_reg) & (data_reg));
    if ((cnt_reg) == (acc)) { goto L_05a0; }
    cnt_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    cnt_reg = (uint16_t)((cnt_reg) & (data_reg));
    if ((cnt_reg) == (acc)) { goto L_05a0; }
    cnt_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    cnt_reg = (uint16_t)((cnt_reg) & (data_reg));
    if ((cnt_reg) == (acc)) { goto L_05a0; }
    base_reg = (uint16_t)((base_reg) - (0x2U));
    if ((base_reg) != (src_reg)) { goto L_0570; }
    goto L_0556;
L_05a0:;
    mem_wr16(ext_seg, (uint16_t)(src_reg), (uint16_t)(0x8000U));
    goto L_0556;
L_05a8:;
    acc = (uint16_t)(slot_idx);
    tmp_val = (uint16_t)(acc);
L_05ae:;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    if ((acc) != (0x8000U)) { goto L_05c9; }
L_05b6:;
    src_reg = (uint16_t)((src_reg) + (0x2U));
    tmp_val = (uint16_t)((tmp_val) - 1U);
    if ((int16_t)(cmp_lhs) > (int16_t)(cmp_rhs)) { goto L_05ae; }
    dst_reg = (uint16_t)((dst_reg) + (step_cnt));
    if ((uint16_t)(src_reg) <= (uint16_t)(rec_seg)) { goto L_05a8; }
    goto L_044d;
L_05c9:;
    src_reg = (uint16_t)(mode_val);
    base_reg = (uint16_t)(chan_idx);
L_05d0:;
    data_seg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(base_reg)));
    cnt_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    cnt_reg = (uint16_t)((cnt_reg) & (data_reg));
    if ((cnt_reg) == (acc)) { goto L_0636; }
    cnt_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    cnt_reg = (uint16_t)((cnt_reg) & (data_reg));
    if ((cnt_reg) == (acc)) { goto L_0636; }
    cnt_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    cnt_reg = (uint16_t)((cnt_reg) & (data_reg));
    if ((cnt_reg) == (acc)) { goto L_0636; }
    cnt_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    cnt_reg = (uint16_t)((cnt_reg) & (data_reg));
    if ((cnt_reg) == (acc)) { goto L_0636; }
    cnt_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    cnt_reg = (uint16_t)((cnt_reg) & (data_reg));
    if ((cnt_reg) == (acc)) { goto L_0636; }
    cnt_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)));
    cnt_reg = (uint16_t)((cnt_reg) & (data_reg));
    if ((cnt_reg) == (acc)) { goto L_0636; }
    cnt_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    cnt_reg = (uint16_t)((cnt_reg) & (data_reg));
    if ((cnt_reg) == (acc)) { goto L_0636; }
    cnt_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)));
    cnt_reg = (uint16_t)((cnt_reg) & (data_reg));
    if ((cnt_reg) == (acc)) { goto L_0636; }
    cnt_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10)));
    cnt_reg = (uint16_t)((cnt_reg) & (data_reg));
    if ((cnt_reg) == (acc)) { goto L_0636; }
    cnt_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x12)));
    cnt_reg = (uint16_t)((cnt_reg) & (data_reg));
    if ((cnt_reg) == (acc)) { goto L_0636; }
    base_reg = (uint16_t)((base_reg) - (0x2U));
    if ((base_reg) != (src_reg)) { goto L_05d0; }
    goto L_05b6;
L_0636:;
    mem_wr16(ext_seg, (uint16_t)(src_reg), (uint16_t)(0x8000U));
    goto L_05b6;
    return acc;
}

/* ============================================================================
 * CE59:0000 (phys 0xCE590..0xCE5C9, size=58B)
 * DSP buffer clear/zero helper: process
 * ============================================================================ */
uint16_t dsp_zero_process(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, frame_bp = 0U;
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_0008:;
    if ((int16_t)(src_reg) >= (int16_t)(0x8U)) { goto L_0031; }
    status = (uint16_t)(0x0U);
    acc = param_wfm_attr_get(src_reg, 0x1U, frame_bp - 2, 0x1130U);
    if ((status) != (0x1U)) { goto L_002e; }
    acc = (uint16_t)(src_reg);
    goto L_0034;
L_002e:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0008;
L_0031:;
    acc = (uint16_t)(0xFFFFU);
L_0034:;
    return acc;
}

/* ============================================================================
 * CE59:003A (phys 0xCE5CA..0xCE71E, size=341B)
 * DSP buffer clear/zero helper: query_param (80287 FPU)
 * ============================================================================ */
uint16_t dsp_zero_query_param(uint16_t wfm_id, uint16_t buf_off)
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
    uint16_t acc = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)wfm_id; (void)slot_idx; (void)fp_tmp;
    fp_acc = 0.0;
    attr_val = (uint16_t)(int16_t)(0.0);
    slot_idx = (uint16_t)(0x0U);
L_004e:;
    acc = math_dep_find_stream(0x7U, frame_bp + 0xa, 0x1130U, frame_bp - 4, 0x1130U);
    status = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_006e; }
    goto L_0185;
L_006e:;
    acc = param_math_dep_get(status, 0x9U, frame_bp - 0x16, 0x1130U);
    acc = param_math_dep_get(status, 0xAU, frame_bp - 0x18, 0x1130U);
    if ((flags) != (0x1U)) { goto L_00a2; }
    if ((buf_off) == (0x1U)) { goto L_00ae; }
L_00a2:;
    if ((rec_off) != (0x1U)) { goto L_004e; }
    if ((buf_off) != (0x0U)) { goto L_004e; }
L_00ae:;
    acc = param_math_dep_get(status, 0x1U, frame_bp - 0x1a, 0x1130U);
    if ((rec_seg) != (0x0U)) { goto L_012e; }
    acc = param_math_dep_get(status, 0x2U, frame_bp - 6, 0x1130U);
    acc = param_math_dep_get(status, 0x4U, frame_bp - 0x10, 0x1130U);
    acc = param_trace_base_get(cur_val, 0x3U, frame_bp - 8, 0x1130U);
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x1DU, 0U, tmp_val, frame_bp - 0xc); /* param_db_get */
L_011b:;
    fp_acc = (double)(int16_t)(step_cnt);
    fp_acc = ((double)(int16_t)(step_cnt) * (double)(int16_t)(limit_val));
    fp_acc = (fp_acc + (double)(int16_t)(attr_val));
    attr_val = (uint16_t)(int16_t)(fp_acc);
    goto L_004e;
L_012e:;
    if ((rec_seg) == (0x1U)) { goto L_0137; }
    goto L_004e;
L_0137:;
    acc = param_math_dep_get(status, 0x2U, frame_bp - 6, 0x1130U);
    acc = param_math_dep_get(status, 0x4U, frame_bp - 0x10, 0x1130U);
    if ((buf_off) != (0x1U)) { goto L_016f; }
    acc = (uint16_t)(0x5U);
    goto L_0177;
L_016f:;
    acc = (uint16_t)(0x7U);
L_0177:;
    acc = param_wfm_store_get(cur_val, acc, 0U, 0U);
    goto L_011b;
L_0185:;
    fp_acc = (double)(int16_t)(attr_val);
    return acc;
}

/* ============================================================================
 * CE72:0000 (phys 0xCE720..0xCE73F, size=32B)
 * DSP buffer copy helper: set_state
 * ============================================================================ */
uint16_t dsp_copy_set_state(void)
{
    uint16_t acc = 0U;
    acc = rom_ipc_queue_create_b(2U, 0x44U, 0x1U);
    mem_wr16(0x2887U, 0x0004U, (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * CE72:0020 (phys 0xCE740..0xCE75F, size=32B)
 * DSP buffer copy helper: set_state
 * ============================================================================ */
uint16_t dsp_copy_set_state_2(void)
{
    uint16_t acc = 0U;
    acc = rom_ipc_queue_create_b(2U, 0x45U, 0x1U);
    mem_wr16(0x2887U, 0x0006U, (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * CE72:0040 (phys 0xCE760..0xCE7B3, size=84B)
 * DSP buffer copy helper: process
 * ============================================================================ */
uint16_t dsp_copy_process(void)
{
    uint16_t acc = 0U;
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x2887U, 0x0004U));
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x2887U, 0x0006U));
    acc = rom_sub_F0BB_0034(1U, 0x1800U);
    mem_wr16(0x2887U, 0x0002U, (uint16_t)(acc));
    mem_wr16(0x2887U, 0x0000U, (uint16_t)(acc));
    acc = ll1_parser_init_fields();
    acc = trig_route_init_fields();
    mem_wr16(0x2880U, 0x0000U, (uint16_t)(0x0U));
    return acc;
}

/* ============================================================================
 * CE7D:0000 (phys 0xCE7D0..0xCE7FF, size=48B)
 * DSP minimum sample finder: process
 * ============================================================================ */
uint16_t dsp_min_process(uint16_t wfm_id)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    acc = param_channel_cfg_get(wfm_id, 0x1U, frame_bp - 6, 0x1130U);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((acc) | (slot_idx));
    return acc;
}

/* ============================================================================
 * C7F0:6900 (phys 0xCE800..0xCE822, size=35B)
 * Calibration waveform stream helper: get_state
 * ============================================================================ */
uint16_t cal_stream_get_state(void)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U;
    acc = param_channel_cfg_get(0U, 0U, 0U, 0U);
    acc = rom_sub_F7DA_0028(4U, cur_val, slot_idx, status, 0x8000U);
    return acc;
}

/* ============================================================================
 * CE83:0000 (phys 0xCE830..0xCEB45, size=790B)
 * DSP maximum sample finder: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t dsp_max_dispatch(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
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
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCE83U, ext_seg = 0xCE83U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)cur_val; (void)limit_val; (void)slot_idx; (void)status; (void)step_cnt; (void)tmp_val; (void)fp_tmp;
    acc = param_wfm_attr_get(wfm_id, 0x8U, frame_bp - 0xe, 0x1130U);
    if ((attr_val) == (0x1U)) { goto L_0025; }
    goto L_010f;
L_0025:;
    acc = (uint16_t)(buf_off);
    if ((uint16_t)(acc) <= (uint16_t)(0x4U)) { goto L_0030; }
    goto L_0304;
L_0030:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_00c8;
    case 1U: goto L_0043;
    case 2U: goto L_0043;
    case 3U: goto L_00ce;
    case 4U: goto L_00d7;
    default: break;
    }
L_0043:;
    dst_reg = (uint16_t)(wfm_id);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCE83U, (uint16_t)(0x316))));
    data_seg = (uint16_t)(mem_rd16(0xCE83U, (uint16_t)(0x318)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1e)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCE83U, (uint16_t)(0x31e))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCE83U, (uint16_t)(0x31a))));
    data_seg = (uint16_t)(mem_rd16(0xCE83U, (uint16_t)(0x31c)));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1e))) != (0x0U)) { goto L_0093; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xCE83U, (uint16_t)(0x320)));
    goto L_0099;
L_0093:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xCE83U, (uint16_t)(0x328)));
L_0099:;
    rec_seg = (uint16_t)(int16_t)(fp_acc);
    if ((buf_off) == (0x1U)) { goto L_00a6; }
    goto L_030c;
L_00a6:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1e)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCE83U, (uint16_t)(0x31e))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCE83U, (uint16_t)(0x31a))));
    data_seg = (uint16_t)(mem_rd16(0xCE83U, (uint16_t)(0x31c)));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x14)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x14))) * (double)(int16_t)(rec_seg));
    goto L_0310;
L_00c8:;
    fp_acc = 0.0;
    goto L_0310;
L_00ce:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xCE83U, (uint16_t)(0x320)));
    goto L_0310;
L_00d7:;
    dst_reg = (uint16_t)(wfm_id);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCE83U, (uint16_t)(0x316))));
    data_seg = (uint16_t)(mem_rd16(0xCE83U, (uint16_t)(0x318)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1e)));
    if ((acc) != (buf_seg)) { goto L_00c8; }
    goto L_00ce;
L_010f:;
    acc = (uint16_t)(mem_rd16(0xCE83U, (uint16_t)(0x330)));
    data_reg = (uint16_t)(mem_rd16(0xCE83U, (uint16_t)(0x332)));
    rec_off = (uint16_t)(acc);
    flags = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(wfm_id);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCE83U, (uint16_t)(0x316))));
    data_seg = (uint16_t)(mem_rd16(0xCE83U, (uint16_t)(0x318)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
L_0135:;
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = (uint16_t)((acc) | (data_reg));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0142; }
    goto L_0304;
L_0142:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((uint16_t)(acc) <= (uint16_t)(0x11U)) { goto L_014f; }
    goto L_02f8;
L_014f:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_017c;
    case 1U: goto L_018d;
    case 2U: goto L_019e;
    case 3U: goto L_017c;
    case 4U: goto L_018d;
    case 5U: goto L_019e;
    case 6U: goto L_01aa;
    case 7U: goto L_01bb;
    case 8U: goto L_02f8;
    case 9U: goto L_02f8;
    case 10U: goto L_01cc;
    case 11U: goto L_01dd;
    case 12U: goto L_02f8;
    case 13U: goto L_02f8;
    case 14U: goto L_01ee;
    case 15U: goto L_01ee;
    case 16U: goto L_02f8;
    case 17U: goto L_029f;
    default: break;
    }
L_017c:;
    rec_off = (uint16_t)((rec_off) - (0x4U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x12) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 4)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 4))) + mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))));
    goto L_02f5;
L_018d:;
    rec_off = (uint16_t)((rec_off) - (0x4U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x12) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 4)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))) - mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 4))));
    goto L_02f5;
L_019e:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x12) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    fp_acc = -(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))));
    goto L_02f5;
L_01aa:;
    rec_off = (uint16_t)((rec_off) - (0x4U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x12) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 4)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 4))) * mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))));
    goto L_02f5;
L_01bb:;
    rec_off = (uint16_t)((rec_off) - (0x4U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x12) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 4)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))) / mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 4))));
    goto L_02f5;
L_01cc:;
    rec_off = (uint16_t)((rec_off) + (0x4U));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg + 2) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    goto L_02f2;
L_01dd:;
    rec_off = (uint16_t)((rec_off) + (0x4U));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg + 2) + 2U));
    fp_acc = (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    goto L_02f2;
L_01ee:;
    rec_off = (uint16_t)((rec_off) + (0x4U));
    if ((buf_off) != (0x0U)) { goto L_01fe; }
L_01f8:;
    fp_acc = 0.0;
    goto L_02f2;
L_01fe:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    if ((acc) != (0x1U)) { goto L_0224; }
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x14)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg + 0x14) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    goto L_023e;
L_0224:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x14)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg + 0x14) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg))) != (0x0U)) { goto L_0238; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xCE83U, (uint16_t)(0x320)));
    goto L_023e;
L_0238:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xCE83U, (uint16_t)(0x328)));
L_023e:;
    rec_seg = (uint16_t)(int16_t)(fp_acc);
    acc = (uint16_t)(buf_off);
    acc = (uint16_t)((acc) - 1U);
    if ((uint16_t)(acc) <= (uint16_t)(0x3U)) { goto L_024e; }
    goto L_02f8;
L_024e:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_025f;
    case 1U: goto L_0270;
    case 2U: goto L_0276;
    case 3U: goto L_0289;
    default: break;
    }
L_025f:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x10)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg + 0x10) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))) * (double)(int16_t)(rec_seg));
    goto L_02f2;
L_0270:;
    fp_acc = (double)(int16_t)(rec_seg);
    goto L_02f2;
L_0276:;
    fp_acc = (double)(int16_t)(rec_seg);
L_027a:;
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F8B7_0000(0U);
    goto L_02f2;
L_0289:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1e)));
    if ((acc) == (buf_seg)) { goto L_0297; }
    goto L_01f8;
L_0297:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xCE83U, (uint16_t)(0x320)));
    goto L_02f2;
L_029f:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    step_cnt = (uint16_t)(acc);
    limit_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xc) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)));
    if ((data_reg) != (mem_rd16(0xCE83U, (uint16_t)(0x336)))) { goto L_02cd; }
    if ((acc) != (mem_rd16(0xCE83U, (uint16_t)(0x334)))) { goto L_02cd; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x12) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    goto L_027a;
L_02cd:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xc) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)));
    if ((data_reg) != (mem_rd16(0xCE83U, (uint16_t)(0x33a)))) { goto L_02f8; }
    if ((acc) != (mem_rd16(0xCE83U, (uint16_t)(0x338)))) { goto L_02f8; }
    acc = dsp_scale_fpu_calc_3(rec_off, flags);
L_02f2:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x12) + 2U));
L_02f5:;
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (fp_acc));
L_02f8:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    goto L_0135;
L_0304:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x12) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    goto L_0310;
L_030c:;
    fp_acc = (double)(int16_t)(rec_seg);
L_0310:;
    return acc;
}

/* ============================================================================
 * CEB7:0000 (phys 0xCEB70..0xCEBC4, size=85B)
 * Executive command opcode 313 handler: DSP peak-to-peak detector (coord)
 * ============================================================================ */
uint16_t exec_cmd_313_dsp_peak_coord(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCEB7U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)msg_off; (void)msg_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    status = (uint16_t)(acc);
    if ((status) != (0x0U)) { goto L_0036; }
    acc = cal_disp_process_2(0x1U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_002f; }
    status = (uint16_t)(0x1U);
    acc = cal_disp_ipc_send();
L_002f:;
    acc = ui_refresh_all_primary();
    goto L_003b;
L_0036:;
    acc = cal_disp_ipc_send();
L_003b:;
    acc = param_inst_master_set(0U, 0x2DU, frame_bp - 2, 0x1130U);
    return acc;
}

/* ============================================================================
 * CEB7:0055 (phys 0xCEBC5..0xCEC52, size=142B)
 * DSP peak-to-peak detector: ipc_send
 * ============================================================================ */
uint16_t dsp_peak_ipc_send(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCEB7U;
    (void)wfm_id; (void)buf_off; (void)attr_val; (void)flags; (void)limit_val; (void)step_cnt; (void)tmp_val;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    cur_val = (uint16_t)(acc);
    if ((int16_t)(status) > (int16_t)(0x1F40U)) { goto L_0099; }
    acc = param_vertical_cfg_get(cur_val, 0x4U, frame_bp - 4, 0x1130U);
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) - (slot_idx));
    src_reg = (uint16_t)(acc);
    if ((int16_t)(src_reg) > (int16_t)(0xCU)) { goto L_0099; }
    if ((int16_t)(src_reg) >= (int16_t)(0xFFF4U)) { goto L_00dd; }
L_0099:;
    acc = (uint16_t)(0xF000U);
    attr_val = (uint16_t)(acc);
    flags = (uint16_t)(acc);
    step_cnt = (uint16_t)(0x150U);
    acc = (uint16_t)(cur_val);
    limit_val = (uint16_t)(acc);
    acc = (uint16_t)(status);
    tmp_val = (uint16_t)(acc);
    acc = rom_ipc_send(5U, mem_rd16(0x264BU, 0x000EU), frame_bp - 0x28, 0x1130U, 0x22U, 0U);
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x1897U, 0x048EU));
L_00dd:;
    return acc;
}

/* ============================================================================
 * CEB7:00E3 (phys 0xCEC53..0xCED1E, size=204B)
 * Executive command opcode 336 handler: DSP peak-to-peak detector (fpu_calc)
 * ============================================================================ */
uint16_t exec_cmd_336_dsp_peak_fpu_calc(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCEB7U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)fp_tmp;
    acc = param_inst_master_get(0U, 0x2DU, frame_bp - 6, 0x1130U);
    if ((cur_val) != (0x1U)) { goto L_0108; }
    goto L_01a9;
L_0108:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)));
    status = (uint16_t)(acc);
    src_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    if ((int16_t)(status) <= (int16_t)(0x1F40U)) { goto L_0137; }
    acc = rom_sub_E29D_0000(7U, 0xE1U, acc, acc, acc, 0U, 0xFFFFU, 0xF000U);
    goto L_01a9;
L_0137:;
    acc = param_vertical_cfg_get(src_reg, 0x4U, frame_bp - 4, 0x1130U);
    acc = param_vertical_cfg_get(src_reg, 0U, frame_bp - 0xa, 0x1130U);
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)((acc) - (status));
    acc = cal_disp_fpu_scale(acc);
    limit_val = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(limit_val);
    fp_acc = ((double)(int16_t)(tmp_val) - (double)(int16_t)(limit_val));
    tmp_val = (uint16_t)(int16_t)(fp_acc);
    acc = param_vertical_cfg_set(src_reg, 0U, frame_bp - 0xa, 0x1130U);
    acc = cal_disp_fpu_scale_4(status, src_reg, 0x1U, frame_bp - 0xe, 0x1130U);
    acc = ui_refresh_all_primary();
    acc = rom_sub_FAD2_0085(0U);
L_01a9:;
    return acc;
}

/* ============================================================================
 * CED3:0000 (phys 0xCED30..0xCED56, size=39B)
 * Executive command opcode 326 handler: DSP envelope min/max updater (process)
 * ============================================================================ */
uint16_t exec_cmd_326_dsp_env_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U;
    acc = (uint16_t)(msg_off);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_inst_master_set(0U, 0x28U, acc, msg_seg);
    acc = ui_refresh_all_secondary();
    return acc;
}

/* ============================================================================
 * CED3:0027 (phys 0xCED57..0xCEE26, size=208B)
 * Executive command opcode 327 handler: DSP envelope min/max updater (coord)
 * ============================================================================ */
uint16_t exec_cmd_327_dsp_env_coord(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCED3U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)msg_off; (void)msg_seg; (void)limit_val;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    cur_val = (uint16_t)(acc);
    if ((cur_val) != (0x2U)) { goto L_00a0; }
    slot_idx = (uint16_t)(0x1U);
L_0043:;
    acc = param_inst_master_set(0U, 0x29U, frame_bp - 6, 0x1130U);
    acc = param_inst_master_get(0U, 0x2DU, frame_bp - 2, 0x1130U);
    acc = (uint16_t)(status);
    if ((acc) == (slot_idx)) { goto L_0088; }
    acc = (uint16_t)(slot_idx);
    limit_val = (uint16_t)(acc);
    acc = exec_cmd_313_dsp_peak_coord(frame_bp - 0x28, 0x1130U);
    goto L_0099;
L_0088:;
    if ((cur_val) == (0x2U)) { goto L_0099; }
    acc = cal_disp_process_2(0U);
L_0099:;
    acc = ui_refresh_all_primary();
    goto L_00f1;
L_00a0:;
    slot_idx = (uint16_t)(0x0U);
    acc = param_inst_master_get(0U, 0xBU, frame_bp - 8, 0x1130U);
    if ((tmp_val) != (0xFFFFU)) { goto L_00cd; }
    acc = (uint16_t)(0xFAU);
    goto L_00e8;
L_00cd:;
    acc = trace_desc_coord_4(tmp_val);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_00df; }
    goto L_0043;
L_00df:;
    acc = (uint16_t)(0xDFU);
L_00e8:;
    acc = rom_report_instrument_error(1U, acc);
L_00f1:;
    return acc;
}

/* ============================================================================
 * CED3:00F7 (phys 0xCEE27..0xCEE43, size=29B)
 * DSP envelope min/max updater: get_state
 * ============================================================================ */
uint16_t dsp_env_get_state(uint16_t wfm_id)
{
    uint16_t acc = 0U, frame_bp = 0U;
    (void)wfm_id;
    acc = param_inst_master_set(0U, 0x29U, frame_bp + 0xa, 0x1130U);
    return acc;
}

/* ============================================================================
 * CED3:0114 (phys 0xCEE44..0xCEEE1, size=158B)
 * Executive command opcode 333 handler: DSP envelope min/max updater (fpu_compare)
 * ============================================================================ */
uint16_t exec_cmd_333_dsp_env_fpu_compare(uint16_t msg_off, uint16_t msg_seg)
{
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCED3U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    status = (uint16_t)(int16_t)(mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xCED3U, (uint16_t)(0x528)));
    slot_idx = (uint16_t)(int16_t)(mem_fpu_rd64_bits(mem_rd64(0xCED3U, (uint16_t)(0x528))));
    fp_acc = (double)(int16_t)(status);
    cmp_lhs = (((double)(int16_t)(status)) < ((double)(int16_t)(slot_idx))) ? 0U : ((((double)(int16_t)(status)) > ((double)(int16_t)(slot_idx))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_0160; }
    acc = rom_report_instrument_error(5U, 0x13C2U, acc, acc, acc, 0U);
    fp_acc = (double)(int16_t)(slot_idx);
    goto L_018f;
L_0160:;
    fp_acc = fp_val;
    cmp_lhs = ((fp_val) < (mem_fpu_rd64_bits(mem_rd64(0xCED3U, (uint16_t)(0x530))))) ? 0U : (((fp_val) > (mem_fpu_rd64_bits(mem_rd64(0xCED3U, (uint16_t)(0x530))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_018b; }
    acc = rom_report_instrument_error(5U, 0x13C2U, acc, acc, acc, 0U);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xCED3U, (uint16_t)(0x530)));
    goto L_018f;
L_018b:;
    fp_acc = fp_val;
L_018f:;
    status = (uint16_t)(int16_t)(fp_acc);
    acc = param_inst_master_set(0U, 0x2AU, frame_bp - 0xc, 0x1130U);
    acc = ui_refresh_all_secondary();
    return acc;
}

/* ============================================================================
 * CED3:01B2 (phys 0xCEEE2..0xCEF5E, size=125B)
 * Executive command opcode 334 handler: DSP envelope min/max updater (fpu_compare)
 * ============================================================================ */
uint16_t exec_cmd_334_dsp_env_fpu_compare(uint16_t msg_off, uint16_t msg_seg)
{
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCED3U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)status; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    fp_acc = fp_val;
    cmp_lhs = ((fp_val) < (mem_fpu_rd64_bits(mem_rd64(0xCED3U, (uint16_t)(0x538))))) ? 0U : (((fp_val) > (mem_fpu_rd64_bits(mem_rd64(0xCED3U, (uint16_t)(0x538))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_01f4; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xCED3U, (uint16_t)(0x538)));
L_01dc:;
    status = (uint16_t)(int16_t)(fp_acc);
    acc = rom_report_instrument_error(5U, 0x13C3U, acc, acc, acc, 0U);
    goto L_0215;
L_01f4:;
    fp_acc = fp_val;
    cmp_lhs = ((fp_val) < (mem_fpu_rd64_bits(mem_rd64(0xCED3U, (uint16_t)(0x530))))) ? 0U : (((fp_val) > (mem_fpu_rd64_bits(mem_rd64(0xCED3U, (uint16_t)(0x530))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_020d; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xCED3U, (uint16_t)(0x530)));
    goto L_01dc;
L_020d:;
    fp_acc = fp_val;
    status = (uint16_t)(int16_t)(fp_val);
L_0215:;
    acc = param_inst_master_set(0U, 0x2BU, frame_bp - 0xc, 0x1130U);
    return acc;
}

/* ============================================================================
 * CED3:022F (phys 0xCEF5F..0xCEFC1, size=99B)
 * Executive command opcode 337 handler: DSP envelope min/max updater (fpu_calc)
 * ============================================================================ */
uint16_t exec_cmd_337_dsp_env_fpu_calc(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCED3U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)slot_idx; (void)fp_acc; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = (uint16_t)((acc) + (0xFFFFU));
    status = (uint16_t)(acc);
    if ((int16_t)(status) < (int16_t)(0x0U)) { goto L_0252; }
    if ((int16_t)(acc) <= (int16_t)(mem_rd16(0x2B2EU, 0x0000U))) { goto L_0268; }
L_0252:;
    acc = rom_report_instrument_error(5U, 0xFBU, acc, acc, status, 0U);
    goto L_028c;
L_0268:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    slot_idx = (uint16_t)(int16_t)(mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    acc = param_cursor_cfg_set(status, 0x2AU, frame_bp - 6, 0x1130U);
    acc = ui_refresh_all_primary();
L_028c:;
    return acc;
}

/* ============================================================================
 * CED3:0292 (phys 0xCEFC2..0xCF256, size=661B)
 * Executive command opcode 25 handler: DSP envelope min/max updater (dispatch)
 * ============================================================================ */
uint16_t exec_cmd_025_dsp_env_dispatch(void)
{
    uint16_t attr_val = 0U;
    uint16_t cfg_word = 0U;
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
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCED3U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp;
    acc = param_inst_master_get(0U, 0xBU, frame_bp - 2, 0x1130U);
    if ((status) != (0xFFFFU)) { goto L_02cc; }
    acc = (uint16_t)(0xFAU);
L_02c0:;
    acc = rom_report_instrument_error(1U, acc);
    goto L_0521;
L_02cc:;
    acc = param_inst_master_get(0U, 0x29U, frame_bp - 0x2a, 0x1130U);
    if ((entry_id) == (0x3U)) { goto L_02f4; }
    acc = (uint16_t)(0xD5U);
    goto L_02c0;
L_02f4:;
    acc = param_cursor_cfg_get(status, 0x12U, frame_bp - 0x2c, 0x1130U);
    acc = (uint16_t)(cfg_word);
    if ((uint16_t)(acc) <= (uint16_t)(0x3U)) { goto L_0313; }
    goto L_03a0;
L_0313:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_03a0;
    case 1U: goto L_0391;
    case 2U: goto L_03a0;
    case 3U: goto L_0324;
    default: break;
    }
L_0324:;
    acc = param_cursor_cfg_get(status, 0x6U, frame_bp - 4, 0x1130U);
    acc = param_cursor_cfg_get(status, 0x7U, frame_bp - 6, 0x1130U);
    acc = param_trace_state_get(status, 0x3U, frame_bp - 0x2e, 0x1130U);
    acc = param_probe_cfg_get(mask_bits, 0U, frame_bp - 0xa, 0x1130U);
    acc = (uint16_t)(limit_val);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x9U) & 0xFFU));
    acc = (uint16_t)((uint16_t)((int16_t)(acc) >> (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    step_cnt = (uint16_t)(acc);
    acc = (uint16_t)(slot_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(step_cnt); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(step_cnt); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    cur_val = (uint16_t)(acc);
    goto L_03c8;
L_0391:;
    acc = (uint16_t)(0x100U);
    goto L_02c0;
L_03a0:;
    acc = param_cursor_cfg_get(status, 0x3U, frame_bp - 4, 0x1130U);
    acc = param_cursor_cfg_get(status, 0x4U, frame_bp - 6, 0x1130U);
L_03c8:;
    acc = (uint16_t)(slot_idx);
    if ((int16_t)(acc) <= (int16_t)(cur_val)) { goto L_03df; }
    step_cnt = (uint16_t)(acc);
    acc = (uint16_t)(cur_val);
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(step_cnt);
    cur_val = (uint16_t)(acc);
L_03df:;
    acc = param_channel_cfg_get(status, 0x1U, frame_bp - 0x24, 0x1130U);
    err_code = (uint16_t)(0x0U);
    range_hi = (uint16_t)(0x0U);
    src_reg = (uint16_t)(slot_idx);
L_0400:;
    if ((int16_t)(src_reg) > (int16_t)(cur_val)) { goto L_041b; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (range_lo));
    data_seg = (uint16_t)(mode_val);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    err_code = (uint16_t)((err_code) + (acc));
    range_hi = (uint16_t)((range_hi) + (data_reg));
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0400;
L_041b:;
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((acc) - (slot_idx));
    acc = (uint16_t)((acc) + 1U);
    acc = rom_fpu_load_i16(1U, acc);
    fp_val = (fp_acc);
    fp_acc = (double)(int16_t)(err_code);
    fp_acc = ((double)(int16_t)(err_code) / fp_val);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F7CB_002F(0U);
    tmp_val = (uint16_t)(acc);
    acc = param_trace_desc_get(status, 0x6U, frame_bp - 0x1c, 0x1130U);
    acc = param_trace_desc_get(status, 0x8U, frame_bp - 0x20, 0x1130U);
    acc = boxcar_fpu_scale_3(tmp_val, frame_bp - 0x1c, 0x1130U, frame_bp - 0x20, 0x1130U);
    rec_off = (uint16_t)(int16_t)(fp_acc);
    acc = param_cursor_cfg_get(status, 0x2AU, frame_bp - 0x10, 0x1130U);
    acc = param_cursor_cfg_get(status, 0x2BU, frame_bp - 0x14, 0x1130U);
    fp_acc = (double)(int16_t)(flags);
    fp_acc = ((double)(int16_t)(attr_val) - (double)(int16_t)(flags));
    attr_val = (uint16_t)(int16_t)(fp_acc);
    acc = param_cursor_cfg_set(status, 0x2AU, frame_bp - 0x10, 0x1130U);
    fp_acc = (double)(int16_t)(rec_off);
    acc = rom_fpu_check_exception(1U, status);
    acc = cal_scale_fpu_scale_7(0U, 0U, 0U, 0U, 0U);
    flags = (uint16_t)(int16_t)((double)(int16_t)(rec_off));
    fp_acc = (double)(int16_t)(flags);
    fp_acc = ((double)(int16_t)(flags) + (double)(int16_t)(attr_val));
    attr_val = (uint16_t)(int16_t)(fp_acc);
    acc = param_cursor_cfg_set(status, 0x2AU, frame_bp - 0x10, 0x1130U);
    acc = param_cursor_cfg_set(status, 0x2BU, frame_bp - 0x14, 0x1130U);
    acc = ui_refresh_all_primary();
L_0521:;
    return acc;
}
