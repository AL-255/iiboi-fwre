/**
 * @file exec_cmd_handlers.c
 * @brief Tektronix 11801 Executive Processor — Bank 1: VRTX Tasks T09/T18, Trigger Controller Init & Executive Command Handlers (AF03..B4CC).
 *
 * Physical ROM Region : 0xAF030 .. 0xB4CBF (124 functions)
 * Architecture        : Intel 80286 Real Mode + Intel 80287 FPU
 * Compiler            : Intel iC-86 (large memory model)
 */

#include "bank1_internal.h"
/* ============================================================================
 * AF03:0000 (phys 0xAF030..0xAF034, size=5B)
 * Front-panel command handler: hw_io
 * ============================================================================ */
uint16_t fp_cmd_hw_io(void)
{
    uint16_t acc = 0U;
    acc = inw(0x5DU);
    return acc;
}

/* ============================================================================
 * ADDA:1295 (phys 0xAF035..0xAF0CB, size=151B)
 * Look up channel tag string for measurement ID and index
 * ============================================================================ */
uint16_t meas_lookup_channel_tag_impl(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off, uint16_t out_seg, uint16_t mode)
{
    uint16_t cur_val = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xADDAU, ext_seg = 0xADDAU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)slot_idx; (void)out_off; (void)out_seg; (void)mode; (void)cur_val; (void)tmp_val;
    acc = meas_desc_get_record(meas_id, frame_bp - 0x66, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x66);
    data_reg = (uint16_t)(0x1130U);
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    acc = (uint16_t)(chan_id);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_12c6; }
    if ((acc) == (0x1U)) { goto L_12f5; }
    goto L_1326;
L_12c6:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    if ((acc) == (0x1U)) { goto L_12d8; }
    if ((acc) == (0x3U)) { goto L_12ed; }
    goto L_1326;
L_12d8:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)));
L_12e2:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x1U));
    goto L_1326;
L_12ed:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(meas_id);
    goto L_131d;
L_12f5:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x46)));
    if ((acc) == (0x1U)) { goto L_1307; }
    if ((acc) == (0x3U)) { goto L_1313; }
    goto L_1326;
L_1307:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x44)));
    goto L_12e2;
L_1313:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x42)));
L_131d:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
L_1326:;
    return acc;
}

/* ============================================================================
 * ADDA:132C (phys 0xAF0CC..0xAF164, size=153B)
 * Measurement channel & tag resolver: coord
 * ============================================================================ */
uint16_t meas_chan_coord_4(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t cur_val = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    acc = meas_chan_process_8(chan_id);
    if ((acc) != (0x1U)) { goto L_13bc; }
    acc = param_meas_desc_get(meas_id, 0x11U, frame_bp - 2, 0x1130U);
    if ((int16_t)(chan_id) >= (int16_t)(0x8U)) { goto L_13a6; }
    acc = param_trace_desc_get(chan_id, 0x1U, frame_bp - 6, 0x1130U);
    if ((cur_val) != (0x0U)) { goto L_13bc; }
    acc = param_wfm_attr_get(chan_id, 0x8U, frame_bp - 4, 0x1130U);
    if ((status) != (0x1U)) { goto L_13a1; }
    acc = trig_hw_process_3(chan_id);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_13bc; }
L_13a1:;
    acc = (uint16_t)(0x1U);
    goto L_13bf;
L_13a6:;
    if ((status) != (0x1U)) { goto L_13bc; }
    acc = rom_sub_E93E_07F3(1U, chan_id);
    if ((acc) != (0x107U)) { goto L_13a1; }
L_13bc:;
    acc = (uint16_t)(0x238U);
L_13bf:;
    return acc;
}

/* ============================================================================
 * ADDA:13C5 (phys 0xAF165..0xAF1CC, size=104B)
 * Measurement channel & tag resolver: process
 * ============================================================================ */
uint16_t meas_chan_process_7(uint16_t meas_id)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xADDAU, ext_seg = 0xADDAU;
    (void)cur_val; (void)slot_idx;
    acc = meas_desc_get_record(meas_id, frame_bp - 0x66, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x66);
    data_reg = (uint16_t)(0x1130U);
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(data_reg);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x42), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 4)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x46), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x44), (uint16_t)(acc));
    acc = meas_desc_copy_buf(meas_id, frame_bp - 0x66, 0x1130U);
    acc = rom_report_instrument_error(5U, 0x237U, acc, 0U, acc, 0xFFFFU);
    return acc;
}

/* ============================================================================
 * ADDA:142D (phys 0xAF1CD..0xAF211, size=69B)
 * Measurement channel & tag resolver: process
 * ============================================================================ */
uint16_t meas_chan_process_8(uint16_t meas_id)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xADDAU;
    (void)dst_reg; (void)data_seg;
    if ((int16_t)(meas_id) < (int16_t)(0x0U)) { goto L_1445; }
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x2B2EU;
    acc = (uint16_t)(meas_id);
    if ((int16_t)(acc) < (int16_t)(mem_rd16(0x2B2EU, 0x0000U))) { goto L_144a; }
L_1445:;
    acc = (uint16_t)(0xFBU);
    goto L_146c;
L_144a:;
    acc = param_wfm_attr_get(meas_id, 0x1U, frame_bp - 2, 0x1130U);
    if ((status) != (0x1U)) { goto L_1469; }
    acc = (uint16_t)(0x10DU);
    goto L_146c;
L_1469:;
    acc = (uint16_t)(0x1U);
L_146c:;
    return acc;
}

/* ============================================================================
 * ADDA:1472 (phys 0xAF212..0xAF249, size=56B)
 * Measurement channel & tag resolver: process
 * ============================================================================ */
uint16_t meas_chan_process_9(void)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)slot_idx;
    slot_idx = (uint16_t)(0x1U);
    status = (uint16_t)(0x13DU);
L_1484:;
    if ((int16_t)(status) > (int16_t)(0x14CU)) { goto L_14a4; }
    acc = param_meas_val_set(status, 0x2U, frame_bp - 4, 0x1130U);
    status = (uint16_t)((status) + 1U);
    goto L_1484;
L_14a4:;
    return acc;
}

/* ============================================================================
 * ADDA:14AA (phys 0xAF24A..0xAF282, size=57B)
 * Measurement channel & tag resolver: process
 * ============================================================================ */
uint16_t meas_chan_process_10(uint16_t meas_id)
{
    uint16_t acc = 0U, frame_bp = 0U;
    acc = meas_desc_fpu_calc_2(meas_id, frame_bp - 0x66, 0x1130U);
    acc = meas_desc_copy_buf(meas_id, frame_bp - 0x66, 0x1130U);
    acc = meas_chan_fpu_calc_2(meas_id);
    return acc;
}

/* ============================================================================
 * ADDA:14E3 (phys 0xAF283..0xAF3AF, size=301B)
 * Measurement channel & tag resolver: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t meas_chan_fpu_calc_2(uint16_t meas_id)
{
    uint16_t cur_val = 0U;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t step_cnt = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xADDAU, ext_seg = 0xADDAU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)cur_val; (void)fp_val; (void)limit_val; (void)slot_idx; (void)step_cnt; (void)fp_acc; (void)fp_tmp;
    acc = meas_desc_get_record(meas_id, frame_bp - 0x6e, 0x1130U);
    if ((acc) == (0x1U)) { goto L_1504; }
    goto L_160a;
L_1504:;
    acc = (uint16_t)(frame_bp - 0x6e);
    data_reg = (uint16_t)(0x1130U);
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(data_reg);
    acc = meas_desc_get_record(0x3E7U, frame_bp - 0xd8, 0x1130U);
    acc = (uint16_t)(frame_bp - 0xd8);
    data_reg = (uint16_t)(0x1130U);
    step_cnt = (uint16_t)(acc);
    limit_val = (uint16_t)(data_reg);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xdc)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xdc) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x72)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x72) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x40)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x40), (uint16_t)(acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xdc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xdc) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x1c)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x72)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x72) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x1c), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x1c)))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xdc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xdc) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x20)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x72)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x72) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x20), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x20)))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xdc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xdc) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x24)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x72)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x72) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x24), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x24)))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xdc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xdc) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x28)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x72)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x72) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x28), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x28)))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xdc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xdc) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x5c)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x72)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x72) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x5c), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x5c)))));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x1a)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1a), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x2c)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x2c), (uint16_t)(acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xdc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xdc) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x2e)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x72)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x72) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x2e), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x2e)))));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x32)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x32), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x34)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x34), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x36)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x36), (uint16_t)(acc));
    acc = meas_desc_copy_buf(meas_id, frame_bp - 0x6e, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xdc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xdc) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 6)));
    fp_val = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 6))));
    acc = param_meas_desc_set(meas_id, 0x1U, frame_bp - 8, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xdc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xdc) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xa)));
    fp_val = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xa))));
    acc = param_meas_desc_set(meas_id, 0x2U, frame_bp - 8, 0x1130U);
L_160a:;
    return acc;
}

/* ============================================================================
 * ADDA:1610 (phys 0xAF3B0..0xAF3B4, size=5B)
 * Measurement channel & tag resolver: get_state
 * ============================================================================ */
uint16_t meas_chan_get_state(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t acc = 0U;
    (void)meas_id; (void)chan_id;
    return acc;
}

/* ============================================================================
 * AF03:0385 (phys 0xAF3B5..0xAF3D8, size=36B)
 * Front-panel command handler: set_state
 * ============================================================================ */
uint16_t fp_cmd_set_state(uint16_t chan_id, uint16_t item_idx)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAF03U;
    (void)chan_id; (void)item_idx; (void)cur_val; (void)slot_idx; (void)status;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    cur_val = (uint16_t)(0x0U);
    acc = (uint16_t)(0x1U);
    return acc;
}

/* ============================================================================
 * AF03:03A9 (phys 0xAF3D9..0xAF49F, size=199B)
 * Front-panel command handler: coord
 * ============================================================================ */
uint16_t fp_cmd_coord(void)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAF03U, ext_seg = 0xAF03U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)limit_val; (void)step_cnt;
    acc = meas_slot_process_4(slot_idx, acc, 0U, 0U, 0U, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_03c1; }
    attr_val = (uint16_t)(0xFFFEU);
    goto L_0467;
L_03c1:;
    step_cnt = (uint16_t)(0xFFFFU);
    cur_val = (uint16_t)(0x0U);
    acc = meas_slot_process_4(slot_idx, 0x1U, frame_bp - 0xe, 0x1130U, frame_bp - 6, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_03ef; }
    attr_val = (uint16_t)(0xFFFFU);
    goto L_0467;
L_03ef:;
    acc = meas_slot_process_2(slot_idx, cur_val, 0x1U, frame_bp - 2, 0x1130U);
    acc = param_meas_desc_get(slot_idx, 0x12U, frame_bp - 0xa, 0x1130U);
    tmp_val = (uint16_t)((tmp_val) + 1U);
    acc = param_meas_desc_set(slot_idx, 0x12U, frame_bp - 0xa, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0x1U)) { goto L_0461; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)));
    if ((acc) != (slot_idx)) { goto L_0461; }
    limit_val = (uint16_t)(0x1U);
    acc = param_meas_val_set(status, 0x4U, frame_bp - 0xc, 0x1130U);
L_0461:;
    acc = (uint16_t)(cur_val);
    attr_val = (uint16_t)(acc);
L_0467:;
    acc = (uint16_t)(attr_val);
    return acc;
}

/* ============================================================================
 * ADDA:1700 (phys 0xAF4A0..0xAF5E7, size=328B)
 * Measurement channel & tag resolver: coord
 * ============================================================================ */
uint16_t meas_chan_coord_5(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xADDAU, ext_seg = 0xADDAU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)meas_id; (void)attr_val; (void)tmp_val;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    if ((status) != (0xFFFEU)) { goto L_1763; }
    acc = meas_chan_process_11(dst_reg, chan_id);
    limit_val = (uint16_t)(0x0U);
    cur_val = (uint16_t)(0xFFFFU);
    acc = param_meas_desc_set(slot_idx, 0x12U, frame_bp - 0xa, 0x1130U);
    acc = param_meas_desc_set(slot_idx, 0x14U, frame_bp - 6, 0x1130U);
    flags = (uint16_t)(0x1U);
    goto L_183f;
L_1763:;
    step_cnt = (uint16_t)(0x0U);
    acc = meas_slot_process_4(slot_idx, 0x1U, frame_bp - 2, 0x1130U, frame_bp - 0xc, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_178d; }
    flags = (uint16_t)(0xFFFFU);
    goto L_183f;
L_178d:;
    acc = (uint16_t)(step_cnt);
    flags = (uint16_t)(acc);
    tmp_val = (uint16_t)(0xFFFFU);
    acc = meas_slot_process_2(slot_idx, step_cnt, 0x1U, frame_bp - 8, 0x1130U);
    acc = param_meas_desc_get(slot_idx, 0x12U, frame_bp - 0xa, 0x1130U);
    limit_val = (uint16_t)((limit_val) - 1U);
    acc = param_meas_desc_set(slot_idx, 0x12U, frame_bp - 0xa, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0x1U)) { goto L_183f; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)));
    if ((acc) != (slot_idx)) { goto L_183f; }
    attr_val = (uint16_t)(0x0U);
    acc = param_meas_val_set(status, 0x4U, frame_bp - 0xe, 0x1130U);
    acc = param_meas_desc_get(slot_idx, 0x14U, frame_bp - 6, 0x1130U);
    acc = (uint16_t)(status);
    if ((acc) != (cur_val)) { goto L_183f; }
    cur_val = (uint16_t)(0xFFFFU);
    acc = param_meas_desc_set(slot_idx, 0x14U, frame_bp - 6, 0x1130U);
L_183f:;
    acc = (uint16_t)(flags);
    return acc;
}

/* ============================================================================
 * ADDA:1848 (phys 0xAF5E8..0xAF650, size=105B)
 * Measurement channel & tag resolver: process
 * ============================================================================ */
uint16_t meas_chan_process_11(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xADDAU, ext_seg = 0xADDAU;
    (void)meas_id; (void)limit_val; (void)tmp_val;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(0x0U);
L_185e:;
    if ((int16_t)(status) >= (int16_t)(0x6U)) { goto L_18ab; }
    acc = meas_slot_copy_buf(slot_idx, status, frame_bp - 8, 0x1130U);
    acc = (uint16_t)(frame_bp - 8);
    data_reg = (uint16_t)(0x1130U);
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xc) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    if ((acc) == (0xFFFFU)) { goto L_18a6; }
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xc)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xc) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(acc));
    acc = meas_chan_coord_5(dst_reg, chan_id);
L_18a6:;
    status = (uint16_t)((status) + 1U);
    goto L_185e;
L_18ab:;
    return acc;
}

/* ============================================================================
 * ADDA:18B1 (phys 0xAF651..0xAF6A6, size=86B)
 * Measurement channel & tag resolver: process
 * ============================================================================ */
uint16_t meas_chan_process_12(uint16_t meas_id)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)slot_idx; (void)status;
    status = (uint16_t)(0x0U);
    slot_idx = (uint16_t)(0x0U);
    acc = meas_limit_fpu_calc(meas_id);
    acc = meas_slot_eval(meas_id);
    acc = param_meas_desc_set(meas_id, 0x12U, frame_bp - 2, 0x1130U);
    acc = param_meas_desc_set(meas_id, 0x11U, frame_bp - 4, 0x1130U);
    return acc;
}

/* ============================================================================
 * ADDA:1907 (phys 0xAF6A7..0xAF71E, size=120B)
 * Measurement channel & tag resolver: process
 * ============================================================================ */
uint16_t meas_chan_process_13(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, stack_sp = 0U, data_seg = 0xADDAU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)meas_id; (void)chan_id;
    acc = param_scale_b_get(acc, 0U, frame_bp - 2, 0x1130U);
    acc = (uint16_t)(status);
    base_reg = (uint16_t)(0x1932U);
    cnt_reg = (uint16_t)(0xCU);
L_1927:;
    base_reg = (uint16_t)((base_reg) + 1U);
    base_reg = (uint16_t)((base_reg) + 1U);
    cmp_lhs = (uint16_t)(acc); cmp_rhs = (uint16_t)(mem_rd16(0xADDAU, (uint16_t)(base_reg)));
    if (--cnt_reg != 0U) { goto L_1927; }
    if ((cmp_lhs) != (cmp_rhs)) { goto L_1979; }
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg))) | ((uint8_t)(acc & 0xFFU))));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(((uint8_t)(acc & 0xFFU)) - (0x0U)) & 0xFFU));
    acc = (uint16_t)((acc) - (0x1E00U));
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg))) + ((uint8_t)((acc >> 8) & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(base_reg + dst_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + dst_reg))) + ((uint8_t)((acc >> 8) & 0xFFU))));
    mem_wr8(0x1130U, (uint16_t)(frame_bp + src_reg), (uint8_t)((mem_rd8(0x1130U, (uint16_t)(frame_bp + src_reg))) + ((uint8_t)((acc >> 8) & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(base_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg))) + ((uint8_t)((base_reg >> 8) & 0xFFU))));
    mem_wr8(0x1130U, (uint16_t)(frame_bp + src_reg), (uint8_t)((mem_rd8(0x1130U, (uint16_t)(frame_bp + src_reg))) + ((uint8_t)(acc & 0xFFU))));
    base_reg = (uint16_t)((base_reg) + 1U);
    mem_wr8(data_seg, (uint16_t)(src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(src_reg))) + ((uint8_t)(acc & 0xFFU))));
    frame_bp = (uint16_t)((frame_bp) + 1U);
    mem_wr8(data_seg, (uint16_t)(src_reg + 0x19), (uint8_t)((mem_rd8(data_seg, (uint16_t)(src_reg + 0x19))) + ((uint8_t)((acc >> 8) & 0xFFU))));
    mem_wr16(data_seg, (uint16_t)(src_reg + 0x19), (uint16_t)((mem_rd16(data_seg, (uint16_t)(src_reg + 0x19))) - (stack_sp)));
    mem_wr16(data_seg, (uint16_t)(src_reg + 0x19), (uint16_t)((mem_rd16(data_seg, (uint16_t)(src_reg + 0x19))) - (stack_sp)));
    mem_wr16(data_seg, (uint16_t)(src_reg + 0x19), (uint16_t)((mem_rd16(data_seg, (uint16_t)(src_reg + 0x19))) - (stack_sp)));
    mem_wr16(data_seg, (uint16_t)(src_reg + 0x19), (uint16_t)((mem_rd16(data_seg, (uint16_t)(src_reg + 0x19))) - (stack_sp)));
    mem_wr16(data_seg, (uint16_t)(src_reg + 0x19), (uint16_t)((mem_rd16(data_seg, (uint16_t)(src_reg + 0x19))) - (stack_sp)));
    frame_bp = (uint16_t)((frame_bp) - (acc));
    if ((int16_t)(cmp_lhs) <= (int16_t)(cmp_rhs)) { goto L_1971; }
    acc = (uint16_t)(status);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(acc));
L_1971:;
    ui_notify_change();
L_1979:;
    return acc;
}

/* ============================================================================
 * ADDA:197F (phys 0xAF71F..0xAF796, size=120B)
 * Measurement channel & tag resolver: process
 * ============================================================================ */
uint16_t meas_chan_process_14(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off, uint16_t out_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xADDAU;
    (void)out_off; (void)out_seg;
    status = (uint16_t)(0x1U);
    if ((int16_t)(meas_id) >= (int16_t)(0x8U)) { goto L_19d4; }
    acc = param_wfm_attr_get(meas_id, 0x8U, chan_id, slot_idx);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) == (0x1U)) { goto L_19bf; }
    acc = trig_hw_process_3(meas_id);
    if ((acc) != (0x1U)) { goto L_19cc; }
L_19bf:;
    acc = wfm_router_process_2(meas_id);
    goto L_19ec;
L_19cc:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    acc = (uint16_t)(meas_id);
    goto L_19ef;
L_19d4:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x270FU));
    if ((status) == (0x0U)) { goto L_19e9; }
    acc = (uint16_t)(meas_id);
    acc = (uint16_t)((acc) + (0x4U));
    goto L_19ec;
L_19e9:;
    acc = (uint16_t)(meas_id);
L_19ec:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
L_19ef:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * AF86:0000 (phys 0xAF860..0xAF882, size=35B)
 * Executive command opcode 147 handler: Executive waveform & display command handlers (get_state)
 * ============================================================================ */
uint16_t exec_cmd_147_exec_wfm_cmd_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAF86U;
    (void)msg_off; (void)msg_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = exec_wfm_cmd_fpu_scale(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)), mem_rd16(0x265EU, 0x0106U), 0x1U);
    return acc;
}

/* ============================================================================
 * AF86:0023 (phys 0xAF883..0xAF8A5, size=35B)
 * Executive command opcode 148 handler: Executive waveform & display command handlers (get_state)
 * ============================================================================ */
uint16_t exec_cmd_148_exec_wfm_cmd_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAF86U;
    (void)msg_off; (void)msg_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = exec_wfm_cmd_fpu_scale(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)), mem_rd16(0x265EU, 0x010AU), 0x2U);
    return acc;
}

/* ============================================================================
 * AF86:0046 (phys 0xAF8A6..0xAF8C9, size=36B)
 * Executive command opcode 314 handler: Executive waveform & display command handlers (get_state)
 * ============================================================================ */
uint16_t exec_cmd_314_exec_wfm_cmd_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAF86U;
    (void)msg_off; (void)msg_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = exec_wfm_cmd_fpu_scale(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)), mem_rd16(0x265EU, 0x019EU), 0x18U);
    return acc;
}

/* ============================================================================
 * AF86:006A (phys 0xAF8CA..0xAF8ED, size=36B)
 * Executive command opcode 315 handler: Executive waveform & display command handlers (get_state)
 * ============================================================================ */
uint16_t exec_cmd_315_exec_wfm_cmd_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAF86U;
    (void)msg_off; (void)msg_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = exec_wfm_cmd_fpu_scale(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)), mem_rd16(0x265EU, 0x01A2U), 0x19U);
    return acc;
}

/* ============================================================================
 * AF86:008E (phys 0xAF8EE..0xAF9AD, size=192B)
 * Executive waveform & display command handlers: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t exec_wfm_cmd_fpu_scale(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, cnt_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAF86U, ext_seg = 0xAF86U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp;
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x1EE2U, 0x0002U), 0x1U);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x26), (uint16_t)(0x1U));
    acc = meas_aux3_eval(0x1U, frame_bp - 0x14, 0x1130U);
    acc = (uint16_t)(mem_rd16(0x2685U, 0x0000U));
    if ((acc) == (0xFFFFU)) { goto L_0139; }
    dst_reg = (uint16_t)(buf_off);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (slot_idx));
    data_seg = (uint16_t)(status);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x12)));
    fp_scale = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x12))));
    acc = param_meas_desc_get(mem_rd16(0x2685U, 0x0000U), buf_seg, frame_bp - 8, 0x1130U);
    fp_acc = (double)(int16_t)(wfm_id);
    fp_acc = ((double)(int16_t)(wfm_id) * fp_scale);
    fp_acc = (fp_acc + fp_val);
    acc = rom_fpu_check_exception(2U, slot_idx, status);
    acc = exec_wfm_cmd_fpu_compare(0U, 0U, 0U, 0U, 0U, 0U);
    fp_val = (fp_acc);
    acc = param_meas_desc_set(mem_rd16(0x2685U, 0x0000U), buf_seg, frame_bp - 8, 0x1130U);
L_0139:;
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x1EE2U, 0x0002U));
    return acc;
}

/* ============================================================================
 * AF86:014E (phys 0xAF9AE..0xAF9CB, size=30B)
 * Executive waveform & display command handlers: get_state
 * ============================================================================ */
uint16_t exec_wfm_cmd_get_state(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t acc = 0U;
    acc = exec_wfm_cmd_format_str_4(wfm_id, buf_off, buf_seg, 0x1U);
    return acc;
}

/* ============================================================================
 * AF86:016C (phys 0xAF9CC..0xAF9EF, size=36B)
 * Executive command opcode 155 handler: Executive waveform & display command handlers (get_state)
 * ============================================================================ */
uint16_t exec_cmd_155_exec_wfm_cmd_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAF86U;
    (void)msg_off; (void)msg_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = exec_wfm_cmd_fpu_scale_2(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)), mem_rd16(0x265EU, 0x0126U), 0x6U);
    return acc;
}

/* ============================================================================
 * AF86:0190 (phys 0xAF9F0..0xAFA13, size=36B)
 * Executive command opcode 154 handler: Executive waveform & display command handlers (get_state)
 * ============================================================================ */
uint16_t exec_cmd_154_exec_wfm_cmd_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAF86U;
    (void)msg_off; (void)msg_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = exec_wfm_cmd_fpu_scale_2(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)), mem_rd16(0x265EU, 0x0122U), 0x5U);
    return acc;
}

/* ============================================================================
 * AF86:01B4 (phys 0xAFA14..0xAFA37, size=36B)
 * Executive command opcode 317 handler: Executive waveform & display command handlers (get_state)
 * ============================================================================ */
uint16_t exec_cmd_317_exec_wfm_cmd_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAF86U;
    (void)msg_off; (void)msg_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = exec_wfm_cmd_fpu_scale_2(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)), mem_rd16(0x265EU, 0x01AEU), 0x1DU);
    return acc;
}

/* ============================================================================
 * AF86:01D8 (phys 0xAFA38..0xAFA5B, size=36B)
 * Executive command opcode 316 handler: Executive waveform & display command handlers (get_state)
 * ============================================================================ */
uint16_t exec_cmd_316_exec_wfm_cmd_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAF86U;
    (void)msg_off; (void)msg_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = exec_wfm_cmd_fpu_scale_2(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)), mem_rd16(0x265EU, 0x01AAU), 0x1CU);
    return acc;
}

/* ============================================================================
 * AF86:01FC (phys 0xAFA5C..0xAFB81, size=294B)
 * Executive waveform & display command handlers: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t exec_wfm_cmd_fpu_scale_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t cur_val = 0U;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAF86U, ext_seg = 0xAF86U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)cur_val; (void)slot_idx; (void)fp_tmp;
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x1EE2U, 0x0002U), 0x1U);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x26), (uint16_t)(0x1U));
    acc = (uint16_t)(mem_rd16(0x2685U, 0x0000U));
    if ((acc) != (0xFFFFU)) { goto L_0233; }
    goto L_030d;
L_0233:;
    acc = meas_desc_get_record(mem_rd16(data_seg, (uint16_t)(dst_reg)), frame_bp - 0x6e, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x6e);
    data_reg = (uint16_t)(0x1130U);
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x72)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x72) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x40))) == (0x0U)) { goto L_0259; }
    goto L_030d;
L_0259:;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)));
    if ((acc) == (0x1U)) { goto L_0264; }
    goto L_030d;
L_0264:;
    acc = meas_aux3_eval(0x3U, frame_bp - 0x76, 0x1130U);
    acc = param_meas_desc_get(mem_rd16(0x2685U, 0x0000U), buf_seg, frame_bp - 8, 0x1130U);
    acc = exec_wfm_cmd_fpu_scale_6(mem_rd16(0x2685U, 0x0000U), buf_off);
    fp_scale = (fp_acc);
    fp_acc = (double)(int16_t)(wfm_id);
    fp_acc = ((double)(int16_t)(wfm_id) * fp_scale);
    fp_acc = (fp_acc + fp_val);
    fp_val = (fp_acc);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(2U, limit_val, tmp_val);
    acc = exec_wfm_cmd_fpu_compare(0U, 0U, 0U, 0U, 0U, 0U);
    fp_val = (fp_val);
    acc = param_meas_desc_set(mem_rd16(0x2685U, 0x0000U), buf_seg, frame_bp - 8, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x72)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x72) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x38)));
    if ((acc) == (0x1U)) { goto L_02fb; }
    acc = (uint16_t)(mem_rd16(0x2685U, 0x0000U));
    if ((acc) != (0x3E7U)) { goto L_030d; }
L_02fb:;
    acc = meas_core_dispatch(mem_rd16(0x2685U, 0x0000U), buf_seg);
L_030d:;
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x1EE2U, 0x0002U));
    return acc;
}

/* ============================================================================
 * AF86:0322 (phys 0xAFB82..0xAFBE8, size=103B)
 * Executive waveform & display command handlers: format_str (80287 FPU)
 * ============================================================================ */
uint16_t exec_wfm_cmd_format_str(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAF86U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp;
    if ((buf_seg) == (0x1U)) { goto L_037b; }
    acc = exec_wfm_cmd_fpu_scale_6(mem_rd16(0x2685U, 0x0000U), buf_seg);
    status = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(status);
    acc = rom_fpu_check_exception(1U, mem_rd16(0x2685U, 0x0000U));
    acc = cal_scale_get_state(0U, 0U, 0U, 0U, 0U);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sprintf_fmt(4U, wfm_id, buf_off, 0x1470U, 0xAF86U);
    acc = (uint16_t)(0x1U);
    goto L_0383;
L_037b:;
    acc = (uint16_t)((acc) - (acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)((uint8_t)(acc & 0xFFU)));
L_0383:;
    return acc;
}

