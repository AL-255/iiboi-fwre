/**
 * @file cursor_readout_acq.c
 * @brief Tektronix 11801 Executive Processor — Bank 1: Cursor Manager, Readout Manager, Acquisition Controller & Classes 21..24 (B700..BFCB).
 *
 * Physical ROM Region : 0xB701F .. 0xBFC15 (121 functions)
 * Architecture        : Intel 80286 Real Mode + Intel 80287 FPU
 * Compiler            : Intel iC-86 (large memory model)
 */

#include "bank1_internal.h"
/* ============================================================================
 * B592:16FF (phys 0xB701F..0xB7101, size=227B)
 * Task T16 dual-trace cursor monitor: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t cursor_t16_fpu_scale_3(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t cur_val = 0U;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB592U, ext_seg = 0xB592U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp; (void)src_reg; (void)ext_seg;
    src_reg = (uint16_t)(0x001EU);
    ext_seg = 0x26BEU;
    dst_reg = (uint16_t)(0x001EU);
    data_seg = 0x26BEU;
    fp_acc = mem_fpu_rd32(0x26BEU, 0x0028U);
    fp_acc = (mem_fpu_rd32(0x26BEU, 0x0028U) - mem_fpu_rd32(0x26BEU, 0x001EU));
    fp_val = (fp_acc);
    fp_acc = 0.0;
    cmp_lhs = ((0.0) < (fp_val)) ? 0U : (((0.0) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((cmp_lhs) != (cmp_rhs)) { goto L_173c; }
    acc = cursor_t16_copy_buf(meas_id, chan_id);
    goto L_17dc;
L_173c:;
    fp_acc = 0.0;
    cmp_lhs = ((0.0) < (fp_val)) ? 0U : (((0.0) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_1752; }
    fp_acc = (double)(int16_t)(mem_rd16(0xB592U, (uint16_t)(0x1c6c)));
    goto L_1755;
L_1752:;
    fp_acc = 1.0;
L_1755:;
    fp_acc = (fp_acc / fp_val);
    fp_val = (fp_acc);
    acc = param_inst_master_get(0U, 0xBU, frame_bp - 0xc, 0x1130U);
    acc = param_cursor_cfg_get(slot_idx, 0x2EU, frame_bp - 0xa, 0x1130U);
    if ((status) != (0x7U)) { goto L_1792; }
    status = (uint16_t)(0x6U);
    goto L_1797;
L_1792:;
    status = (uint16_t)(0x0U);
L_1797:;
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = rom_sprintf_endptr(4U, meas_id, chan_id, 0x1CBFU, 0xB592U);
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
L_17b9:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x10) + 2U));
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg - 1))) != (0x20U)) { goto L_17c7; }
    tmp_val = (uint16_t)((tmp_val) - 1U);
    goto L_17b9;
L_17c7:;
    acc = param_acq_ctrl_get(status, 0x3U, tmp_val, cur_val);
L_17dc:;
    return acc;
}

/* ============================================================================
 * B592:17E2 (phys 0xB7102..0xB717C, size=123B)
 * Task T16 dual-trace cursor monitor: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t cursor_t16_fpu_calc_4(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx)
{
    uint16_t cur_val = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB592U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_acc; (void)fp_tmp;
    acc = (uint16_t)(meas_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB592U, (uint16_t)(0x1c68))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB592U, (uint16_t)(0x1c64))));
    data_seg = (uint16_t)(mem_rd16(0xB592U, (uint16_t)(0x1c66)));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 4)));
    acc = rom_fpu_check_exception(0U);
    acc = rom_sprintf_endptr(4U, chan_id, slot_idx, 0x1CC5U, 0xB592U);
    cur_val = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
L_1820:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg - 1))) != (0x20U)) { goto L_182e; }
    cur_val = (uint16_t)((cur_val) - 1U);
    goto L_1820;
L_182e:;
    acc = (uint16_t)(meas_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB592U, (uint16_t)(0x1c68))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB592U, (uint16_t)(0x1c64))));
    data_seg = (uint16_t)(mem_rd16(0xB592U, (uint16_t)(0x1c66)));
    acc = param_acq_ctrl_get(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)), 0x3U, cur_val, status);
    return acc;
}

/* ============================================================================
 * B592:185D (phys 0xB717D..0xB71D9, size=93B)
 * Task T16 dual-trace cursor monitor: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t cursor_t16_fpu_calc_5(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB592U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_acc; (void)fp_tmp;
    dst_reg = (uint16_t)(0x001EU);
    data_seg = 0x26BEU;
    fp_acc = mem_fpu_rd32(0x26BEU, 0x0036U);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sprintf_endptr(4U, meas_id, chan_id, 0x1CCBU, 0xB592U);
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
L_188c:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg - 1))) != (0x20U)) { goto L_189a; }
    slot_idx = (uint16_t)((slot_idx) - 1U);
    goto L_188c;
L_189a:;
    acc = param_acq_ctrl_get(mem_rd16(0x26BEU, 0x003AU), 0x3U, slot_idx, status);
    return acc;
}

/* ============================================================================
 * B592:18BA (phys 0xB71DA..0xB7290, size=183B)
 * Task T16 dual-trace cursor monitor: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t cursor_t16_fpu_calc_6(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t cur_val = 0U;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_acc; (void)fp_tmp;
    limit_val = (uint16_t)(0x4U);
    acc = param_inst_master_get(0U, 0xBU, frame_bp - 0xe, 0x1130U);
    acc = param_cursor_cfg_get(cur_val, 0x12U, frame_bp - 0x10, 0x1130U);
    if ((tmp_val) != (0x3U)) { goto L_191f; }
    acc = param_cursor_cfg_get(cur_val, 0x6U, frame_bp - 0x14, 0x1130U);
    acc = wfm_fpu_process_3(cur_val, limit_val, step_cnt);
    step_cnt = (uint16_t)(acc);
    goto L_1933;
L_191f:;
    acc = (uint16_t)(mem_rd16(0x26BEU, 0x0040U));
    step_cnt = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x26BEU, 0x0044U));
    cur_val = (uint16_t)(acc);
L_1933:;
    acc = cursor_t16_get_state_2(step_cnt, cur_val, frame_bp - 8, 0x1130U, frame_bp - 0xc, 0x1130U);
    status = (uint16_t)(acc);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(1U, slot_idx);
    acc = cursor_t16_eval(meas_id, chan_id, status, 0U, 0U, 0U, 0U, 0U);
    return acc;
}

/* ============================================================================
 * B592:1971 (phys 0xB7291..0xB7347, size=183B)
 * Task T16 dual-trace cursor monitor: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t cursor_t16_fpu_calc_7(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t cur_val = 0U;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_acc; (void)fp_tmp;
    limit_val = (uint16_t)(0x4U);
    acc = param_inst_master_get(0U, 0xBU, frame_bp - 0xe, 0x1130U);
    acc = param_cursor_cfg_get(cur_val, 0x12U, frame_bp - 0x10, 0x1130U);
    if ((tmp_val) != (0x3U)) { goto L_19d6; }
    acc = param_cursor_cfg_get(cur_val, 0x7U, frame_bp - 0x14, 0x1130U);
    acc = wfm_fpu_process_3(cur_val, limit_val, step_cnt);
    step_cnt = (uint16_t)(acc);
    goto L_19ea;
L_19d6:;
    acc = (uint16_t)(mem_rd16(0x26BEU, 0x0042U));
    step_cnt = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x26BEU, 0x0044U));
    cur_val = (uint16_t)(acc);
L_19ea:;
    acc = cursor_t16_get_state_2(step_cnt, cur_val, frame_bp - 8, 0x1130U, frame_bp - 0xc, 0x1130U);
    status = (uint16_t)(acc);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(1U, slot_idx);
    acc = cursor_t16_eval(meas_id, chan_id, status, 0U, 0U, 0U, 0U, 0U);
    return acc;
}

/* ============================================================================
 * B592:1A28 (phys 0xB7348..0xB745A, size=275B)
 * Task T16 dual-trace cursor monitor: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t cursor_t16_fpu_calc_8(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t rec_off = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_acc; (void)fp_tmp;
    rec_off = (uint16_t)(0x4U);
    acc = param_inst_master_get(0U, 0xBU, frame_bp - 0x1a, 0x1130U);
    acc = param_cursor_cfg_get(limit_val, 0x12U, frame_bp - 0x20, 0x1130U);
    if ((flags) != (0x3U)) { goto L_1ab5; }
    acc = param_cursor_cfg_get(limit_val, 0x6U, frame_bp - 0x1c, 0x1130U);
    acc = wfm_fpu_process_3(limit_val, rec_off, step_cnt);
    step_cnt = (uint16_t)(acc);
    acc = param_cursor_cfg_get(limit_val, 0x7U, frame_bp - 0x1e, 0x1130U);
    acc = wfm_fpu_process_3(limit_val, rec_off, attr_val);
    attr_val = (uint16_t)(acc);
    goto L_1ad3;
L_1ab5:;
    acc = (uint16_t)(mem_rd16(0x26BEU, 0x0040U));
    step_cnt = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x26BEU, 0x0042U));
    attr_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x26BEU, 0x0044U));
    limit_val = (uint16_t)(acc);
L_1ad3:;
    acc = cursor_t16_get_state_2(step_cnt, limit_val, frame_bp - 8, 0x1130U, frame_bp - 0x12, 0x1130U);
    cur_val = (uint16_t)(acc);
    acc = cursor_t16_get_state_2(attr_val, limit_val, frame_bp - 0x10, 0x1130U, frame_bp - 0x14, 0x1130U);
    tmp_val = (uint16_t)(acc);
    fp_acc = fp_scale;
    acc = rom_fpu_check_exception(2U, status, slot_idx);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(1U, tmp_val);
    acc = cursor_t16_fpu_calc_3(meas_id, chan_id, cur_val, 0U, 0U, 0U, 0U, 0U);
    return acc;
}

/* ============================================================================
 * B592:1B3B (phys 0xB745B..0xB7504, size=170B)
 * Task T16 dual-trace cursor monitor: get_state
 * ============================================================================ */
uint16_t cursor_t16_get_state_2(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off, uint16_t out_seg, uint16_t mode)
{
    uint16_t cur_val = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB592U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)slot_idx; (void)out_off; (void)fp_tmp;
    acc = (uint16_t)(meas_id);
    base_reg = (uint16_t)(0x1B57U);
    cnt_reg = (uint16_t)(0x3U);
L_1b4c:;
    base_reg = (uint16_t)((base_reg) + 1U);
    base_reg = (uint16_t)((base_reg) + 1U);
    cmp_lhs = (uint16_t)(acc); cmp_rhs = (uint16_t)(mem_rd16(0xB592U, (uint16_t)(base_reg)));
    if (--cnt_reg != 0U) { goto L_1b4c; }
    if ((cmp_lhs) != (cmp_rhs)) { goto L_1b85; }
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg - 0x7fff), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg - 0x7fff))) + ((uint8_t)(acc & 0xFFU))));
    dst_reg = (uint16_t)((dst_reg) - (mem_rd16(0x1130U, (uint16_t)(frame_bp + dst_reg + 0x1b))));
    data_reg = (uint16_t)((data_reg) - (mem_rd16(data_seg, (uint16_t)(0x468d))));
    acc = (uint16_t)(0x1AU);
L_1b6d:;
    acc = param_trace_desc_get(chan_id, acc, 0U, 0U);
    goto L_1bbd;
    acc = (uint16_t)(0x19U);
    goto L_1b6d;
L_1b85:;
    acc = param_trace_desc_get(chan_id, 0x18U, frame_bp - 4, 0x1130U);
    acc = param_trace_desc_get(chan_id, 0x17U, frame_bp - 0xc, 0x1130U);
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) * (double)(int16_t)(meas_id));
    fp_acc = (fp_acc + (double)(int16_t)(tmp_val));
    cur_val = (uint16_t)(int16_t)(fp_acc);
L_1bbd:;
    acc = param_trace_desc_get(chan_id, 0x1DU, out_seg, mode);
    fp_acc = (double)(int16_t)(cur_val);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg), ((double)(int16_t)(cur_val)));
    acc = (uint16_t)(meas_id);
    return acc;
}

/* ============================================================================
 * B760:0000 (phys 0xB7600..0xB7612, size=19B)
 * Cursor waveform tracking engine: get_state
 * ============================================================================ */
uint16_t cursor_track_get_state(uint16_t meas_id)
{
    uint16_t acc = 0U, dst_reg = 0U, data_seg = 0xB760U;
    (void)dst_reg; (void)data_seg;
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x26C3U;
    acc = (uint16_t)(meas_id);
    mem_wr16(0x26C3U, 0x0000U, (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * B760:0013 (phys 0xB7613..0xB7656, size=68B)
 * Cursor waveform tracking engine: process
 * ============================================================================ */
uint16_t cursor_track_process(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB760U;
    (void)meas_id; (void)chan_id;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = step125_eval(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)), frame_bp - 4, 0x1130U, frame_bp - 2, 0x1130U);
    acc = rom_sub_E29D_0000(7U, 0x295U, acc, 0U, status, slot_idx, 0xFFFFU, 0xF000U);
    return acc;
}

/* ============================================================================
 * B760:0057 (phys 0xB7657..0xB769A, size=68B)
 * Cursor waveform tracking engine: process
 * ============================================================================ */
uint16_t cursor_track_process_2(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB760U;
    (void)meas_id; (void)chan_id;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = step125_eval(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)), frame_bp - 4, 0x1130U, frame_bp - 2, 0x1130U);
    acc = rom_sub_E29D_0000(7U, 0x296U, acc, 0U, status, slot_idx, 0xFFFFU, 0xF000U);
    return acc;
}

/* ============================================================================
 * B760:009B (phys 0xB769B..0xB76DE, size=68B)
 * Cursor waveform tracking engine: process
 * ============================================================================ */
uint16_t cursor_track_process_3(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB760U;
    (void)meas_id; (void)chan_id;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = step125_eval(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)), frame_bp - 4, 0x1130U, frame_bp - 2, 0x1130U);
    acc = rom_sub_E29D_0000(7U, 0x297U, acc, 0U, status, slot_idx, 0xFFFFU, 0xF000U);
    return acc;
}

/* ============================================================================
 * B760:00DF (phys 0xB76DF..0xB77C0, size=226B)
 * Cursor waveform tracking engine: dispatch (jump-table dispatch)
 * ============================================================================ */
uint16_t cursor_track_dispatch(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB760U, ext_seg = 0xB760U;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    if ((uint16_t)(acc) <= (uint16_t)(0x4U)) { goto L_00f5; }
    goto L_01a0;
L_00f5:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0183;
    case 1U: goto L_0183;
    case 2U: goto L_0158;
    case 3U: goto L_0147;
    case 4U: goto L_0108;
    default: break;
    }
L_0108:;
    status = (uint16_t)(0x18BU);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    acc = (uint16_t)((acc) + 1U);
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(0x0U);
L_011c:;
    if ((int16_t)(slot_idx) > (int16_t)(0x6U)) { goto L_01a0; }
    dst_reg = (uint16_t)(slot_idx);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB760U, (uint16_t)(0x270))));
    data_seg = (uint16_t)(mem_rd16(0xB760U, (uint16_t)(0x272)));
    src_reg = (uint16_t)(slot_idx);
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)((src_reg) + (meas_id));
    ext_seg = (uint16_t)(chan_id);
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 4)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    slot_idx = (uint16_t)((slot_idx) + 1U);
    goto L_011c;
L_0147:;
    status = (uint16_t)(0x189U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    acc = (uint16_t)((acc) + 1U);
    cur_val = (uint16_t)(acc);
    goto L_01a0;
L_0158:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    cur_val = (uint16_t)(acc);
    if ((int16_t)(cur_val) >= (int16_t)(0x64U)) { goto L_016e; }
    status = (uint16_t)(0x182U);
    goto L_01a0;
L_016e:;
    if ((int16_t)(cur_val) >= (int16_t)(0xC8U)) { goto L_017c; }
    status = (uint16_t)(0x183U);
    goto L_01a0;
L_017c:;
    status = (uint16_t)(0x184U);
    goto L_01a0;
L_0183:;
    acc = (uint16_t)(meas_id);
    acc = (uint16_t)((acc) + (0x4U));
    acc = call_bank1_api(0x847EU, 0x0347U, acc, chan_id, 0x8U, 0U); /* panic_report_internal_error */
    acc = rom_int_disable(0U);
L_019e:;
    goto L_019e;
L_01a0:;
    acc = rom_sub_E29D_0000(7U, status, acc, acc, cur_val, 0U, 0xFFFFU, 0xF000U);
    return acc;
}

/* ============================================================================
 * B760:01C1 (phys 0xB77C1..0xB7804, size=68B)
 * Cursor waveform tracking engine: process
 * ============================================================================ */
uint16_t cursor_track_process_4(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB760U;
    (void)meas_id; (void)chan_id;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = step125_eval(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)), frame_bp - 4, 0x1130U, frame_bp - 2, 0x1130U);
    acc = rom_sub_E29D_0000(7U, 0x298U, acc, 0U, status, slot_idx, 0xFFFFU, 0xF000U);
    return acc;
}

/* ============================================================================
 * B760:0205 (phys 0xB7805..0xB786A, size=102B)
 * Cursor waveform tracking engine: ipc_send (80287 FPU)
 * ============================================================================ */
uint16_t cursor_track_ipc_send(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t cur_val = 0U;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB760U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)meas_id; (void)chan_id; (void)cur_val; (void)fp_val; (void)slot_idx; (void)status; (void)tmp_val; (void)fp_tmp;
    tmp_val = (uint16_t)(0xF000U);
    cur_val = (uint16_t)(0xF000U);
    slot_idx = (uint16_t)(0xBDU);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = rom_fpu_load_u32(2U, mem_rd16(data_seg, (uint16_t)(dst_reg + 4)), mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    fp_val = (fp_acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    status = (uint16_t)(acc);
    acc = rom_ipc_send(5U, mem_rd16(0x264BU, 0x0000U), frame_bp - 0x22, 0x1130U, 0x22U, 0x1U);
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x1897U, 0x048EU));
    return acc;
}

/* ============================================================================
 * B788:0000 (phys 0xB7880..0xB857E, size=3327B)
 * Executive command opcode 84 handler: Dual-trace cursor manager (dispatch)
 * ============================================================================ */
uint16_t exec_cmd_084_cursor_mgr_dispatch(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t attr_val = 0U;
    uint16_t cfg_word = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t dst_idx = 0U;
    uint16_t entry_id = 0U;
    uint16_t err_code = 0U;
    uint16_t flags = 0U;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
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
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, stack_sp = 0U, data_seg = 0xB788U, ext_seg = 0xB788U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)range_hi; (void)tmp_val; (void)fp_tmp; (void)data_reg;
    mode_val = (uint16_t)(0x0U);
    mem_wr16(0x26C4U, 0x01D2U, (uint16_t)(0x21U));
    src_reg = (uint16_t)(0x0010U);
    ext_seg = 0x264BU;
    dst_reg = (uint16_t)(0x01D4U);
    data_seg = 0x26C4U;
    acc = (uint16_t)(mem_rd16(0x264BU, 0x0010U));
    mem_wr16(0x26C4U, 0x01D4U, (uint16_t)(acc));
    mem_wr16(0x26C4U, 0x01E0U, (uint16_t)(0x7U));
    acc = param_tdr_units_get(0U, 0x6U, frame_bp - 2, 0x1130U);
    acc = param_tdr_units_get(0U, 0x7U, frame_bp - 4, 0x1130U);
    acc = param_tdr_units_get(0U, 0x5U, frame_bp - 6, 0x1130U);
    acc = param_tdr_units_get(0U, 0x4U, frame_bp - 0xa, 0x1130U);
    if ((status) != (0x1U)) { goto L_008f; }
    mem_wr16(0x26C4U, 0x01DAU, (uint16_t)(0x0U));
    goto L_0098;
L_008f:;
    mem_wr16(0x26C4U, 0x01DAU, (uint16_t)(0x1U));
L_0098:;
    if ((slot_idx) != (0x1U)) { goto L_00a9; }
    mem_wr16(0x26C4U, 0x01DCU, (uint16_t)(0x0U));
    goto L_00b2;
L_00a9:;
    mem_wr16(0x26C4U, 0x01DCU, (uint16_t)(0x1U));
L_00b2:;
    if ((limit_val) != (0x1U)) { goto L_00c3; }
    mem_wr16(0x26C4U, 0x01DEU, (uint16_t)(0x0U));
    goto L_00cc;
L_00c3:;
    mem_wr16(0x26C4U, 0x01DEU, (uint16_t)(0x1U));
L_00cc:;
    mem_wr16(0x26C4U, 0x01D8U, (uint16_t)(0x0U));
    mem_wr16(0x26C4U, 0x021CU, (uint16_t)(0x0U));
    if ((cur_val) == (0x0U)) { goto L_00e7; }
    goto L_023d;
L_00e7:;
    acc = param_cursor_pos_get(acc, 0U, frame_bp - 0xe, 0x1130U);
    acc = (uint16_t)(attr_val);
    if ((uint16_t)(acc) <= (uint16_t)(0x4U)) { goto L_0103; }
    goto L_0238;
L_0103:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_023d;
    case 1U: goto L_0116;
    case 2U: goto L_012b;
    case 3U: goto L_0116;
    case 4U: goto L_0116;
    default: break;
    }
L_0116:;
    mem_wr16(0x26C4U, 0x01D8U, (uint16_t)(0x1U));
    mem_wr16(0x26C4U, 0x021CU, (uint16_t)(0x1U));
    goto L_023d;
L_012b:;
    acc = param_cursor_pos_get(0U, 0x1U, frame_bp - 0x10, 0x1130U);
    acc = param_cursor_pos_get(0U, 0x2U, frame_bp - 0x20, 0x1130U);
    acc = step125_dispatch(entry_id, flags);
    entry_id = (uint16_t)(acc);
    if ((entry_id) != (0xC8U)) { goto L_016e; }
    goto L_0cf9;
L_016e:;
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB788U, (uint16_t)(0x114c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB788U, (uint16_t)(0x1148))));
    data_seg = (uint16_t)(mem_rd16(0xB788U, (uint16_t)(0x114a)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_018a; }
    acc = (uint16_t)(0x1U);
    goto L_018c;
L_018a:;
    acc = (uint16_t)((acc) - (acc));
L_018c:;
    if ((acc) != (0x0U)) { goto L_01ae; }
    acc = (uint16_t)(entry_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB788U, (uint16_t)(0x114c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB788U, (uint16_t)(0x1148))));
    data_seg = (uint16_t)(mem_rd16(0xB788U, (uint16_t)(0x114a)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x10U)) == (0U)) { goto L_01ae; }
    goto L_0116;
L_01ae:;
    acc = (uint16_t)(entry_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB788U, (uint16_t)(0x114c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB788U, (uint16_t)(0x1148))));
    data_seg = (uint16_t)(mem_rd16(0xB788U, (uint16_t)(0x114a)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_01cd; }
    acc = (uint16_t)(0x1U);
    goto L_01cf;
L_01cd:;
    acc = (uint16_t)((acc) - (acc));
L_01cf:;
    if ((acc) != (0x0U)) { goto L_023d; }
    acc = (uint16_t)(entry_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB788U, (uint16_t)(0x114c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB788U, (uint16_t)(0x1148))));
    data_seg = (uint16_t)(mem_rd16(0xB788U, (uint16_t)(0x114a)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x8U)) == (0U)) { goto L_023d; }
    acc = (uint16_t)(entry_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB788U, (uint16_t)(0x114c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB788U, (uint16_t)(0x1148))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_0208; }
    acc = (uint16_t)(0x1U);
    goto L_020a;
L_0208:;
    acc = (uint16_t)((acc) - (acc));
L_020a:;
    if ((acc) != (0x0U)) { goto L_022e; }
    acc = (uint16_t)(entry_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB788U, (uint16_t)(0x114c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB788U, (uint16_t)(0x1148))));
    data_seg = (uint16_t)(mem_rd16(0xB788U, (uint16_t)(0x114a)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x20U)) == (0U)) { goto L_022e; }
    acc = (uint16_t)(0x1U);
    goto L_0230;
L_022e:;
    acc = (uint16_t)((acc) - (acc));
L_0230:;
    if ((acc) != (0x0U)) { goto L_023d; }
    goto L_0116;
L_0238:;
    acc = rom_fatal_trap(0U);
L_023d:;
    range_hi = (uint16_t)(0x0U);
    err_code = (uint16_t)(0x0U);
    acc = (uint16_t)((acc) - (acc));
    mem_wr16(0x26C4U, 0x021AU, (uint16_t)(acc));
    mem_wr16(0x26C4U, 0x0218U, (uint16_t)(acc));
    mem_wr16(0x26C4U, 0x0216U, (uint16_t)(acc));
    acc = param_inst_master_get(0U, 0xBU, mem_rd16(0xB788U, (uint16_t)(0x115a)), mem_rd16(0xB788U, (uint16_t)(0x115c)));
    acc = (uint16_t)(mem_rd16(0x26C4U, 0x0212U));
    if ((acc) != (0xFFFFU)) { goto L_029b; }
    acc = (uint16_t)(0x22AU);
L_028f:;
    acc = rom_report_instrument_error(1U, acc);
    goto L_0cf9;
L_029b:;
    acc = param_cursor_cfg_get(mem_rd16(0x26C4U, 0x0212U), 0x11U, mem_rd16(0xB788U, (uint16_t)(0x115e)), mem_rd16(0xB788U, (uint16_t)(0x1160)));
    if ((mem_rd16(0x26C4U, 0x0222U)) == (0x0U)) { goto L_02df; }
    acc = param_cursor_cfg_get(mem_rd16(0x26C4U, 0x0212U), 0x10U, mem_rd16(0xB788U, (uint16_t)(0x1162)), mem_rd16(0xB788U, (uint16_t)(0x1164)));
L_02df:;
    acc = math_dep_find_stream(0x7U, mem_rd16(0xB788U, (uint16_t)(0x115a)), mem_rd16(0xB788U, (uint16_t)(0x115c)), frame_bp - 0x1c, 0x1130U);
    range_lo = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_0304; }
    goto L_0391;
L_0304:;
    acc = param_math_dep_get(range_lo, 0x1U, frame_bp - 0xc, 0x1130U);
    acc = (uint16_t)(step_cnt);
    if ((uint16_t)(acc) > (uint16_t)(0x2U)) { goto L_02df; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_033f;
    case 1U: goto L_0338;
    case 2U: goto L_032f;
    default: break;
    }
L_032f:;
    dst_reg = (uint16_t)(0x021AU);
    data_seg = 0x26C4U;
L_0334:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg))) + 1U));
    goto L_02df;
L_0338:;
    dst_reg = (uint16_t)(0x0218U);
    data_seg = 0x26C4U;
    goto L_0334;
L_033f:;
    acc = param_math_dep_get(range_lo, 0x2U, frame_bp - 0x16, 0x1130U);
    dst_reg = (uint16_t)(err_code);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB788U, (uint16_t)(0x1166))));
    data_seg = (uint16_t)(mem_rd16(0xB788U, (uint16_t)(0x1168)));
    acc = (uint16_t)(chan_idx);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = (uint16_t)(err_code);
    err_code = (uint16_t)((err_code) + 1U);
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (mem_rd16(0xB788U, (uint16_t)(0x116a))));
    acc = param_trace_base_get(chan_idx, 0x3U, acc, mem_rd16(0xB788U, (uint16_t)(0x116c)));
    dst_reg = (uint16_t)(0x0216U);
    data_seg = 0x26C4U;
    goto L_0334;
L_0391:;
    if ((mem_rd16(0x26C4U, 0x0216U)) == (0x0U)) { goto L_039e; }
    goto L_041f;
L_039e:;
    src_reg = (uint16_t)(0x021AU);
    ext_seg = 0x26C4U;
    acc = (uint16_t)(mem_rd16(0x26C4U, 0x0218U));
    acc = (uint16_t)((acc) + (mem_rd16(0x26C4U, 0x021AU)));
    if ((int16_t)(cmp_lhs) <= (int16_t)(cmp_rhs)) { goto L_041f; }
    if ((mem_rd16(0x26C4U, 0x01DAU)) == (0x0U)) { goto L_0410; }
    acc = param_trace_desc_get(mem_rd16(0x26C4U, 0x0212U), 0x4U, mem_rd16(0xB788U, (uint16_t)(0x116e)), mem_rd16(0xB788U, (uint16_t)(0x1170)));
    acc = param_trace_desc_get(mem_rd16(0x26C4U, 0x0212U), 0x6U, mem_rd16(0xB788U, (uint16_t)(0x1172)), mem_rd16(0xB788U, (uint16_t)(0x1174)));
    tmp_val = (uint16_t)(0x0U);
    acc = param_trace_desc_set(mem_rd16(0x26C4U, 0x0212U), 0xEU, frame_bp - 8, 0x1130U);
L_0410:;
    acc = (uint16_t)(0x1D0U);
    goto L_028f;
L_041f:;
    acc = (uint16_t)(mem_rd16(0x26C4U, 0x0216U));
    if ((acc) == (0x1U)) { goto L_042e; }
    goto L_04ce;
L_042e:;
    if ((int16_t)(mem_rd16(0x26C4U, 0x0218U)) <= (int16_t)(0x0U)) { goto L_0441; }
    mem_wr16(0x26C4U, 0x01DCU, (uint16_t)(0x0U));
L_0441:;
    acc = (uint16_t)(mem_rd16(0x26C4U, 0x0222U));
    if ((acc) != (0x1U)) { goto L_0456; }
    mem_wr16(0x26C4U, 0x01DEU, (uint16_t)(0x1U));
L_0456:;
    if ((mem_rd16(0x26C4U, 0x01DCU)) != (0x0U)) { goto L_0477; }
    if ((mem_rd16(0x26C4U, 0x01DAU)) != (0x0U)) { goto L_0477; }
    if ((mem_rd16(0x26C4U, 0x01D8U)) != (0x0U)) { goto L_0477; }
    goto L_05f0;
L_0477:;
    src_reg = (uint16_t)(0x01E2U);
    ext_seg = 0x26C4U;
    dst_reg = (uint16_t)(0x01D6U);
    data_seg = 0x26C4U;
    acc = (uint16_t)(mem_rd16(0x26C4U, 0x01E2U));
    mem_wr16(0x26C4U, 0x01D6U, (uint16_t)(acc));
    acc = rom_ipc_send(5U, 0xF00DU, mem_rd16(0xB788U, (uint16_t)(0x1124)), mem_rd16(0xB788U, (uint16_t)(0x1126)), 0x10U, 0U);
    acc = rom_sub_F5F3_0F3C(5U, mem_rd16(0x264BU, 0x0010U), mem_rd16(0xB788U, (uint16_t)(0x117a)), mem_rd16(0xB788U, (uint16_t)(0x117c)), 0x1AU, 0x1U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_04cb; }
    goto L_05f0;
L_04cb:;
    goto L_0cf9;
L_04ce:;
    acc = (uint16_t)(mem_rd16(0x26C4U, 0x0216U));
    if ((int16_t)(acc) > (int16_t)(0x1U)) { goto L_04dd; }
    goto L_05f0;
L_04dd:;
    if ((mem_rd16(0x26C4U, 0x01DCU)) == (0x0U)) { goto L_04eb; }
    mem_wr16(0x26C4U, 0x01DCU, (uint16_t)(0x0U));
L_04eb:;
    src_reg = (uint16_t)(0x021AU);
    ext_seg = 0x26C4U;
    acc = (uint16_t)(mem_rd16(0x26C4U, 0x0218U));
    acc = (uint16_t)((acc) + (mem_rd16(0x26C4U, 0x021AU)));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0542; }
    if ((mem_rd16(0x26C4U, 0x01DAU)) == (0x0U)) { goto L_0542; }
    acc = param_trace_desc_get(mem_rd16(0x26C4U, 0x0212U), 0x1U, frame_bp - 0x12, 0x1130U);
    if ((rec_off) == (0x1U)) { goto L_0542; }
    mem_wr16(0x26C4U, 0x01DAU, (uint16_t)(0x0U));
    acc = (uint16_t)(mem_rd16(0x26C4U, 0x0222U));
    if ((acc) != (0x1U)) { goto L_0542; }
    mem_wr16(0x26C4U, 0x01DEU, (uint16_t)(0x1U));
L_0542:;
    err_code = (uint16_t)(0x0U);
L_0547:;
    dst_reg = (uint16_t)(0x0216U);
    data_seg = 0x26C4U;
    acc = (uint16_t)(err_code);
    if ((int16_t)(acc) < (int16_t)(mem_rd16(0x26C4U, 0x0216U))) { goto L_0556; }
    goto L_05f0;
L_0556:;
    if ((mem_rd16(0x26C4U, 0x01DCU)) != (0x0U)) { goto L_0574; }
    if ((mem_rd16(0x26C4U, 0x01DAU)) != (0x0U)) { goto L_0574; }
    if ((mem_rd16(0x26C4U, 0x01D8U)) == (0x0U)) { goto L_05dc; }
L_0574:;
    src_reg = (uint16_t)(err_code);
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)((src_reg) + (mem_rd16(0xB788U, (uint16_t)(0x1166))));
    ext_seg = (uint16_t)(mem_rd16(0xB788U, (uint16_t)(0x1168)));
    dst_reg = (uint16_t)(0x01D6U);
    data_seg = 0x26C4U;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(0x26C4U, 0x01D6U, (uint16_t)(acc));
    acc = rom_ipc_send(5U, 0xF00DU, mem_rd16(0xB788U, (uint16_t)(0x1124)), mem_rd16(0xB788U, (uint16_t)(0x1126)), 0x10U, 0U);
    acc = (uint16_t)(err_code);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB788U, (uint16_t)(0x117e))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xB788U, (uint16_t)(0x117a))));
    acc = rom_sub_F5F3_0F3C(5U, mem_rd16(0x264BU, 0x0010U), acc, mem_rd16(0xB788U, (uint16_t)(0x117c)), 0x1AU, 0x1U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_05dc; }
    goto L_0cf9;
L_05dc:;
    if ((mem_rd16(0x26C4U, 0x01D8U)) == (0x0U)) { goto L_05ea; }
    mem_wr16(0x26C4U, 0x01D8U, (uint16_t)(0x0U));
L_05ea:;
    err_code = (uint16_t)((err_code) + 1U);
    goto L_0547;
L_05f0:;
    acc = param_trace_desc_get(mem_rd16(0x26C4U, 0x0212U), 0x4U, mem_rd16(0xB788U, (uint16_t)(0x116e)), mem_rd16(0xB788U, (uint16_t)(0x1170)));
    acc = param_trace_desc_get(mem_rd16(0x26C4U, 0x0212U), 0x6U, mem_rd16(0xB788U, (uint16_t)(0x1172)), mem_rd16(0xB788U, (uint16_t)(0x1174)));
    acc = param_trace_desc_get(mem_rd16(0x26C4U, 0x0212U), 0x16U, mem_rd16(0xB788U, (uint16_t)(0x1180)), mem_rd16(0xB788U, (uint16_t)(0x1182)));
    acc = param_trace_desc_get(mem_rd16(0x26C4U, 0x0212U), 0x17U, mem_rd16(0xB788U, (uint16_t)(0x1184)), mem_rd16(0xB788U, (uint16_t)(0x1186)));
    acc = param_cursor_pos_get(0U, 0x4U, mem_rd16(0xB788U, (uint16_t)(0x1188)), mem_rd16(0xB788U, (uint16_t)(0x118a)));
    acc = param_probe_cfg_get(mem_rd16(0x26C4U, 0x0222U), 0x1U, mem_rd16(0xB788U, (uint16_t)(0x118c)), mem_rd16(0xB788U, (uint16_t)(0x118e)));
    acc = param_inst_master_get(0U, 0xCU, mem_rd16(0xB788U, (uint16_t)(0x1190)), mem_rd16(0xB788U, (uint16_t)(0x1192)));
    if ((mem_rd16(0x26C4U, 0x0222U)) != (0x0U)) { goto L_06d5; }
    acc = param_probe_cfg_get(0U, 0x4U, mem_rd16(0xB788U, (uint16_t)(0x1194)), mem_rd16(0xB788U, (uint16_t)(0x1196)));
    goto L_06fa;
L_06d5:;
    acc = (uint16_t)(mem_rd16(0x26C4U, 0x0222U));
    if ((acc) != (0x1U)) { goto L_06fd; }
    acc = param_scale_engine_get(mem_rd16(0x26C4U, 0x0214U), 0U, mem_rd16(0xB788U, (uint16_t)(0x1194)), mem_rd16(0xB788U, (uint16_t)(0x1196)));
L_06fa:;
L_06fd:;
    err_code = (uint16_t)(0x0U);
L_0702:;
    dst_reg = (uint16_t)(0x0216U);
    data_seg = 0x26C4U;
    acc = (uint16_t)(err_code);
    if ((int16_t)(acc) >= (int16_t)(mem_rd16(0x26C4U, 0x0216U))) { goto L_076f; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (mem_rd16(0xB788U, (uint16_t)(0x1198))));
    dst_reg = (uint16_t)(err_code);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB788U, (uint16_t)(0x116a))));
    data_seg = (uint16_t)(mem_rd16(0xB788U, (uint16_t)(0x116c)));
    acc = param_vertical_cfg_get(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0x1U, acc, mem_rd16(0xB788U, (uint16_t)(0x119a)));
    acc = (uint16_t)(err_code);
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (mem_rd16(0xB788U, (uint16_t)(0x119c))));
    dst_reg = (uint16_t)(err_code);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB788U, (uint16_t)(0x116a))));
    data_seg = (uint16_t)(mem_rd16(0xB788U, (uint16_t)(0x116c)));
    acc = param_vertical_cfg_get(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0U, acc, mem_rd16(0xB788U, (uint16_t)(0x119e)));
    err_code = (uint16_t)((err_code) + 1U);
    goto L_0702;
L_076f:;
    if (((mem_rd16(0x26C4U, 0x009CU)) & (0x1U)) != (0U)) { goto L_078a; }
    acc = (uint16_t)(0x234U);
    goto L_028f;
L_078a:;
    mem_wr16(0x1FB5U, 0x0000U, (uint16_t)(0x1U));
    acc = param_wfm_attr_get(mem_rd16(0x26C4U, 0x0212U), 0x8U, frame_bp - 0x14, 0x1130U);
    if ((rec_seg) != (0x3U)) { goto L_07ce; }
    mode_val = (uint16_t)(0x1U);
    acc = param_wfm_attr_set(mem_rd16(0x26C4U, 0x0212U), 0x4U, frame_bp - 0x18, 0x1130U);
L_07ce:;
    if ((mem_rd16(0x26C4U, 0x021CU)) == (0x0U)) { goto L_0814; }
    mem_wr16(0x26C4U, 0x0228U, (uint16_t)(0x14U));
    mem_wr16(0x26C4U, 0x022AU, (uint16_t)(0x0U));
    acc = disp_cursor_fpu_scale_2(mem_rd16(0x26C4U, 0x009EU));
    dst_reg = (uint16_t)(0x0234U);
    data_seg = 0x26C4U;
    mem_fpu_wr64(0x26C4U, 0x0234U, (fp_acc));
    acc = exec_cmd_020_disp_region_apply_param(mem_rd16(0xB788U, (uint16_t)(0x11b0)), mem_rd16(0xB788U, (uint16_t)(0x11b2)));
L_0814:;
    if ((mem_rd16(0x26C4U, 0x01DCU)) != (0x0U)) { goto L_0821; }
    goto L_09f9;
L_0821:;
    if (((mem_rd16(0x26C4U, 0x009CU)) & (0x4U)) != (0U)) { goto L_0830; }
    goto L_09e4;
L_0830:;
    mem_wr16(0x26C4U, 0x0228U, (uint16_t)(0xFF9DU));
    acc = (uint16_t)(0x8U);
    acc = (uint16_t)(mem_rd16(0xB788U, (uint16_t)(0x117a)));
    acc = (uint16_t)((acc) + (0xAU));
    acc = (uint16_t)(stack_sp);
    acc = (uint16_t)((acc) + (0x8U));
    acc = rom_memcpy_ds(5U, acc, 0x1130U, acc, mem_rd16(0xB788U, (uint16_t)(0x117c)), acc);
    acc = rom_sub_F7CB_0000(0U);
    fp_acc = (fp_acc * mem_fpu_rd64_bits(mem_rd64(0xB788U, (uint16_t)(0x11b4))));
    fp_scale = (fp_acc);
    src_idx = (uint16_t)(0x0U);
L_0873:;
    dst_reg = (uint16_t)(src_idx);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB788U, (uint16_t)(0x11bc))));
    data_seg = (uint16_t)(mem_rd16(0xB788U, (uint16_t)(0x11be)));
    fp_acc = fp_scale;
    cmp_lhs = ((fp_scale) < (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg))))) ? 0U : (((fp_scale) > (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_089d; }
    if ((int16_t)(src_idx) >= (int16_t)(0x1DU)) { goto L_089d; }
    src_idx = (uint16_t)((src_idx) + 1U);
    goto L_0873;
L_089d:;
    dst_reg = (uint16_t)(src_idx);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB788U, (uint16_t)(0x11bc))));
    data_seg = (uint16_t)(mem_rd16(0xB788U, (uint16_t)(0x11be)));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    fp_scale = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg))));
    acc = (uint16_t)(0x8U);
    acc = (uint16_t)(mem_rd16(0xB788U, (uint16_t)(0x117a)));
    acc = (uint16_t)((acc) + (0x12U));
    acc = (uint16_t)(stack_sp);
    acc = (uint16_t)((acc) + (0x8U));
    acc = rom_memcpy_ds(5U, acc, 0x1130U, acc, mem_rd16(0xB788U, (uint16_t)(0x117c)), acc);
    acc = rom_sub_F7CB_0000(0U);
    fp_acc = (fp_acc * mem_fpu_rd64_bits(mem_rd64(0xB788U, (uint16_t)(0x11c0))));
    fp_val = (fp_acc);
    acc = (uint16_t)(mem_rd16(0x26C4U, 0x0028U));
    if ((uint16_t)(acc) > (uint16_t)(0x2U)) { goto L_091f; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_091f;
    case 1U: goto L_0905;
    case 2U: goto L_090d;
    default: break;
    }
L_0905:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB788U, (uint16_t)(0x11c8)));
    goto L_0913;
L_090d:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB788U, (uint16_t)(0x11d0)));
L_0913:;
    fp_acc = (fp_acc * fp_scale);
    fp_acc = (fp_acc + fp_val);
    fp_val = (fp_acc);
L_091f:;
    fp_acc = fp_scale;
    acc = rom_fpu_check_exception(0U);
    acc = cal_scale_fpu_calc_4(0U, 0U, 0U, 0U);
    fp_scale = (fp_scale);
    fp_acc = fp_scale;
    dst_reg = (uint16_t)(0x0234U);
    data_seg = 0x26C4U;
    mem_fpu_wr64(0x26C4U, 0x0234U, (fp_scale));
    if ((mem_rd16(0x26C4U, 0x0222U)) != (0x0U)) { goto L_095b; }
    acc = exec_cmd_001_trig_step_copy_buf(mem_rd16(0xB788U, (uint16_t)(0x11b0)), mem_rd16(0xB788U, (uint16_t)(0x11b2)));
    goto L_0976;
L_095b:;
    acc = (uint16_t)(mem_rd16(0x26C4U, 0x0222U));
    if ((acc) != (0x1U)) { goto L_0979; }
    acc = exec_cmd_012_trig_step_copy_buf(mem_rd16(0xB788U, (uint16_t)(0x11b0)), mem_rd16(0xB788U, (uint16_t)(0x11b2)));
L_0976:;
L_0979:;
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = cal_scale_fpu_calc_4(0U, 0U, 0U, 0U);
    fp_val = (fp_val);
    fp_acc = fp_val;
    dst_reg = (uint16_t)(0x0234U);
    data_seg = 0x26C4U;
    mem_fpu_wr64(0x26C4U, 0x0234U, (fp_val));
    if ((mem_rd16(0x26C4U, 0x0222U)) != (0x0U)) { goto L_09b8; }
    acc = exec_cmd_002_trig_lvl_copy_buf(mem_rd16(0xB788U, (uint16_t)(0x11b0)), mem_rd16(0xB788U, (uint16_t)(0x11b2)));
L_09b3:;
    goto L_09f9;
L_09b8:;
    acc = (uint16_t)(mem_rd16(0x26C4U, 0x0222U));
    if ((acc) != (0x1U)) { goto L_09f9; }
    acc = (uint16_t)(mem_rd16(0x26C4U, 0x0214U));
    acc = (uint16_t)((acc) + 1U);
    mem_wr16(0x26C4U, 0x0230U, (uint16_t)(acc));
    acc = exec_cmd_013_trig_lvl_copy_buf(mem_rd16(0xB788U, (uint16_t)(0x11b0)), mem_rd16(0xB788U, (uint16_t)(0x11b2)));
    goto L_09b3;
L_09e4:;
    acc = rom_report_instrument_error(5U, 0x236U, acc, 0U, acc, 0xFFFFU);
L_09f9:;
    if ((mem_rd16(0x26C4U, 0x01DAU)) != (0x0U)) { goto L_0a06; }
    goto L_0c91;
L_0a06:;
    mem_wr16(0x26C4U, 0x021EU, (uint16_t)(0x0U));
    err_code = (uint16_t)(0x0U);
L_0a14:;
    dst_reg = (uint16_t)(0x0216U);
    data_seg = 0x26C4U;
    acc = (uint16_t)(err_code);
    if ((int16_t)(acc) >= (int16_t)(mem_rd16(0x26C4U, 0x0216U))) { goto L_0a67; }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB788U, (uint16_t)(0x117e))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB788U, (uint16_t)(0x117a))));
    data_seg = (uint16_t)(mem_rd16(0xB788U, (uint16_t)(0x117c)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg + 2))) & (0x2U)) != (0U)) { goto L_0a62; }
    acc = rom_report_instrument_error(5U, 0x235U, acc, 0U, acc, 0xFFFFU);
    mem_wr16(0x26C4U, 0x021EU, (uint16_t)(0x1U));
    mem_wr16(0x264BU, 0x002CU, (uint16_t)(0x1U));
    goto L_0cd6;
L_0a62:;
    err_code = (uint16_t)((err_code) + 1U);
    goto L_0a14;
L_0a67:;
    if ((mem_rd16(0x26C4U, 0x021EU)) == (0x0U)) { goto L_0a74; }
    goto L_0c91;
L_0a74:;
    mem_wr16(0x26C4U, 0x0228U, (uint16_t)(0xFF9DU));
    err_code = (uint16_t)(0x0U);
L_0a82:;
    dst_reg = (uint16_t)(0x0216U);
    data_seg = 0x26C4U;
    acc = (uint16_t)(err_code);
    if ((int16_t)(acc) < (int16_t)(mem_rd16(0x26C4U, 0x0216U))) { goto L_0a91; }
    goto L_0c63;
L_0a91:;
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x26E9U;
    fp_acc = mem_fpu_rd32(0x26E9U, 0x0000U);
    acc = rom_fpu_check_exception(0U);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB788U, (uint16_t)(0x11e8)));
    acc = rom_fpu_check_exception(1U, 0x2U);
    acc = (uint16_t)(err_code);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB788U, (uint16_t)(0x117e))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB788U, (uint16_t)(0x117a))));
    data_seg = (uint16_t)(mem_rd16(0xB788U, (uint16_t)(0x117c)));
    acc = step125_fpu_scale_2(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)), 0U, 0U, 0U, 0U, 0U, 0U);
    cfg_word = (uint16_t)(int16_t)(mem_fpu_rd64_bits(mem_rd64(0xB788U, (uint16_t)(0x11e8))));
    fp_acc = (double)(int16_t)(cfg_word);
    fp_acc = ((double)(int16_t)(cfg_word) * mem_fpu_rd64_bits(mem_rd64(0xB788U, (uint16_t)(0x11f0))));
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F7CB_002F(0U);
    mask_bits = (uint16_t)(acc);
    src_idx = (uint16_t)(0x0U);
L_0aef:;
    dst_reg = (uint16_t)(src_idx);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB788U, (uint16_t)(0x11f8))));
    data_seg = (uint16_t)(mem_rd16(0xB788U, (uint16_t)(0x11fa)));
    acc = (uint16_t)(mask_bits);
    if ((int16_t)(acc) <= (int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)))) { goto L_0b10; }
    if ((int16_t)(src_idx) >= (int16_t)(0x6U)) { goto L_0b10; }
    src_idx = (uint16_t)((src_idx) + 1U);
    goto L_0aef;
L_0b10:;
    dst_reg = (uint16_t)(src_idx);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB788U, (uint16_t)(0x11f8))));
    data_seg = (uint16_t)(mem_rd16(0xB788U, (uint16_t)(0x11fa)));
    acc = (uint16_t)(mask_bits);
    if ((int16_t)(acc) >= (int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)))) { goto L_0b37; }
    dst_reg = (uint16_t)(src_idx);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB788U, (uint16_t)(0x11f8))));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    mask_bits = (uint16_t)(acc);
    goto L_0b52;
L_0b37:;
    dst_reg = (uint16_t)(src_idx);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB788U, (uint16_t)(0x11f8))));
    data_seg = (uint16_t)(mem_rd16(0xB788U, (uint16_t)(0x11fa)));
    acc = (uint16_t)(mask_bits);
    if ((int16_t)(acc) <= (int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)))) { goto L_0b52; }
    mask_bits = (uint16_t)(0xFAU);
L_0b52:;
    fp_acc = (double)(int16_t)(mask_bits);
    fp_acc = ((double)(int16_t)(mask_bits) / mem_fpu_rd64_bits(mem_rd64(0xB788U, (uint16_t)(0x11f0))));
    cfg_word = (uint16_t)(int16_t)(fp_acc);
    dst_reg = (uint16_t)(err_code);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB788U, (uint16_t)(0x116a))));
    data_seg = (uint16_t)(mem_rd16(0xB788U, (uint16_t)(0x116c)));
    acc = vertical_cfg_fpu_scale_2(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    dst_idx = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(cfg_word);
    fp_acc = ((double)(int16_t)(cfg_word) * (double)(int16_t)(dst_idx));
    dst_reg = (uint16_t)(0x0234U);
    data_seg = 0x26C4U;
    mem_fpu_wr64(0x26C4U, 0x0234U, (fp_acc));
    dst_reg = (uint16_t)(err_code);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB788U, (uint16_t)(0x116a))));
    data_seg = (uint16_t)(mem_rd16(0xB788U, (uint16_t)(0x116c)));
    acc = step125_eval(mem_rd16(data_seg, (uint16_t)(dst_reg)), mem_rd16(0xB788U, (uint16_t)(0x11fc)), mem_rd16(0xB788U, (uint16_t)(0x11fe)), mem_rd16(0xB788U, (uint16_t)(0x11d8)), mem_rd16(0xB788U, (uint16_t)(0x11da)));
    acc = exec_cmd_031_readout_pos_fpu_compare(mem_rd16(0xB788U, (uint16_t)(0x11b0)), mem_rd16(0xB788U, (uint16_t)(0x11b2)));
    dst_reg = (uint16_t)(0x0004U);
    data_seg = 0x26E9U;
    fp_acc = mem_fpu_rd32(0x26E9U, 0x0004U);
    acc = rom_fpu_check_exception(0U);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB788U, (uint16_t)(0x1204)));
    acc = rom_fpu_check_exception(1U, 0xE0C0U);
    acc = (uint16_t)(err_code);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB788U, (uint16_t)(0x117e))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB788U, (uint16_t)(0x117a))));
    data_seg = (uint16_t)(mem_rd16(0xB788U, (uint16_t)(0x117c)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    acc = (uint16_t)(0U - (acc));
    acc = step125_fpu_scale_2(acc, 0U, 0U, 0U, 0U, 0U, 0U);
    fp_offset = (mem_fpu_rd64_bits(mem_rd64(0xB788U, (uint16_t)(0x1204))));
    fp_acc = (double)(int16_t)(dst_idx);
    fp_acc = ((double)(int16_t)(dst_idx) * fp_offset);
    dst_reg = (uint16_t)(0x0234U);
    data_seg = 0x26C4U;
    mem_fpu_wr64(0x26C4U, 0x0234U, (fp_acc));
    dst_reg = (uint16_t)(err_code);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB788U, (uint16_t)(0x116a))));
    data_seg = (uint16_t)(mem_rd16(0xB788U, (uint16_t)(0x116c)));
    acc = step125_eval(mem_rd16(data_seg, (uint16_t)(dst_reg)), mem_rd16(0xB788U, (uint16_t)(0x11fc)), mem_rd16(0xB788U, (uint16_t)(0x11fe)), mem_rd16(0xB788U, (uint16_t)(0x11d8)), mem_rd16(0xB788U, (uint16_t)(0x11da)));
    acc = exec_cmd_033_readout_volt_copy_buf(mem_rd16(0xB788U, (uint16_t)(0x11b0)), mem_rd16(0xB788U, (uint16_t)(0x11b2)));
    err_code = (uint16_t)((err_code) + 1U);
    goto L_0a82;
L_0c63:;
    src_reg = (uint16_t)(0x021AU);
    ext_seg = 0x26C4U;
    acc = (uint16_t)(mem_rd16(0x26C4U, 0x0218U));
    acc = (uint16_t)((acc) + (mem_rd16(0x26C4U, 0x021AU)));
    if ((int16_t)(cmp_lhs) <= (int16_t)(cmp_rhs)) { goto L_0c91; }
    tmp_val = (uint16_t)(0x0U);
    acc = param_trace_desc_set(mem_rd16(0x26C4U, 0x0212U), 0xEU, frame_bp - 8, 0x1130U);
L_0c91:;
    mem_wr16(0x1FB5U, 0x0000U, (uint16_t)(0x0U));
    acc = trace_desc_coord_2(mem_rd16(0x26C4U, 0x01FAU));
    acc = trace_desc_coord_3(mem_rd16(0x26C4U, 0x0222U));
    mem_wr16(0x264BU, 0x002CU, (uint16_t)(0x1U));
    acc = rom_report_instrument_error(5U, 0x1D0U, acc, 0U, acc, 0xFFFFU);
L_0cd6:;
    if ((mode_val) != (0x1U)) { goto L_0cf9; }
    mode_val = (uint16_t)(0x0U);
    acc = param_wfm_attr_set(mem_rd16(0x26C4U, 0x0212U), 0x4U, frame_bp - 0x18, 0x1130U);
L_0cf9:;
    return acc;
}

/* ============================================================================
 * B788:0CFF (phys 0xB857F..0xB88A1, size=803B)
 * Executive command opcode 174 handler: Dual-trace cursor manager (fpu_calc)
 * ============================================================================ */
uint16_t exec_cmd_174_cursor_mgr_fpu_calc(void)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB788U, ext_seg = 0xB788U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_acc; (void)fp_tmp; (void)src_reg; (void)ext_seg;
    cur_val = (uint16_t)(0x0U);
    if ((mem_rd16(0x264BU, 0x002CU)) != (0x0U)) { goto L_0d19; }
    goto L_101c;
L_0d19:;
    mem_wr16(0x1FB5U, 0x0000U, (uint16_t)(0x1U));
    acc = param_wfm_attr_get(mem_rd16(0x26C4U, 0x0212U), 0x8U, frame_bp - 4, 0x1130U);
    if ((slot_idx) != (0x3U)) { goto L_0d5d; }
    cur_val = (uint16_t)(0x1U);
    acc = param_wfm_attr_set(mem_rd16(0x26C4U, 0x0212U), 0x4U, frame_bp - 6, 0x1130U);
L_0d5d:;
    mem_wr16(0x26C4U, 0x0228U, (uint16_t)(0x14U));
    mem_wr16(0x26C4U, 0x022AU, (uint16_t)(0x0U));
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x26C4U;
    fp_acc = mem_fpu_rd64(0x26C4U, 0x0000U);
    dst_reg = (uint16_t)(0x0234U);
    data_seg = 0x26C4U;
    mem_fpu_wr64(0x26C4U, 0x0234U, (mem_fpu_rd64(0x26C4U, 0x0000U)));
    acc = exec_cmd_020_disp_region_apply_param(mem_rd16(0xB788U, (uint16_t)(0x11b0)), mem_rd16(0xB788U, (uint16_t)(0x11b2)));
    mem_wr16(0x26C4U, 0x0228U, (uint16_t)(0xFF9DU));
    status = (uint16_t)(0x0U);
L_0d9f:;
    dst_reg = (uint16_t)(0x0216U);
    data_seg = 0x26C4U;
    acc = (uint16_t)(status);
    if ((int16_t)(acc) < (int16_t)(mem_rd16(0x26C4U, 0x0216U))) { goto L_0dae; }
    goto L_0e6a;
L_0dae:;
    dst_reg = (uint16_t)(status);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB788U, (uint16_t)(0x1198))));
    data_seg = (uint16_t)(mem_rd16(0xB788U, (uint16_t)(0x119a)));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(0x0234U);
    data_seg = 0x26C4U;
    mem_fpu_wr64(0x26C4U, 0x0234U, (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
    dst_reg = (uint16_t)(status);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB788U, (uint16_t)(0x116a))));
    data_seg = (uint16_t)(mem_rd16(0xB788U, (uint16_t)(0x116c)));
    acc = step125_eval(mem_rd16(data_seg, (uint16_t)(dst_reg)), mem_rd16(0xB788U, (uint16_t)(0x11fc)), mem_rd16(0xB788U, (uint16_t)(0x11fe)), mem_rd16(0xB788U, (uint16_t)(0x11d8)), mem_rd16(0xB788U, (uint16_t)(0x11da)));
    acc = exec_cmd_031_readout_pos_fpu_compare(mem_rd16(0xB788U, (uint16_t)(0x11b0)), mem_rd16(0xB788U, (uint16_t)(0x11b2)));
    dst_reg = (uint16_t)(status);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB788U, (uint16_t)(0x119c))));
    data_seg = (uint16_t)(mem_rd16(0xB788U, (uint16_t)(0x119e)));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(0x0234U);
    data_seg = 0x26C4U;
    mem_fpu_wr64(0x26C4U, 0x0234U, (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
    dst_reg = (uint16_t)(status);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB788U, (uint16_t)(0x116a))));
    data_seg = (uint16_t)(mem_rd16(0xB788U, (uint16_t)(0x116c)));
    acc = step125_eval(mem_rd16(data_seg, (uint16_t)(dst_reg)), mem_rd16(0xB788U, (uint16_t)(0x11fc)), mem_rd16(0xB788U, (uint16_t)(0x11fe)), mem_rd16(0xB788U, (uint16_t)(0x11d8)), mem_rd16(0xB788U, (uint16_t)(0x11da)));
    acc = exec_cmd_033_readout_volt_copy_buf(mem_rd16(0xB788U, (uint16_t)(0x11b0)), mem_rd16(0xB788U, (uint16_t)(0x11b2)));
    status = (uint16_t)((status) + 1U);
    goto L_0d9f;
L_0e6a:;
    dst_reg = (uint16_t)(0x002AU);
    data_seg = 0x26C4U;
    fp_acc = mem_fpu_rd64(0x26C4U, 0x002AU);
    acc = rom_fpu_check_exception(0U);
    acc = cal_scale_fpu_calc_4(0U, 0U, 0U, 0U);
    dst_reg = (uint16_t)(0x0234U);
    data_seg = 0x26C4U;
    mem_fpu_wr64(0x26C4U, 0x0234U, (mem_fpu_rd64(0x26C4U, 0x002AU)));
    if ((mem_rd16(0x26C4U, 0x0222U)) != (0x0U)) { goto L_0ea2; }
    acc = exec_cmd_001_trig_step_copy_buf(mem_rd16(0xB788U, (uint16_t)(0x11b0)), mem_rd16(0xB788U, (uint16_t)(0x11b2)));
    goto L_0ecc;
L_0ea2:;
    acc = (uint16_t)(mem_rd16(0x26C4U, 0x0222U));
    if ((acc) != (0x1U)) { goto L_0ecf; }
    acc = (uint16_t)(mem_rd16(0x26C4U, 0x0214U));
    acc = (uint16_t)((acc) + 1U);
    mem_wr16(0x26C4U, 0x0230U, (uint16_t)(acc));
    acc = exec_cmd_012_trig_step_copy_buf(mem_rd16(0xB788U, (uint16_t)(0x11b0)), mem_rd16(0xB788U, (uint16_t)(0x11b2)));
L_0ecc:;
L_0ecf:;
    src_reg = (uint16_t)(0x0028U);
    ext_seg = 0x26C4U;
    dst_reg = (uint16_t)(0x022CU);
    data_seg = 0x26C4U;
    acc = (uint16_t)(mem_rd16(0x26C4U, 0x0028U));
    mem_wr16(0x26C4U, 0x022CU, (uint16_t)(acc));
    acc = exec_cmd_200_trig_lvl_process(mem_rd16(0xB788U, (uint16_t)(0x11b0)), mem_rd16(0xB788U, (uint16_t)(0x11b2)));
    dst_reg = (uint16_t)(0x0032U);
    data_seg = 0x26C4U;
    fp_acc = mem_fpu_rd64(0x26C4U, 0x0032U);
    acc = rom_fpu_check_exception(0U);
    acc = cal_scale_fpu_calc_4(0U, 0U, 0U, 0U);
    dst_reg = (uint16_t)(0x0234U);
    data_seg = 0x26C4U;
    mem_fpu_wr64(0x26C4U, 0x0234U, (mem_fpu_rd64(0x26C4U, 0x0032U)));
    if ((mem_rd16(0x26C4U, 0x0222U)) != (0x0U)) { goto L_0f28; }
    acc = exec_cmd_002_trig_lvl_copy_buf(mem_rd16(0xB788U, (uint16_t)(0x11b0)), mem_rd16(0xB788U, (uint16_t)(0x11b2)));
    goto L_0f52;
L_0f28:;
    acc = (uint16_t)(mem_rd16(0x26C4U, 0x0222U));
    if ((acc) != (0x1U)) { goto L_0f55; }
    acc = (uint16_t)(mem_rd16(0x26C4U, 0x0214U));
    acc = (uint16_t)((acc) + 1U);
    mem_wr16(0x26C4U, 0x0230U, (uint16_t)(acc));
    acc = exec_cmd_013_trig_lvl_copy_buf(mem_rd16(0xB788U, (uint16_t)(0x11b0)), mem_rd16(0xB788U, (uint16_t)(0x11b2)));
L_0f52:;
L_0f55:;
    mem_wr16(0x1FB5U, 0x0000U, (uint16_t)(0x0U));
    acc = trace_desc_coord_2(mem_rd16(0x26C4U, 0x01FAU));
    acc = trace_desc_coord_3(mem_rd16(0x26C4U, 0x0222U));
    acc = param_trace_desc_set(mem_rd16(0x26C4U, 0x0212U), 0x4U, mem_rd16(0xB788U, (uint16_t)(0x116e)), mem_rd16(0xB788U, (uint16_t)(0x1170)));
    acc = param_trace_desc_set(mem_rd16(0x26C4U, 0x0212U), 0x6U, mem_rd16(0xB788U, (uint16_t)(0x1172)), mem_rd16(0xB788U, (uint16_t)(0x1174)));
    acc = param_trace_desc_set(mem_rd16(0x26C4U, 0x0212U), 0x16U, mem_rd16(0xB788U, (uint16_t)(0x1180)), mem_rd16(0xB788U, (uint16_t)(0x1182)));
    acc = param_trace_desc_set(mem_rd16(0x26C4U, 0x0212U), 0x17U, mem_rd16(0xB788U, (uint16_t)(0x1184)), mem_rd16(0xB788U, (uint16_t)(0x1186)));
    if ((cur_val) != (0x1U)) { goto L_1013; }
    cur_val = (uint16_t)(0x0U);
    acc = param_wfm_attr_set(mem_rd16(0x26C4U, 0x0212U), 0x4U, frame_bp - 6, 0x1130U);
L_1013:;
    mem_wr16(0x264BU, 0x002CU, (uint16_t)(0x0U));
L_101c:;
    return acc;
}

/* ============================================================================
 * B788:1022 (phys 0xB88A2..0xB88C3, size=34B)
 * Executive command opcode 289 handler: Dual-trace cursor manager (get_state)
 * ============================================================================ */
uint16_t exec_cmd_289_cursor_mgr_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U;
    acc = (uint16_t)(msg_off);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_tdr_units_set(0U, 0x5U, acc, msg_seg);
    return acc;
}

/* ============================================================================
 * B788:1044 (phys 0xB88C4..0xB88E5, size=34B)
 * Executive command opcode 121 handler: Dual-trace cursor manager (get_state)
 * ============================================================================ */
uint16_t exec_cmd_121_cursor_mgr_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U;
    acc = (uint16_t)(msg_off);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_tdr_units_set(0U, 0x6U, acc, msg_seg);
    return acc;
}

/* ============================================================================
 * B788:1066 (phys 0xB88E6..0xB8907, size=34B)
 * Executive command opcode 122 handler: Dual-trace cursor manager (get_state)
 * ============================================================================ */
uint16_t exec_cmd_122_cursor_mgr_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U;
    acc = (uint16_t)(msg_off);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_tdr_units_set(0U, 0x7U, acc, msg_seg);
    return acc;
}

/* ============================================================================
 * B788:1088 (phys 0xB8908..0xB8929, size=34B)
 * Executive command opcode 290 handler: Dual-trace cursor manager (get_state)
 * ============================================================================ */
uint16_t exec_cmd_290_cursor_mgr_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U;
    acc = (uint16_t)(msg_off);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_tdr_units_set(0U, 0x4U, acc, msg_seg);
    return acc;
}

/* ============================================================================
 * B788:10AA (phys 0xB892A..0xB89A3, size=122B)
 * Initialize dual-trace cursor manager state
 * ============================================================================ */
void cursor_mgr_init(void)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)slot_idx; (void)status; (void)acc;
    slot_idx = (uint16_t)(0x0U);
    status = (uint16_t)(0x0U);
    acc = param_tdr_units_set(0U, 0x5U, frame_bp - 2, 0x1130U);
    acc = param_tdr_units_set(0U, 0x7U, frame_bp - 2, 0x1130U);
    acc = param_tdr_units_set(0U, 0x6U, frame_bp - 2, 0x1130U);
    acc = param_tdr_units_set(0U, 0x4U, frame_bp - 4, 0x1130U);
    mem_wr16(0x26C4U, 0x0220U, (uint16_t)(0x0U));
    mem_wr16(0x264BU, 0x002CU, (uint16_t)(0x0U));
    return;
}

/* ============================================================================
 * B8AA:0000 (phys 0xB8AA0..0xB8B32, size=147B)
 * Executive command opcode 262 handler: Readout channel string formatter (ipc_send)
 * ============================================================================ */
uint16_t exec_cmd_262_readout_fmt_ipc_send(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)cur_val; (void)slot_idx;
    acc = param_inst_master_get(0U, 0x15U, frame_bp - 2, 0x1130U);
    if ((status) != (0x1U)) { goto L_0032; }
    acc = rom_sub_E29D_008A(3U, 0x3B6U, 0xB8AAU, 0xF000U);
    goto L_008a;
L_0032:;
    cur_val = (uint16_t)(0xF000U);
    slot_idx = (uint16_t)(0x6U);
    acc = rom_ipc_send(5U, mem_rd16(0x1897U, 0x0490U), frame_bp - 8, 0x1130U, 0x6U, 0U);
    slot_idx = (uint16_t)(0x4U);
    acc = rom_ipc_send(5U, mem_rd16(0x1897U, 0x0490U), frame_bp - 8, 0x1130U, 0x6U, 0U);
    acc = call_bank1_api(0xA4ABU, 0x02BFU, 0U, 0U, 0U, 0U); /* exec_suppress_reply */
    acc = readout_fmt_format_str(msg_off, msg_seg, 0U);
L_008a:;
    return acc;
}

/* ============================================================================
 * B8AA:0093 (phys 0xB8B33..0xB8B3B, size=9B)
 * Executive command opcode 263 handler: Readout channel string formatter (get_state)
 * ============================================================================ */
uint16_t exec_cmd_263_readout_fmt_get_state(void)
{
    uint16_t acc = 0U;
    return acc;
}

/* ============================================================================
 * B8AA:009C (phys 0xB8B3C..0xB8B7C, size=65B)
 * Readout channel string formatter: eval
 * ============================================================================ */
uint16_t readout_fmt_eval(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off, uint16_t out_seg)
{
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB8AAU;
    (void)chan_id; (void)slot_idx; (void)out_off; (void)out_seg;
    if ((int16_t)(meas_id) >= (int16_t)(0x8U)) { goto L_00b8; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    acc = (uint16_t)(meas_id);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_00d9;
L_00b8:;
    meas_id = (uint16_t)((meas_id) - (0x8U));
    acc = (uint16_t)(meas_id);
    { int16_t divisor = (int16_t)(mem_rd16(0xB8AAU, (uint16_t)(0x3a6))); if (divisor != 0) { int32_t numer = ((int32_t)(int16_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    acc = (uint16_t)((acc) + 1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = (uint16_t)(meas_id);
    { int16_t divisor = (int16_t)(mem_rd16(0xB8AAU, (uint16_t)(0x3a6))); if (divisor != 0) { int32_t numer = ((int32_t)(int16_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(data_reg));
L_00d9:;
    return acc;
}

/* ============================================================================
 * B8AA:00DD (phys 0xB8B7D..0xB8E41, size=709B)
 * Readout channel string formatter: format_str
 * ============================================================================ */
uint16_t readout_fmt_format_str(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx)
{
    uint16_t attr_val = 0U;
    uint16_t buf_len = 0U;
    uint16_t cfg_word = 0U;
    uint16_t chan_idx = 0U;
    uint16_t chk_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t delta_val = 0U;
    uint16_t dst_idx = 0U;
    uint16_t entry_id = 0U;
    uint16_t flags = 0U;
    uint16_t hdr_word = 0U;
    uint16_t limit_val = 0U;
    uint16_t mask_bits = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t row_idx = 0U;
    uint16_t src_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tag_val = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB8AAU, ext_seg = 0xB8AAU;
    (void)meas_id; (void)chan_id; (void)attr_val; (void)buf_len; (void)cfg_word; (void)chk_val; (void)delta_val; (void)dst_idx; (void)entry_id; (void)hdr_word; (void)mask_bits; (void)rec_off; (void)row_idx; (void)src_idx; (void)step_cnt; (void)tag_val; (void)src_reg; (void)ext_seg;
    delta_val = (uint16_t)(0x0U);
    chk_val = (uint16_t)(0x0U);
    buf_len = (uint16_t)(0x0U);
    hdr_word = (uint16_t)(0x0U);
    tag_val = (uint16_t)(0x0U);
    limit_val = (uint16_t)(0x0U);
    rec_seg = (uint16_t)(0x0U);
    step_cnt = (uint16_t)(0x0U);
    attr_val = (uint16_t)(0x0U);
L_0110:;
    acc = param_db_dispatch(0x8U, 0x1U, frame_bp - 0xc, 0x1130U, frame_bp - 0xa, 0x1130U);
    tmp_val = (uint16_t)(acc);
    if ((acc) == (0xFFFFU)) { goto L_01a2; }
    acc = param_math_dep_get(tmp_val, 0x2U, frame_bp - 0x14, 0x1130U);
    acc = param_trace_base_get(chan_idx, 0x3U, frame_bp - 0x16, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mode_val);
    if ((acc) != (mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)))) { goto L_0110; }
    acc = param_math_dep_get(tmp_val, 0x7U, frame_bp - 0xe, 0x1130U);
    dst_reg = (uint16_t)(limit_val);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (frame_bp));
    data_seg = (uint16_t)(0x1130U);
    acc = (uint16_t)(flags);
    mem_wr16(data_seg, (uint16_t)(dst_reg - 0x28), (uint16_t)(acc));
    limit_val = (uint16_t)((limit_val) + 1U);
    dst_reg = (uint16_t)(0x0158U);
    data_seg = 0x3C00U;
    acc = (uint16_t)(flags);
    if ((acc) == (mem_rd16(0x3C00U, 0x0158U))) { goto L_019a; }
    goto L_0110;
L_019a:;
    rec_seg = (uint16_t)(0x1U);
    goto L_0110;
L_01a2:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 8))) != (0x0U)) { goto L_01e2; }
    rec_off = (uint16_t)(0xCU);
    range_lo = (uint16_t)(0x0U);
L_01b5:;
    acc = (uint16_t)(range_lo);
    if ((int16_t)(acc) < (int16_t)(limit_val)) { goto L_01c0; }
    goto L_0397;
L_01c0:;
    dst_reg = (uint16_t)(range_lo);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (frame_bp));
    data_seg = (uint16_t)(0x1130U);
    acc = param_channel_cfg_set(mem_rd16(data_seg, (uint16_t)(dst_reg - 0x28)), 0xAU, frame_bp - 0x10, 0x1130U);
    range_lo = (uint16_t)((range_lo) + 1U);
    goto L_01b5;
L_01e2:;
    if ((limit_val) == (0x0U)) { goto L_01eb; }
    goto L_02c6;
L_01eb:;
    acc = dsp_zero_process();
    flags = (uint16_t)(acc);
    if ((acc) != (0xFFFFU)) { goto L_01fb; }
    goto L_02b2;
L_01fb:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = readout_fmt_eval(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)), frame_bp - 2, 0x1130U, frame_bp - 4, 0x1130U);
    if ((status) != (0x0U)) { goto L_021f; }
    entry_id = (uint16_t)(0x4DU);
    goto L_0228;
L_021f:;
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) + (0x40U));
    entry_id = (uint16_t)((uint8_t)(acc & 0xFFU));
L_0228:;
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((acc) + 1U);
    acc = rom_sprintf_fmt(5U, frame_bp - 0x2a, 0x1130U, 0x3CAU, 0xB8AAU, acc);
    acc = (uint16_t)(flags);
    acc = (uint16_t)((acc) + 1U);
    dst_idx = (uint16_t)(acc);
    acc = (uint16_t)(frame_bp - 0x2b);
    data_reg = (uint16_t)(0x1130U);
    src_idx = (uint16_t)(acc);
    mask_bits = (uint16_t)(data_reg);
    cfg_word = (uint16_t)(0x3U);
    acc = exec_cmd_010_meas_db_get_state(frame_bp - 0x4e, 0x1130U);
    range_lo = (uint16_t)(0x0U);
L_0268:;
    dst_reg = (uint16_t)(0x0034U);
    data_seg = 0x264BU;
    acc = (uint16_t)(range_lo);
    if ((int16_t)(acc) < (int16_t)(mem_rd16(0x264BU, 0x0034U))) { goto L_0277; }
    goto L_0397;
L_0277:;
    acc = (uint16_t)(range_lo);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB8AAU, (uint16_t)(0x3b4))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xB8AAU, (uint16_t)(0x3b0))));
    acc = rom_memcpy_ds(5U, frame_bp - 0x58, 0x1130U, acc, mem_rd16(0xB8AAU, (uint16_t)(0x3b2)), 0xAU);
    acc = rom_sub_E29D_008A(3U, frame_bp - 0x58, 0x1130U, 0xF000U);
    range_lo = (uint16_t)((range_lo) + 1U);
    goto L_0268;
L_02b2:;
    acc = rom_sub_E29D_008A(3U, 0x3C0U, 0xB8AAU, 0xF000U);
    goto L_0397;
L_02c6:;
    if ((rec_seg) == (0x0U)) { goto L_02da; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    if ((acc) == (0x107U)) { goto L_02da; }
    goto L_0368;
L_02da:;
    rec_off = (uint16_t)(0x4U);
    acc = (uint16_t)(range_hi);
    acc = (uint16_t)((acc) + 1U);
    dst_idx = (uint16_t)(acc);
    range_lo = (uint16_t)(0x0U);
L_02eb:;
    acc = (uint16_t)(limit_val);
    acc = (uint16_t)((acc) - 1U);
    if ((int16_t)(acc) < (int16_t)(range_lo)) { goto L_0346; }
    dst_reg = (uint16_t)(range_lo);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (frame_bp));
    data_seg = (uint16_t)(0x1130U);
    acc = param_channel_cfg_set(mem_rd16(data_seg, (uint16_t)(dst_reg - 0x28)), 0xAU, frame_bp - 0x10, 0x1130U);
    src_reg = (uint16_t)(0x0158U);
    ext_seg = 0x3C00U;
    dst_reg = (uint16_t)(range_lo);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (frame_bp));
    data_seg = (uint16_t)(0x1130U);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg - 0x28)));
    if ((acc) != (mem_rd16(0x3C00U, 0x0158U))) { goto L_0341; }
    acc = (uint16_t)(limit_val);
    acc = (uint16_t)((acc) - 1U);
    if ((int16_t)(acc) <= (int16_t)(range_lo)) { goto L_0341; }
    dst_reg = (uint16_t)(range_lo);
    dst_reg = (uint16_t)((dst_reg) + 1U);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (frame_bp));
    data_seg = (uint16_t)(0x1130U);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg - 0x28)));
    acc = (uint16_t)((acc) + 1U);
    dst_idx = (uint16_t)(acc);
L_0341:;
    range_lo = (uint16_t)((range_lo) + 1U);
    goto L_02eb;
L_0346:;
    acc = exec_cmd_056_meas_db_coord(frame_bp - 0x4e, 0x1130U);
    if ((slot_idx) != (0x1U)) { goto L_0397; }
    acc = exec_cmd_084_cursor_mgr_dispatch(frame_bp - 0x4e, 0x1130U);
    goto L_0397;
L_0368:;
    range_lo = (uint16_t)(0x0U);
L_036d:;
    acc = (uint16_t)(range_lo);
    if ((int16_t)(acc) >= (int16_t)(limit_val)) { goto L_0397; }
    dst_reg = (uint16_t)(range_lo);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (frame_bp));
    data_seg = (uint16_t)(0x1130U);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg - 0x28)));
    acc = (uint16_t)((acc) + 1U);
    row_idx = (uint16_t)(acc);
    acc = exec_cmd_066_ui_status_update_param(frame_bp - 0x4e, 0x1130U);
    range_lo = (uint16_t)((range_lo) + 1U);
    goto L_036d;
L_0397:;
    acc = rom_sub_FAD2_0085(0U);
    return acc;
}

/* ============================================================================
 * B8E8:0000 (phys 0xB8E80..0xB92CC, size=1101B)
 * Initialize numeric readout manager and visibility flags
 * ============================================================================ */
uint16_t readout_mgr_init_impl(uint16_t meas_id)
{
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t err_code = 0U;
    uint16_t flags = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB8E8U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)chan_idx; (void)cur_val; (void)err_code; (void)flags; (void)mode_val; (void)range_hi; (void)range_lo; (void)rec_off; (void)rec_seg; (void)step_cnt; (void)tmp_val;
    rec_seg = (uint16_t)(0x1U);
    chan_idx = (uint16_t)(0x1U);
    mode_val = (uint16_t)(0x0U);
    range_lo = (uint16_t)(0x0U);
    err_code = (uint16_t)(0xC6C0U);
    range_hi = (uint16_t)(0x2DU);
    step_cnt = (uint16_t)(0x1U);
    acc = exec_cmd_226_wfm_alu_ipc_send(frame_bp - 0x24, 0x1130U);
    step_cnt = (uint16_t)(0x1U);
    acc = exec_cmd_227_wfm_alu_ipc_send(frame_bp - 0x24, 0x1130U);
    status = (uint16_t)(0x0U);
L_004f:;
    if ((int16_t)(status) < (int16_t)(0x88U)) { goto L_0059; }
    goto L_0447;
L_0059:;
    if ((int16_t)(status) < (int16_t)(0x88U)) { goto L_0063; }
    goto L_0441;
L_0063:;
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB8E8U, (uint16_t)(0x466))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB8E8U, (uint16_t)(0x462))));
    data_seg = (uint16_t)(mem_rd16(0xB8E8U, (uint16_t)(0x464)));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg))) != (0x0U)) { goto L_007f; }
    goto L_0441;
L_007f:;
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB8E8U, (uint16_t)(0x466))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB8E8U, (uint16_t)(0x462))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) != (0U)) { goto L_0097; }
    goto L_019f;
L_0097:;
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB8E8U, (uint16_t)(0x466))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB8E8U, (uint16_t)(0x462))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_00d5; }
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB8E8U, (uint16_t)(0x466))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB8E8U, (uint16_t)(0x462))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x10U)) == (0U)) { goto L_00d5; }
    acc = param_vertical_cfg_set(status, 0x23U, frame_bp - 0x2c, 0x1130U);
L_00d5:;
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB8E8U, (uint16_t)(0x466))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB8E8U, (uint16_t)(0x462))));
    data_seg = (uint16_t)(mem_rd16(0xB8E8U, (uint16_t)(0x464)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_0139; }
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB8E8U, (uint16_t)(0x466))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB8E8U, (uint16_t)(0x462))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_011e; }
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB8E8U, (uint16_t)(0x466))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB8E8U, (uint16_t)(0x462))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x8U)) == (0U)) { goto L_011e; }
    acc = (uint16_t)(0x1U);
    goto L_0120;
L_011e:;
    acc = (uint16_t)((acc) - (acc));
L_0120:;
    if ((acc) != (0x0U)) { goto L_0139; }
    acc = param_vertical_cfg_set(status, 0xAU, frame_bp - 0x2a, 0x1130U);
L_0139:;
    rec_off = (uint16_t)(0x3U);
    acc = param_vertical_cfg_set(status, 0x6U, frame_bp - 0x28, 0x1130U);
    if ((meas_id) == (0x0U)) { goto L_019f; }
    if (((status) & (0x1U)) != (0U)) { goto L_019f; }
    acc = param_vertical_cfg_set(status, 0x5U, frame_bp - 0x34, 0x1130U);
    tmp_val = (uint16_t)(0xFFFAU);
    cur_val = (uint16_t)(0xFFFFU);
    acc = step125_eval(status, frame_bp - 0xc, 0x1130U, frame_bp - 0x18, 0x1130U);
    acc = exec_cmd_245_wfm_alu_ipc_send(frame_bp - 0x24, 0x1130U);
L_019f:;
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB8E8U, (uint16_t)(0x466))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB8E8U, (uint16_t)(0x462))));
    data_seg = (uint16_t)(mem_rd16(0xB8E8U, (uint16_t)(0x464)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0xC00U)) == (0U)) { goto L_01cd; }
    acc = param_vertical_cfg_set(status, 0x7U, frame_bp - 0x2a, 0x1130U);
L_01cd:;
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB8E8U, (uint16_t)(0x466))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB8E8U, (uint16_t)(0x462))));
    data_seg = (uint16_t)(mem_rd16(0xB8E8U, (uint16_t)(0x464)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)((acc) & (0xC00U));
    if ((acc) == (0x400U)) { goto L_0214; }
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB8E8U, (uint16_t)(0x466))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB8E8U, (uint16_t)(0x462))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0xC00U)) == (0U)) { goto L_0214; }
    acc = param_vertical_cfg_set(status, 0x8U, frame_bp - 0x2e, 0x1130U);
L_0214:;
    acc = (uint16_t)(status);
    { int16_t divisor = (int16_t)(mem_rd16(0xB8E8U, (uint16_t)(0x468))); if (divisor != 0) { int32_t numer = ((int32_t)(int16_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    data_reg = (uint16_t)((data_reg) | (data_reg));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0224; }
    goto L_02c3;
L_0224:;
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) & (0xFFFEU));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB8E8U, (uint16_t)(0x466))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB8E8U, (uint16_t)(0x462))));
    data_seg = (uint16_t)(mem_rd16(0xB8E8U, (uint16_t)(0x464)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x1000U)) == (0U)) { goto L_028d; }
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) & (0xFFFEU));
    acc = (uint16_t)((acc) + 1U);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB8E8U, (uint16_t)(0x466))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB8E8U, (uint16_t)(0x462))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x1000U)) == (0U)) { goto L_028d; }
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) & (0xFFFEU));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB8E8U, (uint16_t)(0x466))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB8E8U, (uint16_t)(0x462))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0xC00U)) == (0U)) { goto L_028d; }
L_0272:;
    rec_off = (uint16_t)(0x7FU);
    acc = param_vertical_cfg_set(status, 0x9U, frame_bp - 0x28, 0x1130U);
    goto L_02c3;
L_028d:;
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) & (0xFFFEU));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB8E8U, (uint16_t)(0x466))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB8E8U, (uint16_t)(0x462))));
    data_seg = (uint16_t)(mem_rd16(0xB8E8U, (uint16_t)(0x464)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x1000U)) == (0U)) { goto L_02c3; }
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) & (0xFFFEU));
    acc = (uint16_t)((acc) + 1U);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB8E8U, (uint16_t)(0x466))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB8E8U, (uint16_t)(0x462))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x1000U)) == (0U)) { goto L_0272; }
L_02c3:;
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB8E8U, (uint16_t)(0x466))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB8E8U, (uint16_t)(0x462))));
    data_seg = (uint16_t)(mem_rd16(0xB8E8U, (uint16_t)(0x464)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x2000U)) == (0U)) { goto L_02f1; }
    acc = param_vertical_cfg_set(status, 0xBU, frame_bp - 0x30, 0x1130U);
L_02f1:;
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB8E8U, (uint16_t)(0x466))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB8E8U, (uint16_t)(0x462))));
    data_seg = (uint16_t)(mem_rd16(0xB8E8U, (uint16_t)(0x464)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_0310; }
    acc = (uint16_t)(0x1U);
    goto L_0312;
L_0310:;
    acc = (uint16_t)((acc) - (acc));
L_0312:;
    if ((acc) != (0x0U)) { goto L_0372; }
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB8E8U, (uint16_t)(0x466))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB8E8U, (uint16_t)(0x462))));
    data_seg = (uint16_t)(mem_rd16(0xB8E8U, (uint16_t)(0x464)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x2U)) == (0U)) { goto L_0372; }
    flags = (uint16_t)(0x0U);
    acc = param_vertical_cfg_set(status, 0xEU, frame_bp - 0x26, 0x1130U);
    acc = param_vertical_cfg_set(status, 0xDU, frame_bp - 0x30, 0x1130U);
    acc = param_vertical_cfg_set(status, 0xCU, frame_bp - 0x2a, 0x1130U);
L_0372:;
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB8E8U, (uint16_t)(0x466))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB8E8U, (uint16_t)(0x462))));
    data_seg = (uint16_t)(mem_rd16(0xB8E8U, (uint16_t)(0x464)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_0391; }
    acc = (uint16_t)(0x1U);
    goto L_0393;
L_0391:;
    acc = (uint16_t)((acc) - (acc));
L_0393:;
    if ((acc) != (0x0U)) { goto L_03e4; }
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB8E8U, (uint16_t)(0x466))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB8E8U, (uint16_t)(0x462))));
    data_seg = (uint16_t)(mem_rd16(0xB8E8U, (uint16_t)(0x464)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x4U)) == (0U)) { goto L_03e4; }
    flags = (uint16_t)(0x0U);
    acc = param_vertical_cfg_set(status, 0x10U, frame_bp - 0x26, 0x1130U);
    flags = (uint16_t)(0x0U);
    acc = param_vertical_cfg_set(status, 0x11U, frame_bp - 0x26, 0x1130U);
L_03e4:;
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB8E8U, (uint16_t)(0x466))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB8E8U, (uint16_t)(0x462))));
    data_seg = (uint16_t)(mem_rd16(0xB8E8U, (uint16_t)(0x464)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_0403; }
    acc = (uint16_t)(0x1U);
    goto L_0405;
L_0403:;
    acc = (uint16_t)((acc) - (acc));
L_0405:;
    if ((acc) != (0x0U)) { goto L_0441; }
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB8E8U, (uint16_t)(0x466))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB8E8U, (uint16_t)(0x462))));
    data_seg = (uint16_t)(mem_rd16(0xB8E8U, (uint16_t)(0x464)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)((acc) & (0x1002U));
    if ((acc) != (0x1002U)) { goto L_0441; }
    rec_off = (uint16_t)(0x7FU);
    acc = param_vertical_cfg_set(status, 0xFU, frame_bp - 0x28, 0x1130U);
L_0441:;
    status = (uint16_t)((status) + 1U);
    goto L_004f;
L_0447:;
    return acc;
}

/* ============================================================================
 * B8E8:044D (phys 0xB92CD..0xB92E0, size=20B)
 * Numeric readout manager: get_state
 * ============================================================================ */
uint16_t readout_mgr_get_state(void)
{
    uint16_t acc = 0U;
    acc = readout_mgr_init_impl(0U);
    return acc;
}

/* ============================================================================
 * B92F:0000 (phys 0xB92F0..0xB9359, size=106B)
 * Readout screen positioning: copy_buf (80287 FPU)
 * ============================================================================ */
uint16_t readout_pos_copy_buf(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off, uint16_t out_seg, uint16_t mode, uint16_t limit_val, uint16_t flags)
{
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t acc = 0U, frame_bp = 0U, stack_sp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)chan_id; (void)slot_idx; (void)out_off; (void)mode; (void)limit_val; (void)flags; (void)fp_tmp;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB92FU, (uint16_t)(0x4a2)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xB92FU, (uint16_t)(0x4a2))) / (double)(int16_t)(out_seg));
    fp_acc = (fp_acc * (double)(int16_t)(meas_id));
    fp_val = (fp_acc);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F7CB_0009(2U, frame_bp - 8, 0x1130U);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB92FU, (uint16_t)(0x4aa)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xB92FU, (uint16_t)(0x4aa))) * (double)(int16_t)(out_seg));
    fp_scale = (fp_acc);
    acc = (uint16_t)(0x8U);
    acc = (uint16_t)(stack_sp);
    acc = (uint16_t)((acc) + (0x8U));
    acc = rom_memcpy_ds(5U, acc, 0x1130U, frame_bp - 8, 0x1130U, acc);
    acc = rom_sub_F7CB_0000(0U);
    fp_acc = (fp_val * fp_scale);
    return acc;
}

/* ============================================================================
 * B92F:006A (phys 0xB935A..0xB9488, size=303B)
 * Executive command opcode 31 handler: Readout screen positioning (fpu_compare)
 * ============================================================================ */
uint16_t exec_cmd_031_readout_pos_fpu_compare(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB92FU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)fp_tmp; (void)data_reg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    status = (uint16_t)(int16_t)(mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    step_cnt = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    tmp_val = (uint16_t)(acc);
    acc = step125_dispatch(acc, step_cnt);
    limit_val = (uint16_t)(acc);
    if ((limit_val) != (0xC8U)) { goto L_00a2; }
    goto L_0193;
L_00a2:;
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB92FU, (uint16_t)(0x4b6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB92FU, (uint16_t)(0x4b2))));
    data_seg = (uint16_t)(mem_rd16(0xB92FU, (uint16_t)(0x4b4)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_00be; }
    acc = (uint16_t)(0x1U);
    goto L_00c0;
L_00be:;
    acc = (uint16_t)((acc) - (acc));
L_00c0:;
    if ((acc) != (0x0U)) { goto L_00de; }
    acc = rom_report_instrument_error(5U, 0x110U, acc, 0U, tmp_val, step_cnt);
    goto L_0193;
L_00de:;
    acc = vertical_cfg_fpu_scale_2(limit_val);
    attr_val = (uint16_t)(int16_t)(fp_acc);
    acc = param_vertical_cfg_get(limit_val, 0x12U, frame_bp - 8, 0x1130U);
    fp_acc = (double)(int16_t)(status);
    cmp_lhs = (((double)(int16_t)(status)) < ((double)(int16_t)(slot_idx))) ? 0U : ((((double)(int16_t)(status)) > ((double)(int16_t)(slot_idx))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_0116; }
    fp_acc = (double)(int16_t)(slot_idx);
    goto L_013d;
L_0116:;
    acc = param_vertical_cfg_get(limit_val, 0x13U, frame_bp - 0xc, 0x1130U);
    fp_acc = (double)(int16_t)(status);
    cmp_lhs = (((double)(int16_t)(status)) < ((double)(int16_t)(cur_val))) ? 0U : ((((double)(int16_t)(status)) > ((double)(int16_t)(cur_val))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_0161; }
    fp_acc = (double)(int16_t)(cur_val);
L_013d:;
    status = (uint16_t)(int16_t)(fp_acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    if ((acc) == (0xFF9DU)) { goto L_0161; }
    acc = rom_report_instrument_error(5U, 0x13B7U, acc, 0U, acc, 0xFFFFU);
L_0161:;
    fp_acc = (double)(int16_t)(attr_val);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(status);
    acc = rom_fpu_check_exception(0U);
    acc = readout_pos_copy_buf(0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U);
    status = (uint16_t)(int16_t)((double)(int16_t)(status));
    acc = param_vertical_cfg_set(limit_val, 0x1U, frame_bp - 4, 0x1130U);
L_0193:;
    return acc;
}

/* ============================================================================
 * B92F:0199 (phys 0xB9489..0xB965A, size=466B)
 * Executive command opcode 30 handler: Readout screen positioning (fpu_scale)
 * ============================================================================ */
uint16_t exec_cmd_030_readout_pos_fpu_scale(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t attr_val = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t entry_id = 0U;
    uint16_t flags = 0U;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t step_cnt = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB92FU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)cur_val; (void)fp_val; (void)fp_tmp;
    acc = param_inst_master_get(0U, 0xBU, frame_bp - 0x2e, 0x1130U);
    if ((flags) != (0xFFFFU)) { goto L_01d3; }
    acc = rom_report_instrument_error(5U, 0xFAU, acc, 0U, acc, 0xFFFFU);
    goto L_0365;
L_01d3:;
    acc = param_trace_desc_get(flags, 0x1EU, frame_bp - 0x30, 0x1130U);
    if ((int16_t)(rec_off) > (int16_t)(0xFFFFU)) { goto L_01f0; }
    goto L_0365;
L_01f0:;
    acc = param_math_dep_get(rec_off, 0x2U, frame_bp - 0x32, 0x1130U);
    acc = param_trace_base_get(rec_seg, 0x3U, frame_bp - 0x3a, 0x1130U);
    acc = scale_b_eval(0U, frame_bp - 0x3e, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3e) + 2U));
    acc = param_scale_c_get(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0x1U, frame_bp - 0x24, 0x1130U);
    acc = param_vertical_cfg_get(range_hi, 0x1U, frame_bp - 0x28, 0x1130U);
    acc = vertical_cfg_fpu_scale_2(range_hi);
    entry_id = (uint16_t)(int16_t)(fp_acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    acc = (uint16_t)(0U - (acc));
    mode_val = (uint16_t)(acc);
    acc = (uint16_t)(limit_val);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_027e; }
    if ((acc) != (0x2U)) { goto L_027b; }
    goto L_0318;
L_027b:;
    goto L_0336;
L_027e:;
    fp_acc = (double)(int16_t)(step_cnt);
    fp_acc = ((double)(int16_t)(step_cnt) * mem_fpu_rd64_bits(mem_rd64(0xB92FU, (uint16_t)(0x4a2))));
    fp_acc = (fp_acc / (double)(int16_t)(entry_id));
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F7CB_002F(0U);
    range_lo = (uint16_t)(acc);
    chan_idx = (uint16_t)(0x0U);
L_02a1:;
    if ((int16_t)(chan_idx) >= (int16_t)(0x6U)) { goto L_02bb; }
    dst_reg = (uint16_t)(chan_idx);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(mem_rd16(0xB92FU, (uint16_t)(dst_reg + 0x4b8)));
    if ((int16_t)(acc) >= (int16_t)(range_lo)) { goto L_02bb; }
    chan_idx = (uint16_t)((chan_idx) + 1U);
    goto L_02a1;
L_02bb:;
    dst_reg = (uint16_t)(chan_idx);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(range_lo);
    if ((int16_t)(acc) >= (int16_t)(mem_rd16(0xB92FU, (uint16_t)(dst_reg + 0x4b8)))) { goto L_02d3; }
    acc = (uint16_t)(mode_val);
    acc = (uint16_t)((acc) + (chan_idx));
    acc = (uint16_t)((acc) - 1U);
    goto L_02e8;
L_02d3:;
    dst_reg = (uint16_t)(chan_idx);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(range_lo);
    if ((int16_t)(acc) < (int16_t)(mem_rd16(0xB92FU, (uint16_t)(dst_reg + 0x4b8)))) { goto L_02eb; }
    acc = (uint16_t)(mode_val);
    acc = (uint16_t)((acc) + (chan_idx));
L_02e8:;
    chan_idx = (uint16_t)(acc);
L_02eb:;
    if ((int16_t)(chan_idx) <= (int16_t)(0x6U)) { goto L_02f6; }
    chan_idx = (uint16_t)(0x6U);
L_02f6:;
    if ((int16_t)(chan_idx) >= (int16_t)(0x0U)) { goto L_0301; }
    chan_idx = (uint16_t)(0x0U);
L_0301:;
    dst_reg = (uint16_t)(chan_idx);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    fp_acc = (double)(int16_t)(mem_rd16(0xB92FU, (uint16_t)(dst_reg + 0x4b8)));
    fp_acc = ((double)(int16_t)(mem_rd16(0xB92FU, (uint16_t)(dst_reg + 0x4b8))) * (double)(int16_t)(entry_id));
    fp_acc = (fp_acc / mem_fpu_rd64_bits(mem_rd64(0xB92FU, (uint16_t)(0x4a2))));
    goto L_0332;
L_0318:;
    fp_acc = (double)(int16_t)(mode_val);
    fp_acc = ((double)(int16_t)(mode_val) * mem_fpu_rd64_bits(mem_rd64(0xB92FU, (uint16_t)(0x4aa))));
    fp_acc = (fp_acc * (double)(int16_t)(entry_id));
    fp_scale = (fp_acc);
    fp_acc = (double)(int16_t)(step_cnt);
    fp_acc = ((double)(int16_t)(step_cnt) + fp_scale);
L_0332:;
    attr_val = (uint16_t)(int16_t)(fp_acc);
L_0336:;
    acc = step125_eval(range_hi, frame_bp - 0xa, 0x1130U, frame_bp - 0x16, 0x1130U);
    cur_val = (uint16_t)(0xFF9DU);
    fp_acc = (double)(int16_t)(attr_val);
    fp_val = ((double)(int16_t)(attr_val));
    acc = exec_cmd_031_readout_pos_fpu_compare(frame_bp - 0x22, 0x1130U);
L_0365:;
    return acc;
}

/* ============================================================================
 * B92F:036B (phys 0xB965B..0xB96C5, size=107B)
 * Readout screen positioning: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t readout_pos_dispatch(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx)
{
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB92FU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_acc; (void)fp_tmp;
    acc = (uint16_t)(slot_idx);
    if ((uint16_t)(acc) > (uint16_t)(0x2U)) { goto L_03cf; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0387;
    case 1U: goto L_038f;
    case 2U: goto L_0399;
    default: break;
    }
L_0387:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    goto L_03cf;
L_038f:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    acc = (uint16_t)((acc) - (acc));
    goto L_03d2;
L_0399:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB92FU, (uint16_t)(0x4aa)));
    acc = rom_fpu_check_exception(0U);
    acc = rom_sprintf_endptr(4U, meas_id, chan_id, 0x4C6U, 0xB92FU);
    meas_id = (uint16_t)(acc);
    chan_id = (uint16_t)(data_reg);
    acc = param_acq_ctrl_get(0x2U, 0x3U, acc, data_reg);
L_03cf:;
    acc = (uint16_t)(0x1U);
L_03d2:;
    return acc;
}

/* ============================================================================
 * B92F:03D6 (phys 0xB96C6..0xB9791, size=204B)
 * Readout screen positioning: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t readout_pos_dispatch_2(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx)
{
    uint16_t cur_val = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB92FU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_acc; (void)fp_tmp;
    acc = param_inst_master_get(0U, 0x29U, frame_bp - 6, 0x1130U);
    if ((cur_val) != (0x2U)) { goto L_040c; }
    acc = readout_pos_dispatch(meas_id, chan_id, slot_idx);
    goto L_049c;
L_040c:;
    acc = (uint16_t)(slot_idx);
    if ((uint16_t)(acc) <= (uint16_t)(0x2U)) { goto L_0417; }
    goto L_0499;
L_0417:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0426;
    case 1U: goto L_042e;
    case 2U: goto L_0438;
    default: break;
    }
L_0426:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    goto L_0499;
L_042e:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    acc = (uint16_t)((acc) - (acc));
    goto L_049c;
L_0438:;
    acc = param_inst_master_get(0U, 0xBU, frame_bp - 8, 0x1130U);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB92FU, (uint16_t)(0x4aa)));
    acc = rom_fpu_check_exception(1U, tmp_val);
    acc = cal_scale_fpu_scale(0U, 0U, 0U, 0U, 0U);
    status = (uint16_t)(int16_t)(mem_fpu_rd64_bits(mem_rd64(0xB92FU, (uint16_t)(0x4aa))));
    fp_acc = (double)(int16_t)(status);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sprintf_endptr(4U, meas_id, chan_id, 0x4CAU, 0xB92FU);
    meas_id = (uint16_t)(acc);
    chan_id = (uint16_t)(data_reg);
    acc = param_acq_ctrl_get(cur_val, 0x3U, acc, data_reg);
L_0499:;
    acc = (uint16_t)(0x1U);
L_049c:;
    return acc;
}

/* ============================================================================
 * B97C:0000 (phys 0xB97C0..0xB9966, size=423B)
 * Executive command opcode 33 handler: Readout voltage/engineering formatter (copy_buf)
 * ============================================================================ */
uint16_t exec_cmd_033_readout_volt_copy_buf(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, stack_sp = 0U, data_seg = 0xB97CU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)fp_tmp; (void)data_reg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    status = (uint16_t)(int16_t)(mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    attr_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    limit_val = (uint16_t)(acc);
    acc = step125_dispatch(acc, attr_val);
    step_cnt = (uint16_t)(acc);
    if ((step_cnt) != (0xC8U)) { goto L_0038; }
    goto L_01a1;
L_0038:;
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB97CU, (uint16_t)(0x57a))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB97CU, (uint16_t)(0x576))));
    data_seg = (uint16_t)(mem_rd16(0xB97CU, (uint16_t)(0x578)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_0054; }
    acc = (uint16_t)(0x1U);
    goto L_0056;
L_0054:;
    acc = (uint16_t)((acc) - (acc));
L_0056:;
    if ((acc) != (0x0U)) { goto L_0089; }
    acc = rom_report_instrument_error(5U, 0x107U, acc, 0U, acc, 0xFFFFU);
    acc = rom_report_instrument_error(5U, 0x110U, acc, 0U, limit_val, attr_val);
    goto L_01a1;
L_0089:;
    acc = vertical_cfg_fpu_scale_2(step_cnt);
    tmp_val = (uint16_t)(int16_t)(fp_acc);
    acc = param_vertical_cfg_get(step_cnt, 0x14U, frame_bp - 0xc, 0x1130U);
    fp_acc = (double)(int16_t)(status);
    cmp_lhs = (((double)(int16_t)(status)) < ((double)(int16_t)(cur_val))) ? 0U : ((((double)(int16_t)(status)) > ((double)(int16_t)(cur_val))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_00e3; }
    fp_acc = (double)(int16_t)(cur_val);
    status = (uint16_t)(int16_t)((double)(int16_t)(cur_val));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    if ((acc) == (0xFF9DU)) { goto L_00e3; }
    acc = rom_report_instrument_error(5U, 0x1391U, acc, 0U, acc, 0xFFFFU);
L_00e3:;
    acc = param_vertical_cfg_get(step_cnt, 0x15U, frame_bp - 8, 0x1130U);
    fp_acc = (double)(int16_t)(status);
    cmp_lhs = (((double)(int16_t)(status)) < ((double)(int16_t)(slot_idx))) ? 0U : ((((double)(int16_t)(status)) > ((double)(int16_t)(slot_idx))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_012e; }
    fp_acc = (double)(int16_t)(slot_idx);
    status = (uint16_t)(int16_t)((double)(int16_t)(slot_idx));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    if ((acc) == (0xFF9DU)) { goto L_012e; }
    acc = rom_report_instrument_error(5U, 0x1391U, acc, 0U, acc, 0xFFFFU);
L_012e:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB97CU, (uint16_t)(0x57c)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xB97CU, (uint16_t)(0x57c))) / (double)(int16_t)(tmp_val));
    fp_acc = (fp_acc * (double)(int16_t)(status));
    fp_val = (fp_acc);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F7CB_0009(2U, frame_bp - 0x26, 0x1130U);
    fp_acc = (double)(int16_t)(tmp_val);
    fp_acc = ((double)(int16_t)(tmp_val) * mem_fpu_rd64_bits(mem_rd64(0xB97CU, (uint16_t)(0x584))));
    fp_scale = (fp_acc);
    acc = (uint16_t)(0x8U);
    acc = (uint16_t)(stack_sp);
    acc = (uint16_t)((acc) + (0x8U));
    acc = rom_memcpy_ds(5U, acc, 0x1130U, frame_bp - 0x26, 0x1130U, acc);
    acc = rom_sub_F7CB_0000(0U);
    fp_acc = (fp_val * fp_scale);
    status = (uint16_t)(int16_t)(fp_acc);
    acc = param_vertical_cfg_set(step_cnt, 0U, frame_bp - 4, 0x1130U);
L_01a1:;
    return acc;
}

/* ============================================================================
 * B97C:01A7 (phys 0xB9967..0xB9A58, size=242B)
 * Readout voltage/engineering formatter: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t readout_volt_dispatch(uint16_t meas_id, uint16_t chan_id)
{
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, frame_bp = 0U, stack_sp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp;
    acc = param_vertical_cfg_get(meas_id, 0x1U, frame_bp - 0xc, 0x1130U);
    acc = vertical_cfg_fpu_scale_2(meas_id);
    slot_idx = (uint16_t)(int16_t)(fp_acc);
    acc = (uint16_t)(chan_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x2U)) { goto L_01dd; }
    goto L_028f;
L_01dd:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_01ec;
    case 1U: goto L_01f8;
    case 2U: goto L_01fe;
    default: break;
    }
L_01ec:;
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) * mem_fpu_rd64_bits(mem_rd64(0xB97CU, (uint16_t)(0x58c))));
    goto L_0208;
L_01f8:;
    fp_acc = 0.0;
    goto L_028b;
L_01fe:;
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) * mem_fpu_rd64_bits(mem_rd64(0xB97CU, (uint16_t)(0x594))));
L_0208:;
    fp_val = (fp_acc);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB97CU, (uint16_t)(0x57c)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xB97CU, (uint16_t)(0x57c))) / (double)(int16_t)(slot_idx));
    fp_acc = (fp_acc * fp_val);
    fp_val = (fp_acc);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F7CB_0009(2U, frame_bp - 0x18, 0x1130U);
    fp_acc = (double)(int16_t)(slot_idx);
    fp_acc = ((double)(int16_t)(slot_idx) * mem_fpu_rd64_bits(mem_rd64(0xB97CU, (uint16_t)(0x584))));
    fp_scale = (fp_acc);
    acc = (uint16_t)(0x8U);
    acc = (uint16_t)(stack_sp);
    acc = (uint16_t)((acc) + (0x8U));
    acc = rom_memcpy_ds(5U, acc, 0x1130U, frame_bp - 0x18, 0x1130U, acc);
    acc = rom_sub_F7CB_0000(0U);
    fp_acc = (fp_val * fp_scale);
    fp_val = (fp_acc);
    fp_acc = (double)(int16_t)(slot_idx);
    fp_acc = ((double)(int16_t)(slot_idx) * mem_fpu_rd64_bits(mem_rd64(0xB97CU, (uint16_t)(0x584))));
    cmp_lhs = ((fp_acc) < (fp_val)) ? 0U : (((fp_acc) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_028f; }
    fp_acc = (double)(int16_t)(slot_idx);
    fp_acc = ((double)(int16_t)(slot_idx) * mem_fpu_rd64_bits(mem_rd64(0xB97CU, (uint16_t)(0x584))));
L_028b:;
    fp_val = (fp_acc);
L_028f:;
    fp_acc = fp_val;
    return acc;
}

/* ============================================================================
 * B97C:0299 (phys 0xB9A59..0xB9B79, size=289B)
 * Executive command opcode 32 handler: Readout voltage/engineering formatter (fpu_scale)
 * ============================================================================ */
uint16_t exec_cmd_032_readout_volt_fpu_scale(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t attr_val = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t step_cnt = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB97CU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)cur_val; (void)fp_val; (void)fp_tmp;
    acc = param_inst_master_get(0U, 0xBU, frame_bp - 0x32, 0x1130U);
    if ((rec_off) != (0xFFFFU)) { goto L_02d3; }
    acc = rom_report_instrument_error(5U, 0xFAU, acc, 0U, acc, 0xFFFFU);
    goto L_03b4;
L_02d3:;
    acc = param_trace_desc_get(rec_off, 0x1EU, frame_bp - 0x36, 0x1130U);
    if ((int16_t)(chan_idx) > (int16_t)(0xFFFFU)) { goto L_02f0; }
    goto L_03b4;
L_02f0:;
    acc = param_math_dep_get(chan_idx, 0x2U, frame_bp - 0x34, 0x1130U);
    acc = param_trace_base_get(rec_seg, 0x3U, frame_bp - 0x3a, 0x1130U);
    acc = param_vertical_cfg_get(range_lo, 0U, frame_bp - 0x28, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    mode_val = (uint16_t)(acc);
    acc = scale_b_eval(0x1U, frame_bp - 0x3e, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3e) + 2U));
    acc = param_scale_c_get(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0x1U, frame_bp - 0x24, 0x1130U);
    acc = readout_volt_dispatch(range_lo, limit_val);
    flags = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(flags);
    fp_acc = ((double)(int16_t)(flags) * (double)(int16_t)(mode_val));
    fp_scale = (fp_acc);
    fp_acc = (double)(int16_t)(step_cnt);
    fp_acc = ((double)(int16_t)(step_cnt) - fp_scale);
    attr_val = (uint16_t)(int16_t)(fp_acc);
    acc = step125_eval(range_lo, frame_bp - 0xa, 0x1130U, frame_bp - 0x16, 0x1130U);
    fp_acc = (double)(int16_t)(attr_val);
    fp_val = ((double)(int16_t)(attr_val));
    cur_val = (uint16_t)(0xFF9DU);
    acc = exec_cmd_033_readout_volt_copy_buf(frame_bp - 0x22, 0x1130U);
L_03b4:;
    return acc;
}

/* ============================================================================
 * B97C:03BA (phys 0xB9B7A..0xB9C27, size=174B)
 * Readout voltage/engineering formatter: format_str (80287 FPU)
 * ============================================================================ */
uint16_t readout_volt_format_str(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB97CU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp;
    acc = param_inst_master_get(0U, 0xBU, frame_bp - 8, 0x1130U);
    if ((tmp_val) != (0xFFFFU)) { goto L_03df; }
    goto L_0462;
L_03df:;
    acc = param_trace_desc_get(tmp_val, 0x1EU, frame_bp - 0xc, 0x1130U);
    if ((int16_t)(step_cnt) <= (int16_t)(0xFFFFU)) { goto L_0462; }
    acc = param_math_dep_get(step_cnt, 0x2U, frame_bp - 0xa, 0x1130U);
    acc = param_trace_base_get(limit_val, 0x3U, frame_bp - 6, 0x1130U);
    if ((slot_idx) != (0x1U)) { goto L_0431; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    acc = (uint16_t)((acc) - (acc));
    goto L_0462;
L_0431:;
    acc = readout_volt_dispatch(cur_val, slot_idx);
    status = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(status);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sprintf_fmt(4U, meas_id, chan_id, 0x59CU, 0xB97CU);
    acc = (uint16_t)(0x1U);
L_0462:;
    return acc;
}

/* ============================================================================
 * B97C:0468 (phys 0xB9C28..0xB9D35, size=270B)
 * Readout voltage/engineering formatter: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t readout_volt_fpu_calc(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB97CU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp;
    acc = param_inst_master_get(0U, 0x29U, frame_bp - 0xe, 0x1130U);
    if ((attr_val) != (0x2U)) { goto L_049e; }
    acc = readout_volt_format_str(meas_id, chan_id, slot_idx);
    goto L_0570;
L_049e:;
    acc = param_inst_master_get(0U, 0xBU, frame_bp - 8, 0x1130U);
    if ((tmp_val) != (0xFFFFU)) { goto L_04bb; }
    goto L_0570;
L_04bb:;
    acc = param_trace_desc_get(tmp_val, 0x1EU, frame_bp - 0xc, 0x1130U);
    if ((int16_t)(step_cnt) > (int16_t)(0xFFFFU)) { goto L_04d8; }
    goto L_0570;
L_04d8:;
    acc = param_math_dep_get(step_cnt, 0x2U, frame_bp - 0xa, 0x1130U);
    acc = param_trace_base_get(limit_val, 0x3U, frame_bp - 6, 0x1130U);
    if ((slot_idx) != (0x1U)) { goto L_0510; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    acc = (uint16_t)((acc) - (acc));
    goto L_0570;
L_0510:;
    acc = readout_volt_dispatch(cur_val, slot_idx);
    status = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(status);
    acc = rom_fpu_check_exception(1U, tmp_val);
    acc = cal_scale_fpu_scale(0U, 0U, 0U, 0U, 0U);
    status = (uint16_t)(int16_t)((double)(int16_t)(status));
    fp_acc = (double)(int16_t)(status);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sprintf_endptr(4U, meas_id, chan_id, 0x5A1U, 0xB97CU);
    meas_id = (uint16_t)(acc);
    chan_id = (uint16_t)(data_reg);
    acc = param_acq_ctrl_get(attr_val, 0x3U, acc, data_reg);
    acc = (uint16_t)(0x1U);
L_0570:;
    return acc;
}

/* ============================================================================
 * B9D7:0000 (phys 0xB9D70..0xB9E6E, size=255B)
 * Initialize waveform acquisition controller state
 * ============================================================================ */
void acq_ctrl_init(void)
{
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB9D7U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_val; (void)limit_val; (void)fp_tmp; (void)data_reg;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB9D7U, (uint16_t)(0x100)));
    limit_val = (uint16_t)(int16_t)(mem_fpu_rd64_bits(mem_rd64(0xB9D7U, (uint16_t)(0x100))));
    fp_acc = (double)(int16_t)(mem_rd16(0xB9D7U, (uint16_t)(0x11c)));
    fp_scale = ((double)(int16_t)(mem_rd16(0xB9D7U, (uint16_t)(0x11c))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB9D7U, (uint16_t)(0x10c)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xB9D7U, (uint16_t)(0x10c))) - mem_fpu_rd64_bits(mem_rd64(0xB9D7U, (uint16_t)(0x114))));
    fp_acc = (fp_acc / fp_scale);
    dst_reg = (uint16_t)(0x0004U);
    data_seg = 0x26E9U;
    mem_fpu_wr32(0x26E9U, 0x0004U, (fp_acc));
    fp_acc = (double)(int16_t)(mem_rd16(0xB9D7U, (uint16_t)(0x132)));
    fp_scale = ((double)(int16_t)(mem_rd16(0xB9D7U, (uint16_t)(0x132))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB9D7U, (uint16_t)(0x122)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xB9D7U, (uint16_t)(0x122))) - mem_fpu_rd64_bits(mem_rd64(0xB9D7U, (uint16_t)(0x12a))));
    fp_acc = (fp_acc / fp_scale);
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x26E9U;
    mem_fpu_wr32(0x26E9U, 0x0000U, (fp_acc));
    status = (uint16_t)(0x0U);
L_005b:;
    if ((int16_t)(status) < (int16_t)(0x88U)) { goto L_0065; }
    goto L_00f9;
L_0065:;
    if ((int16_t)(status) < (int16_t)(0x88U)) { goto L_006f; }
    goto L_00f3;
L_006f:;
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB9D7U, (uint16_t)(0x138))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB9D7U, (uint16_t)(0x134))));
    data_seg = (uint16_t)(mem_rd16(0xB9D7U, (uint16_t)(0x136)));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg))) == (0x0U)) { goto L_00f3; }
    acc = step125_eval(status, frame_bp - 0xc, 0x1130U, frame_bp - 0x18, 0x1130U);
    acc = param_vertical_cfg_set(status, 0x1DU, frame_bp - 0x28, 0x1130U);
    acc = param_hw_table_get(status, 0U, frame_bp - 0x2c, 0x1130U);
    fp_acc = (double)(int16_t)(step_cnt);
    fp_acc = ((double)(int16_t)(step_cnt) * mem_fpu_rd64_bits(mem_rd64(0xB9D7U, (uint16_t)(0x13a))));
    fp_val = (fp_acc);
    acc = exec_cmd_031_readout_pos_fpu_compare(frame_bp - 0x24, 0x1130U);
    fp_acc = 0.0;
    fp_val = (0.0);
    acc = exec_cmd_033_readout_volt_copy_buf(frame_bp - 0x24, 0x1130U);
L_00f3:;
    status = (uint16_t)((status) + 1U);
    goto L_005b;
L_00f9:;
    return;
}

/* ============================================================================
 * B9EC:0000 (phys 0xB9EC0..0xB9F15, size=86B)
 * Acquisition arming helper: ipc_send
 * ============================================================================ */
uint16_t acq_arm_ipc_send(uint16_t trig_id, uint16_t src_type)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB9ECU;
    (void)trig_id; (void)src_type; (void)cur_val; (void)limit_val; (void)slot_idx; (void)status; (void)tmp_val;
    limit_val = (uint16_t)(0xF000U);
    tmp_val = (uint16_t)(0xF000U);
    cur_val = (uint16_t)(0x106U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    status = (uint16_t)(acc);
    acc = rom_ipc_send(5U, mem_rd16(0x264BU, 0x0000U), frame_bp - 0x22, 0x1130U, 0x22U, 0U);
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x1897U, 0x048EU));
    return acc;
}

/* ============================================================================
 * B9EC:0056 (phys 0xB9F16..0xB9F6B, size=86B)
 * Acquisition arming helper: ipc_send
 * ============================================================================ */
uint16_t acq_arm_ipc_send_2(uint16_t trig_id, uint16_t src_type)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB9ECU;
    (void)trig_id; (void)src_type; (void)cur_val; (void)limit_val; (void)slot_idx; (void)status; (void)tmp_val;
    limit_val = (uint16_t)(0xF000U);
    tmp_val = (uint16_t)(0xF000U);
    cur_val = (uint16_t)(0x107U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    status = (uint16_t)(acc);
    acc = rom_ipc_send(5U, mem_rd16(0x264BU, 0x0000U), frame_bp - 0x22, 0x1130U, 0x22U, 0U);
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x1897U, 0x048EU));
    return acc;
}

/* ============================================================================
 * B9F8:0000 (phys 0xB9F80..0xBA096, size=279B)
 * Executive command opcode 300,303 handler: Acquisition state machine (coord)
 * ============================================================================ */
uint16_t exec_cmd_300_acq_state_coord(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t attr_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t step_cnt = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB9F8U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)msg_off; (void)msg_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)));
    step_cnt = (uint16_t)(acc);
    if ((int16_t)(step_cnt) < (int16_t)(0x8U)) { goto L_0028; }
    acc = (uint16_t)(mem_rd16(0x2B2EU, 0x0000U));
    acc = (uint16_t)((acc) - 1U);
    if ((int16_t)(acc) >= (int16_t)(step_cnt)) { goto L_0040; }
L_0028:;
    acc = rom_report_instrument_error(5U, 0xFBU, acc, 0U, acc, 0xFFFFU);
    goto L_0111;
L_0040:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    attr_val = (uint16_t)(acc);
    acc = acq_state_coord(attr_val, frame_bp - 0xb6, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0063; }
    goto L_0111;
L_0063:;
    acc = param_trace_state_get(attr_val, 0x3U, frame_bp - 0xb3, 0x1130U);
    if ((slot_idx) == (0x0U)) { goto L_0092; }
    acc = acq_state_fpu_calc(attr_val, frame_bp - 0xb6, 0x1130U);
L_0092:;
    acc = meas_desc_get_record(attr_val, frame_bp - 0x11c, 0x1130U);
    acc = acq_state_copy_buf(attr_val, step_cnt, frame_bp - 0xb6, 0x1130U, frame_bp - 0x11c, 0x1130U);
    acc = param_cursor_cfg_get(attr_val, 0x2AU, frame_bp - 0xb2, 0x1130U);
    acc = acq_main_copy_buf_2(step_cnt, frame_bp - 0xb6, 0x1130U);
    acc = meas_chan_process(step_cnt, frame_bp - 0x13e, 0x1130U);
    dst_reg = (uint16_t)(0x1C42U);
    data_seg = 0x3C00U;
    dst_reg = (uint16_t)((dst_reg) + (step_cnt));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0xB9F8U, (uint16_t)(0x624))) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)((uint8_t)(acc & 0xFFU)));
    mem_wr16(0x3C00U, 0x0184U, (uint16_t)((mem_rd16(0x3C00U, 0x0184U)) + 1U));
L_0111:;
    return acc;
}

/* ============================================================================
 * B9F8:0117 (phys 0xBA097..0xBA148, size=178B)
 * Acquisition state machine: coord
 * ============================================================================ */
uint16_t acq_state_coord(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx)
{
    uint16_t cur_val = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)cur_val; (void)tmp_val;
    if ((int16_t)(trig_id) < (int16_t)(0x0U)) { goto L_012b; }
    if ((int16_t)(trig_id) <= (int16_t)(0x8U)) { goto L_0144; }
L_012b:;
    acc = (uint16_t)(0xFBU);
L_0137:;
    acc = rom_report_instrument_error(1U, acc);
    acc = (uint16_t)((acc) - (acc));
    goto L_01c3;
L_0144:;
    acc = param_wfm_attr_get(trig_id, 0x1U, frame_bp - 2, 0x1130U);
    if ((status) != (0x1U)) { goto L_016c; }
    acc = (uint16_t)(0x10DU);
    goto L_0137;
L_016c:;
    acc = param_trace_state_get(trig_id, 0x5U, frame_bp - 0x3a, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x3a);
    data_reg = (uint16_t)(0x1130U);
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    acc = trig_hw_process_3(trig_id);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_01b1; }
    acc = acq_main_dispatch(frame_bp - 0x3e, 0x1130U, src_type, chan_idx);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_01c0; }
L_01b1:;
    acc = (uint16_t)(0xA0U);
    goto L_0137;
L_01c0:;
    acc = (uint16_t)(0x1U);
L_01c3:;
    return acc;
}

/* ============================================================================
 * B9F8:01C9 (phys 0xBA149..0xBA24B, size=259B)
 * Acquisition state machine: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t acq_state_fpu_calc(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB9F8U, ext_seg = 0xB9F8U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)slot_idx; (void)status; (void)fp_acc; (void)fp_tmp;
    acc = (uint16_t)(trig_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB9F8U, (uint16_t)(0x62d))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xB9F8U, (uint16_t)(0x629))));
    data_reg = (uint16_t)(mem_rd16(0xB9F8U, (uint16_t)(0x62b)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0xa))) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x18), (uint8_t)((uint8_t)(acc & 0xFFU)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x18))) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x19), (uint8_t)((uint8_t)(acc & 0xFFU)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0xc))) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x1a), (uint8_t)((uint8_t)(acc & 0xFFU)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x16))) & 0xFFU));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1c), (uint16_t)(acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x1a))) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x1b), (uint8_t)((uint8_t)(acc & 0xFFU)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x1c))) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x2e), (uint8_t)((uint8_t)(acc & 0xFFU)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xe)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x10), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xe)))));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x36)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x2f), (uint16_t)(acc));
    acc = (uint16_t)(src_type);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_scale_engine_get(trig_id, 0U, acc, chan_idx);
    acc = (uint16_t)(src_type);
    acc = (uint16_t)((acc) + (0x1EU));
    acc = param_scale_engine_get(trig_id, 0x9U, acc, chan_idx);
    acc = (uint16_t)(src_type);
    acc = (uint16_t)((acc) + (0x26U));
    acc = param_scale_engine_get(trig_id, 0xAU, acc, chan_idx);
    acc = (uint16_t)(src_type);
    acc = (uint16_t)((acc) + (0x36U));
    acc = param_scale_engine_get(trig_id, 0xBU, acc, chan_idx);
    return acc;
}

/* ============================================================================
 * B9F8:02CC (phys 0xBA24C..0xBA59A, size=847B)
 * Acquisition state machine: copy_buf (80287 FPU)
 * ============================================================================ */
uint16_t acq_state_copy_buf(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope, uint16_t mode)
{
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB9F8U, ext_seg = 0xB9F8U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)slope; (void)mode; (void)fp_acc; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3a)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x84), (uint8_t)((uint8_t)(acc & 0xFFU)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x28)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x9e), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x28)))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x20)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x86), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x20)))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x1c)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x8a), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x1c)))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x24)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x8e), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x24)))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x2c))) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x94), (uint8_t)((uint8_t)(acc & 0xFFU)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x36))) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x93), (uint8_t)((uint8_t)(acc & 0xFFU)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x1a))) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x95), (uint8_t)((uint8_t)(acc & 0xFFU)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x12)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x96), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x12)))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x16)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x9a), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x16)))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x34))) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x92), (uint8_t)((uint8_t)(acc & 0xFFU)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x40))) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0xb0), (uint8_t)((uint8_t)(acc & 0xFFU)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x42)));
    if ((acc) == (trig_id)) { goto L_03a5; }
    acc = (uint16_t)(trig_id);
    if ((acc) != (src_type)) { goto L_03ad; }
L_03a5:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(src_type);
    goto L_03b7;
L_03ad:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x42)));
L_03b7:;
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xb2), (uint16_t)(acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x54)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0xa2), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x54)))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x58)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0xa6), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x58)))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x5c)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0xaa), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x5c)))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x64))) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0xb1), (uint8_t)((uint8_t)(acc & 0xFFU)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x60))) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0xae), (uint8_t)((uint8_t)(acc & 0xFFU)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x62))) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0xaf), (uint8_t)((uint8_t)(acc & 0xFFU)));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x3c)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xb4), (uint16_t)(acc));
    if ((int16_t)(trig_id) < (int16_t)(0x8U)) { goto L_0432; }
    goto L_0617;
L_0432:;
    acc = (uint16_t)(trig_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB9F8U, (uint16_t)(0x633))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    src_reg = (uint16_t)(acc);
    src_reg = (uint16_t)((src_reg) + (mem_rd16(0xB9F8U, (uint16_t)(0x62f))));
    ext_seg = (uint16_t)(mem_rd16(0xB9F8U, (uint16_t)(0x631)));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x32), (uint16_t)(acc));
    acc = (uint16_t)(trig_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB9F8U, (uint16_t)(0x633))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    src_reg = (uint16_t)(acc);
    src_reg = (uint16_t)((src_reg) + (mem_rd16(0xB9F8U, (uint16_t)(0x62f))));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 6)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x34), (uint16_t)(acc));
    acc = (uint16_t)(trig_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB9F8U, (uint16_t)(0x633))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    src_reg = (uint16_t)(acc);
    src_reg = (uint16_t)((src_reg) + (mem_rd16(0xB9F8U, (uint16_t)(0x62f))));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xa)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x36), (uint16_t)(acc));
    acc = (uint16_t)(trig_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB9F8U, (uint16_t)(0x633))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    src_reg = (uint16_t)(acc);
    src_reg = (uint16_t)((src_reg) + (mem_rd16(0xB9F8U, (uint16_t)(0x62f))));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xe)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x38), (uint16_t)(acc));
    acc = (uint16_t)(trig_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB9F8U, (uint16_t)(0x633))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    src_reg = (uint16_t)(acc);
    src_reg = (uint16_t)((src_reg) + (mem_rd16(0xB9F8U, (uint16_t)(0x62f))));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x12)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x3a), (uint16_t)(acc));
    acc = (uint16_t)(trig_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB9F8U, (uint16_t)(0x633))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    src_reg = (uint16_t)(acc);
    src_reg = (uint16_t)((src_reg) + (mem_rd16(0xB9F8U, (uint16_t)(0x62f))));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x16)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x3c), (uint16_t)(acc));
    acc = (uint16_t)(trig_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB9F8U, (uint16_t)(0x639))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xB9F8U, (uint16_t)(0x635))));
    acc = (uint16_t)(chan_idx);
    acc = (uint16_t)((acc) + (0x3EU));
    acc = rom_memcpy_ds(5U, acc, level_val, acc, mem_rd16(0xB9F8U, (uint16_t)(0x637)), 0xAU);
    acc = (uint16_t)(trig_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB9F8U, (uint16_t)(0x639))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xB9F8U, (uint16_t)(0x635))));
    data_reg = (uint16_t)(mem_rd16(0xB9F8U, (uint16_t)(0x637)));
    base_reg = (uint16_t)(acc);
    acc = (uint16_t)(base_reg);
    acc = (uint16_t)((acc) + (0xAU));
    acc = (uint16_t)(chan_idx);
    acc = (uint16_t)((acc) + (0x48U));
    acc = rom_memcpy_ds(5U, acc, level_val, acc, data_reg, 0xAU);
    acc = (uint16_t)(trig_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB9F8U, (uint16_t)(0x639))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xB9F8U, (uint16_t)(0x635))));
    data_reg = (uint16_t)(mem_rd16(0xB9F8U, (uint16_t)(0x637)));
    base_reg = (uint16_t)(acc);
    acc = (uint16_t)(base_reg);
    acc = (uint16_t)((acc) + (0x50U));
    acc = (uint16_t)(chan_idx);
    acc = (uint16_t)((acc) + (0x52U));
    acc = rom_memcpy_ds(5U, acc, level_val, acc, data_reg, 0xAU);
    acc = (uint16_t)(trig_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB9F8U, (uint16_t)(0x639))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xB9F8U, (uint16_t)(0x635))));
    data_reg = (uint16_t)(mem_rd16(0xB9F8U, (uint16_t)(0x637)));
    base_reg = (uint16_t)(acc);
    acc = (uint16_t)(base_reg);
    acc = (uint16_t)((acc) + (0x5AU));
    acc = (uint16_t)(chan_idx);
    acc = (uint16_t)((acc) + (0x5CU));
    acc = rom_memcpy_ds(5U, acc, level_val, acc, data_reg, 0xAU);
    acc = (uint16_t)(trig_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB9F8U, (uint16_t)(0x639))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xB9F8U, (uint16_t)(0x635))));
    data_reg = (uint16_t)(mem_rd16(0xB9F8U, (uint16_t)(0x637)));
    base_reg = (uint16_t)(acc);
    acc = (uint16_t)(base_reg);
    acc = (uint16_t)((acc) + (0x64U));
    acc = (uint16_t)(chan_idx);
    acc = (uint16_t)((acc) + (0x66U));
    acc = rom_memcpy_ds(5U, acc, level_val, acc, data_reg, 0xAU);
    acc = (uint16_t)(trig_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB9F8U, (uint16_t)(0x639))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xB9F8U, (uint16_t)(0x635))));
    data_reg = (uint16_t)(mem_rd16(0xB9F8U, (uint16_t)(0x637)));
    base_reg = (uint16_t)(acc);
    acc = (uint16_t)(base_reg);
    acc = (uint16_t)((acc) + (0x6EU));
    acc = (uint16_t)(chan_idx);
    acc = (uint16_t)((acc) + (0x70U));
    acc = rom_memcpy_ds(5U, acc, level_val, acc, data_reg, 0xAU);
    acc = (uint16_t)(trig_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB9F8U, (uint16_t)(0x639))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xB9F8U, (uint16_t)(0x635))));
    data_reg = (uint16_t)(mem_rd16(0xB9F8U, (uint16_t)(0x637)));
    base_reg = (uint16_t)(acc);
    acc = (uint16_t)(base_reg);
    acc = (uint16_t)((acc) + (0x96U));
    acc = (uint16_t)(chan_idx);
    acc = (uint16_t)((acc) + (0x7AU));
    acc = rom_memcpy_ds(5U, acc, level_val, acc, data_reg, 0xAU);
L_0617:;
    return acc;
}

/* ============================================================================
 * BA5C:0000 (phys 0xBA5C0..0xBA6CE, size=271B)
 * Executive command opcode 306 handler: Acquisition reset helper (process)
 * ============================================================================ */
uint16_t exec_cmd_306_acq_reset_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBA5CU, ext_seg = 0xBA5CU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)msg_off; (void)msg_seg; (void)cur_val; (void)tmp_val; (void)src_reg; (void)ext_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = (uint16_t)((acc) + (0xFFF8U));
    slot_idx = (uint16_t)(acc);
    src_reg = (uint16_t)(0x0002U);
    ext_seg = 0x264BU;
    acc = (uint16_t)(mem_rd16(0x264BU, 0x001AU));
    if ((acc) == (mem_rd16(0x264BU, 0x0002U))) { goto L_002f; }
    if ((acc) != (mem_rd16(0x264BU, 0x0006U))) { goto L_0032; }
L_002f:;
    slot_idx = (uint16_t)((slot_idx) - 1U);
L_0032:;
    if ((int16_t)(slot_idx) < (int16_t)(0x0U)) { goto L_0044; }
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x2B2EU;
    acc = (uint16_t)(slot_idx);
    if ((int16_t)(acc) <= (int16_t)(mem_rd16(0x2B2EU, 0x0000U))) { goto L_005c; }
L_0044:;
    acc = (uint16_t)(0xFBU);
L_0050:;
    acc = rom_report_instrument_error(1U, acc);
    goto L_0109;
L_005c:;
    acc = (uint16_t)(slot_idx);
    base_reg = (uint16_t)(acc);
    cnt_reg = (uint16_t)(data_reg);
    if ((int16_t)(cnt_reg) > (int16_t)(0x0U)) { goto L_0071; }
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_008c; }
    if ((uint16_t)(base_reg) <= (uint16_t)(0x13BU)) { goto L_008c; }
L_0071:;
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)((acc) - (0x13BU));
    data_reg = (uint16_t)((data_reg) - (0x0U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBA5CU, (uint16_t)(0x124))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xBA5CU, (uint16_t)(0x120))));
    data_reg = (uint16_t)(mem_rd16(0xBA5CU, (uint16_t)(0x122)));
    goto L_009e;
L_008c:;
    acc = (uint16_t)(slot_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBA5CU, (uint16_t)(0x124))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xBA5CU, (uint16_t)(0x126))));
    data_reg = (uint16_t)(mem_rd16(0xBA5CU, (uint16_t)(0x128)));
L_009e:;
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    acc = rom_switch_ram_bank(1U, 0U);
    status = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg))) != (0x0U)) { goto L_00d2; }
    acc = rom_switch_ram_bank(1U, acc);
    acc = (uint16_t)(0x10DU);
    goto L_0050;
L_00d2:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    acc = rom_switch_ram_bank(1U, status);
    dst_reg = (uint16_t)(slot_idx);
    dst_reg = (uint16_t)((dst_reg) + (0x8U));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBA5CU, (uint16_t)(0x12a))));
    data_seg = (uint16_t)(mem_rd16(0xBA5CU, (uint16_t)(0x12c)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0xBA5CU, (uint16_t)(0x12e))) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)((uint8_t)(acc & 0xFFU)));
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)((acc) + (0x8U));
    acc = histogram_coord(acc);
L_0109:;
    return acc;
}

/* ============================================================================
 * BA6F:0000 (phys 0xBA6F0..0xBA8BC, size=461B)
 * Executive command opcode 304,305 handler: Acquisition buffer manager (coord)
 * ============================================================================ */
uint16_t exec_cmd_304_acq_buf_coord(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cfg_word = 0U;
    uint16_t cur_val = 0U;
    uint16_t entry_id = 0U;
    uint16_t limit_val = 0U;
    uint16_t mask_bits = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBA6FU, ext_seg = 0xBA6FU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)msg_off; (void)msg_seg; (void)cur_val; (void)entry_id; (void)limit_val; (void)slot_idx; (void)status; (void)tmp_val; (void)src_reg; (void)ext_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)));
    mask_bits = (uint16_t)(acc);
    src_reg = (uint16_t)(0x0002U);
    ext_seg = 0x264BU;
    acc = (uint16_t)(mem_rd16(0x264BU, 0x001AU));
    if ((acc) == (mem_rd16(0x264BU, 0x0002U))) { goto L_002e; }
    if ((acc) != (mem_rd16(0x264BU, 0x0006U))) { goto L_005e; }
L_002e:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    cfg_word = (uint16_t)(acc);
    if ((int16_t)(cfg_word) < (int16_t)(0x0U)) { goto L_0046; }
    if ((int16_t)(cfg_word) < (int16_t)(0x8U)) { goto L_007f; }
L_0046:;
    acc = rom_report_instrument_error(5U, 0xFBU, acc, 0U, acc, 0xFFFFU);
    goto L_01c7;
L_005e:;
    cfg_word = (uint16_t)(0x0U);
L_0064:;
    acc = wfm_attr_eval(cfg_word, frame_bp - 0x26, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_007f; }
    cfg_word = (uint16_t)((cfg_word) + 1U);
    goto L_0064;
L_007f:;
    if ((int16_t)(mask_bits) < (int16_t)(0x8U)) { goto L_0046; }
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x2B2EU;
    acc = (uint16_t)(mask_bits);
    if ((int16_t)(acc) >= (int16_t)(mem_rd16(0x2B2EU, 0x0000U))) { goto L_0046; }
    dst_reg = (uint16_t)(0x1C42U);
    data_seg = 0x3C00U;
    dst_reg = (uint16_t)((dst_reg) + (acc));
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg))) != (0x0U)) { goto L_0046; }
    acc = acq_main_copy_buf(mask_bits, frame_bp - 0x114, 0x1130U, 0x1U);
    acc = meas_db_coord(frame_bp - 0x116, 0x1130U, frame_bp - 0x118, 0x1130U, frame_bp - 0x11a, 0x1130U);
    acc = (uint16_t)(cfg_word);
    acc = (uint16_t)((acc) + 1U);
    tmp_val = (uint16_t)(acc);
    if ((rec_seg) != (0x0U)) { goto L_00e3; }
    acc = (uint16_t)(0x1U);
    goto L_00e5;
L_00e3:;
    acc = (uint16_t)((acc) - (acc));
L_00e5:;
    limit_val = (uint16_t)(acc);
    acc = trace_state_dispatch_3(mask_bits, 0x5U, frame_bp - 0x5e, 0x1130U);
    acc = param_math_expr_get(0U, 0x2U, frame_bp - 0x11c, 0x1130U);
    entry_id = (uint16_t)(0x0U);
    acc = param_math_expr_set(0U, 0x2U, frame_bp - 0x11e, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x5e);
    data_reg = (uint16_t)(0x1130U);
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(data_reg);
    status = (uint16_t)(0x38U);
    acc = call_bank1_api(0xA4ABU, 0x02BFU, 0U, 0U, 0U, 0U); /* exec_suppress_reply */
    acc = exec_cmd_011_meas_db_get_state(frame_bp - 0x22, 0x1130U);
    acc = param_math_expr_set(0U, 0x2U, frame_bp - 0x11c, 0x1130U);
    if ((mem_rd16(0x264BU, 0x0034U)) != (0x0U)) { goto L_01b3; }
    if ((rec_seg) == (0x0U)) { goto L_0187; }
    acc = acq_buf_fpu_calc(cfg_word, frame_bp - 0x114, 0x1130U);
L_0187:;
    acc = acq_buf_copy_buf(cfg_word, mask_bits, frame_bp - 0x114, 0x1130U);
    acc = param_cursor_cfg_set(cfg_word, 0x2AU, frame_bp - 0x110, 0x1130U);
L_01b3:;
    acc = meas_db_process_2(mode_val, range_lo, range_hi);
L_01c7:;
    return acc;
}

/* ============================================================================
 * BA6F:01CD (phys 0xBA8BD..0xBAA14, size=344B)
 * Acquisition buffer manager: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t acq_buf_fpu_calc(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx)
{
    uint16_t cur_val = 0U;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBA6FU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)cur_val; (void)fp_val; (void)slot_idx; (void)status; (void)fp_acc; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x18))) & 0xFFU));
    status = (uint16_t)(acc);
    acc = param_scale_engine_set(trig_id, 0x2U, frame_bp - 2, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x19))) & 0xFFU));
    status = (uint16_t)(acc);
    acc = param_scale_engine_set(trig_id, 0x6U, frame_bp - 2, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x1a))) & 0xFFU));
    status = (uint16_t)(acc);
    acc = param_scale_engine_set(trig_id, 0x3U, frame_bp - 2, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x1b))) & 0xFFU));
    status = (uint16_t)(acc);
    acc = param_scale_engine_set(trig_id, 0x7U, frame_bp - 2, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1c)));
    status = (uint16_t)(acc);
    acc = param_scale_engine_set(trig_id, 0x5U, frame_bp - 2, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x2e))) & 0xFFU));
    status = (uint16_t)(acc);
    acc = param_scale_engine_set(trig_id, 0x8U, frame_bp - 2, 0x1130U);
    acc = (uint16_t)(src_type);
    acc = (uint16_t)((acc) + (0x10U));
    acc = param_scale_engine_set(trig_id, 0x4U, acc, chan_idx);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg + 0x18))) != (0x0U)) { goto L_02b0; }
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg + 0x1b))) == (0x0U)) { goto L_02d4; }
L_02b0:;
    cur_val = (uint16_t)(0x0U);
    acc = (uint16_t)(trig_id);
    acc = (uint16_t)((acc) + 1U);
    slot_idx = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 8)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 8))));
    acc = exec_cmd_013_trig_lvl_copy_buf(frame_bp - 0x24, 0x1130U);
L_02d4:;
    acc = (uint16_t)(src_type);
    acc = (uint16_t)((acc) + (0x1EU));
    acc = param_scale_engine_set(trig_id, 0x9U, acc, chan_idx);
    acc = (uint16_t)(src_type);
    acc = (uint16_t)((acc) + (0x26U));
    acc = param_scale_engine_set(trig_id, 0xAU, acc, chan_idx);
    acc = (uint16_t)(src_type);
    acc = (uint16_t)((acc) + (0x2FU));
    acc = param_scale_engine_set(trig_id, 0xCU, acc, chan_idx);
    return acc;
}

/* ============================================================================
 * BA6F:0325 (phys 0xBAA15..0xBAD6C, size=856B)
 * Acquisition buffer manager: copy_buf (80287 FPU)
 * ============================================================================ */
uint16_t acq_buf_copy_buf(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBA6FU, ext_seg = 0xBA6FU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)cur_val; (void)slot_idx; (void)fp_acc; (void)fp_tmp;
    acc = meas_desc_get_record(trig_id, frame_bp - 0x66, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x66);
    data_reg = (uint16_t)(0x1130U);
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x84))) & 0xFFU));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x3a), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x38), (uint16_t)(0x1U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x9e)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x28), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x9e)))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x86)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x20), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x86)))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x8a)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x1c), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x8a)))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x8e)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x24), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x8e)))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x94))) & 0xFFU));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x2c), (uint16_t)(acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x93))) & 0xFFU));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x36), (uint16_t)(acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x95))) & 0xFFU));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1a), (uint16_t)(acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x96)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x12), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x96)))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x9a)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x16), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x9a)))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x92))) & 0xFFU));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x34), (uint16_t)(acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0xb0))) & 0xFFU));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x40), (uint16_t)(acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xb2)));
    if ((acc) != (src_type)) { goto L_040f; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    acc = (uint16_t)(trig_id);
    goto L_041a;
L_040f:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xb2)));
L_041a:;
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x42), (uint16_t)(acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xa2)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x54), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xa2)))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xa6)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x58), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xa6)))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xaa)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x5c), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xaa)))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0xb1))) & 0xFFU));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x64), (uint16_t)(acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0xae))) & 0xFFU));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x60), (uint16_t)(acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0xaf))) & 0xFFU));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x62), (uint16_t)(acc));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xb4)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x3c), (uint16_t)(acc));
    acc = meas_desc_copy_buf(trig_id, frame_bp - 0x66, 0x1130U);
    acc = (uint16_t)(trig_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBA6FU, (uint16_t)(0x69a))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBA6FU, (uint16_t)(0x696))));
    data_seg = (uint16_t)(mem_rd16(0xBA6FU, (uint16_t)(0x698)));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x32)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(acc));
    acc = (uint16_t)(trig_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBA6FU, (uint16_t)(0x69a))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBA6FU, (uint16_t)(0x696))));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x34)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(acc));
    acc = (uint16_t)(trig_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBA6FU, (uint16_t)(0x69a))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBA6FU, (uint16_t)(0x696))));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x36)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(acc));
    acc = (uint16_t)(trig_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBA6FU, (uint16_t)(0x69a))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBA6FU, (uint16_t)(0x696))));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x38)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xe), (uint16_t)(acc));
    acc = (uint16_t)(trig_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBA6FU, (uint16_t)(0x69a))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBA6FU, (uint16_t)(0x696))));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x3a)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x12), (uint16_t)(acc));
    acc = (uint16_t)(trig_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBA6FU, (uint16_t)(0x69a))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBA6FU, (uint16_t)(0x696))));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x3c)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x16), (uint16_t)(acc));
    acc = (uint16_t)(chan_idx);
    acc = (uint16_t)((acc) + (0x3EU));
    acc = (uint16_t)(trig_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBA6FU, (uint16_t)(0x6a0))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xBA6FU, (uint16_t)(0x69c))));
    acc = rom_memcpy_ds(5U, acc, mem_rd16(0xBA6FU, (uint16_t)(0x69e)), acc, level_val, 0xAU);
    acc = (uint16_t)(chan_idx);
    acc = (uint16_t)((acc) + (0x48U));
    acc = (uint16_t)(trig_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBA6FU, (uint16_t)(0x6a0))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xBA6FU, (uint16_t)(0x69c))));
    data_reg = (uint16_t)(mem_rd16(0xBA6FU, (uint16_t)(0x69e)));
    base_reg = (uint16_t)(acc);
    acc = (uint16_t)(base_reg);
    acc = (uint16_t)((acc) + (0xAU));
    acc = rom_memcpy_ds(5U, acc, data_reg, acc, level_val, 0xAU);
    acc = (uint16_t)(chan_idx);
    acc = (uint16_t)((acc) + (0x52U));
    acc = (uint16_t)(trig_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBA6FU, (uint16_t)(0x6a0))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xBA6FU, (uint16_t)(0x69c))));
    data_reg = (uint16_t)(mem_rd16(0xBA6FU, (uint16_t)(0x69e)));
    base_reg = (uint16_t)(acc);
    acc = (uint16_t)(base_reg);
    acc = (uint16_t)((acc) + (0x50U));
    acc = rom_memcpy_ds(5U, acc, data_reg, acc, level_val, 0xAU);
    acc = (uint16_t)(chan_idx);
    acc = (uint16_t)((acc) + (0x5CU));
    acc = (uint16_t)(trig_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBA6FU, (uint16_t)(0x6a0))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xBA6FU, (uint16_t)(0x69c))));
    data_reg = (uint16_t)(mem_rd16(0xBA6FU, (uint16_t)(0x69e)));
    base_reg = (uint16_t)(acc);
    acc = (uint16_t)(base_reg);
    acc = (uint16_t)((acc) + (0x5AU));
    acc = rom_memcpy_ds(5U, acc, data_reg, acc, level_val, 0xAU);
    acc = (uint16_t)(chan_idx);
    acc = (uint16_t)((acc) + (0x66U));
    acc = (uint16_t)(trig_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBA6FU, (uint16_t)(0x6a0))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xBA6FU, (uint16_t)(0x69c))));
    data_reg = (uint16_t)(mem_rd16(0xBA6FU, (uint16_t)(0x69e)));
    base_reg = (uint16_t)(acc);
    acc = (uint16_t)(base_reg);
    acc = (uint16_t)((acc) + (0x64U));
    acc = rom_memcpy_ds(5U, acc, data_reg, acc, level_val, 0xAU);
    acc = (uint16_t)(chan_idx);
    acc = (uint16_t)((acc) + (0x70U));
    acc = (uint16_t)(trig_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBA6FU, (uint16_t)(0x6a0))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xBA6FU, (uint16_t)(0x69c))));
    data_reg = (uint16_t)(mem_rd16(0xBA6FU, (uint16_t)(0x69e)));
    base_reg = (uint16_t)(acc);
    acc = (uint16_t)(base_reg);
    acc = (uint16_t)((acc) + (0x6EU));
    acc = rom_memcpy_ds(5U, acc, data_reg, acc, level_val, 0xAU);
    acc = (uint16_t)(chan_idx);
    acc = (uint16_t)((acc) + (0x7AU));
    acc = (uint16_t)(trig_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBA6FU, (uint16_t)(0x6a0))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xBA6FU, (uint16_t)(0x69c))));
    data_reg = (uint16_t)(mem_rd16(0xBA6FU, (uint16_t)(0x69e)));
    base_reg = (uint16_t)(acc);
    acc = (uint16_t)(base_reg);
    acc = (uint16_t)((acc) + (0x96U));
    acc = rom_memcpy_ds(5U, acc, data_reg, acc, level_val, 0xAU);
    return acc;
}

/* ============================================================================
 * BADA:0000 (phys 0xBADA0..0xBADB6, size=23B)
 * Executive command opcode 299,302 handler: Main/window acquisition coordinator (set_state)
 * ============================================================================ */
uint16_t exec_cmd_299_acq_main_set_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBADAU, ext_seg = 0xBADAU;
    (void)msg_off; (void)msg_seg; (void)dst_reg; (void)data_seg;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    dst_reg = (uint16_t)(0x0182U);
    data_seg = 0x3C00U;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xc)));
    mem_wr16(0x3C00U, 0x0182U, (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * BADA:0017 (phys 0xBADB7..0xBAE85, size=207B)
 * Executive command opcode 307 handler: Main/window acquisition coordinator (eval)
 * ============================================================================ */
uint16_t exec_cmd_307_acq_main_eval(void)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBADAU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)slot_idx; (void)status;
    cur_val = (uint16_t)(0x0U);
L_0024:;
    acc = (uint16_t)(cur_val);
    base_reg = (uint16_t)(acc);
    cnt_reg = (uint16_t)(data_reg);
    if ((int16_t)(cnt_reg) < (int16_t)(0x0U)) { goto L_0039; }
    if ((int16_t)(cmp_lhs) > (int16_t)(cmp_rhs)) { goto L_004d; }
    if ((uint16_t)(base_reg) >= (uint16_t)(0x276U)) { goto L_004d; }
L_0039:;
    dst_reg = (uint16_t)(0x1C42U);
    data_seg = 0x3C00U;
    dst_reg = (uint16_t)((dst_reg) + (cur_val));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0xBADAU, (uint16_t)(0x7ee))) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)((uint8_t)(acc & 0xFFU)));
    cur_val = (uint16_t)((cur_val) + 1U);
    goto L_0024;
L_004d:;
    acc = rom_switch_ram_bank(1U, 0U);
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(0x0U);
L_0060:;
    acc = (uint16_t)(cur_val);
    base_reg = (uint16_t)(acc);
    cnt_reg = (uint16_t)(data_reg);
    if ((int16_t)(cnt_reg) < (int16_t)(0x0U)) { goto L_0075; }
    if ((int16_t)(cmp_lhs) > (int16_t)(cmp_rhs)) { goto L_0098; }
    if ((uint16_t)(base_reg) > (uint16_t)(0x13BU)) { goto L_0098; }
L_0075:;
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBADAU, (uint16_t)(0x7f3))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xBADAU, (uint16_t)(0x7ef))));
    data_reg = (uint16_t)(mem_rd16(0xBADAU, (uint16_t)(0x7f1)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    cur_val = (uint16_t)((cur_val) + 1U);
    goto L_0060;
L_0098:;
    cur_val = (uint16_t)(0x0U);
L_009d:;
    acc = (uint16_t)(cur_val);
    base_reg = (uint16_t)(acc);
    cnt_reg = (uint16_t)(data_reg);
    if ((int16_t)(cnt_reg) < (int16_t)(0x0U)) { goto L_00b2; }
    if ((int16_t)(cmp_lhs) > (int16_t)(cmp_rhs)) { goto L_00d5; }
    if ((uint16_t)(base_reg) > (uint16_t)(0x13BU)) { goto L_00d5; }
L_00b2:;
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBADAU, (uint16_t)(0x7f3))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xBADAU, (uint16_t)(0x7f5))));
    data_reg = (uint16_t)(mem_rd16(0xBADAU, (uint16_t)(0x7f7)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    cur_val = (uint16_t)((cur_val) + 1U);
    goto L_009d;
L_00d5:;
    acc = rom_switch_ram_bank(1U, tmp_val);
    return acc;
}

/* ============================================================================
 * BADA:00E6 (phys 0xBAE86..0xBAEE4, size=95B)
 * Executive command opcode 301 handler: Main/window acquisition coordinator (process)
 * ============================================================================ */
uint16_t exec_cmd_301_acq_main_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t attr_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBADAU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)msg_off; (void)msg_seg; (void)limit_val; (void)tmp_val;
    slot_idx = (uint16_t)(0x0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    attr_val = (uint16_t)(acc);
    status = (uint16_t)(0x0U);
L_0101:;
    if ((int16_t)(status) >= (int16_t)(0x8U)) { goto L_013c; }
    acc = trace_desc_eval(status, frame_bp - 8, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0137; }
    acc = (uint16_t)(status);
    limit_val = (uint16_t)(acc);
    acc = (uint16_t)(attr_val);
    tmp_val = (uint16_t)(acc);
    attr_val = (uint16_t)((attr_val) + 1U);
    acc = exec_cmd_300_acq_state_coord(frame_bp - 0x2a, 0x1130U);
L_0137:;
    status = (uint16_t)((status) + 1U);
    goto L_0101;
L_013c:;
    acc = (uint16_t)(slot_idx);
    return acc;
}

/* ============================================================================
 * BADA:0145 (phys 0xBAEE5..0xBAFB0, size=204B)
 * Main/window acquisition coordinator: copy_buf
 * ============================================================================ */
uint16_t acq_main_copy_buf(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBADAU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    acc = (uint16_t)(trig_id);
    acc = (uint16_t)((acc) - (0x8U));
    slot_idx = (uint16_t)(acc);
    if ((int16_t)(slot_idx) < (int16_t)(0x0U)) { goto L_016e; }
    base_reg = (uint16_t)(acc);
    cnt_reg = (uint16_t)(data_reg);
    if ((int16_t)(cnt_reg) > (int16_t)(0x0U)) { goto L_016e; }
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_0173; }
    if ((uint16_t)(base_reg) <= (uint16_t)(0x276U)) { goto L_0173; }
L_016e:;
    acc = (uint16_t)((acc) - (acc));
    goto L_020b;
L_0173:;
    if ((level_val) != (0x0U)) { goto L_0180; }
    status = (uint16_t)(0x19U);
    goto L_0185;
L_0180:;
    status = (uint16_t)(0x5BU);
L_0185:;
    acc = (uint16_t)(slot_idx);
    base_reg = (uint16_t)(acc);
    cnt_reg = (uint16_t)(data_reg);
    if ((int16_t)(cnt_reg) > (int16_t)(0x0U)) { goto L_019a; }
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_01b5; }
    if ((uint16_t)(base_reg) <= (uint16_t)(0x13BU)) { goto L_01b5; }
L_019a:;
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)((acc) - (0x13BU));
    data_reg = (uint16_t)((data_reg) - (0x0U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBADAU, (uint16_t)(0x7f3))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xBADAU, (uint16_t)(0x7f5))));
    data_reg = (uint16_t)(mem_rd16(0xBADAU, (uint16_t)(0x7f7)));
    goto L_01c7;
L_01b5:;
    acc = (uint16_t)(slot_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBADAU, (uint16_t)(0x7f3))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xBADAU, (uint16_t)(0x7ef))));
    data_reg = (uint16_t)(mem_rd16(0xBADAU, (uint16_t)(0x7f1)));
L_01c7:;
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(data_reg);
    acc = rom_switch_ram_bank(1U, 0U);
    cur_val = (uint16_t)(acc);
    acc = rom_memcpy_words(5U, src_type, chan_idx, limit_val, tmp_val, status);
    acc = rom_switch_ram_bank(1U, cur_val);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg))) != (0x0U)) { goto L_0208; }
    goto L_016e;
L_0208:;
    acc = (uint16_t)(0x1U);
L_020b:;
    return acc;
}

/* ============================================================================
 * BADA:0211 (phys 0xBAFB1..0xBB064, size=180B)
 * Main/window acquisition coordinator: copy_buf
 * ============================================================================ */
uint16_t acq_main_copy_buf_2(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    acc = (uint16_t)(trig_id);
    acc = (uint16_t)((acc) - (0x8U));
    slot_idx = (uint16_t)(acc);
    if ((int16_t)(slot_idx) < (int16_t)(0x0U)) { goto L_023a; }
    base_reg = (uint16_t)(acc);
    cnt_reg = (uint16_t)(data_reg);
    if ((int16_t)(cnt_reg) > (int16_t)(0x0U)) { goto L_023a; }
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_023f; }
    if ((uint16_t)(base_reg) <= (uint16_t)(0x276U)) { goto L_023f; }
L_023a:;
    acc = (uint16_t)((acc) - (acc));
    goto L_02bf;
L_023f:;
    status = (uint16_t)(0x5BU);
    acc = (uint16_t)(slot_idx);
    base_reg = (uint16_t)(acc);
    cnt_reg = (uint16_t)(data_reg);
    if ((int16_t)(cnt_reg) > (int16_t)(0x0U)) { goto L_0259; }
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_0274; }
    if ((uint16_t)(base_reg) <= (uint16_t)(0x13BU)) { goto L_0274; }
L_0259:;
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)((acc) - (0x13BU));
    data_reg = (uint16_t)((data_reg) - (0x0U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBADAU, (uint16_t)(0x7f3))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xBADAU, (uint16_t)(0x7f5))));
    data_reg = (uint16_t)(mem_rd16(0xBADAU, (uint16_t)(0x7f7)));
    goto L_0286;
L_0274:;
    acc = (uint16_t)(slot_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBADAU, (uint16_t)(0x7f3))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xBADAU, (uint16_t)(0x7ef))));
    data_reg = (uint16_t)(mem_rd16(0xBADAU, (uint16_t)(0x7f1)));
L_0286:;
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(data_reg);
    acc = rom_switch_ram_bank(1U, 0U);
    cur_val = (uint16_t)(acc);
    acc = rom_memcpy_words(5U, limit_val, tmp_val, src_type, chan_idx, status);
    acc = rom_switch_ram_bank(1U, cur_val);
    acc = (uint16_t)(0x1U);
L_02bf:;
    return acc;
}

/* ============================================================================
 * BADA:02C5 (phys 0xBB065..0xBB092, size=46B)
 * Main/window acquisition coordinator: eval
 * ============================================================================ */
uint16_t acq_main_eval(uint16_t trig_id, uint16_t src_type)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBADAU;
    (void)trig_id; (void)src_type;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) & 0xFFU));
    status = (uint16_t)((uint8_t)(acc & 0xFFU));
    if ((int16_t)(status) < (int16_t)(0x61U)) { goto L_02e9; }
    if ((int16_t)(status) > (int16_t)(0x7AU)) { goto L_02e9; }
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(status) & 0xFFU));
    acc = (uint16_t)((acc) - (0x20U));
    status = (uint16_t)((uint8_t)(acc & 0xFFU));
L_02e9:;
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(status) & 0xFFU));
    return acc;
}

/* ============================================================================
 * BADA:02F3 (phys 0xBB093..0xBB0AD, size=27B)
 * Main/window acquisition coordinator: get_state
 * ============================================================================ */
uint16_t acq_main_get_state(uint16_t trig_id, uint16_t src_type)
{
    uint16_t acc = 0U;
    acc = (uint16_t)(trig_id);
    acc = (uint16_t)((acc) + (0x1U));
    acc = acq_main_eval(acc, src_type);
    return acc;
}

/* ============================================================================
 * BADA:030E (phys 0xBB0AE..0xBB0BB, size=14B)
 * Main/window acquisition coordinator: get_state
 * ============================================================================ */
uint16_t acq_main_get_state_2(uint16_t trig_id, uint16_t src_type)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBADAU;
    (void)trig_id; (void)src_type;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg))) + 1U));
    return acc;
}

/* ============================================================================
 * BADA:031C (phys 0xBB0BC..0xBB115, size=90B)
 * Main/window acquisition coordinator: process
 * ============================================================================ */
uint16_t acq_main_process(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBADAU;
    (void)src_type; (void)chan_idx; (void)level_val;
    src_reg = (uint16_t)(0xFFFFU);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
L_0335:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg))) == (0x0U)) { goto L_0366; }
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    slot_idx = (uint16_t)((slot_idx) + 1U);
    acc = acq_main_eval(acc, data_reg);
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    trig_id = (uint16_t)((trig_id) + 1U);
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) & 0xFFU));
    if ((acc) == (cnt_reg)) { goto L_0363; }
    acc = (uint16_t)((acc) - (acc));
    goto L_0370;
L_0363:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0335;
L_0366:;
    acc = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg))) + (acc)));
    acc = (uint16_t)(0x1U);
L_0370:;
    return acc;
}

/* ============================================================================
 * BADA:0376 (phys 0xBB116..0xBB1E4, size=207B)
 * Main/window acquisition coordinator: process
 * ============================================================================ */
uint16_t acq_main_process_2(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBADAU, ext_seg = 0xBADAU;
    (void)limit_val; (void)tmp_val;
    status = (uint16_t)(0x0U);
    slot_idx = (uint16_t)(0x20U);
    src_reg = (uint16_t)(0x1U);
    acc = (uint16_t)(trig_id);
    mem_wr8(0x26EAU, 0x0000U, (uint8_t)((uint8_t)(acc & 0xFFU)));
L_0395:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = acq_main_get_state(mem_rd16(data_seg, (uint16_t)(dst_reg)), mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    cur_val = (uint16_t)((uint8_t)(acc & 0xFFU));
    if ((int16_t)(cur_val) < (int16_t)(0x30U)) { goto L_040f; }
    if ((int16_t)(cur_val) > (int16_t)(0x39U)) { goto L_040f; }
    if ((int16_t)(src_reg) >= (int16_t)(0x3U)) { goto L_040f; }
    acc = acq_main_get_state_2(src_type, chan_idx);
    acc = (uint16_t)(src_reg);
    src_reg = (uint16_t)((src_reg) + 1U);
    acc = (uint16_t)((acc) + (mem_rd16(0xBADAU, (uint16_t)(0x7f9))));
    data_reg = (uint16_t)(mem_rd16(0xBADAU, (uint16_t)(0x7fb)));
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    base_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    ext_seg = mem_rd16(data_seg, (uint16_t)((dst_reg) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(ext_seg, (uint16_t)(base_reg))) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)((uint8_t)(acc & 0xFFU)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(data_reg);
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(base_reg))) & 0xFFU));
    dst_reg = (uint16_t)(acc);
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBADAU, (uint16_t)(0x7fd))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (dst_reg));
    acc = (uint16_t)((acc) - (0x30U));
    status = (uint16_t)(acc);
    goto L_0395;
L_040f:;
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBADAU, (uint16_t)(0x7f9))));
    data_seg = (uint16_t)(mem_rd16(0xBADAU, (uint16_t)(0x7fb)));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    if ((trig_id) != (0x4DU)) { goto L_0429; }
    slot_idx = (uint16_t)(0x8U);
L_0429:;
    if ((int16_t)(status) < (int16_t)(0x1U)) { goto L_043c; }
    acc = (uint16_t)(status);
    if ((int16_t)(acc) > (int16_t)(slot_idx)) { goto L_043c; }
    acc = (uint16_t)(0x5U);
    goto L_043f;
L_043c:;
    acc = (uint16_t)(0xAU);
L_043f:;
    return acc;
}

/* ============================================================================
 * BADA:0445 (phys 0xBB1E5..0xBB30F, size=299B)
 * Main/window acquisition coordinator: coord
 * ============================================================================ */
uint16_t acq_main_coord(uint16_t trig_id, uint16_t src_type)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBADAU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    status = (uint16_t)(0xAU);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = acq_main_eval(mem_rd16(data_seg, (uint16_t)(dst_reg)), mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    slot_idx = (uint16_t)((uint8_t)(acc & 0xFFU));
    if ((slot_idx) != (0x41U)) { goto L_04a2; }
    acc = acq_main_process(0x8B2U, 0xBADAU, trig_id, src_type);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_048a; }
    status = (uint16_t)(0x0U);
    goto L_0559;
L_048a:;
    acc = (uint16_t)(0x41U);
L_0493:;
    acc = acq_main_process_2(acc, 0U, 0U);
    status = (uint16_t)(acc);
    goto L_0559;
L_04a2:;
    if ((slot_idx) == (0x4DU)) { goto L_04ba; }
    if ((slot_idx) == (0x43U)) { goto L_04ba; }
    if ((slot_idx) == (0x42U)) { goto L_04ba; }
    if ((slot_idx) != (0x44U)) { goto L_04c6; }
L_04ba:;
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(slot_idx) & 0xFFU));
    goto L_0493;
L_04c6:;
    if ((slot_idx) != (0x20U)) { goto L_0534; }
    acc = acq_main_get_state_2(trig_id, src_type);
    acc = acq_main_process(0x8B6U, 0xBADAU, trig_id, src_type);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_04f8; }
    status = (uint16_t)(0x8U);
    goto L_0559;
L_04f8:;
    acc = acq_main_process(0x8BBU, 0xBADAU, trig_id, src_type);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0516; }
    status = (uint16_t)(0x7U);
    goto L_0559;
L_0516:;
    acc = acq_main_process(0x8BEU, 0xBADAU, trig_id, src_type);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0559; }
    status = (uint16_t)(0x9U);
    goto L_0559;
L_0534:;
    if ((slot_idx) != (0x28U)) { goto L_0541; }
    status = (uint16_t)(0x3U);
    goto L_0559;
L_0541:;
    if ((slot_idx) != (0x29U)) { goto L_054e; }
    status = (uint16_t)(0x4U);
    goto L_0559;
L_054e:;
    if ((slot_idx) != (0x0U)) { goto L_0559; }
    status = (uint16_t)(0x6U);
L_0559:;
    acc = acq_main_get_state_2(trig_id, src_type);
    acc = (uint16_t)(status);
    return acc;
}

/* ============================================================================
 * BADA:0570 (phys 0xBB310..0xBB414, size=261B)
 * Main/window acquisition coordinator: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t acq_main_dispatch(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBADAU, ext_seg = 0xBADAU;
    (void)chan_idx; (void)level_val; (void)data_reg; (void)src_reg; (void)ext_seg;
    slot_idx = (uint16_t)(0x0U);
    cur_val = (uint16_t)(0x0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x31), (uint8_t)(0x1U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 3), (uint8_t)(0x0U));
L_0590:;
    acc = acq_main_coord(trig_id, src_type);
    status = (uint16_t)(acc);
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)((acc) - 1U);
    if ((uint16_t)(acc) > (uint16_t)(0xAU)) { goto L_061c; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_05c9;
    case 1U: goto L_05ce;
    case 2U: goto L_05dc;
    case 3U: goto L_05f4;
    case 4U: goto L_05c9;
    case 5U: goto L_05c9;
    case 6U: goto L_061c;
    case 7U: goto L_05d7;
    case 8U: goto L_061c;
    case 9U: goto L_060c;
    case 10U: goto L_0615;
    default: break;
    }
L_05c9:;
    cur_val = (uint16_t)((cur_val) + 1U);
    goto L_061c;
L_05ce:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x31), (uint8_t)(0x0U));
    goto L_061c;
L_05d7:;
    cur_val = (uint16_t)((cur_val) - 1U);
    goto L_061c;
L_05dc:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg + 0x31))) != (0x0U)) { goto L_05eb; }
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x31), (uint8_t)(0x4U));
    goto L_061c;
L_05eb:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x31), (uint8_t)(0x2U));
    goto L_061c;
L_05f4:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg + 0x31))) != (0x0U)) { goto L_0603; }
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x31), (uint8_t)(0x5U));
    goto L_061c;
L_0603:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x31), (uint8_t)(0x3U));
    goto L_061c;
L_060c:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 3), (uint8_t)(0x0U));
    goto L_061c;
L_0615:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 3), (uint8_t)(0x1U));
L_061c:;
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBADAU, (uint16_t)(0x7ff))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (slot_idx));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0xBADAU, (uint16_t)(dst_reg + 0x822))) & 0xFFU));
    slot_idx = (uint16_t)(acc);
    if ((slot_idx) == (0xFFFEU)) { goto L_0641; }
    if ((slot_idx) == (0xFFFFU)) { goto L_0641; }
    goto L_0590;
L_0641:;
    if ((cur_val) != (0x0U)) { goto L_064d; }
    if ((slot_idx) != (0xFFFEU)) { goto L_0651; }
L_064d:;
    acc = (uint16_t)((acc) - (acc));
    goto L_066f;
L_0651:;
    src_reg = (uint16_t)(0x0000U);
    ext_seg = 0x26EAU;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0x26EAU, 0x0000U)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)((uint8_t)(acc & 0xFFU)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0x26EAU, 0x0001U)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 1), (uint8_t)((uint8_t)(acc & 0xFFU)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0x26EAU, 0x0002U)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 2), (uint8_t)((uint8_t)(acc & 0xFFU)));
    acc = (uint16_t)(0x1U);
L_066f:;
    return acc;
}

/* ============================================================================
 * BADA:0675 (phys 0xBB415..0xBB585, size=369B)
 * Main/window acquisition coordinator: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t acq_main_fpu_calc(uint16_t trig_id, uint16_t src_type)
{
    uint16_t attr_val = 0U;
    uint16_t cfg_word = 0U;
    uint16_t cur_val = 0U;
    uint16_t entry_id = 0U;
    uint16_t flags = 0U;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBADAU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)trig_id; (void)src_type; (void)attr_val; (void)cfg_word; (void)cur_val; (void)entry_id; (void)flags; (void)fp_offset; (void)fp_scale; (void)fp_val; (void)limit_val; (void)mode_val; (void)rec_off; (void)rec_seg; (void)slot_idx; (void)step_cnt; (void)fp_acc; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = (uint16_t)((acc) + (0xFFFFU));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1c)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1e)));
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(data_reg);
    acc = acq_main_dispatch(frame_bp - 6, 0x1130U, frame_bp - 0xbe, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_06c5; }
    acc = rom_report_instrument_error(5U, 0x9DU, acc, 0U, acc, 0xFFFFU);
    goto L_07e0;
L_06c5:;
    if ((range_lo) != (0x1U)) { goto L_0721; }
    rec_seg = (uint16_t)(0x1U);
    flags = (uint16_t)(0x0U);
    fp_acc = (double)(int16_t)(mem_rd16(0xBADAU, (uint16_t)(0x801)));
    fp_offset = ((double)(int16_t)(mem_rd16(0xBADAU, (uint16_t)(0x801))));
    step_cnt = (uint16_t)(0x1U);
    rec_off = (uint16_t)(0x0U);
    attr_val = (uint16_t)(0x0U);
    limit_val = (uint16_t)(0x3U);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xBADAU, (uint16_t)(0x803)));
    fp_scale = (mem_fpu_rd64_bits(mem_rd64(0xBADAU, (uint16_t)(0x803))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xBADAU, (uint16_t)(0x80b)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(0xBADAU, (uint16_t)(0x80b))));
    acc = param_horiz_cfg_get(0U, 0x4U, frame_bp - 0xb6, 0x1130U);
L_0721:;
    acc = meas_desc_get_record(0x3E7U, frame_bp - 0x124, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x124);
    data_reg = (uint16_t)(0x1130U);
    cfg_word = (uint16_t)(acc);
    entry_id = (uint16_t)(data_reg);
    acc = acq_state_copy_buf(status, status, frame_bp - 0xbe, 0x1130U, acc, data_reg);
    tmp_val = (uint16_t)(0x0U);
L_075c:;
    if ((int16_t)(tmp_val) >= (int16_t)(0x6U)) { goto L_0776; }
    dst_reg = (uint16_t)(tmp_val);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (frame_bp));
    data_seg = (uint16_t)(0x1130U);
    mem_wr16(data_seg, (uint16_t)(dst_reg - 0x8c), (uint16_t)(0xFFFFU));
    tmp_val = (uint16_t)((tmp_val) + 1U);
    goto L_075c;
L_0776:;
    tmp_val = (uint16_t)(0x0U);
L_077b:;
    if ((int16_t)(tmp_val) >= (int16_t)(0x7U)) { goto L_07b8; }
    acc = (uint16_t)(tmp_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBADAU, (uint16_t)(0x7fd))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(0x1130U);
    dst_reg = (uint16_t)((dst_reg) + (cnt_reg));
    src_reg = (uint16_t)(tmp_val);
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(mem_rd16(0xBADAU, (uint16_t)(src_reg + 0x814)));
    mem_wr16(data_seg, (uint16_t)(dst_reg - 0x80), (uint16_t)(acc));
    acc = (uint16_t)(tmp_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBADAU, (uint16_t)(0x7fd))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (frame_bp));
    data_seg = (uint16_t)(0x1130U);
    fp_acc = 0.0;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg - 0x7e), (0.0));
    tmp_val = (uint16_t)((tmp_val) + 1U);
    goto L_077b;
L_07b8:;
    fp_acc = 0.0;
    mode_val = (uint16_t)(int16_t)(0.0);
    dst_reg = (uint16_t)(0x1C42U);
    data_seg = 0x3C00U;
    dst_reg = (uint16_t)((dst_reg) + (status));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0xBADAU, (uint16_t)(0x813))) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)((uint8_t)(acc & 0xFFU)));
    acc = acq_main_copy_buf_2(status, frame_bp - 0xbe, 0x1130U);
L_07e0:;
    return acc;
}

/* ============================================================================
 * BB67:0000 (phys 0xBB670..0xBB6E6, size=119B)
 * Parameter DB Class 21 (acq_ctrl) GET handler
 * ============================================================================ */
uint16_t param_acq_ctrl_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBB67U, ext_seg = 0xBB67U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    acc = acq_unit_eval(attr_id, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0071; }
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) > (uint16_t)(0x3U)) { goto L_0071; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0035;
    case 1U: goto L_0042;
    case 2U: goto L_004d;
    case 3U: goto L_0059;
    default: break;
    }
L_0035:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
L_003e:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_0071;
L_0042:;
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)((acc) + (0x2U));
    goto L_0062;
L_004d:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xc)));
    goto L_003e;
L_0059:;
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)((acc) + (0xEU));
L_0062:;
    acc = rom_str_copy(3U, val_off, val_seg, acc);
L_0071:;
    return acc;
}

/* ============================================================================
 * BB67:0077 (phys 0xBB6E7..0xBB752, size=108B)
 * Parameter DB Class 21 (acq_ctrl) SET handler
 * ============================================================================ */
uint16_t param_acq_ctrl_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBB67U, ext_seg = 0xBB67U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    acc = acq_unit_eval(attr_id, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_00dd; }
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) > (uint16_t)(0x2U)) { goto L_00dd; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_00aa;
    case 1U: goto L_00b7;
    case 2U: goto L_00d1;
    default: break;
    }
L_00aa:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_00dd;
L_00b7:;
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)((acc) + (0x2U));
    acc = rom_str_copy(4U, acc, status, val_off, val_seg);
    goto L_00dd;
L_00d1:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(acc));
L_00dd:;
    return acc;
}

/* ============================================================================
 * BB67:00E3 (phys 0xBB753..0xBB7FB, size=169B)
 * Acquisition units class (Class 21): process
 * ============================================================================ */
uint16_t acq_unit_process(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBB67U, ext_seg = 0xBB67U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)level_val; (void)slope;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    src_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = param_acq_ctrl_set(0xBU, trig_id, src_type, chan_idx);
    acc = (uint16_t)(trig_id);
    if ((acc) == (0x1U)) { goto L_0117; }
    if ((acc) == (0x2U)) { goto L_0148; }
    src_reg = (uint16_t)(0xFFFFU);
    goto L_016b;
L_0117:;
    acc = acq_unit_eval(src_reg, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0145; }
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)((acc) + (0x2U));
    acc = rom_sub_F98B_0050(4U, acc, status, src_type, chan_idx);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_016b; }
L_0145:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0117;
L_0148:;
    acc = acq_unit_eval(src_reg, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0168; }
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    if ((acc) == (mem_rd16(ext_seg, (uint16_t)(base_reg)))) { goto L_016b; }
L_0168:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0148;
L_016b:;
    if ((src_reg) != (0xBU)) { goto L_017c; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    acc = (uint16_t)(0xFFFFU);
    goto L_0186;
L_017c:;
    acc = (uint16_t)(src_reg);
    acc = (uint16_t)((acc) + 1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = (uint16_t)(src_reg);
L_0186:;
    return acc;
}

/* ============================================================================
 * BB67:018C (phys 0xBB7FC..0xBB843, size=72B)
 * Acquisition units class (Class 21): eval
 * ============================================================================ */
uint16_t acq_unit_eval(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx)
{
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBB67U, ext_seg = 0xBB67U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)src_type; (void)chan_idx; (void)base_reg; (void)ext_seg;
    src_reg = (uint16_t)(trig_id);
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_019d; }
    if ((int16_t)(src_reg) <= (int16_t)(0xBU)) { goto L_01a1; }
L_019d:;
    acc = (uint16_t)((acc) - (acc));
    goto L_01d0;
L_01a1:;
    if ((src_reg) != (0xBU)) { goto L_01b2; }
    acc = (uint16_t)(mem_rd16(0xBB67U, (uint16_t)(0x1fe)));
    data_reg = (uint16_t)(mem_rd16(0xBB67U, (uint16_t)(0x200)));
    goto L_01c5;
L_01b2:;
    base_reg = (uint16_t)(0x0000U);
    ext_seg = 0x26EBU;
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBB67U, (uint16_t)(0x206))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0x26EBU, 0x0000U)));
    data_reg = (uint16_t)(mem_rd16(0x26EBU, 0x0002U));
L_01c5:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
    acc = (uint16_t)(0x1U);
L_01d0:;
    return acc;
}

/* ============================================================================
 * BB67:01D4 (phys 0xBB844..0xBB86C, size=41B)
 * Acquisition units class (Class 21): set_state
 * ============================================================================ */
uint16_t acq_unit_set_state(void)
{
    uint16_t acc = 0U, data_reg = 0U;
    mem_wr16(0x26EBU, 0x0000U, (uint16_t)(0x20CU));
    mem_wr16(0x26EBU, 0x0002U, (uint16_t)(0xBB67U));
    acc = (uint16_t)(mem_rd16(0xBB67U, (uint16_t)(0x208)));
    data_reg = (uint16_t)(mem_rd16(0xBB67U, (uint16_t)(0x20a)));
    mem_wr16(0x26EBU, 0x0004U, (uint16_t)(acc));
    mem_wr16(0x26EBU, 0x0006U, (uint16_t)(data_reg));
    return acc;
}

/* ============================================================================
 * BB96:0000 (phys 0xBB960..0xBBC73, size=788B)
 * Parameter DB Class 22 (timebase) GET handler
 * ============================================================================ */
uint16_t param_timebase_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBB96U, ext_seg = 0xBB96U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)obj_id; (void)val_off; (void)val_seg; (void)limit_val;
    mem_wr8(0x1130U, (uint16_t)(frame_bp + 3), (uint8_t)((mem_rd8(0x1130U, (uint16_t)(frame_bp + 3))) + ((uint8_t)((data_reg >> 8) & 0xFFU))));
    goto L_030e;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_004a;
    case 1U: goto L_00b3;
    case 2U: goto L_00d7;
    case 3U: goto L_01e2;
    case 4U: goto L_006c;
    case 5U: goto L_00fb;
    case 6U: goto L_0103;
    case 7U: goto L_016e;
    case 8U: goto L_0192;
    case 9U: goto L_01ea;
    case 10U: goto L_0127;
    case 11U: goto L_01b6;
    case 12U: goto L_01be;
    case 13U: goto L_0053;
    case 14U: goto L_01f2;
    case 15U: goto L_030e;
    case 16U: goto L_030e;
    case 17U: goto L_0061;
    case 18U: goto L_0296;
    case 19U: goto L_01fa;
    case 20U: goto L_0238;
    case 21U: goto L_0267;
    case 22U: goto L_022e;
    default: break;
    }
L_004a:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(attr_id);
    goto L_030c;
L_0053:;
    base_reg = (uint16_t)(0x00F2U);
    ext_seg = 0x26EDU;
L_0058:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    goto L_030c;
L_0061:;
    acc = timebase_process_3();
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    goto L_030c;
L_006c:;
    slot_idx = (uint16_t)(0x0U);
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_0073:;
    if ((int16_t)(src_reg) >= (int16_t)(0x8U)) { goto L_00a3; }
    acc = timebase_eval(src_reg, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_00a0; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 8))) == (0x0U)) { goto L_00a0; }
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    acc = (uint16_t)((acc) - (mem_rd16(ext_seg, (uint16_t)(base_reg + 4))));
    slot_idx = (uint16_t)((slot_idx) + (acc));
L_00a0:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0073;
L_00a3:;
    acc = (uint16_t)(slot_idx);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    dst_reg = (uint16_t)(0x00F4U);
    data_seg = 0x26EDU;
    goto L_030c;
L_00b3:;
    acc = timebase_eval(attr_id, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_00ca; }
    goto L_030e;
L_00ca:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg + 2)));
    goto L_030c;
L_00d7:;
    acc = timebase_eval(attr_id, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_00ee; }
    goto L_030e;
L_00ee:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg + 4)));
    goto L_030c;
L_00fb:;
    base_reg = (uint16_t)(0x00FAU);
    ext_seg = 0x26EDU;
    goto L_0058;
L_0103:;
    acc = timebase_eval(attr_id, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_011a; }
    goto L_030e;
L_011a:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg + 8)));
    goto L_030c;
L_0127:;
    slot_idx = (uint16_t)(0x0U);
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_012e:;
    if ((int16_t)(src_reg) >= (int16_t)(0x8U)) { goto L_015e; }
    acc = timebase_eval(src_reg, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_015b; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10))) == (0x0U)) { goto L_015b; }
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)));
    acc = (uint16_t)((acc) - (mem_rd16(ext_seg, (uint16_t)(base_reg + 0xc))));
    slot_idx = (uint16_t)((slot_idx) + (acc));
L_015b:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_012e;
L_015e:;
    acc = (uint16_t)(slot_idx);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    dst_reg = (uint16_t)(0x00F6U);
    data_seg = 0x26EDU;
    goto L_030c;
L_016e:;
    acc = timebase_eval(attr_id, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0185; }
    goto L_030e;
L_0185:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg + 0xa)));
    goto L_030c;
L_0192:;
    acc = timebase_eval(attr_id, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_01a9; }
    goto L_030e;
L_01a9:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg + 0xc)));
    goto L_030c;
L_01b6:;
    base_reg = (uint16_t)(0x0102U);
    ext_seg = 0x26EDU;
    goto L_0058;
L_01be:;
    acc = timebase_eval(attr_id, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_01d5; }
    goto L_030e;
L_01d5:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg + 0x10)));
    goto L_030c;
L_01e2:;
    base_reg = (uint16_t)(0x00FCU);
    ext_seg = 0x26EDU;
    goto L_0058;
L_01ea:;
    base_reg = (uint16_t)(0x00FEU);
    ext_seg = 0x26EDU;
    goto L_0058;
L_01f2:;
    base_reg = (uint16_t)(0x0100U);
    ext_seg = 0x26EDU;
    goto L_0058;
L_01fa:;
    slot_idx = (uint16_t)(0x0U);
    limit_val = (uint16_t)(0x0U);
    acc = param_db_dispatch(0x8U, 0x1U, frame_bp - 0xc, 0x1130U, frame_bp - 6, 0x1130U);
    src_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_022e; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    goto L_030e;
L_022e:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x1U));
    goto L_030e;
L_0238:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_0241:;
    if ((int16_t)(src_reg) < (int16_t)(0x8U)) { goto L_0249; }
    goto L_030e;
L_0249:;
    acc = timebase_eval(src_reg, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0264; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 8))) != (0x0U)) { goto L_022e; }
L_0264:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0241;
L_0267:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_0270:;
    if ((int16_t)(src_reg) < (int16_t)(0x8U)) { goto L_0278; }
    goto L_030e;
L_0278:;
    acc = timebase_eval(src_reg, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0293; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10))) != (0x0U)) { goto L_022e; }
L_0293:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0270;
L_0296:;
    acc = (uint16_t)((acc) - (acc));
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(acc);
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_02a3:;
    if ((int16_t)(src_reg) >= (int16_t)(0x8U)) { goto L_02ff; }
    acc = timebase_eval(src_reg, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_02fc; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 8))) == (0x0U)) { goto L_02db; }
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    acc = (uint16_t)((acc) - (mem_rd16(ext_seg, (uint16_t)(base_reg + 4))));
    cur_val = (uint16_t)((cur_val) + (acc));
    acc = (uint16_t)(cur_val);
    if ((int16_t)(acc) <= (int16_t)(slot_idx)) { goto L_02db; }
    slot_idx = (uint16_t)(acc);
L_02db:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10))) == (0x0U)) { goto L_02fc; }
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)));
    acc = (uint16_t)((acc) - (mem_rd16(ext_seg, (uint16_t)(base_reg + 0xc))));
    tmp_val = (uint16_t)((tmp_val) + (acc));
    acc = (uint16_t)(tmp_val);
    if ((int16_t)(acc) <= (int16_t)(slot_idx)) { goto L_02fc; }
    slot_idx = (uint16_t)(acc);
L_02fc:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_02a3;
L_02ff:;
    acc = (uint16_t)(slot_idx);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    dst_reg = (uint16_t)(0x00F8U);
    data_seg = 0x26EDU;
L_030c:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
L_030e:;
    return acc;
}

/* ============================================================================
 * BB96:0314 (phys 0xBBC74..0xBC104, size=1169B)
 * Parameter DB Class 22 (timebase) SET handler
 * ============================================================================ */
uint16_t param_timebase_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t cur_val = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, stack_sp = 0U, data_seg = 0xBB96U, ext_seg = 0xBB96U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)val_off; (void)val_seg; (void)tmp_val;
    tmp_val = (uint16_t)(0x1U);
    acc = (uint16_t)(obj_id);
    acc = (uint16_t)((acc) - 1U);
    if ((uint16_t)(acc) <= (uint16_t)(0x16U)) { goto L_032d; }
    goto L_079f;
L_032d:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0563;
    case 1U: goto L_05b4;
    case 2U: goto L_06e0;
    case 3U: goto L_079f;
    case 4U: goto L_079f;
    case 5U: goto L_058e;
    case 6U: goto L_062f;
    case 7U: goto L_0680;
    case 8U: goto L_0719;
    case 9U: goto L_079f;
    case 10U: goto L_079f;
    case 11U: goto L_065a;
    case 12U: goto L_0364;
    case 13U: goto L_074f;
    case 14U: goto L_079f;
    case 15U: goto L_079f;
    case 16U: goto L_079f;
    case 17U: goto L_079f;
    case 18U: goto L_079f;
    case 19U: goto L_079f;
    case 20U: goto L_079f;
    case 21U: goto L_079f;
    case 22U: goto L_0733;
    default: break;
    }
L_0364:;
    acc = timebase_process_4();
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0370; }
    goto L_079f;
L_0370:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    cur_val = (uint16_t)(acc);
    if ((cur_val) == (0x0U)) { goto L_0381; }
    goto L_04be;
L_0381:;
    acc = (uint16_t)((acc) - (acc));
    mem_wr16(0x26EDU, 0x0102U, (uint16_t)(acc));
    mem_wr16(0x26EDU, 0x00FAU, (uint16_t)(acc));
    if ((mem_rd16(0x26EDU, 0x0100U)) != (0x0U)) { goto L_039e; }
    goto L_0446;
L_039e:;
    acc = wfm_attr_eval_4();
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_03aa; }
    goto L_0446;
L_03aa:;
    acc = call_bank1_api(0xD035U, 0x0000U, 0U, 0U, 0U, 0U); /* tbc_stop_and_sync */
    acc = trace_desc_coord_5();
L_03b4:;
    acc = (uint16_t)(0x4U);
    acc = (uint16_t)(stack_sp);
    acc = (uint16_t)((acc) + (0x8U));
    acc = rom_memcpy_ds(5U, acc, 0x1130U, mem_rd16(0xBB96U, (uint16_t)(0xc7c)), mem_rd16(0xBB96U, (uint16_t)(0xc7e)), acc);
    acc = rom_ipc_recv(3U, mem_rd16(0x2878U, 0x0008U), acc, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_03b4; }
    mem_wr16(0x2878U, 0x000AU, (uint16_t)(0x1U));
    acc = rom_ipc_send(5U, 0xF00DU, mem_rd16(0xBB96U, (uint16_t)(0xc84)), mem_rd16(0xBB96U, (uint16_t)(0xc86)), 0x2U, 0x1U);
    acc = rom_sub_F5F3_0F3C(5U, mem_rd16(0x2878U, 0x0008U), mem_rd16(0xBB96U, (uint16_t)(0xc7c)), mem_rd16(0xBB96U, (uint16_t)(0xc7e)), 0x4U, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_043e; }
    mem_wr16(0x2878U, 0x000AU, (uint16_t)(0x0U));
L_043e:;
    cur_val = (uint16_t)(0x1U);
    goto L_04db;
L_0446:;
    acc = trace_desc_coord_3(0U);
    acc = trace_desc_coord_3(0x1U);
    if ((mem_rd16(0x26EDU, 0x0100U)) == (0x0U)) { goto L_04db; }
    mem_wr16(0x26EDU, 0x00EEU, (uint16_t)(0x55U));
    src_reg = (uint16_t)(0x0010U);
    ext_seg = 0x264BU;
    dst_reg = (uint16_t)(0x00F0U);
    data_seg = 0x26EDU;
    acc = (uint16_t)(mem_rd16(0x264BU, 0x0010U));
    mem_wr16(0x26EDU, 0x00F0U, (uint16_t)(acc));
    acc = rom_ipc_send(5U, 0xF00DU, mem_rd16(0xBB96U, (uint16_t)(0xc7c)), mem_rd16(0xBB96U, (uint16_t)(0xc7e)), 0x4U, 0U);
    acc = rom_sub_F5F3_0F3C(5U, mem_rd16(0x264BU, 0x0010U), mem_rd16(0xBB96U, (uint16_t)(0xc7c)), mem_rd16(0xBB96U, (uint16_t)(0xc7e)), 0x4U, 0U);
    goto L_043e;
L_04be:;
    if ((cur_val) != (0x2U)) { goto L_04db; }
    acc = (uint16_t)((acc) - (acc));
    mem_wr16(0x26EDU, 0x0100U, (uint16_t)(acc));
    mem_wr16(0x26EDU, 0x00FEU, (uint16_t)(acc));
    mem_wr16(0x26EDU, 0x00FCU, (uint16_t)(acc));
L_04db:;
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x264BU, 0x0018U), 0x1U);
    dst_reg = (uint16_t)(0x00F2U);
    data_seg = 0x26EDU;
    acc = (uint16_t)(cur_val);
    mem_wr16(0x26EDU, 0x00F2U, (uint16_t)(acc));
    if ((cur_val) != (0x1U)) { goto L_0512; }
    goto L_0530;
L_0512:;
    if ((cur_val) == (0x2U)) { goto L_051e; }
    if ((cur_val) != (0x0U)) { goto L_053c; }
L_051e:;
L_0530:;
    acc = rom_ipc_send(1U, 0xF00DU);
L_053c:;
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x264BU, 0x0018U));
L_054b:;
    acc = param_acq_display_set(0x23U, 0x3U, frame_bp - 0xa, 0x1130U);
L_055d:;
    goto L_079f;
L_0563:;
    acc = timebase_eval(attr_id, frame_bp - 6, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_057a; }
    goto L_079f;
L_057a:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(0x0U));
    goto L_079f;
L_058e:;
    acc = timebase_eval(attr_id, frame_bp - 6, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_05a5; }
    goto L_079f;
L_05a5:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(acc));
    goto L_079f;
L_05b4:;
    acc = timebase_eval(attr_id, frame_bp - 6, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_05cb; }
    goto L_079f;
L_05cb:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    if ((int16_t)(acc) < (int16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)))) { goto L_05dd; }
    goto L_079f;
L_05dd:;
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 4))) + 1U));
    acc = (uint16_t)(mem_rd16(0x26EDU, 0x00FCU));
    if ((acc) == (0x1U)) { goto L_05ef; }
    goto L_054b;
L_05ef:;
    acc = param_timebase_get(0U, 0x4U, frame_bp - 2, 0x1130U);
    if ((status) == (0x0U)) { goto L_060c; }
    goto L_054b;
L_060c:;
    dst_reg = (uint16_t)(0x00FAU);
    data_seg = 0x26EDU;
L_0611:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x1U));
    mem_wr16(0x26EDU, 0x0104U, (uint16_t)(0x0U));
    acc = timebase_process_5();
    mem_wr16(0x26EDU, 0x0104U, (uint16_t)(0x1U));
    goto L_054b;
L_062f:;
    acc = timebase_eval(attr_id, frame_bp - 6, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0646; }
    goto L_079f;
L_0646:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(0x0U));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(acc));
    goto L_079f;
L_065a:;
    acc = timebase_eval(attr_id, frame_bp - 6, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0671; }
    goto L_079f;
L_0671:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(acc));
    goto L_079f;
L_0680:;
    acc = timebase_eval(attr_id, frame_bp - 6, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0697; }
    goto L_079f;
L_0697:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    if ((int16_t)(acc) < (int16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xa)))) { goto L_06a9; }
    goto L_079f;
L_06a9:;
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc))) + 1U));
    acc = (uint16_t)(mem_rd16(0x26EDU, 0x00FEU));
    if ((acc) == (0x1U)) { goto L_06bb; }
    goto L_054b;
L_06bb:;
    acc = param_timebase_get(0U, 0xAU, frame_bp - 2, 0x1130U);
    if ((status) == (0x0U)) { goto L_06d8; }
    goto L_054b;
L_06d8:;
    dst_reg = (uint16_t)(0x0102U);
    data_seg = 0x26EDU;
    goto L_0611;
L_06e0:;
    acc = (uint16_t)((acc) - (acc));
    mem_wr16(0x26EDU, 0x0100U, (uint16_t)(acc));
    mem_wr16(0x26EDU, 0x00FEU, (uint16_t)(acc));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x00FCU);
    data_seg = 0x26EDU;
L_06f8:;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
L_06fb:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    if ((acc) == (0x1U)) { goto L_0705; }
    goto L_079f;
L_0705:;
    acc = param_timebase_set(0U, 0xDU, 0xCA6U, 0xBB96U);
    goto L_055d;
L_0719:;
    acc = (uint16_t)((acc) - (acc));
    mem_wr16(0x26EDU, 0x0100U, (uint16_t)(acc));
    mem_wr16(0x26EDU, 0x00FCU, (uint16_t)(acc));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x00FEU);
    data_seg = 0x26EDU;
    goto L_06f8;
L_0733:;
    mem_wr16(0x26EDU, 0x0100U, (uint16_t)(0x0U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    mem_wr16(0x26EDU, 0x00FEU, (uint16_t)(acc));
    dst_reg = (uint16_t)(0x00FCU);
    data_seg = 0x26EDU;
    goto L_06fb;
L_074f:;
    acc = (uint16_t)((acc) - (acc));
    mem_wr16(0x26EDU, 0x00FEU, (uint16_t)(acc));
    mem_wr16(0x26EDU, 0x00FCU, (uint16_t)(acc));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x0100U);
    data_seg = 0x26EDU;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(0x26EDU, 0x0100U, (uint16_t)(acc));
    if ((acc) != (0x1U)) { goto L_079f; }
    acc = param_timebase_set(0U, 0xDU, 0xCA6U, 0xBB96U);
    acc = rom_sub_E29D_0000(7U, 0x1C2U, acc, 0U, acc, acc, 0xFFFFU, 0xF000U);
L_079f:;
    return acc;
}

/* ============================================================================
 * BB96:07A5 (phys 0xBC105..0xBC14E, size=74B)
 * Timebase parameter class (Class 22): eval
 * ============================================================================ */
uint16_t timebase_eval(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx)
{
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBB96U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)src_type; (void)chan_idx;
    src_reg = (uint16_t)(trig_id);
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_07e9; }
    if ((int16_t)(src_reg) > (int16_t)(0x8U)) { goto L_07e9; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBB96U, (uint16_t)(0xc9c))));
    data_seg = (uint16_t)(mem_rd16(0xBB96U, (uint16_t)(0xc9e)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0x1U)) { goto L_07e9; }
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBB96U, (uint16_t)(0xca4))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xBB96U, (uint16_t)(0xca0))));
    data_reg = (uint16_t)(mem_rd16(0xBB96U, (uint16_t)(0xca2)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
    acc = (uint16_t)(0x1U);
    goto L_07eb;
L_07e9:;
    acc = (uint16_t)((acc) - (acc));
L_07eb:;
    return acc;
}

/* ============================================================================
 * BB96:07EF (phys 0xBC14F..0xBC1D6, size=136B)
 * Timebase parameter class (Class 22): process
 * ============================================================================ */
uint16_t timebase_process(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope)
{
    uint16_t slot_idx = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, stack_sp = 0U, data_seg = 0xBB96U, ext_seg = 0xBB96U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)src_type; (void)chan_idx; (void)level_val; (void)slope; (void)stack_sp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    src_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((int16_t)(src_reg) >= (int16_t)(0x8U)) { goto L_0867; }
    acc = timebase_eval(src_reg, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    acc = (uint16_t)(trig_id);
    base_reg = (uint16_t)(0x827U);
    cnt_reg = (uint16_t)(0x3U);
L_081c:;
    base_reg = (uint16_t)((base_reg) + 1U);
    base_reg = (uint16_t)((base_reg) + 1U);
    cmp_lhs = (uint16_t)(acc); cmp_rhs = (uint16_t)(mem_rd16(0xBB96U, (uint16_t)(base_reg)));
    if (--cnt_reg != 0U) { goto L_081c; }
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0867; }
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg))) + ((uint8_t)(acc & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(src_reg))) + ((uint8_t)(cnt_reg & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg))) + ((uint8_t)((base_reg >> 8) & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(base_reg + dst_reg + 8), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + dst_reg + 8))) | ((uint8_t)(data_reg & 0xFFU))));
    stack_sp = (uint16_t)(ext_seg);
    slot_idx = (uint16_t)((slot_idx) | ((uint8_t)(acc & 0xFFU)));
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
L_0840:;
    cmp_lhs = (uint16_t)(acc); cmp_rhs = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    acc = (uint16_t)(src_reg);
    acc = (uint16_t)((acc) + 1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = (uint16_t)(src_reg);
    goto L_0871;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    goto L_0840;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10)));
    goto L_0840;
L_0867:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    acc = (uint16_t)(0xFFFFU);
L_0871:;
    return acc;
}

/* ============================================================================
 * BB96:0877 (phys 0xBC1D7..0xBC25C, size=134B)
 * Timebase parameter class (Class 22): process
 * ============================================================================ */
uint16_t timebase_process_2(uint16_t trig_id, uint16_t src_type)
{
    uint16_t slot_idx = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBB96U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    src_reg = (uint16_t)(trig_id);
    slot_idx = (uint16_t)(0xFFFFU);
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_08f4; }
    if ((int16_t)(src_reg) >= (int16_t)(0x8U)) { goto L_08f4; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBB96U, (uint16_t)(0xc9c))));
    data_seg = (uint16_t)(mem_rd16(0xBB96U, (uint16_t)(0xc9e)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) == (src_type)) { goto L_08f4; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBB96U, (uint16_t)(0xc9c))));
    acc = (uint16_t)(src_type);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    slot_idx = (uint16_t)(0x1U);
    if ((src_type) != (0x1U)) { goto L_08f4; }
    acc = timebase_eval(src_reg, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_08f4; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(src_reg));
    acc = (uint16_t)((acc) - (acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(acc));
    acc = (uint16_t)((acc) - (acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x16), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xe), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(acc));
L_08f4:;
    acc = (uint16_t)(slot_idx);
    return acc;
}

/* ============================================================================
 * BB96:08FD (phys 0xBC25D..0xBC2EC, size=144B)
 * Timebase parameter class (Class 22): eval
 * ============================================================================ */
uint16_t timebase_eval_2(void)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0xBB96U;
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x264BU, 0x0018U));
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_0913:;
    if ((int16_t)(src_reg) >= (int16_t)(0x8U)) { goto L_092d; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBB96U, (uint16_t)(0xc9c))));
    data_seg = (uint16_t)(mem_rd16(0xBB96U, (uint16_t)(0xc9e)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0913;
L_092d:;
    mem_wr16(0x26EDU, 0x00E8U, (uint16_t)(0x1U));
    mem_wr16(0x26EDU, 0x00F2U, (uint16_t)(0x1U));
    mem_wr16(0x26EDU, 0x0104U, (uint16_t)(0x1U));
    acc = (uint16_t)((acc) - (acc));
    mem_wr16(0x26EDU, 0x0100U, (uint16_t)(acc));
    mem_wr16(0x26EDU, 0x00FEU, (uint16_t)(acc));
    mem_wr16(0x26EDU, 0x00FCU, (uint16_t)(acc));
    mem_wr16(0x26EDU, 0x0102U, (uint16_t)(acc));
    mem_wr16(0x26EDU, 0x00FAU, (uint16_t)(acc));
    mem_wr16(0x26EDU, 0x00EAU, (uint16_t)(0x53U));
    mem_wr16(0x26EDU, 0x00ECU, (uint16_t)(0x54U));
    mem_wr16(0x26EDU, 0x00EEU, (uint16_t)(0x55U));
    return acc;
}

/* ============================================================================
 * BB96:098D (phys 0xBC2ED..0xBC2F5, size=9B)
 * Timebase parameter class (Class 22): get_state
 * ============================================================================ */
uint16_t timebase_get_state(void)
{
    uint16_t acc = 0U;
    return acc;
}

/* ============================================================================
 * BB96:0996 (phys 0xBC2F6..0xBC35F, size=106B)
 * Timebase parameter class (Class 22): process
 * ============================================================================ */
uint16_t timebase_process_3(void)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBB96U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    acc = timebase_process_4();
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_09f8; }
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_09a9:;
    if ((int16_t)(src_reg) >= (int16_t)(0x8U)) { goto L_09f8; }
    acc = timebase_eval(src_reg, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_09f5; }
    if ((mem_rd16(0x26EDU, 0x0100U)) != (0x0U)) { goto L_09f0; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 8))) == (0x0U)) { goto L_09dd; }
    if ((mem_rd16(0x26EDU, 0x00FCU)) != (0x0U)) { goto L_09f0; }
L_09dd:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10))) == (0x0U)) { goto L_09f5; }
    if ((mem_rd16(0x26EDU, 0x00FEU)) == (0x0U)) { goto L_09f5; }
L_09f0:;
    acc = (uint16_t)(0x1U);
    goto L_09fa;
L_09f5:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_09a9;
L_09f8:;
    acc = (uint16_t)((acc) - (acc));
L_09fa:;
    return acc;
}

/* ============================================================================
 * BB96:0A00 (phys 0xBC360..0xBC39E, size=63B)
 * Timebase parameter class (Class 22): process
 * ============================================================================ */
uint16_t timebase_process_4(void)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)slot_idx; (void)status; (void)src_reg;
    status = (uint16_t)(0x0U);
    slot_idx = (uint16_t)(0x0U);
    acc = param_db_dispatch(0x8U, 0x1U, frame_bp - 4, 0x1130U, frame_bp - 2, 0x1130U);
    src_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_0a36; }
    acc = (uint16_t)((acc) - (acc));
    goto L_0a39;
L_0a36:;
    acc = (uint16_t)(0x1U);
L_0a39:;
    return acc;
}

/* ============================================================================
 * BB96:0A3F (phys 0xBC39F..0xBC415, size=119B)
 * Timebase parameter class (Class 22): process
 * ============================================================================ */
uint16_t timebase_process_5(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)status;
    src_reg = (uint16_t)(0x1U);
    if ((mem_rd16(0x26EDU, 0x00FCU)) == (0x0U)) { goto L_0a59; }
    src_reg = (uint16_t)((src_reg) & (mem_rd16(0x26EDU, 0x00FAU)));
L_0a59:;
    if ((mem_rd16(0x26EDU, 0x00FEU)) == (0x0U)) { goto L_0a6a; }
    src_reg = (uint16_t)((src_reg) & (mem_rd16(0x26EDU, 0x0102U)));
L_0a6a:;
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0ab0; }
    if ((mem_rd16(0x26EDU, 0x00F2U)) != (0x0U)) { goto L_0ab0; }
    status = (uint16_t)(0x1U);
    acc = param_timebase_set(0U, 0xDU, frame_bp - 2, 0x1130U);
    acc = rom_sub_FAD2_0085(0U);
    acc = rom_sub_E29D_0000(7U, 0x1C2U, acc, 0U, acc, acc, 0xFFFFU, 0xF000U);
L_0ab0:;
    return acc;
}

/* ============================================================================
 * BB96:0AB6 (phys 0xBC416..0xBC5B3, size=414B)
 * Timebase parameter class (Class 22): dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t timebase_dispatch(uint16_t trig_id, uint16_t src_type)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBB96U, ext_seg = 0xBB96U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    acc = (uint16_t)(mem_rd16(0x26EDU, 0x00F2U));
    if ((uint16_t)(acc) <= (uint16_t)(0x2U)) { goto L_0acd; }
    goto L_0bec;
L_0acd:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0b6f;
    case 1U: goto L_0b69;
    case 2U: goto L_0adc;
    default: break;
    }
L_0adc:;
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x1CU, 0xBU, 0U, frame_bp - 2); /* param_db_get */
    acc = timebase_eval(status, frame_bp - 8, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0b53; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 8))) != (0x0U)) { goto L_0b14; }
    goto L_0bf3;
L_0b14:;
    acc = rom_str_copy(4U, trig_id, src_type, 0xCA8U, 0xBB96U);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    if ((int16_t)(acc) <= (int16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 4)))) { goto L_0b3f; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 5), (uint8_t)(0x3DU));
    goto L_0b46;
L_0b3f:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 5), (uint8_t)(0x3EU));
L_0b46:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(0xCAEU);
    goto L_0c3b;
L_0b53:;
    acc = (uint16_t)(0xCBAU);
L_0b57:;
    acc = rom_str_copy(3U, trig_id, src_type, acc);
    goto L_0c4e;
L_0b69:;
    acc = (uint16_t)(0xCC5U);
    goto L_0b57;
L_0b6f:;
    if ((mem_rd16(0x26EDU, 0x00FCU)) == (0x0U)) { goto L_0bc5; }
    if ((mem_rd16(0x26EDU, 0x00FEU)) == (0x0U)) { goto L_0ba8; }
    acc = param_timebase_get(0U, 0x12U, frame_bp - 4, 0x1130U);
    acc = (uint16_t)(0xCD0U);
L_0b9e:;
    goto L_0c46;
L_0ba8:;
    acc = param_timebase_get(0U, 0x4U, frame_bp - 4, 0x1130U);
    acc = (uint16_t)(0xCD8U);
    goto L_0b9e;
L_0bc5:;
    if ((mem_rd16(0x26EDU, 0x00FEU)) == (0x0U)) { goto L_0c4e; }
    acc = param_timebase_get(0U, 0xAU, frame_bp - 4, 0x1130U);
    acc = (uint16_t)(0xCE0U);
    goto L_0b9e;
L_0bec:;
    acc = (uint16_t)(0xCE8U);
    goto L_0b57;
L_0bf3:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10))) != (0x0U)) { goto L_0bff; }
    goto L_0b53;
L_0bff:;
    acc = rom_str_copy(4U, trig_id, src_type, 0xCB1U, 0xBB96U);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)));
    if ((int16_t)(acc) <= (int16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xc)))) { goto L_0c2a; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 5), (uint8_t)(0x3DU));
    goto L_0c31;
L_0c2a:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 5), (uint8_t)(0x3EU));
L_0c31:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(0xCB7U);
L_0c3b:;
    acc = (uint16_t)(trig_id);
    acc = (uint16_t)((acc) + (0x6U));
L_0c46:;
    acc = rom_sprintf_fmt(0U);
L_0c4e:;
    return acc;
}

/* ============================================================================
 * BC66:0000 (phys 0xBC660..0xBC692, size=51B)
 * Parameter DB Class 23 (acq_display) GET handler
 * ============================================================================ */
uint16_t param_acq_display_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t acc = 0U, base_reg = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)val_off; (void)val_seg; (void)base_reg;
    acc = acq_disp_eval(attr_id, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_001f; }
L_001f:;
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0xBU)) { goto L_002a; }
L_002a:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    return acc;
}

/* ============================================================================
 * B209:A609 (phys 0xBC699..0xBC770, size=216B)
 * Cursor auxiliary helper: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t cursor_aux_fpu_calc(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off)
{
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB209U, ext_seg = 0xB209U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)chan_id; (void)slot_idx; (void)out_off; (void)fp_acc; (void)fp_tmp;
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(base_reg + src_reg)));
    outb(IO_MMU_BANK_CTRL, (uint8_t)(acc & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg - 0x4c00), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg - 0x4c00))) + ((uint8_t)((cnt_reg >> 8) & 0xFFU))));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(((uint8_t)(acc & 0xFFU)) + ((uint8_t)(acc & 0xFFU))) & 0xFFU));
    acc = (uint16_t)((acc & 0x00FFU) | (((uint16_t)(((uint8_t)((acc >> 8) & 0xFFU)) + ((uint8_t)(cnt_reg & 0xFFU))) & 0xFFU) << 8));
    base_reg = (uint16_t)((base_reg & 0xFF00U) | ((uint16_t)(((uint8_t)(base_reg & 0xFFU)) + ((uint8_t)((data_reg >> 8) & 0xFFU))) & 0xFFU));
    base_reg = (uint16_t)((base_reg & 0x00FFU) | (((uint16_t)(((uint8_t)((base_reg >> 8) & 0xFFU)) + ((uint8_t)((base_reg >> 8) & 0xFFU))) & 0xFFU) << 8));
L_a61a:;
    acc = (uint16_t)((acc & 0x00FFU) | (((uint16_t)(((uint8_t)((acc >> 8) & 0xFFU)) + ((uint8_t)(acc & 0xFFU))) & 0xFFU) << 8));
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_a61a; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
L_a624:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_a6db;
    dst_reg = (uint16_t)(meas_id);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB209U, (uint16_t)(0x60e))));
    data_seg = (uint16_t)(mem_rd16(0xB209U, (uint16_t)(0x610)));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg))) != (0x0U)) { goto L_a640; }
    goto L_a6db;
L_a640:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)));
    goto L_a624;
    dst_reg = (uint16_t)(meas_id);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB209U, (uint16_t)(0x60e))));
    data_seg = (uint16_t)(mem_rd16(0xB209U, (uint16_t)(0x610)));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg))) == (0x0U)) { goto L_a6db; }
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 4)));
    goto L_a624;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 6)));
    goto L_a624;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 8)));
    goto L_a624;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xa)));
    goto L_a624;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xc)));
    goto L_a624;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xe)));
    goto L_a624;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x12)));
    goto L_a624;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x10)));
    goto L_a624;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(ext_seg, (uint16_t)(src_reg + 0x14))) & 0xFFU));
    goto L_a6d9;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(ext_seg, (uint16_t)(src_reg + 0x15))) & 0xFFU));
L_a6d9:;
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)((uint8_t)(acc & 0xFFU)));
L_a6db:;
    return acc;
}

/* ============================================================================
 * BC66:0111 (phys 0xBC771..0xBC86D, size=253B)
 * Parameter DB Class 23 (acq_display) SET handler
 * ============================================================================ */
uint16_t param_acq_display_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBC66U, ext_seg = 0xBC66U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)val_off; (void)val_seg;
    acc = acq_disp_eval(attr_id, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0130; }
    goto L_0208;
L_0130:;
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0xBU)) { goto L_013b; }
    goto L_0208;
L_013b:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_015c;
    case 1U: goto L_016a;
    case 2U: goto L_017e;
    case 3U: goto L_01d2;
    case 4U: goto L_01e0;
    case 5U: goto L_018c;
    case 6U: goto L_019a;
    case 7U: goto L_01a8;
    case 8U: goto L_01b6;
    case 9U: goto L_01c4;
    case 10U: goto L_01ee;
    case 11U: goto L_01fc;
    default: break;
    }
L_015c:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_0208;
L_016a:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(acc));
L_0176:;
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x12), (uint16_t)(0x1U));
    goto L_0208;
L_017e:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(acc));
    goto L_0176;
L_018c:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(acc));
    goto L_0176;
L_019a:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(acc));
    goto L_0176;
L_01a8:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(acc));
    goto L_0208;
L_01b6:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(acc));
    goto L_0208;
L_01c4:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xe), (uint16_t)(acc));
    goto L_0208;
L_01d2:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x12), (uint16_t)(acc));
    goto L_0208;
L_01e0:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(acc));
    goto L_0208;
L_01ee:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(ext_seg, (uint16_t)(src_reg))) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x14), (uint8_t)((uint8_t)(acc & 0xFFU)));
    goto L_0208;
L_01fc:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(ext_seg, (uint16_t)(src_reg))) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x15), (uint8_t)((uint8_t)(acc & 0xFFU)));
L_0208:;
    return acc;
}

/* ============================================================================
 * BC66:020E (phys 0xBC86E..0xBC8A2, size=53B)
 * Acquisition display mode class (Class 23): eval
 * ============================================================================ */
uint16_t acq_disp_eval(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx)
{
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBC66U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)src_type; (void)chan_idx;
    src_reg = (uint16_t)(trig_id);
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_023d; }
    if ((int16_t)(src_reg) > (int16_t)(0x44U)) { goto L_023d; }
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBC66U, (uint16_t)(0x616))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xBC66U, (uint16_t)(0x612))));
    data_reg = (uint16_t)(mem_rd16(0xBC66U, (uint16_t)(0x614)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
    acc = (uint16_t)(0x1U);
    goto L_023f;
L_023d:;
    acc = (uint16_t)((acc) - (acc));
L_023f:;
    return acc;
}

/* ============================================================================
 * BC66:0243 (phys 0xBC8A3..0xBC92D, size=139B)
 * Acquisition display mode class (Class 23): eval
 * ============================================================================ */
uint16_t acq_disp_eval_2(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBC66U, ext_seg = 0xBC66U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)src_type; (void)chan_idx; (void)level_val; (void)slope; (void)slot_idx; (void)status;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    src_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_025b; }
    src_reg = (uint16_t)(mem_rd16(0x26FEU, 0x0000U));
L_025b:;
    if ((trig_id) != (0x3U)) { goto L_02b8; }
L_0261:;
    if ((int16_t)(src_reg) >= (int16_t)(0x44U)) { goto L_02b8; }
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBC66U, (uint16_t)(0x616))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xBC66U, (uint16_t)(0x612))));
    data_reg = (uint16_t)(mem_rd16(0xBC66U, (uint16_t)(0x614)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x12)));
    if ((acc) != (mem_rd16(ext_seg, (uint16_t)(base_reg)))) { goto L_02b0; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBC66U, (uint16_t)(0x60e))));
    data_seg = (uint16_t)(mem_rd16(0xBC66U, (uint16_t)(0x610)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0x1U)) { goto L_02b0; }
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg + 0x10)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = (uint16_t)(src_reg);
    goto L_02c8;
L_02b0:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    src_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10)));
    goto L_0261;
L_02b8:;
    base_reg = (uint16_t)(0x0000U);
    ext_seg = 0x26FEU;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    acc = (uint16_t)(mem_rd16(0x26FEU, 0x0000U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = (uint16_t)(0xFFFFU);
L_02c8:;
    return acc;
}

/* ============================================================================
 * BC66:02CE (phys 0xBC92E..0xBCA97, size=362B)
 * Acquisition display mode class (Class 23): process
 * ============================================================================ */
uint16_t acq_disp_process(uint16_t trig_id, uint16_t src_type)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBC66U, ext_seg = 0xBC66U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)data_reg;
    slot_idx = (uint16_t)(0xFFFFU);
    acc = acq_disp_eval(trig_id, frame_bp - 8, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_02f2; }
    goto L_041e;
L_02f2:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(src_type);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x12), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(0x26FEU, 0x0000U));
    status = (uint16_t)(acc);
    src_reg = (uint16_t)(acc);
    if ((src_type) != (0x1U)) { goto L_038b; }
L_030d:;
    if ((int16_t)(src_reg) > (int16_t)(0x44U)) { goto L_0375; }
    if ((src_reg) == (trig_id)) { goto L_0375; }
    if ((int16_t)(src_reg) <= (int16_t)(trig_id)) { goto L_035a; }
    slot_idx = (uint16_t)(0x1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(src_reg));
    if ((src_reg) != (mem_rd16(0x26FEU, 0x0000U))) { goto L_0337; }
    acc = (uint16_t)(trig_id);
    mem_wr16(0x26FEU, 0x0000U, (uint16_t)(acc));
    goto L_0351;
L_0337:;
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBC66U, (uint16_t)(0x616))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBC66U, (uint16_t)(0x612))));
    data_seg = (uint16_t)(mem_rd16(0xBC66U, (uint16_t)(0x614)));
    acc = (uint16_t)(trig_id);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(acc));
L_0351:;
    mem_wr16(0x26FEU, 0x0002U, (uint16_t)((mem_rd16(0x26FEU, 0x0002U)) + 1U));
    goto L_0375;
L_035a:;
    status = (uint16_t)(src_reg);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBC66U, (uint16_t)(0x616))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBC66U, (uint16_t)(0x612))));
    data_seg = (uint16_t)(mem_rd16(0xBC66U, (uint16_t)(0x614)));
    src_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10)));
    goto L_030d;
L_0375:;
    dst_reg = (uint16_t)(trig_id);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBC66U, (uint16_t)(0x60e))));
    data_seg = (uint16_t)(mem_rd16(0xBC66U, (uint16_t)(0x610)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x1U));
    goto L_041e;
L_038b:;
    if ((int16_t)(src_reg) < (int16_t)(0x44U)) { goto L_0393; }
    goto L_041e;
L_0393:;
    if ((src_reg) != (trig_id)) { goto L_0402; }
    slot_idx = (uint16_t)(0x1U);
    if ((src_reg) != (mem_rd16(0x26FEU, 0x0000U))) { goto L_03b1; }
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg + 0x10)));
    mem_wr16(0x26FEU, 0x0000U, (uint16_t)(acc));
    goto L_03cf;
L_03b1:;
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBC66U, (uint16_t)(0x616))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBC66U, (uint16_t)(0x612))));
    data_seg = (uint16_t)(mem_rd16(0xBC66U, (uint16_t)(0x614)));
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg + 0x10)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(acc));
L_03cf:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(0x44U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0xFFFFU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(0xFFFFU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x12), (uint16_t)(0x0U));
    dst_reg = (uint16_t)(trig_id);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBC66U, (uint16_t)(0x60e))));
    data_seg = (uint16_t)(mem_rd16(0xBC66U, (uint16_t)(0x610)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    mem_wr16(0x26FEU, 0x0002U, (uint16_t)((mem_rd16(0x26FEU, 0x0002U)) - 1U));
    goto L_041e;
L_0402:;
    status = (uint16_t)(src_reg);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBC66U, (uint16_t)(0x616))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBC66U, (uint16_t)(0x612))));
    data_seg = (uint16_t)(mem_rd16(0xBC66U, (uint16_t)(0x614)));
    src_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10)));
    goto L_038b;
L_041e:;
    base_reg = (uint16_t)(0x0000U);
    ext_seg = 0x26FEU;
    dst_reg = (uint16_t)(0x008EU);
    data_seg = 0x26FEU;
    acc = (uint16_t)(mem_rd16(0x26FEU, 0x0000U));
    mem_wr16(0x26FEU, 0x0676U, (uint16_t)(acc));
    acc = (uint16_t)(slot_idx);
    return acc;
}

/* ============================================================================
 * BC66:0438 (phys 0xBCA98..0xBCB8D, size=246B)
 * Acquisition display mode class (Class 23): init_fields
 * ============================================================================ */
uint16_t acq_disp_init_fields(void)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBC66U;
    (void)slot_idx; (void)status;
    mem_wr16(0x26FEU, 0x0000U, (uint16_t)(0x44U));
    mem_wr16(0x26FEU, 0x0002U, (uint16_t)(0x0U));
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_0454:;
    if ((int16_t)(src_reg) > (int16_t)(0x44U)) { goto L_04bf; }
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBC66U, (uint16_t)(0x616))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xBC66U, (uint16_t)(0x612))));
    data_reg = (uint16_t)(mem_rd16(0xBC66U, (uint16_t)(0x614)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(src_reg));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0xFFFFU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(0xFFFFU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xe), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x12), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(0x44U));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x14), (uint8_t)(0xAU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x15), (uint8_t)(0xAU));
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBC66U, (uint16_t)(0x60e))));
    data_seg = (uint16_t)(mem_rd16(0xBC66U, (uint16_t)(0x610)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0454;
L_04bf:;
    mem_wr8(0x26FEU, 0x030AU, (uint8_t)(0x14U));
    mem_wr8(0x26FEU, 0x0336U, (uint8_t)(0xEU));
    mem_wr8(0x26FEU, 0x0320U, (uint8_t)(0x14U));
    mem_wr8(0x26FEU, 0x034CU, (uint8_t)(0xEU));
    mem_wr8(0x26FEU, 0x0362U, (uint8_t)(0x15U));
    mem_wr8(0x26FEU, 0x0378U, (uint8_t)(0x15U));
    mem_wr8(0x26FEU, 0x038EU, (uint8_t)(0x15U));
    mem_wr8(0x26FEU, 0x05B4U, (uint8_t)(0x15U));
    mem_wr8(0x26FEU, 0x05CAU, (uint8_t)(0x15U));
    mem_wr8(0x26FEU, 0x05E0U, (uint8_t)(0x15U));
    mem_wr8(0x26FEU, 0x04ACU, (uint8_t)(0x15U));
    mem_wr8(0x26FEU, 0x04C2U, (uint8_t)(0x15U));
    mem_wr8(0x26FEU, 0x04D8U, (uint8_t)(0x15U));
    mem_wr8(0x26FEU, 0x04EEU, (uint8_t)(0x15U));
    mem_wr8(0x26FEU, 0x0504U, (uint8_t)(0x15U));
    mem_wr8(0x26FEU, 0x051AU, (uint8_t)(0x15U));
    mem_wr8(0x26FEU, 0x059EU, (uint8_t)(0x15U));
    mem_wr8(0x26FEU, 0x05F6U, (uint8_t)(0x15U));
    mem_wr8(0x26FEU, 0x060CU, (uint8_t)(0x15U));
    mem_wr8(0x26FEU, 0x0622U, (uint8_t)(0x15U));
    return acc;
}

/* ============================================================================
 * BC66:052E (phys 0xBCB8E..0xBCBB9, size=44B)
 * Acquisition display mode class (Class 23): eval
 * ============================================================================ */
uint16_t acq_disp_eval_3(uint16_t trig_id)
{
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0xBC66U;
    (void)data_reg;
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_0535:;
    if ((int16_t)(src_reg) >= (int16_t)(0x44U)) { goto L_0556; }
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBC66U, (uint16_t)(0x616))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBC66U, (uint16_t)(0x612))));
    data_seg = (uint16_t)(mem_rd16(0xBC66U, (uint16_t)(0x614)));
    acc = (uint16_t)(trig_id);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x12), (uint16_t)(acc));
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0535;
L_0556:;
    return acc;
}

/* ============================================================================
 * BC66:055A (phys 0xBCBBA..0xBCC6D, size=180B)
 * Acquisition display mode class (Class 23): ipc_send
 * ============================================================================ */
uint16_t acq_disp_ipc_send(void)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBC66U;
    (void)cur_val; (void)limit_val; (void)slot_idx; (void)status; (void)tmp_val; (void)data_reg;
    acc = (uint16_t)(mem_rd16(0x26BDU, 0x0000U));
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(0xF004U);
    cur_val = (uint16_t)(0x7U);
    src_reg = (uint16_t)(mem_rd16(0x26FEU, 0x0000U));
L_057d:;
    if ((int16_t)(src_reg) >= (int16_t)(0x44U)) { goto L_05f6; }
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBC66U, (uint16_t)(0x616))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBC66U, (uint16_t)(0x612))));
    data_seg = (uint16_t)(mem_rd16(0xBC66U, (uint16_t)(0x614)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)));
    if ((acc) != (0x1U)) { goto L_05de; }
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBC66U, (uint16_t)(0x616))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBC66U, (uint16_t)(0x612))));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBC66U, (uint16_t)(0x616))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBC66U, (uint16_t)(0x612))));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)));
    status = (uint16_t)(acc);
    acc = rom_ipc_send(5U, 0xF004U, frame_bp - 0xa, 0x1130U, 0xAU, 0x1U);
L_05de:;
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBC66U, (uint16_t)(0x616))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBC66U, (uint16_t)(0x612))));
    data_seg = (uint16_t)(mem_rd16(0xBC66U, (uint16_t)(0x614)));
    src_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10)));
    goto L_057d;
L_05f6:;
    mem_wr16(0x26FEU, 0x0000U, (uint16_t)(0x44U));
    mem_wr16(0x26FEU, 0x0002U, (uint16_t)(0x0U));
    return acc;
}

/* ============================================================================
 * BCC9:0000 (phys 0xBCC90..0xBCD3A, size=171B)
 * Extended acquisition class (Class 24): process
 * ============================================================================ */
uint16_t acq_ext_process(void)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBCC9U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    slot_idx = (uint16_t)(0x159U);
    status = (uint16_t)(0x12CU);
L_0012:;
    acc = (uint16_t)(status);
    if ((int16_t)(acc) >= (int16_t)(slot_idx)) { goto L_0054; }
    acc = acq_ext_dispatch(status, frame_bp - 8, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_004f; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(status);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(0x0U));
L_004f:;
    status = (uint16_t)((status) + 1U);
    goto L_0012;
L_0054:;
    mem_wr16(0x2766U, 0x0228U, (uint16_t)(0x0U));
    mem_wr16(0x2766U, 0x0296U, (uint16_t)(0x9U));
    mem_wr16(0x2766U, 0x0298U, (uint16_t)(0x6U));
    mem_wr16(0x2766U, 0x0272U, (uint16_t)(0x10U));
    mem_wr16(0x2766U, 0x0274U, (uint16_t)(0x6U));
    mem_wr16(0x2766U, 0x0288U, (uint16_t)(0x8U));
    mem_wr16(0x2766U, 0x028AU, (uint16_t)(0x6U));
    mem_wr16(0x2766U, 0x02A0U, (uint16_t)(0x7U));
    mem_wr16(0x2766U, 0x02A2U, (uint16_t)(0x6U));
    return acc;
}

/* ============================================================================
 * BCC9:00AB (phys 0xBCD3B..0xBCDC0, size=134B)
 * Parameter DB Class 24 (acq_ext) GET handler
 * ============================================================================ */
uint16_t param_acq_ext_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBCC9U, ext_seg = 0xBCC9U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)val_off; (void)val_seg;
    acc = acq_ext_dispatch(attr_id, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_012b; }
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) > (uint16_t)(0x5U)) { goto L_012b; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_00e4;
    case 1U: goto L_00ef;
    case 2U: goto L_00fb;
    case 3U: goto L_0107;
    case 4U: goto L_0113;
    case 5U: goto L_011f;
    default: break;
    }
L_00e4:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    goto L_0129;
L_00ef:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)));
    goto L_0129;
L_00fb:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 4)));
    goto L_0129;
L_0107:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 6)));
    goto L_0129;
L_0113:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 8)));
    goto L_0129;
L_011f:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xa)));
L_0129:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
L_012b:;
    return acc;
}

/* ============================================================================
 * BCC9:0131 (phys 0xBCDC1..0xBCE71, size=177B)
 * Parameter DB Class 24 (acq_ext) SET handler
 * ============================================================================ */
uint16_t param_acq_ext_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBCC9U, ext_seg = 0xBCC9U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)val_off; (void)val_seg;
    acc = acq_ext_dispatch(attr_id, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0150; }
    goto L_01dc;
L_0150:;
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x5U)) { goto L_015b; }
    goto L_01dc;
L_015b:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0170;
    case 1U: goto L_017d;
    case 2U: goto L_018b;
    case 3U: goto L_0199;
    case 4U: goto L_01a7;
    case 5U: goto L_01d0;
    default: break;
    }
L_0170:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_01dc;
L_017d:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(acc));
    goto L_01dc;
L_018b:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(acc));
    goto L_01dc;
L_0199:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(acc));
    goto L_01dc;
L_01a7:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(acc));
    if ((acc) != (0x1U)) { goto L_01dc; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)));
    if ((acc) != (0x1U)) { goto L_01dc; }
    acc = acq_ext_dispatch_3(mem_rd16(data_seg, (uint16_t)(dst_reg)), dst_reg, status);
    goto L_01dc;
L_01d0:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(acc));
L_01dc:;
    return acc;
}

/* ============================================================================
 * BCC9:01E2 (phys 0xBCE72..0xBCECB, size=90B)
 * Extended acquisition class (Class 24): dispatch (jump-table dispatch)
 * ============================================================================ */
uint16_t acq_ext_dispatch(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx)
{
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBCC9U;
    (void)src_type; (void)chan_idx;
    acc = (uint16_t)(trig_id);
    acc = (uint16_t)((acc) - (0x138U));
    if ((uint16_t)(acc) > (uint16_t)(0x4U)) { goto L_0205; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0236;
    case 1U: goto L_0236;
    case 2U: goto L_0236;
    case 3U: goto L_0236;
    case 4U: goto L_0236;
    default: break;
    }
L_0205:;
    acc = (uint16_t)(trig_id);
    acc = (uint16_t)((acc) - (0x12CU));
    trig_id = (uint16_t)(acc);
    if ((int16_t)(trig_id) < (int16_t)(0x0U)) { goto L_0236; }
    if ((int16_t)(trig_id) > (int16_t)(0x2DU)) { goto L_0236; }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCC9U, (uint16_t)(0x15fe))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xBCC9U, (uint16_t)(0x15fa))));
    data_reg = (uint16_t)(mem_rd16(0xBCC9U, (uint16_t)(0x15fc)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
    acc = (uint16_t)(0x1U);
    goto L_0238;
L_0236:;
    acc = (uint16_t)((acc) - (acc));
L_0238:;
    return acc;
}

/* ============================================================================
 * BCC9:023C (phys 0xBCECC..0xBCF35, size=106B)
 * Extended acquisition class (Class 24): process
 * ============================================================================ */
uint16_t acq_ext_process_2(uint16_t trig_id, uint16_t src_type)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBCC9U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    cur_val = (uint16_t)(0x1U);
    acc = acq_ext_dispatch(trig_id, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0298; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(src_type);
    if ((acc) == (mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)))) { goto L_0291; }
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(acc));
    if ((acc) != (0x1U)) { goto L_0281; }
    acc = acq_ext_dispatch_2(trig_id, dst_reg, status);
L_027c:;
    goto L_029d;
L_0281:;
    acc = acq_ext_dispatch_5(trig_id, slot_idx, status);
    goto L_027c;
L_0291:;
    cur_val = (uint16_t)(0xFFFEU);
    goto L_029d;
L_0298:;
    cur_val = (uint16_t)(0xFFFFU);
L_029d:;
    acc = (uint16_t)(cur_val);
    return acc;
}

/* ============================================================================
 * BCC9:02A6 (phys 0xBCF36..0xBD1F5, size=704B)
 * Extended acquisition class (Class 24): dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t acq_ext_dispatch_2(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx)
{
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBCC9U, ext_seg = 0xBCC9U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp;
    acc = acq_ext_dispatch_4(trig_id);
    fp_val = (fp_acc);
    acc = param_meas_type_get(trig_id, 0x1U, frame_bp - 0xa, 0x1130U);
    src_reg = (uint16_t)(0x0228U);
    ext_seg = 0x2766U;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = (uint16_t)(mem_rd16(0x2766U, 0x0228U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(acc));
    mem_wr16(0x2766U, 0x0228U, (uint16_t)((mem_rd16(0x2766U, 0x0228U)) + 1U));
    acc = (uint16_t)(trig_id);
    acc = (uint16_t)((acc) - (0x12CU));
    if ((uint16_t)(acc) <= (uint16_t)(0x20U)) { goto L_02f4; }
    goto L_0551;
L_02f4:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_033f;
    case 1U: goto L_033f;
    case 2U: goto L_0551;
    case 3U: goto L_0366;
    case 4U: goto L_0366;
    case 5U: goto L_0366;
    case 6U: goto L_0366;
    case 7U: goto L_0366;
    case 8U: goto L_0383;
    case 9U: goto L_0366;
    case 10U: goto L_0551;
    case 11U: goto L_0551;
    case 12U: goto L_0551;
    case 13U: goto L_0551;
    case 14U: goto L_0551;
    case 15U: goto L_0551;
    case 16U: goto L_0551;
    case 17U: goto L_0551;
    case 18U: goto L_0551;
    case 19U: goto L_0366;
    case 20U: goto L_0366;
    case 21U: goto L_03ee;
    case 22U: goto L_0366;
    case 23U: goto L_0551;
    case 24U: goto L_0551;
    case 25U: goto L_0551;
    case 26U: goto L_0551;
    case 27U: goto L_0551;
    case 28U: goto L_033f;
    case 29U: goto L_0551;
    case 30U: goto L_0551;
    case 31U: goto L_0551;
    case 32U: goto L_0482;
    default: break;
    }
L_033f:;
    acc = (uint16_t)(src_type);
    acc = (uint16_t)((acc) + (0x6U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(4U, status, mem_rd16(data_seg, (uint16_t)(dst_reg + 2)), acc, chan_idx);
    acc = acq_ext_ipc_send_4(0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U);
    goto L_0560;
L_0366:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
L_036c:;
    fp_acc = fp_val;
L_0373:;
    acc = rom_fpu_check_exception(0U);
    acc = acq_ext_ipc_send_2(0U, 0U, 0U, 0U, 0U, 0U);
    goto L_0560;
L_0383:;
    acc = param_meas_val_get(0x133U, 0x5U, frame_bp - 0x12, 0x1130U);
    fp_acc = fp_scale;
    fp_acc = (fp_scale - fp_val);
    fp_offset = (fp_acc);
    fp_acc = fp_val;
    fp_acc = (fp_val + fp_scale);
    fp_scale = (fp_acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    fp_acc = fp_scale;
    acc = rom_fpu_check_exception(2U, status, mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    acc = acq_ext_ipc_send_2(0U, 0U, 0U, 0U, 0U, 0U);
    src_reg = (uint16_t)(0x0228U);
    ext_seg = 0x2766U;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = (uint16_t)(mem_rd16(0x2766U, 0x0228U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(acc));
    mem_wr16(0x2766U, 0x0228U, (uint16_t)((mem_rd16(0x2766U, 0x0228U)) + 1U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    fp_acc = fp_offset;
    goto L_0373;
L_03ee:;
    acc = meas_aux1_eval(0U, frame_bp - 0xe, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    acc = boxcar_fpu_scale_3(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)), mem_rd16(0x2766U, 0x0266U), mem_rd16(0x2766U, 0x0268U), mem_rd16(0x2766U, 0x026AU), mem_rd16(0x2766U, 0x026CU));
    fp_val = (fp_acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(2U, status, mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    acc = acq_ext_ipc_send_2(0U, 0U, 0U, 0U, 0U, 0U);
    src_reg = (uint16_t)(0x0228U);
    ext_seg = 0x2766U;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = (uint16_t)(mem_rd16(0x2766U, 0x0228U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(acc));
    mem_wr16(0x2766U, 0x0228U, (uint16_t)((mem_rd16(0x2766U, 0x0228U)) + 1U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    acc = boxcar_fpu_scale_3(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)), mem_rd16(0x2766U, 0x0266U), mem_rd16(0x2766U, 0x0268U), mem_rd16(0x2766U, 0x026AU), mem_rd16(0x2766U, 0x026CU));
    fp_val = (fp_val);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    goto L_036c;
L_0482:;
    acc = meas_aux2_eval(0U, frame_bp - 0xe, 0x1130U);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    dst_reg = (uint16_t)(0x0260U);
    data_seg = 0x2766U;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)));
    mem_wr16(0x2766U, 0x0260U, (uint16_t)(acc));
    acc = acq_ext_query_param(mem_rd16(0x1EE5U, 0x0018U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x32)));
    acc = rom_fpu_check_exception(4U, 0x7U, mem_rd16(0x2766U, 0x0260U), mem_rd16(0xBCC9U, (uint16_t)(0x1610)), mem_rd16(0xBCC9U, (uint16_t)(0x1612)));
    acc = acq_ext_ipc_send_4(0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U);
    acc = (uint16_t)(mem_rd16(0x1EECU, 0x0000U));
    if ((int16_t)(acc) >= (int16_t)(0x8U)) { goto L_0560; }
    src_reg = (uint16_t)(0x0228U);
    ext_seg = 0x2766U;
    dst_reg = (uint16_t)(0x0262U);
    data_seg = 0x2766U;
    acc = (uint16_t)(mem_rd16(0x2766U, 0x0228U));
    mem_wr16(0x2766U, 0x0262U, (uint16_t)(acc));
    mem_wr16(0x2766U, 0x0228U, (uint16_t)((mem_rd16(0x2766U, 0x0228U)) + 1U));
    acc = acq_ext_query_param(mem_rd16(0x1EECU, 0x0000U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x6a)));
    acc = rom_fpu_check_exception(4U, 0x4U, mem_rd16(0x2766U, 0x0262U), mem_rd16(0xBCC9U, (uint16_t)(0x161c)), mem_rd16(0xBCC9U, (uint16_t)(0x161e)));
    acc = acq_ext_ipc_send_4(0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x28))) != (0x0U)) { goto L_0560; }
    acc = acq_ext_query_param(mem_rd16(0x1EE5U, 0x0018U));
    goto L_0560;
L_0551:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x0U));
    mem_wr16(0x2766U, 0x0228U, (uint16_t)((mem_rd16(0x2766U, 0x0228U)) - 1U));
L_0560:;
    return acc;
}

/* ============================================================================
 * BCC9:0566 (phys 0xBD1F6..0xBD6D7, size=1250B)
 * Extended acquisition class (Class 24): dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t acq_ext_dispatch_3(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    double fp_min = 0.0;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBCC9U, ext_seg = 0xBCC9U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)attr_val; (void)flags; (void)fp_tmp;
    acc = acq_ext_dispatch_4(trig_id);
    fp_val = (fp_acc);
    acc = param_meas_type_get(trig_id, 0x1U, frame_bp - 0x20, 0x1130U);
    acc = (uint16_t)(trig_id);
    acc = (uint16_t)((acc) - (0x12CU));
    if ((uint16_t)(acc) <= (uint16_t)(0x20U)) { goto L_059f; }
    goto L_0a42;
L_059f:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_05ea;
    case 1U: goto L_05ea;
    case 2U: goto L_0a42;
    case 3U: goto L_0611;
    case 4U: goto L_0611;
    case 5U: goto L_0611;
    case 6U: goto L_0611;
    case 7U: goto L_0611;
    case 8U: goto L_062b;
    case 9U: goto L_0611;
    case 10U: goto L_0a42;
    case 11U: goto L_0a42;
    case 12U: goto L_0a42;
    case 13U: goto L_0a42;
    case 14U: goto L_0a42;
    case 15U: goto L_0a42;
    case 16U: goto L_0a42;
    case 17U: goto L_06e1;
    case 18U: goto L_06e1;
    case 19U: goto L_0611;
    case 20U: goto L_0611;
    case 21U: goto L_062b;
    case 22U: goto L_0611;
    case 23U: goto L_09ad;
    case 24U: goto L_09ad;
    case 25U: goto L_0709;
    case 26U: goto L_072c;
    case 27U: goto L_0736;
    case 28U: goto L_0740;
    case 29U: goto L_09ad;
    case 30U: goto L_09ad;
    case 31U: goto L_09ad;
    case 32U: goto L_0792;
    default: break;
    }
L_05ea:;
    acc = (uint16_t)(src_type);
    acc = (uint16_t)((acc) + (0x6U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(4U, mem_rd16(data_seg, (uint16_t)(dst_reg + 2)), acc, chan_idx, tmp_val);
    acc = acq_ext_ipc_send_5(0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U);
    goto L_0a42;
L_0611:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    fp_acc = fp_val;
L_061b:;
    acc = rom_fpu_check_exception(0U);
    acc = acq_ext_ipc_send_3(0U, 0U, 0U, 0U, 0U);
L_0625:;
    goto L_0a42;
L_062b:;
    if ((trig_id) != (0x134U)) { goto L_0661; }
    acc = param_meas_val_get(0x133U, 0x5U, frame_bp - 0x18, 0x1130U);
    fp_acc = fp_offset;
    fp_acc = (fp_offset - fp_val);
    fp_scale = (fp_acc);
    fp_acc = fp_offset;
    fp_acc = (fp_offset + fp_val);
    fp_offset = (fp_acc);
    goto L_06bd;
L_0661:;
    acc = meas_aux1_eval(0U, frame_bp - 0x24, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x24)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x24) + 2U));
    acc = boxcar_fpu_scale_3(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)), mem_rd16(0x2766U, 0x0266U), mem_rd16(0x2766U, 0x0268U), mem_rd16(0x2766U, 0x026AU), mem_rd16(0x2766U, 0x026CU));
    fp_offset = (fp_acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x24)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x24) + 2U));
    acc = boxcar_fpu_scale_3(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)), mem_rd16(0x2766U, 0x0266U), mem_rd16(0x2766U, 0x0268U), mem_rd16(0x2766U, 0x026AU), mem_rd16(0x2766U, 0x026CU));
    fp_scale = (fp_acc);
L_06bd:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    fp_acc = fp_offset;
    acc = rom_fpu_check_exception(1U, mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    acc = acq_ext_ipc_send_3(0U, 0U, 0U, 0U, 0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    fp_acc = fp_scale;
    goto L_061b;
L_06e1:;
    acc = param_meas_aux2_get(0U, 0x9U, frame_bp - 0x10, 0x1130U);
    acc = param_meas_aux2_get(0U, 0xFU, frame_bp - 0x18, 0x1130U);
    goto L_09f5;
L_0709:;
    acc = (uint16_t)(0x2U);
L_0711:;
    acc = param_meas_aux2_get(0U, acc, 0U, 0U);
    fp_acc = fp_scale;
    fp_acc = (fp_scale + fp_val);
    fp_offset = (fp_acc);
    goto L_09f8;
L_072c:;
    acc = (uint16_t)(0x6U);
    goto L_0711;
L_0736:;
    acc = (uint16_t)(0x9U);
    goto L_0711;
L_0740:;
    acc = param_meas_val_get(0x148U, 0x2U, frame_bp - 0x22, 0x1130U);
    if ((limit_val) == (0x1U)) { goto L_075e; }
    goto L_05ea;
L_075e:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(0x2U));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    dst_reg = (uint16_t)(0x02A4U);
    data_seg = 0x2766U;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)));
    mem_wr16(0x2766U, 0x02A4U, (uint16_t)(acc));
    acc = rom_ipc_send(4U, 0xF004U, mem_rd16(0xBCC9U, (uint16_t)(0x1628)), mem_rd16(0xBCC9U, (uint16_t)(0x162a)), 0xAU);
    goto L_0625;
L_0792:;
    attr_val = (uint16_t)(0x1U);
    flags = (uint16_t)(0x0U);
    acc = param_meas_val_get(0x14CU, 0x2U, frame_bp - 0x1c, 0x1130U);
    if ((slot_idx) != (0x1U)) { goto L_07c3; }
    rec_off = (uint16_t)(0x8U);
    rec_seg = (uint16_t)(0x8U);
    goto L_07cd;
L_07c3:;
    rec_off = (uint16_t)(0xCU);
    rec_seg = (uint16_t)(0xCU);
L_07cd:;
    acc = meas_aux2_eval(0U, frame_bp - 0x24, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x24)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x24) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x32)));
    fp_scale = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x32))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x6a)));
    fp_offset = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x6a))));
    fp_acc = fp_scale;
    cmp_lhs = ((fp_scale) < (fp_offset)) ? 0U : (((fp_scale) > (fp_offset)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_0817; }
    fp_acc = fp_offset;
    fp_min = (fp_offset);
    fp_acc = fp_scale;
    fp_offset = (fp_scale);
    fp_acc = fp_min;
    fp_scale = (fp_min);
L_0817:;
    acc = acq_ext_query_param(mem_rd16(0x1EE5U, 0x0018U));
    acc = param_channel_cfg_set(mem_rd16(0x1EE5U, 0x0018U), 0x2EU, frame_bp - 0x26, 0x1130U);
    fp_acc = fp_offset;
    acc = rom_fpu_check_exception(1U, rec_off);
    fp_acc = fp_scale;
    acc = rom_fpu_check_exception(0U);
    acc = acq_ext_fpu_calc_2(mem_rd16(0x1EE5U, 0x0018U), 0U, 0U, 0U, 0U, 0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x24)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x24) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x4c))) != (0x0U)) { goto L_0896; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x24)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x24) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x32)));
    acc = rom_fpu_check_exception(4U, mem_rd16(0x2766U, 0x0260U), mem_rd16(0xBCC9U, (uint16_t)(0x1610)), mem_rd16(0xBCC9U, (uint16_t)(0x1612)), 0x7U);
    acc = acq_ext_ipc_send_5(0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U);
    goto L_08cc;
L_0896:;
    mem_wr16(0x2766U, 0x025CU, (uint16_t)(0x2U));
    src_reg = (uint16_t)(0x0260U);
    ext_seg = 0x2766U;
    dst_reg = (uint16_t)(0x02A4U);
    data_seg = 0x2766U;
    acc = (uint16_t)(mem_rd16(0x2766U, 0x0260U));
    mem_wr16(0x2766U, 0x02A4U, (uint16_t)(acc));
    acc = rom_ipc_send(5U, 0xF004U, mem_rd16(0xBCC9U, (uint16_t)(0x1628)), mem_rd16(0xBCC9U, (uint16_t)(0x162a)), 0xAU, 0x1U);
L_08cc:;
    acc = (uint16_t)(mem_rd16(0x1EECU, 0x0000U));
    if ((int16_t)(acc) < (int16_t)(0x8U)) { goto L_08db; }
    goto L_0a42;
L_08db:;
    acc = acq_ext_query_param(acc);
    acc = param_channel_cfg_set(mem_rd16(0x1EECU, 0x0000U), 0x2EU, frame_bp - 0x26, 0x1130U);
    fp_acc = fp_offset;
    acc = rom_fpu_check_exception(1U, rec_seg);
    fp_acc = fp_scale;
    acc = rom_fpu_check_exception(0U);
    acc = acq_ext_fpu_calc_2(mem_rd16(0x1EECU, 0x0000U), 0U, 0U, 0U, 0U, 0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x24)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x24) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x72))) != (0x0U)) { goto L_0954; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x24)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x24) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x6a)));
    acc = rom_fpu_check_exception(4U, mem_rd16(0x2766U, 0x0262U), mem_rd16(0xBCC9U, (uint16_t)(0x161c)), mem_rd16(0xBCC9U, (uint16_t)(0x161e)), 0x4U);
    acc = acq_ext_ipc_send_5(0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U);
    goto L_098a;
L_0954:;
    mem_wr16(0x2766U, 0x025EU, (uint16_t)(0x2U));
    src_reg = (uint16_t)(0x0262U);
    ext_seg = 0x2766U;
    dst_reg = (uint16_t)(0x02A4U);
    data_seg = 0x2766U;
    acc = (uint16_t)(mem_rd16(0x2766U, 0x0262U));
    mem_wr16(0x2766U, 0x02A4U, (uint16_t)(acc));
    acc = rom_ipc_send(5U, 0xF004U, mem_rd16(0xBCC9U, (uint16_t)(0x1628)), mem_rd16(0xBCC9U, (uint16_t)(0x162a)), 0xAU, 0x1U);
L_098a:;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x28))) == (0x0U)) { goto L_099b; }
    goto L_0a42;
L_099b:;
    acc = acq_ext_query_param(mem_rd16(0x1EE5U, 0x0018U));
    goto L_0a42;
L_09ad:;
    acc = param_meas_desc_get(mem_rd16(0x1EE5U, 0x0018U), 0xEU, frame_bp - 0x1e, 0x1130U);
    if ((cur_val) != (0x0U)) { goto L_09ce; }
    goto L_06e1;
L_09ce:;
    acc = param_meas_val_get(0x12CU, 0x5U, frame_bp - 0x10, 0x1130U);
    acc = param_meas_val_get(0x12DU, 0x5U, frame_bp - 0x18, 0x1130U);
L_09f5:;
L_09f8:;
    acc = param_meas_val_get(trig_id, 0x2U, frame_bp - 0x1c, 0x1130U);
    if ((slot_idx) != (0x1U)) { goto L_0a19; }
    status = (uint16_t)(0x8U);
    goto L_0a1e;
L_0a19:;
    status = (uint16_t)(0xCU);
L_0a1e:;
    fp_acc = fp_offset;
    acc = rom_fpu_check_exception(1U, status);
    fp_acc = fp_scale;
    acc = rom_fpu_check_exception(0U);
    acc = acq_ext_fpu_calc_2(mem_rd16(0x1EE5U, 0x0018U), 0U, 0U, 0U, 0U, 0U);
L_0a42:;
    return acc;
}

/* ============================================================================
 * BCC9:0A48 (phys 0xBD6D8..0xBD752, size=123B)
 * Extended acquisition class (Class 24): dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t acq_ext_dispatch_4(uint16_t trig_id)
{
    double fp_val = 0.0;
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBCC9U, ext_seg = 0xBCC9U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_acc; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x28)));
    if ((acc) != (0x1U)) { goto L_0aa5; }
    acc = (uint16_t)(trig_id);
    acc = (uint16_t)((acc) - (0x12CU));
    if ((uint16_t)(acc) > (uint16_t)(0x7U)) { goto L_0aa5; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0a84;
    case 1U: goto L_0a8b;
    case 2U: goto L_0aa5;
    case 3U: goto L_0a99;
    case 4U: goto L_0aa0;
    case 5U: goto L_0aa5;
    case 6U: goto L_0aa5;
    case 7U: goto L_0a92;
    default: break;
    }
L_0a84:;
    trig_id = (uint16_t)(0x13AU);
    goto L_0aa5;
L_0a8b:;
    trig_id = (uint16_t)(0x13BU);
    goto L_0aa5;
L_0a92:;
    trig_id = (uint16_t)(0x13CU);
    goto L_0aa5;
L_0a99:;
    trig_id = (uint16_t)(0x138U);
    goto L_0aa5;
L_0aa0:;
    trig_id = (uint16_t)(0x139U);
L_0aa5:;
    acc = param_meas_val_get(trig_id, 0x5U, frame_bp - 8, 0x1130U);
    fp_acc = fp_val;
    return acc;
}

/* ============================================================================
 * BCC9:0AC3 (phys 0xBD753..0xBD92F, size=477B)
 * Extended acquisition class (Class 24): dispatch (jump-table dispatch)
 * ============================================================================ */
uint16_t acq_ext_dispatch_5(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBCC9U, ext_seg = 0xBCC9U;
    (void)src_type; (void)chan_idx; (void)cur_val; (void)slot_idx; (void)status;
    acc = (uint16_t)(trig_id);
    acc = (uint16_t)((acc) - (0x12CU));
    if ((uint16_t)(acc) <= (uint16_t)(0x20U)) { goto L_0ad9; }
    goto L_0c9a;
L_0ad9:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0b24;
    case 1U: goto L_0b24;
    case 2U: goto L_0c9a;
    case 3U: goto L_0b24;
    case 4U: goto L_0b24;
    case 5U: goto L_0b24;
    case 6U: goto L_0b24;
    case 7U: goto L_0b24;
    case 8U: goto L_0b33;
    case 9U: goto L_0b24;
    case 10U: goto L_0c9a;
    case 11U: goto L_0c9a;
    case 12U: goto L_0c9a;
    case 13U: goto L_0c9a;
    case 14U: goto L_0c9a;
    case 15U: goto L_0c9a;
    case 16U: goto L_0c9a;
    case 17U: goto L_0b75;
    case 18U: goto L_0b75;
    case 19U: goto L_0b24;
    case 20U: goto L_0b24;
    case 21U: goto L_0b33;
    case 22U: goto L_0b24;
    case 23U: goto L_0b75;
    case 24U: goto L_0b75;
    case 25U: goto L_0b75;
    case 26U: goto L_0b75;
    case 27U: goto L_0b75;
    case 28U: goto L_0b24;
    case 29U: goto L_0b75;
    case 30U: goto L_0b75;
    case 31U: goto L_0b75;
    case 32U: goto L_0b75;
    default: break;
    }
L_0b24:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    dst_reg = (uint16_t)(0x02A4U);
    data_seg = 0x2766U;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)));
    goto L_0c73;
L_0b33:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    dst_reg = (uint16_t)(0x02A4U);
    data_seg = 0x2766U;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)));
    mem_wr16(0x2766U, 0x02A4U, (uint16_t)(acc));
    acc = rom_ipc_send(5U, 0xF004U, mem_rd16(0xBCC9U, (uint16_t)(0x1628)), mem_rd16(0xBCC9U, (uint16_t)(0x162a)), 0xAU, 0x1U);
    mem_wr16(0x2766U, 0x0228U, (uint16_t)((mem_rd16(0x2766U, 0x0228U)) - 1U));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    dst_reg = (uint16_t)(0x02A4U);
    data_seg = 0x2766U;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 4)));
    goto L_0c73;
L_0b75:;
    status = (uint16_t)(0x8U);
    slot_idx = (uint16_t)(0x0U);
    cur_val = (uint16_t)(0x0U);
    acc = param_channel_cfg_set(mem_rd16(0x1EE5U, 0x0018U), 0x31U, frame_bp - 2, 0x1130U);
    acc = param_channel_cfg_set(mem_rd16(0x1EE5U, 0x0018U), 0x30U, frame_bp - 4, 0x1130U);
    acc = param_channel_cfg_set(mem_rd16(0x1EE5U, 0x0018U), 0x2EU, frame_bp - 6, 0x1130U);
    if ((trig_id) == (0x14CU)) { goto L_0bd6; }
    goto L_0c9a;
L_0bd6:;
    src_reg = (uint16_t)(0x0260U);
    ext_seg = 0x2766U;
    dst_reg = (uint16_t)(0x02A4U);
    data_seg = 0x2766U;
    acc = (uint16_t)(mem_rd16(0x2766U, 0x0260U));
    mem_wr16(0x2766U, 0x02A4U, (uint16_t)(acc));
    acc = rom_ipc_send(5U, 0xF004U, mem_rd16(0xBCC9U, (uint16_t)(0x1628)), mem_rd16(0xBCC9U, (uint16_t)(0x162a)), 0xAU, 0x1U);
    mem_wr16(0x2766U, 0x0228U, (uint16_t)((mem_rd16(0x2766U, 0x0228U)) - 1U));
    acc = (uint16_t)(mem_rd16(0x1EECU, 0x0000U));
    if ((int16_t)(acc) < (int16_t)(0x8U)) { goto L_0c19; }
    goto L_0c9a;
L_0c19:;
    if ((acc) == (mem_rd16(0x1EE5U, 0x0018U))) { goto L_0c66; }
    acc = param_channel_cfg_set(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0x31U, frame_bp - 2, 0x1130U);
    acc = param_channel_cfg_set(mem_rd16(0x1EECU, 0x0000U), 0x30U, frame_bp - 4, 0x1130U);
    acc = param_channel_cfg_set(mem_rd16(0x1EECU, 0x0000U), 0x2EU, frame_bp - 6, 0x1130U);
L_0c66:;
    src_reg = (uint16_t)(0x0262U);
    ext_seg = 0x2766U;
    dst_reg = (uint16_t)(0x02A4U);
    data_seg = 0x2766U;
    acc = (uint16_t)(mem_rd16(0x2766U, 0x0262U));
L_0c73:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = rom_ipc_send(5U, 0xF004U, mem_rd16(0xBCC9U, (uint16_t)(0x1628)), mem_rd16(0xBCC9U, (uint16_t)(0x162a)), 0xAU, 0x1U);
    mem_wr16(0x2766U, 0x0228U, (uint16_t)((mem_rd16(0x2766U, 0x0228U)) - 1U));
L_0c9a:;
    return acc;
}

/* ============================================================================
 * BCC9:0CA0 (phys 0xBD930..0xBD956, size=39B)
 * Extended acquisition class (Class 24): ipc_send
 * ============================================================================ */
uint16_t acq_ext_ipc_send(void)
{
    uint16_t acc = 0U;
    acc = rom_ipc_send(5U, 0xF004U, mem_rd16(0xBCC9U, (uint16_t)(0x162c)), mem_rd16(0xBCC9U, (uint16_t)(0x162e)), 0xAU, 0x1U);
    return acc;
}

/* ============================================================================
 * BCC9:0CC7 (phys 0xBD957..0xBD98C, size=54B)
 * Extended acquisition class (Class 24): eval
 * ============================================================================ */
uint16_t acq_ext_eval(uint16_t trig_id)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, data_seg = 0xBCC9U;
    (void)data_reg;
    status = (uint16_t)(0x0U);
L_0cd2:;
    if ((int16_t)(status) >= (int16_t)(0x2DU)) { goto L_0cf7; }
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCC9U, (uint16_t)(0x15fe))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBCC9U, (uint16_t)(0x15fa))));
    data_seg = (uint16_t)(mem_rd16(0xBCC9U, (uint16_t)(0x15fc)));
    acc = (uint16_t)(trig_id);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(acc));
    status = (uint16_t)((status) + 1U);
    goto L_0cd2;
L_0cf7:;
    return acc;
}

/* ============================================================================
 * BCC9:0CFD (phys 0xBD98D..0xBDA2D, size=161B)
 * Extended acquisition class (Class 24): fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t acq_ext_fpu_calc(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0xBCC9U, ext_seg = 0xBCC9U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)src_type; (void)chan_idx; (void)level_val; (void)fp_acc; (void)fp_tmp; (void)src_reg; (void)dst_reg; (void)data_seg; (void)ext_seg;
    fp_acc = (double)(int16_t)(trig_id);
    acc = rom_fpu_check_exception(4U, mem_rd16(0x2766U, 0x0266U), mem_rd16(0x2766U, 0x0268U), mem_rd16(0x2766U, 0x026AU), mem_rd16(0x2766U, 0x026CU));
    acc = boxcar_fpu_scale_4(0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U);
    status = (uint16_t)(acc);
    acc = boxcar_eval(acc);
    status = (uint16_t)(acc);
    acc = (uint16_t)((acc) - 1U);
    acc = (uint16_t)((acc) - 1U);
    status = (uint16_t)(acc);
    if ((int16_t)(status) >= (int16_t)(0x0U)) { goto L_0d49; }
    status = (uint16_t)(0x0U);
L_0d49:;
    acc = (uint16_t)(status);
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x2766U, 0x0232U));
    slot_idx = (uint16_t)(acc);
    src_reg = (uint16_t)(0x022CU);
    ext_seg = 0x2766U;
    dst_reg = (uint16_t)(0x0230U);
    data_seg = 0x2766U;
    acc = (uint16_t)(status);
    { int16_t divisor = (int16_t)(mem_rd16(0x2766U, 0x0230U)); if (divisor != 0) { int32_t numer = ((int32_t)(int16_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    acc = (uint16_t)((acc) + (mem_rd16(0x2766U, 0x022CU)));
    acc = (uint16_t)((acc) + (slot_idx));
    status = (uint16_t)(acc);
    if ((int16_t)(acc) >= (int16_t)(mem_rd16(0x2766U, 0x022CU))) { goto L_0d84; }
    acc = (uint16_t)(mem_rd16(0x2766U, 0x022CU));
    status = (uint16_t)(acc);
L_0d84:;
    dst_reg = (uint16_t)(0x022AU);
    data_seg = 0x2766U;
    acc = (uint16_t)(status);
    if ((int16_t)(acc) <= (int16_t)(mem_rd16(0x2766U, 0x022AU))) { goto L_0d95; }
    acc = (uint16_t)(mem_rd16(0x2766U, 0x022AU));
    status = (uint16_t)(acc);
L_0d95:;
    acc = (uint16_t)(status);
    return acc;
}

/* ============================================================================
 * BCC9:0D9E (phys 0xBDA2E..0xBDB44, size=279B)
 * Extended acquisition class (Class 24): fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t acq_ext_fpu_scale(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope, uint16_t mode)
{
    uint16_t cur_val = 0U;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBCC9U, ext_seg = 0xBCC9U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)src_type; (void)chan_idx; (void)level_val; (void)slope; (void)mode; (void)cur_val; (void)tmp_val; (void)fp_tmp; (void)src_reg; (void)ext_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    acc = (uint16_t)(mem_rd16(0x2766U, 0x0234U));
    if ((acc) != (0x1U)) { goto L_0dfd; }
    dst_reg = (uint16_t)(0x024CU);
    data_seg = 0x2766U;
    fp_acc = (double)(int16_t)(trig_id);
    cmp_lhs = (((double)(int16_t)(trig_id)) < (mem_fpu_rd64(0x2766U, 0x024CU))) ? 0U : ((((double)(int16_t)(trig_id)) > (mem_fpu_rd64(0x2766U, 0x024CU))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_0dd9; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x2U));
    acc = (uint16_t)(0x28U);
    goto L_0eaf;
L_0dd9:;
    dst_reg = (uint16_t)(0x0254U);
    data_seg = 0x2766U;
    fp_acc = (double)(int16_t)(trig_id);
    cmp_lhs = (((double)(int16_t)(trig_id)) < (mem_fpu_rd64(0x2766U, 0x0254U))) ? 0U : ((((double)(int16_t)(trig_id)) > (mem_fpu_rd64(0x2766U, 0x0254U))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_0dfd; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x3U));
    acc = (uint16_t)(mem_rd16(0x2766U, 0x022EU));
    goto L_0eaf;
L_0dfd:;
    acc = meas_desc_get_record(mem_rd16(0x1EE5U, 0x0018U), frame_bp - 0x68, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x68);
    data_reg = (uint16_t)(0x1130U);
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6c) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x38))) == (0x0U)) { goto L_0e32; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3e)));
    if ((acc) == (0x148U)) { goto L_0e32; }
    if ((acc) != (0x14CU)) { goto L_0e42; }
L_0e32:;
    dst_reg = (uint16_t)(0x024CU);
    data_seg = 0x2766U;
    fp_acc = mem_fpu_rd64(0x2766U, 0x024CU);
    fp_acc = ((double)(int16_t)(trig_id) - mem_fpu_rd64(0x2766U, 0x024CU));
    trig_id = (uint16_t)(int16_t)(fp_acc);
L_0e42:;
    acc = (uint16_t)(mem_rd16(0x2766U, 0x022EU));
    acc = (uint16_t)((acc) - (0x27U));
    acc = rom_fpu_load_i16(1U, acc);
    fp_scale = (fp_acc);
    src_reg = (uint16_t)(0x0244U);
    ext_seg = 0x2766U;
    dst_reg = (uint16_t)(0x0238U);
    data_seg = 0x2766U;
    fp_acc = (double)(int16_t)mem_rd16(0x2766U, 0x0238U);
    fp_acc = ((double)(int16_t)mem_rd16(0x2766U, 0x0238U) * mem_fpu_rd64(0x2766U, 0x0244U));
    fp_val = (fp_acc);
    fp_acc = (double)(int16_t)(trig_id);
    fp_acc = ((double)(int16_t)(trig_id) / fp_val);
    fp_acc = (fp_acc * fp_scale);
    fp_acc = (fp_acc + mem_fpu_rd64_bits(mem_rd64(0xBCC9U, (uint16_t)(0x1658))));
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    acc = (uint16_t)((acc) + (0x28U));
    status = (uint16_t)(acc);
    if ((int16_t)(acc) <= (int16_t)(mem_rd16(0x2766U, 0x022EU))) { goto L_0ea1; }
    acc = (uint16_t)(mem_rd16(0x2766U, 0x022EU));
    status = (uint16_t)(acc);
L_0ea1:;
    if ((int16_t)(status) >= (int16_t)(0x28U)) { goto L_0eac; }
    status = (uint16_t)(0x28U);
L_0eac:;
    acc = (uint16_t)(status);
L_0eaf:;
    return acc;
}

/* ============================================================================
 * BCC9:0EB5 (phys 0xBDB45..0xBDBAE, size=106B)
 * Extended acquisition class (Class 24): fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t acq_ext_fpu_scale_2(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBCC9U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)src_type; (void)chan_idx; (void)level_val; (void)fp_tmp; (void)dst_reg; (void)data_seg;
    if ((slope) != (0x1U)) { goto L_0ed1; }
    dst_reg = (uint16_t)(0x024CU);
    data_seg = 0x2766U;
    fp_acc = mem_fpu_rd64(0x2766U, 0x024CU);
    fp_acc = ((double)(int16_t)(trig_id) - mem_fpu_rd64(0x2766U, 0x024CU));
    trig_id = (uint16_t)(int16_t)(fp_acc);
L_0ed1:;
    acc = param_channel_cfg_get(mem_rd16(0x1EE5U, 0x0018U), 0x24U, frame_bp - 2, 0x1130U);
    dst_reg = (uint16_t)(0x0244U);
    data_seg = 0x2766U;
    fp_acc = (double)(int16_t)(trig_id);
    fp_acc = ((double)(int16_t)(trig_id) / mem_fpu_rd64(0x2766U, 0x0244U));
    fp_acc = (fp_acc + mem_fpu_rd64_bits(mem_rd64(0xBCC9U, (uint16_t)(0x1658))));
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    status = (uint16_t)((status) + (acc));
    if ((int16_t)(status) >= (int16_t)(0x0U)) { goto L_0f16; }
    status = (uint16_t)(0x0U);
L_0f16:;
    acc = (uint16_t)(status);
    return acc;
}

/* ============================================================================
 * BCC9:0F1F (phys 0xBDBAF..0xBDCBF, size=273B)
 * Extended acquisition class (Class 24): fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t acq_ext_fpu_calc_2(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope, uint16_t mode)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBCC9U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)chan_idx; (void)level_val; (void)slope; (void)attr_val; (void)flags; (void)fp_acc; (void)fp_tmp;
    limit_val = (uint16_t)(0x0U);
    if ((mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x1c))) != (0x8U)) { goto L_0f3a; }
    tmp_val = (uint16_t)(0x0U);
    goto L_1016;
L_0f3a:;
    acc = meas_desc_get_record(mem_rd16(0x1EE5U, 0x0018U), frame_bp - 0x70, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x70);
    data_reg = (uint16_t)(0x1130U);
    flags = (uint16_t)(acc);
    attr_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x74)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x74) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x38))) == (0x0U)) { goto L_0f6f; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3e)));
    if ((acc) == (0x148U)) { goto L_0f6f; }
    if ((acc) != (0x14CU)) { goto L_0f74; }
L_0f6f:;
    limit_val = (uint16_t)(0x1U);
L_0f74:;
    acc = param_trace_state_get(mem_rd16(0x1EE5U, 0x0018U), 0x3U, frame_bp - 2, 0x1130U);
    acc = param_probe_cfg_get(status, 0U, frame_bp - 4, 0x1130U);
    fp_acc = (double)(int16_t)(src_type);
    acc = rom_fpu_check_exception(1U, limit_val);
    acc = acq_ext_fpu_scale_2(0U, 0U, 0U, 0U, 0U);
    cur_val = (uint16_t)(acc);
    fp_acc = (double)(int16_t)(mode);
    acc = rom_fpu_check_exception(1U, limit_val);
    acc = acq_ext_fpu_scale_2(0U, 0U, 0U, 0U, 0U);
    acc = (uint16_t)((acc) - (cur_val));
    tmp_val = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x74)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x74) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x38))) != (0x0U)) { goto L_0fe3; }
    if ((slot_idx) != (0x200U)) { goto L_0fe3; }
    cur_val = (uint16_t)((cur_val) + 1U);
L_0fe3:;
    if ((int16_t)(tmp_val) >= (int16_t)(0x1U)) { goto L_0fee; }
    tmp_val = (uint16_t)(0x1U);
L_0fee:;
    acc = param_channel_cfg_set(trig_id, 0x2FU, frame_bp - 6, 0x1130U);
    acc = param_channel_cfg_set(trig_id, 0x31U, frame_bp + 0x1c, 0x1130U);
L_1016:;
    acc = param_channel_cfg_set(trig_id, 0x30U, frame_bp - 8, 0x1130U);
    return acc;
}

/* ============================================================================
 * BCC9:1030 (phys 0xBDCC0..0xBDD40, size=129B)
 * Extended acquisition class (Class 24): ipc_send (80287 FPU)
 * ============================================================================ */
uint16_t acq_ext_ipc_send_2(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope, uint16_t mode)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, data_seg = 0xBCC9U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)src_type; (void)chan_idx; (void)level_val; (void)fp_acc; (void)fp_tmp; (void)dst_reg; (void)data_seg;
    fp_acc = (double)(int16_t)(trig_id);
    acc = rom_fpu_check_exception(1U, acc);
    acc = acq_ext_fpu_calc(0U, 0U, 0U, 0U);
    status = (uint16_t)(acc);
    dst_reg = (uint16_t)(0x0276U);
    data_seg = 0x2766U;
    acc = (uint16_t)(mode);
    mem_wr16(0x2766U, 0x0276U, (uint16_t)(acc));
    mem_wr16(0x2766U, 0x0278U, (uint16_t)(0x28U));
    dst_reg = (uint16_t)(0x027AU);
    data_seg = 0x2766U;
    acc = (uint16_t)(status);
    mem_wr16(0x2766U, 0x027AU, (uint16_t)(acc));
    mem_wr16(0x2766U, 0x027CU, (uint16_t)(0x227U));
    dst_reg = (uint16_t)(0x027EU);
    data_seg = 0x2766U;
    acc = (uint16_t)(status);
    mem_wr16(0x2766U, 0x027EU, (uint16_t)(acc));
    mem_wr16(0x2766U, 0x0280U, (uint16_t)(0x8U));
    dst_reg = (uint16_t)(0x0282U);
    data_seg = 0x2766U;
    acc = (uint16_t)(slope);
    mem_wr16(0x2766U, 0x0282U, (uint16_t)(acc));
    acc = rom_ipc_send(5U, 0xF004U, mem_rd16(0xBCC9U, (uint16_t)(0x167c)), mem_rd16(0xBCC9U, (uint16_t)(0x167e)), 0x16U, 0x1U);
    return acc;
}

/* ============================================================================
 * BCC9:10B1 (phys 0xBDD41..0xBDD9B, size=91B)
 * Extended acquisition class (Class 24): ipc_send (80287 FPU)
 * ============================================================================ */
uint16_t acq_ext_ipc_send_3(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, data_seg = 0xBCC9U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)src_type; (void)chan_idx; (void)level_val; (void)fp_acc; (void)fp_tmp; (void)dst_reg; (void)data_seg;
    fp_acc = (double)(int16_t)(trig_id);
    acc = rom_fpu_check_exception(1U, acc);
    acc = acq_ext_fpu_calc(0U, 0U, 0U, 0U);
    status = (uint16_t)(acc);
    dst_reg = (uint16_t)(0x028CU);
    data_seg = 0x2766U;
    acc = (uint16_t)(slope);
    mem_wr16(0x2766U, 0x028CU, (uint16_t)(acc));
    mem_wr16(0x2766U, 0x028EU, (uint16_t)(0x28U));
    dst_reg = (uint16_t)(0x0290U);
    data_seg = 0x2766U;
    acc = (uint16_t)(status);
    mem_wr16(0x2766U, 0x0290U, (uint16_t)(acc));
    acc = rom_ipc_send(5U, 0xF004U, mem_rd16(0xBCC9U, (uint16_t)(0x168c)), mem_rd16(0xBCC9U, (uint16_t)(0x168e)), 0xEU, 0x1U);
    return acc;
}

/* ============================================================================
 * BCC9:110C (phys 0xBDD9C..0xBDE36, size=155B)
 * Extended acquisition class (Class 24): ipc_send (80287 FPU)
 * ============================================================================ */
uint16_t acq_ext_ipc_send_4(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope, uint16_t mode, uint16_t flags, uint16_t aux_cfg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBCC9U, ext_seg = 0xBCC9U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)src_type; (void)chan_idx; (void)level_val; (void)fp_acc; (void)fp_tmp; (void)src_reg; (void)ext_seg;
    fp_acc = (double)(int16_t)(trig_id);
    acc = rom_fpu_check_exception(3U, flags, aux_cfg, acc);
    acc = acq_ext_fpu_scale(0U, 0U, 0U, 0U, 0U, 0U);
    status = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x16)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x16) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg))) != (0x0U)) { goto L_11a1; }
    dst_reg = (uint16_t)(0x0276U);
    data_seg = 0x2766U;
    acc = (uint16_t)(mode);
    mem_wr16(0x2766U, 0x0276U, (uint16_t)(acc));
    dst_reg = (uint16_t)(0x0278U);
    data_seg = 0x2766U;
    acc = (uint16_t)(status);
    mem_wr16(0x2766U, 0x0278U, (uint16_t)(acc));
    src_reg = (uint16_t)(0x022CU);
    ext_seg = 0x2766U;
    dst_reg = (uint16_t)(0x027AU);
    data_seg = 0x2766U;
    acc = (uint16_t)(mem_rd16(0x2766U, 0x022CU));
    mem_wr16(0x2766U, 0x027AU, (uint16_t)(acc));
    dst_reg = (uint16_t)(0x027CU);
    data_seg = 0x2766U;
    acc = (uint16_t)(status);
    mem_wr16(0x2766U, 0x027CU, (uint16_t)(acc));
    src_reg = (uint16_t)(0x022AU);
    ext_seg = 0x2766U;
    dst_reg = (uint16_t)(0x027EU);
    data_seg = 0x2766U;
    acc = (uint16_t)(mem_rd16(0x2766U, 0x022AU));
    mem_wr16(0x2766U, 0x027EU, (uint16_t)(acc));
    mem_wr16(0x2766U, 0x0280U, (uint16_t)(0x8U));
    dst_reg = (uint16_t)(0x0282U);
    data_seg = 0x2766U;
    acc = (uint16_t)(slope);
    mem_wr16(0x2766U, 0x0282U, (uint16_t)(acc));
    acc = rom_ipc_send(5U, 0xF004U, mem_rd16(0xBCC9U, (uint16_t)(0x167c)), mem_rd16(0xBCC9U, (uint16_t)(0x167e)), 0x16U, 0x1U);
L_11a1:;
    return acc;
}

/* ============================================================================
 * BCC9:11A7 (phys 0xBDE37..0xBDF52, size=284B)
 * Extended acquisition class (Class 24): ipc_send (80287 FPU)
 * ============================================================================ */
uint16_t acq_ext_ipc_send_5(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope, uint16_t mode, uint16_t flags, uint16_t aux_cfg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBCC9U, ext_seg = 0xBCC9U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)src_type; (void)chan_idx; (void)level_val; (void)mode; (void)flags; (void)fp_acc; (void)fp_tmp; (void)src_reg; (void)ext_seg;
    fp_acc = (double)(int16_t)(trig_id);
    acc = rom_fpu_check_exception(2U, frame_bp - 4, 0x1130U);
    acc = acq_ext_fpu_scale(0U, 0U, 0U, 0U, 0U, 0U);
    status = (uint16_t)(acc);
    if ((slot_idx) != (0x0U)) { goto L_120e; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x14)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x14) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg))) != (0x0U)) { goto L_120e; }
    dst_reg = (uint16_t)(0x028CU);
    data_seg = 0x2766U;
    acc = (uint16_t)(slope);
    mem_wr16(0x2766U, 0x028CU, (uint16_t)(acc));
    dst_reg = (uint16_t)(0x028EU);
    data_seg = 0x2766U;
    acc = (uint16_t)(status);
    mem_wr16(0x2766U, 0x028EU, (uint16_t)(acc));
    src_reg = (uint16_t)(0x022CU);
    ext_seg = 0x2766U;
    dst_reg = (uint16_t)(0x0290U);
    data_seg = 0x2766U;
    acc = (uint16_t)(mem_rd16(0x2766U, 0x022CU));
    mem_wr16(0x2766U, 0x0290U, (uint16_t)(acc));
    goto L_12a9;
L_120e:;
    if ((slot_idx) == (0x0U)) { goto L_123a; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x14)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x14) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg))) != (0x0U)) { goto L_123a; }
    dst_reg = (uint16_t)(0x02A4U);
    data_seg = 0x2766U;
    acc = (uint16_t)(slope);
    mem_wr16(0x2766U, 0x02A4U, (uint16_t)(acc));
    goto L_12a9;
L_123a:;
    if ((slot_idx) != (0x0U)) { goto L_12b5; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x14)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x14) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg))) == (0x0U)) { goto L_12b5; }
    dst_reg = (uint16_t)(0x0276U);
    data_seg = 0x2766U;
    acc = (uint16_t)(slope);
    mem_wr16(0x2766U, 0x0276U, (uint16_t)(acc));
    dst_reg = (uint16_t)(0x0278U);
    data_seg = 0x2766U;
    acc = (uint16_t)(status);
    mem_wr16(0x2766U, 0x0278U, (uint16_t)(acc));
    src_reg = (uint16_t)(0x022CU);
    ext_seg = 0x2766U;
    dst_reg = (uint16_t)(0x027AU);
    data_seg = 0x2766U;
    acc = (uint16_t)(mem_rd16(0x2766U, 0x022CU));
    mem_wr16(0x2766U, 0x027AU, (uint16_t)(acc));
    dst_reg = (uint16_t)(0x027CU);
    data_seg = 0x2766U;
    acc = (uint16_t)(status);
    mem_wr16(0x2766U, 0x027CU, (uint16_t)(acc));
    src_reg = (uint16_t)(0x022AU);
    ext_seg = 0x2766U;
    dst_reg = (uint16_t)(0x027EU);
    data_seg = 0x2766U;
    acc = (uint16_t)(mem_rd16(0x2766U, 0x022AU));
    mem_wr16(0x2766U, 0x027EU, (uint16_t)(acc));
    mem_wr16(0x2766U, 0x0280U, (uint16_t)(0x8U));
    dst_reg = (uint16_t)(0x0282U);
    data_seg = 0x2766U;
    acc = (uint16_t)(aux_cfg);
    mem_wr16(0x2766U, 0x0282U, (uint16_t)(acc));
L_12a9:;
    acc = rom_ipc_send(1U, 0xF004U);
L_12b5:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x14)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x14) + 2U));
    acc = (uint16_t)(slot_idx);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * BCC9:12C3 (phys 0xBDF53..0xBDF7F, size=45B)
 * Extended acquisition class (Class 24): get_state
 * ============================================================================ */
uint16_t acq_ext_get_state(void)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0xBCC9U, ext_seg = 0xBCC9U;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x28))) != (0x0U)) { goto L_12dd; }
    dst_reg = (uint16_t)(0x0018U);
    data_seg = 0x1EE5U;
    goto L_12e2;
L_12dd:;
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1EECU;
L_12e2:;
    acc = acq_ext_query_param(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    return acc;
}

/* ============================================================================
 * BCC9:12F0 (phys 0xBDF80..0xBE265, size=742B)
 * Extended acquisition class (Class 24): query_param (80287 FPU)
 * ============================================================================ */
uint16_t acq_ext_query_param(uint16_t trig_id)
{
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBCC9U, ext_seg = 0xBCC9U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp; (void)src_reg; (void)ext_seg;
    dst_reg = (uint16_t)(0x0018U);
    data_seg = 0x1EE5U;
    acc = (uint16_t)(trig_id);
    if ((acc) != (mem_rd16(0x1EE5U, 0x0018U))) { goto L_133c; }
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1EE5U;
    fp_acc = mem_fpu_rd64(0x1EE5U, 0x0000U);
    fp_val = (mem_fpu_rd64(0x1EE5U, 0x0000U));
    dst_reg = (uint16_t)(0x0008U);
    data_seg = 0x1EE5U;
    fp_acc = mem_fpu_rd64(0x1EE5U, 0x0008U);
    fp_scale = (mem_fpu_rd64(0x1EE5U, 0x0008U));
    acc = (uint16_t)(mem_rd16(0xBCC9U, (uint16_t)(0x1698)));
    data_reg = (uint16_t)(mem_rd16(0xBCC9U, (uint16_t)(0x169a)));
    mem_wr16(0x2766U, 0x0266U, (uint16_t)(acc));
    mem_wr16(0x2766U, 0x0268U, (uint16_t)(data_reg));
    acc = (uint16_t)(mem_rd16(0xBCC9U, (uint16_t)(0x169c)));
    data_reg = (uint16_t)(mem_rd16(0xBCC9U, (uint16_t)(0x169e)));
    goto L_1372;
L_133c:;
    dst_reg = (uint16_t)(0x0002U);
    data_seg = 0x1EECU;
    fp_acc = mem_fpu_rd64(0x1EECU, 0x0002U);
    fp_val = (mem_fpu_rd64(0x1EECU, 0x0002U));
    dst_reg = (uint16_t)(0x000AU);
    data_seg = 0x1EECU;
    fp_acc = mem_fpu_rd64(0x1EECU, 0x000AU);
    fp_scale = (mem_fpu_rd64(0x1EECU, 0x000AU));
    acc = (uint16_t)(mem_rd16(0xBCC9U, (uint16_t)(0x16a8)));
    data_reg = (uint16_t)(mem_rd16(0xBCC9U, (uint16_t)(0x16aa)));
    mem_wr16(0x2766U, 0x0266U, (uint16_t)(acc));
    mem_wr16(0x2766U, 0x0268U, (uint16_t)(data_reg));
    acc = (uint16_t)(mem_rd16(0xBCC9U, (uint16_t)(0x16ac)));
    data_reg = (uint16_t)(mem_rd16(0xBCC9U, (uint16_t)(0x16ae)));
L_1372:;
    mem_wr16(0x2766U, 0x026AU, (uint16_t)(acc));
    mem_wr16(0x2766U, 0x026CU, (uint16_t)(data_reg));
    acc = param_inst_master_get(0U, 0x1U, mem_rd16(0xBCC9U, (uint16_t)(0x16b0)), mem_rd16(0xBCC9U, (uint16_t)(0x16b2)));
    acc = (uint16_t)(mem_rd16(0x2766U, 0x0264U));
    if ((acc) != (0x1U)) { goto L_13be; }
    mem_wr16(0x2766U, 0x0230U, (uint16_t)(0x2U));
    mem_wr16(0x2766U, 0x022CU, (uint16_t)(0x90U));
    mem_wr16(0x2766U, 0x022AU, (uint16_t)(0x28EU));
    goto L_1406;
L_13be:;
    mem_wr16(0x2766U, 0x0230U, (uint16_t)(0x4U));
    acc = param_cursor_cfg_get(trig_id, 0U, frame_bp - 0x16, 0x1130U);
    if ((slot_idx) != (0x1U)) { goto L_13f4; }
    mem_wr16(0x2766U, 0x022CU, (uint16_t)(0x1B0U));
    mem_wr16(0x2766U, 0x022AU, (uint16_t)(0x2B0U));
    goto L_1406;
L_13f4:;
    mem_wr16(0x2766U, 0x022CU, (uint16_t)(0x90U));
    mem_wr16(0x2766U, 0x022AU, (uint16_t)(0x190U));
L_1406:;
    mem_wr16(0x2766U, 0x022EU, (uint16_t)(0x227U));
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x5U, 0x27U, trig_id, mem_rd16(0xBCC9U, (uint16_t)(0x1654))); /* param_db_get */
    acc = (uint16_t)(mem_rd16(0x2766U, 0x0238U));
    if ((acc) == (0x1000U)) { goto L_143d; }
    if ((acc) != (0x2000U)) { goto L_146f; }
L_143d:;
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x23U, 0x16U, trig_id, frame_bp - 0x14); /* param_db_get */
    fp_acc = (double)(int16_t)(status);
    cmp_lhs = (((double)(int16_t)(status)) < (mem_fpu_rd64_bits(mem_rd64(0xBCC9U, (uint16_t)(0x16b4))))) ? 0U : ((((double)(int16_t)(status)) > (mem_fpu_rd64_bits(mem_rd64(0xBCC9U, (uint16_t)(0x16b4))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_146f; }
    mem_wr16(0x2766U, 0x022EU, (uint16_t)(0x1C1U));
L_146f:;
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x23U, 0x15U, trig_id, mem_rd16(0xBCC9U, (uint16_t)(0x1640))); /* param_db_get */
    acc = (uint16_t)(mem_rd16(0x2766U, 0x0234U));
    if ((acc) == (0x1U)) { goto L_149b; }
    goto L_1535;
L_149b:;
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x2U, 0x24U, trig_id, mem_rd16(0xBCC9U, (uint16_t)(0x16bc))); /* param_db_get */
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x2U, 0x4U, trig_id, mem_rd16(0xBCC9U, (uint16_t)(0x1654))); /* param_db_get */
    dst_reg = (uint16_t)(0x0236U);
    data_seg = 0x2766U;
    fp_acc = (double)(int16_t)mem_rd16(0x2766U, 0x0236U);
    fp_acc = ((double)(int16_t)mem_rd16(0x2766U, 0x0236U) * fp_val);
    fp_acc = (fp_acc + fp_scale);
    dst_reg = (uint16_t)(0x024CU);
    data_seg = 0x2766U;
    mem_fpu_wr64(0x2766U, 0x024CU, (fp_acc));
    acc = (uint16_t)(mem_rd16(0x2766U, 0x022EU));
    if ((acc) != (0x1C1U)) { goto L_151b; }
    dst_reg = (uint16_t)(0x0238U);
    data_seg = 0x2766U;
    fp_acc = (double)(int16_t)mem_rd16(0x2766U, 0x0238U);
    fp_acc = ((double)(int16_t)mem_rd16(0x2766U, 0x0238U) * mem_fpu_rd64_bits(mem_rd64(0xBCC9U, (uint16_t)(0x16c0))));
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    mem_wr16(0x2766U, 0x0238U, (uint16_t)(acc));
L_151b:;
    src_reg = (uint16_t)(0x0236U);
    ext_seg = 0x2766U;
    acc = (uint16_t)(mem_rd16(0x2766U, 0x0238U));
    acc = (uint16_t)((acc) + (mem_rd16(0x2766U, 0x0236U)));
    acc = rom_fpu_load_i16(1U, acc);
    goto L_1549;
L_1535:;
    fp_acc = fp_scale;
    dst_reg = (uint16_t)(0x024CU);
    data_seg = 0x2766U;
    mem_fpu_wr64(0x2766U, 0x024CU, (fp_scale));
    dst_reg = (uint16_t)(0x0238U);
    data_seg = 0x2766U;
    fp_acc = (double)(int16_t)mem_rd16(0x2766U, 0x0238U);
L_1549:;
    fp_acc = (fp_acc * fp_val);
    fp_acc = (fp_acc + fp_scale);
    dst_reg = (uint16_t)(0x0254U);
    data_seg = 0x2766U;
    mem_fpu_wr64(0x2766U, 0x0254U, (fp_acc));
    acc = param_cursor_cfg_get(trig_id, 0x1FU, mem_rd16(0xBCC9U, (uint16_t)(0x1634)), mem_rd16(0xBCC9U, (uint16_t)(0x1636)));
    acc = (uint16_t)(mem_rd16(0x2766U, 0x0264U));
    if ((acc) != (0x1U)) { goto L_158c; }
    acc = (uint16_t)(mem_rd16(0x2766U, 0x0232U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCC9U, (uint16_t)(0x16c8))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    goto L_15ac;
L_158c:;
    dst_reg = (uint16_t)(0x0232U);
    data_seg = 0x2766U;
    fp_acc = (double)(int16_t)mem_rd16(0x2766U, 0x0232U);
    fp_acc = ((double)(int16_t)mem_rd16(0x2766U, 0x0232U) * mem_fpu_rd64_bits(mem_rd64(0xBCC9U, (uint16_t)(0x16ca))));
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    dst_reg = (uint16_t)(0x0232U);
    data_seg = 0x2766U;
L_15ac:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    fp_acc = fp_scale;
    dst_reg = (uint16_t)(0x023AU);
    data_seg = 0x2766U;
    mem_fpu_wr64(0x2766U, 0x023AU, (fp_scale));
    dst_reg = (uint16_t)(0x0242U);
    data_seg = 0x2766U;
    acc = (uint16_t)(trig_id);
    mem_wr16(0x2766U, 0x0242U, (uint16_t)(acc));
    fp_acc = fp_val;
    dst_reg = (uint16_t)(0x0244U);
    data_seg = 0x2766U;
    mem_fpu_wr64(0x2766U, 0x0244U, (fp_val));
    return acc;
}

/* ============================================================================
 * BE37:0000 (phys 0xBE370..0xBE38D, size=30B)
 * Undefined readout helper: get_state
 * ============================================================================ */
uint16_t readout_undef_a_get_state(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t acc = 0U, cnt_reg = 0U, data_reg = 0U;
    (void)data_reg;
    acc = (uint16_t)(meas_id);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x4U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) >> (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    chan_id = (uint16_t)((chan_id) + (acc));
    meas_id = (uint16_t)((meas_id) & (0xFU));
    acc = (uint16_t)(meas_id);
    data_reg = (uint16_t)(chan_id);
    return acc;
}

/* ============================================================================
 * BE39:0000 (phys 0xBE390..0xBE4A1, size=274B)
 * Executive command opcode 88 handler: Undefined readout string handler (process)
 * ============================================================================ */
uint16_t exec_cmd_088_readout_undef_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBE39U, ext_seg = 0xBE39U;
    (void)msg_off; (void)msg_seg; (void)cur_val; (void)slot_idx;
    status = (uint16_t)(0x0U);
L_000d:;
    if ((int16_t)(status) < (int16_t)(0xBU)) { goto L_0016; }
    goto L_00a6;
L_0016:;
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE39U, (uint16_t)(0x3e2))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE39U, (uint16_t)(0x3de))));
    data_seg = (uint16_t)(mem_rd16(0xBE39U, (uint16_t)(0x3e0)));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE39U, (uint16_t)(0x3e2))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE39U, (uint16_t)(0x3de))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(0x0U));
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE39U, (uint16_t)(0x3e2))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE39U, (uint16_t)(0x3de))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xe), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(0x0U));
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE39U, (uint16_t)(0x3e2))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xBE39U, (uint16_t)(0x3de))));
    data_reg = (uint16_t)(mem_rd16(0xBE39U, (uint16_t)(0x3e0)));
    base_reg = (uint16_t)(acc);
    acc = (uint16_t)(base_reg);
    acc = (uint16_t)((acc) + (0x1U));
    acc = rom_str_ncopy(5U, acc, data_reg, 0x3F0U, 0xBE39U, 0xAU);
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE39U, (uint16_t)(0x3e2))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE39U, (uint16_t)(0x3de))));
    data_seg = (uint16_t)(mem_rd16(0xBE39U, (uint16_t)(0x3e0)));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0xb), (uint8_t)(0x0U));
    status = (uint16_t)((status) + 1U);
    goto L_000d;
L_00a6:;
    slot_idx = (uint16_t)(0x0U);
    acc = param_inst_master_set(0U, 0x16U, frame_bp - 4, 0x1130U);
    acc = readout_undef_a_get_state(mem_rd16(0xBE39U, (uint16_t)(0x3e8)), mem_rd16(0xBE39U, (uint16_t)(0x3ea)));
    mem_wr16(0x3C00U, 0x2CB6U, (uint16_t)(acc));
    mem_wr16(0x3C00U, 0x2CB8U, (uint16_t)(data_reg));
    acc = rom_switch_ram_bank(1U, 0x2U);
    cur_val = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    acc = rom_switch_ram_bank(1U, acc);
    mem_wr16(0x3C00U, 0x2BECU, (uint16_t)(0xC000U));
    mem_wr16(0x3C00U, 0x2BEEU, (uint16_t)(0x1U));
    return acc;
}

/* ============================================================================
 * BE39:0112 (phys 0xBE4A2..0xBE6E9, size=584B)
 * Executive command opcode 87 handler: Undefined readout string handler (copy_buf)
 * ============================================================================ */
uint16_t exec_cmd_087_readout_undef_copy_buf(uint16_t msg_off, uint16_t msg_seg)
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
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBE39U, ext_seg = 0xBE39U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)msg_off; (void)msg_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    status = (uint16_t)(acc);
    if ((int16_t)(status) < (int16_t)(0x1U)) { goto L_012f; }
    if ((int16_t)(status) <= (int16_t)(0xAU)) { goto L_0147; }
L_012f:;
    acc = (uint16_t)(0xFCU);
L_013b:;
    acc = rom_report_instrument_error(1U, acc);
    goto L_0354;
L_0147:;
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE39U, (uint16_t)(0x3e2))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE39U, (uint16_t)(0x3de))));
    data_seg = (uint16_t)(mem_rd16(0xBE39U, (uint16_t)(0x3e0)));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc))) == (0x0U)) { goto L_0178; }
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE39U, (uint16_t)(0x3e2))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE39U, (uint16_t)(0x3de))));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)));
    acc = (uint16_t)((acc) | (mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10))));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0186; }
L_0178:;
    acc = (uint16_t)(0xFDU);
    goto L_013b;
L_0186:;
    acc = rom_switch_ram_bank(1U, 0x2U);
    rec_seg = (uint16_t)(acc);
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE39U, (uint16_t)(0x3e2))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE39U, (uint16_t)(0x3de))));
    data_seg = (uint16_t)(mem_rd16(0xBE39U, (uint16_t)(0x3e0)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10)));
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(data_reg);
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE39U, (uint16_t)(0x3e2))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE39U, (uint16_t)(0x3de))));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = (uint16_t)((acc) + (limit_val));
    acc = readout_undef_a_get_state(acc, tmp_val);
L_01d7:;
    attr_val = (uint16_t)(acc);
    step_cnt = (uint16_t)(data_reg);
    if ((data_reg) != (mem_rd16(0x3C00U, 0x2CB8U))) { goto L_01ee; }
    if ((acc) != (mem_rd16(0x3C00U, 0x2CB6U))) { goto L_01ee; }
    goto L_027d;
L_01ee:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) & 0xFFU));
    slot_idx = (uint16_t)(acc);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE39U, (uint16_t)(0x3e2))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE39U, (uint16_t)(0x3de))));
    data_seg = (uint16_t)(mem_rd16(0xBE39U, (uint16_t)(0x3e0)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)((acc) + (attr_val));
    acc = readout_undef_a_get_state(acc, step_cnt);
    rec_off = (uint16_t)(acc);
    flags = (uint16_t)(data_reg);
    acc = rom_memcpy_bytes(5U, limit_val, tmp_val, attr_val, step_cnt, cur_val);
    acc = (uint16_t)(slot_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE39U, (uint16_t)(0x3e2))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE39U, (uint16_t)(0x3de))));
    data_seg = (uint16_t)(mem_rd16(0xBE39U, (uint16_t)(0x3e0)));
    acc = (uint16_t)(limit_val);
    data_reg = (uint16_t)(tmp_val);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xe), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(data_reg));
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((acc) + (limit_val));
    acc = readout_undef_a_get_state(acc, tmp_val);
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(data_reg);
    acc = (uint16_t)(rec_off);
    data_reg = (uint16_t)(flags);
    goto L_01d7;
L_027d:;
    acc = (uint16_t)(limit_val);
    data_reg = (uint16_t)(tmp_val);
    mem_wr16(0x3C00U, 0x2CB6U, (uint16_t)(acc));
    mem_wr16(0x3C00U, 0x2CB8U, (uint16_t)(data_reg));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    acc = rom_switch_ram_bank(1U, rec_seg);
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE39U, (uint16_t)(0x3e2))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE39U, (uint16_t)(0x3de))));
    data_seg = (uint16_t)(mem_rd16(0xBE39U, (uint16_t)(0x3e0)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    mem_wr16(0x3C00U, 0x2BECU, (uint16_t)((mem_rd16(0x3C00U, 0x2BECU)) + (acc)));
    mem_wr16(0x3C00U, 0x2BEEU, (uint16_t)((mem_rd16(0x3C00U, 0x2BEEU)) + (data_reg)));
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE39U, (uint16_t)(0x3e2))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE39U, (uint16_t)(0x3de))));
    data_seg = (uint16_t)(mem_rd16(0xBE39U, (uint16_t)(0x3e0)));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE39U, (uint16_t)(0x3e2))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE39U, (uint16_t)(0x3de))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(0x0U));
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE39U, (uint16_t)(0x3e2))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE39U, (uint16_t)(0x3de))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xe), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(0x0U));
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE39U, (uint16_t)(0x3e2))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xBE39U, (uint16_t)(0x3de))));
    data_reg = (uint16_t)(mem_rd16(0xBE39U, (uint16_t)(0x3e0)));
    base_reg = (uint16_t)(acc);
    acc = (uint16_t)(base_reg);
    acc = (uint16_t)((acc) + (0x1U));
    acc = rom_str_ncopy(5U, acc, data_reg, 0x3FBU, 0xBE39U, 0xAU);
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE39U, (uint16_t)(0x3e2))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE39U, (uint16_t)(0x3de))));
    data_seg = (uint16_t)(mem_rd16(0xBE39U, (uint16_t)(0x3e0)));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0xb), (uint8_t)(0x0U));
    acc = readout_undef_process();
L_0354:;
    return acc;
}

/* ============================================================================
 * BE39:035A (phys 0xBE6EA..0xBE76C, size=131B)
 * Undefined readout string handler: process
 * ============================================================================ */
uint16_t readout_undef_process(void)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBE39U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)cur_val; (void)data_reg;
    slot_idx = (uint16_t)(0x0U);
    status = (uint16_t)(0x1U);
L_036c:;
    if ((int16_t)(status) > (int16_t)(0xAU)) { goto L_03aa; }
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE39U, (uint16_t)(0x3e2))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE39U, (uint16_t)(0x3de))));
    data_seg = (uint16_t)(mem_rd16(0xBE39U, (uint16_t)(0x3e0)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)));
    acc = (uint16_t)((acc) | (mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10))));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_03a5; }
    slot_idx = (uint16_t)((slot_idx) + 1U);
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE39U, (uint16_t)(0x3e2))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE39U, (uint16_t)(0x3de))));
    acc = (uint16_t)(slot_idx);
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)((uint8_t)(acc & 0xFFU)));
L_03a5:;
    status = (uint16_t)((status) + 1U);
    goto L_036c;
L_03aa:;
    acc = param_inst_master_set(0U, 0x16U, frame_bp - 4, 0x1130U);
    cur_val = (uint16_t)(0x0U);
    acc = param_inst_master_set(0U, 0x14U, frame_bp - 6, 0x1130U);
    return acc;
}

/* ============================================================================
 * BE7A:0000 (phys 0xBE7A0..0xBE89C, size=253B)
 * Executive command opcode 86 handler: Acquisition record descriptor manager (ipc_send)
 * ============================================================================ */
uint16_t exec_cmd_086_acq_record_ipc_send(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBE7AU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)msg_off; (void)msg_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    status = (uint16_t)(acc);
    if ((int16_t)(status) < (int16_t)(0x1U)) { goto L_001d; }
    if ((int16_t)(status) <= (int16_t)(0xAU)) { goto L_0035; }
L_001d:;
    acc = (uint16_t)(0xFCU);
L_0029:;
    acc = rom_report_instrument_error(1U, acc);
    goto L_00f7;
L_0035:;
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x147a))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE7AU, (uint16_t)(0x1476))));
    data_seg = (uint16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x1478)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10)));
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(data_reg);
    acc = (uint16_t)((acc) | (data_reg));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0067; }
    acc = (uint16_t)(0x111U);
    goto L_0029;
L_0067:;
    acc = rom_ipc_send(5U, 0xF004U, 0x150AU, 0xBE7AU, 0xAU, 0x1U);
    acc = rom_ipc_send(5U, 0xF004U, 0x14F6U, 0xBE7AU, 0x14U, 0x1U);
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_009b:;
    if ((int16_t)(src_reg) >= (int16_t)(0x8U)) { goto L_00e5; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE7AU, (uint16_t)(0x147c))));
    data_seg = (uint16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x147e)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    tmp_val = (uint16_t)(0x1U);
    acc = call_bank1_api(0xAAE8U, 0x0009U, acc, 0x1U, src_reg, frame_bp - 8); /* param_db_get */
    if ((tmp_val) != (0x0U)) { goto L_00e2; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE7AU, (uint16_t)(0x147c))));
    data_seg = (uint16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x147e)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x1U));
L_00e2:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_009b;
L_00e5:;
    acc = acq_record_ipc_send(cur_val, slot_idx, 0x2U);
L_00f7:;
    return acc;
}

/* ============================================================================
 * BE7A:00FD (phys 0xBE89D..0xBE8DC, size=64B)
 * Acquisition record descriptor manager: process
 * ============================================================================ */
uint16_t acq_record_process(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBE7AU;
    (void)status;
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_0107:;
    if ((int16_t)(src_reg) >= (int16_t)(0x8U)) { goto L_0137; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE7AU, (uint16_t)(0x147c))));
    data_seg = (uint16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x147e)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0x1U)) { goto L_0134; }
    acc = (uint16_t)(src_reg);
    acc = (uint16_t)((acc) + 1U);
    status = (uint16_t)(acc);
    acc = exec_cmd_066_ui_status_update_param(frame_bp - 0x22, 0x1130U);
L_0134:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0107;
L_0137:;
    return acc;
}

/* ============================================================================
 * BE7A:013D (phys 0xBE8DD..0xBE925, size=73B)
 * Acquisition record descriptor manager: query_param
 * ============================================================================ */
uint16_t acq_record_query_param(void)
{
    uint16_t cur_val = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, frame_bp = 0U;
    (void)status;
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_0147:;
    if ((int16_t)(src_reg) >= (int16_t)(0x8U)) { goto L_0180; }
    cur_val = (uint16_t)(0x1U);
    acc = call_bank1_api(0xAAE8U, 0x0009U, acc, 0x1U, src_reg, frame_bp - 0x24); /* param_db_get */
    if ((cur_val) != (0x0U)) { goto L_017d; }
    acc = (uint16_t)(src_reg);
    acc = (uint16_t)((acc) + 1U);
    status = (uint16_t)(acc);
    acc = exec_cmd_066_ui_status_update_param(frame_bp - 0x22, 0x1130U);
L_017d:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0147;
L_0180:;
    return acc;
}

/* ============================================================================
 * BE7A:0186 (phys 0xBE926..0xBF2A8, size=2435B)
 * Acquisition record descriptor manager: ipc_send (80287 FPU)
 * ============================================================================ */
uint16_t acq_record_ipc_send(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx)
{
    uint16_t attr_val = 0U;
    uint16_t aux_word = 0U;
    uint16_t buf_len = 0U;
    uint16_t cfg_word = 0U;
    uint16_t chk_val = 0U;
    uint16_t col_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t delta_val = 0U;
    uint16_t dst_idx = 0U;
    uint16_t entry_id = 0U;
    uint16_t err_code = 0U;
    uint16_t flags = 0U;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t mask_bits = 0U;
    uint16_t mode_val = 0U;
    uint16_t offset_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t row_idx = 0U;
    uint16_t scale_word = 0U;
    uint16_t slot_idx = 0U;
    uint16_t src_idx = 0U;
    uint16_t state_a = 0U;
    uint16_t state_b = 0U;
    uint16_t state_c = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tag_val = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBE7AU, ext_seg = 0xBE7AU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)attr_val; (void)aux_word; (void)buf_len; (void)cfg_word; (void)chk_val; (void)col_idx; (void)cur_val; (void)dst_idx; (void)entry_id; (void)err_code; (void)fp_val; (void)limit_val; (void)mask_bits; (void)range_hi; (void)rec_seg; (void)row_idx; (void)src_idx; (void)state_a; (void)state_b; (void)state_c; (void)tag_val; (void)tmp_val; (void)fp_acc; (void)fp_tmp;
    state_c = (uint16_t)(0x1U);
    if ((chan_idx) != (0x2U)) { goto L_01df; }
    acc = rom_switch_ram_bank(1U, 0x2U);
    offset_val = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = rom_memcpy_bytes(5U, mem_rd16(0xBE7AU, (uint16_t)(0x1480)), mem_rd16(0xBE7AU, (uint16_t)(0x1482)), dst_reg, src_type, mem_rd16(data_seg, (uint16_t)(dst_reg + 1)));
    acc = (uint16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x1480)));
    data_reg = (uint16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x1482)));
    trig_id = (uint16_t)(acc);
    src_type = (uint16_t)(data_reg);
    acc = rom_switch_ram_bank(1U, offset_val);
L_01df:;
    mem_wr16(0x3C00U, 0x0004U, (uint16_t)(0x0U));
    mem_wr16(0x3C00U, 0x0006U, (uint16_t)(0x0U));
    acc = meas_db_coord(frame_bp - 0x74, 0x1130U, frame_bp - 0x74, 0x1130U, frame_bp - 0x72, 0x1130U);
    mem_wr16(0x264BU, 0x001EU, (uint16_t)(0x0U));
    mem_wr16(0x264BU, 0x0020U, (uint16_t)(0x0U));
    acc = (uint16_t)(trig_id);
    data_reg = (uint16_t)(src_type);
    rec_off = (uint16_t)(acc);
    flags = (uint16_t)(data_reg);
    cur_val = (uint16_t)(0x7U);
    acc = param_inst_master_set(0U, 0x28U, frame_bp - 6, 0x1130U);
    cur_val = (uint16_t)(0x2U);
    acc = param_inst_master_set(0U, 0x29U, frame_bp - 6, 0x1130U);
    status = (uint16_t)(0x0U);
L_025d:;
    if ((int16_t)(status) >= (int16_t)(0x88U)) { goto L_02c1; }
    dst_reg = (uint16_t)(status);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (trig_id));
    data_seg = (uint16_t)(src_type);
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x90))) == (0x0U)) { goto L_02bc; }
    dst_reg = (uint16_t)(status);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (trig_id));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x90)));
    acc = (uint16_t)((acc) + (rec_off));
    data_reg = (uint16_t)(flags);
    range_hi = (uint16_t)(acc);
    range_lo = (uint16_t)(data_reg);
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x1498))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    src_reg = (uint16_t)(acc);
    src_reg = (uint16_t)((src_reg) + (mem_rd16(0xBE7AU, (uint16_t)(0x1494))));
    ext_seg = (uint16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x1496)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x1c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x1c) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x28)));
    if ((acc) != (mem_rd16(ext_seg, (uint16_t)(src_reg)))) { goto L_02bc; }
    acc = acq_record_fpu_calc(dst_reg, range_lo, status);
L_02bc:;
    status = (uint16_t)((status) + 1U);
    goto L_025d;
L_02c1:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 7))) & 0xFFU));
    row_idx = (uint16_t)(acc);
    acc = exec_cmd_200_trig_lvl_process(frame_bp - 0x46, 0x1130U);
    acc = (uint16_t)(trig_id);
    acc = (uint16_t)((acc) + (0x35U));
    acc = param_probe_cfg_set(0U, 0x1U, acc, src_type);
    tag_val = (uint16_t)(0x2U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x3d)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x3d))));
    acc = exec_cmd_002_trig_lvl_copy_buf(frame_bp - 0x46, 0x1130U);
    acc = (uint16_t)(trig_id);
    acc = (uint16_t)((acc) + (0x47U));
    acc = param_probe_cfg_set(acc, 0x1U, acc, src_type);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x45)));
    dst_idx = (uint16_t)(acc);
    acc = exec_cmd_017_trig_sync_coord(frame_bp - 0x46, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x4f)));
    dst_idx = (uint16_t)(acc);
    acc = exec_cmd_018_trig_sync_coord(frame_bp - 0x46, 0x1130U);
    slot_idx = (uint16_t)(0x0U);
L_0356:;
    if ((int16_t)(slot_idx) < (int16_t)(0x8U)) { goto L_035f; }
    goto L_0474;
L_035f:;
    dst_reg = (uint16_t)(slot_idx);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (trig_id));
    data_seg = (uint16_t)(src_type);
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x80))) != (0x0U)) { goto L_0374; }
    goto L_046e;
L_0374:;
    dst_reg = (uint16_t)(slot_idx);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (trig_id));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x80)));
    limit_val = (uint16_t)(acc);
    acc = (uint16_t)((acc) + (rec_off));
    data_reg = (uint16_t)(flags);
    mode_val = (uint16_t)(acc);
    rec_seg = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x18)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x18) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) & 0xFFU));
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE7AU, (uint16_t)(0x147c))));
    data_seg = (uint16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x147e)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    acc = acq_record_apply_param(mode_val, data_reg);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0423; }
    mem_wr16(0x3C00U, 0x0004U, (uint16_t)(0xDEADU));
    mem_wr16(0x3C00U, 0x0006U, (uint16_t)(0x2152U));
    acc = rom_int_disable(0U);
    attr_val = (uint16_t)(acc);
    mem_wr16(0x315CU, 0x0062U, (uint16_t)((mem_rd16(0x315CU, 0x0062U)) + 1U));
    acc = rom_int_restore(1U, acc);
    acc = (uint16_t)(trig_id);
    acc = (uint16_t)((acc) + (0x1B0U));
    acc = rom_memcpy_ds(5U, mem_rd16(0xBE7AU, (uint16_t)(0x149e)), mem_rd16(0xBE7AU, (uint16_t)(0x14a0)), acc, src_type, 0x26U);
    acc = acq_record_process_3(trig_id, src_type);
    acc = acq_record_process_2(trig_id, src_type, scale_word);
    goto L_0b03;
L_0423:;
    dst_reg = (uint16_t)(slot_idx);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (frame_bp));
    data_seg = (uint16_t)(0x1130U);
    acc = (uint16_t)(slot_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x14a6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    src_reg = (uint16_t)(acc);
    src_reg = (uint16_t)((src_reg) + (mem_rd16(0xBE7AU, (uint16_t)(0x14a2))));
    ext_seg = (uint16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x14a4)));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 6)));
    mem_wr16(data_seg, (uint16_t)(dst_reg - 0x6e), (uint16_t)(acc));
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    cnt_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(0x1130U);
    dst_reg = (uint16_t)((dst_reg) + (cnt_reg));
    acc = (uint16_t)(slot_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x14a6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    src_reg = (uint16_t)(acc);
    src_reg = (uint16_t)((src_reg) + (mem_rd16(0xBE7AU, (uint16_t)(0x14a2))));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 8)));
    mem_wr16(data_seg, (uint16_t)(dst_reg - 0x6c), (uint16_t)(acc));
L_046e:;
    slot_idx = (uint16_t)((slot_idx) + 1U);
    goto L_0356;
L_0474:;
    acc = acq_record_process();
    acc = (uint16_t)(trig_id);
    acc = (uint16_t)((acc) + (0x47U));
    acc = param_probe_cfg_set(acc, 0x1U, acc, src_type);
    status = (uint16_t)(0x0U);
L_0495:;
    if ((int16_t)(status) >= (int16_t)(0x8U)) { goto L_04ee; }
    dst_reg = (uint16_t)(status);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (trig_id));
    data_seg = (uint16_t)(src_type);
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x70))) == (0x0U)) { goto L_04e9; }
    acc = wfm_scale_fpu_process(status);
    if ((acc) != (0x1U)) { goto L_04e9; }
    dst_reg = (uint16_t)(status);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (trig_id));
    data_seg = (uint16_t)(src_type);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x70)));
    acc = (uint16_t)((acc) + (rec_off));
    data_reg = (uint16_t)(flags);
    entry_id = (uint16_t)(acc);
    err_code = (uint16_t)(data_reg);
    acc = acq_record_fpu_calc_2(trig_id, src_type, acc, data_reg, status);
L_04e9:;
    status = (uint16_t)((status) + 1U);
    goto L_0495;
L_04ee:;
    slot_idx = (uint16_t)(0x0U);
L_04f3:;
    if ((int16_t)(slot_idx) < (int16_t)(0x8U)) { goto L_04fc; }
    goto L_057c;
L_04fc:;
    dst_reg = (uint16_t)(slot_idx);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (trig_id));
    data_seg = (uint16_t)(src_type);
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x80))) == (0x0U)) { goto L_0576; }
    acc = (uint16_t)(slot_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x14a6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xBE7AU, (uint16_t)(0x14a2))));
    data_reg = (uint16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x14a4)));
    state_b = (uint16_t)(acc);
    state_a = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(slot_idx);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (trig_id));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x80)));
    acc = (uint16_t)((acc) + (rec_off));
    data_reg = (uint16_t)(flags);
    mode_val = (uint16_t)(acc);
    rec_seg = (uint16_t)(data_reg);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x18)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x18) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x78)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x78) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x3e)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x26), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x40)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x28), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x44)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x2c), (uint16_t)(acc));
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)((acc) + 1U);
    src_idx = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x18)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x18) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x42)));
    dst_idx = (uint16_t)(acc);
    acc = exec_cmd_131_trig_mode_fpu_calc(frame_bp - 0x46, 0x1130U);
L_0576:;
    slot_idx = (uint16_t)((slot_idx) + 1U);
    goto L_04f3;
L_057c:;
    acc = trig_ext_fpu_calc();
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x23))) & 0xFFU));
    aux_word = (uint16_t)(acc);
    acc = param_cursor_pos_set(0U, 0x1U, frame_bp - 0x74, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x24))) & 0xFFU));
    aux_word = (uint16_t)(acc);
    acc = param_cursor_pos_set(0U, 0x2U, frame_bp - 0x74, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x22))) & 0xFFU));
    aux_word = (uint16_t)(acc);
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg + 0x22))) != (0x2U)) { goto L_0639; }
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x24))) & 0xFFU));
    src_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x23))) & 0xFFU));
    acc = (uint16_t)((acc) + (src_reg));
    step_cnt = (uint16_t)(acc);
    if ((int16_t)(step_cnt) >= (int16_t)(0x88U)) { goto L_0634; }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x1498))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE7AU, (uint16_t)(0x1494))));
    data_seg = (uint16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x1496)));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg))) == (0x0U)) { goto L_0634; }
    acc = (uint16_t)(step_cnt);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x1498))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE7AU, (uint16_t)(0x1494))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_0613; }
    acc = (uint16_t)(0x1U);
    goto L_0615;
L_0613:;
    acc = (uint16_t)((acc) - (acc));
L_0615:;
    if ((acc) != (0x0U)) { goto L_0634; }
    acc = (uint16_t)(step_cnt);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x1498))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE7AU, (uint16_t)(0x1494))));
    data_seg = (uint16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x1496)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x8U)) != (0U)) { goto L_0639; }
L_0634:;
    aux_word = (uint16_t)(0x1U);
L_0639:;
    acc = param_cursor_pos_set(acc, 0U, frame_bp - 0x74, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x25))) & 0xFFU));
    aux_word = (uint16_t)(acc);
    acc = param_cursor_pos_set(0U, 0x5U, frame_bp - 0x74, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x26))) & 0xFFU));
    aux_word = (uint16_t)(acc);
    acc = param_cursor_pos_set(0U, 0x3U, frame_bp - 0x74, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x27))) & 0xFFU));
    aux_word = (uint16_t)(acc);
    acc = param_cursor_pos_set(0U, 0x6U, frame_bp - 0x74, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x30))) & 0xFFU));
    aux_word = (uint16_t)(acc);
    acc = param_cursor_pos_set(0U, 0x7U, frame_bp - 0x74, 0x1130U);
    acc = (uint16_t)(trig_id);
    acc = (uint16_t)((acc) + (0x28U));
    acc = param_cursor_pos_set(0U, 0x4U, acc, src_type);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg + 9))) != (0x2U)) { goto L_06f0; }
    acc = exec_cmd_009_disp_panel_ipc_send(frame_bp - 0x46, 0x1130U);
    goto L_06fa;
L_06f0:;
    acc = call_bank1_api(0x8AADU, 0x0000U, frame_bp - 0x46, 0x1130U, 0U, 0U); /* display_panel_reconfigure */
L_06fa:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0xa))) & 0xFFU));
    cur_val = (uint16_t)(acc);
    acc = call_bank1_api(0xAAE8U, 0x0040U, 0x9U, acc, 0U, frame_bp - 6); /* param_db_set */
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg + 5))) == (0xFFU)) { goto L_073a; }
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 5))) & 0xFFU));
    acc = (uint16_t)((acc) + 1U);
    src_idx = (uint16_t)(acc);
    acc = exec_cmd_056_meas_db_coord(frame_bp - 0x46, 0x1130U);
L_073a:;
    delta_val = (uint16_t)(0x0U);
L_073f:;
    if ((int16_t)(delta_val) >= (int16_t)(0x8U)) { goto L_078d; }
    dst_reg = (uint16_t)(delta_val);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (trig_id));
    data_seg = (uint16_t)(src_type);
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x80))) == (0x0U)) { goto L_0788; }
    dst_reg = (uint16_t)(delta_val);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (trig_id));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x80)));
    limit_val = (uint16_t)(acc);
    acc = (uint16_t)((acc) + (rec_off));
    data_reg = (uint16_t)(flags);
    mask_bits = (uint16_t)(acc);
    cfg_word = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x24)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x24) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x15))) & 0xFFU));
    cur_val = (uint16_t)(acc);
    acc = disp_panel_coord(delta_val, acc);
L_0788:;
    delta_val = (uint16_t)((delta_val) + 1U);
    goto L_073f;
L_078d:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x51)));
    fp_val = ((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x51))));
    acc = exec_cmd_177_wfm_cursor_fpu_fpu_compare(frame_bp - 0x46, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x53)));
    fp_val = ((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x53))));
    acc = exec_cmd_179_wfm_cursor_fpu_fpu_compare(frame_bp - 0x46, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x55))) & 0xFFU));
    mem_wr16(0x3C00U, 0x1F6CU, (uint16_t)(acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x55))) & 0xFFU));
    cur_val = (uint16_t)(acc);
    acc = param_math_expr_set(0U, 0x2U, frame_bp - 6, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 8))) & 0xFFU));
    row_idx = (uint16_t)(acc);
    acc = exec_cmd_227_wfm_alu_ipc_send(frame_bp - 0x46, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 6))) & 0xFFU));
    row_idx = (uint16_t)(acc);
    acc = exec_cmd_226_wfm_alu_ipc_send(frame_bp - 0x46, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xd)));
    tmp_val = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xd))));
    acc = param_inst_master_set(0U, 0x2AU, frame_bp - 0xa, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x11)));
    tmp_val = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x11))));
    acc = param_inst_master_set(0U, 0x2BU, frame_bp - 0xa, 0x1130U);
    acc = (uint16_t)(trig_id);
    acc = (uint16_t)((acc) + (0x17U));
    acc = rom_sub_EEB5_02A0(2U, acc, src_type);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x1a)));
    dst_reg = (uint16_t)(0x015CU);
    data_seg = 0x3C00U;
    mem_fpu_wr32(0x3C00U, 0x015CU, (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x1a)))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x19))) & 0xFFU));
    row_idx = (uint16_t)(acc);
    acc = exec_cmd_313_dsp_peak_coord(frame_bp - 0x46, 0x1130U);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    dst_reg = (uint16_t)(0x0172U);
    data_seg = 0x3C00U;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x1e)));
    mem_wr16(0x3C00U, 0x0172U, (uint16_t)(acc));
    dst_reg = (uint16_t)(0x0170U);
    data_seg = 0x3C00U;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x20)));
    mem_wr16(0x3C00U, 0x0170U, (uint16_t)(acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0xc))) & 0xFFU));
    cur_val = (uint16_t)(acc);
    acc = param_inst_master_set(0U, 0x2CU, frame_bp - 6, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x15))) & 0xFFU));
    row_idx = (uint16_t)(acc);
    acc = exec_cmd_327_dsp_env_coord(frame_bp - 0x46, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x16))) & 0xFFU));
    cur_val = (uint16_t)(acc);
    acc = param_inst_master_set(0U, 0x28U, frame_bp - 6, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x56))) & 0xFFU));
    row_idx = (uint16_t)(acc);
    acc = exec_cmd_118_graticule_tick_process(frame_bp - 0x46, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x57))) & 0xFFU));
    cur_val = (uint16_t)(acc);
    acc = param_tdr_units_set(0U, 0x2U, frame_bp - 6, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x58))) & 0xFFU));
    cur_val = (uint16_t)(acc);
    acc = param_tdr_units_set(0U, 0x4U, frame_bp - 6, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x59))) & 0xFFU));
    cur_val = (uint16_t)(acc);
    acc = param_tdr_units_set(0U, 0x5U, frame_bp - 6, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x5a))) & 0xFFU));
    cur_val = (uint16_t)(acc);
    acc = param_tdr_units_set(0U, 0x6U, frame_bp - 6, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x5b))) & 0xFFU));
    cur_val = (uint16_t)(acc);
    acc = param_tdr_units_set(0U, 0x7U, frame_bp - 6, 0x1130U);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    dst_reg = (uint16_t)(0x1F52U);
    data_seg = 0x3C00U;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 3)));
    mem_wr16(0x3C00U, 0x1F52U, (uint16_t)(acc));
    acc = acq_record_process_3(src_reg, src_type);
    acc = (uint16_t)(trig_id);
    acc = (uint16_t)((acc) + (0x1B0U));
    acc = rom_memcpy_ds(5U, mem_rd16(0xBE7AU, (uint16_t)(0x149e)), mem_rd16(0xBE7AU, (uint16_t)(0x14a0)), acc, src_type, 0x26U);
    dst_reg = (uint16_t)(mem_rd16(0x3C00U, 0x21E0U));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE7AU, (uint16_t)(0x14bc))));
    data_seg = (uint16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x14be)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    col_idx = (uint16_t)(acc);
    ui_notify_change();
    acc = rom_int_disable(0U);
    attr_val = (uint16_t)(acc);
    mem_wr16(0x315CU, 0x0062U, (uint16_t)((mem_rd16(0x315CU, 0x0062U)) + 1U));
    acc = rom_int_restore(1U, acc);
    chk_val = (uint16_t)(0xF000U);
    buf_len = (uint16_t)(0x4U);
    acc = rom_ipc_send(5U, mem_rd16(0x1897U, 0x0490U), frame_bp - 0x4c, 0x1130U, 0x6U, 0U);
    slot_idx = (uint16_t)(0x0U);
L_0a48:;
    if ((int16_t)(slot_idx) >= (int16_t)(0x8U)) { goto L_0a9e; }
    acc = (uint16_t)(slot_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x14a6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE7AU, (uint16_t)(0x14a2))));
    data_seg = (uint16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x14a4)));
    src_reg = (uint16_t)(slot_idx);
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)((src_reg) + (frame_bp));
    ext_seg = (uint16_t)(0x1130U);
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg - 0x6e)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(acc));
    acc = (uint16_t)(slot_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x14a6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE7AU, (uint16_t)(0x14a2))));
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    cnt_reg = (uint16_t)(acc);
    src_reg = (uint16_t)(frame_bp);
    ext_seg = (uint16_t)(0x1130U);
    src_reg = (uint16_t)((src_reg) + (cnt_reg));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg - 0x6c)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(acc));
    slot_idx = (uint16_t)((slot_idx) + 1U);
    goto L_0a48;
L_0a9e:;
    acc = acq_record_process_2(trig_id, src_type, scale_word);
    mem_wr16(0x264BU, 0x001EU, (uint16_t)(0x1U));
    mem_wr16(0x264BU, 0x0020U, (uint16_t)(0x1U));
    acc = ui_refresh_all_primary();
    acc = ui_refresh_all_secondary();
    acc = rom_sub_FAD2_0085(0U);
    mem_wr16(0x3C00U, 0x0004U, (uint16_t)(0xDEADU));
    mem_wr16(0x3C00U, 0x0006U, (uint16_t)(0x2152U));
    acc = (uint16_t)(mem_rd16(0x264BU, 0x0030U));
    if ((acc) != (0x1U)) { goto L_0b03; }
    acc = rom_report_instrument_error(5U, 0x1C3U, acc, 0U, acc, 0xFFFFU);
L_0b03:;
    return acc;
}

/* ============================================================================
 * BE7A:0B09 (phys 0xBF2A9..0xBF6A7, size=1023B)
 * Acquisition record descriptor manager: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t acq_record_fpu_calc(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx)
{
    double fp_val = 0.0;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBE7AU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_val; (void)fp_tmp; (void)data_reg;
    acc = (uint16_t)(chan_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x1498))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE7AU, (uint16_t)(0x1494))));
    data_seg = (uint16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x1496)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) != (0U)) { goto L_0b2e; }
    goto L_0cf0;
L_0b2e:;
    acc = (uint16_t)(trig_id);
    acc = (uint16_t)((acc) + (0x18U));
    acc = param_vertical_cfg_set(chan_idx, 0x1DU, acc, src_type);
    acc = param_vertical_cfg_set(chan_idx, 0U, trig_id, src_type);
    acc = (uint16_t)(trig_id);
    acc = (uint16_t)((acc) + (0x4U));
    acc = param_vertical_cfg_set(chan_idx, 0x1U, acc, src_type);
    acc = (uint16_t)(trig_id);
    acc = (uint16_t)((acc) + (0x10U));
    acc = param_vertical_cfg_set(chan_idx, 0x6U, acc, src_type);
    if (((chan_idx) & (0x1U)) == (0U)) { goto L_0b97; }
    goto L_0c3f;
L_0b97:;
    if ((mem_rd16(0x264BU, 0x0030U)) != (0x0U)) { goto L_0bd8; }
    acc = step125_eval(chan_idx, frame_bp - 0xa, 0x1130U, frame_bp - 0x16, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = step125_fpu_scale_4(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)), mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)));
    fp_val = (fp_acc);
    acc = exec_cmd_245_wfm_alu_ipc_send(frame_bp - 0x22, 0x1130U);
L_0bd8:;
    acc = (uint16_t)(chan_idx);
    acc = (uint16_t)((acc) & (0xFFFEU));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x1498))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE7AU, (uint16_t)(0x1494))));
    data_seg = (uint16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x1496)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x1000U)) == (0U)) { goto L_0c3f; }
    acc = (uint16_t)(chan_idx);
    acc = (uint16_t)((acc) & (0xFFFEU));
    acc = (uint16_t)((acc) + 1U);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x1498))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE7AU, (uint16_t)(0x1494))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x1000U)) == (0U)) { goto L_0c3f; }
    acc = (uint16_t)(chan_idx);
    acc = (uint16_t)((acc) & (0xFFFEU));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x1498))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE7AU, (uint16_t)(0x1494))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0xC00U)) == (0U)) { goto L_0c3f; }
    acc = (uint16_t)(trig_id);
    acc = (uint16_t)((acc) + (0x20U));
    acc = param_vertical_cfg_set(chan_idx, 0x9U, acc, src_type);
L_0c3f:;
    acc = (uint16_t)(chan_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x1498))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE7AU, (uint16_t)(0x1494))));
    data_seg = (uint16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x1496)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_0c87; }
    acc = (uint16_t)(chan_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x1498))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE7AU, (uint16_t)(0x1494))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x10U)) == (0U)) { goto L_0c87; }
    acc = (uint16_t)(trig_id);
    acc = (uint16_t)((acc) + (0x24U));
    acc = param_vertical_cfg_set(chan_idx, 0x23U, acc, src_type);
L_0c87:;
    acc = (uint16_t)(chan_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x1498))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE7AU, (uint16_t)(0x1494))));
    data_seg = (uint16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x1496)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_0cf0; }
    acc = (uint16_t)(chan_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x1498))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE7AU, (uint16_t)(0x1494))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_0cd0; }
    acc = (uint16_t)(chan_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x1498))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE7AU, (uint16_t)(0x1494))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x8U)) == (0U)) { goto L_0cd0; }
    acc = (uint16_t)(0x1U);
    goto L_0cd2;
L_0cd0:;
    acc = (uint16_t)((acc) - (acc));
L_0cd2:;
    if ((acc) != (0x0U)) { goto L_0cf0; }
    acc = (uint16_t)(trig_id);
    acc = (uint16_t)((acc) + (0x22U));
    acc = param_vertical_cfg_set(chan_idx, 0xAU, acc, src_type);
L_0cf0:;
    acc = (uint16_t)(chan_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x1498))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE7AU, (uint16_t)(0x1494))));
    data_seg = (uint16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x1496)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x2000U)) == (0U)) { goto L_0d23; }
    acc = (uint16_t)(trig_id);
    acc = (uint16_t)((acc) + (0x26U));
    acc = param_vertical_cfg_set(chan_idx, 0xBU, acc, src_type);
L_0d23:;
    acc = (uint16_t)(chan_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x1498))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE7AU, (uint16_t)(0x1494))));
    data_seg = (uint16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x1496)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0xC00U)) == (0U)) { goto L_0da2; }
    acc = (uint16_t)(trig_id);
    acc = (uint16_t)((acc) + (0x1CU));
    acc = param_vertical_cfg_set(chan_idx, 0x7U, acc, src_type);
    acc = (uint16_t)(chan_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x1498))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE7AU, (uint16_t)(0x1494))));
    data_seg = (uint16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x1496)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)((acc) & (0xC00U));
    if ((acc) == (0x400U)) { goto L_0da2; }
    acc = (uint16_t)(chan_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x1498))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE7AU, (uint16_t)(0x1494))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0xC00U)) == (0U)) { goto L_0da2; }
    acc = (uint16_t)(trig_id);
    acc = (uint16_t)((acc) + (0x1EU));
    acc = param_vertical_cfg_set(chan_idx, 0x8U, acc, src_type);
L_0da2:;
    acc = (uint16_t)(chan_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x1498))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE7AU, (uint16_t)(0x1494))));
    data_seg = (uint16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x1496)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_0dc1; }
    acc = (uint16_t)(0x1U);
    goto L_0dc3;
L_0dc1:;
    acc = (uint16_t)((acc) - (acc));
L_0dc3:;
    if ((acc) == (0x0U)) { goto L_0dcb; }
    goto L_0f02;
L_0dcb:;
    acc = (uint16_t)(chan_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x1498))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE7AU, (uint16_t)(0x1494))));
    data_seg = (uint16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x1496)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x2U)) != (0U)) { goto L_0de8; }
    goto L_0f02;
L_0de8:;
    acc = (uint16_t)(trig_id);
    acc = (uint16_t)((acc) + (0x1CU));
    acc = param_vertical_cfg_set(chan_idx, 0xCU, acc, src_type);
    acc = (uint16_t)(trig_id);
    acc = (uint16_t)((acc) + (0x1EU));
    acc = param_vertical_cfg_set(chan_idx, 0xDU, acc, src_type);
    acc = (uint16_t)(trig_id);
    acc = (uint16_t)((acc) + (0x20U));
    acc = param_vertical_cfg_set(chan_idx, 0xEU, acc, src_type);
    acc = (uint16_t)(chan_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x1498))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE7AU, (uint16_t)(0x1494))));
    data_seg = (uint16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x1496)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_0e52; }
    acc = (uint16_t)(0x1U);
    goto L_0e54;
L_0e52:;
    acc = (uint16_t)((acc) - (acc));
L_0e54:;
    if ((acc) != (0x0U)) { goto L_0e90; }
    acc = (uint16_t)(chan_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x1498))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE7AU, (uint16_t)(0x1494))));
    data_seg = (uint16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x1496)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)((acc) & (0x1002U));
    if ((acc) != (0x1002U)) { goto L_0e90; }
    acc = (uint16_t)(trig_id);
    acc = (uint16_t)((acc) + (0x22U));
    acc = param_vertical_cfg_set(chan_idx, 0xFU, acc, src_type);
L_0e90:;
    acc = (uint16_t)(chan_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x1498))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE7AU, (uint16_t)(0x1494))));
    data_seg = (uint16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x1496)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_0eaf; }
    acc = (uint16_t)(0x1U);
    goto L_0eb1;
L_0eaf:;
    acc = (uint16_t)((acc) - (acc));
L_0eb1:;
    if ((acc) != (0x0U)) { goto L_0f02; }
    acc = (uint16_t)(chan_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x1498))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE7AU, (uint16_t)(0x1494))));
    data_seg = (uint16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x1496)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x4U)) == (0U)) { goto L_0f02; }
    acc = (uint16_t)(trig_id);
    acc = (uint16_t)((acc) + (0x24U));
    acc = param_vertical_cfg_set(chan_idx, 0x10U, acc, src_type);
    acc = (uint16_t)(trig_id);
    acc = (uint16_t)((acc) + (0x26U));
    acc = param_vertical_cfg_set(chan_idx, 0x11U, acc, src_type);
L_0f02:;
    return acc;
}

/* ============================================================================
 * BE7A:0F08 (phys 0xBF6A8..0xBF954, size=685B)
 * Acquisition record descriptor manager: apply_param (80287 FPU)
 * ============================================================================ */
uint16_t acq_record_apply_param(uint16_t trig_id, uint16_t src_type)
{
    uint16_t attr_val = 0U;
    uint16_t cfg_word = 0U;
    uint16_t cur_val = 0U;
    uint16_t entry_id = 0U;
    uint16_t err_code = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBE7AU, ext_seg = 0xBE7AU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)cfg_word; (void)cur_val; (void)entry_id; (void)err_code; (void)flags; (void)limit_val; (void)mode_val; (void)range_hi; (void)range_lo; (void)slot_idx; (void)status; (void)tmp_val; (void)fp_acc; (void)fp_tmp;
    cfg_word = (uint16_t)(0x1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) & 0xFFU));
    attr_val = (uint16_t)(acc);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x14a6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xBE7AU, (uint16_t)(0x14a2))));
    data_reg = (uint16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x14a4)));
    entry_id = (uint16_t)(acc);
    err_code = (uint16_t)(data_reg);
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x13))) & 0xFFU));
    slot_idx = (uint16_t)(acc);
    acc = call_bank1_api(0xAAE8U, 0x0040U, 0x9U, 0x2U, 0U, frame_bp - 4); /* param_db_set */
    acc = call_bank1_api(0xA4ABU, 0x02BFU, 0U, 0U, 0U, 0U); /* exec_suppress_reply */
    acc = (uint16_t)(attr_val);
    acc = (uint16_t)((acc) + 1U);
    limit_val = (uint16_t)(acc);
    acc = (uint16_t)(trig_id);
    data_reg = (uint16_t)(src_type);
    acc = (uint16_t)((acc) + (0x19EU));
    range_hi = (uint16_t)(acc);
    range_lo = (uint16_t)(data_reg);
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    acc = exec_cmd_010_meas_db_get_state(frame_bp - 0x26, 0x1130U);
    if ((mem_rd16(0x264BU, 0x0034U)) == (0x0U)) { goto L_0fa4; }
    acc = rom_report_instrument_error(5U, 0x230U, acc, 0U, acc, 0xFFFFU);
    acc = (uint16_t)((acc) - (acc));
    goto L_11af;
L_0fa4:;
    acc = param_trace_desc_set(attr_val, 0xEU, frame_bp - 0x40, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 2))) & 0xFFU));
    status = (uint16_t)(acc);
    acc = param_trace_desc_set(attr_val, 0x1U, frame_bp - 2, 0x1130U);
    acc = param_trace_desc_get(attr_val, 0x1U, frame_bp - 0x2e, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg + 2))) != (0x1U)) { goto L_0ff8; }
    acc = (uint16_t)(0x1U);
    goto L_0ffa;
L_0ff8:;
    acc = (uint16_t)((acc) - (acc));
L_0ffa:;
    rec_off = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 3)));
    acc = rom_fpu_check_exception(2U, frame_bp - 0x32, 0x1130U);
    acc = tbc_cmd_fpu_calc(attr_val, rec_off, 0U, 0U, 0U, 0U, 0U, 0U);
    acc = (uint16_t)(trig_id);
    acc = (uint16_t)((acc) + (0x3U));
    acc = param_trace_desc_set(attr_val, 0x4U, acc, src_type);
    acc = (uint16_t)(attr_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x14d0))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    src_reg = (uint16_t)(acc);
    src_reg = (uint16_t)((src_reg) + (mem_rd16(0xBE7AU, (uint16_t)(0x14cc))));
    ext_seg = (uint16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x14ce)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 7)));
    mem_fpu_wr32(ext_seg, (uint16_t)(src_reg + 2), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 7)))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 7)));
    acc = rom_fpu_check_exception(0U);
    acc = tbc_sync_fpu_scale_2(attr_val, 0U, 0U, 0U, 0U, 0U);
    mode_val = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 7))));
    acc = param_trace_desc_set(attr_val, 0x6U, frame_bp - 0x36, 0x1130U);
    acc = (uint16_t)(trig_id);
    acc = (uint16_t)((acc) + (0xBU));
    acc = param_trace_desc_set(attr_val, 0x16U, acc, src_type);
    acc = (uint16_t)(trig_id);
    acc = (uint16_t)((acc) + (0xFU));
    acc = param_trace_desc_set(attr_val, 0x17U, acc, src_type);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3e) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x18)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x18)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x1a)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x1c)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x1e)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x20)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x22)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x24)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x26)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xe), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x3c)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x24), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x74)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x5c), (uint16_t)(acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x76)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3e) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x5e), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x76)))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x64)));
    flags = (uint16_t)(acc);
    acc = param_cursor_cfg_set(attr_val, 0x1FU, frame_bp - 0x2a, 0x1130U);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3e) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x46)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x2e), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x48)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x30), (uint16_t)(acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x4a)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3e) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x32), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x4a)))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x52)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3e) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x3a), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x52)))));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x62)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x4a), (uint16_t)(acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x5a)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3e) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x42), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x5a)))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 1))) & 0xFFU));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3e) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x22), (uint16_t)(acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x68)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3e) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x50), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x68)))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x6c)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3e) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x54), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x6c)))));
    acc = acq_record_copy_buf(src_reg, src_type, attr_val);
    acc = (uint16_t)(0x1U);
L_11af:;
    return acc;
}

/* ============================================================================
 * BE7A:11B5 (phys 0xBF955..0xBFA92, size=318B)
 * Acquisition record descriptor manager: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t acq_record_fpu_calc_2(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope)
{
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBE7AU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)trig_id; (void)src_type; (void)fp_val; (void)slot_idx; (void)status; (void)fp_acc; (void)fp_tmp;
    acc = (uint16_t)(chan_idx);
    acc = (uint16_t)((acc) + (0xAU));
    acc = param_scale_engine_set(slope, 0x2U, acc, level_val);
    acc = (uint16_t)(chan_idx);
    acc = (uint16_t)((acc) + (0x18U));
    acc = param_scale_engine_set(slope, 0x6U, acc, level_val);
    acc = (uint16_t)(chan_idx);
    acc = (uint16_t)((acc) + (0xEU));
    acc = param_scale_engine_set(slope, 0x4U, acc, level_val);
    acc = (uint16_t)(chan_idx);
    acc = (uint16_t)((acc) + (0x1AU));
    acc = param_scale_engine_set(slope, 0x7U, acc, level_val);
    acc = (uint16_t)(chan_idx);
    acc = (uint16_t)((acc) + (0x1EU));
    acc = param_scale_engine_set(slope, 0x9U, acc, level_val);
    acc = (uint16_t)(chan_idx);
    acc = (uint16_t)((acc) + (0x26U));
    acc = param_scale_engine_set(slope, 0xAU, acc, level_val);
    acc = (uint16_t)(chan_idx);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_scale_engine_set(slope, 0x1U, acc, level_val);
    acc = (uint16_t)(chan_idx);
    acc = (uint16_t)((acc) + (0xCU));
    acc = param_scale_engine_set(slope, 0x3U, acc, level_val);
    acc = (uint16_t)(chan_idx);
    acc = (uint16_t)((acc) + (0x16U));
    acc = param_scale_engine_set(slope, 0x5U, acc, level_val);
    acc = (uint16_t)(chan_idx);
    acc = (uint16_t)((acc) + (0x1CU));
    acc = param_scale_engine_set(slope, 0x8U, acc, level_val);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)));
    if ((acc) == (0x1U)) { goto L_12ca; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)));
    if ((acc) != (0x1U)) { goto L_12ed; }
L_12ca:;
    slot_idx = (uint16_t)(0xFF9DU);
    acc = (uint16_t)(slope);
    acc = (uint16_t)((acc) + 1U);
    status = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg))));
    acc = exec_cmd_013_trig_lvl_copy_buf(frame_bp - 0x22, 0x1130U);
L_12ed:;
    return acc;
}

/* ============================================================================
 * BE7A:12F3 (phys 0xBFA93..0xBFB87, size=245B)
 * Acquisition record descriptor manager: copy_buf
 * ============================================================================ */
uint16_t acq_record_copy_buf(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, dst_reg = 0U, data_seg = 0xBE7AU;
    acc = (uint16_t)(trig_id);
    acc = (uint16_t)((acc) + (0x80U));
    acc = (uint16_t)(chan_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x14d6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xBE7AU, (uint16_t)(0x14d2))));
    acc = rom_memcpy_ds(5U, acc, mem_rd16(0xBE7AU, (uint16_t)(0x14d4)), acc, src_type, 0x66U);
    acc = (uint16_t)(chan_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x14d6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xBE7AU, (uint16_t)(0x14d2))));
    data_seg = (uint16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x14d4)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x3e), (uint16_t)(0xFFFFU));
    status = (uint16_t)(0x0U);
L_1341:;
    if ((int16_t)(status) >= (int16_t)(0x6U)) { goto L_138d; }
    acc = (uint16_t)(status);
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (trig_id));
    data_reg = (uint16_t)(src_type);
    base_reg = (uint16_t)(acc);
    acc = (uint16_t)(base_reg);
    acc = (uint16_t)((acc) + (0xE6U));
    dst_reg = (uint16_t)(status);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(chan_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x14dc))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xBE7AU, (uint16_t)(0x14d8))));
    data_reg = (uint16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x14da)));
    acc = (uint16_t)((acc) + (dst_reg));
    acc = rom_memcpy_ds(5U, acc, data_reg, acc, data_reg, 0x4U);
    status = (uint16_t)((status) + 1U);
    goto L_1341;
L_138d:;
    status = (uint16_t)(0x0U);
L_1392:;
    if ((int16_t)(status) >= (int16_t)(0x10U)) { goto L_13e2; }
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x14e4))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (trig_id));
    data_reg = (uint16_t)(src_type);
    base_reg = (uint16_t)(acc);
    acc = (uint16_t)(base_reg);
    acc = (uint16_t)((acc) + (0xFEU));
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x14e4))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    acc = (uint16_t)(chan_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x14e2))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xBE7AU, (uint16_t)(0x14de))));
    data_reg = (uint16_t)(mem_rd16(0xBE7AU, (uint16_t)(0x14e0)));
    acc = (uint16_t)((acc) + (dst_reg));
    acc = rom_memcpy_ds(5U, acc, data_reg, acc, data_reg, 0xAU);
    status = (uint16_t)((status) + 1U);
    goto L_1392;
L_13e2:;
    return acc;
}

/* ============================================================================
 * BE7A:13E8 (phys 0xBFB88..0xBFBD8, size=81B)
 * Acquisition record descriptor manager: process
 * ============================================================================ */
uint16_t acq_record_process_2(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBE7AU;
    (void)trig_id; (void)src_type;
    status = (uint16_t)(0x0U);
    slot_idx = (uint16_t)(0x0U);
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x21E0U));
    if ((acc) != (0x4U)) { goto L_1414; }
    status = (uint16_t)(0x1U);
    mem_wr16(0x3C00U, 0x2B6CU, (uint16_t)(0x1U));
L_1414:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg + 0xb))) != (0x1U)) { goto L_1422; }
    slot_idx = (uint16_t)(0x1U);
L_1422:;
    acc = meas_db_process_2(slot_idx, status, chan_idx);
    return acc;
}

/* ============================================================================
 * BE7A:1439 (phys 0xBFBD9..0xBFC15, size=61B)
 * Acquisition record descriptor manager: process
 * ============================================================================ */
uint16_t acq_record_process_3(uint16_t trig_id, uint16_t src_type)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xBE7AU, ext_seg = 0xBE7AU;
    (void)trig_id; (void)src_type; (void)dst_reg; (void)data_seg;
    acc = param_inst_master_get(0U, 0xBU, mem_rd16(0xBE7AU, (uint16_t)(0x14ea)), mem_rd16(0xBE7AU, (uint16_t)(0x14ec)));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    dst_reg = (uint16_t)(0x2B62U);
    data_seg = 0x3C00U;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x1dc)));
    mem_wr16(0x3C00U, 0x2B62U, (uint16_t)(acc));
    dst_reg = (uint16_t)(0x2B72U);
    data_seg = 0x3C00U;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x1ec)));
    mem_wr16(0x3C00U, 0x2B72U, (uint16_t)(acc));
    return acc;
}