/* ============================================================================
 * AF86:0389 (phys 0xAFBE9..0xAFC0B, size=35B)
 * Executive command opcode 149 handler: Executive waveform & display command handlers (get_state)
 * ============================================================================ */
uint16_t exec_cmd_149_exec_wfm_cmd_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAF86U;
    (void)msg_off; (void)msg_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = exec_wfm_cmd_fpu_scale_3(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)), mem_rd16(0x265EU, 0x010EU), 0x8U);
    return acc;
}

/* ============================================================================
 * AF86:03AC (phys 0xAFC0C..0xAFC2E, size=35B)
 * Executive command opcode 150 handler: Executive waveform & display command handlers (get_state)
 * ============================================================================ */
uint16_t exec_cmd_150_exec_wfm_cmd_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAF86U;
    (void)msg_off; (void)msg_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = exec_wfm_cmd_fpu_scale_3(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)), mem_rd16(0x265EU, 0x0116U), 0xAU);
    return acc;
}

/* ============================================================================
 * AF86:03CF (phys 0xAFC2F..0xAFC51, size=35B)
 * Executive command opcode 151 handler: Executive waveform & display command handlers (get_state)
 * ============================================================================ */
uint16_t exec_cmd_151_exec_wfm_cmd_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAF86U;
    (void)msg_off; (void)msg_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = exec_wfm_cmd_fpu_scale_3(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)), mem_rd16(0x265EU, 0x0112U), 0x9U);
    return acc;
}

/* ============================================================================
 * AF86:03F2 (phys 0xAFC52..0xAFC75, size=36B)
 * Executive command opcode 320 handler: Executive waveform & display command handlers (get_state)
 * ============================================================================ */
uint16_t exec_cmd_320_exec_wfm_cmd_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAF86U;
    (void)msg_off; (void)msg_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = exec_wfm_cmd_fpu_scale_3(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)), mem_rd16(0x265EU, 0x01B2U), 0x1EU);
    return acc;
}

/* ============================================================================
 * AF86:0416 (phys 0xAFC76..0xAFC99, size=36B)
 * Executive command opcode 153 handler: Executive waveform & display command handlers (get_state)
 * ============================================================================ */
uint16_t exec_cmd_153_exec_wfm_cmd_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAF86U;
    (void)msg_off; (void)msg_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = exec_wfm_cmd_fpu_scale_3(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)), mem_rd16(0x265EU, 0x011EU), 0xBU);
    return acc;
}

/* ============================================================================
 * AF86:043A (phys 0xAFC9A..0xAFE45, size=428B)
 * Executive waveform & display command handlers: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t exec_wfm_cmd_fpu_scale_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t cur_val = 0U;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, cnt_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAF86U, ext_seg = 0xAF86U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp;
    acc = (uint16_t)(mem_rd16(0x2685U, 0x0000U));
    if ((acc) != (0xFFFFU)) { goto L_0451; }
    goto L_05e0;
L_0451:;
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x1EE2U, 0x0002U), 0x1U);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x26), (uint16_t)(0x1U));
    acc = (uint16_t)(mem_rd16(0x2685U, 0x0000U));
    if ((acc) != (0x3E7U)) { goto L_0487; }
    acc = (uint16_t)(0x8U);
    goto L_048f;
L_0487:;
    acc = (uint16_t)(0x2U);
L_048f:;
    acc = meas_aux3_eval(acc, 0U, 0U);
    acc = param_meas_desc_get(mem_rd16(0x2685U, 0x0000U), buf_seg, frame_bp - 8, 0x1130U);
    acc = param_meas_desc_get(mem_rd16(0x2685U, 0x0000U), 0x15U, frame_bp - 0xe, 0x1130U);
    acc = param_meas_desc_get(mem_rd16(0x2685U, 0x0000U), 0x11U, frame_bp - 0x18, 0x1130U);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0539; }
    if ((acc) != (0x1U)) { goto L_0556; }
    acc = (uint16_t)(mem_rd16(0x2685U, 0x0000U));
    if ((acc) != (0x3E7U)) { goto L_0519; }
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(4U, 0x1U, buf_off, frame_bp - 0x16, 0x1130U);
    acc = exec_wfm_cmd_get_state_3(wfm_id, 0U, 0U, 0U, 0U, 0U, 0U, 0U);
    goto L_0552;
L_0519:;
    acc = exec_wfm_cmd_fpu_scale_6(mem_rd16(0x2685U, 0x0000U), buf_off);
    fp_scale = (fp_acc);
    fp_acc = (double)(int16_t)(wfm_id);
    fp_acc = ((double)(int16_t)(wfm_id) * fp_scale);
    goto L_054e;
L_0539:;
    dst_reg = (uint16_t)(buf_off);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (slot_idx));
    data_seg = (uint16_t)(status);
    fp_acc = (double)(int16_t)(wfm_id);
    fp_acc = ((double)(int16_t)(wfm_id) * mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x12))));
L_054e:;
    fp_acc = (fp_acc + fp_val);
L_0552:;
    fp_val = (fp_acc);
L_0556:;
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(2U, slot_idx, status);
    acc = exec_wfm_cmd_fpu_compare(0U, 0U, 0U, 0U, 0U, 0U);
    fp_val = (fp_val);
    acc = param_meas_desc_set(mem_rd16(0x2685U, 0x0000U), buf_seg, frame_bp - 8, 0x1130U);
    if ((buf_seg) == (0xBU)) { goto L_05ad; }
    if ((buf_seg) == (0x1EU)) { goto L_05ad; }
    acc = meas_chan_dispatch_2(mem_rd16(0x2685U, 0x0000U), buf_seg, frame_bp - 8, 0x1130U);
    goto L_05d1;
L_05ad:;
    acc = (uint16_t)(mem_rd16(0x2685U, 0x0000U));
    if ((acc) == (0x3E7U)) { goto L_05bf; }
    if ((limit_val) != (0x1U)) { goto L_05d1; }
L_05bf:;
    acc = meas_core_dispatch(mem_rd16(0x2685U, 0x0000U), buf_seg);
L_05d1:;
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x1EE2U, 0x0002U));
L_05e0:;
    return acc;
}

/* ============================================================================
 * AF86:05E6 (phys 0xAFE46..0xAFE6F, size=42B)
 * Executive waveform & display command handlers: set_state
 * ============================================================================ */
uint16_t exec_wfm_cmd_set_state(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U;
    (void)slot_idx;
    status = (uint16_t)(0x8U);
    acc = exec_wfm_cmd_format_str_2(wfm_id, buf_off, buf_seg, status);
    slot_idx = (uint16_t)(acc);
    return acc;
}

/* ============================================================================
 * AF86:0610 (phys 0xAFE70..0xAFE99, size=42B)
 * Executive waveform & display command handlers: set_state
 * ============================================================================ */
uint16_t exec_wfm_cmd_set_state_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U;
    (void)slot_idx;
    status = (uint16_t)(0xAU);
    acc = exec_wfm_cmd_format_str_2(wfm_id, buf_off, buf_seg, status);
    slot_idx = (uint16_t)(acc);
    return acc;
}

/* ============================================================================
 * AF86:063A (phys 0xAFE9A..0xAFEC3, size=42B)
 * Executive waveform & display command handlers: set_state
 * ============================================================================ */
uint16_t exec_wfm_cmd_set_state_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U;
    (void)slot_idx;
    status = (uint16_t)(0x9U);
    acc = exec_wfm_cmd_format_str_2(wfm_id, buf_off, buf_seg, status);
    slot_idx = (uint16_t)(acc);
    return acc;
}

/* ============================================================================
 * AF86:0664 (phys 0xAFEC4..0xAFEED, size=42B)
 * Executive waveform & display command handlers: set_state
 * ============================================================================ */
uint16_t exec_wfm_cmd_set_state_4(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U;
    (void)slot_idx;
    status = (uint16_t)(0xBU);
    acc = exec_wfm_cmd_format_str_2(wfm_id, buf_off, buf_seg, status);
    slot_idx = (uint16_t)(acc);
    return acc;
}

/* ============================================================================
 * AF86:068E (phys 0xAFEEE..0xAFF17, size=42B)
 * Executive waveform & display command handlers: set_state
 * ============================================================================ */
uint16_t exec_wfm_cmd_set_state_5(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U;
    (void)slot_idx;
    status = (uint16_t)(0x1EU);
    acc = exec_wfm_cmd_format_str_2(wfm_id, buf_off, buf_seg, status);
    slot_idx = (uint16_t)(acc);
    return acc;
}

/* ============================================================================
 * AF86:06B8 (phys 0xAFF18..0xB0056, size=319B)
 * Executive waveform & display command handlers: format_str (80287 FPU)
 * ============================================================================ */
uint16_t exec_wfm_cmd_format_str_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt)
{
    uint16_t cur_val = 0U;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAF86U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    acc = (uint16_t)(mem_rd16(0x2685U, 0x0000U));
    if ((acc) != (0xFFFFU)) { goto L_06d7; }
L_06d2:;
    acc = (uint16_t)((acc) - (acc));
    goto L_07f1;
L_06d7:;
    acc = param_meas_desc_get(mem_rd16(0x2685U, 0x0000U), 0x15U, frame_bp - 2, 0x1130U);
    if ((status) == (0x1U)) { goto L_06f8; }
    goto L_07dc;
L_06f8:;
    acc = (uint16_t)(mem_rd16(0x2685U, 0x0000U));
    if ((acc) == (0x3E7U)) { goto L_0740; }
    if ((buf_seg) != (0x1U)) { goto L_070d; }
    goto L_07ce;
L_070d:;
    acc = exec_wfm_cmd_fpu_scale_6(acc, buf_seg);
    cur_val = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(cur_val);
    acc = rom_fpu_check_exception(1U, mem_rd16(0x2685U, 0x0000U));
    acc = cal_scale_get_state(0U, 0U, 0U, 0U, 0U);
    acc = rom_fpu_check_exception(0U);
    acc = (uint16_t)(0x1474U);
    goto L_07bf;
L_0740:;
    if ((buf_seg) == (0x2U)) { goto L_0749; }
    goto L_07ce;
L_0749:;
    acc = param_meas_desc_get(0x3E7U, sample_cnt, frame_bp - 0xc, 0x1130U);
    acc = param_meas_aux3_get(0x8U, 0x2U, frame_bp - 0x14, 0x1130U);
    fp_acc = 0.0;
    cmp_lhs = ((0.0) < (fp_scale)) ? 0U : (((0.0) > (fp_scale)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_0785; }
    acc = (uint16_t)(0x1U);
    goto L_0787;
L_0785:;
    acc = (uint16_t)((acc) - (acc));
L_0787:;
    slot_idx = (uint16_t)(acc);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(4U, slot_idx, slot_idx, frame_bp - 0x1c, 0x1130U);
    acc = exec_wfm_cmd_fpu_scale_5(0U, 0U, 0U, 0U, 0U);
    acc = exec_wfm_cmd_fpu_scale_4(acc, 0U, 0U, 0U);
    fp_acc = fp_val;
    fp_acc = fp_offset;
    acc = rom_fpu_check_exception(0U);
    acc = (uint16_t)(0x1478U);
L_07bf:;
    acc = rom_sprintf_fmt(3U, wfm_id, buf_off, acc);
L_07ce:;
    if ((buf_seg) != (0x1U)) { goto L_07d7; }
    goto L_06d2;
L_07d7:;
    acc = (uint16_t)(0x1U);
    goto L_07f1;
L_07dc:;
    acc = exec_wfm_cmd_format_str_4(wfm_id, buf_off, buf_seg, 0x2U);
L_07f1:;
    return acc;
}

/* ============================================================================
 * AF86:07F7 (phys 0xB0057..0xB011F, size=201B)
 * Executive command opcode 152 handler: Executive waveform & display command handlers (fpu_scale)
 * ============================================================================ */
uint16_t exec_cmd_152_exec_wfm_cmd_fpu_scale(uint16_t msg_off, uint16_t msg_seg)
{
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, cnt_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAF86U, ext_seg = 0xAF86U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)fp_tmp;
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x1EE2U, 0x0002U), 0x1U);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x26), (uint16_t)(0x1U));
    acc = meas_aux3_eval(0U, frame_bp - 0x14, 0x1130U);
    acc = (uint16_t)(mem_rd16(0x2685U, 0x0000U));
    if ((acc) == (0xFFFFU)) { goto L_08ab; }
    dst_reg = (uint16_t)(mem_rd16(0x265EU, 0x011AU));
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (slot_idx));
    data_seg = (uint16_t)(status);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x12)));
    fp_scale = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x12))));
    acc = param_meas_desc_get(mem_rd16(0x2685U, 0x0000U), 0xDU, frame_bp - 8, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    fp_acc = ((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8))) * fp_scale);
    fp_acc = (fp_acc + fp_val);
    acc = rom_fpu_check_exception(2U, slot_idx, status);
    acc = exec_wfm_cmd_fpu_compare(0U, 0U, 0U, 0U, 0U, 0U);
    fp_val = (fp_acc);
    acc = param_meas_desc_set(mem_rd16(0x2685U, 0x0000U), 0xDU, frame_bp - 8, 0x1130U);
L_08ab:;
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x1EE2U, 0x0002U));
    return acc;
}

/* ============================================================================
 * AF86:08C0 (phys 0xB0120..0xB022C, size=269B)
 * Executive command opcode 294 handler: Executive waveform & display command handlers (fpu_scale)
 * ============================================================================ */
uint16_t exec_cmd_294_exec_wfm_cmd_fpu_scale(uint16_t msg_off, uint16_t msg_seg)
{
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAF86U, ext_seg = 0xAF86U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)fp_scale; (void)limit_val; (void)tmp_val; (void)fp_tmp;
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x1EE2U, 0x0002U), 0x1U);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x26), (uint16_t)(0x1U));
    acc = (uint16_t)(mem_rd16(0x2685U, 0x0000U));
    if ((acc) != (0xFFFFU)) { goto L_08f8; }
    goto L_09b8;
L_08f8:;
    acc = meas_aux3_eval(0x4U, frame_bp - 4, 0x1130U);
    acc = meas_desc_get_record(mem_rd16(0x2685U, 0x0000U), frame_bp - 0x6a, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x6a);
    data_reg = (uint16_t)(0x1130U);
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x265EU, 0x018EU));
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (slot_idx));
    data_seg = (uint16_t)(status);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x12)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x12))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    fp_acc = ((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8))) * fp_val);
    fp_offset = (fp_acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6e) + 2U));
    fp_acc = (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x36)));
    fp_acc = ((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x36))) + fp_offset);
    acc = rom_fpu_check_exception(2U, slot_idx, status);
    acc = exec_wfm_cmd_fpu_compare(0U, 0U, 0U, 0U, 0U, 0U);
    fp_scale = (fp_acc);
    acc = param_meas_desc_set(mem_rd16(0x2685U, 0x0000U), 0x10U, frame_bp - 0x7e, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6e) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x38)));
    if ((acc) == (0x1U)) { goto L_09a5; }
    acc = (uint16_t)(mem_rd16(0x2685U, 0x0000U));
    if ((acc) != (0x3E7U)) { goto L_09b8; }
L_09a5:;
    acc = meas_core_dispatch(mem_rd16(0x2685U, 0x0000U), 0x10U);
L_09b8:;
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x1EE2U, 0x0002U));
    return acc;
}

/* ============================================================================
 * AF86:09CD (phys 0xB022D..0xB0339, size=269B)
 * Executive command opcode 318 handler: Executive waveform & display command handlers (fpu_scale)
 * ============================================================================ */
uint16_t exec_cmd_318_exec_wfm_cmd_fpu_scale(uint16_t msg_off, uint16_t msg_seg)
{
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAF86U, ext_seg = 0xAF86U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)fp_scale; (void)limit_val; (void)tmp_val; (void)fp_tmp;
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x1EE2U, 0x0002U), 0x1U);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x26), (uint16_t)(0x1U));
    acc = (uint16_t)(mem_rd16(0x2685U, 0x0000U));
    if ((acc) != (0xFFFFU)) { goto L_0a05; }
    goto L_0ac5;
L_0a05:;
    acc = meas_aux3_eval(0x4U, frame_bp - 4, 0x1130U);
    acc = meas_desc_get_record(mem_rd16(0x2685U, 0x0000U), frame_bp - 0x6a, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x6a);
    data_reg = (uint16_t)(0x1130U);
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x265EU, 0x01C6U));
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (slot_idx));
    data_seg = (uint16_t)(status);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x12)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x12))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    fp_acc = ((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8))) * fp_val);
    fp_offset = (fp_acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6e) + 2U));
    fp_acc = (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x62)));
    fp_acc = ((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x62))) + fp_offset);
    acc = rom_fpu_check_exception(2U, slot_idx, status);
    acc = exec_wfm_cmd_fpu_compare(0U, 0U, 0U, 0U, 0U, 0U);
    fp_scale = (fp_acc);
    acc = param_meas_desc_set(mem_rd16(0x2685U, 0x0000U), 0x20U, frame_bp - 0x7e, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6e) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x38)));
    if ((acc) == (0x1U)) { goto L_0ab2; }
    acc = (uint16_t)(mem_rd16(0x2685U, 0x0000U));
    if ((acc) != (0x3E7U)) { goto L_0ac5; }
L_0ab2:;
    acc = meas_core_dispatch(mem_rd16(0x2685U, 0x0000U), 0x20U);
L_0ac5:;
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x1EE2U, 0x0002U));
    return acc;
}

/* ============================================================================
 * AF86:0ADA (phys 0xB033A..0xB0446, size=269B)
 * Executive command opcode 295 handler: Executive waveform & display command handlers (fpu_scale)
 * ============================================================================ */
uint16_t exec_cmd_295_exec_wfm_cmd_fpu_scale(uint16_t msg_off, uint16_t msg_seg)
{
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAF86U, ext_seg = 0xAF86U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)fp_scale; (void)limit_val; (void)tmp_val; (void)fp_tmp;
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x1EE2U, 0x0002U), 0x1U);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x26), (uint16_t)(0x1U));
    acc = (uint16_t)(mem_rd16(0x2685U, 0x0000U));
    if ((acc) != (0xFFFFU)) { goto L_0b12; }
    goto L_0bd2;
L_0b12:;
    acc = meas_aux3_eval(0x5U, frame_bp - 4, 0x1130U);
    acc = meas_desc_get_record(mem_rd16(0x2685U, 0x0000U), frame_bp - 0x6a, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x6a);
    data_reg = (uint16_t)(0x1130U);
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x265EU, 0x0192U));
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (slot_idx));
    data_seg = (uint16_t)(status);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x12)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x12))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    fp_acc = ((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8))) * fp_val);
    fp_offset = (fp_acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6e) + 2U));
    fp_acc = (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x34)));
    fp_acc = ((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x34))) + fp_offset);
    acc = rom_fpu_check_exception(2U, slot_idx, status);
    acc = exec_wfm_cmd_fpu_compare(0U, 0U, 0U, 0U, 0U, 0U);
    fp_scale = (fp_acc);
    acc = param_meas_desc_set(mem_rd16(0x2685U, 0x0000U), 0xFU, frame_bp - 0x7e, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6e) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x38)));
    if ((acc) == (0x1U)) { goto L_0bbf; }
    acc = (uint16_t)(mem_rd16(0x2685U, 0x0000U));
    if ((acc) != (0x3E7U)) { goto L_0bd2; }
L_0bbf:;
    acc = meas_core_dispatch(mem_rd16(0x2685U, 0x0000U), 0xFU);
L_0bd2:;
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x1EE2U, 0x0002U));
    return acc;
}

/* ============================================================================
 * AF86:0BE7 (phys 0xB0447..0xB0553, size=269B)
 * Executive command opcode 319 handler: Executive waveform & display command handlers (fpu_scale)
 * ============================================================================ */
uint16_t exec_cmd_319_exec_wfm_cmd_fpu_scale(uint16_t msg_off, uint16_t msg_seg)
{
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAF86U, ext_seg = 0xAF86U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)fp_scale; (void)limit_val; (void)tmp_val; (void)fp_tmp;
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x1EE2U, 0x0002U), 0x1U);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x26), (uint16_t)(0x1U));
    acc = (uint16_t)(mem_rd16(0x2685U, 0x0000U));
    if ((acc) != (0xFFFFU)) { goto L_0c1f; }
    goto L_0cdf;
L_0c1f:;
    acc = meas_aux3_eval(0x5U, frame_bp - 4, 0x1130U);
    acc = meas_desc_get_record(mem_rd16(0x2685U, 0x0000U), frame_bp - 0x6a, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x6a);
    data_reg = (uint16_t)(0x1130U);
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x265EU, 0x01B6U));
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (slot_idx));
    data_seg = (uint16_t)(status);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x12)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x12))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    fp_acc = ((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8))) * fp_val);
    fp_offset = (fp_acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6e) + 2U));
    fp_acc = (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x60)));
    fp_acc = ((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x60))) + fp_offset);
    acc = rom_fpu_check_exception(2U, slot_idx, status);
    acc = exec_wfm_cmd_fpu_compare(0U, 0U, 0U, 0U, 0U, 0U);
    fp_scale = (fp_acc);
    acc = param_meas_desc_set(mem_rd16(0x2685U, 0x0000U), 0x1FU, frame_bp - 0x7e, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6e) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x38)));
    if ((acc) == (0x1U)) { goto L_0ccc; }
    acc = (uint16_t)(mem_rd16(0x2685U, 0x0000U));
    if ((acc) != (0x3E7U)) { goto L_0cdf; }
L_0ccc:;
    acc = meas_core_dispatch(mem_rd16(0x2685U, 0x0000U), 0x1FU);
L_0cdf:;
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x1EE2U, 0x0002U));
    return acc;
}

/* ============================================================================
 * AF86:0CF4 (phys 0xB0554..0xB0649, size=246B)
 * Executive command opcode 156 handler: Executive waveform & display command handlers (fpu_compare)
 * ============================================================================ */
uint16_t exec_cmd_156_exec_wfm_cmd_fpu_compare(uint16_t msg_off, uint16_t msg_seg)
{
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAF86U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)fp_tmp;
    acc = param_meas_global_get(0U, 0x4U, frame_bp - 0x22, 0x1130U);
    if ((slot_idx) != (0xFFFFU)) { goto L_0d19; }
    goto L_0de4;
L_0d19:;
    acc = meas_limit_dispatch(mem_rd16(0x2685U, 0x0000U), slot_idx, 0x1U, frame_bp - 8, 0x1130U);
    acc = param_meas_aux3_get(0x7U, 0x2U, frame_bp - 0x10, 0x1130U);
    acc = param_meas_aux3_get(0x7U, 0x1U, frame_bp - 0x18, 0x1130U);
    fp_acc = 0.0;
    cmp_lhs = ((0.0) < (fp_scale)) ? 0U : (((0.0) > (fp_scale)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(3U, mem_rd16(0x265EU, 0x012AU), frame_bp - 0x20, 0x1130U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_0d7f; }
    acc = (uint16_t)(0x1U);
    goto L_0d81;
L_0d7f:;
    acc = (uint16_t)((acc) - (acc));
L_0d81:;
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(1U, acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = exec_wfm_cmd_get_state_3(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)), 0U, 0U, 0U, 0U, 0U, 0U, 0U);
    fp_val = (fp_val);
    fp_acc = fp_val;
    cmp_lhs = ((fp_val) < (fp_scale)) ? 0U : (((fp_val) > (fp_scale)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_0db2; }
    fp_acc = fp_scale;
    goto L_0dc5;
L_0db2:;
    fp_acc = fp_val;
    cmp_lhs = ((fp_val) < (fp_offset)) ? 0U : (((fp_val) > (fp_offset)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_0dc9; }
    fp_acc = fp_offset;
L_0dc5:;
    fp_val = (fp_acc);
L_0dc9:;
    acc = meas_limit_dispatch_2(mem_rd16(0x2685U, 0x0000U), slot_idx, 0x1U, frame_bp - 8, 0x1130U);
L_0de4:;
    return acc;
}

/* ============================================================================
 * AF86:0DEA (phys 0xB064A..0xB0713, size=202B)
 * Executive waveform & display command handlers: format_str (80287 FPU)
 * ============================================================================ */
uint16_t exec_wfm_cmd_format_str_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAF86U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_acc; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    if ((buf_seg) == (0x2U)) { goto L_0e01; }
    goto L_0ea1;
L_0e01:;
    acc = param_meas_global_get(0U, 0x4U, frame_bp - 0x1c, 0x1130U);
    acc = meas_limit_dispatch(mem_rd16(0x2685U, 0x0000U), slot_idx, 0x1U, frame_bp - 0x10, 0x1130U);
    acc = param_meas_aux3_get(0x7U, 0x2U, frame_bp - 0x18, 0x1130U);
    fp_acc = 0.0;
    cmp_lhs = ((0.0) < (fp_offset)) ? 0U : (((0.0) > (fp_offset)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_0e58; }
    acc = (uint16_t)(0x1U);
    goto L_0e5a;
L_0e58:;
    acc = (uint16_t)((acc) - (acc));
L_0e5a:;
    status = (uint16_t)(acc);
    fp_acc = fp_scale;
    acc = rom_fpu_check_exception(4U, status, status, frame_bp - 8, 0x1130U);
    acc = exec_wfm_cmd_fpu_scale_5(0U, 0U, 0U, 0U, 0U);
    acc = exec_wfm_cmd_fpu_scale_4(acc, 0U, 0U, 0U);
    fp_acc = fp_scale;
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = rom_sprintf_fmt(4U, wfm_id, buf_off, 0x147CU, 0xAF86U);
L_0ea1:;
    if ((buf_seg) == (0x1U)) { goto L_0eac; }
    acc = (uint16_t)(0x1U);
    goto L_0eae;
L_0eac:;
    acc = (uint16_t)((acc) - (acc));
L_0eae:;
    return acc;
}

/* ============================================================================
 * AF86:0EB4 (phys 0xB0714..0xB071C, size=9B)
 * Executive waveform & display command handlers: get_state
 * ============================================================================ */
uint16_t exec_wfm_cmd_get_state_2(void)
{
    uint16_t acc = 0U;
    return acc;
}

/* ============================================================================
 * AF86:0EBD (phys 0xB071D..0xB07AD, size=145B)
 * Executive command opcode 308 handler: Executive waveform & display command handlers (fpu_scale)
 * ============================================================================ */
uint16_t exec_cmd_308_exec_wfm_cmd_fpu_scale(uint16_t msg_off, uint16_t msg_seg)
{
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, cnt_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAF86U, ext_seg = 0xAF86U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)fp_val; (void)fp_tmp;
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x1EE2U, 0x0002U), 0x1U);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x26), (uint16_t)(0x1U));
    acc = meas_aux3_eval(0x6U, frame_bp - 0x14, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x265EU, 0x0196U));
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (slot_idx));
    data_seg = (uint16_t)(status);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x12)));
    fp_scale = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x12))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    fp_acc = ((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8))) * fp_scale);
    fp_offset = (fp_acc);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    fp_acc = (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    fp_acc = ((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6))) + fp_offset);
    acc = rom_fpu_check_exception(2U, slot_idx, status);
    acc = exec_wfm_cmd_fpu_compare(0U, 0U, 0U, 0U, 0U, 0U);
    fp_val = (fp_acc);
    acc = (uint16_t)(0x3U);
    return acc;
}

/* ============================================================================
 * AF43:137E (phys 0xB07AE..0xB07CF, size=34B)
 * Hardcopy/plotter command handler: get_state
 * ============================================================================ */
uint16_t hc_cmd_get_state(void)
{
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, data_seg = 0xAF43U, ext_seg = 0xAF43U;
    (void)cnt_reg; (void)ext_seg;
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg + 0x2b), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg + 0x2b))) + ((uint8_t)(data_reg & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg - 0x66), (uint8_t)(rot16(mem_rd8(data_seg, (uint16_t)(base_reg + src_reg - 0x66)), (uint8_t)(0xABU))));
    mem_wr16(data_seg, (uint16_t)(0x8380), (uint16_t)((mem_rd16(data_seg, (uint16_t)(0x8380))) + (acc)));
    cnt_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + src_reg)));
    ext_seg = mem_rd16(data_seg, (uint16_t)((base_reg + src_reg) + 2U));
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x1434U, 0x2EF7U));
    return acc;
}

/* ============================================================================
 * AF86:0F70 (phys 0xB07D0..0xB07F2, size=35B)
 * Executive waveform & display command handlers: get_state
 * ============================================================================ */
uint16_t exec_wfm_cmd_get_state_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags, uint16_t aux_val)
{
    uint16_t acc = 0U;
    (void)wfm_id; (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)scale_idx; (void)mode; (void)aux_val;
    if ((flags) != (0x2U)) { goto L_0f89; }
    acc = (uint16_t)(0x1U);
    goto L_0f8c;
L_0f89:;
    acc = (uint16_t)(0x64U);
L_0f8c:;
    return acc;
}

/* ============================================================================
 * AF43:13C3 (phys 0xB07F3..0xB0819, size=39B)
 * Hardcopy/plotter command handler: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t hc_cmd_fpu_calc(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t acc = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)wfm_id; (void)fp_acc; (void)fp_tmp;
    fp_acc = (double)(int16_t)(buf_off);
    acc = rom_fpu_check_exception(0U);
    acc = exec_wfm_cmd_fpu_scale_5(0U, 0U, 0U, 0U, 0U);
    acc = exec_wfm_cmd_eval(acc, 0U, 0U);
    acc = exec_wfm_cmd_fpu_scale_4(acc, 0U, 0U, 0U);
    return acc;
}

/* ============================================================================
 * AF86:0FBA (phys 0xB081A..0xB094A, size=305B)
 * Executive waveform & display command handlers: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t exec_wfm_cmd_fpu_scale_4(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt)
{
    double fp_min = 0.0;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAF86U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_seg; (void)sample_cnt; (void)fp_tmp;
    if ((wfm_id) == (0x0U)) { goto L_0fd4; }
    if ((buf_off) != (0x0U)) { goto L_0fe6; }
    if ((int16_t)(wfm_id) >= (int16_t)(0x0U)) { goto L_0fe6; }
L_0fd4:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xAF86U, (uint16_t)(0x142c)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg), (mem_fpu_rd64_bits(mem_rd64(0xAF86U, (uint16_t)(0x142c)))));
    fp_acc = 0.0;
    goto L_10e5;
L_0fe6:;
    if ((int16_t)(wfm_id) >= (int16_t)(0x0U)) { goto L_0ffc; }
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xAF86U, (uint16_t)(0x1434))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    wfm_id = (uint16_t)(acc);
    acc = (uint16_t)(0xFFFFU);
    goto L_0fff;
L_0ffc:;
    acc = (uint16_t)(0x1U);
L_0fff:;
    status = (uint16_t)(acc);
    acc = (uint16_t)(wfm_id);
    { int16_t divisor = (int16_t)(mem_rd16(0xAF86U, (uint16_t)(0x1436))); if (divisor != 0) { int32_t numer = ((int32_t)(int16_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    acc = (uint16_t)((acc) - (0x10U));
    acc = rom_fpu_load_i16(1U, acc);
    fp_val = (fp_acc);
    acc = (uint16_t)(wfm_id);
    { int16_t divisor = (int16_t)(mem_rd16(0xAF86U, (uint16_t)(0x1438))); if (divisor != 0) { int32_t numer = ((int32_t)(int16_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    acc = rom_fpu_load_i16(1U, data_reg);
    fp_offset = (fp_acc);
    acc = (uint16_t)(wfm_id);
    { int16_t divisor = (int16_t)(mem_rd16(0xAF86U, (uint16_t)(0x1436))); if (divisor != 0) { int32_t numer = ((int32_t)(int16_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    acc = (uint16_t)(data_reg);
    { int16_t divisor = (int16_t)(mem_rd16(0xAF86U, (uint16_t)(0x1438))); if (divisor != 0) { int32_t numer = ((int32_t)(int16_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_1067; }
    if ((acc) == (0x1U)) { goto L_1080; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xAF86U, (uint16_t)(0x144e)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg), (mem_fpu_rd64_bits(mem_rd64(0xAF86U, (uint16_t)(0x144e)))));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xAF86U, (uint16_t)(0x144e))) * fp_offset);
    fp_min = (fp_acc);
    fp_acc = (double)(int16_t)(mem_rd16(0xAF86U, (uint16_t)(0x144c)));
    goto L_109a;
L_1067:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xAF86U, (uint16_t)(0x143a)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg), (mem_fpu_rd64_bits(mem_rd64(0xAF86U, (uint16_t)(0x143a)))));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xAF86U, (uint16_t)(0x143a))) * fp_offset);
    fp_min = (fp_acc);
    fp_acc = 1.0;
    goto L_109a;
L_1080:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xAF86U, (uint16_t)(0x1444)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg), (mem_fpu_rd64_bits(mem_rd64(0xAF86U, (uint16_t)(0x1444)))));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xAF86U, (uint16_t)(0x1444))) * fp_offset);
    fp_min = (fp_acc);
    fp_acc = (double)(int16_t)(mem_rd16(0xAF86U, (uint16_t)(0x1442)));
L_109a:;
    fp_acc = (fp_acc + fp_min);
    fp_scale = (fp_acc);
    if ((buf_off) == (0x0U)) { goto L_10b4; }
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) * fp_scale);
    fp_scale = (fp_acc);
L_10b4:;
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xAF86U, (uint16_t)(0x1456)));
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F9E6_00B4(0U);
    fp_val = (mem_fpu_rd64_bits(mem_rd64(0xAF86U, (uint16_t)(0x1456))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xAF86U, (uint16_t)(0x1456))) * mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg))));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg), (fp_acc));
    fp_acc = fp_scale;
    fp_acc = (fp_scale * fp_val);
L_10e5:;
    return acc;
}

/* ============================================================================
 * AF86:10EB (phys 0xB094B..0xB0A22, size=216B)
 * Executive waveform & display command handlers: eval
 * ============================================================================ */
uint16_t exec_wfm_cmd_eval(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U;
    acc = (uint16_t)(0x12CU);
    acc = (uint16_t)((acc) - (buf_seg));
    status = (uint16_t)(acc);
    if ((buf_seg) != (0x1U)) { goto L_1106; }
    acc = (uint16_t)((acc) - (acc));
    goto L_111c;
L_1106:;
    if ((int16_t)(wfm_id) >= (int16_t)(0x0U)) { goto L_1113; }
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)(0U - (acc));
    goto L_1116;
L_1113:;
    acc = (uint16_t)(wfm_id);
L_1116:;
    { int16_t divisor = (int16_t)(buf_seg); if (divisor != 0) { int32_t numer = ((int32_t)(int16_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    acc = (uint16_t)(data_reg);
L_111c:;
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(buf_seg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(buf_off); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    cur_val = (uint16_t)(acc);
    if ((wfm_id) != (0x0U)) { goto L_1146; }
    if ((int16_t)(buf_off) >= (int16_t)(0x0U)) { goto L_113b; }
    acc = (uint16_t)(status);
    acc = (uint16_t)(0U - (acc));
    goto L_113e;
L_113b:;
    acc = (uint16_t)(status);
L_113e:;
    acc = (uint16_t)((acc) + (cur_val));
    wfm_id = (uint16_t)(acc);
    goto L_11ba;
L_1146:;
    if ((int16_t)(wfm_id) <= (int16_t)(0x0U)) { goto L_1182; }
    if ((slot_idx) == (0x0U)) { goto L_115e; }
    if ((int16_t)(buf_off) >= (int16_t)(0x0U)) { goto L_115e; }
    acc = (uint16_t)(buf_seg);
    cur_val = (uint16_t)((cur_val) + (acc));
L_115e:;
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((acc) - (slot_idx));
    wfm_id = (uint16_t)((wfm_id) + (acc));
    acc = (uint16_t)(wfm_id);
    if ((int16_t)(acc) >= (int16_t)(status)) { goto L_1179; }
    acc = (uint16_t)(status);
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    wfm_id = (uint16_t)((wfm_id) - (acc));
    goto L_11ba;
L_1179:;
    if ((int16_t)(wfm_id) >= (int16_t)(0x12CU)) { goto L_11ba; }
    goto L_11b5;
L_1182:;
    if ((slot_idx) == (0x0U)) { goto L_1191; }
    if ((int16_t)(buf_off) <= (int16_t)(0x0U)) { goto L_1191; }
    buf_off = (uint16_t)((buf_off) - 1U);
L_1191:;
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)((acc) + (cur_val));
    wfm_id = (uint16_t)((wfm_id) + (acc));
    acc = (uint16_t)(status);
    acc = (uint16_t)(0U - (acc));
    if ((int16_t)(acc) >= (int16_t)(wfm_id)) { goto L_11ae; }
    acc = (uint16_t)(status);
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    wfm_id = (uint16_t)((wfm_id) + (acc));
    goto L_11ba;
L_11ae:;
    if ((int16_t)(wfm_id) <= (int16_t)(0xFED4U)) { goto L_11ba; }
L_11b5:;
    wfm_id = (uint16_t)(0x0U);
L_11ba:;
    acc = (uint16_t)(wfm_id);
    return acc;
}

/* ============================================================================
 * AF86:11C3 (phys 0xB0A23..0xB0B5F, size=317B)
 * Executive waveform & display command handlers: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t exec_wfm_cmd_fpu_scale_5(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    uint16_t cur_val = 0U;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)fp_tmp;
    fp_acc = 0.0;
    cmp_lhs = ((0.0) < ((double)(int16_t)(wfm_id))) ? 0U : (((0.0) > ((double)(int16_t)(wfm_id))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((cmp_lhs) != (cmp_rhs)) { goto L_11de; }
L_11d9:;
    acc = (uint16_t)((acc) - (acc));
    goto L_12fa;
L_11de:;
    fp_acc = 0.0;
    cmp_lhs = ((0.0) < ((double)(int16_t)(wfm_id))) ? 0U : (((0.0) > ((double)(int16_t)(wfm_id))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_120b; }
    if ((scale_idx) == (0x0U)) { goto L_11d9; }
    acc = (uint16_t)(0xFFFFU);
    status = (uint16_t)(acc);
    acc = rom_fpu_load_i16(1U, acc);
    fp_acc = (fp_acc * (double)(int16_t)(wfm_id));
    wfm_id = (uint16_t)(int16_t)(fp_acc);
    goto L_1210;
L_120b:;
    status = (uint16_t)(0x1U);
L_1210:;
    fp_acc = (double)(int16_t)(wfm_id);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F9E6_0078(0U);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F8BB_0000(0U);
    fp_val = ((double)(int16_t)(wfm_id));
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    cur_val = (uint16_t)(acc);
    if ((int16_t)(acc) < (int16_t)(0xFFF1U)) { goto L_11d9; }
    fp_acc = (double)(int16_t)(mem_rd16(0xAF86U, (uint16_t)(0x1442)));
    fp_offset = ((double)(int16_t)(mem_rd16(0xAF86U, (uint16_t)(0x1442))));
    fp_acc = fp_val;
    fp_acc = (fp_val - fp_offset);
    acc = rom_fpu_check_exception(0U);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xAF86U, (uint16_t)(0x1456)));
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F9E6_00B4(0U);
    fp_scale = (mem_fpu_rd64_bits(mem_rd64(0xAF86U, (uint16_t)(0x1456))));
    fp_acc = (double)(int16_t)(wfm_id);
    fp_acc = ((double)(int16_t)(wfm_id) / fp_scale);
    fp_acc = (fp_acc + mem_fpu_rd64_bits(mem_rd64(0xAF86U, (uint16_t)(0x145e))));
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F8BB_0000(0U);
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    slot_idx = (uint16_t)(acc);
    if ((int16_t)(acc) >= (int16_t)(0xC8U)) { goto L_12b7; }
    if ((int16_t)(slot_idx) > (int16_t)(0x64U)) { goto L_12af; }
    acc = (uint16_t)((acc) - (acc));
    goto L_12d8;
L_12af:;
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)((acc) - (0x64U));
    goto L_12d8;
L_12b7:;
    if ((int16_t)(slot_idx) >= (int16_t)(0x1F4U)) { goto L_12cc; }
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)((acc) + (0x64U));
    { int16_t divisor = (int16_t)(mem_rd16(0xAF86U, (uint16_t)(0x1466))); if (divisor != 0) { int32_t numer = ((int32_t)(int16_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    goto L_12d8;
L_12cc:;
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)((acc) + (0x1F4U));
    { int16_t divisor = (int16_t)(mem_rd16(0xAF86U, (uint16_t)(0x144c))); if (divisor != 0) { int32_t numer = ((int32_t)(int16_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
L_12d8:;
    slot_idx = (uint16_t)(acc);
    cur_val = (uint16_t)((cur_val) + (0x10U));
    acc = (uint16_t)(cur_val);
    if ((int16_t)(acc) <= (int16_t)(0x64U)) { goto L_12ec; }
    cur_val = (uint16_t)(0x64U);
L_12ec:;
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xAF86U, (uint16_t)(0x1436))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (slot_idx));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(status); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
L_12fa:;
    return acc;
}

/* ============================================================================
 * AF86:1300 (phys 0xB0B60..0xB0B8C, size=45B)
 * Executive waveform & display command handlers: eval
 * ============================================================================ */
uint16_t exec_wfm_cmd_eval_2(uint16_t wfm_id)
{
    uint16_t acc = 0U, data_reg = 0U;
    if ((wfm_id) != (0x0U)) { goto L_1310; }
    acc = (uint16_t)(0xFFF1U);
    goto L_1329;
L_1310:;
    if ((int16_t)(wfm_id) >= (int16_t)(0x0U)) { goto L_131d; }
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)(0U - (acc));
    goto L_1320;
L_131d:;
    acc = (uint16_t)(wfm_id);
L_1320:;
    { int16_t divisor = (int16_t)(mem_rd16(0xAF86U, (uint16_t)(0x1436))); if (divisor != 0) { int32_t numer = ((int32_t)(int16_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    acc = (uint16_t)((acc) - (0x10U));
L_1329:;
    return acc;
}

/* ============================================================================
 * AF86:132D (phys 0xB0B8D..0xB0BD1, size=69B)
 * Executive waveform & display command handlers: fpu_compare (80287 FPU)
 * ============================================================================ */
uint16_t exec_wfm_cmd_fpu_compare(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAF86U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)scale_idx; (void)mode; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    fp_acc = (double)(int16_t)(wfm_id);
    cmp_lhs = (((double)(int16_t)(wfm_id)) < (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xa))))) ? 0U : ((((double)(int16_t)(wfm_id)) > (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xa))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_134d; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xa)));
    goto L_1366;
L_134d:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    fp_acc = (double)(int16_t)(wfm_id);
    cmp_lhs = (((double)(int16_t)(wfm_id)) < (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 2))))) ? 0U : ((((double)(int16_t)(wfm_id)) > (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 2))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_136a; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 2)));
L_1366:;
    wfm_id = (uint16_t)(int16_t)(fp_acc);
L_136a:;
    fp_acc = (double)(int16_t)(wfm_id);
    return acc;
}

/* ============================================================================
 * AF86:1372 (phys 0xB0BD2..0xB0C13, size=66B)
 * Executive waveform & display command handlers: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t exec_wfm_cmd_fpu_scale_6(uint16_t wfm_id, uint16_t buf_off)
{
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp;
    acc = param_trace_desc_get(wfm_id, 0x4U, frame_bp - 4, 0x1130U);
    if ((buf_off) != (0x2U)) { goto L_139c; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xAF86U, (uint16_t)(0x143a)));
    goto L_13a2;
L_139c:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xAF86U, (uint16_t)(0x1468)));
L_13a2:;
    fp_val = (fp_acc);
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) * fp_val);
    return acc;
}

/* ============================================================================
 * AF86:13B4 (phys 0xB0C14..0xB0C7B, size=104B)
 * Executive waveform & display command handlers: format_str (80287 FPU)
 * ============================================================================ */
uint16_t exec_wfm_cmd_format_str_4(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt)
{
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, cnt_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAF86U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_acc; (void)fp_tmp;
    acc = (uint16_t)(mem_rd16(0x2685U, 0x0000U));
    if ((acc) != (0xFFFFU)) { goto L_13d2; }
    acc = (uint16_t)((acc) - (acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)((uint8_t)(acc & 0xFFU)));
    goto L_1416;
L_13d2:;
    acc = meas_aux3_eval(sample_cnt, frame_bp - 0xc, 0x1130U);
    dst_reg = (uint16_t)(buf_seg);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (slot_idx));
    data_seg = (uint16_t)(status);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x12)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x12))));
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = rom_sprintf_len(4U, wfm_id, buf_off, 0x1480U, 0xAF86U);
    acc = (uint16_t)(0x1U);
L_1416:;
    return acc;
}

/* ============================================================================
 * B0CF:0000 (phys 0xB0CF0..0xB0FDF, size=752B)
 * Executive scale command handler: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t exec_scale_cmd_fpu_scale(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t attr_val = 0U;
    uint16_t cfg_word = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t dst_idx = 0U;
    uint16_t entry_id = 0U;
    uint16_t flags = 0U;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t src_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB0CFU, ext_seg = 0xB0CFU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)wfm_id; (void)buf_off; (void)cfg_word; (void)cur_val; (void)entry_id; (void)fp_offset; (void)fp_scale; (void)fp_val; (void)limit_val; (void)range_lo; (void)slot_idx; (void)status; (void)step_cnt; (void)tmp_val; (void)fp_tmp;
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x1EE2U, 0x0002U), 0x1U);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x26), (uint16_t)(0x1U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    range_hi = (uint16_t)(acc);
    acc = meas_desc_get_record(range_hi, frame_bp - 0xa8, 0x1130U);
    acc = (uint16_t)(frame_bp - 0xa8);
    data_reg = (uint16_t)(0x1130U);
    cfg_word = (uint16_t)(acc);
    entry_id = (uint16_t)(data_reg);
    acc = wfm_stat_fpu_calc(range_hi);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x42)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x42) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x38))) == (0x0U)) { goto L_0066; }
    goto L_0197;
L_0066:;
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x2822U, 0x0000U), 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0090; }
    acc = rom_sub_ECF2_00AE(0U);
    if ((acc) != (0x1U)) { goto L_0089; }
L_0089:;
    acc = rom_vrtx_task_yield(0U);
    goto L_0066;
L_0090:;
    range_lo = (uint16_t)(0x0U);
    acc = param_meas_desc_set(range_hi, 0x7U, frame_bp - 0x1c, 0x1130U);
    acc = wfm_stat_fpu_calc_2();
    acc = wfm_stat_process();
    acc = wfm_stat_process_2();
    acc = param_meas_val_get(0x12FU, 0x5U, frame_bp - 0x26, 0x1130U);
    acc = param_meas_val_get(0x130U, 0x5U, frame_bp - 0x2e, 0x1130U);
    acc = param_meas_desc_set(range_hi, 0x5U, frame_bp - 0x26, 0x1130U);
    acc = param_meas_desc_set(range_hi, 0x6U, frame_bp - 0x2e, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x42)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x42) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3e)));
    if ((acc) != (0x14CU)) { goto L_016c; }
    acc = wfm_edge_fpu_calc();
    acc = param_meas_val_get(0x138U, 0x5U, frame_bp - 0x36, 0x1130U);
    acc = param_meas_val_get(0x139U, 0x5U, frame_bp - 0x3e, 0x1130U);
    acc = param_meas_desc_set(range_hi, 0x1CU, frame_bp - 0x36, 0x1130U);
    acc = param_meas_desc_set(range_hi, 0x1DU, frame_bp - 0x3e, 0x1130U);
L_016c:;
    range_lo = (uint16_t)(0x1U);
    acc = param_meas_desc_set(range_hi, 0x7U, frame_bp - 0x1c, 0x1130U);
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x2822U, 0x0000U));
L_0197:;
    acc = rom_ipc_recv(5U, mem_rd16(0x1EE2U, 0x000EU), frame_bp - 0x1a, 0x1130U, acc, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0197; }
    cur_val = (uint16_t)(0x8U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x42)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x42) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    slot_idx = (uint16_t)(acc);
    acc = meas_core_get_state(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3e)));
    status = (uint16_t)(acc);
    acc = call_bank1_api(0xAC25U, 0x0870U, frame_bp - 6, 0x1130U, 0U, 0U); /* meas_ipc_notify */
    step_cnt = (uint16_t)(0x5FU);
    acc = (uint16_t)(mem_rd16(0x1EE2U, 0x000EU));
    limit_val = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x42)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x42) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    tmp_val = (uint16_t)(acc);
    acc = call_bank1_api(0xAC25U, 0x0870U, frame_bp - 0xc, 0x1130U, 0U, 0U); /* meas_ipc_notify */
    acc = rom_sub_F5F3_0F3C(5U, mem_rd16(0x1EE2U, 0x000EU), frame_bp - 0x1a, 0x1130U, 0xEU, 0x1U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0224; }
L_0224:;
    if ((chan_idx) == (0x1U)) { goto L_022d; }
L_022d:;
    acc = vertical_cfg_fpu_calc(range_hi, frame_bp - 0xac, 0x1130U, frame_bp - 0xb0, 0x1130U);
    acc = fpu_fetch_scaled_sample_impl(rec_off);
    fp_acc = (fp_acc * (double)(int16_t)(src_idx));
    fp_acc = (fp_acc + (double)(int16_t)(dst_idx));
    fp_val = (fp_acc);
    acc = fpu_fetch_scaled_sample_impl(rec_seg);
    fp_acc = (fp_acc * (double)(int16_t)(src_idx));
    fp_acc = (fp_acc + (double)(int16_t)(dst_idx));
    fp_scale = (fp_acc);
    acc = param_meas_desc_set(range_hi, 0x5U, frame_bp - 0x26, 0x1130U);
    acc = param_meas_desc_set(range_hi, 0x6U, frame_bp - 0x2e, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x42)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x42) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3e)));
    if ((acc) == (0x14CU)) { goto L_02b4; }
    acc = (uint16_t)(range_hi);
    if ((acc) == (mem_rd16(data_seg, (uint16_t)(dst_reg + 0x42)))) { goto L_02b4; }
L_02b4:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x42)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x42) + 2U));
    acc = vertical_cfg_fpu_calc(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x42)), frame_bp - 0xac, 0x1130U, frame_bp - 0xb0, 0x1130U);
    acc = fpu_fetch_scaled_sample_impl(attr_val);
    fp_acc = (fp_acc * (double)(int16_t)(src_idx));
    fp_acc = (fp_acc + (double)(int16_t)(dst_idx));
    fp_offset = (fp_acc);
    acc = fpu_fetch_scaled_sample_impl(flags);
    return acc;
}

/* ============================================================================
 * B0FE:0000 (phys 0xB0FE0..0xB111A, size=315B)
 * Executive measurement command handlers: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t exec_meas_cmd_fpu_scale(void)
{
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB0FEU, ext_seg = 0xB0FEU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_offset; (void)fp_scale; (void)fp_val; (void)fp_tmp; (void)ext_seg;
    acc = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + src_reg)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + src_reg) + 2U));
    fp_acc = (fp_acc * (double)(int16_t)(tmp_val));
    fp_acc = (fp_acc + (double)(int16_t)(limit_val));
    fp_offset = (fp_acc);
    acc = param_meas_desc_set(status, 0x1CU, frame_bp - 0x36, 0x1130U);
    acc = (uint16_t)(0x1DU);
    goto L_0055;
    fp_acc = 0.0;
    fp_scale = (0.0);
    fp_val = (0.0);
    acc = param_meas_desc_set(status, 0x5U, frame_bp - 0x26, 0x1130U);
    acc = (uint16_t)(0x6U);
L_0055:;
    acc = param_meas_desc_set(status, acc, 0U, 0U);
    acc = param_meas_val_set(0x12FU, 0x5U, frame_bp - 0x26, 0x1130U);
    acc = param_meas_val_set(0x130U, 0x5U, frame_bp - 0x2e, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x42)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x42) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3e)));
    if ((acc) != (0x14CU)) { goto L_00c0; }
    acc = param_meas_val_set(0x138U, 0x5U, frame_bp - 0x36, 0x1130U);
    acc = param_meas_val_set(0x139U, 0x5U, frame_bp - 0x3e, 0x1130U);
L_00c0:;
    acc = wfm_stat_fpu_scale_2(0U, 0x12FU, 0x130U, 0x133U, 0xFFFFU, mem_rd16(0xB0FEU, (uint16_t)(0x43c)), mem_rd16(0xB0FEU, (uint16_t)(0x43e)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x42)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x42) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3e)));
    if ((acc) != (0x14CU)) { goto L_0116; }
    acc = wfm_stat_fpu_scale_2(0x1U, 0x138U, 0x139U, 0x13CU, 0xFFFFU, mem_rd16(0xB0FEU, (uint16_t)(0x43c)), mem_rd16(0xB0FEU, (uint16_t)(0x43e)));
L_0116:;
    acc = meas_chan_process_3();
    acc = meas_chan_process_4(status);
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x02C4U, 0x83EFU));
    return acc;
}

/* ============================================================================
 * B113:0000 (phys 0xB1130..0xB1432, size=771B)
 * Executive command opcode 73,329,330,331 handler: Executive trace command handlers (dispatch)
 * ============================================================================ */
uint16_t exec_cmd_073_exec_trace_cmd_dispatch(uint16_t msg_off, uint16_t msg_seg)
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
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB113U, ext_seg = 0xB113U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    chan_idx = (uint16_t)(0x0U);
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x1EE2U, 0x0002U), 0x1U);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x26), (uint16_t)(0x1U));
    acc = call_bank1_api(0x901BU, 0x067DU, chan_idx, 0U, 0U, 0U); /* meas_update_readout_visibility */
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)));
    slot_idx = (uint16_t)(acc);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(0x0U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    cur_val = (uint16_t)(acc);
L_0054:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(cur_val);
    if ((uint16_t)(acc) <= (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)))) { goto L_0062; }
    goto L_01b9;
L_0062:;
    if ((int16_t)(cur_val) < (int16_t)(0x8U)) { goto L_006b; }
    goto L_01b9;
L_006b:;
    acc = param_trace_desc_get(cur_val, 0x1U, frame_bp - 0x12, 0x1130U);
    acc = param_wfm_attr_get(cur_val, 0x1U, frame_bp - 0xe, 0x1130U);
    if ((attr_val) == (0x1U)) { goto L_009f; }
    if ((rec_off) == (0x0U)) { goto L_00a4; }
L_009f:;
    cur_val = (uint16_t)((cur_val) + 1U);
    goto L_0054;
L_00a4:;
    if ((int16_t)(cur_val) >= (int16_t)(0x8U)) { goto L_00c0; }
    acc = param_wfm_attr_get(cur_val, 0x8U, frame_bp - 0x10, 0x1130U);
    goto L_00c5;
L_00c0:;
    flags = (uint16_t)(0x270FU);
L_00c5:;
    acc = param_meas_desc_set(cur_val, 0x23U, frame_bp - 0x10, 0x1130U);
    acc = param_meas_desc_get(cur_val, 0x16U, frame_bp - 8, 0x1130U);
    acc = meas_chan_coord_4(cur_val, tmp_val);
    if ((acc) == (0x1U)) { goto L_011e; }
    acc = meas_chan_process_7(cur_val);
    acc = param_meas_desc_get(cur_val, 0x16U, frame_bp - 8, 0x1130U);
    goto L_0158;
L_011e:;
    acc = meas_chan_process_14(tmp_val, frame_bp - 0xa, 0x1130U, frame_bp - 0xc, 0x1130U);
    acc = param_meas_desc_set(cur_val, 0x17U, frame_bp - 0xa, 0x1130U);
    acc = param_meas_desc_set(cur_val, 0x24U, frame_bp - 0xc, 0x1130U);
L_0158:;
    acc = param_meas_desc_get(cur_val, 0x11U, frame_bp - 0x14, 0x1130U);
    if ((rec_seg) == (0x0U)) { goto L_0178; }
    goto L_009f;
L_0178:;
    if ((flags) == (0x1U)) { goto L_0191; }
    acc = exec_trace_cmd_coord_6(cur_val);
    if ((acc) == (0x1U)) { goto L_0191; }
    goto L_02e0;
L_0191:;
    acc = (uint16_t)(tmp_val);
    if ((acc) != (cur_val)) { goto L_019c; }
    goto L_009f;
L_019c:;
    if ((limit_val) != (0x1U)) { goto L_01a5; }
    goto L_009f;
L_01a5:;
    acc = exec_trace_cmd_coord_6(acc);
    if ((acc) != (0x1U)) { goto L_01b6; }
    goto L_009f;
L_01b6:;
    goto L_02e0;
L_01b9:;
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x2822U, 0x0000U), 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_01e3; }
    acc = rom_sub_ECF2_00AE(0U);
    if ((acc) != (0x1U)) { goto L_01dc; }
    goto L_02e0;
L_01dc:;
    acc = rom_vrtx_task_yield(0U);
    goto L_01b9;
L_01e3:;
    acc = param_timebase_get(0U, 0xDU, frame_bp - 2, 0x1130U);
    if ((status) == (0x1U)) { goto L_020a; }
    acc = call_bank1_api(0xAC25U, 0x0870U, 0x1118U, 0xB113U, 0U, 0U); /* meas_ipc_notify */
L_020a:;
    mem_wr16(0x2686U, 0x0000U, (uint16_t)(0x1U));
    acc = exec_trace_cmd_coord_3(msg_off, msg_seg);
    if ((acc) == (0x1U)) { goto L_0298; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    base_reg = (uint16_t)(0x23DU);
    cnt_reg = (uint16_t)(0x3U);
L_0232:;
    base_reg = (uint16_t)((base_reg) + 1U);
    base_reg = (uint16_t)((base_reg) + 1U);
    cmp_lhs = (uint16_t)(acc); cmp_rhs = (uint16_t)(mem_rd16(0xB113U, (uint16_t)(base_reg)));
    if (--cnt_reg != 0U) { goto L_0232; }
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0273; }
    switch (base_reg >> 1) {
    default: break;
    }
    cnt_reg = (uint16_t)((cnt_reg) - 1U);
    mem_wr8(data_seg, (uint16_t)(base_reg + dst_reg + 1), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + dst_reg + 1))) + ((uint8_t)(cnt_reg & 0xFFU))));
    data_reg = (uint16_t)((data_reg) - 1U);
    mem_wr16(data_seg, (uint16_t)(base_reg + src_reg + 2), (uint16_t)((mem_rd16(data_seg, (uint16_t)(base_reg + src_reg + 2))) + (base_reg)));
    base_reg = (uint16_t)((base_reg) - 1U);
    acc = (uint16_t)((acc & 0x00FFU) | (((uint16_t)(((uint8_t)((acc >> 8) & 0xFFU)) + (mem_rd8(data_seg, (uint16_t)(dst_reg + 2)))) & 0xFFU) << 8));
    acc = exec_trace_cmd_coord(msg_off, msg_seg);
    goto L_0270;
    acc = exec_trace_cmd_coord_2(msg_off, msg_seg);
    goto L_0270;
    acc = exec_trace_cmd_fpu_calc(msg_off, msg_seg);
L_0270:;
L_0273:;
    acc = meas_chan_process_3();
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0x1U)) { goto L_0298; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)));
    if ((acc) == (0xFFFFU)) { goto L_0298; }
    acc = meas_chan_process_4(acc);
L_0298:;
    acc = (uint16_t)(mem_rd16(0x2686U, 0x0000U));
    if ((acc) == (0x1U)) { goto L_02b1; }
    acc = call_bank1_api(0xAC25U, 0x0870U, 0x1118U, 0xB113U, 0U, 0U); /* meas_ipc_notify */
L_02b1:;
    acc = call_bank1_api(0xAC25U, 0x0870U, 0x110EU, 0xB113U, 0U, 0U); /* meas_ipc_notify */
    if ((status) == (0x1U)) { goto L_02d1; }
    acc = call_bank1_api(0xAC25U, 0x0870U, 0x1116U, 0xB113U, 0U, 0U); /* meas_ipc_notify */
L_02d1:;
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x2822U, 0x0000U));
L_02e0:;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(slot_idx);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(acc));
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x1EE2U, 0x0002U));
    return acc;
}

/* ============================================================================
 * B113:0303 (phys 0xB1433..0xB15C9, size=407B)
 * Executive trace command handlers: coord
 * ============================================================================ */
uint16_t exec_trace_cmd_coord(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB113U;
    (void)wfm_id; (void)buf_off; (void)attr_val;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1c)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1e)));
    attr_val = (uint16_t)(acc);
    step_cnt = (uint16_t)(data_reg);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    status = (uint16_t)(acc);
L_0320:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(status);
    if ((uint16_t)(acc) <= (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)))) { goto L_032e; }
    goto L_03e8;
L_032e:;
    if ((int16_t)(status) < (int16_t)(0x8U)) { goto L_0337; }
    goto L_03e8;
L_0337:;
    acc = param_trace_desc_get(status, 0x1U, frame_bp - 0xa, 0x1130U);
    acc = param_wfm_attr_get(status, 0x1U, frame_bp - 8, 0x1130U);
    if ((tmp_val) != (0x0U)) { goto L_03e2; }
    if ((limit_val) != (0x0U)) { goto L_03e2; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0xCBU)) { goto L_037c; }
    slot_idx = (uint16_t)(0x1U);
    goto L_0390;
L_037c:;
    acc = param_meas_desc_get(status, 0x12U, frame_bp - 4, 0x1130U);
L_0390:;
    if ((int16_t)(slot_idx) <= (int16_t)(0x0U)) { goto L_03cc; }
    acc = param_meas_desc_get(status, 0x11U, frame_bp - 6, 0x1130U);
    if ((cur_val) == (0x0U)) { goto L_03b3; }
    goto L_047b;
L_03b3:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    acc = exec_trace_cmd_get_state(status, mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    if ((acc) != (0x1U)) { goto L_03cc; }
    goto L_0494;
L_03cc:;
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) + 1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(acc));
    acc = rom_sub_EEB5_01B1(2U, dst_reg, step_cnt);
L_03e2:;
    status = (uint16_t)((status) + 1U);
    goto L_0320;
L_03e8:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    if ((uint16_t)(acc) > (uint16_t)(0x8U)) { goto L_03f6; }
    acc = (uint16_t)(0x8U);
L_03f6:;
    status = (uint16_t)(acc);
L_03f9:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(status);
    if ((uint16_t)(acc) <= (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)))) { goto L_0407; }
    goto L_0494;
L_0407:;
    acc = param_wfm_attr_get(status, 0x1U, frame_bp - 8, 0x1130U);
    if ((tmp_val) != (0x0U)) { goto L_0475; }
    acc = rom_sub_E93E_07F3(1U, status);
    if ((acc) != (0x1U)) { goto L_0475; }
    acc = param_meas_desc_get(status, 0x12U, frame_bp - 4, 0x1130U);
    if ((int16_t)(slot_idx) <= (int16_t)(0x0U)) { goto L_045f; }
    acc = exec_trace_cmd_coord_5(status, 0xFFFEU);
    if ((acc) == (0x1U)) { goto L_0494; }
L_045f:;
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) + 1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(acc));
    acc = rom_sub_EEB5_01B1(2U, dst_reg, step_cnt);
L_0475:;
    status = (uint16_t)((status) + 1U);
    goto L_03f9;
L_047b:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    acc = exec_trace_cmd_coord_5(status, mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    if ((acc) == (0x1U)) { goto L_0494; }
    goto L_03cc;
L_0494:;
    return acc;
}

/* ============================================================================
 * B113:049A (phys 0xB15CA..0xB1648, size=127B)
 * Executive trace command handlers: coord
 * ============================================================================ */
uint16_t exec_trace_cmd_coord_2(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB113U;
    (void)wfm_id; (void)buf_off; (void)cur_val; (void)slot_idx;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1c)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1e)));
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(data_reg);
    acc = param_meas_desc_get(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)), 0x11U, frame_bp - 2, 0x1130U);
    if ((status) != (0x0U)) { goto L_04fa; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = exec_trace_cmd_get_state(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)), mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    if ((acc) == (0x1U)) { goto L_0513; }
L_04e4:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = exec_trace_cmd_process_3(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)), mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    goto L_0513;
L_04fa:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = exec_trace_cmd_coord_5(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)), mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    if ((acc) != (0x1U)) { goto L_04e4; }
L_0513:;
    return acc;
}

/* ============================================================================
 * B113:0519 (phys 0xB1649..0xB1828, size=480B)
 * Executive trace command handlers: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t exec_trace_cmd_fpu_calc(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t attr_val = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    double fp_min = 0.0;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_lo = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB113U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)wfm_id; (void)buf_off; (void)chan_idx; (void)cur_val; (void)fp_min; (void)fp_offset; (void)fp_scale; (void)fp_val; (void)mode_val; (void)slot_idx; (void)status; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = meas_desc_get_record(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)), frame_bp - 0x9a, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x9a);
    data_reg = (uint16_t)(0x1130U);
    mode_val = (uint16_t)(acc);
    chan_idx = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = wfm_stat_fpu_calc(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x9e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x9e) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x38))) != (0x0U)) { goto L_05bf; }
    acc = exec_trace_cmd_process_2(0x14CU);
    acc = param_meas_val_get(0x12FU, 0x5U, frame_bp - 8, 0x1130U);
    acc = param_meas_val_get(0x130U, 0x5U, frame_bp - 0x10, 0x1130U);
    acc = param_meas_val_get(0x138U, 0x5U, frame_bp - 0x18, 0x1130U);
    acc = param_meas_val_get(0x139U, 0x5U, frame_bp - 0x20, 0x1130U);
    goto L_0697;
L_05bf:;
    acc = rom_sub_F2EB_014F(5U, mem_rd16(0x1EE2U, 0x000CU), frame_bp - 0x34, 0x1130U, 0U, 0xC8U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_05eb; }
    acc = rom_sub_ECF2_00AE(0U);
    if ((acc) != (0x1U)) { goto L_05bf; }
    goto L_06f3;
L_05eb:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    if ((uint16_t)(acc) < (uint16_t)(0x8U)) { goto L_05fd; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x9e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x9e) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
L_05fd:;
    range_lo = (uint16_t)(acc);
    cur_val = (uint16_t)(0x5FU);
    acc = (uint16_t)(mem_rd16(0x1EE2U, 0x000CU));
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(range_lo);
    status = (uint16_t)(acc);
    acc = call_bank1_api(0xAC25U, 0x0870U, frame_bp - 0x26, 0x1130U, 0U, 0U); /* meas_ipc_notify */
    acc = rom_ipc_recv(5U, mem_rd16(0x1EE2U, 0x000CU), frame_bp - 0x34, 0x1130U, 0xEU, 0x1U);
    if ((flags) != (0x1U)) { goto L_0684; }
    acc = fpu_fetch_scaled_sample_impl(step_cnt);
    fp_val = (fp_acc);
    acc = fpu_fetch_scaled_sample_impl(attr_val);
    fp_scale = (fp_acc);
    acc = fpu_fetch_scaled_sample_impl(tmp_val);
    fp_offset = (fp_acc);
    acc = fpu_fetch_scaled_sample_impl(limit_val);
    fp_min = (fp_acc);
    goto L_0697;
L_0684:;
    fp_acc = 0.0;
    fp_min = (0.0);
    fp_offset = (0.0);
    fp_scale = (0.0);
    fp_val = (0.0);
L_0697:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = param_meas_desc_set(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)), 0x5U, frame_bp - 8, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = param_meas_desc_set(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)), 0x6U, frame_bp - 0x10, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = param_meas_desc_set(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)), 0x1CU, frame_bp - 0x18, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = param_meas_desc_set(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)), 0x1DU, frame_bp - 0x20, 0x1130U);
L_06f3:;
    return acc;
}

/* ============================================================================
 * B113:06F9 (phys 0xB1829..0xB1B38, size=784B)
 * Executive trace command handlers: coord
 * ============================================================================ */
uint16_t exec_trace_cmd_coord_3(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t attr_val = 0U;
    uint16_t cfg_word = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t entry_id = 0U;
    uint16_t err_code = 0U;
    uint16_t limit_val = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB113U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)wfm_id; (void)buf_off; (void)cfg_word; (void)entry_id; (void)mode_val; (void)range_hi; (void)range_lo; (void)slot_idx; (void)cmp_lhs; (void)cmp_rhs;
    acc = exec_trace_cmd_process();
    slot_idx = (uint16_t)(acc);
    if ((acc) != (0x1U)) { goto L_0711; }
L_0711:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1c)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1e)));
    range_lo = (uint16_t)(acc);
    mode_val = (uint16_t)(data_reg);
    limit_val = (uint16_t)(0x0U);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    status = (uint16_t)(acc);
L_072b:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(status);
    if ((uint16_t)(acc) <= (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)))) { goto L_0739; }
    goto L_08ee;
L_0739:;
    if ((int16_t)(status) < (int16_t)(0x8U)) { goto L_0742; }
    goto L_0958;
L_0742:;
    acc = param_wfm_attr_get(status, 0x1U, frame_bp - 0x14, 0x1130U);
    acc = param_trace_desc_get(status, 0x1U, frame_bp - 0x16, 0x1130U);
    if ((rec_seg) == (0x0U)) { goto L_0773; }
    goto L_08e8;
L_0773:;
    if ((chan_idx) == (0x0U)) { goto L_077c; }
    goto L_08e8;
L_077c:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x1a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x1a) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) == (0xCBU)) { goto L_07a1; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    if ((acc) == (0x14AU)) { goto L_07a1; }
    if ((acc) != (0x49U)) { goto L_07a8; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x1a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x1a) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    if ((acc) == (0xFFFEU)) { goto L_07a8; }
L_07a1:;
    step_cnt = (uint16_t)(0x1U);
    goto L_07bc;
L_07a8:;
    acc = param_meas_desc_get(status, 0x12U, frame_bp - 0xc, 0x1130U);
L_07bc:;
    if ((int16_t)(step_cnt) > (int16_t)(0x0U)) { goto L_07c5; }
    goto L_08e8;
L_07c5:;
    acc = param_meas_desc_get(status, 0x16U, frame_bp - 0xe, 0x1130U);
    acc = param_meas_desc_get(status, 0x11U, frame_bp - 6, 0x1130U);
    if ((cur_val) == (0x1U)) { goto L_07f6; }
    goto L_08e8;
L_07f6:;
    acc = exec_trace_cmd_coord_4(status);
    acc = param_meas_desc_get(attr_val, 0x12U, frame_bp - 8, 0x1130U);
    acc = param_meas_desc_get(attr_val, 0x11U, frame_bp - 6, 0x1130U);
    if ((tmp_val) == (0x0U)) { goto L_0845; }
    if ((cur_val) == (0x0U)) { goto L_0845; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(attr_val);
    if ((uint16_t)(acc) < (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)))) { goto L_0845; }
    if ((uint16_t)(acc) <= (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)))) { goto L_0850; }
L_0845:;
    acc = exec_trace_cmd_coord_4(attr_val);
L_0850:;
    acc = param_meas_desc_get(status, 0x22U, frame_bp - 0x10, 0x1130U);
    acc = param_meas_desc_set(status, 0x22U, frame_bp - 2, 0x1130U);
    if ((int16_t)(attr_val) >= (int16_t)(0x8U)) { goto L_08a6; }
    acc = param_meas_desc_get(status, 0x24U, frame_bp - 0x12, 0x1130U);
    acc = param_meas_desc_set(status, 0x24U, frame_bp - 0xe, 0x1130U);
L_08a6:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x1a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x1a) + 2U));
    acc = meas_core_coord(status, mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    limit_val = (uint16_t)((limit_val) + (acc));
    acc = param_meas_desc_set(status, 0x22U, frame_bp - 0x10, 0x1130U);
    if ((int16_t)(attr_val) >= (int16_t)(0x8U)) { goto L_08e8; }
    acc = param_meas_desc_set(status, 0x24U, frame_bp - 0x12, 0x1130U);
L_08e8:;
    status = (uint16_t)((status) + 1U);
    goto L_072b;
L_08ee:;
    if ((int16_t)(limit_val) > (int16_t)(0x0U)) { goto L_08f7; }
L_08f7:;
    acc = call_bank1_api(0xAC25U, 0x0870U, 0x1116U, 0xB113U, 0U, 0U); /* meas_ipc_notify */
    mem_wr16(0x2686U, 0x0000U, (uint16_t)(0x0U));
    mem_wr16(0x2686U, 0x0004U, (uint16_t)(0x0U));
    cfg_word = (uint16_t)(0x5EU);
    acc = (uint16_t)(mem_rd16(0x1EE2U, 0x000CU));
    entry_id = (uint16_t)(acc);
    if ((int16_t)(limit_val) > (int16_t)(0x18U)) { goto L_0930; }
    acc = (uint16_t)(limit_val);
    goto L_0933;
L_0930:;
    acc = (uint16_t)(0x18U);
L_0933:;
    err_code = (uint16_t)(acc);
    acc = (uint16_t)(limit_val);
    acc = (uint16_t)((acc) - (err_code));
    mem_wr16(0x2686U, 0x0002U, (uint16_t)(acc));
    range_hi = (uint16_t)(0x0U);
    acc = call_bank1_api(0xAC25U, 0x0870U, frame_bp - 0x22, 0x1130U, 0U, 0U); /* meas_ipc_notify */
L_0958:;
    acc = param_wfm_attr_get(status, 0x1U, frame_bp - 0x14, 0x1130U);
    if ((rec_seg) == (0x0U)) { goto L_0975; }
L_0975:;
    acc = rom_sub_E93E_07F3(1U, status);
    if ((acc) == (0x1U)) { goto L_0988; }
L_0988:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    if ((acc) == (0x14AU)) { goto L_09a3; }
    if ((acc) != (0x49U)) { goto L_09aa; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x1a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x1a) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    if ((acc) == (0xFFFEU)) { goto L_09aa; }
L_09a3:;
    step_cnt = (uint16_t)(0x1U);
    goto L_09be;
L_09aa:;
    acc = param_meas_desc_get(status, 0x12U, frame_bp - 0xc, 0x1130U);
L_09be:;
    if ((int16_t)(step_cnt) > (int16_t)(0x0U)) { goto L_09c7; }
L_09c7:;
    acc = exec_trace_cmd_coord_4(status);
    acc = param_meas_desc_get(status, 0x16U, frame_bp - 0xe, 0x1130U);
    acc = meas_chan_coord_4(status, attr_val);
    cmp_lhs = (uint16_t)(acc); cmp_rhs = (uint16_t)(0x1U);
    acc = meas_chan_process_7(status);
    return acc;
}

/* ============================================================================
 * B0FE:0B59 (phys 0xB1B39..0xB1BD0, size=152B)
 * Executive measurement command handlers: coord
 * ============================================================================ */
uint16_t exec_meas_cmd_coord(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB0FEU;
    (void)meas_id; (void)chan_id;
    acc = param_meas_desc_get(status, 0x16U, 0U, 0U);
    acc = param_meas_desc_get(step_cnt, 0x12U, frame_bp - 8, 0x1130U);
    acc = param_meas_desc_get(step_cnt, 0x11U, frame_bp - 6, 0x1130U);
    if ((tmp_val) == (0x0U)) { goto L_0bac; }
    if ((cur_val) == (0x0U)) { goto L_0bac; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(step_cnt);
    if ((uint16_t)(acc) < (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)))) { goto L_0bac; }
    if ((uint16_t)(acc) <= (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)))) { goto L_0bb7; }
L_0bac:;
    acc = exec_trace_cmd_coord_4(step_cnt);
L_0bb7:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x1a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x1a) + 2U));
    acc = meas_core_coord(status, mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    limit_val = (uint16_t)((limit_val) + (acc));
    acc = rom_sub_ECF2_00AE(0U);
    slot_idx = (uint16_t)(acc);
    if ((acc) == (0x1U)) { goto L_0bdb; }
L_0bdb:;
    acc = call_bank1_api(0xAC25U, 0x0870U, 0x1112U, 0xB0FEU, 0U, 0U); /* meas_ipc_notify */
    acc = (uint16_t)(slot_idx);
    return acc;
}

/* ============================================================================
 * B113:0AA1 (phys 0xB1BD1..0xB1C66, size=150B)
 * Executive trace command handlers: process
 * ============================================================================ */
uint16_t exec_trace_cmd_process(void)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)limit_val; (void)tmp_val;
L_0aa9:;
    acc = rom_ipc_recv(5U, mem_rd16(0x1EE2U, 0x000CU), cur_val, slot_idx, acc, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0aa9; }
    status = (uint16_t)(0x0U);
    acc = call_bank1_api(0xAC25U, 0x0870U, 0x110CU, 0xB113U, 0U, 0U); /* meas_ipc_notify */
    acc = call_bank1_api(0xAC25U, 0x0870U, 0x1110U, 0xB113U, 0U, 0U); /* meas_ipc_notify */
    limit_val = (uint16_t)(0x61U);
    acc = (uint16_t)(mem_rd16(0x1EE2U, 0x000CU));
    tmp_val = (uint16_t)(acc);
    acc = call_bank1_api(0xAC25U, 0x0870U, frame_bp - 0xa, 0x1130U, 0U, 0U); /* meas_ipc_notify */
L_0b01:;
    acc = rom_sub_F2EB_014F(5U, mem_rd16(0x1EE2U, 0x000CU), cur_val, slot_idx, 0U, 0xC8U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0b2e; }
    acc = rom_sub_ECF2_00AE(0U);
    status = (uint16_t)(acc);
    if ((acc) != (0x1U)) { goto L_0b01; }
L_0b2e:;
    acc = (uint16_t)(status);
    return acc;
}

/* ============================================================================
 * B113:0B37 (phys 0xB1C67..0xB1CD7, size=113B)
 * Executive trace command handlers: coord
 * ============================================================================ */
uint16_t exec_trace_cmd_coord_4(uint16_t wfm_id)
{
    uint16_t slot_idx = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)cmp_lhs; (void)cmp_rhs;
    if ((int16_t)(wfm_id) >= (int16_t)(0x8U)) { goto L_0b84; }
    acc = param_cursor_cfg_get(wfm_id, 0x11U, frame_bp - 0xa, 0x1130U);
    acc = wfm_router_process_2(wfm_id);
    slot_idx = (uint16_t)(acc);
    acc = param_trace_base_get(slot_idx, 0x3U, frame_bp - 0xe, 0x1130U);
    acc = (uint16_t)(wfm_id);
    slot_idx = (uint16_t)(acc);
L_0b84:;
    acc = param_trace_state_get(wfm_id, 0x3U, frame_bp - 0xa, 0x1130U);
    cmp_lhs = (uint16_t)(mem_rd16(0xB113U, (uint16_t)(0x111a))); cmp_rhs = (uint16_t)(0x0U);
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0x4U));
    return acc;
}

/* ============================================================================
 * B0FE:0CF8 (phys 0xB1CD8..0xB1D0D, size=54B)
 * Executive measurement command handlers: process
 * ============================================================================ */
uint16_t exec_meas_cmd_process(uint16_t meas_id)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)cur_val; (void)status; (void)tmp_val; (void)cmp_lhs; (void)cmp_rhs;
    acc = (uint16_t)(meas_id);
    cur_val = (uint16_t)(acc);
    acc = acq_main_copy_buf(meas_id, frame_bp - 0xfc, 0x1130U, 0U);
    acc = cal_mgr_fpu_calc(frame_bp - 0xfc, 0x1130U);
    tmp_val = (uint16_t)(acc);
    cmp_lhs = (uint16_t)(slot_idx); cmp_rhs = (uint16_t)(0x0U);
    status = (uint16_t)(0x1EU);
    return acc;
}

/* ============================================================================
 * B0FE:0D2E (phys 0xB1D0E..0xB1D5A, size=77B)
 * Executive measurement command handlers: process
 * ============================================================================ */
uint16_t exec_meas_cmd_process_2(uint16_t meas_id)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)cur_val; (void)slot_idx; (void)status;
    acc = (uint16_t)(limit_val);
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(step_cnt);
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(0xFEU);
    acc = call_bank1_api(0xAC25U, 0x0870U, frame_bp - 8, 0x1130U, 0U, 0U); /* meas_ipc_notify */
    goto L_0d75;
    acc = scale_eng_copy_buf(meas_id, frame_bp - 0x46, 0x1130U);
    acc = scale_eng_ipc_send_3(frame_bp - 0x46, 0x1130U, limit_val, step_cnt, 0xFEU);
L_0d75:;
    return acc;
}

/* ============================================================================
 * B113:0C2B (phys 0xB1D5B..0xB1D5D, size=3B)
 * Executive trace command handlers: get_state
 * ============================================================================ */
uint16_t exec_trace_cmd_get_state(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t acc = 0U;
    (void)wfm_id; (void)buf_off;
    return acc;
}

/* ============================================================================
 * B0FE:0D7E (phys 0xB1D5E..0xB1DEE, size=145B)
 * Executive measurement command handlers: coord
 * ============================================================================ */
uint16_t exec_meas_cmd_coord_2(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, dst_reg = 0U, frame_bp = 0U, stack_sp = 0U, data_seg = 0xB0FEU, ext_seg = 0xB0FEU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    frame_bp = (uint16_t)(stack_sp);
    status = (uint16_t)(0x0U);
    acc = wfm_stat_fpu_calc(meas_id);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0e06; }
    if ((chan_id) != (0xFFFEU)) { goto L_0dfb; }
    acc = meas_chan_process_3();
    acc = meas_chan_process_4(meas_id);
    slot_idx = (uint16_t)(0x12CU);
L_0db2:;
    if ((int16_t)(slot_idx) > (int16_t)(0x14CU)) { goto L_0e06; }
    acc = meas_val_eval(slot_idx, frame_bp - 0xc, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xc) + 2U));
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2))) <= (int16_t)(0x0U)) { goto L_0df6; }
    acc = meas_type_eval(slot_idx, frame_bp - 8, 0x1130U);
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = call_far_rom(0xB0FEU, (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg + 4))), acc, 0U);
    acc = rom_sub_ECF2_00AE(0U);
    status = (uint16_t)(acc);
    if ((acc) == (0x1U)) { goto L_0e06; }
L_0df6:;
    slot_idx = (uint16_t)((slot_idx) + 1U);
    goto L_0db2;
L_0dfb:;
    acc = exec_trace_cmd_process_2(chan_id);
L_0e06:;
    acc = (uint16_t)(status);
    return acc;
}

/* ============================================================================
 * B113:0CBF (phys 0xB1DEF..0xB1E43, size=85B)
 * Executive trace command handlers: process
 * ============================================================================ */
uint16_t exec_trace_cmd_process_2(uint16_t wfm_id)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB113U, ext_seg = 0xB113U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)slot_idx;
    acc = meas_type_eval(wfm_id, frame_bp - 4, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10)));
    acc = (uint16_t)((acc) | (mem_rd16(data_seg, (uint16_t)(dst_reg + 0x12))));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0d07; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x12)));
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(data_reg);
L_0cee:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) == (0xFFFFU)) { goto L_0d07; }
    acc = exec_trace_cmd_process_2(acc);
    cur_val = (uint16_t)((cur_val) + (0x2U));
    goto L_0cee;
L_0d07:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = call_far_rom(0xB113U, (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg + 4))), acc, 0U);
    return acc;
}

/* ============================================================================
 * B113:0D14 (phys 0xB1E44..0xB1EE9, size=166B)
 * Executive trace command handlers: coord
 * ============================================================================ */
uint16_t exec_trace_cmd_coord_5(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB113U;
    (void)attr_val; (void)flags; (void)status;
    cur_val = (uint16_t)(0x0U);
    acc = wfm_stat_fpu_calc(wfm_id);
    if ((buf_off) == (0xFFFEU)) { goto L_0d39; }
    tmp_val = (uint16_t)(0x1U);
    goto L_0d68;
L_0d39:;
    acc = meas_desc_get_record(wfm_id, frame_bp - 0x7a, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x7a);
    data_reg = (uint16_t)(0x1130U);
    flags = (uint16_t)(acc);
    attr_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x7e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x7e) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3a)));
    tmp_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3c)));
    if ((acc) != (0x2U)) { goto L_0d68; }
    tmp_val = (uint16_t)((tmp_val) - 1U);
L_0d68:;
    limit_val = (uint16_t)(0x0U);
L_0d6d:;
    acc = (uint16_t)(limit_val);
    if ((int16_t)(acc) >= (int16_t)(tmp_val)) { goto L_0db1; }
L_0d75:;
    acc = exec_trace_cmd_process_4(frame_bp - 0xe, 0x1130U);
    if ((acc) == (0x1U)) { goto L_0d96; }
    acc = rom_sub_ECF2_00AE(0U);
    cur_val = (uint16_t)(acc);
    if ((acc) != (0x1U)) { goto L_0d75; }
    goto L_0db1;
L_0d96:;
    acc = (uint16_t)(wfm_id);
    status = (uint16_t)(acc);
    acc = wfm_pulse_coord(frame_bp - 0xe, 0x1130U, 0U);
    limit_val = (uint16_t)((limit_val) + 1U);
    goto L_0d6d;
L_0db1:;
    acc = (uint16_t)(cur_val);
    return acc;
}

/* ============================================================================
 * B113:0DBA (phys 0xB1EEA..0xB1FE5, size=252B)
 * Executive trace command handlers: process
 * ============================================================================ */
uint16_t exec_trace_cmd_process_3(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB113U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)cur_val; (void)tmp_val;
    if ((buf_off) == (0xFFFEU)) { goto L_0dcb; }
    goto L_0e65;
L_0dcb:;
    attr_val = (uint16_t)(0x0U);
    status = (uint16_t)(0x0U);
L_0dd5:;
    if ((int16_t)(status) < (int16_t)(0x6U)) { goto L_0dde; }
    goto L_0eb0;
L_0dde:;
    acc = meas_slot_copy_buf(wfm_id, status, frame_bp - 6, 0x1130U);
    acc = (uint16_t)(frame_bp - 6);
    data_reg = (uint16_t)(0x1130U);
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    if ((acc) == (0xFFFFU)) { goto L_0e5f; }
    acc = meas_val_eval(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)), frame_bp - 0xe, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    if ((acc) != (0x1U)) { goto L_0e40; }
    acc = (uint16_t)(attr_val);
    attr_val = (uint16_t)((attr_val) + 1U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0e5f; }
    acc = rom_report_instrument_error(4U, 0x122U, acc, 0U, acc);
    goto L_0e5c;
L_0e40:;
    acc = (uint16_t)(step_cnt);
    acc = (uint16_t)((acc) + (0x1EU));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    acc = meas_limit_dispatch_2(wfm_id, mem_rd16(data_seg, (uint16_t)(dst_reg + 2)), 0x1U, acc, limit_val);
L_0e5c:;
L_0e5f:;
    status = (uint16_t)((status) + 1U);
    goto L_0dd5;
L_0e65:;
    acc = meas_val_eval(buf_off, frame_bp - 0xe, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    if ((acc) != (0x1U)) { goto L_0e94; }
    acc = rom_report_instrument_error(4U, 0x122U, acc, 0U, acc);
    goto L_0ead;
L_0e94:;
    acc = (uint16_t)(step_cnt);
    acc = (uint16_t)((acc) + (0x1EU));
    acc = meas_limit_dispatch_2(wfm_id, buf_off, 0x1U, acc, limit_val);
L_0ead:;
L_0eb0:;
    return acc;
}

/* ============================================================================
 * B113:0EB6 (phys 0xB1FE6..0xB207A, size=149B)
 * Executive trace command handlers: process
 * ============================================================================ */
uint16_t exec_trace_cmd_process_4(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)cur_val; (void)slot_idx; (void)status; (void)tmp_val;
    acc = rom_sub_F2EB_014F(5U, mem_rd16(0x1EE2U, 0x000CU), wfm_id, buf_off, 0xEU, 0xC8U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0f43; }
    mem_wr16(0x2686U, 0x0004U, (uint16_t)((mem_rd16(0x2686U, 0x0004U)) + 1U));
    acc = (uint16_t)(mem_rd16(0x2686U, 0x0004U));
    if ((int16_t)(acc) < (int16_t)(0x12U)) { goto L_0f3e; }
    if ((int16_t)(mem_rd16(0x2686U, 0x0002U)) <= (int16_t)(0x0U)) { goto L_0f3e; }
    acc = (uint16_t)(mem_rd16(0x2686U, 0x0002U));
    if ((int16_t)(acc) <= (int16_t)(0x12U)) { goto L_0f01; }
    acc = (uint16_t)(0x12U);
L_0f01:;
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(0x5EU);
    acc = (uint16_t)(mem_rd16(0x1EE2U, 0x000CU));
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(limit_val);
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(0x1U);
    acc = call_bank1_api(0xAC25U, 0x0870U, frame_bp - 8, 0x1130U, 0U, 0U); /* meas_ipc_notify */
    acc = (uint16_t)(limit_val);
    mem_wr16(0x2686U, 0x0002U, (uint16_t)((mem_rd16(0x2686U, 0x0002U)) - (acc)));
    mem_wr16(0x2686U, 0x0004U, (uint16_t)(0x0U));
L_0f3e:;
    acc = (uint16_t)(0x1U);
    goto L_0f45;
L_0f43:;
    acc = (uint16_t)((acc) - (acc));
L_0f45:;
    return acc;
}

/* ============================================================================
 * B113:0F4B (phys 0xB207B..0xB2217, size=413B)
 * Executive trace command handlers: coord
 * ============================================================================ */
uint16_t exec_trace_cmd_coord_6(uint16_t wfm_id)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB113U, ext_seg = 0xB113U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    acc = param_timebase_get(0U, 0xDU, frame_bp - 0xc, 0x1130U);
    if ((step_cnt) != (0x1U)) { goto L_0f70; }
    goto L_10df;
L_0f70:;
    acc = param_trace_desc_get(wfm_id, 0x24U, frame_bp - 2, 0x1130U);
    if ((status) != (0x0U)) { goto L_0f8d; }
    goto L_10df;
L_0f8d:;
    acc = rom_sub_ECF2_00AE(0U);
    if ((acc) != (0x1U)) { goto L_0f9c; }
    acc = (uint16_t)((acc) - (acc));
    goto L_10e2;
L_0f9c:;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) == (0x1U)) { goto L_0fae; }
    goto L_10d7;
L_0fae:;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x22)));
    if ((acc) != (0x1U)) { goto L_1030; }
    acc = rom_ipc_recv(5U, mem_rd16(0x1EE2U, 0x0006U), frame_bp - 0xa, 0x1130U, acc, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0fe2; }
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    if ((acc) != (0x1U)) { goto L_1030; }
L_0fe2:;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = meas_lookup_channel_tag_impl(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)), 0U, frame_bp - 4, 0x1130U, frame_bp - 6, 0x1130U);
    acc = call_bank1_api(0xC7BFU, 0x07EFU, slot_idx, mem_rd16(0x1EE2U, 0x0006U), cur_val, 0U); /* wfm_router_publish */
    cur_val = (uint16_t)(0x0U);
    acc = param_meas_global_set(0U, 0x1U, frame_bp - 6, 0x1130U);
L_1030:;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = param_meas_desc_get(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)), 0x16U, frame_bp - 8, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x24)));
    if ((acc) != (0x1U)) { goto L_10d7; }
    acc = rom_ipc_recv(5U, mem_rd16(0x1EE2U, 0x0008U), frame_bp - 0xa, 0x1130U, acc, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_1088; }
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    if ((acc) != (0x1U)) { goto L_10d7; }
L_1088:;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = meas_lookup_channel_tag_impl(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)), 0x1U, frame_bp - 4, 0x1130U, frame_bp - 6, 0x1130U);
    acc = call_bank1_api(0xC7BFU, 0x07EFU, slot_idx, mem_rd16(0x1EE2U, 0x0008U), cur_val, 0U); /* wfm_router_publish */
    cur_val = (uint16_t)(0x0U);
    acc = param_meas_global_set(0U, 0x2U, frame_bp - 6, 0x1130U);
L_10d7:;
    acc = rom_vrtx_task_yield(0U);
    goto L_0f70;
L_10df:;
    acc = (uint16_t)(0x1U);
L_10e2:;
    return acc;
}

/* ============================================================================
 * B225:0000 (phys 0xB2250..0xB2490, size=577B)
 * Initialize trigger controller state and defaults
 * ============================================================================ */
void trig_ctrl_init(void)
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
    uint16_t acc = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB225U, ext_seg = 0xB225U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)cur_val; (void)limit_val; (void)tmp_val; (void)fp_tmp; (void)data_reg;
    mem_wr16(0x3C00U, 0x015AU, (uint16_t)(0x0U));
    fp_acc = 0.0;
    dst_reg = (uint16_t)(0x16DAU);
    data_seg = 0x3C00U;
    mem_fpu_wr64(0x3C00U, 0x1716U, (0.0));
    limit_val = (uint16_t)(0x69U);
    acc = (uint16_t)(mem_rd16(0x264BU, 0x0010U));
    tmp_val = (uint16_t)(acc);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x1a, 0x1130U, 0x4U, 0x1U);
    acc = rom_ipc_recv(5U, mem_rd16(0x264BU, 0x0010U), frame_bp - 0x20, 0x1130U, 0x6U, 0x1U);
    acc = rom_fpu_load_u32(2U, attr_val, step_cnt);
    fp_acc = (fp_acc / mem_fpu_rd64_bits(mem_rd64(0xB225U, (uint16_t)(0x24e))));
    fp_val = (fp_acc);
    acc = param_horiz_cfg_set(0U, 0x6U, frame_bp - 0xe, 0x1130U);
    acc = param_horiz_cfg_set(0x1U, 0x6U, frame_bp - 0xe, 0x1130U);
    mem_wr16(0x2659U, 0x0048U, (uint16_t)(0x0U));
    fp_acc = fp_val;
    dst_reg = (uint16_t)(0x16DAU);
    data_seg = 0x3C00U;
    mem_fpu_wr64(0x3C00U, 0x16F4U, (fp_val));
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x2659U;
    mem_fpu_wr64(0x2659U, 0x0000U, (fp_val));
    slot_idx = (uint16_t)(0x0U);
L_00c5:;
    if ((int16_t)(slot_idx) >= (int16_t)(0x8U)) { goto L_00e4; }
    acc = param_cursor_cfg_set(slot_idx, 0x1DU, frame_bp - 0xe, 0x1130U);
    slot_idx = (uint16_t)((slot_idx) + 1U);
    goto L_00c5;
L_00e4:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB225U, (uint16_t)(0x25e)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xB225U, (uint16_t)(0x25e))) * mem_fpu_rd64_bits(mem_rd64(0xB225U, (uint16_t)(0x266))));
    fp_acc = (fp_acc + fp_val);
    fp_scale = (fp_acc);
    status = (uint16_t)(0x0U);
L_00fd:;
    if ((int16_t)(status) >= (int16_t)(0x8U)) { goto L_0138; }
    src_reg = (uint16_t)(status);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    src_reg = (uint16_t)(((uint16_t)(src_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    src_reg = (uint16_t)((src_reg) + (mem_rd16(0xB225U, (uint16_t)(0x26e))));
    ext_seg = (uint16_t)(mem_rd16(0xB225U, (uint16_t)(0x270)));
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB225U, (uint16_t)(0x276))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB225U, (uint16_t)(0x272))));
    data_seg = (uint16_t)(mem_rd16(0xB225U, (uint16_t)(0x274)));
    fp_acc = fp_scale;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg), (fp_scale));
    mem_fpu_wr64(ext_seg, (uint16_t)(src_reg), (fp_scale));
    status = (uint16_t)((status) + 1U);
    goto L_00fd;
L_0138:;
    fp_acc = fp_val;
    dst_reg = (uint16_t)(0x01D4U);
    data_seg = 0x265EU;
    mem_fpu_wr64(0x265EU, 0x01F0U, (fp_val));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB225U, (uint16_t)(0x27c)));
    mem_fpu_wr64(0x265EU, 0x01E8U, (mem_fpu_rd64_bits(mem_rd64(0xB225U, (uint16_t)(0x27c)))));
    fp_acc = fp_val;
    mem_fpu_wr64(0x265EU, 0x021CU, (fp_val));
    fp_acc = fp_val;
    fp_acc = (fp_val + mem_fpu_rd64_bits(mem_rd64(0xB225U, (uint16_t)(0x284))));
    fp_acc = (fp_acc - mem_fpu_rd64_bits(mem_rd64(0xB225U, (uint16_t)(0x28c))));
    mem_fpu_wr64(0x265EU, 0x0214U, (fp_acc));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB225U, (uint16_t)(0x284)));
    dst_reg = (uint16_t)(0x16DAU);
    data_seg = 0x3C00U;
    mem_fpu_wr64(0x3C00U, 0x16E4U, (mem_fpu_rd64_bits(mem_rd64(0xB225U, (uint16_t)(0x284)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB225U, (uint16_t)(0x28c)));
    mem_fpu_wr64(0x3C00U, 0x1706U, (mem_fpu_rd64_bits(mem_rd64(0xB225U, (uint16_t)(0x28c)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB225U, (uint16_t)(0x294)));
    mem_fpu_wr64(0x3C00U, 0x16ECU, (mem_fpu_rd64_bits(mem_rd64(0xB225U, (uint16_t)(0x294)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB225U, (uint16_t)(0x29c)));
    mem_fpu_wr64(0x3C00U, 0x170EU, (mem_fpu_rd64_bits(mem_rd64(0xB225U, (uint16_t)(0x29c)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB225U, (uint16_t)(0x266)));
    mem_fpu_wr64(0x3C00U, 0x16DCU, (mem_fpu_rd64_bits(mem_rd64(0xB225U, (uint16_t)(0x266)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB225U, (uint16_t)(0x2a4)));
    mem_fpu_wr64(0x3C00U, 0x16FEU, (mem_fpu_rd64_bits(mem_rd64(0xB225U, (uint16_t)(0x2a4)))));
    mem_wr16(0x3C00U, 0x16DAU, (uint16_t)(0x200U));
    mem_wr16(0x3C00U, 0x16FCU, (uint16_t)(0x200U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB225U, (uint16_t)(0x2ac)));
    dst_reg = (uint16_t)(0x01D4U);
    data_seg = 0x265EU;
    mem_fpu_wr64(0x265EU, 0x01DCU, (mem_fpu_rd64_bits(mem_rd64(0xB225U, (uint16_t)(0x2ac)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB225U, (uint16_t)(0x294)));
    mem_fpu_wr64(0x265EU, 0x01D4U, (mem_fpu_rd64_bits(mem_rd64(0xB225U, (uint16_t)(0x294)))));
    mem_wr16(0x265EU, 0x01E6U, (uint16_t)(0x1400U));
    mem_wr16(0x265EU, 0x01E4U, (uint16_t)(0x200U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB225U, (uint16_t)(0x266)));
    mem_fpu_wr64(0x265EU, 0x0208U, (mem_fpu_rd64_bits(mem_rd64(0xB225U, (uint16_t)(0x266)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB225U, (uint16_t)(0x294)));
    mem_fpu_wr64(0x265EU, 0x0200U, (mem_fpu_rd64_bits(mem_rd64(0xB225U, (uint16_t)(0x294)))));
    mem_wr16(0x265EU, 0x0212U, (uint16_t)(0x1400U));
    mem_wr16(0x265EU, 0x0210U, (uint16_t)(0x200U));
    cur_val = (uint16_t)(0x200U);
    acc = param_probe_cfg_set(acc, 0U, frame_bp - 6, 0x1130U);
    acc = param_probe_cfg_set(0x1U, 0U, frame_bp - 6, 0x1130U);
    mem_wr16(0x3C00U, 0x1F54U, (uint16_t)(0xFFFFU));
    mem_wr16(0x3C00U, 0x1F5EU, (uint16_t)(0xFFFFU));
    fp_acc = 0.0;
    mem_fpu_wr64(0x3C00U, 0x1F56U, (0.0));
    fp_acc = 0.0;
    mem_fpu_wr64(0x3C00U, 0x1F60U, (0.0));
    return;
}

/* ============================================================================
 * B251:0000 (phys 0xB2510..0xB263B, size=300B)
 * Executive command opcode 2 handler: Trigger level & slope handler (copy_buf)
 * ============================================================================ */
uint16_t exec_cmd_002_trig_lvl_copy_buf(uint16_t msg_off, uint16_t msg_seg)
{
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, stack_sp = 0U, data_seg = 0xB251U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    acc = rom_fpu_check_exception(0U);
    acc = cal_scale_fpu_calc_3(0U, 0U, 0U, 0U);
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    acc = param_horiz_cfg_get(0U, 0x5U, frame_bp - 0x10, 0x1130U);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB251U, (uint16_t)(0x71c)));
    acc = rom_fpu_check_exception(0U);
    fp_acc = fp_scale;
    acc = rom_fpu_check_exception(0U);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = trig_ext_fpu_compare_2(0U, 0U, 0U, 0U, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_009a; }
    acc = param_horiz_cfg_get(0U, 0x4U, frame_bp - 0x10, 0x1130U);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB251U, (uint16_t)(0x71c)));
    acc = rom_fpu_check_exception(0U);
    fp_acc = fp_scale;
    acc = rom_fpu_check_exception(0U);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = trig_ext_fpu_compare(0U, 0U, 0U, 0U, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_00c2; }
L_009a:;
    fp_acc = fp_scale;
    fp_val = (fp_scale);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    if ((acc) == (0xFF9DU)) { goto L_00c2; }
    acc = rom_report_instrument_error(5U, 0x138DU, acc, 0U, acc, 0xFFFFU);
L_00c2:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB251U, (uint16_t)(0x724)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xB251U, (uint16_t)(0x724))) * fp_val);
    fp_val = (fp_acc);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F7CB_0009(2U, frame_bp - 0x1a, 0x1130U);
    acc = (uint16_t)(0x8U);
    acc = (uint16_t)(stack_sp);
    acc = (uint16_t)((acc) + (0x8U));
    acc = rom_memcpy_ds(5U, acc, 0x1130U, frame_bp - 0x1a, 0x1130U, acc);
    acc = rom_sub_F7CB_0000(0U);
    fp_acc = (fp_val * mem_fpu_rd64_bits(mem_rd64(0xB251U, (uint16_t)(0x71c))));
    fp_val = (fp_acc);
    acc = param_probe_cfg_set(0U, 0x4U, frame_bp - 8, 0x1130U);
    return acc;
}

/* ============================================================================
 * B251:012C (phys 0xB263C..0xB281F, size=484B)
 * Executive command opcode 13,285 handler: Trigger level & slope handler (copy_buf)
 * ============================================================================ */
uint16_t exec_cmd_013_trig_lvl_copy_buf(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, stack_sp = 0U, data_seg = 0xB251U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = (uint16_t)((acc) + (0xFFFFU));
    status = (uint16_t)(acc);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    acc = rom_fpu_check_exception(0U);
    acc = cal_scale_fpu_calc_3(0U, 0U, 0U, 0U);
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    acc = wfm_scale_fpu_process(status);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_01a4; }
    acc = call_bank1_api(0xD035U, 0x0000U, 0U, 0U, 0U, 0U); /* tbc_stop_and_sync */
    tmp_val = (uint16_t)(acc);
L_016c:;
    acc = ui_panel_process_2();
    acc = trace_desc_coord_3(0x1U);
    if ((tmp_val) != (0x1U)) { goto L_0188; }
    tmp_val = (uint16_t)(0x2U);
L_0188:;
    acc = param_timebase_set(0U, 0xDU, frame_bp - 0x1a, 0x1130U);
    acc = ui_refresh_all_secondary();
    goto L_030a;
L_01a4:;
    acc = param_scale_engine_get(status, 0x2U, frame_bp - 0x14, 0x1130U);
    acc = param_scale_engine_get(status, 0x7U, frame_bp - 0x16, 0x1130U);
    if ((slot_idx) != (0x0U)) { goto L_0203; }
    if ((cur_val) != (0x0U)) { goto L_0203; }
    acc = call_bank1_api(0xD035U, 0x0000U, 0U, 0U, 0U, 0U); /* tbc_stop_and_sync */
    tmp_val = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    if ((acc) == (0xFF9DU)) { goto L_016c; }
    acc = rom_report_instrument_error(5U, 0x11CU, acc, 0U, acc, 0xFFFFU);
    goto L_016c;
L_0203:;
    acc = param_horiz_cfg_get(0x1U, 0x5U, frame_bp - 0x12, 0x1130U);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB251U, (uint16_t)(0x71c)));
    acc = rom_fpu_check_exception(0U);
    fp_acc = fp_scale;
    acc = rom_fpu_check_exception(0U);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = trig_ext_fpu_compare_2(0U, 0U, 0U, 0U, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_027f; }
    acc = param_horiz_cfg_get(0x1U, 0x4U, frame_bp - 0x12, 0x1130U);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB251U, (uint16_t)(0x71c)));
    acc = rom_fpu_check_exception(0U);
    fp_acc = fp_scale;
    acc = rom_fpu_check_exception(0U);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = trig_ext_fpu_compare(0U, 0U, 0U, 0U, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_02a7; }
L_027f:;
    fp_acc = fp_scale;
    fp_val = (fp_scale);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    if ((acc) == (0xFF9DU)) { goto L_02a7; }
    acc = rom_report_instrument_error(5U, 0x13BBU, acc, 0U, acc, 0xFFFFU);
L_02a7:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB251U, (uint16_t)(0x724)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xB251U, (uint16_t)(0x724))) * fp_val);
    fp_val = (fp_acc);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F7CB_0009(2U, frame_bp - 0x22, 0x1130U);
    acc = (uint16_t)(0x8U);
    acc = (uint16_t)(stack_sp);
    acc = (uint16_t)((acc) + (0x8U));
    acc = rom_memcpy_ds(5U, acc, 0x1130U, frame_bp - 0x22, 0x1130U, acc);
    acc = rom_sub_F7CB_0000(0U);
    fp_acc = (fp_val * mem_fpu_rd64_bits(mem_rd64(0xB251U, (uint16_t)(0x71c))));
    fp_val = (fp_acc);
    acc = param_scale_engine_set(status, 0U, frame_bp - 0xa, 0x1130U);
L_030a:;
    return acc;
}

/* ============================================================================
 * B251:0310 (phys 0xB2820..0xB2915, size=246B)
 * Trigger level & slope handler: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t trig_lvl_dispatch(uint16_t trig_id, uint16_t src_type)
{
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t acc = 0U, base_reg = 0U, frame_bp = 0U, stack_sp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp;
    acc = param_probe_cfg_get(0U, 0x1U, frame_bp - 0x10, 0x1130U);
    acc = param_probe_cfg_get(acc, 0x1U, frame_bp - 0x18, 0x1130U);
    acc = (uint16_t)(src_type);
    if ((uint16_t)(acc) > (uint16_t)(0x2U)) { goto L_0391; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0355;
    case 1U: goto L_0361;
    case 2U: goto L_0379;
    default: break;
    }
L_0355:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB251U, (uint16_t)(0x72c)));
L_035b:;
    fp_acc = (fp_acc * fp_scale);
    goto L_038d;
L_0361:;
    if ((trig_id) != (0x0U)) { goto L_036d; }
    fp_acc = 0.0;
    goto L_0400;
L_036d:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB251U, (uint16_t)(0x72c)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xB251U, (uint16_t)(0x72c))) * fp_offset);
    goto L_038d;
L_0379:;
    if ((trig_id) != (0x0U)) { goto L_0387; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB251U, (uint16_t)(0x734)));
    goto L_035b;
L_0387:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB251U, (uint16_t)(0x71c)));
L_038d:;
    fp_val = (fp_acc);
L_0391:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB251U, (uint16_t)(0x724)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xB251U, (uint16_t)(0x724))) * fp_val);
    fp_val = (fp_acc);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F7CB_0009(2U, frame_bp - 0x20, 0x1130U);
    acc = (uint16_t)(0x8U);
    acc = (uint16_t)(stack_sp);
    acc = (uint16_t)((acc) + (0x8U));
    acc = rom_memcpy_ds(5U, acc, 0x1130U, frame_bp - 0x20, 0x1130U, acc);
    acc = rom_sub_F7CB_0000(0U);
    fp_acc = (fp_val * mem_fpu_rd64_bits(mem_rd64(0xB251U, (uint16_t)(0x71c))));
    fp_val = (fp_acc);
    fp_acc = fp_val;
    cmp_lhs = ((fp_val) < (mem_fpu_rd64_bits(mem_rd64(0xB251U, (uint16_t)(0x71c))))) ? 0U : (((fp_val) > (mem_fpu_rd64_bits(mem_rd64(0xB251U, (uint16_t)(0x71c))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_03fc; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB251U, (uint16_t)(0x71c)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(0xB251U, (uint16_t)(0x71c))));
L_03fc:;
    fp_acc = fp_val;
L_0400:;
    return acc;
}

/* ============================================================================
 * B251:0406 (phys 0xB2916..0xB2A3D, size=296B)
 * Executive command opcode 3 handler: Trigger level & slope handler (fpu_scale)
 * ============================================================================ */
uint16_t exec_cmd_003_trig_lvl_fpu_scale(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    double fp_min = 0.0;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB251U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)fp_min; (void)limit_val; (void)step_cnt; (void)fp_tmp;
    acc = param_inst_master_get(0U, 0xBU, frame_bp - 4, 0x1130U);
    if ((slot_idx) != (0xFFFFU)) { goto L_042f; }
    cur_val = (uint16_t)(0x0U);
    goto L_0443;
L_042f:;
    acc = param_cursor_cfg_get(slot_idx, 0x11U, frame_bp - 6, 0x1130U);
L_0443:;
    if ((cur_val) != (0x0U)) { goto L_0467; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    acc = (uint16_t)(0U - (acc));
    status = (uint16_t)(acc);
    acc = param_probe_cfg_get(0U, 0x4U, frame_bp - 0x18, 0x1130U);
    goto L_049b;
L_0467:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    status = (uint16_t)(acc);
    acc = param_cursor_cfg_get(slot_idx, 0x10U, frame_bp - 8, 0x1130U);
    acc = (uint16_t)(tmp_val);
    acc = (uint16_t)((acc) + 1U);
    limit_val = (uint16_t)(acc);
    acc = param_scale_engine_get(tmp_val, 0U, frame_bp - 0x18, 0x1130U);
L_049b:;
    acc = scale_b_eval(0x1U, frame_bp - 0x48, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x48)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x48) + 2U));
    acc = param_scale_c_get(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0x1U, frame_bp - 0x44, 0x1130U);
    acc = trig_lvl_dispatch(cur_val, flags);
    fp_offset = (fp_acc);
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) * fp_offset);
    fp_acc = (fp_acc + fp_scale);
    fp_val = (fp_acc);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = cal_scale_fpu_calc_4(0U, 0U, 0U, 0U);
    fp_val = (fp_val);
    step_cnt = (uint16_t)(0xFF9DU);
    fp_acc = fp_val;
    fp_min = (fp_val);
    if ((cur_val) != (0x0U)) { goto L_051b; }
    acc = exec_cmd_002_trig_lvl_copy_buf(frame_bp - 0x42, 0x1130U);
    goto L_0525;
L_051b:;
    acc = exec_cmd_013_trig_lvl_copy_buf(frame_bp - 0x42, 0x1130U);
L_0525:;
    return acc;
}

/* ============================================================================
 * B251:052E (phys 0xB2A3E..0xB2A66, size=41B)
 * Executive command opcode 200 handler: Trigger level & slope handler (process)
 * ============================================================================ */
uint16_t exec_cmd_200_trig_lvl_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB251U;
    (void)msg_off; (void)msg_seg; (void)status;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    status = (uint16_t)(acc);
    acc = param_inst_master_set(0U, 0xCU, frame_bp - 2, 0x1130U);
    return acc;
}

/* ============================================================================
 * B251:0557 (phys 0xB2A67..0xB2B3B, size=213B)
 * Trigger level & slope handler: fpu_compare (80287 FPU)
 * ============================================================================ */
uint16_t trig_lvl_fpu_compare(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx)
{
    uint16_t cur_val = 0U;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB251U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp;
    acc = param_inst_master_get(0U, 0xBU, frame_bp - 0xc, 0x1130U);
    if ((slot_idx) != (0xFFFFU)) { goto L_0580; }
    status = (uint16_t)(0x0U);
    goto L_0594;
L_0580:;
    acc = param_cursor_cfg_get(slot_idx, 0x11U, frame_bp - 0xa, 0x1130U);
L_0594:;
    acc = trig_lvl_dispatch(status, chan_idx);
    fp_val = (fp_acc);
    fp_acc = 0.0;
    cmp_lhs = ((0.0) < (fp_val)) ? 0U : (((0.0) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((cmp_lhs) != (cmp_rhs)) { goto L_05be; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    acc = (uint16_t)((acc) - (acc));
    goto L_0626;
L_05be:;
    acc = param_inst_master_get(0U, 0x28U, frame_bp - 0xe, 0x1130U);
    if ((cur_val) == (0x7U)) { goto L_05f0; }
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(1U, cur_val);
    acc = cal_scale_dispatch_2(0U, 0U, 0U, 0U, 0U);
    fp_val = (fp_val);
L_05f0:;
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = rom_sprintf_endptr(4U, trig_id, src_type, 0x74CU, 0xB251U);
    trig_id = (uint16_t)(acc);
    src_type = (uint16_t)(data_reg);
    acc = param_acq_ctrl_get(cur_val, 0x3U, acc, data_reg);
    acc = (uint16_t)(0x1U);
L_0626:;
    return acc;
}

/* ============================================================================
 * B251:062C (phys 0xB2B3C..0xB2BC8, size=141B)
 * Trigger level & slope handler: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t trig_lvl_dispatch_2(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope)
{
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)chan_idx; (void)level_val; (void)slope; (void)fp_tmp;
    acc = param_inst_master_get(0U, 0xCU, frame_bp - 0x12, 0x1130U);
    acc = (uint16_t)(status);
    if ((uint16_t)(acc) > (uint16_t)(0x2U)) { goto L_06af; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_065f;
    case 1U: goto L_0665;
    case 2U: goto L_0681;
    default: break;
    }
L_065f:;
    fp_acc = (double)(int16_t)(src_type);
    goto L_06ab;
L_0665:;
    acc = param_probe_cfg_get(trig_id, 0x1U, frame_bp - 0x10, 0x1130U);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB251U, (uint16_t)(0x73c)));
    goto L_069b;
L_0681:;
    acc = param_probe_cfg_get(trig_id, 0x1U, frame_bp - 0x10, 0x1130U);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB251U, (uint16_t)(0x744)));
L_069b:;
    fp_acc = (fp_acc * fp_scale);
    fp_offset = (fp_acc);
    fp_acc = (double)(int16_t)(src_type);
    fp_acc = ((double)(int16_t)(src_type) - fp_offset);
L_06ab:;
    fp_val = (fp_acc);
L_06af:;
    fp_acc = fp_val;
    return acc;
}

/* ============================================================================
 * B251:06B9 (phys 0xB2BC9..0xB2C2A, size=98B)
 * Trigger level & slope handler: fpu_compare (80287 FPU)
 * ============================================================================ */
uint16_t trig_lvl_fpu_compare_2(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val)
{
    double fp_val = 0.0;
    uint16_t acc = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)src_type; (void)chan_idx; (void)level_val; (void)fp_acc; (void)fp_tmp;
    acc = param_horiz_cfg_get(0x1U, 0x5U, frame_bp - 8, 0x1130U);
    fp_acc = (double)(int16_t)(trig_id);
    cmp_lhs = (((double)(int16_t)(trig_id)) < (fp_val)) ? 0U : ((((double)(int16_t)(trig_id)) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_06ed; }
    goto L_0711;
L_06e7:;
    fp_acc = (double)(int16_t)(trig_id);
    goto L_0715;
L_06ed:;
    acc = param_horiz_cfg_get(0x1U, 0x4U, frame_bp - 8, 0x1130U);
    fp_acc = (double)(int16_t)(trig_id);
    cmp_lhs = (((double)(int16_t)(trig_id)) < (fp_val)) ? 0U : ((((double)(int16_t)(trig_id)) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_06e7; }
L_0711:;
    fp_acc = fp_val;
L_0715:;
    return acc;
}

/* ============================================================================
 * B2C6:0000 (phys 0xB2C60..0xB2DBD, size=350B)
 * Executive command opcode 1 handler: Trigger 1-2-5 step handler (copy_buf)
 * ============================================================================ */
uint16_t exec_cmd_001_trig_step_copy_buf(uint16_t msg_off, uint16_t msg_seg)
{
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, stack_sp = 0U, data_seg = 0xB2C6U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = cal_scale_fpu_calc_3(0U, 0U, 0U, 0U);
    fp_val = (fp_val);
    if ((mem_rd16(0x264BU, 0x002EU)) == (0x0U)) { goto L_003b; }
    fp_acc = 0.0;
    fp_scale = (0.0);
    goto L_004c;
L_003b:;
    acc = param_horiz_cfg_get(acc, 0U, frame_bp - 0x10, 0x1130U);
L_004c:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB2C6U, (uint16_t)(0x72a)));
    acc = rom_fpu_check_exception(0U);
    fp_acc = fp_scale;
    acc = rom_fpu_check_exception(0U);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = trig_ext_fpu_compare(0U, 0U, 0U, 0U, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_007b; }
    fp_acc = fp_scale;
    goto L_00bc;
L_007b:;
    acc = param_horiz_cfg_get(0U, 0x1U, frame_bp - 0x18, 0x1130U);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB2C6U, (uint16_t)(0x72a)));
    acc = rom_fpu_check_exception(0U);
    fp_acc = fp_offset;
    acc = rom_fpu_check_exception(0U);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = trig_ext_fpu_compare_2(0U, 0U, 0U, 0U, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_00e0; }
    fp_acc = fp_offset;
L_00bc:;
    fp_val = (fp_acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    if ((acc) == (0xFF9DU)) { goto L_00e0; }
    acc = rom_report_instrument_error(5U, 0x1392U, acc, 0U, acc, 0xFFFFU);
L_00e0:;
    fp_acc = 0.0;
    cmp_lhs = ((0.0) < (fp_scale)) ? 0U : (((0.0) > (fp_scale)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((cmp_lhs) != (cmp_rhs)) { goto L_00f8; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB2C6U, (uint16_t)(0x732)));
    fp_scale = (mem_fpu_rd64_bits(mem_rd64(0xB2C6U, (uint16_t)(0x732))));
L_00f8:;
    fp_acc = fp_scale;
    fp_acc = (fp_val / fp_scale);
    fp_val = (fp_acc);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F7CB_0009(2U, frame_bp - 0x20, 0x1130U);
    acc = (uint16_t)(0x8U);
    acc = (uint16_t)(stack_sp);
    acc = (uint16_t)((acc) + (0x8U));
    acc = rom_memcpy_ds(5U, acc, 0x1130U, frame_bp - 0x20, 0x1130U, acc);
    acc = rom_sub_F7CB_0000(0U);
    fp_acc = (fp_val * fp_scale);
    fp_val = (fp_acc);
    acc = param_probe_cfg_set(0U, 0x1U, frame_bp - 8, 0x1130U);
    return acc;
}

/* ============================================================================
 * B2C6:015E (phys 0xB2DBE..0xB2F1A, size=349B)
 * Executive command opcode 12 handler: Trigger 1-2-5 step handler (copy_buf)
 * ============================================================================ */
uint16_t exec_cmd_012_trig_step_copy_buf(uint16_t msg_off, uint16_t msg_seg)
{
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, stack_sp = 0U, data_seg = 0xB2C6U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = cal_scale_fpu_calc_3(0U, 0U, 0U, 0U);
    fp_val = (fp_val);
    if ((mem_rd16(0x264BU, 0x002EU)) == (0x0U)) { goto L_0199; }
    fp_acc = 0.0;
    fp_scale = (0.0);
    goto L_01ad;
L_0199:;
    acc = param_horiz_cfg_get(0x1U, 0U, frame_bp - 0x10, 0x1130U);
L_01ad:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB2C6U, (uint16_t)(0x72a)));
    acc = rom_fpu_check_exception(0U);
    fp_acc = fp_scale;
    acc = rom_fpu_check_exception(0U);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = trig_ext_fpu_compare(0U, 0U, 0U, 0U, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_01dc; }
    fp_acc = fp_scale;
    goto L_021b;
L_01dc:;
    acc = param_horiz_cfg_get(acc, 0x1U, frame_bp - 0x18, 0x1130U);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB2C6U, (uint16_t)(0x72a)));
    acc = rom_fpu_check_exception(0U);
    fp_acc = fp_offset;
    acc = rom_fpu_check_exception(0U);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = trig_ext_fpu_compare_2(0U, 0U, 0U, 0U, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_023f; }
    fp_acc = fp_offset;
L_021b:;
    fp_val = (fp_acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    if ((acc) == (0xFF9DU)) { goto L_023f; }
    acc = rom_report_instrument_error(5U, 0x13C0U, acc, 0U, acc, 0xFFFFU);
L_023f:;
    fp_acc = 0.0;
    cmp_lhs = ((0.0) < (fp_scale)) ? 0U : (((0.0) > (fp_scale)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0257; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB2C6U, (uint16_t)(0x732)));
    fp_scale = (mem_fpu_rd64_bits(mem_rd64(0xB2C6U, (uint16_t)(0x732))));
L_0257:;
    fp_acc = fp_scale;
    fp_acc = (fp_val / fp_scale);
    fp_val = (fp_acc);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F7CB_0009(2U, frame_bp - 0x20, 0x1130U);
    acc = (uint16_t)(0x8U);
    acc = (uint16_t)(stack_sp);
    acc = (uint16_t)((acc) + (0x8U));
    acc = rom_memcpy_ds(5U, acc, 0x1130U, frame_bp - 0x20, 0x1130U, acc);
    acc = rom_sub_F7CB_0000(0U);
    fp_acc = (fp_val * fp_scale);
    fp_val = (fp_acc);
    acc = param_probe_cfg_set(acc, 0x1U, frame_bp - 8, 0x1130U);
    return acc;
}

/* ============================================================================
 * B2C6:02BB (phys 0xB2F1B..0xB30AB, size=401B)
 * Trigger 1-2-5 step handler: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t trig_step_dispatch(uint16_t trig_id, uint16_t src_type)
{
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, stack_sp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp;
    acc = param_probe_cfg_get(trig_id, 0x1U, frame_bp - 0x18, 0x1130U);
    acc = param_horiz_cfg_get(trig_id, 0U, frame_bp - 0x10, 0x1130U);
    acc = (uint16_t)(src_type);
    if ((uint16_t)(acc) <= (uint16_t)(0x2U)) { goto L_02f5; }
    goto L_0442;
L_02f5:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0304;
    case 1U: goto L_030a;
    case 2U: goto L_03cb;
    default: break;
    }
L_0304:;
    fp_acc = 0.0;
    goto L_043e;
L_030a:;
    status = (uint16_t)(0x0U);
    if ((trig_id) == (0x0U)) { goto L_0318; }
    goto L_03c3;
L_0318:;
    if ((int16_t)(status) >= (int16_t)(0x1DU)) { goto L_0355; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB2C6U, (uint16_t)(0x72a)));
    acc = rom_fpu_check_exception(0U);
    dst_reg = (uint16_t)(status);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB2C6U, (uint16_t)(dst_reg + 0x752)));
    acc = rom_fpu_check_exception(0U);
    fp_acc = fp_offset;
    acc = rom_fpu_check_exception(0U);
    acc = trig_ext_fpu_compare_2(0U, 0U, 0U, 0U, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0355; }
    status = (uint16_t)((status) + 1U);
    goto L_0318;
L_0355:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB2C6U, (uint16_t)(0x72a)));
    acc = rom_fpu_check_exception(0U);
    dst_reg = (uint16_t)(status);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB2C6U, (uint16_t)(dst_reg + 0x752)));
    acc = rom_fpu_check_exception(0U);
    fp_acc = fp_offset;
    acc = rom_fpu_check_exception(0U);
    acc = trig_ext_fpu_compare(0U, 0U, 0U, 0U, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_038a; }
    status = (uint16_t)((status) - 1U);
L_038a:;
    if ((int16_t)(status) <= (int16_t)(0x1CU)) { goto L_0395; }
    status = (uint16_t)(0x1CU);
L_0395:;
    if ((int16_t)(status) >= (int16_t)(0x0U)) { goto L_03a0; }
    status = (uint16_t)(0x0U);
L_03a0:;
    src_reg = (uint16_t)(status);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    src_reg = (uint16_t)(((uint16_t)(src_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)(status);
    dst_reg = (uint16_t)((dst_reg) + 1U);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB2C6U, (uint16_t)(dst_reg + 0x752)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xB2C6U, (uint16_t)(dst_reg + 0x752))) - mem_fpu_rd64_bits(mem_rd64(0xB2C6U, (uint16_t)(src_reg + 0x752))));
    fp_acc = (fp_acc * mem_fpu_rd64_bits(mem_rd64(0xB2C6U, (uint16_t)(0x73a))));
    goto L_03db;
L_03c3:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB2C6U, (uint16_t)(0x742)));
    goto L_03d7;
L_03cb:;
    if ((trig_id) == (0x0U)) { goto L_043a; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB2C6U, (uint16_t)(0x73a)));
L_03d7:;
    fp_acc = (fp_acc * fp_offset);
L_03db:;
    fp_val = (fp_acc);
    fp_acc = fp_scale;
    fp_acc = (fp_val / fp_scale);
    fp_val = (fp_acc);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F7CB_0009(2U, frame_bp - 0x22, 0x1130U);
    acc = (uint16_t)(0x8U);
    acc = (uint16_t)(stack_sp);
    acc = (uint16_t)((acc) + (0x8U));
    acc = rom_memcpy_ds(5U, acc, 0x1130U, frame_bp - 0x22, 0x1130U, acc);
    acc = rom_sub_F7CB_0000(0U);
    fp_acc = (fp_val * fp_scale);
    fp_val = (fp_acc);
    fp_acc = fp_val;
    cmp_lhs = ((fp_val) < (fp_scale)) ? 0U : (((fp_val) > (fp_scale)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_0442; }
L_043a:;
    fp_acc = fp_scale;
L_043e:;
    fp_val = (fp_acc);
L_0442:;
    fp_acc = fp_val;
    return acc;
}

/* ============================================================================
 * B2C6:044C (phys 0xB30AC..0xB32A7, size=508B)
 * Executive command opcode 0 handler: Trigger 1-2-5 step handler (dispatch)
 * ============================================================================ */
uint16_t exec_cmd_000_trig_step_dispatch(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    double fp_max = 0.0;
    double fp_min = 0.0;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB2C6U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)fp_min; (void)step_cnt; (void)fp_tmp;
    acc = param_inst_master_get(0U, 0xBU, frame_bp - 0x1c, 0x1130U);
    if ((slot_idx) != (0xFFFFU)) { goto L_0475; }
    limit_val = (uint16_t)(0x0U);
    goto L_0489;
L_0475:;
    acc = param_cursor_cfg_get(slot_idx, 0x11U, frame_bp - 0x22, 0x1130U);
L_0489:;
    acc = param_probe_cfg_get(limit_val, 0x1U, frame_bp - 0xa, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    acc = (uint16_t)(0U - (acc));
    status = (uint16_t)(acc);
    acc = scale_b_eval(0U, frame_bp - 0x4a, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x4a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x4a) + 2U));
    acc = param_scale_c_get(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0x1U, frame_bp - 0x46, 0x1130U);
    acc = (uint16_t)(flags);
    if ((uint16_t)(acc) <= (uint16_t)(0x2U)) { goto L_04d9; }
    goto L_0601;
L_04d9:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_04e8;
    case 1U: goto L_05df;
    case 2U: goto L_05df;
    default: break;
    }
L_04e8:;
    acc = param_horiz_cfg_get(limit_val, 0U, frame_bp - 0x52, 0x1130U);
    fp_acc = fp_max;
    cmp_lhs = ((fp_max) < (mem_fpu_rd64_bits(mem_rd64(0xB2C6U, (uint16_t)(0x74a))))) ? 0U : (((fp_max) > (mem_fpu_rd64_bits(mem_rd64(0xB2C6U, (uint16_t)(0x74a))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_0513; }
    cur_val = (uint16_t)(0x2U);
    goto L_0530;
L_0513:;
    fp_acc = fp_max;
    cmp_lhs = ((fp_max) < (mem_fpu_rd64_bits(mem_rd64(0xB2C6U, (uint16_t)(0x732))))) ? 0U : (((fp_max) > (mem_fpu_rd64_bits(mem_rd64(0xB2C6U, (uint16_t)(0x732))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_052b; }
    cur_val = (uint16_t)(0x3U);
    goto L_0530;
L_052b:;
    cur_val = (uint16_t)(0x0U);
L_0530:;
    acc = (uint16_t)(cur_val);
    tmp_val = (uint16_t)(acc);
L_0536:;
    if ((int16_t)(tmp_val) >= (int16_t)(0x1DU)) { goto L_0573; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB2C6U, (uint16_t)(0x72a)));
    acc = rom_fpu_check_exception(0U);
    dst_reg = (uint16_t)(tmp_val);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB2C6U, (uint16_t)(dst_reg + 0x752)));
    acc = rom_fpu_check_exception(0U);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = trig_ext_fpu_compare_2(0U, 0U, 0U, 0U, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0573; }
    tmp_val = (uint16_t)((tmp_val) + 1U);
    goto L_0536;
L_0573:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB2C6U, (uint16_t)(0x72a)));
    acc = rom_fpu_check_exception(0U);
    dst_reg = (uint16_t)(tmp_val);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB2C6U, (uint16_t)(dst_reg + 0x752)));
    acc = rom_fpu_check_exception(0U);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = trig_ext_fpu_compare(0U, 0U, 0U, 0U, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_05ae; }
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) + (tmp_val));
    acc = (uint16_t)((acc) - 1U);
    goto L_05b4;
L_05ae:;
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) + (tmp_val));
L_05b4:;
    tmp_val = (uint16_t)(acc);
    if ((int16_t)(tmp_val) <= (int16_t)(0x1DU)) { goto L_05c2; }
    tmp_val = (uint16_t)(0x1DU);
L_05c2:;
    acc = (uint16_t)(tmp_val);
    if ((int16_t)(acc) >= (int16_t)(cur_val)) { goto L_05d0; }
    acc = (uint16_t)(cur_val);
    tmp_val = (uint16_t)(acc);
L_05d0:;
    dst_reg = (uint16_t)(tmp_val);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB2C6U, (uint16_t)(dst_reg + 0x752)));
    goto L_05fd;
L_05df:;
    acc = trig_step_dispatch(limit_val, flags);
    fp_offset = (fp_acc);
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) * fp_offset);
    fp_acc = (fp_acc + fp_val);
L_05fd:;
    fp_scale = (fp_acc);
L_0601:;
    fp_acc = fp_scale;
    acc = rom_fpu_check_exception(0U);
    acc = cal_scale_fpu_calc_4(0U, 0U, 0U, 0U);
    fp_scale = (fp_scale);
    fp_acc = fp_scale;
    fp_min = (fp_scale);
    step_cnt = (uint16_t)(0xFF9DU);
    if ((limit_val) != (0x0U)) { goto L_0635; }
    acc = exec_cmd_001_trig_step_copy_buf(frame_bp - 0x44, 0x1130U);
    goto L_063f;
L_0635:;
    acc = exec_cmd_012_trig_step_copy_buf(frame_bp - 0x44, 0x1130U);
L_063f:;
    return acc;
}

/* ============================================================================
 * B2C6:0648 (phys 0xB32A8..0xB3384, size=221B)
 * Trigger 1-2-5 step handler: fpu_compare (80287 FPU)
 * ============================================================================ */
uint16_t trig_step_fpu_compare(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx)
{
    uint16_t cur_val = 0U;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp;
    acc = param_inst_master_get(0U, 0xBU, frame_bp - 0xe, 0x1130U);
    if ((cur_val) != (0xFFFFU)) { goto L_0671; }
    status = (uint16_t)(0x0U);
    goto L_0685;
L_0671:;
    acc = param_cursor_cfg_get(cur_val, 0x11U, frame_bp - 0xa, 0x1130U);
L_0685:;
    acc = trig_step_dispatch(status, chan_idx);
    fp_val = (fp_acc);
    fp_acc = 0.0;
    cmp_lhs = ((0.0) < (fp_val)) ? 0U : (((0.0) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((cmp_lhs) != (cmp_rhs)) { goto L_06b7; }
    acc = rom_str_copy(4U, trig_id, src_type, 0x842U, 0xB2C6U);
    goto L_0719;
L_06b7:;
    acc = param_inst_master_get(0U, 0x28U, frame_bp - 0xc, 0x1130U);
    if ((slot_idx) == (0x7U)) { goto L_06e9; }
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(1U, slot_idx);
    acc = cal_scale_dispatch_2(0U, 0U, 0U, 0U, 0U);
    fp_val = (fp_val);
L_06e9:;
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = rom_sprintf_endptr(4U, trig_id, src_type, 0x84DU, 0xB2C6U);
    trig_id = (uint16_t)(acc);
    src_type = (uint16_t)(data_reg);
    acc = param_acq_ctrl_get(slot_idx, 0x3U, acc, data_reg);
L_0719:;
    acc = (uint16_t)(0x1U);
    return acc;
}

/* ============================================================================
 * B34C:0000 (phys 0xB34C0..0xB35AC, size=237B)
 * Trigger holdoff & coupling handler: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t trig_holdoff_fpu_scale(void)
{
    uint16_t cur_val = 0U;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, frame_bp = 0U, data_seg = 0xB34CU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_val; (void)tmp_val; (void)fp_tmp;
    acc = param_probe_cfg_get(acc, 0U, frame_bp - 2, 0x1130U);
    acc = param_probe_cfg_get(0x1U, 0U, frame_bp - 4, 0x1130U);
    acc = (uint16_t)(status);
    if ((int16_t)(acc) >= (int16_t)(slot_idx)) { goto L_0038; }
    acc = (uint16_t)(slot_idx);
L_0038:;
    tmp_val = (uint16_t)(acc);
    base_reg = (uint16_t)(0x4CU);
    cnt_reg = (uint16_t)(0x5U);
L_0041:;
    base_reg = (uint16_t)((base_reg) + 1U);
    base_reg = (uint16_t)((base_reg) + 1U);
    cmp_lhs = (uint16_t)(acc); cmp_rhs = (uint16_t)(mem_rd16(0xB34CU, (uint16_t)(base_reg)));
    if (--cnt_reg != 0U) { goto L_0041; }
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0062; }
    mem_wr8(0x1130U, (uint16_t)(frame_bp + src_reg), (uint8_t)((mem_rd8(0x1130U, (uint16_t)(frame_bp + src_reg))) + ((uint8_t)(acc & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(src_reg))) + ((uint8_t)(acc & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg))) + ((uint8_t)(cnt_reg & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg))) + ((uint8_t)(data_reg & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(src_reg))) + ((uint8_t)(data_reg & 0xFFU))));
    if ((uint16_t)(cmp_lhs) < (uint16_t)(cmp_rhs)) { goto L_0060; }
L_0060:;
    if ((uint16_t)(cmp_lhs) < (uint16_t)(cmp_rhs)) { goto L_0062; }
L_0062:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB34CU, (uint16_t)(0x3b6)));
    goto L_0078;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB34CU, (uint16_t)(0x3be)));
    goto L_0078;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB34CU, (uint16_t)(0x3c6)));
L_0078:;
    fp_val = (fp_acc);
    acc = (uint16_t)(status);
    { int16_t divisor = (int16_t)(mem_rd16(0xB34CU, (uint16_t)(0x3ce))); if (divisor != 0) { int32_t numer = ((int32_t)(int16_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB34CU, (uint16_t)(0x3d0))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    cur_val = (uint16_t)(acc);
    if ((cur_val) != (0x190U)) { goto L_0099; }
    cur_val = (uint16_t)(0x1F4U);
L_0099:;
    fp_acc = (double)(int16_t)(cur_val);
    fp_acc = ((double)(int16_t)(cur_val) * mem_fpu_rd64_bits(mem_rd64(0xB34CU, (uint16_t)(0x3d2))));
    fp_scale = (fp_acc);
    fp_acc = fp_scale;
    cmp_lhs = ((fp_scale) < (mem_fpu_rd64_bits(mem_rd64(0xB34CU, (uint16_t)(0x3da))))) ? 0U : (((fp_scale) > (mem_fpu_rd64_bits(mem_rd64(0xB34CU, (uint16_t)(0x3da))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_00c2; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB34CU, (uint16_t)(0x3da)));
    fp_scale = (mem_fpu_rd64_bits(mem_rd64(0xB34CU, (uint16_t)(0x3da))));
L_00c2:;
    acc = param_horiz_cfg_set(acc, 0U, frame_bp - 0x10, 0x1130U);
    acc = param_horiz_cfg_set(0U, 0x1U, frame_bp - 0x18, 0x1130U);
    return acc;
}

/* ============================================================================
 * B34C:00ED (phys 0xB35AD..0xB364C, size=160B)
 * Trigger holdoff & coupling handler: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t trig_holdoff_fpu_calc(void)
{
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB34CU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_val; (void)fp_tmp;
    acc = param_probe_cfg_get(0x1U, 0U, frame_bp - 0x12, 0x1130U);
    acc = (uint16_t)(slot_idx);
    base_reg = (uint16_t)(0x11DU);
    cnt_reg = (uint16_t)(0x5U);
L_0112:;
    base_reg = (uint16_t)((base_reg) + 1U);
    base_reg = (uint16_t)((base_reg) + 1U);
    cmp_lhs = (uint16_t)(acc); cmp_rhs = (uint16_t)(mem_rd16(0xB34CU, (uint16_t)(base_reg)));
    if (--cnt_reg != 0U) { goto L_0112; }
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0133; }
    mem_wr8(0x1130U, (uint16_t)(frame_bp + src_reg), (uint8_t)((mem_rd8(0x1130U, (uint16_t)(frame_bp + src_reg))) + ((uint8_t)(acc & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(src_reg))) + ((uint8_t)(acc & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg))) + ((uint8_t)(cnt_reg & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg))) + ((uint8_t)(data_reg & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(src_reg))) + ((uint8_t)(data_reg & 0xFFU))));
    acc = (uint16_t)((acc) ^ (mem_rd16(data_seg, (uint16_t)(base_reg + dst_reg))));
    acc = (uint16_t)((acc) ^ (mem_rd16(data_seg, (uint16_t)(base_reg + dst_reg))));
    cmp_lhs = (uint16_t)(acc); cmp_rhs = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + dst_reg)));
    base_reg = (uint16_t)((base_reg) + 1U);
    mem_wr16(0x1130U, (uint16_t)(frame_bp + dst_reg + 1), (uint16_t)((mem_rd16(0x1130U, (uint16_t)(frame_bp + dst_reg + 1))) + (acc)));
L_0133:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB34CU, (uint16_t)(0x3b6)));
    goto L_0149;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB34CU, (uint16_t)(0x3be)));
    goto L_0149;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB34CU, (uint16_t)(0x3c6)));
L_0149:;
    fp_val = (fp_acc);
    acc = param_horiz_cfg_set(0x1U, 0U, frame_bp - 8, 0x1130U);
    acc = param_probe_cfg_get(0U, 0x1U, frame_bp - 0x10, 0x1130U);
    acc = param_horiz_cfg_set(acc, 0x1U, frame_bp - 0x10, 0x1130U);
    return acc;
}

/* ============================================================================
 * B34C:018D (phys 0xB364D..0xB371D, size=209B)
 * Trigger holdoff & coupling handler: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t trig_holdoff_dispatch(void)
{
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_offset; (void)fp_tmp;
    acc = param_inst_master_get(0U, 0xCU, frame_bp - 2, 0x1130U);
    acc = param_probe_cfg_get(0U, 0x1U, frame_bp - 0xa, 0x1130U);
    acc = param_horiz_cfg_get(0U, 0x6U, frame_bp - 0x12, 0x1130U);
    acc = (uint16_t)(status);
    if ((uint16_t)(acc) > (uint16_t)(0x2U)) { goto L_0230; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_01e8;
    case 1U: goto L_01f0;
    case 2U: goto L_020a;
    default: break;
    }
L_01e8:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB34CU, (uint16_t)(0x3e2)));
    goto L_022c;
L_01f0:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB34CU, (uint16_t)(0x3ea)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xB34CU, (uint16_t)(0x3ea))) * fp_val);
    fp_acc = (fp_acc + fp_scale);
    fp_scale = (fp_acc);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB34CU, (uint16_t)(0x3ea)));
    goto L_0222;
L_020a:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB34CU, (uint16_t)(0x3f2)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xB34CU, (uint16_t)(0x3f2))) * fp_val);
    fp_acc = (fp_acc + fp_scale);
    fp_scale = (fp_acc);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB34CU, (uint16_t)(0x3f2)));
L_0222:;
    fp_acc = (fp_acc * fp_val);
    fp_acc = (fp_acc + mem_fpu_rd64_bits(mem_rd64(0xB34CU, (uint16_t)(0x3e2))));
L_022c:;
    fp_offset = (fp_acc);
L_0230:;
    acc = param_horiz_cfg_set(0U, 0x4U, frame_bp - 0x12, 0x1130U);
    acc = param_horiz_cfg_set(0U, 0x5U, frame_bp - 0x1a, 0x1130U);
    return acc;
}

/* ============================================================================
 * B34C:025E (phys 0xB371E..0xB3874, size=343B)
 * Trigger holdoff & coupling handler: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t trig_holdoff_dispatch_2(void)
{
    double fp_delta = 0.0;
    double fp_max = 0.0;
    double fp_min = 0.0;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_sum = 0.0;
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp;
    acc = param_inst_master_get(0U, 0xCU, frame_bp - 2, 0x1130U);
    acc = param_probe_cfg_get(0U, 0x4U, frame_bp - 0xa, 0x1130U);
    acc = param_probe_cfg_get(0U, 0x1U, frame_bp - 0x12, 0x1130U);
    acc = param_probe_cfg_get(acc, 0x1U, frame_bp - 0x1a, 0x1130U);
    acc = (uint16_t)(status);
    if ((uint16_t)(acc) <= (uint16_t)(0x2U)) { goto L_02bf; }
    goto L_036e;
L_02bf:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_02ce;
    case 1U: goto L_02f8;
    case 2U: goto L_033a;
    default: break;
    }
L_02ce:;
    fp_acc = fp_val;
    fp_min = (fp_val);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB34CU, (uint16_t)(0x3f2)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xB34CU, (uint16_t)(0x3f2))) * fp_offset);
    fp_delta = (fp_acc);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB34CU, (uint16_t)(0x3f2)));
L_02ea:;
    fp_acc = (fp_acc * fp_scale);
    fp_acc = (fp_acc + fp_val);
    fp_acc = (fp_acc - fp_delta);
    goto L_036a;
L_02f8:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB34CU, (uint16_t)(0x3ea)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xB34CU, (uint16_t)(0x3ea))) * fp_offset);
    fp_sum = (fp_acc);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB34CU, (uint16_t)(0x3ea)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xB34CU, (uint16_t)(0x3ea))) * fp_scale);
    fp_delta = (fp_acc);
    fp_acc = fp_val;
    fp_acc = (fp_val - fp_delta);
    fp_acc = (fp_acc + fp_sum);
    fp_min = (fp_acc);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB34CU, (uint16_t)(0x3ea)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xB34CU, (uint16_t)(0x3ea))) * fp_offset);
    fp_delta = (fp_acc);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB34CU, (uint16_t)(0x3ea)));
    goto L_02ea;
L_033a:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB34CU, (uint16_t)(0x3f2)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xB34CU, (uint16_t)(0x3f2))) * fp_offset);
    fp_sum = (fp_acc);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB34CU, (uint16_t)(0x3f2)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xB34CU, (uint16_t)(0x3f2))) * fp_scale);
    fp_delta = (fp_acc);
    fp_acc = fp_val;
    fp_acc = (fp_val - fp_delta);
    fp_acc = (fp_acc + fp_sum);
    fp_min = (fp_acc);
    fp_acc = fp_val;
L_036a:;
    fp_max = (fp_acc);
L_036e:;
    fp_acc = fp_max;
    cmp_lhs = ((fp_max) < (fp_min)) ? 0U : (((fp_max) > (fp_min)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_0385; }
    fp_acc = fp_min;
    fp_max = (fp_min);
L_0385:;
    acc = param_horiz_cfg_set(0x1U, 0x4U, frame_bp - 0x22, 0x1130U);
    acc = param_horiz_cfg_set(0x1U, 0x5U, frame_bp - 0x2a, 0x1130U);
    return acc;
}

/* ============================================================================
 * B38C:0000 (phys 0xB38C0..0xB3A16, size=343B)
 * External trigger handler: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t trig_ext_fpu_scale(uint16_t trig_id)
{
    uint16_t cur_val = 0U;
    double fp_max = 0.0;
    double fp_min = 0.0;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB38CU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)slot_idx; (void)tmp_val; (void)fp_tmp; (void)data_reg;
    acc = param_probe_cfg_get(0U, 0x4U, frame_bp - 0x18, 0x1130U);
    acc = param_probe_cfg_get(0U, 0x3U, frame_bp - 0x20, 0x1130U);
    acc = param_probe_cfg_get(0x1U, 0x2U, frame_bp - 0x28, 0x1130U);
    acc = param_scale_engine_get(trig_id, 0U, frame_bp - 0x10, 0x1130U);
    fp_acc = fp_min;
    fp_acc = (fp_min / fp_offset);
    fp_acc = (fp_acc + mem_fpu_rd64_bits(mem_rd64(0xB38CU, (uint16_t)(0x444))));
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    cur_val = (uint16_t)(acc);
    if ((int16_t)(cur_val) >= (int16_t)(0x1U)) { goto L_0081; }
    cur_val = (uint16_t)(0x1U);
L_0081:;
    fp_acc = fp_scale;
    acc = rom_fpu_check_exception(0U);
    acc = trig_lvl_dispatch_2(0U, 0U, 0U, 0U, 0U);
    fp_scale = (fp_scale);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = trig_lvl_dispatch_2(0x1U, 0U, 0U, 0U, 0U);
    fp_val = (fp_val);
    fp_acc = fp_val;
    fp_acc = (fp_val - fp_scale);
    fp_max = (fp_acc);
    fp_acc = fp_max;
    fp_acc = (fp_max / fp_offset);
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    tmp_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(0x0U);
    limit_val = (uint16_t)(0x0U);
L_00e0:;
    acc = wfm_attr_process(0x1U, frame_bp - 0x32, 0x1130U, frame_bp - 4, 0x1130U);
    status = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_0151; }
    if ((limit_val) != (0x0U)) { goto L_00e0; }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB38CU, (uint16_t)(0x450))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    src_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(trig_id);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB38CU, (uint16_t)(0x44c))));
    data_seg = (uint16_t)(mem_rd16(0xB38CU, (uint16_t)(0x44e)));
    dst_reg = (uint16_t)((dst_reg) + (src_reg));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10))) == (0x0U)) { goto L_00e0; }
    acc = (uint16_t)(trig_id);
    acc = (uint16_t)((acc) + (0x14U));
    acc = param_channel_cfg_set(status, acc, frame_bp - 6, 0x1130U);
    acc = (uint16_t)(trig_id);
    acc = (uint16_t)((acc) + (0xCU));
    acc = param_channel_cfg_set(status, acc, frame_bp - 8, 0x1130U);
    goto L_00e0;
L_0151:;
    return acc;
}

/* ============================================================================
 * B38C:0157 (phys 0xB3A17..0xB3A79, size=99B)
 * External trigger handler: process
 * ============================================================================ */
uint16_t trig_ext_process(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)trig_id; (void)status;
    status = (uint16_t)(0x0U);
L_0164:;
    acc = param_db_dispatch(0x8U, 0x7U, frame_bp + 0xa, 0x1130U, frame_bp - 2, 0x1130U);
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_01b4; }
    acc = param_math_dep_get(cur_val, 0x1U, frame_bp - 4, 0x1130U);
    if ((slot_idx) != (0x1U)) { goto L_0164; }
    acc = param_math_dep_get(cur_val, 0x2U, src_type, chan_idx);
L_01b4:;
    return acc;
}

/* ============================================================================
 * B38C:01BA (phys 0xB3A7A..0xB3B2E, size=181B)
 * External trigger handler: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t trig_ext_fpu_calc(void)
{
    uint16_t cur_val = 0U;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB38CU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_acc; (void)fp_tmp; (void)data_reg;
    status = (uint16_t)(0x0U);
L_01c7:;
    if ((int16_t)(status) < (int16_t)(0x8U)) { goto L_01d0; }
    goto L_0269;
L_01d0:;
    cur_val = (uint16_t)(0x1U);
    acc = param_wfm_attr_get(status, 0x1U, frame_bp - 0x10, 0x1130U);
    if ((cur_val) != (0x0U)) { goto L_0263; }
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB38CU, (uint16_t)(0x450))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB38CU, (uint16_t)(0x44c))));
    data_seg = (uint16_t)(mem_rd16(0xB38CU, (uint16_t)(0x44e)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x2a)));
    if ((acc) != (0x1U)) { goto L_0263; }
    acc = trig_mode_fpu_scale_2(status, frame_bp - 6, 0x1130U);
    fp_acc = (double)(int16_t)(slot_idx);
    fp_val = ((double)(int16_t)(slot_idx));
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(2U, 0U, 0x1U);
    acc = trig_mode_fpu_scale(status, 0U, 0U, 0U, 0U, 0U, 0U);
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB38CU, (uint16_t)(0x450))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB38CU, (uint16_t)(0x44c))));
    data_seg = (uint16_t)(mem_rd16(0xB38CU, (uint16_t)(0x44e)));
    acc = trig_mode_process_2(status, mem_rd16(data_seg, (uint16_t)(dst_reg + 0x2c)), 0U);
L_0263:;
    status = (uint16_t)((status) + 1U);
    goto L_01c7;
L_0269:;
    return acc;
}

/* ============================================================================
 * B38C:026F (phys 0xB3B2F..0xB3BEB, size=189B)
 * External trigger handler: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t trig_ext_fpu_scale_2(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope)
{
    double fp_val = 0.0;
    uint16_t acc = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)src_type; (void)chan_idx; (void)level_val; (void)fp_tmp;
    fp_acc = 0.0;
    cmp_lhs = ((0.0) < ((double)(int16_t)(slope))) ? 0U : (((0.0) > ((double)(int16_t)(slope))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((cmp_lhs) != (cmp_rhs)) { goto L_02b0; }
    fp_acc = 0.0;
    cmp_lhs = ((0.0) < ((double)(int16_t)(trig_id))) ? 0U : (((0.0) > ((double)(int16_t)(trig_id))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_029c; }
    fp_acc = (double)(int16_t)(trig_id);
L_0297:;
    fp_acc = -(fp_acc);
    goto L_02a0;
L_029c:;
    fp_acc = (double)(int16_t)(trig_id);
L_02a0:;
    cmp_lhs = ((fp_acc) < (mem_fpu_rd64_bits(mem_rd64(0x1130U, (uint16_t)(frame_bp + 0x1a))))) ? 0U : (((fp_acc) > (mem_fpu_rd64_bits(mem_rd64(0x1130U, (uint16_t)(frame_bp + 0x1a))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_0324; }
L_02ab:;
    acc = (uint16_t)(0x1U);
    goto L_0326;
L_02b0:;
    fp_acc = 0.0;
    cmp_lhs = ((0.0) < ((double)(int16_t)(trig_id))) ? 0U : (((0.0) > ((double)(int16_t)(trig_id))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((cmp_lhs) != (cmp_rhs)) { goto L_02d8; }
    fp_acc = 0.0;
    cmp_lhs = ((0.0) < ((double)(int16_t)(slope))) ? 0U : (((0.0) > ((double)(int16_t)(slope))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_02d2; }
    fp_acc = (double)(int16_t)(slope);
    goto L_0297;
L_02d2:;
    fp_acc = (double)(int16_t)(slope);
    goto L_02a0;
L_02d8:;
    fp_acc = 0.0;
    fp_val = (0.0);
    fp_acc = (double)(int16_t)(trig_id);
    fp_acc = ((double)(int16_t)(trig_id) / (double)(int16_t)(slope));
    fp_acc = (fp_acc - mem_fpu_rd64_bits(mem_rd64(0xB38CU, (uint16_t)(0x452))));
    cmp_lhs = ((fp_acc) < (fp_val)) ? 0U : (((fp_acc) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_030b; }
    fp_acc = (double)(int16_t)(trig_id);
    fp_acc = ((double)(int16_t)(trig_id) / (double)(int16_t)(slope));
    fp_acc = (fp_acc - mem_fpu_rd64_bits(mem_rd64(0xB38CU, (uint16_t)(0x452))));
    fp_acc = -(fp_acc);
    goto L_0319;
L_030b:;
    fp_acc = (double)(int16_t)(trig_id);
    fp_acc = ((double)(int16_t)(trig_id) / (double)(int16_t)(slope));
    fp_acc = (fp_acc - mem_fpu_rd64_bits(mem_rd64(0xB38CU, (uint16_t)(0x452))));
L_0319:;
    cmp_lhs = ((fp_acc) < (mem_fpu_rd64_bits(mem_rd64(0x1130U, (uint16_t)(frame_bp + 0x1a))))) ? 0U : (((fp_acc) > (mem_fpu_rd64_bits(mem_rd64(0x1130U, (uint16_t)(frame_bp + 0x1a))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) < (uint16_t)(cmp_rhs)) { goto L_02ab; }
L_0324:;
    acc = (uint16_t)((acc) - (acc));
L_0326:;
    return acc;
}

/* ============================================================================
 * B38C:032C (phys 0xB3BEC..0xB3C31, size=70B)
 * External trigger handler: fpu_compare (80287 FPU)
 * ============================================================================ */
uint16_t trig_ext_fpu_compare(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope)
{
    uint16_t acc = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)src_type; (void)chan_idx; (void)level_val; (void)fp_acc; (void)fp_tmp;
    fp_acc = (double)(int16_t)(trig_id);
    cmp_lhs = (((double)(int16_t)(trig_id)) < ((double)(int16_t)(slope))) ? 0U : ((((double)(int16_t)(trig_id)) > ((double)(int16_t)(slope))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_036c; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x1130U, (uint16_t)(frame_bp + 0x1a)));
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(slope);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(trig_id);
    acc = rom_fpu_check_exception(0U);
    acc = trig_ext_fpu_scale_2(0U, 0U, 0U, 0U, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_036c; }
    acc = (uint16_t)(0x1U);
    goto L_036e;
L_036c:;
    acc = (uint16_t)((acc) - (acc));
L_036e:;
    return acc;
}

/* ============================================================================
 * B38C:0372 (phys 0xB3C32..0xB3C77, size=70B)
 * External trigger handler: fpu_compare (80287 FPU)
 * ============================================================================ */
uint16_t trig_ext_fpu_compare_2(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope)
{
    uint16_t acc = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)src_type; (void)chan_idx; (void)level_val; (void)fp_acc; (void)fp_tmp;
    fp_acc = (double)(int16_t)(trig_id);
    cmp_lhs = (((double)(int16_t)(trig_id)) < ((double)(int16_t)(slope))) ? 0U : ((((double)(int16_t)(trig_id)) > ((double)(int16_t)(slope))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_03b2; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x1130U, (uint16_t)(frame_bp + 0x1a)));
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(slope);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(trig_id);
    acc = rom_fpu_check_exception(0U);
    acc = trig_ext_fpu_scale_2(0U, 0U, 0U, 0U, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_03b2; }
    acc = (uint16_t)(0x1U);
    goto L_03b4;
L_03b2:;
    acc = (uint16_t)((acc) - (acc));
L_03b4:;
    return acc;
}

/* ============================================================================
 * B38C:03B8 (phys 0xB3C78..0xB3CBD, size=70B)
 * External trigger handler: fpu_compare (80287 FPU)
 * ============================================================================ */
uint16_t trig_ext_fpu_compare_3(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope)
{
    uint16_t acc = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)src_type; (void)chan_idx; (void)level_val; (void)fp_acc; (void)fp_tmp;
    fp_acc = (double)(int16_t)(trig_id);
    cmp_lhs = (((double)(int16_t)(trig_id)) < ((double)(int16_t)(slope))) ? 0U : ((((double)(int16_t)(trig_id)) > ((double)(int16_t)(slope))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) < (uint16_t)(cmp_rhs)) { goto L_03f3; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x1130U, (uint16_t)(frame_bp + 0x1a)));
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(slope);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(trig_id);
    acc = rom_fpu_check_exception(0U);
    acc = trig_ext_fpu_scale_2(0U, 0U, 0U, 0U, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_03f8; }
L_03f3:;
    acc = (uint16_t)(0x1U);
    goto L_03fa;
L_03f8:;
    acc = (uint16_t)((acc) - (acc));
L_03fa:;
    return acc;
}

/* ============================================================================
 * B38C:03FE (phys 0xB3CBE..0xB3D03, size=70B)
 * External trigger handler: fpu_compare (80287 FPU)
 * ============================================================================ */
uint16_t trig_ext_fpu_compare_4(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope)
{
    uint16_t acc = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)src_type; (void)chan_idx; (void)level_val; (void)fp_acc; (void)fp_tmp;
    fp_acc = (double)(int16_t)(trig_id);
    cmp_lhs = (((double)(int16_t)(trig_id)) < ((double)(int16_t)(slope))) ? 0U : ((((double)(int16_t)(trig_id)) > ((double)(int16_t)(slope))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) > (uint16_t)(cmp_rhs)) { goto L_0439; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x1130U, (uint16_t)(frame_bp + 0x1a)));
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(slope);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(trig_id);
    acc = rom_fpu_check_exception(0U);
    acc = trig_ext_fpu_scale_2(0U, 0U, 0U, 0U, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_043e; }
L_0439:;
    acc = (uint16_t)(0x1U);
    goto L_0440;
L_043e:;
    acc = (uint16_t)((acc) - (acc));
L_0440:;
    return acc;
}

/* ============================================================================
 * B3D2:0000 (phys 0xB3D20..0xB3EDE, size=447B)
 * Executive command opcode 131 handler: Trigger mode & arming handler (fpu_calc)
 * ============================================================================ */
uint16_t exec_cmd_131_trig_mode_fpu_calc(uint16_t msg_off, uint16_t msg_seg)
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
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB3D2U, ext_seg = 0xB3D2U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)flags; (void)rec_off; (void)fp_acc; (void)fp_tmp; (void)src_reg; (void)ext_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = (uint16_t)((acc) + (0xFFFFU));
    status = (uint16_t)(acc);
    if ((int16_t)(status) < (int16_t)(0x0U)) { goto L_0020; }
    if ((int16_t)(status) <= (int16_t)(0x7U)) { goto L_0038; }
L_0020:;
    acc = (uint16_t)(0xFBU);
L_002c:;
    acc = rom_report_instrument_error(1U, acc);
    goto L_01b9;
L_0038:;
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB3D2U, (uint16_t)(0xa84))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xB3D2U, (uint16_t)(0xa80))));
    data_reg = (uint16_t)(mem_rd16(0xB3D2U, (uint16_t)(0xa82)));
    rec_off = (uint16_t)(acc);
    flags = (uint16_t)(data_reg);
    acc = param_wfm_attr_get(status, 0x1U, frame_bp - 8, 0x1130U);
    if ((tmp_val) != (0x1U)) { goto L_0078; }
    acc = (uint16_t)(0x10DU);
    goto L_002c;
L_0078:;
    acc = param_trace_desc_get(status, 0x1U, frame_bp - 4, 0x1130U);
    if ((slot_idx) != (0x1U)) { goto L_00af; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)));
    if ((acc) == (0x1U)) { goto L_00a0; }
    goto L_01b9;
L_00a0:;
    acc = (uint16_t)(0x129U);
    goto L_002c;
L_00af:;
    acc = param_wfm_attr_get(status, 0xFU, frame_bp - 6, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)));
    if ((acc) == (0x1U)) { goto L_00e3; }
    if ((cur_val) != (0x2U)) { goto L_00e3; }
    acc = (uint16_t)(0x12AU);
    goto L_002c;
L_00e3:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)));
    if ((acc) != (0x1U)) { goto L_0140; }
    if ((cur_val) != (0x2U)) { goto L_00f7; }
    goto L_01b9;
L_00f7:;
    acc = trig_mode_fpu_scale_2(status, frame_bp - 0xc, 0x1130U);
    fp_acc = (double)(int16_t)(limit_val);
    acc = rom_fpu_check_exception(2U, 0U, 0x1U);
    acc = trig_mode_fpu_scale(status, 0U, 0U, 0U, 0U, 0U, 0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x14)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x14) + 2U));
    acc = trig_mode_process_2(status, mem_rd16(data_seg, (uint16_t)(dst_reg + 0x2c)), 0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x14)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x14) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x2a), (uint16_t)(0x1U));
    goto L_018f;
L_0140:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x14)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x14) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x26)));
    attr_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x2c)));
    step_cnt = (uint16_t)(acc);
    acc = trig_mode_process_2(status, acc, 0U);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB3D2U, (uint16_t)(0xa86)));
    acc = rom_fpu_check_exception(2U, 0U, 0x1U);
    acc = trig_mode_fpu_scale(status, 0U, 0U, 0U, 0U, 0U, 0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x14)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x14) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x2a), (uint16_t)(0x0U));
    acc = (uint16_t)(attr_val);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x26), (uint16_t)(acc));
    acc = (uint16_t)(step_cnt);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x2c), (uint16_t)(acc));
L_018f:;
    src_reg = (uint16_t)(0x006CU);
    ext_seg = 0x265EU;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(0x265EU, 0x006CU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(acc));
    ui_notify_change();
    acc = ui_refresh_all_secondary();
    acc = ui_panel_process(status);
L_01b9:;
    return acc;
}

/* ============================================================================
 * B3D2:01BF (phys 0xB3EDF..0xB3FDB, size=253B)
 * Executive command opcode 127 handler: Trigger mode & arming handler (fpu_calc)
 * ============================================================================ */
uint16_t exec_cmd_127_trig_mode_fpu_calc(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB3D2U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)fp_acc; (void)fp_tmp; (void)data_reg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = (uint16_t)((acc) + (0xFFFFU));
    status = (uint16_t)(acc);
    if ((int16_t)(status) < (int16_t)(0x0U)) { goto L_01e7; }
    if ((int16_t)(status) <= (int16_t)(0x7U)) { goto L_01ff; }
L_01e7:;
    acc = (uint16_t)(0xFBU);
L_01f3:;
    acc = rom_report_instrument_error(1U, acc);
    goto L_02b6;
L_01ff:;
    acc = param_wfm_attr_get(status, 0x1U, frame_bp - 0xe, 0x1130U);
    if ((cur_val) != (0x1U)) { goto L_0227; }
    acc = (uint16_t)(0x10DU);
    goto L_01f3;
L_0227:;
    acc = param_trace_desc_get(status, 0x1U, frame_bp - 0xc, 0x1130U);
    if ((slot_idx) == (0x0U)) { goto L_0247; }
    if ((slot_idx) != (0x3U)) { goto L_0261; }
L_0247:;
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB3D2U, (uint16_t)(0xa84))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB3D2U, (uint16_t)(0xa80))));
    data_seg = (uint16_t)(mem_rd16(0xB3D2U, (uint16_t)(0xa82)));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x2a))) != (0x0U)) { goto L_026f; }
L_0261:;
    acc = (uint16_t)(0xF9U);
    goto L_01f3;
L_026f:;
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(2U, 0U, 0x1U);
    acc = trig_mode_fpu_scale(status, 0U, 0U, 0U, 0U, 0U, 0U);
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB3D2U, (uint16_t)(0xa84))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB3D2U, (uint16_t)(0xa80))));
    data_seg = (uint16_t)(mem_rd16(0xB3D2U, (uint16_t)(0xa82)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x2c)));
    tmp_val = (uint16_t)(acc);
    acc = trig_mode_process_2(status, tmp_val, 0x1U);
L_02b6:;
    return acc;
}

/* ============================================================================
 * B3D2:02BC (phys 0xB3FDC..0xB400F, size=52B)
 * Executive command opcode 128 handler: Trigger mode & arming handler (fpu_calc)
 * ============================================================================ */
uint16_t exec_cmd_128_trig_mode_fpu_calc(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB3D2U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)cmp_lhs; (void)cmp_rhs; (void)fp_acc; (void)fp_tmp;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    status = (uint16_t)(acc);
    cmp_lhs = (uint16_t)(status); cmp_rhs = (uint16_t)(0xFFFFU);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = 0.0;
    acc = rom_fpu_check_exception(2U, mem_rd16(data_seg, (uint16_t)(dst_reg + 8)), 0U);
    acc = trig_mode_fpu_scale(status, 0U, 0U, 0U, 0U, 0U, 0U);
    return acc;
}

/* ============================================================================
 * B401:0000 (phys 0xB4010..0xB4040, size=49B)
 * Trigger calibration handler: get_state
 * ============================================================================ */
uint16_t trig_cal_get_state(void)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, data_seg = 0xB401U;
    (void)data_reg;
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB401U, (uint16_t)(0xa84))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB401U, (uint16_t)(0xa80))));
    data_seg = (uint16_t)(mem_rd16(0xB401U, (uint16_t)(0xa82)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x2c)));
    slot_idx = (uint16_t)(acc);
    acc = trig_mode_process_2(status, slot_idx, 0U);
    return acc;
}

/* ============================================================================
 * B3D2:0321 (phys 0xB4041..0xB426A, size=554B)
 * Trigger mode & arming handler: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t trig_mode_fpu_scale(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope, uint16_t mode, uint16_t flags)
{
    uint16_t attr_val = 0U;
    uint16_t cfg_word = 0U;
    uint16_t cur_val = 0U;
    uint16_t entry_id = 0U;
    uint16_t err_code = 0U;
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
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB3D2U, ext_seg = 0xB3D2U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)chan_idx; (void)level_val; (void)slope; (void)cfg_word; (void)entry_id; (void)range_hi; (void)fp_tmp;
    acc = (uint16_t)(trig_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB3D2U, (uint16_t)(0xa84))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xB3D2U, (uint16_t)(0xa80))));
    data_reg = (uint16_t)(mem_rd16(0xB3D2U, (uint16_t)(0xa82)));
    cfg_word = (uint16_t)(acc);
    entry_id = (uint16_t)(data_reg);
    acc = trig_mode_dispatch(trig_id, frame_bp - 0xe, 0x1130U, frame_bp - 8, 0x1130U);
    acc = (uint16_t)(attr_val);
    limit_val = (uint16_t)(acc);
    if ((flags) != (0x1U)) { goto L_03e1; }
    fp_acc = (double)(int16_t)(src_type);
    cmp_lhs = (((double)(int16_t)(src_type)) < (mem_fpu_rd64_bits(mem_rd64(0xB3D2U, (uint16_t)(0xa86))))) ? 0U : ((((double)(int16_t)(src_type)) > (mem_fpu_rd64_bits(mem_rd64(0xB3D2U, (uint16_t)(0xa86))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_038f; }
    step_cnt = (uint16_t)(0x0U);
L_0378:;
    acc = rom_report_instrument_error(5U, 0x13A6U, acc, 0U, acc, 0xFFFFU);
    goto L_0409;
L_038f:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    fp_acc = (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    cmp_lhs = (((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)))) < ((double)(int16_t)(src_type))) ? 0U : ((((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)))) > ((double)(int16_t)(src_type))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_03a9; }
    acc = (uint16_t)(limit_val);
    acc = (uint16_t)((acc) - 1U);
    step_cnt = (uint16_t)(acc);
    goto L_0378;
L_03a9:;
    step_cnt = (uint16_t)(0x0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    slot_idx = (uint16_t)(acc);
L_03b6:;
    dst_reg = (uint16_t)(step_cnt);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (tmp_val));
    data_seg = (uint16_t)(cur_val);
    fp_acc = (double)(int16_t)(slot_idx);
    fp_acc = ((double)(int16_t)(slot_idx) / (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg))));
    cmp_lhs = ((fp_acc) < ((double)(int16_t)(src_type))) ? 0U : (((fp_acc) > ((double)(int16_t)(src_type))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_0409; }
    acc = (uint16_t)(limit_val);
    acc = (uint16_t)((acc) - 1U);
    if ((int16_t)(acc) <= (int16_t)(step_cnt)) { goto L_0409; }
    step_cnt = (uint16_t)((step_cnt) + 1U);
    goto L_03b6;
L_03e1:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x20)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x20) + 2U));
    acc = (uint16_t)(mode);
    acc = (uint16_t)((acc) + (mem_rd16(data_seg, (uint16_t)(dst_reg + 0x26))));
    step_cnt = (uint16_t)(acc);
    if ((int16_t)(step_cnt) >= (int16_t)(0x0U)) { goto L_03fa; }
    step_cnt = (uint16_t)(0x0U);
    goto L_0409;
L_03fa:;
    acc = (uint16_t)(step_cnt);
    if ((int16_t)(acc) < (int16_t)(limit_val)) { goto L_0409; }
    acc = (uint16_t)(limit_val);
    acc = (uint16_t)((acc) - 1U);
    step_cnt = (uint16_t)(acc);
L_0409:;
    acc = param_channel_cfg_get(trig_id, 0x24U, frame_bp - 0x10, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x20)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x20) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x28)));
    status = (uint16_t)(acc);
    if ((status) != (0x1000U)) { goto L_0439; }
    status = (uint16_t)(0x1400U);
    err_code = (uint16_t)(0x1U);
    goto L_043e;
L_0439:;
    err_code = (uint16_t)(0x0U);
L_043e:;
    src_reg = (uint16_t)(step_cnt);
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)((src_reg) + (tmp_val));
    ext_seg = (uint16_t)(cur_val);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    fp_acc = (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    fp_acc = ((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg))) / (double)(int16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg))));
    range_lo = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(range_lo);
    fp_acc = ((double)(int16_t)(range_lo) * mem_fpu_rd64_bits(mem_rd64(0xB3D2U, (uint16_t)(0xa96))));
    fp_acc = (fp_acc + mem_fpu_rd64_bits(mem_rd64(0xB3D2U, (uint16_t)(0xa9e))));
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    mode_val = (uint16_t)(acc);
    fp_acc = (double)(int16_t)(mode_val);
    fp_acc = ((double)(int16_t)(mode_val) / mem_fpu_rd64_bits(mem_rd64(0xB3D2U, (uint16_t)(0xa96))));
    range_lo = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) / (double)(int16_t)(range_lo));
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    rec_seg = (uint16_t)(acc);
    acc = (uint16_t)(rec_off);
    acc = (uint16_t)((acc) + (rec_seg));
    if ((int16_t)(acc) <= (int16_t)(status)) { goto L_04b3; }
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) - (rec_seg));
    rec_off = (uint16_t)(acc);
    goto L_04be;
L_04b3:;
    if ((int16_t)(rec_off) >= (int16_t)(0x0U)) { goto L_04d2; }
    rec_off = (uint16_t)(0x0U);
L_04be:;
    acc = param_channel_cfg_set(trig_id, 0x24U, frame_bp - 0x10, 0x1130U);
L_04d2:;
    acc = param_channel_cfg_set(trig_id, 0x4U, frame_bp - 0x12, 0x1130U);
    if ((err_code) != (0x1U)) { goto L_0502; }
    fp_acc = (double)(int16_t)(range_lo);
    cmp_lhs = (((double)(int16_t)(range_lo)) < (mem_fpu_rd64_bits(mem_rd64(0xB3D2U, (uint16_t)(0xa86))))) ? 0U : ((((double)(int16_t)(range_lo)) > (mem_fpu_rd64_bits(mem_rd64(0xB3D2U, (uint16_t)(0xa86))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0502; }
    acc = (uint16_t)(0x1U);
    goto L_0504;
L_0502:;
    acc = (uint16_t)((acc) - (acc));
L_0504:;
    range_hi = (uint16_t)(acc);
    acc = param_channel_cfg_set(trig_id, 0x2DU, frame_bp - 0x1a, 0x1130U);
    acc = (uint16_t)(step_cnt);
    attr_val = (uint16_t)(acc);
    acc = param_cursor_cfg_set(trig_id, 0x13U, frame_bp - 0xe, 0x1130U);
    acc = ui_panel_process(trig_id);
    acc = ui_refresh_all_secondary();
    return acc;
}

/* ============================================================================
 * B3D2:054B (phys 0xB426B..0xB4456, size=492B)
 * Trigger mode & arming handler: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t trig_mode_dispatch(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope)
{
    uint16_t cur_val = 0U;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB3D2U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)src_type; (void)chan_idx; (void)level_val; (void)slope; (void)fp_tmp;
    acc = (uint16_t)(trig_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB3D2U, (uint16_t)(0xa84))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB3D2U, (uint16_t)(0xa80))));
    data_seg = (uint16_t)(mem_rd16(0xB3D2U, (uint16_t)(0xa82)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x28)));
    slot_idx = (uint16_t)(acc);
    if ((int16_t)(slot_idx) > (int16_t)(0x800U)) { goto L_0577; }
    goto L_06af;
L_0577:;
    acc = (uint16_t)(trig_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB3D2U, (uint16_t)(0xa84))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB3D2U, (uint16_t)(0xa80))));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x2e)));
    if ((uint16_t)(acc) > (uint16_t)(0x5U)) { goto L_05ff; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_05a3;
    case 1U: goto L_05a3;
    case 2U: goto L_05cd;
    case 3U: goto L_05f7;
    case 4U: goto L_05ff;
    case 5U: goto L_05cd;
    default: break;
    }
L_05a3:;
    acc = param_cursor_cfg_get(trig_id, 0x11U, frame_bp - 0x24, 0x1130U);
    acc = param_probe_cfg_get(limit_val, 0x1U, frame_bp - 0x1e, 0x1130U);
    goto L_0609;
L_05cd:;
    acc = trig_ext_process(trig_id, frame_bp - 0x16, 0x1130U);
    acc = param_wfm_store_get(cur_val, 0x6U, frame_bp - 0x22, 0x1130U);
    fp_acc = (double)(int16_t)(tmp_val);
    goto L_0605;
L_05f7:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB3D2U, (uint16_t)(0xa86)));
    goto L_0605;
L_05ff:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB3D2U, (uint16_t)(0xaa6)));
L_0605:;
    fp_offset = (fp_acc);
L_0609:;
    fp_acc = fp_offset;
    cmp_lhs = ((fp_offset) < (mem_fpu_rd64_bits(mem_rd64(0xB3D2U, (uint16_t)(0xaa6))))) ? 0U : (((fp_offset) > (mem_fpu_rd64_bits(mem_rd64(0xB3D2U, (uint16_t)(0xaa6))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0622; }
    status = (uint16_t)(0x1U);
    goto L_06af;
L_0622:;
    fp_acc = fp_offset;
L_0626:;
    fp_val = (fp_acc);
    fp_acc = fp_val;
    cmp_lhs = ((fp_val) < (mem_fpu_rd64_bits(mem_rd64(0xB3D2U, (uint16_t)(0xa86))))) ? 0U : (((fp_val) > (mem_fpu_rd64_bits(mem_rd64(0xB3D2U, (uint16_t)(0xa86))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_0647; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB3D2U, (uint16_t)(0xa96)));
    fp_acc = (fp_val / mem_fpu_rd64_bits(mem_rd64(0xB3D2U, (uint16_t)(0xa96))));
    goto L_0626;
L_0647:;
    fp_acc = 0.0;
    cmp_lhs = ((0.0) < (fp_val)) ? 0U : (((0.0) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_0676; }
L_0655:;
    fp_acc = fp_val;
    cmp_lhs = ((fp_val) < (mem_fpu_rd64_bits(mem_rd64(0xB3D2U, (uint16_t)(0xa86))))) ? 0U : (((fp_val) > (mem_fpu_rd64_bits(mem_rd64(0xB3D2U, (uint16_t)(0xa86))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_0676; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB3D2U, (uint16_t)(0xa96)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xB3D2U, (uint16_t)(0xa96))) * fp_val);
    fp_val = (fp_acc);
    goto L_0655;
L_0676:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB3D2U, (uint16_t)(0xaae)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xB3D2U, (uint16_t)(0xaae))) * fp_val);
    acc = rom_fpu_check_exception(2U, frame_bp - 0x10, 0x1130U);
    acc = rom_sub_F9CA_016E(0U);
    fp_acc = fp_acc;
    fp_acc = fp_scale;
    fp_acc = (fp_scale + mem_fpu_rd64_bits(mem_rd64(0xB3D2U, (uint16_t)(0xa9e))));
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    status = (uint16_t)(acc);
L_06af:;
    acc = (uint16_t)(slot_idx);
    base_reg = (uint16_t)(0x6C3U);
    cnt_reg = (uint16_t)(0x5U);
L_06b8:;
    base_reg = (uint16_t)((base_reg) + 1U);
    base_reg = (uint16_t)((base_reg) + 1U);
    cmp_lhs = (uint16_t)(acc); cmp_rhs = (uint16_t)(mem_rd16(0xB3D2U, (uint16_t)(base_reg)));
    if (--cnt_reg != 0U) { goto L_06b8; }
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0731; }
    mem_wr8(0x1130U, (uint16_t)(frame_bp + src_reg), (uint8_t)((mem_rd8(0x1130U, (uint16_t)(frame_bp + src_reg))) + ((uint8_t)(acc & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(src_reg))) + ((uint8_t)(acc & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg))) + ((uint8_t)(cnt_reg & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg))) + ((uint8_t)(data_reg & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(src_reg))) + ((uint8_t)(data_reg & 0xFFU))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(0x6ec)));
    mem_wr16(data_seg, (uint16_t)(0x712), (uint16_t)((mem_rd16(data_seg, (uint16_t)(0x712))) + 1U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(((uint8_t)(acc & 0xFFU)) + (mem_rd8(data_seg, (uint16_t)(base_reg)))) & 0xFFU));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0xAD4U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0xB3D2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x1U));
    goto L_0731;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0xAD6U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0xB3D2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x2U));
    goto L_0731;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0xADAU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0xB3D2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x3U));
    goto L_0731;
    if ((status) != (0x5U)) { goto L_071d; }
    acc = (uint16_t)(0xAE8U);
    goto L_0720;
L_071d:;
    acc = (uint16_t)(0xAE0U);
L_0720:;
    data_reg = (uint16_t)(0xB3D2U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x4U));
L_0731:;
    return acc;
}

/* ============================================================================
 * B3D2:0737 (phys 0xB4457..0xB447E, size=40B)
 * Trigger mode & arming handler: process
 * ============================================================================ */
uint16_t trig_mode_process(uint16_t trig_id)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB3D2U;
    acc = trig_mode_dispatch(trig_id, frame_bp - 2, 0x1130U, frame_bp - 6, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    return acc;
}

/* ============================================================================
 * B3D2:075F (phys 0xB447F..0xB4521, size=163B)
 * Trigger mode & arming handler: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t trig_mode_fpu_scale_2(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB3D2U, ext_seg = 0xB3D2U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)src_type; (void)chan_idx; (void)tmp_val; (void)fp_tmp; (void)data_reg;
    acc = trig_mode_dispatch(trig_id, frame_bp - 2, 0x1130U, frame_bp - 6, 0x1130U);
    acc = (uint16_t)(trig_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB3D2U, (uint16_t)(0xa84))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB3D2U, (uint16_t)(0xa80))));
    data_seg = (uint16_t)(mem_rd16(0xB3D2U, (uint16_t)(0xa82)));
    src_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x26)));
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)((src_reg) + (cur_val));
    ext_seg = (uint16_t)(slot_idx);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    fp_acc = (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    fp_acc = ((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg))) / (double)(int16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg))));
    limit_val = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(limit_val);
    cmp_lhs = (((double)(int16_t)(limit_val)) < (mem_fpu_rd64_bits(mem_rd64(0xB3D2U, (uint16_t)(0xab6))))) ? 0U : ((((double)(int16_t)(limit_val)) > (mem_fpu_rd64_bits(mem_rd64(0xB3D2U, (uint16_t)(0xab6))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_07d3; }
    fp_acc = (double)(int16_t)(limit_val);
    cmp_lhs = (((double)(int16_t)(limit_val)) < (mem_fpu_rd64_bits(mem_rd64(0xB3D2U, (uint16_t)(0xabe))))) ? 0U : ((((double)(int16_t)(limit_val)) > (mem_fpu_rd64_bits(mem_rd64(0xB3D2U, (uint16_t)(0xabe))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_07d3; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB3D2U, (uint16_t)(0xac6)));
    goto L_07f6;
L_07d3:;
    fp_acc = (double)(int16_t)(limit_val);
    fp_acc = ((double)(int16_t)(limit_val) + mem_fpu_rd64_bits(mem_rd64(0xB3D2U, (uint16_t)(0xa9e))));
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    tmp_val = (uint16_t)(acc);
    acc = rom_fpu_load_i16(1U, acc);
L_07f6:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (fp_acc));
    return acc;
}

/* ============================================================================
 * B3D2:0802 (phys 0xB4522..0xB45E4, size=195B)
 * Executive command opcode 129 handler: Trigger mode & arming handler (process)
 * ============================================================================ */
uint16_t exec_cmd_129_trig_mode_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB3D2U;
    (void)msg_off; (void)msg_seg; (void)data_reg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = (uint16_t)((acc) + (0xFFFFU));
    status = (uint16_t)(acc);
    if ((int16_t)(status) < (int16_t)(0x0U)) { goto L_0822; }
    if ((int16_t)(status) <= (int16_t)(0x7U)) { goto L_083a; }
L_0822:;
    acc = (uint16_t)(0xFBU);
L_082e:;
    acc = rom_report_instrument_error(1U, acc);
    goto L_08bf;
L_083a:;
    acc = param_wfm_attr_get(status, 0x1U, frame_bp - 6, 0x1130U);
    if ((cur_val) != (0x1U)) { goto L_0862; }
    acc = (uint16_t)(0x10DU);
    goto L_082e;
L_0862:;
    acc = param_trace_desc_get(status, 0x1U, frame_bp - 4, 0x1130U);
    if ((slot_idx) == (0x0U)) { goto L_0882; }
    if ((slot_idx) != (0x3U)) { goto L_089c; }
L_0882:;
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB3D2U, (uint16_t)(0xa84))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB3D2U, (uint16_t)(0xa80))));
    data_seg = (uint16_t)(mem_rd16(0xB3D2U, (uint16_t)(0xa82)));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x2a))) != (0x0U)) { goto L_08aa; }
L_089c:;
    acc = (uint16_t)(0xF9U);
    goto L_082e;
L_08aa:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = trig_mode_process_2(status, mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)), 0x1U);
L_08bf:;
    return acc;
}

/* ============================================================================
 * B3D2:08C5 (phys 0xB45E5..0xB463C, size=88B)
 * Trigger mode & arming handler: dispatch (jump-table dispatch)
 * ============================================================================ */
uint16_t trig_mode_dispatch_2(uint16_t trig_id)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, frame_bp = 0U;
    (void)data_reg;
    acc = param_channel_cfg_get(mem_rd16(0x3C00U, 0x0158U), 0x8U, frame_bp - 2, 0x1130U);
    acc = (uint16_t)(trig_id);
    if ((uint16_t)(acc) > (uint16_t)(0x2U)) { goto L_0917; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_090f;
    case 1U: goto L_08ff;
    case 2U: goto L_08fa;
    default: break;
    }
L_08fa:;
    acc = (uint16_t)(0x1U);
    goto L_0917;
L_08ff:;
    if ((status) != (0x1U)) { goto L_090a; }
    acc = (uint16_t)(0x2U);
    goto L_0917;
L_090a:;
    acc = (uint16_t)(status);
    goto L_0917;
L_090f:;
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB3D2U, (uint16_t)(0xace))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
L_0917:;
    return acc;
}

/* ============================================================================
 * B401:062D (phys 0xB463D..0xB4667, size=43B)
 * Trigger calibration handler: format_str
 * ============================================================================ */
uint16_t trig_cal_format_str(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx)
{
    uint16_t acc = 0U;
    acc = trig_mode_dispatch_2(chan_idx);
    acc = rom_sprintf_fmt(5U, trig_id, src_type, 0xAF4U, 0xB401U, acc);
    acc = (uint16_t)(0x1U);
    return acc;
}

/* ============================================================================
 * B3D2:0948 (phys 0xB4668..0xB46B1, size=74B)
 * Executive command opcode 130 handler: Trigger mode & arming handler (process)
 * ============================================================================ */
uint16_t exec_cmd_130_trig_mode_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB3D2U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)msg_off; (void)msg_seg; (void)cmp_lhs; (void)cmp_rhs; (void)data_reg;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    status = (uint16_t)(acc);
    cmp_lhs = (uint16_t)(status); cmp_rhs = (uint16_t)(0xFFFFU);
    acc = param_channel_cfg_get(status, 0x24U, frame_bp - 4, 0x1130U);
    acc = trig_mode_dispatch_2(mem_rd16(0x265EU, 0x00AAU));
    src_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    acc = (uint16_t)(0U - (acc));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(src_reg); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (slot_idx));
    return acc;
}

/* ============================================================================
 * B401:06A2 (phys 0xB46B2..0xB46CC, size=27B)
 * Trigger calibration handler: set_state
 * ============================================================================ */
uint16_t trig_cal_set_state(void)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U;
    slot_idx = (uint16_t)(acc);
    acc = trig_mode_process_2(status, slot_idx, 0U);
    return acc;
}

/* ============================================================================
 * B3D2:09AD (phys 0xB46CD..0xB4785, size=185B)
 * Trigger mode & arming handler: process
 * ============================================================================ */
uint16_t trig_mode_process_2(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB3D2U;
    (void)limit_val; (void)status; (void)tmp_val;
    acc = (uint16_t)(trig_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB3D2U, (uint16_t)(0xa84))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xB3D2U, (uint16_t)(0xa80))));
    data_reg = (uint16_t)(mem_rd16(0xB3D2U, (uint16_t)(0xa82)));
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(data_reg);
    acc = param_channel_cfg_get(trig_id, 0x4U, frame_bp - 4, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x28)));
    status = (uint16_t)(acc);
    acc = (uint16_t)((acc) - (slot_idx));
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(src_type);
    if ((int16_t)(acc) <= (int16_t)(cur_val)) { goto L_0a27; }
    if ((chan_idx) == (0x0U)) { goto L_0a19; }
    if ((src_type) == (0x0U)) { goto L_0a19; }
    acc = rom_report_instrument_error(5U, 0x13A7U, acc, 0U, acc, 0xFFFFU);
L_0a19:;
    if ((int16_t)(cur_val) < (int16_t)(0x0U)) { goto L_0a48; }
    acc = (uint16_t)(cur_val);
    src_type = (uint16_t)(acc);
    goto L_0a4d;
L_0a27:;
    if ((int16_t)(src_type) >= (int16_t)(0x0U)) { goto L_0a4d; }
    if ((chan_idx) == (0x0U)) { goto L_0a48; }
    acc = rom_report_instrument_error(5U, 0x13A7U, acc, 0U, acc, 0xFFFFU);
L_0a48:;
    src_type = (uint16_t)(0x0U);
L_0a4d:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    acc = (uint16_t)(src_type);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x2c), (uint16_t)(acc));
    acc = param_channel_cfg_set(trig_id, 0x24U, frame_bp + 0xc, 0x1130U);
    return acc;
}

/* ============================================================================
 * B401:0776 (phys 0xB4786..0xB479F, size=26B)
 * Trigger calibration handler: get_state
 * ============================================================================ */
uint16_t trig_cal_get_state_2(void)
{
    uint16_t acc = 0U, base_reg = 0U, data_seg = 0xB401U;
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(0xc483))) & 0xFFU));
    base_reg = (uint16_t)((base_reg & 0x00FFU) | (((uint16_t)(((uint8_t)((base_reg >> 8) & 0xFFU)) | ((uint8_t)((base_reg >> 8) & 0xFFU))) & 0xFFU) << 8));
    acc = ui_panel_process(0U);
    acc = ui_refresh_all_secondary();
    return acc;
}

/* ============================================================================
 * B482:0000 (phys 0xB4820..0xB49D3, size=436B)
 * Executive command opcode 17 handler: Trigger sync & status handler (coord)
 * ============================================================================ */
uint16_t exec_cmd_017_trig_sync_coord(uint16_t msg_off, uint16_t msg_seg)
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
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB482U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)msg_off; (void)msg_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)));
    status = (uint16_t)(acc);
    acc = param_horiz_cfg_get(0U, 0x2U, frame_bp - 0xa, 0x1130U);
    acc = (uint16_t)(status);
    if ((int16_t)(acc) < (int16_t)(limit_val)) { goto L_0049; }
    acc = param_horiz_cfg_get(0U, 0x3U, frame_bp - 0xa, 0x1130U);
    acc = (uint16_t)(status);
    if ((int16_t)(acc) <= (int16_t)(limit_val)) { goto L_006f; }
L_0049:;
    acc = (uint16_t)(limit_val);
    status = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    if ((acc) == (0xFF9DU)) { goto L_006f; }
    acc = rom_report_instrument_error(5U, 0x1390U, acc, 0U, acc, 0xFFFFU);
L_006f:;
    if ((int16_t)(status) > (int16_t)(0x800U)) { goto L_0079; }
    goto L_0107;
L_0079:;
    attr_val = (uint16_t)(0x0U);
L_007e:;
    if ((int16_t)(attr_val) < (int16_t)(0x8U)) { goto L_0087; }
    goto L_0107;
L_0087:;
    rec_off = (uint16_t)(0x1U);
    acc = param_wfm_attr_get(attr_val, 0x1U, frame_bp - 0x12, 0x1130U);
    if ((rec_off) != (0x0U)) { goto L_0101; }
    acc = param_cursor_cfg_get(attr_val, 0x11U, frame_bp - 0x10, 0x1130U);
    if ((flags) != (0x0U)) { goto L_0101; }
    acc = param_trace_desc_get(attr_val, 0x1U, frame_bp - 0x14, 0x1130U);
    if ((rec_seg) != (0x3U)) { goto L_0101; }
    status = (uint16_t)(0x800U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    if ((acc) == (0xFF9DU)) { goto L_0107; }
    acc = rom_report_instrument_error(5U, 0x127U, acc, 0U, acc, 0xFFFFU);
    goto L_0107;
L_0101:;
    attr_val = (uint16_t)((attr_val) + 1U);
    goto L_007e;
L_0107:;
    step_cnt = (uint16_t)(0x0U);
L_010c:;
    if ((int16_t)(step_cnt) >= (int16_t)(0x4U)) { goto L_0161; }
    dst_reg = (uint16_t)(step_cnt);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(mem_rd16(0xB482U, (uint16_t)(dst_reg + 0x4a2)));
    cur_val = (uint16_t)(acc);
    dst_reg = (uint16_t)(step_cnt);
    dst_reg = (uint16_t)((dst_reg) + 1U);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(mem_rd16(0xB482U, (uint16_t)(dst_reg + 0x4a2)));
    tmp_val = (uint16_t)(acc);
    acc = (uint16_t)(status);
    if ((int16_t)(acc) <= (int16_t)(cur_val)) { goto L_015c; }
    if ((int16_t)(acc) >= (int16_t)(tmp_val)) { goto L_015c; }
    acc = (uint16_t)(tmp_val);
    acc = (uint16_t)((acc) + (cur_val));
    { int16_t divisor = (int16_t)(mem_rd16(0xB482U, (uint16_t)(0x4a0))); if (divisor != 0) { int32_t numer = ((int32_t)(int16_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(status);
    if ((int16_t)(acc) < (int16_t)(slot_idx)) { goto L_0156; }
    acc = (uint16_t)(tmp_val);
    goto L_0159;
L_0156:;
    acc = (uint16_t)(cur_val);
L_0159:;
    status = (uint16_t)(acc);
L_015c:;
    step_cnt = (uint16_t)((step_cnt) + 1U);
    goto L_010c;
L_0161:;
    acc = call_bank1_api(0xD035U, 0x0000U, 0U, 0U, 0U, 0U); /* tbc_stop_and_sync */
    chan_idx = (uint16_t)(acc);
    acc = wfm_sched_dsp_query_param(0U, status);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_018e; }
    acc = param_probe_cfg_set(acc, 0U, frame_bp - 2, 0x1130U);
    goto L_01a3;
L_018e:;
    acc = rom_report_instrument_error(5U, 0xFFU, acc, 0U, acc, 0xFFFFU);
L_01a3:;
    acc = tbc_sync_get_state(chan_idx);
    return acc;
}

/* ============================================================================
 * B482:01B4 (phys 0xB49D4..0xB4B8D, size=442B)
 * Executive command opcode 18 handler: Trigger sync & status handler (coord)
 * ============================================================================ */
uint16_t exec_cmd_018_trig_sync_coord(uint16_t msg_off, uint16_t msg_seg)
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
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB482U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)msg_off; (void)msg_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)));
    status = (uint16_t)(acc);
    acc = param_horiz_cfg_get(0x1U, 0x2U, frame_bp - 0xa, 0x1130U);
    acc = (uint16_t)(status);
    if ((int16_t)(acc) < (int16_t)(limit_val)) { goto L_01ff; }
    acc = param_horiz_cfg_get(0x1U, 0x3U, frame_bp - 0xa, 0x1130U);
    acc = (uint16_t)(status);
    if ((int16_t)(acc) <= (int16_t)(limit_val)) { goto L_0225; }
L_01ff:;
    acc = (uint16_t)(limit_val);
    status = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    if ((acc) == (0xFF9DU)) { goto L_0225; }
    acc = rom_report_instrument_error(5U, 0x1390U, acc, 0U, acc, 0xFFFFU);
L_0225:;
    if ((int16_t)(status) > (int16_t)(0x800U)) { goto L_022f; }
    goto L_02bd;
L_022f:;
    attr_val = (uint16_t)(0x0U);
L_0234:;
    if ((int16_t)(attr_val) < (int16_t)(0x8U)) { goto L_023d; }
    goto L_02bd;
L_023d:;
    rec_off = (uint16_t)(0x1U);
    acc = param_wfm_attr_get(attr_val, 0x1U, frame_bp - 0x12, 0x1130U);
    if ((rec_off) != (0x0U)) { goto L_02b7; }
    acc = param_cursor_cfg_get(attr_val, 0x11U, frame_bp - 0x10, 0x1130U);
    if ((flags) != (0x1U)) { goto L_02b7; }
    acc = param_trace_desc_get(attr_val, 0x1U, frame_bp - 0x14, 0x1130U);
    if ((rec_seg) != (0x3U)) { goto L_02b7; }
    status = (uint16_t)(0x800U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    if ((acc) == (0xFF9DU)) { goto L_02bd; }
    acc = rom_report_instrument_error(5U, 0x127U, acc, 0U, acc, 0xFFFFU);
    goto L_02bd;
L_02b7:;
    attr_val = (uint16_t)((attr_val) + 1U);
    goto L_0234;
L_02bd:;
    step_cnt = (uint16_t)(0x0U);
L_02c2:;
    if ((int16_t)(step_cnt) >= (int16_t)(0x4U)) { goto L_0317; }
    dst_reg = (uint16_t)(step_cnt);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(mem_rd16(0xB482U, (uint16_t)(dst_reg + 0x4a2)));
    cur_val = (uint16_t)(acc);
    dst_reg = (uint16_t)(step_cnt);
    dst_reg = (uint16_t)((dst_reg) + 1U);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(mem_rd16(0xB482U, (uint16_t)(dst_reg + 0x4a2)));
    tmp_val = (uint16_t)(acc);
    acc = (uint16_t)(status);
    if ((int16_t)(acc) <= (int16_t)(cur_val)) { goto L_0312; }
    if ((int16_t)(acc) >= (int16_t)(tmp_val)) { goto L_0312; }
    acc = (uint16_t)(tmp_val);
    acc = (uint16_t)((acc) + (cur_val));
    { int16_t divisor = (int16_t)(mem_rd16(0xB482U, (uint16_t)(0x4a0))); if (divisor != 0) { int32_t numer = ((int32_t)(int16_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(status);
    if ((int16_t)(acc) < (int16_t)(slot_idx)) { goto L_030c; }
    acc = (uint16_t)(tmp_val);
    goto L_030f;
L_030c:;
    acc = (uint16_t)(cur_val);
L_030f:;
    status = (uint16_t)(acc);
L_0312:;
    step_cnt = (uint16_t)((step_cnt) + 1U);
    goto L_02c2;
L_0317:;
    acc = call_bank1_api(0xD035U, 0x0000U, 0U, 0U, 0U, 0U); /* tbc_stop_and_sync */
    chan_idx = (uint16_t)(acc);
    acc = wfm_sched_dsp_query_param(0x1U, status);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0348; }
    acc = param_probe_cfg_set(0x1U, 0U, frame_bp - 2, 0x1130U);
    goto L_035d;
L_0348:;
    acc = rom_report_instrument_error(5U, 0xFFU, acc, 0U, acc, 0xFFFFU);
L_035d:;
    acc = tbc_sync_get_state(chan_idx);
    return acc;
}

/* ============================================================================
 * B482:036E (phys 0xB4B8E..0xB4C0E, size=129B)
 * Executive command opcode 19 handler: Trigger sync & status handler (process)
 * ============================================================================ */
uint16_t exec_cmd_019_trig_sync_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB482U;
    (void)msg_off; (void)msg_seg; (void)limit_val; (void)step_cnt; (void)tmp_val;
    acc = param_probe_cfg_get(acc, 0U, frame_bp - 6, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    status = (uint16_t)(acc);
    slot_idx = (uint16_t)(0x0U);
L_0395:;
    dst_reg = (uint16_t)(slot_idx);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(cur_val);
    if ((acc) == (mem_rd16(0xB482U, (uint16_t)(dst_reg + 0x4a2)))) { goto L_03a9; }
    slot_idx = (uint16_t)((slot_idx) + 1U);
    goto L_0395;
L_03a9:;
    acc = (uint16_t)(status);
    slot_idx = (uint16_t)((slot_idx) + (acc));
    if ((int16_t)(slot_idx) <= (int16_t)(0x4U)) { goto L_03bc; }
    slot_idx = (uint16_t)(0x4U);
    goto L_03c7;
L_03bc:;
    if ((int16_t)(slot_idx) >= (int16_t)(0x0U)) { goto L_03c7; }
    slot_idx = (uint16_t)(0x0U);
L_03c7:;
    dst_reg = (uint16_t)(slot_idx);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(mem_rd16(0xB482U, (uint16_t)(dst_reg + 0x4a2)));
    tmp_val = (uint16_t)(acc);
    limit_val = (uint16_t)(acc);
    step_cnt = (uint16_t)(0xFF9DU);
    acc = exec_cmd_017_trig_sync_coord(frame_bp - 0x2a, 0x1130U);
    return acc;
}

/* ============================================================================
 * B482:03EF (phys 0xB4C0F..0xB4C92, size=132B)
 * Executive command opcode 264 handler: Trigger sync & status handler (process)
 * ============================================================================ */
uint16_t exec_cmd_264_trig_sync_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB482U;
    (void)msg_off; (void)msg_seg; (void)limit_val; (void)step_cnt; (void)tmp_val;
    acc = param_probe_cfg_get(0x1U, 0U, frame_bp - 6, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    status = (uint16_t)(acc);
    slot_idx = (uint16_t)(0x0U);
L_0419:;
    dst_reg = (uint16_t)(slot_idx);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(cur_val);
    if ((acc) == (mem_rd16(0xB482U, (uint16_t)(dst_reg + 0x4a2)))) { goto L_042d; }
    slot_idx = (uint16_t)((slot_idx) + 1U);
    goto L_0419;
L_042d:;
    acc = (uint16_t)(status);
    slot_idx = (uint16_t)((slot_idx) + (acc));
    if ((int16_t)(slot_idx) <= (int16_t)(0x4U)) { goto L_0440; }
    slot_idx = (uint16_t)(0x4U);
    goto L_044b;
L_0440:;
    if ((int16_t)(slot_idx) >= (int16_t)(0x0U)) { goto L_044b; }
    slot_idx = (uint16_t)(0x0U);
L_044b:;
    dst_reg = (uint16_t)(slot_idx);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(mem_rd16(0xB482U, (uint16_t)(dst_reg + 0x4a2)));
    tmp_val = (uint16_t)(acc);
    limit_val = (uint16_t)(acc);
    step_cnt = (uint16_t)(0xFF9DU);
    acc = exec_cmd_018_trig_sync_coord(frame_bp - 0x2a, 0x1130U);
    return acc;
}

/* ============================================================================
 * B482:0473 (phys 0xB4C93..0xB4CBF, size=45B)
 * Trigger sync & status handler: dispatch (jump-table dispatch)
 * ============================================================================ */
uint16_t trig_sync_dispatch(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx)
{
    uint16_t acc = 0U, base_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB482U;
    (void)trig_id; (void)src_type;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    acc = (uint16_t)(chan_idx);
    if ((uint16_t)(acc) > (uint16_t)(0x2U)) { goto L_049c; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0495;
    case 1U: goto L_049a;
    case 2U: goto L_049a;
    default: break;
    }
L_0495:;
    acc = (uint16_t)(0x1U);
    goto L_049c;
L_049a:;
    acc = (uint16_t)((acc) - (acc));
L_049c:;
    return acc;
}
