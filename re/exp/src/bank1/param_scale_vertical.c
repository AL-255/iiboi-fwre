/**
 * @file param_scale_vertical.c
 * @brief Tektronix 11801 Executive Processor — Bank 1: Scale Engine, Instrument Master, Vertical/Horizontal/Probe/Cursor/TDR Classes 25..39 (A55E..AAE7).
 *
 * Physical ROM Region : 0xA55E0 .. 0xAAE6E (69 functions)
 * Architecture        : Intel 80286 Real Mode + Intel 80287 FPU
 * Compiler            : Intel iC-86 (large memory model)
 */

#include "bank1_internal.h"
/* ============================================================================
 * A55E:0000 (phys 0xA55E0..0xA56AC, size=205B)
 * Vertical/horizontal scale engine (Class 33): copy_buf (80287 FPU)
 * ============================================================================ */
uint16_t scale_eng_copy_buf(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    double fp_min = 0.0;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA55EU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_acc; (void)fp_tmp; (void)data_reg;
    if ((int16_t)(wfm_id) < (int16_t)(0x0U)) { goto L_0043; }
    if ((int16_t)(wfm_id) >= (int16_t)(0x8U)) { goto L_0043; }
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA55EU, (uint16_t)(0x150a))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xA55EU, (uint16_t)(0x1506))));
    acc = rom_memcpy_ds(5U, buf_off, buf_seg, acc, mem_rd16(0xA55EU, (uint16_t)(0x1508)), 0x38U);
    goto L_00c4;
L_003e:;
    acc = (uint16_t)((acc) - (acc));
    goto L_00c7;
L_0043:;
    if ((int16_t)(wfm_id) < (int16_t)(0x8U)) { goto L_003e; }
    acc = acq_main_copy_buf(wfm_id, frame_bp - 0xb6, 0x1130U, 0x1U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_003e; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = (uint16_t)(wfm_id);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(acc));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(attr_val) & 0xFFU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(acc));
    fp_acc = fp_offset;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0xe), (fp_offset));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(step_cnt) & 0xFFU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x18), (uint16_t)(acc));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(limit_val) & 0xFFU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(acc));
    acc = (uint16_t)(cur_val);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x16), (uint16_t)(acc));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(tmp_val) & 0xFFU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1a), (uint16_t)(acc));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(slot_idx) & 0xFFU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1c), (uint16_t)(acc));
    acc = (uint16_t)(status);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x36), (uint16_t)(acc));
    fp_acc = fp_min;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg), (fp_min));
    fp_acc = fp_val;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x26), (fp_val));
    fp_acc = fp_scale;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x1e), (fp_scale));
L_00c4:;
    acc = (uint16_t)(0x1U);
L_00c7:;
    return acc;
}

/* ============================================================================
 * A55E:00CD (phys 0xA56AD..0xA578F, size=227B)
 * Vertical/horizontal scale engine (Class 33): copy_buf (80287 FPU)
 * ============================================================================ */
uint16_t scale_eng_copy_buf_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    double fp_min = 0.0;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, cnt_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA55EU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)attr_val; (void)cur_val; (void)fp_min; (void)fp_offset; (void)fp_scale; (void)fp_val; (void)limit_val; (void)slot_idx; (void)status; (void)step_cnt; (void)tmp_val; (void)fp_acc; (void)fp_tmp; (void)data_reg;
    if ((int16_t)(wfm_id) < (int16_t)(0x0U)) { goto L_0110; }
    if ((int16_t)(wfm_id) >= (int16_t)(0x8U)) { goto L_0110; }
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA55EU, (uint16_t)(0x150a))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xA55EU, (uint16_t)(0x1506))));
    acc = rom_memcpy_ds(5U, acc, mem_rd16(0xA55EU, (uint16_t)(0x1508)), buf_off, buf_seg, 0x38U);
    goto L_01a7;
L_010b:;
    acc = (uint16_t)((acc) - (acc));
    goto L_01aa;
L_0110:;
    if ((int16_t)(wfm_id) < (int16_t)(0x8U)) { goto L_010b; }
    acc = acq_main_copy_buf(wfm_id, frame_bp - 0xb6, 0x1130U, 0x1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0xa))) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    attr_val = (uint16_t)((uint8_t)(acc & 0xFFU));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xe)));
    fp_offset = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xe))));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x18))) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    step_cnt = (uint16_t)((uint8_t)(acc & 0xFFU));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0xc))) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    limit_val = (uint16_t)((uint8_t)(acc & 0xFFU));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x16)));
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x1a))) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    tmp_val = (uint16_t)((uint8_t)(acc & 0xFFU));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1c)));
    slot_idx = (uint16_t)((uint8_t)(acc & 0xFFU));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x36)));
    status = (uint16_t)(acc);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    fp_min = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x26)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x26))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x1e)));
    fp_scale = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x1e))));
    acc = acq_main_copy_buf_2(wfm_id, frame_bp - 0xb6, 0x1130U);
L_01a7:;
    acc = (uint16_t)(0x1U);
L_01aa:;
    return acc;
}

/* ============================================================================
 * A55E:01B0 (phys 0xA5790..0xA5813, size=132B)
 * Executive command opcode 343 handler: Vertical/horizontal scale engine (Class 33) (process)
 * ============================================================================ */
uint16_t exec_cmd_343_scale_eng_process(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA55EU;
    (void)data_reg;
    status = (uint16_t)(0x0U);
L_01bd:;
    if ((int16_t)(status) >= (int16_t)(0x8U)) { goto L_022e; }
    dst_reg = (uint16_t)(status);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA55EU, (uint16_t)(0x150c))));
    data_seg = (uint16_t)(mem_rd16(0xA55EU, (uint16_t)(0x150e)));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg))) == (0x0U)) { goto L_0229; }
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA55EU, (uint16_t)(0x150a))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA55EU, (uint16_t)(0x1506))));
    data_seg = (uint16_t)(mem_rd16(0xA55EU, (uint16_t)(0x1508)));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa))) != (0x0U)) { goto L_0229; }
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA55EU, (uint16_t)(0x150a))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA55EU, (uint16_t)(0x1506))));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a))) != (0x0U)) { goto L_0229; }
    acc = scale_eng_ipc_send_2(status, frame_bp - 0xa, 0x1130U);
    acc = param_scale_engine_set(status, 0U, frame_bp - 0xa, 0x1130U);
L_0229:;
    status = (uint16_t)((status) + 1U);
    goto L_01bd;
L_022e:;
    return acc;
}

/* ============================================================================
 * A55E:0234 (phys 0xA5814..0xA58E9, size=214B)
 * Vertical/horizontal scale engine (Class 33): fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t scale_eng_fpu_scale(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt)
{
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA55EU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)wfm_id; (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = vertical_cfg_fpu_scale_3(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)), frame_bp - 4, 0x1130U, frame_bp - 8, 0x1130U);
    fp_acc = (double)(int16_t)(mem_rd16(0xA55EU, (uint16_t)(0x1522)));
    fp_offset = ((double)(int16_t)(mem_rd16(0xA55EU, (uint16_t)(0x1522))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) * mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x1e))));
    fp_acc = (fp_acc + (double)(int16_t)(slot_idx));
    fp_acc = (fp_acc - mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x151a))));
    fp_scale = (fp_acc);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x1512)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x1512))) - mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x151a))));
    fp_val = (fp_acc);
    fp_acc = (double)(int16_t)(mem_rd16(0xA55EU, (uint16_t)(0x1510)));
    fp_acc = ((double)(int16_t)(mem_rd16(0xA55EU, (uint16_t)(0x1510))) / fp_val);
    fp_acc = (fp_acc * fp_scale);
    fp_acc = (fp_acc + fp_offset);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F7CB_002F(0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(acc));
    fp_acc = (double)(int16_t)(mem_rd16(0xA55EU, (uint16_t)(0x1522)));
    fp_offset = ((double)(int16_t)(mem_rd16(0xA55EU, (uint16_t)(0x1522))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) * mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x26))));
    fp_acc = (fp_acc + (double)(int16_t)(slot_idx));
    fp_acc = (fp_acc - mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x151a))));
    fp_scale = (fp_acc);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x1512)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x1512))) - mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x151a))));
    fp_val = (fp_acc);
    fp_acc = (double)(int16_t)(mem_rd16(0xA55EU, (uint16_t)(0x1510)));
    fp_acc = ((double)(int16_t)(mem_rd16(0xA55EU, (uint16_t)(0x1510))) / fp_val);
    fp_acc = (fp_acc * fp_scale);
    fp_acc = (fp_acc + fp_offset);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F7CB_002F(0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xe), (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * A55E:030A (phys 0xA58EA..0xA5988, size=159B)
 * Vertical/horizontal scale engine (Class 33): ipc_send
 * ============================================================================ */
uint16_t scale_eng_ipc_send(void)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA55EU;
    (void)cur_val; (void)slot_idx; (void)status; (void)data_reg;
    tmp_val = (uint16_t)(0x0U);
L_0317:;
    if ((int16_t)(tmp_val) < (int16_t)(0x8U)) { goto L_0320; }
    goto L_03a3;
L_0320:;
    dst_reg = (uint16_t)(tmp_val);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA55EU, (uint16_t)(0x150c))));
    data_seg = (uint16_t)(mem_rd16(0xA55EU, (uint16_t)(0x150e)));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg))) == (0x0U)) { goto L_039d; }
    acc = (uint16_t)(tmp_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA55EU, (uint16_t)(0x150a))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA55EU, (uint16_t)(0x1506))));
    data_seg = (uint16_t)(mem_rd16(0xA55EU, (uint16_t)(0x1508)));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa))) != (0x0U)) { goto L_039d; }
    acc = (uint16_t)(tmp_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA55EU, (uint16_t)(0x150a))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA55EU, (uint16_t)(0x1506))));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a))) != (0x0U)) { goto L_039d; }
    status = (uint16_t)(0x157U);
    acc = (uint16_t)(0xF000U);
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(acc);
    acc = rom_ipc_send(5U, mem_rd16(0x264BU, 0x000AU), frame_bp - 0x22, 0x1130U, 0x22U, 0U);
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x1897U, 0x048EU));
    goto L_03a3;
L_039d:;
    tmp_val = (uint16_t)((tmp_val) + 1U);
    goto L_0317;
L_03a3:;
    return acc;
}

/* ============================================================================
 * A55E:03A9 (phys 0xA5989..0xA5C06, size=638B)
 * Vertical/horizontal scale engine (Class 33): ipc_send (80287 FPU)
 * ============================================================================ */
uint16_t scale_eng_ipc_send_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t attr_val = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    double fp_delta = 0.0;
    double fp_max = 0.0;
    double fp_min = 0.0;
    double fp_offset = 0.0;
    double fp_ratio = 0.0;
    double fp_scale = 0.0;
    double fp_sum = 0.0;
    double fp_thresh = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t slot_idx = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA55EU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_off; (void)buf_seg; (void)cur_val; (void)limit_val; (void)step_cnt; (void)tmp_val; (void)fp_tmp;
    acc = trig_hw_process_3(wfm_id);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_03c6; }
    acc = rom_fatal_trap(0U);
L_03c6:;
    acc = (uint16_t)(frame_bp - 0x38);
    data_reg = (uint16_t)(0x1130U);
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(data_reg);
    acc = scale_eng_copy_buf(wfm_id, acc, data_reg);
    step_cnt = (uint16_t)(0x60U);
    acc = (uint16_t)(mem_rd16(0x1B5FU, 0x0002U));
    limit_val = (uint16_t)(acc);
    if ((int16_t)(wfm_id) >= (int16_t)(0x8U)) { goto L_0400; }
    acc = wfm_router_process_2(wfm_id);
    goto L_0406;
L_0400:;
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0x4U));
L_0406:;
    tmp_val = (uint16_t)(acc);
L_0409:;
    acc = rom_ipc_recv(5U, mem_rd16(0x1B5FU, 0x0002U), frame_bp - 0x4c, 0x1130U, acc, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0409; }
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x42, 0x1130U, 0x6U, 0x1U);
    acc = rom_sub_F5F3_0F3C(5U, mem_rd16(0x1B5FU, 0x0002U), frame_bp - 0x4c, 0x1130U, 0xAU, 0x1U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0464; }
    acc = (uint16_t)(0x1U);
    goto L_0621;
L_0464:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18))) == (0x0U)) { goto L_0470; }
    goto L_0539;
L_0470:;
    acc = vertical_cfg_fpu_calc(wfm_id, frame_bp - 0x82, 0x1130U, frame_bp - 0x86, 0x1130U);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x1512)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x1512))) - mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x151a))));
    fp_thresh = (fp_acc);
    acc = (uint16_t)(flags);
    acc = (uint16_t)((acc) + (0x1F40U));
    acc = rom_fpu_load_i16(1U, acc);
    fp_ratio = (fp_acc);
    fp_acc = (double)(int16_t)(mem_rd16(0xA55EU, (uint16_t)(0x1510)));
    fp_acc = ((double)(int16_t)(mem_rd16(0xA55EU, (uint16_t)(0x1510))) / fp_thresh);
    fp_sum = (fp_acc);
    fp_acc = 1.0;
    fp_acc = (1.0 / fp_sum);
    fp_acc = (fp_acc * fp_ratio);
    fp_acc = (fp_acc + mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x151a))));
    fp_acc = (fp_acc * (double)(int16_t)(mode_val));
    fp_acc = (fp_acc + (double)(int16_t)(range_lo));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x1e), (fp_acc));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x1512)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x1512))) - mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x151a))));
    fp_thresh = (fp_acc);
    acc = (uint16_t)(attr_val);
    acc = (uint16_t)((acc) + (0x1F40U));
    acc = rom_fpu_load_i16(1U, acc);
    fp_ratio = (fp_acc);
    fp_acc = (double)(int16_t)(mem_rd16(0xA55EU, (uint16_t)(0x1510)));
    fp_acc = ((double)(int16_t)(mem_rd16(0xA55EU, (uint16_t)(0x1510))) / fp_thresh);
    fp_sum = (fp_acc);
    fp_acc = 1.0;
    fp_acc = (1.0 / fp_sum);
    fp_acc = (fp_acc * fp_ratio);
    fp_acc = (fp_acc + mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x151a))));
    fp_acc = (fp_acc * (double)(int16_t)(mode_val));
    fp_acc = (fp_acc + (double)(int16_t)(range_lo));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x26), (fp_acc));
L_0539:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    acc = (uint16_t)(rec_off);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x36), (uint16_t)(acc));
    acc = scale_eng_copy_buf_2(wfm_id, dst_reg, slot_idx);
    acc = param_probe_cfg_get(0U, 0x4U, frame_bp - 0x54, 0x1130U);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = trig_lvl_dispatch_2(0U, 0U, 0U, 0U, 0U);
    fp_scale = (fp_val);
    if ((int16_t)(rec_off) > (int16_t)(0xFFFFU)) { goto L_0588; }
    rec_off = (uint16_t)(0x0U);
L_0588:;
    acc = param_probe_cfg_get(0U, 0x3U, frame_bp - 0x64, 0x1130U);
    fp_acc = (double)(int16_t)(rec_off);
    fp_acc = ((double)(int16_t)(rec_off) * fp_offset);
    fp_acc = (fp_acc + fp_scale);
    fp_min = (fp_acc);
    acc = param_inst_master_get(0U, 0xCU, frame_bp - 0x6e, 0x1130U);
    if ((chan_idx) == (0x0U)) { goto L_0600; }
    if ((chan_idx) != (0x1U)) { goto L_05d4; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x1530)));
    goto L_05da;
L_05d4:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x1538)));
L_05da:;
    fp_max = (fp_acc);
    acc = param_probe_cfg_get(acc, 0x1U, frame_bp - 0x7e, 0x1130U);
    fp_acc = fp_max;
    fp_acc = (fp_max * fp_delta);
    fp_acc = (fp_acc + fp_min);
    fp_min = (fp_acc);
L_0600:;
    fp_acc = fp_min;
    acc = rom_fpu_check_exception(0U);
    acc = trig_lvl_fpu_compare_2(0U, 0U, 0U, 0U);
    fp_min = (fp_min);
    fp_acc = fp_min;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg), (fp_min));
    acc = (uint16_t)((acc) - (acc));
L_0621:;
    return acc;
}

/* ============================================================================
 * A55E:0627 (phys 0xA5C07..0xA5ECC, size=710B)
 * Vertical/horizontal scale engine (Class 33): ipc_send (80287 FPU)
 * ============================================================================ */
uint16_t scale_eng_ipc_send_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    uint16_t attr_val = 0U;
    uint16_t buf_len = 0U;
    uint16_t cfg_word = 0U;
    uint16_t chan_idx = 0U;
    uint16_t chk_val = 0U;
    uint16_t col_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t delta_val = 0U;
    uint16_t dst_idx = 0U;
    uint16_t entry_id = 0U;
    uint16_t err_code = 0U;
    uint16_t flags = 0U;
    double fp_min = 0.0;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t hdr_word = 0U;
    uint16_t mask_bits = 0U;
    uint16_t mode_val = 0U;
    uint16_t offset_val = 0U;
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
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA55EU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)attr_val; (void)buf_len; (void)cfg_word; (void)chan_idx; (void)chk_val; (void)col_idx; (void)cur_val; (void)delta_val; (void)dst_idx; (void)entry_id; (void)err_code; (void)flags; (void)hdr_word; (void)mask_bits; (void)mode_val; (void)range_hi; (void)range_lo; (void)rec_off; (void)rec_seg; (void)row_idx; (void)slot_idx; (void)src_idx; (void)status; (void)step_cnt; (void)tag_val; (void)tmp_val; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = trig_hw_process_3(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0646; }
    acc = rom_fatal_trap(0U);
L_0646:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)));
    if ((acc) == (0x1U)) { goto L_0654; }
    goto L_071f;
L_0654:;
    tmp_val = (uint16_t)(0x15U);
    acc = (uint16_t)(buf_seg);
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(sample_cnt);
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(scale_idx);
    status = (uint16_t)(acc);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 8, 0x1130U, 0x8U, 0x1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    acc = rom_fpu_check_exception(0U);
    acc = trig_lvl_fpu_compare_2(0U, 0U, 0U, 0U);
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg))));
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = trig_lvl_dispatch_2(0x1U, 0U, 0U, 0U, 0U);
    fp_val = (fp_val);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x1540)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x1540))) * fp_val);
    fp_val = (fp_acc);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F7CB_0009(2U, frame_bp - 0x52, 0x1130U);
    attr_val = (uint16_t)(0x1CU);
    acc = (uint16_t)(buf_seg);
    step_cnt = (uint16_t)(acc);
    acc = rom_memcpy_ds(5U, frame_bp - 0x10, 0x1130U, frame_bp - 0x52, 0x1130U, 0x8U);
    if ((mem_rd16(0xA85CU, 0x0872U)) == (0x0U)) { goto L_0710; }
    acc = probe_cfg_eval_3(frame_bp - 0x10, 0x1130U);
L_0710:;
    acc = (uint16_t)(frame_bp - 0x14);
    goto L_089c;
L_071f:;
    range_lo = (uint16_t)(0x16U);
    acc = (uint16_t)(buf_seg);
    mode_val = (uint16_t)(acc);
    acc = (uint16_t)(sample_cnt);
    chan_idx = (uint16_t)(acc);
    acc = (uint16_t)(scale_idx);
    rec_seg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    if ((acc) != (0x1U)) { goto L_0748; }
    rec_off = (uint16_t)(0x1U);
    goto L_074d;
L_0748:;
    rec_off = (uint16_t)(0x0U);
L_074d:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a))) != (0x0U)) { goto L_075d; }
    flags = (uint16_t)(0x1U);
    goto L_0762;
L_075d:;
    flags = (uint16_t)(0x0U);
L_0762:;
    acc = scale_eng_fpu_scale(wfm_id, buf_off, frame_bp - 0x24, 0x1130U);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x24, 0x1130U, 0x10U, 0x1U);
    acc = (uint16_t)(buf_seg);
    err_code = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc))) != (0x0U)) { goto L_07a4; }
    range_hi = (uint16_t)(0x1U);
    goto L_07a9;
L_07a4:;
    range_hi = (uint16_t)(0xFFFFU);
L_07a9:;
    entry_id = (uint16_t)(0x18U);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x2a, 0x1130U, 0x6U, 0x1U);
    acc = (uint16_t)(buf_seg);
    mask_bits = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    if ((acc) != (0x1U)) { goto L_0814; }
    fp_acc = (double)(int16_t)(mem_rd16(0xA55EU, (uint16_t)(0x1522)));
    fp_min = ((double)(int16_t)(mem_rd16(0xA55EU, (uint16_t)(0x1522))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xe)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xe))) - mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x151a))));
    fp_offset = (fp_acc);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x1512)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x1512))) - mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x151a))));
    fp_scale = (fp_acc);
    fp_acc = (double)(int16_t)(mem_rd16(0xA55EU, (uint16_t)(0x1510)));
    fp_acc = ((double)(int16_t)(mem_rd16(0xA55EU, (uint16_t)(0x1510))) / fp_scale);
    fp_acc = (fp_acc * fp_offset);
    fp_acc = (fp_acc + fp_min);
    goto L_0821;
L_0814:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xe)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xe))) * mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x154c))));
L_0821:;
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F7CB_002F(0U);
    cfg_word = (uint16_t)(acc);
    src_idx = (uint16_t)(0x17U);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x30, 0x1130U, 0x6U, 0x1U);
    acc = (uint16_t)(buf_seg);
    row_idx = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x16)));
    dst_idx = (uint16_t)(acc);
    col_idx = (uint16_t)(0x19U);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x36, 0x1130U, 0x6U, 0x1U);
    acc = (uint16_t)(buf_seg);
    hdr_word = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1c)));
    tag_val = (uint16_t)(acc);
    buf_len = (uint16_t)(0x1AU);
    acc = (uint16_t)(frame_bp - 0x3c);
L_089c:;
    acc = rom_ipc_send(2U, 0xF00DU, acc);
    acc = param_trace_base_get(buf_seg, 0x5U, frame_bp - 0x42, 0x1130U);
    if ((offset_val) == (0x0U)) { goto L_08e7; }
    delta_val = (uint16_t)(0x20U);
    acc = (uint16_t)(buf_seg);
    chk_val = (uint16_t)(acc);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x40, 0x1130U, 0x4U, 0x1U);
L_08e7:;
    return acc;
}

/* ============================================================================
 * A55E:08ED (phys 0xA5ECD..0xA5F4A, size=126B)
 * Vertical/horizontal scale engine (Class 33): ipc_send
 * ============================================================================ */
uint16_t scale_eng_ipc_send_4(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)wfm_id; (void)status;
    status = (uint16_t)(0x0U);
L_08fa:;
    acc = math_dep_find_stream(0x7U, frame_bp + 0xa, 0x1130U, frame_bp - 2, 0x1130U);
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_0965; }
    acc = param_math_dep_get(slot_idx, 0x1U, frame_bp - 6, 0x1130U);
    if ((cur_val) != (0x0U)) { goto L_08fa; }
    acc = (uint16_t)(buf_off);
    acc = (uint16_t)((acc) + (0x2U));
    acc = param_math_dep_get(slot_idx, 0x2U, acc, buf_seg);
    acc = rom_ipc_send(5U, 0xF00DU, buf_off, buf_seg, sample_cnt, 0x1U);
    goto L_08fa;
L_0965:;
    return acc;
}

/* ============================================================================
 * A55E:096B (phys 0xA5F4B..0xA61C8, size=638B)
 * Parameter DB Class 33 (scale_engine) GET handler
 * ============================================================================ */
uint16_t param_scale_engine_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t cur_val = 0U;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA55EU, ext_seg = 0xA55EU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)val_off; (void)val_seg; (void)cur_val; (void)slot_idx; (void)fp_tmp;
    acc = scale_eng_copy_buf(attr_id, frame_bp - 0x38, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x38);
    data_reg = (uint16_t)(0x1130U);
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(data_reg);
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x1AU)) { goto L_0999; }
    goto L_0be3;
L_0999:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_09d8;
    case 1U: goto L_0a14;
    case 2U: goto L_0a05;
    case 3U: goto L_0a20;
    case 4U: goto L_0a2c;
    case 5U: goto L_0a54;
    case 6U: goto L_0a60;
    case 7U: goto L_0a6c;
    case 8U: goto L_0a78;
    case 9U: goto L_0a91;
    case 10U: goto L_0aa7;
    case 11U: goto L_0abd;
    case 12U: goto L_0a84;
    case 13U: goto L_0b4d;
    case 14U: goto L_0ba3;
    case 15U: goto L_0bca;
    case 16U: goto L_0bd3;
    case 17U: goto L_0bca;
    case 18U: goto L_0bdc;
    case 19U: goto L_0be3;
    case 20U: goto L_09e7;
    case 21U: goto L_0a35;
    case 22U: goto L_0a9b;
    case 23U: goto L_0ab1;
    case 24U: goto L_0b01;
    case 25U: goto L_0bbf;
    case 26U: goto L_0b77;
    default: break;
    }
L_09d8:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
L_09de:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg), (fp_acc));
    goto L_0be3;
L_09e7:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    acc = rom_fpu_check_exception(0U);
    acc = cal_scale_fpu_calc_4(0U, 0U, 0U, 0U);
    goto L_09de;
L_0a05:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xa)));
L_0a0f:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_0be3;
L_0a14:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 8)));
    goto L_0a0f;
L_0a20:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xc)));
    goto L_0a0f;
L_0a2c:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
L_0a2f:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xe)));
    goto L_09de;
L_0a35:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18))) == (0x0U)) { goto L_0a2f; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xe)));
L_0a45:;
    acc = rom_fpu_check_exception(0U);
    acc = cal_scale_fpu_scale_10(0U, 0U, 0U, 0U, 0U);
L_0a4f:;
    goto L_09de;
L_0a54:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x16)));
    goto L_0a0f;
L_0a60:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x18)));
    goto L_0a0f;
L_0a6c:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x1a)));
    goto L_0a0f;
L_0a78:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x1c)));
    goto L_0a0f;
L_0a84:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x36)));
    goto L_0a0f;
L_0a91:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x1e)));
    goto L_09de;
L_0a9b:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x1e)));
    goto L_0a45;
L_0aa7:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x26)));
    goto L_09de;
L_0ab1:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x26)));
    goto L_0a45;
L_0abd:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    if ((acc) != (0x1U)) { goto L_0ace; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xe)));
    goto L_0afb;
L_0ace:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x1e)));
    fp_scale = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x1e))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xe)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xe))));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x26)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x26))) - mem_fpu_rd64_bits(mem_rd64(ext_seg, (uint16_t)(src_reg + 0x1e))));
    fp_acc = (fp_acc * fp_val);
    fp_acc = (fp_acc / mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x1554))));
    fp_acc = (fp_acc + fp_scale);
L_0afb:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg), (fp_acc));
L_0b01:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    if ((acc) != (0x1U)) { goto L_0b12; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xe)));
    goto L_0b3f;
L_0b12:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x1e)));
    fp_offset = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x1e))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xe)));
    fp_scale = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xe))));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x26)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x26))) - mem_fpu_rd64_bits(mem_rd64(ext_seg, (uint16_t)(src_reg + 0x1e))));
    fp_acc = (fp_acc * fp_scale);
    fp_acc = (fp_acc / mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x1554))));
    fp_acc = (fp_acc + fp_offset);
L_0b3f:;
    fp_val = (fp_acc);
    fp_acc = fp_val;
    goto L_0a45;
L_0b4d:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    if ((acc) != (0x1U)) { goto L_0b6e; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x151a)));
L_0b5e:;
    acc = rom_fpu_check_exception(0U);
    acc = vertical_cfg_fpu_scale_4(attr_id, 0U, 0U, 0U, 0U);
    goto L_0a4f;
L_0b6e:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x155c)));
    goto L_09de;
L_0b77:;
    acc = (uint16_t)(0xDU);
L_0b80:;
    acc = param_scale_engine_get(attr_id, acc, 0U, 0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    if ((acc) != (0x1U)) { goto L_0be3; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    goto L_0a45;
L_0ba3:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    if ((acc) != (0x1U)) { goto L_0bb6; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x1512)));
    goto L_0b5e;
L_0bb6:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x1564)));
    goto L_09de;
L_0bbf:;
    acc = (uint16_t)(0xEU);
    goto L_0b80;
L_0bca:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x1U));
    goto L_0be3;
L_0bd3:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0xFU));
    goto L_0be3;
L_0bdc:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x7U));
L_0be3:;
    return acc;
}

/* ============================================================================
 * A55E:0BE9 (phys 0xA61C9..0xA6A25, size=2141B)
 * Parameter DB Class 33 (scale_engine) SET handler
 * ============================================================================ */
uint16_t param_scale_engine_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t attr_val = 0U;
    uint16_t buf_len = 0U;
    uint16_t cfg_word = 0U;
    uint16_t chan_idx = 0U;
    uint16_t chk_val = 0U;
    uint16_t col_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t delta_val = 0U;
    uint16_t dst_idx = 0U;
    uint16_t entry_id = 0U;
    uint16_t err_code = 0U;
    double fp_min = 0.0;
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
    uint16_t step_cnt = 0U;
    uint16_t tag_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA55EU, ext_seg = 0xA55EU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)val_off; (void)val_seg; (void)buf_len; (void)cfg_word; (void)chan_idx; (void)chk_val; (void)col_idx; (void)delta_val; (void)dst_idx; (void)entry_id; (void)err_code; (void)hdr_word; (void)mask_bits; (void)mode_val; (void)range_hi; (void)range_lo; (void)rec_off; (void)rec_seg; (void)row_idx; (void)src_idx; (void)tag_val; (void)fp_tmp;
    acc = scale_eng_copy_buf(attr_id, frame_bp - 0x38, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x38);
    data_reg = (uint16_t)(0x1130U);
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(data_reg);
    if ((obj_id) == (0x0U)) { goto L_0c21; }
    acc = wfm_router_process_2(attr_id);
    limit_val = (uint16_t)(acc);
L_0c21:;
    acc = param_trace_base_get(limit_val, 0x3U, frame_bp - 0x50, 0x1130U);
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x13U)) { goto L_0c40; }
    goto L_1440;
L_0c40:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0cb1;
    case 1U: goto L_12a2;
    case 2U: goto L_1238;
    case 3U: goto L_12b1;
    case 4U: goto L_130f;
    case 5U: goto L_1380;
    case 6U: goto L_0dfc;
    case 7U: goto L_1075;
    case 8U: goto L_13d2;
    case 9U: goto L_1104;
    case 10U: goto L_11b4;
    case 11U: goto L_1440;
    case 12U: goto L_1425;
    case 13U: goto L_1440;
    case 14U: goto L_1440;
    case 15U: goto L_1440;
    case 16U: goto L_1440;
    case 17U: goto L_1440;
    case 18U: goto L_1440;
    case 19U: goto L_0c71;
    default: break;
    }
L_0c71:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    if ((mem_rd16(0x2659U, 0x0048U)) != (0x0U)) { goto L_0ca8; }
    if ((int16_t)(attr_id) >= (int16_t)(0x8U)) { goto L_0ca8; }
    src_reg = (uint16_t)(attr_id);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    src_reg = (uint16_t)(((uint16_t)(src_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    src_reg = (uint16_t)((src_reg) + (mem_rd16(0xA55EU, (uint16_t)(0x1570))));
    ext_seg = (uint16_t)(mem_rd16(0xA55EU, (uint16_t)(0x1572)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    mem_fpu_wr64(ext_seg, (uint16_t)(src_reg), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
L_0ca8:;
    goto L_1435;
L_0cb1:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    if ((mem_rd16(0x2659U, 0x0048U)) != (0x0U)) { goto L_0ce8; }
    if ((int16_t)(attr_id) >= (int16_t)(0x8U)) { goto L_0ce8; }
    src_reg = (uint16_t)(attr_id);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    src_reg = (uint16_t)(((uint16_t)(src_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    src_reg = (uint16_t)((src_reg) + (mem_rd16(0xA55EU, (uint16_t)(0x1570))));
    ext_seg = (uint16_t)(mem_rd16(0xA55EU, (uint16_t)(0x1572)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    mem_fpu_wr64(ext_seg, (uint16_t)(src_reg), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
L_0ce8:;
    acc = scale_eng_copy_buf_2(attr_id, cur_val, slot_idx);
    if ((int16_t)(attr_id) < (int16_t)(0x8U)) { goto L_0d02; }
    goto L_1440;
L_0d02:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    acc = rom_fpu_check_exception(0U);
    acc = trig_lvl_dispatch_2(0x1U, 0U, 0U, 0U, 0U);
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg))));
    acc = param_cursor_cfg_set(attr_id, 0x1DU, frame_bp - 0x4c, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)));
    if ((acc) == (0x1U)) { goto L_0d47; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)));
    if ((acc) == (0x1U)) { goto L_0d47; }
    goto L_0de9;
L_0d47:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x1540)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x1540))) * fp_val);
    fp_val = (fp_acc);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F7CB_0009(2U, frame_bp - 0x44, 0x1130U);
    acc = rom_memcpy_ds(5U, frame_bp - 0x5a, 0x1130U, frame_bp - 0x44, 0x1130U, 0x8U);
    rec_off = (uint16_t)(0x1CU);
    acc = call_bank1_api(0xD035U, 0x0000U, 0U, 0U, 0U, 0U); /* tbc_stop_and_sync */
    attr_val = (uint16_t)(acc);
    if ((mem_rd16(0xA85CU, 0x0872U)) == (0x0U)) { goto L_0da5; }
    acc = probe_cfg_eval_3(frame_bp - 0x5a, 0x1130U);
L_0da5:;
    acc = scale_eng_ipc_send_4(attr_id, frame_bp - 0x5e, 0x1130U, 0xCU);
    acc = ui_panel_process_2();
    acc = trace_desc_coord_3(0x1U);
    if ((attr_val) != (0x1U)) { goto L_0dd5; }
    attr_val = (uint16_t)(0x2U);
L_0dd5:;
    acc = param_timebase_set(0U, 0xDU, frame_bp - 0x52, 0x1130U);
L_0de9:;
    acc = trig_ext_fpu_scale(attr_id);
    acc = ui_refresh_all_secondary();
    goto L_1440;
L_0dfc:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (mem_rd16(ext_seg, (uint16_t)(src_reg + 0x18)))) { goto L_0e0d; }
    goto L_0f2e;
L_0e0d:;
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg))) != (0x0U)) { goto L_0e7d; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    if ((acc) != (0x1U)) { goto L_0e7d; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x26)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x26))) - mem_fpu_rd64_bits(mem_rd64(ext_seg, (uint16_t)(src_reg + 0x1e))));
    fp_scale = (fp_acc);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xe)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xe))) - mem_fpu_rd64_bits(mem_rd64(ext_seg, (uint16_t)(src_reg + 0x1e))));
    fp_acc = (fp_acc * mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x1554))));
    fp_acc = (fp_acc / fp_scale);
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0xe), (fp_acc));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xe)));
    cmp_lhs = ((mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xe)))) < (mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x155c))))) ? 0U : (((mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xe)))) > (mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x155c))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_0e5d; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x155c)));
    goto L_0f27;
L_0e5d:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xe)));
    cmp_lhs = ((mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xe)))) < (mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x1564))))) ? 0U : (((mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xe)))) > (mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x1564))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) > (uint16_t)(cmp_rhs)) { goto L_0e74; }
    goto L_0f2e;
L_0e74:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x1564)));
    goto L_0f27;
L_0e7d:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) == (0x1U)) { goto L_0e8a; }
    goto L_0f2e;
L_0e8a:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18))) == (0x0U)) { goto L_0e96; }
    goto L_0f2e;
L_0e96:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x26)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x26))) - mem_fpu_rd64_bits(mem_rd64(ext_seg, (uint16_t)(src_reg + 0x1e))));
    fp_min = (fp_acc);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xe)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xe))) / mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x1554))));
    fp_acc = (fp_acc * fp_min);
    fp_acc = (fp_acc + mem_fpu_rd64_bits(mem_rd64(ext_seg, (uint16_t)(src_reg + 0x1e))));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0xe), (fp_acc));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x151a)));
    acc = rom_fpu_check_exception(0U);
    acc = vertical_cfg_fpu_scale_4(attr_id, 0U, 0U, 0U, 0U);
    fp_scale = (mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x151a))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x1512)));
    acc = rom_fpu_check_exception(0U);
    acc = vertical_cfg_fpu_scale_4(attr_id, 0U, 0U, 0U, 0U);
    fp_offset = (mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x1512))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xe)));
    cmp_lhs = ((mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xe)))) < (fp_scale)) ? 0U : (((mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xe)))) > (fp_scale)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_0f0f; }
    fp_acc = fp_scale;
    goto L_0f27;
L_0f0f:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xe)));
    cmp_lhs = ((mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xe)))) < (fp_offset)) ? 0U : (((mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xe)))) > (fp_offset)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_0f2e; }
    fp_acc = fp_offset;
L_0f27:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0xe), (fp_acc));
L_0f2e:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x18), (uint16_t)(acc));
    acc = scale_eng_copy_buf_2(attr_id, dst_reg, slot_idx);
    if ((int16_t)(attr_id) < (int16_t)(0x8U)) { goto L_0f52; }
    goto L_1440;
L_0f52:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa))) == (0x0U)) { goto L_0f5e; }
    goto L_104c;
L_0f5e:;
    err_code = (uint16_t)(0x16U);
    acc = (uint16_t)(limit_val);
    range_hi = (uint16_t)(acc);
    acc = (uint16_t)(step_cnt);
    range_lo = (uint16_t)(acc);
    acc = (uint16_t)(limit_val);
    mode_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    if ((acc) != (0x1U)) { goto L_0f84; }
    chan_idx = (uint16_t)(0x1U);
    goto L_0f89;
L_0f84:;
    chan_idx = (uint16_t)(0x0U);
L_0f89:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a))) != (0x0U)) { goto L_0f99; }
    rec_seg = (uint16_t)(0x1U);
    goto L_0f9e;
L_0f99:;
    rec_seg = (uint16_t)(0x0U);
L_0f9e:;
    acc = scale_eng_fpu_scale(cur_val, slot_idx, frame_bp - 0x6e, 0x1130U);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x6e, 0x1130U, 0x10U, 0x1U);
    acc = (uint16_t)(limit_val);
    dst_idx = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    if ((acc) == (0x1U)) { goto L_0fde; }
    goto L_1370;
L_0fde:;
    fp_acc = (double)(int16_t)(mem_rd16(0xA55EU, (uint16_t)(0x1522)));
    fp_min = ((double)(int16_t)(mem_rd16(0xA55EU, (uint16_t)(0x1522))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xe)));
L_0fed:;
    fp_acc = (fp_acc - mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x151a))));
    fp_offset = (fp_acc);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x1512)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x1512))) - mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x151a))));
    fp_scale = (fp_acc);
    fp_acc = (double)(int16_t)(mem_rd16(0xA55EU, (uint16_t)(0x1510)));
    fp_acc = ((double)(int16_t)(mem_rd16(0xA55EU, (uint16_t)(0x1510))) / fp_scale);
    fp_acc = (fp_acc * fp_offset);
    fp_acc = (fp_acc + fp_min);
L_101e:;
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F7CB_002F(0U);
    src_idx = (uint16_t)(acc);
    row_idx = (uint16_t)(0x17U);
    acc = (uint16_t)(frame_bp - 0x7a);
L_103f:;
    acc = rom_ipc_send(2U, 0xF00DU, acc);
L_1049:;
L_104c:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa))) == (0x0U)) { goto L_1058; }
    goto L_1440;
L_1058:;
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a))) == (0x0U)) { goto L_1061; }
    goto L_1440;
L_1061:;
    acc = ui_panel_process_2();
    acc = trace_desc_coord_3(0x1U);
    goto L_1440;
L_1075:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1a), (uint16_t)(acc));
    acc = scale_eng_copy_buf_2(attr_id, dst_reg, slot_idx);
    if ((int16_t)(attr_id) < (int16_t)(0x8U)) { goto L_1099; }
    goto L_1440;
L_1099:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa))) != (0x0U)) { goto L_104c; }
    err_code = (uint16_t)(0x16U);
    acc = (uint16_t)(limit_val);
    range_hi = (uint16_t)(acc);
    acc = (uint16_t)(step_cnt);
    range_lo = (uint16_t)(acc);
    acc = (uint16_t)(limit_val);
    mode_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    if ((acc) != (0x1U)) { goto L_10c8; }
    chan_idx = (uint16_t)(0x1U);
    goto L_10cd;
L_10c8:;
    chan_idx = (uint16_t)(0x0U);
L_10cd:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a))) != (0x0U)) { goto L_10dd; }
    rec_seg = (uint16_t)(0x1U);
    goto L_10e2;
L_10dd:;
    rec_seg = (uint16_t)(0x0U);
L_10e2:;
    acc = scale_eng_fpu_scale(cur_val, slot_idx, frame_bp - 0x6e, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x6e);
    goto L_103f;
L_1104:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x1e), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    acc = scale_eng_copy_buf_2(attr_id, dst_reg, slot_idx);
    if ((int16_t)(attr_id) < (int16_t)(0x8U)) { goto L_1129; }
    goto L_1440;
L_1129:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa))) == (0x0U)) { goto L_1135; }
    goto L_1440;
L_1135:;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)));
    if ((acc) == (0x1U)) { goto L_1140; }
    goto L_1440;
L_1140:;
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18))) == (0x0U)) { goto L_1149; }
    goto L_1440;
L_1149:;
    err_code = (uint16_t)(0x16U);
    acc = (uint16_t)(limit_val);
    range_hi = (uint16_t)(acc);
    acc = (uint16_t)(step_cnt);
    range_lo = (uint16_t)(acc);
    acc = (uint16_t)(limit_val);
    mode_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    if ((acc) != (0x1U)) { goto L_116f; }
    chan_idx = (uint16_t)(0x1U);
    goto L_1174;
L_116f:;
    chan_idx = (uint16_t)(0x0U);
L_1174:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a))) == (0x0U)) { goto L_1180; }
    goto L_1230;
L_1180:;
    rec_seg = (uint16_t)(0x1U);
L_1185:;
    acc = scale_eng_fpu_scale(cur_val, slot_idx, frame_bp - 0x6e, 0x1130U);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x6e, 0x1130U, 0x10U, 0x1U);
    goto L_1440;
L_11b4:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x26), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    acc = scale_eng_copy_buf_2(attr_id, dst_reg, slot_idx);
    if ((int16_t)(attr_id) < (int16_t)(0x8U)) { goto L_11d9; }
    goto L_1440;
L_11d9:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa))) == (0x0U)) { goto L_11e5; }
    goto L_1440;
L_11e5:;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)));
    if ((acc) == (0x1U)) { goto L_11f0; }
    goto L_1440;
L_11f0:;
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18))) == (0x0U)) { goto L_11f9; }
    goto L_1440;
L_11f9:;
    err_code = (uint16_t)(0x16U);
    acc = (uint16_t)(limit_val);
    range_hi = (uint16_t)(acc);
    acc = (uint16_t)(step_cnt);
    range_lo = (uint16_t)(acc);
    acc = (uint16_t)(limit_val);
    mode_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    if ((acc) != (0x1U)) { goto L_121f; }
    chan_idx = (uint16_t)(0x1U);
    goto L_1224;
L_121f:;
    chan_idx = (uint16_t)(0x0U);
L_1224:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a))) != (0x0U)) { goto L_1230; }
    goto L_1180;
L_1230:;
    rec_seg = (uint16_t)(0x0U);
    goto L_1185;
L_1238:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (mem_rd16(ext_seg, (uint16_t)(src_reg + 0xa)))) { goto L_1249; }
    goto L_1440;
L_1249:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(acc));
    if ((acc) != (0x1U)) { goto L_125f; }
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x36), (uint16_t)(0xFFFFU));
L_125f:;
    acc = scale_eng_copy_buf_2(attr_id, cur_val, slot_idx);
    if ((int16_t)(attr_id) < (int16_t)(0x8U)) { goto L_1279; }
    goto L_104c;
L_1279:;
    acc = trig_hw_process_3(attr_id);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_128b; }
    goto L_104c;
L_128b:;
    acc = scale_eng_ipc_send_3(cur_val, slot_idx, limit_val, step_cnt, limit_val);
    goto L_1049;
L_12a2:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(acc));
    goto L_1431;
L_12b1:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(acc));
    acc = scale_eng_copy_buf_2(attr_id, dst_reg, slot_idx);
    if ((int16_t)(attr_id) < (int16_t)(0x8U)) { goto L_12d5; }
    goto L_1440;
L_12d5:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa))) == (0x0U)) { goto L_12e1; }
    goto L_104c;
L_12e1:;
    acc = (uint16_t)(limit_val);
    cfg_word = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg))) != (0x0U)) { goto L_12f6; }
    entry_id = (uint16_t)(0x1U);
    goto L_12fb;
L_12f6:;
    entry_id = (uint16_t)(0xFFFFU);
L_12fb:;
    mask_bits = (uint16_t)(0x18U);
    acc = (uint16_t)(frame_bp - 0x74);
    goto L_103f;
L_130f:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0xe), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    acc = scale_eng_copy_buf_2(attr_id, dst_reg, slot_idx);
    if ((int16_t)(attr_id) < (int16_t)(0x8U)) { goto L_1334; }
    goto L_1440;
L_1334:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa))) == (0x0U)) { goto L_1340; }
    goto L_104c;
L_1340:;
    acc = (uint16_t)(limit_val);
    dst_idx = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    if ((acc) != (0x1U)) { goto L_1370; }
    fp_acc = (double)(int16_t)(mem_rd16(0xA55EU, (uint16_t)(0x1522)));
    fp_min = ((double)(int16_t)(mem_rd16(0xA55EU, (uint16_t)(0x1522))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xe)));
    acc = rom_fpu_check_exception(0U);
    acc = vertical_cfg_fpu_scale_5(attr_id, 0U, 0U, 0U, 0U);
    goto L_0fed;
L_1370:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xe)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xe))) * mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x154c))));
    goto L_101e;
L_1380:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x16), (uint16_t)(acc));
    acc = scale_eng_copy_buf_2(attr_id, dst_reg, slot_idx);
    if ((int16_t)(attr_id) < (int16_t)(0x8U)) { goto L_13a4; }
    goto L_1440;
L_13a4:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa))) == (0x0U)) { goto L_13b0; }
    goto L_104c;
L_13b0:;
    acc = (uint16_t)(limit_val);
    tag_val = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    col_idx = (uint16_t)(acc);
    hdr_word = (uint16_t)(0x19U);
    acc = (uint16_t)(frame_bp - 0x80);
    goto L_103f;
L_13d2:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1c), (uint16_t)(acc));
    acc = scale_eng_copy_buf_2(attr_id, dst_reg, slot_idx);
    if ((int16_t)(attr_id) >= (int16_t)(0x8U)) { goto L_1440; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa))) == (0x0U)) { goto L_13ff; }
    goto L_104c;
L_13ff:;
    acc = (uint16_t)(limit_val);
    chk_val = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    buf_len = (uint16_t)(acc);
    delta_val = (uint16_t)(0x1AU);
    acc = (uint16_t)(frame_bp - 0x86);
    goto L_103f;
L_1425:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3c) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x36), (uint16_t)(acc));
L_1431:;
L_1435:;
    acc = scale_eng_copy_buf_2(attr_id, 0U, 0U);
L_1440:;
    return acc;
}

/* ============================================================================
 * A55E:1446 (phys 0xA6A26..0xA6A8F, size=106B)
 * Commit pending scale engine vertical/horizontal changes
 * ============================================================================ */
uint16_t scale_engine_commit_impl(uint16_t wfm_id)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA55EU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)slot_idx; (void)status; (void)fp_acc; (void)fp_tmp;
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA55EU, (uint16_t)(0x150a))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xA55EU, (uint16_t)(0x1506))));
    data_reg = (uint16_t)(mem_rd16(0xA55EU, (uint16_t)(0x1508)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(0x1U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(0x0U));
    fp_acc = (double)(int16_t)(mem_rd16(0xA55EU, (uint16_t)(0x1574)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0xe), ((double)(int16_t)(mem_rd16(0xA55EU, (uint16_t)(0x1574)))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x16), (uint16_t)(0x1U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x18), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1a), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1c), (uint16_t)(0x3U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x151a)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x1e), (mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x151a)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x1512)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x26), (mem_fpu_rd64_bits(mem_rd64(0xA55EU, (uint16_t)(0x1512)))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x36), (uint16_t)(0xFFFFU));
    return acc;
}

/* ============================================================================
 * A55E:14B0 (phys 0xA6A90..0xA6AAF, size=32B)
 * Vertical/horizontal scale engine (Class 33): set_state
 * ============================================================================ */
uint16_t scale_eng_set_state(void)
{
    uint16_t acc = 0U;
    acc = rom_ipc_queue_create_b(2U, 0x49U, 0x1U);
    mem_wr16(0x2654U, 0x0000U, (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * A55E:14D0 (phys 0xA6AB0..0xA6AE5, size=54B)
 * Initialize vertical/horizontal scale lookup tables
 * ============================================================================ */
void scale_table_init(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U;
    (void)acc;
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x2654U, 0x0000U));
    status = (uint16_t)(0x0U);
L_14ea:;
    if ((int16_t)(status) >= (int16_t)(0x8U)) { goto L_1500; }
    acc = scale_engine_commit_impl(status);
    status = (uint16_t)((status) + 1U);
    goto L_14ea;
L_1500:;
    return;
}

/* ============================================================================
 * A6B6:0000 (phys 0xA6B60..0xA6D32, size=467B)
 * Parameter DB Class 28 (inst_master) GET handler
 * ============================================================================ */
uint16_t param_inst_master_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA6B6U, ext_seg = 0xA6B6U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)attr_id; (void)val_off; (void)val_seg; (void)fp_tmp;
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x2FU)) { goto L_0013; }
    goto L_01cd;
L_0013:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_007c;
    case 1U: goto L_0084;
    case 2U: goto L_01cd;
    case 3U: goto L_00ac;
    case 4U: goto L_00ac;
    case 5U: goto L_00ac;
    case 6U: goto L_00ac;
    case 7U: goto L_00ac;
    case 8U: goto L_00ac;
    case 9U: goto L_00ac;
    case 10U: goto L_00ac;
    case 11U: goto L_00c7;
    case 12U: goto L_00cf;
    case 13U: goto L_011f;
    case 14U: goto L_0107;
    case 15U: goto L_00d7;
    case 16U: goto L_00df;
    case 17U: goto L_00e7;
    case 18U: goto L_00ef;
    case 19U: goto L_00f7;
    case 20U: goto L_00ff;
    case 21U: goto L_010f;
    case 22U: goto L_0117;
    case 23U: goto L_0147;
    case 24U: goto L_014e;
    case 25U: goto L_015c;
    case 26U: goto L_0163;
    case 27U: goto L_0155;
    case 28U: goto L_016a;
    case 29U: goto L_017e;
    case 31U: goto L_0127;
    case 32U: goto L_0127;
    case 33U: goto L_0127;
    case 34U: goto L_0127;
    case 35U: goto L_0127;
    case 36U: goto L_0127;
    case 37U: goto L_009c;
    case 38U: goto L_008c;
    case 39U: goto L_01cd;
    case 43U: goto L_01a4;
    case 44U: goto L_01ab;
    case 45U: goto L_01b2;
    case 46U: goto L_01b9;
    case 47U: goto L_01c0;
    default: break;
    }
L_007c:;
    src_reg = (uint16_t)(0x0142U);
    ext_seg = 0x3C00U;
    goto L_01c5;
L_0084:;
    src_reg = (uint16_t)(0x0144U);
    ext_seg = 0x3C00U;
    goto L_01c5;
L_008c:;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0146U));
    acc = (uint16_t)((acc) & (0xFU));
L_0096:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    goto L_01cb;
L_009c:;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0146U));
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x4U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) >> (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    acc = (uint16_t)((acc) & (0x7U));
    goto L_0096;
L_00ac:;
    acc = (uint16_t)(obj_id);
    acc = (uint16_t)((acc) - (0x3U));
    status = (uint16_t)(acc);
    src_reg = (uint16_t)(status);
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)((src_reg) + (mem_rd16(0xA6B6U, (uint16_t)(0xc14))));
    ext_seg = (uint16_t)(mem_rd16(0xA6B6U, (uint16_t)(0xc16)));
    goto L_01c5;
L_00c7:;
    src_reg = (uint16_t)(0x0158U);
    ext_seg = 0x3C00U;
    goto L_01c5;
L_00cf:;
    src_reg = (uint16_t)(0x015AU);
    ext_seg = 0x3C00U;
    goto L_01c5;
L_00d7:;
    src_reg = (uint16_t)(0x0160U);
    ext_seg = 0x3C00U;
    goto L_01c5;
L_00df:;
    src_reg = (uint16_t)(0x0162U);
    ext_seg = 0x3C00U;
    goto L_01c5;
L_00e7:;
    src_reg = (uint16_t)(0x0164U);
    ext_seg = 0x3C00U;
    goto L_01c5;
L_00ef:;
    src_reg = (uint16_t)(0x0166U);
    ext_seg = 0x3C00U;
    goto L_01c5;
L_00f7:;
    src_reg = (uint16_t)(0x0168U);
    ext_seg = 0x3C00U;
    goto L_01c5;
L_00ff:;
    src_reg = (uint16_t)(0x016AU);
    ext_seg = 0x3C00U;
    goto L_01c5;
L_0107:;
    src_reg = (uint16_t)(0x015EU);
    ext_seg = 0x3C00U;
    goto L_01c5;
L_010f:;
    src_reg = (uint16_t)(0x016CU);
    ext_seg = 0x3C00U;
    goto L_01c5;
L_0117:;
    src_reg = (uint16_t)(0x016EU);
    ext_seg = 0x3C00U;
    goto L_01c5;
L_011f:;
    src_reg = (uint16_t)(0x015CU);
    ext_seg = 0x3C00U;
    goto L_01c5;
L_0127:;
    acc = wfm_fpu_dispatch_7(mem_rd16(0x3C00U, 0x0158U), obj_id, frame_bp - 4, 0x1130U);
L_013e:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (fp_acc));
    goto L_01cd;
L_0147:;
    src_reg = (uint16_t)(0x0170U);
    ext_seg = 0x3C00U;
    goto L_01c5;
L_014e:;
    src_reg = (uint16_t)(0x0172U);
    ext_seg = 0x3C00U;
    goto L_01c5;
L_0155:;
    src_reg = (uint16_t)(0x0178U);
    ext_seg = 0x3C00U;
    goto L_01c5;
L_015c:;
    src_reg = (uint16_t)(0x0174U);
    ext_seg = 0x3C00U;
    goto L_01c5;
L_0163:;
    src_reg = (uint16_t)(0x0176U);
    ext_seg = 0x3C00U;
    goto L_01c5;
L_016a:;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x017AU));
    data_reg = (uint16_t)(mem_rd16(0x3C00U, 0x017CU));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
    goto L_01cd;
L_017e:;
    src_reg = (uint16_t)(0x017EU);
    ext_seg = 0x3C00U;
    frame_bp = (uint16_t)((frame_bp) - (mem_rd16(data_seg, (uint16_t)(0x3ec5))));
    if (((int32_t)(int16_t)(cmp_lhs) - (int32_t)(int16_t)(cmp_rhs) != (int16_t)((cmp_lhs) - (cmp_rhs)))) { goto L_01ab; }
L_019f:;
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    goto L_013e;
L_01a4:;
    dst_reg = (uint16_t)(0x018EU);
    data_seg = 0x3C00U;
    goto L_019f;
L_01ab:;
    src_reg = (uint16_t)(0x0192U);
    ext_seg = 0x3C00U;
    goto L_01c5;
L_01b2:;
    src_reg = (uint16_t)(0x0194U);
    ext_seg = 0x3C00U;
    goto L_01c5;
L_01b9:;
    src_reg = (uint16_t)(0x0196U);
    ext_seg = 0x3C00U;
    goto L_01c5;
L_01c0:;
    src_reg = (uint16_t)(0x0198U);
    ext_seg = 0x3C00U;
L_01c5:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
L_01cb:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
L_01cd:;
    return acc;
}

/* ============================================================================
 * A6B6:01D3 (phys 0xA6D33..0xA73EE, size=1724B)
 * Parameter DB Class 28 (inst_master) SET handler
 * ============================================================================ */
uint16_t param_inst_master_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA6B6U, ext_seg = 0xA6B6U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)attr_id; (void)val_off; (void)val_seg; (void)attr_val; (void)fp_tmp;
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x2FU)) { goto L_01e6; }
    goto L_0889;
L_01e6:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_024f;
    case 1U: goto L_025a;
    case 2U: goto L_0889;
    case 3U: goto L_0265;
    case 4U: goto L_0265;
    case 5U: goto L_0265;
    case 6U: goto L_0265;
    case 7U: goto L_0265;
    case 8U: goto L_0265;
    case 9U: goto L_0265;
    case 10U: goto L_0265;
    case 11U: goto L_0283;
    case 12U: goto L_046e;
    case 13U: goto L_05e5;
    case 14U: goto L_067a;
    case 15U: goto L_05f0;
    case 16U: goto L_05fb;
    case 17U: goto L_061d;
    case 18U: goto L_0628;
    case 19U: goto L_0633;
    case 20U: goto L_066f;
    case 21U: goto L_06a8;
    case 22U: goto L_06b3;
    case 23U: goto L_06ef;
    case 24U: goto L_06fa;
    case 25U: goto L_0705;
    case 26U: goto L_0710;
    case 27U: goto L_071b;
    case 28U: goto L_0726;
    case 29U: goto L_073b;
    case 30U: goto L_0746;
    case 31U: goto L_0889;
    case 32U: goto L_0889;
    case 33U: goto L_0889;
    case 34U: goto L_0889;
    case 35U: goto L_0889;
    case 36U: goto L_0889;
    case 37U: goto L_0889;
    case 38U: goto L_0889;
    case 39U: goto L_0889;
    case 40U: goto L_0751;
    case 41U: goto L_075c;
    case 42U: goto L_0771;
    case 43U: goto L_0782;
    case 44U: goto L_079d;
    case 45U: goto L_0868;
    case 46U: goto L_0872;
    case 47U: goto L_087c;
    default: break;
    }
L_024f:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x0142U);
    data_seg = 0x3C00U;
    goto L_0884;
L_025a:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x0144U);
    data_seg = 0x3C00U;
    goto L_0884;
L_0265:;
    acc = (uint16_t)(obj_id);
    acc = (uint16_t)((acc) - (0x3U));
    status = (uint16_t)(acc);
    dst_reg = (uint16_t)(status);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA6B6U, (uint16_t)(0xc14))));
    data_seg = (uint16_t)(mem_rd16(0xA6B6U, (uint16_t)(0xc16)));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    goto L_0884;
L_0283:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    slot_idx = (uint16_t)(acc);
    if ((slot_idx) == (0xFFFFU)) { goto L_02a9; }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA6B6U, (uint16_t)(0xc8c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA6B6U, (uint16_t)(0xc88))));
    data_seg = (uint16_t)(mem_rd16(0xA6B6U, (uint16_t)(0xc8a)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    cur_val = (uint16_t)(acc);
    goto L_02b8;
L_02a9:;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0142U));
    cur_val = (uint16_t)(acc);
    acc = ui_panel_ipc_send();
L_02b8:;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    if ((acc) == (0xFFFFU)) { goto L_02dc; }
    attr_val = (uint16_t)(0x0U);
    acc = param_channel_cfg_set(mem_rd16(0x3C00U, 0x0158U), 0x2EU, frame_bp - 0xe, 0x1130U);
L_02dc:;
    dst_reg = (uint16_t)(0x0142U);
    data_seg = 0x3C00U;
    acc = (uint16_t)(cur_val);
    mem_wr16(0x3C00U, 0x0142U, (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0144U));
    if ((acc) == (0x1U)) { goto L_02f5; }
    goto L_0387;
L_02f5:;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    if ((acc) != (0xFFFFU)) { goto L_0304; }
    goto L_0387;
L_0304:;
    acc = param_trace_desc_get(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0x1U, frame_bp - 0xa, 0x1130U);
    if ((limit_val) != (0x3U)) { goto L_033a; }
    limit_val = (uint16_t)(0x0U);
    acc = param_trace_desc_set(mem_rd16(0x3C00U, 0x0158U), 0x1U, frame_bp - 0xa, 0x1130U);
L_033a:;
    tmp_val = (uint16_t)(0x4U);
    acc = param_channel_cfg_set(mem_rd16(0x3C00U, 0x0158U), 0xAU, frame_bp - 8, 0x1130U);
    tmp_val = (uint16_t)(0x8U);
    status = (uint16_t)(0x0U);
L_0361:;
    if ((int16_t)(status) >= (int16_t)(0x8U)) { goto L_0387; }
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) + (0x1CU));
    acc = param_channel_cfg_set(mem_rd16(0x3C00U, 0x0158U), acc, frame_bp - 8, 0x1130U);
    status = (uint16_t)((status) + 1U);
    goto L_0361;
L_0387:;
    acc = wfm_sched_slot_ipc_send_3(mem_rd16(0x3C00U, 0x0158U), 0x4U);
    acc = param_wfm_attr_get(slot_idx, 0x8U, frame_bp - 0xc, 0x1130U);
    acc = param_trace_desc_get(slot_idx, 0x1U, frame_bp - 0xa, 0x1130U);
    acc = param_trace_desc_get(slot_idx, 0x1BU, frame_bp - 0x10, 0x1130U);
    dst_reg = (uint16_t)(0x0158U);
    data_seg = 0x3C00U;
    acc = (uint16_t)(slot_idx);
    mem_wr16(0x3C00U, 0x0158U, (uint16_t)(acc));
    acc = wfm_sched_slot_ipc_send_3(slot_idx, 0x8U);
    acc = param_scale_a_set(cur_val, 0U, frame_bp - 4, 0x1130U);
    acc = inst_master_coord(0U);
    acc = rom_sub_FAD2_060A(1U, slot_idx);
    acc = param_scale_a_set(cur_val, 0U, frame_bp - 4, 0x1130U);
    acc = histogram_process(slot_idx);
    acc = param_meas_global_get(0U, 0x5U, frame_bp - 0xe, 0x1130U);
    acc = param_channel_cfg_set(mem_rd16(0x3C00U, 0x0158U), 0x2EU, frame_bp - 0xe, 0x1130U);
    dst_reg = (uint16_t)(0x002CU);
    data_seg = 0x264BU;
L_0467:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    goto L_0889;
L_046e:;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x015AU));
    cur_val = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    tmp_val = (uint16_t)(acc);
    acc = (uint16_t)(cur_val);
    if ((acc) != (tmp_val)) { goto L_048b; }
    goto L_05bf;
L_048b:;
    acc = param_probe_cfg_get(0U, 0x4U, frame_bp - 0x1c, 0x1130U);
    acc = param_probe_cfg_get(0U, 0x1U, frame_bp - 0x24, 0x1130U);
    fp_acc = fp_scale;
    acc = rom_fpu_check_exception(0U);
    acc = trig_lvl_dispatch_2(0U, 0U, 0U, 0U, 0U);
    fp_scale = (fp_scale);
    acc = (uint16_t)(tmp_val);
    if ((uint16_t)(acc) > (uint16_t)(0x2U)) { goto L_0502; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_04e2;
    case 1U: goto L_04e8;
    case 2U: goto L_04f0;
    default: break;
    }
L_04e2:;
    fp_acc = fp_scale;
    goto L_04fe;
L_04e8:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA6B6U, (uint16_t)(0xc92)));
    goto L_04f6;
L_04f0:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA6B6U, (uint16_t)(0xc9a)));
L_04f6:;
    fp_acc = (fp_acc * fp_offset);
    fp_acc = (fp_acc + fp_scale);
L_04fe:;
    fp_val = (fp_acc);
L_0502:;
    acc = probe_cfg_eval(0U, frame_bp - 0xc, 0x1130U);
    fp_acc = fp_val;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xc) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x1a), (fp_val));
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x2659U;
    mem_fpu_wr64(0x2659U, 0x0000U, (fp_val));
    acc = param_probe_cfg_get(acc, 0x1U, frame_bp - 0x24, 0x1130U);
    slot_idx = (uint16_t)(0x0U);
L_053c:;
    if ((int16_t)(slot_idx) >= (int16_t)(0x8U)) { goto L_05bf; }
    acc = param_scale_engine_get(slot_idx, 0U, frame_bp - 0x1c, 0x1130U);
    fp_acc = fp_scale;
    acc = rom_fpu_check_exception(0U);
    acc = trig_lvl_dispatch_2(0x1U, 0U, 0U, 0U, 0U);
    fp_scale = (fp_scale);
    acc = (uint16_t)(tmp_val);
    if ((uint16_t)(acc) > (uint16_t)(0x2U)) { goto L_05a5; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0585;
    case 1U: goto L_058b;
    case 2U: goto L_0593;
    default: break;
    }
L_0585:;
    fp_acc = fp_scale;
    goto L_05a1;
L_058b:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA6B6U, (uint16_t)(0xc92)));
    goto L_0599;
L_0593:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA6B6U, (uint16_t)(0xc9a)));
L_0599:;
    fp_acc = (fp_acc * fp_offset);
    fp_acc = (fp_acc + fp_scale);
L_05a1:;
    fp_val = (fp_acc);
L_05a5:;
    acc = param_scale_engine_set(slot_idx, 0x13U, frame_bp - 0x14, 0x1130U);
    slot_idx = (uint16_t)((slot_idx) + 1U);
    goto L_053c;
L_05bf:;
    dst_reg = (uint16_t)(0x015AU);
    data_seg = 0x3C00U;
    acc = (uint16_t)(tmp_val);
    mem_wr16(0x3C00U, 0x015AU, (uint16_t)(acc));
    if ((mem_rd16(0x2658U, 0x0000U)) == (0x0U)) { goto L_05d8; }
    inst_state_end_batch();
L_05d8:;
    acc = trig_holdoff_dispatch();
    acc = trig_holdoff_dispatch_2();
    goto L_0889;
L_05e5:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x015CU);
    data_seg = 0x3C00U;
    goto L_0884;
L_05f0:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x0160U);
    data_seg = 0x3C00U;
    goto L_0884;
L_05fb:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x0162U);
    data_seg = 0x3C00U;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(0x3C00U, 0x0162U, (uint16_t)(acc));
    if ((mem_rd16(0x3C00U, 0x0162U)) != (0x0U)) { goto L_0615; }
    acc = meas_db_ipc_send_3();
    goto L_0889;
L_0615:;
    acc = call_bank1_api(0x847EU, 0x012CU, 0U, 0U, 0U, 0U); /* ipc_send_display_sync */
    goto L_0889;
L_061d:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x0164U);
    data_seg = 0x3C00U;
    goto L_0884;
L_0628:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x0166U);
    data_seg = 0x3C00U;
    goto L_0884;
L_0633:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0x1U)) { goto L_064d; }
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x015EU));
    if ((acc) != (0x2U)) { goto L_064d; }
    mem_wr16(0x3C00U, 0x015EU, (uint16_t)(0x0U));
L_064d:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x0168U);
    data_seg = 0x3C00U;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(0x3C00U, 0x0168U, (uint16_t)(acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) == (0x1U)) { goto L_0667; }
    goto L_0889;
L_0667:;
    dst_reg = (uint16_t)(0x016AU);
    data_seg = 0x3C00U;
    goto L_0467;
L_066f:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x016AU);
    data_seg = 0x3C00U;
    goto L_0884;
L_067a:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0x2U)) { goto L_069d; }
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0168U));
    if ((acc) != (0x1U)) { goto L_069d; }
    mem_wr16(0x3C00U, 0x0168U, (uint16_t)(0x0U));
    mem_wr16(0x3C00U, 0x016AU, (uint16_t)(0x0U));
L_069d:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x015EU);
    data_seg = 0x3C00U;
    goto L_0884;
L_06a8:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x016CU);
    data_seg = 0x3C00U;
    goto L_0884;
L_06b3:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x016EU);
    data_seg = 0x3C00U;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(0x3C00U, 0x016EU, (uint16_t)(acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg))) == (0x0U)) { goto L_06cb; }
    goto L_0889;
L_06cb:;
    mem_wr16(0x3C00U, 0x0168U, (uint16_t)(0x1U));
    mem_wr16(0x3C00U, 0x016AU, (uint16_t)(0x0U));
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x015EU));
    if ((acc) == (0x2U)) { goto L_06ec; }
    goto L_0889;
L_06ec:;
    goto L_0467;
L_06ef:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x0170U);
    data_seg = 0x3C00U;
    goto L_0884;
L_06fa:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x0172U);
    data_seg = 0x3C00U;
    goto L_0884;
L_0705:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x0174U);
    data_seg = 0x3C00U;
    goto L_0884;
L_0710:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x0176U);
    data_seg = 0x3C00U;
    goto L_0884;
L_071b:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x0178U);
    data_seg = 0x3C00U;
    goto L_0884;
L_0726:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    mem_wr16(0x3C00U, 0x017AU, (uint16_t)(acc));
    mem_wr16(0x3C00U, 0x017CU, (uint16_t)(data_reg));
    goto L_0889;
L_073b:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x017EU);
    data_seg = 0x3C00U;
    goto L_0884;
L_0746:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x0180U);
    data_seg = 0x3C00U;
    goto L_0884;
L_0751:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x0186U);
    data_seg = 0x3C00U;
    goto L_0884;
L_075c:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x0188U);
    data_seg = 0x3C00U;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(0x3C00U, 0x0188U, (uint16_t)(acc));
    dst_reg = (uint16_t)(0x1F52U);
    data_seg = 0x3C00U;
    goto L_0467;
L_0771:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(0x018AU);
    data_seg = 0x3C00U;
    mem_fpu_wr32(0x3C00U, 0x018AU, (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
    goto L_0889;
L_0782:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(0x018EU);
    data_seg = 0x3C00U;
    mem_fpu_wr32(0x3C00U, 0x018EU, (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
    acc = cal_disp_process_4();
    acc = ui_refresh_all_primary();
    goto L_0889;
L_079d:;
    src_reg = (uint16_t)(0x0192U);
    ext_seg = 0x3C00U;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (mem_rd16(0x3C00U, 0x0192U))) { goto L_07af; }
    goto L_0833;
L_07af:;
    if ((acc) != (0x1U)) { goto L_080d; }
    acc = wfm_sched_q_process(0x1404U, 0xFFFFU);
    mem_wr16(0x2658U, 0x0002U, (uint16_t)(acc));
    acc = wfm_sched_q_process(0x1404U, 0xFFFFU);
    mem_wr16(0x2658U, 0x0004U, (uint16_t)(acc));
    if ((int16_t)(mem_rd16(0x2658U, 0x0002U)) < (int16_t)(0x0U)) { goto L_07f6; }
    if ((int16_t)(mem_rd16(0x2658U, 0x0004U)) >= (int16_t)(0x0U)) { goto L_0833; }
L_07f6:;
    acc = rom_report_instrument_error(5U, 0xD9U, acc, 0U, acc, 0xFFFFU);
    goto L_0889;
L_080d:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg))) != (0x0U)) { goto L_0833; }
    acc = rom_sub_F117_04C8(1U, mem_rd16(0x2658U, 0x0002U));
    acc = rom_sub_F117_04C8(1U, mem_rd16(0x2658U, 0x0004U));
L_0833:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x0192U);
    data_seg = 0x3C00U;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(0x3C00U, 0x0192U, (uint16_t)(acc));
    cur_val = (uint16_t)(0x6AU);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg))) != (0x0U)) { goto L_0854; }
    slot_idx = (uint16_t)(0x1U);
    goto L_0859;
L_0854:;
    slot_idx = (uint16_t)(0x2U);
L_0859:;
    acc = call_bank1_api(0xAC25U, 0x0870U, frame_bp - 6, 0x1130U, 0U, 0U); /* meas_ipc_notify */
    goto L_0889;
L_0868:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x0194U);
    data_seg = 0x3C00U;
    goto L_0884;
L_0872:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x0196U);
    data_seg = 0x3C00U;
    goto L_0884;
L_087c:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x0198U);
    data_seg = 0x3C00U;
L_0884:;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
L_0889:;
    return acc;
}

/* ============================================================================
 * A6B6:088F (phys 0xA73EF..0xA74A8, size=186B)
 * Instrument master state class (Class 28): coord
 * ============================================================================ */
uint16_t inst_master_coord(uint16_t chan_id)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)slot_idx; (void)status;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0188U));
    if ((acc) != (0x3U)) { goto L_08f7; }
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    if ((acc) != (0xFFFFU)) { goto L_08b2; }
    goto L_0943;
L_08b2:;
    acc = trace_desc_coord_4(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_08c2; }
    goto L_0943;
L_08c2:;
    acc = dsp_env_get_state(0x2U);
    mem_wr16(0x3C00U, 0x1F52U, (uint16_t)(0x1U));
    acc = (uint16_t)(mem_rd16(0x265EU, 0x006CU));
    if ((acc) != (0x48U)) { goto L_0943; }
    slot_idx = (uint16_t)(0x2U);
    ui_notify_change();
L_08f2:;
    goto L_0943;
L_08f7:;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    if ((acc) == (0xFFFFU)) { goto L_0943; }
    if ((mem_rd16(0x3C00U, 0x1F52U)) == (0x0U)) { goto L_0943; }
    acc = trace_desc_coord_4(mem_rd16(0x3C00U, 0x0158U));
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0943; }
    if ((chan_id) == (0x0U)) { goto L_0937; }
    status = (uint16_t)(0x3U);
    acc = exec_cmd_327_dsp_env_coord(frame_bp - 0x22, 0x1130U);
    goto L_08f2;
L_0937:;
    acc = dsp_env_get_state(0x3U);
L_0943:;
    return acc;
}

/* ============================================================================
 * A6B6:0949 (phys 0xA74A9..0xA7654, size=428B)
 * Instrument master state class (Class 28): ipc_send (80287 FPU)
 * ============================================================================ */
uint16_t inst_master_ipc_send(void)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA6B6U, ext_seg = 0xA6B6U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)attr_val; (void)limit_val; (void)slot_idx; (void)status; (void)fp_acc; (void)fp_tmp; (void)src_reg; (void)ext_seg;
    mem_wr16(0x2658U, 0x0000U, (uint16_t)(0x0U));
    mem_wr16(0x3C00U, 0x0142U, (uint16_t)(0x0U));
    mem_wr16(0x3C00U, 0x0144U, (uint16_t)(0x1U));
    mem_wr16(0x3C00U, 0x1F52U, (uint16_t)(0x0U));
    mem_wr16(0x3C00U, 0x0158U, (uint16_t)(0xFFFFU));
    mem_wr16(0x3C00U, 0x015AU, (uint16_t)(0x0U));
    flags = (uint16_t)(0x0U);
L_098c:;
    if ((int16_t)(flags) >= (int16_t)(0x8U)) { goto L_09aa; }
    dst_reg = (uint16_t)(flags);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA6B6U, (uint16_t)(0xc14))));
    data_seg = (uint16_t)(mem_rd16(0xA6B6U, (uint16_t)(0xc16)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    flags = (uint16_t)((flags) + 1U);
    goto L_098c;
L_09aa:;
    src_reg = (uint16_t)(0x0002U);
    ext_seg = 0x264BU;
    acc = (uint16_t)(mem_rd16(0x264BU, 0x001AU));
    if ((acc) == (mem_rd16(0x264BU, 0x0002U))) { goto L_09ce; }
    if ((acc) == (mem_rd16(0x264BU, 0x0006U))) { goto L_09ce; }
    mem_wr16(0x3C00U, 0x016CU, (uint16_t)(0x0U));
L_09ce:;
    mem_wr16(0x3C00U, 0x0168U, (uint16_t)(0x1U));
    mem_wr16(0x3C00U, 0x016AU, (uint16_t)(0x0U));
    mem_wr16(0x3C00U, 0x015EU, (uint16_t)(0x0U));
    mem_wr16(0x3C00U, 0x0160U, (uint16_t)(0xFFFFU));
    mem_wr16(0x3C00U, 0x0170U, (uint16_t)(0xFFFFU));
    mem_wr16(0x3C00U, 0x0172U, (uint16_t)(0x1U));
    mem_wr16(0x3C00U, 0x017AU, (uint16_t)(0x0U));
    mem_wr16(0x3C00U, 0x017CU, (uint16_t)(0x0U));
    mem_wr16(0x3C00U, 0x017EU, (uint16_t)(0xC8U));
    mem_wr16(0x3C00U, 0x0186U, (uint16_t)(0x7U));
    mem_wr16(0x3C00U, 0x0188U, (uint16_t)(0x2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA6B6U, (uint16_t)(0xcc6)));
    dst_reg = (uint16_t)(0x018AU);
    data_seg = 0x3C00U;
    mem_fpu_wr32(0x3C00U, 0x018AU, (mem_fpu_rd64_bits(mem_rd64(0xA6B6U, (uint16_t)(0xcc6)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA6B6U, (uint16_t)(0xcce)));
    dst_reg = (uint16_t)(0x018EU);
    data_seg = 0x3C00U;
    mem_fpu_wr32(0x3C00U, 0x018EU, (mem_fpu_rd64_bits(mem_rd64(0xA6B6U, (uint16_t)(0xcce)))));
    mem_wr16(0x3C00U, 0x0182U, (uint16_t)(0x8U));
    mem_wr16(0x3C00U, 0x0192U, (uint16_t)(0x0U));
    mem_wr16(0x3C00U, 0x0194U, (uint16_t)(0x1U));
    acc = cal_disp_ipc_send();
    limit_val = (uint16_t)(0x1U);
    acc = exec_cmd_321_disp_query_c_ipc_send(frame_bp - 0x2a, 0x1130U);
    slot_idx = (uint16_t)(0x67U);
    acc = (uint16_t)(mem_rd16(0x264BU, 0x0010U));
    status = (uint16_t)(acc);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 4, 0x1130U, 0x4U, 0x1U);
    acc = rom_ipc_recv(5U, mem_rd16(0x264BU, 0x0010U), frame_bp - 8, 0x1130U, 0x4U, 0x1U);
    dst_reg = (uint16_t)(0x002EU);
    data_seg = 0x264BU;
    acc = (uint16_t)(cur_val);
    mem_wr16(0x264BU, 0x002EU, (uint16_t)(acc));
    attr_val = (uint16_t)(0x5BU);
    mem_wr16(0x3C00U, 0x0198U, (uint16_t)(0x0U));
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x2c, 0x1130U, 0x2U, 0U);
    return acc;
}

/* ============================================================================
 * A6B6:0AF5 (phys 0xA7655..0xA7722, size=206B)
 * End atomic instrument state batch update and commit
 * ============================================================================ */
void inst_state_end_batch(void)
{
    uint16_t attr_val = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t mode_val = 0U;
    uint16_t rec_off = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, frame_bp = 0U;
    (void)attr_val; (void)cur_val; (void)flags; (void)limit_val; (void)rec_off; (void)slot_idx; (void)status; (void)step_cnt; (void)tmp_val;
    mem_wr16(0x2658U, 0x0000U, (uint16_t)(0x1U));
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x015AU));
    if ((uint16_t)(acc) > (uint16_t)(0x2U)) { goto L_0b34; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0b21;
    case 1U: goto L_0b28;
    case 2U: goto L_0b2f;
    default: break;
    }
L_0b21:;
    status = (uint16_t)(0x4CU);
    goto L_0b34;
L_0b28:;
    status = (uint16_t)(0x43U);
    goto L_0b34;
L_0b2f:;
    status = (uint16_t)(0x52U);
L_0b34:;
    acc = param_inst_master_get(0U, 0x1U, frame_bp - 0x1a, 0x1130U);
    if ((mode_val) != (0x2U)) { goto L_0b73; }
    acc = param_inst_master_get(acc, 0U, frame_bp - 0x18, 0x1130U);
    if ((chan_idx) != (0x1U)) { goto L_0b6c; }
    limit_val = (uint16_t)(0x2B0U);
    goto L_0b78;
L_0b6c:;
    limit_val = (uint16_t)(0x190U);
    goto L_0b78;
L_0b73:;
    limit_val = (uint16_t)(0x2A0U);
L_0b78:;
    rec_off = (uint16_t)(0xFU);
    flags = (uint16_t)(0x3U);
    attr_val = (uint16_t)(0x67U);
    slot_idx = (uint16_t)(0x1U);
    acc = (uint16_t)(mem_rd16(0xFAB3U, 0x0126U));
    acc = (uint16_t)((acc) + (0x9CU));
    step_cnt = (uint16_t)(acc);
    tmp_val = (uint16_t)(0xAU);
    cur_val = (uint16_t)(0x2U);
    acc = rom_ipc_send(5U, 0xF004U, frame_bp - 0x16, 0x1130U, 0x16U, 0x1U);
    return;
}

/* ============================================================================
 * A6B6:0BC3 (phys 0xA7723..0xA7766, size=68B)
 * Begin atomic instrument state batch update
 * ============================================================================ */
void inst_state_begin_batch(void)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)cur_val; (void)slot_idx; (void)status; (void)acc;
    if ((mem_rd16(0x2658U, 0x0000U)) == (0x0U)) { goto L_0c01; }
    mem_wr16(0x2658U, 0x0000U, (uint16_t)(0x0U));
    cur_val = (uint16_t)(0x7U);
    slot_idx = (uint16_t)(0x3U);
    status = (uint16_t)(0x67U);
    acc = rom_ipc_send(5U, 0xF004U, frame_bp - 0x16, 0x1130U, 0x16U, 0x1U);
L_0c01:;
    return;
}

/* ============================================================================
 * A785:0000 (phys 0xA7850..0xA78F0, size=161B)
 * Vertical channel scale/offset class (Class 29): fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t vertical_cfg_fpu_scale(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t cur_val = 0U;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, cnt_reg = 0U, dst_reg = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp;
    dst_reg = (uint16_t)(buf_off);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    acc = param_hw_table_get(wfm_id, mem_rd16(0xA785U, (uint16_t)(dst_reg + 0xd2e)), frame_bp - 4, 0x1130U);
    dst_reg = (uint16_t)(buf_off);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    acc = param_hw_table_get(wfm_id, mem_rd16(0xA785U, (uint16_t)(dst_reg + 0xd30)), frame_bp - 0xc, 0x1130U);
    dst_reg = (uint16_t)(buf_off);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    acc = (uint16_t)(mem_rd16(0xA785U, (uint16_t)(dst_reg + 0xd32)));
    tmp_val = (uint16_t)(acc);
    dst_reg = (uint16_t)(buf_off);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    acc = (uint16_t)(mem_rd16(0xA785U, (uint16_t)(dst_reg + 0xd34)));
    acc = (uint16_t)((acc) - (tmp_val));
    acc = rom_fpu_load_i16(1U, acc);
    fp_val = (fp_acc);
    fp_acc = (double)(int16_t)(cur_val);
    fp_acc = ((double)(int16_t)(cur_val) - (double)(int16_t)(status));
    fp_acc = (fp_acc / fp_val);
    slot_idx = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(slot_idx);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(status);
    acc = rom_fpu_check_exception(1U, tmp_val);
    acc = step125_fpu_scale_2(buf_seg, 0U, 0U, 0U, 0U, 0U, 0U);
    return acc;
}

/* ============================================================================
 * A785:00A1 (phys 0xA78F1..0xA797A, size=138B)
 * Vertical channel scale/offset class (Class 29): dispatch (jump-table dispatch)
 * ============================================================================ */
uint16_t vertical_cfg_dispatch(uint16_t win_id, uint16_t elem_id, uint16_t pos_x, uint16_t pos_y)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA785U;
    (void)pos_x; (void)pos_y;
    acc = (uint16_t)(win_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA785U, (uint16_t)(0xcca))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xA785U, (uint16_t)(0xcc6))));
    data_reg = (uint16_t)(mem_rd16(0xA785U, (uint16_t)(0xcc8)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = (uint16_t)(elem_id);
    if ((uint16_t)(acc) > (uint16_t)(0x8U)) { goto L_0120; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_00e4;
    case 1U: goto L_00f4;
    case 2U: goto L_00ff;
    case 3U: goto L_010a;
    case 4U: goto L_0120;
    case 5U: goto L_0120;
    case 6U: goto L_0120;
    case 7U: goto L_0120;
    case 8U: goto L_0115;
    default: break;
    }
L_00e4:;
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
L_00ea:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
    goto L_0125;
L_00f4:;
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    acc = (uint16_t)((acc) + (0x4U));
    goto L_00ea;
L_00ff:;
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    acc = (uint16_t)((acc) + (0x8U));
    goto L_00ea;
L_010a:;
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    acc = (uint16_t)((acc) + (0x14U));
    goto L_00ea;
L_0115:;
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    acc = (uint16_t)((acc) + (0x1EU));
    goto L_00ea;
L_0120:;
    acc = rom_fatal_trap(0U);
L_0125:;
    return acc;
}

/* ============================================================================
 * A785:012B (phys 0xA797B..0xA797F, size=5B)
 * Parameter DB Class 29 (vertical_cfg) GET handler
 * ============================================================================ */
uint16_t param_vertical_cfg_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t acc = 0U;
    (void)attr_id; (void)obj_id; (void)val_off; (void)val_seg;
    return acc;
}

/* ============================================================================
 * A6B8:0E00 (phys 0xA7980..0xA7D38, size=953B)
 * Instrument master float helper: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t inst_const_dispatch(uint16_t win_id, uint16_t elem_id, uint16_t pos_x, uint16_t pos_y)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA6B8U, ext_seg = 0xA6B8U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)slot_idx; (void)status; (void)fp_tmp;
    acc = (uint16_t)(win_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA6B8U, (uint16_t)(0xcca))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xA6B8U, (uint16_t)(0xcc6))));
    data_reg = (uint16_t)(mem_rd16(0xA6B8U, (uint16_t)(0xcc8)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = (uint16_t)(elem_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x23U)) { goto L_0e26; }
    goto L_11b3;
L_0e26:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    default: break;
    }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    goto L_11ad;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
    acc = param_inst_master_get(0U, 0x29U, frame_bp - 8, 0x1130U);
    if ((tmp_val) == (0x3U)) { goto L_0ea9; }
    goto L_11b3;
L_0ea9:;
    acc = param_inst_master_get(0U, 0xBU, frame_bp - 6, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    acc = rom_fpu_check_exception(1U, cur_val);
    acc = cal_scale_fpu_scale_7(0U, 0U, 0U, 0U, 0U);
L_0ed0:;
    goto L_11ad;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 4)));
    goto L_11ad;
    acc = param_inst_master_get(0U, 0xBU, frame_bp - 6, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 4)));
L_0efe:;
    acc = rom_fpu_check_exception(0U);
    acc = cal_scale_get_state(0U, 0U, 0U, 0U, 0U);
    goto L_0ed0;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 8)));
    goto L_11ad;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x14)));
    goto L_11ad;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x12)));
L_0f28:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_11b3;
    acc = (uint16_t)(win_id);
    acc = (uint16_t)(((uint16_t)(acc) >> ((0x1U) & 15U)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA6B8U, (uint16_t)(0xcca))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA6B8U, (uint16_t)(0xcc6))));
    data_seg = (uint16_t)(mem_rd16(0xA6B8U, (uint16_t)(0xcc8)));
    acc = step125_fpu_scale_4(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)), mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)));
    goto L_11ad;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x10)));
    goto L_0f28;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x1c)));
    goto L_0f28;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x1e)));
    goto L_0f28;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)((acc) - (acc));
L_0f80:;
    acc = vertical_cfg_fpu_scale(win_id, acc, 0U);
    goto L_11ad;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x22)));
    goto L_0f28;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x24)));
    goto L_0f28;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(0x1U);
    goto L_0f80;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(0x2U);
    goto L_0f80;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(0x3U);
    goto L_0f80;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(0x4U);
    goto L_0f80;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(0x5U);
    goto L_0f80;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(0x6U);
    goto L_0f80;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x18)));
    goto L_11ad;
    acc = vertical_cfg_fpu_scale_2(win_id);
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x18))) * mem_fpu_rd64_bits(mem_rd64(0xA6B8U, (uint16_t)(0xccc))));
    goto L_11ad;
    acc = vertical_cfg_fpu_scale_2(win_id);
    fp_acc = (fp_acc * mem_fpu_rd64_bits(mem_rd64(0xA6B8U, (uint16_t)(0xcd4))));
    goto L_11ad;
    acc = (uint16_t)(win_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA6B8U, (uint16_t)(0xce0))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA6B8U, (uint16_t)(0xcdc))));
    data_seg = (uint16_t)(mem_rd16(0xA6B8U, (uint16_t)(0xcde)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_1076; }
    acc = (uint16_t)(win_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA6B8U, (uint16_t)(0xce0))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA6B8U, (uint16_t)(0xcdc))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x20U)) == (0U)) { goto L_1076; }
    acc = param_hw_table_get(win_id, 0xDU, pos_x, pos_y);
    acc = vertical_cfg_fpu_scale_2(win_id);
    fp_acc = -(fp_acc);
L_106d:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = (fp_acc * mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))));
    goto L_11b0;
L_1076:;
    acc = vertical_cfg_fpu_scale_2(win_id);
    fp_acc = (fp_acc * mem_fpu_rd64_bits(mem_rd64(0xA6B8U, (uint16_t)(0xce2))));
    goto L_11ad;
    acc = (uint16_t)(win_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA6B8U, (uint16_t)(0xce0))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA6B8U, (uint16_t)(0xcdc))));
    data_seg = (uint16_t)(mem_rd16(0xA6B8U, (uint16_t)(0xcde)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_10db; }
    acc = (uint16_t)(win_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA6B8U, (uint16_t)(0xce0))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA6B8U, (uint16_t)(0xcdc))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x20U)) == (0U)) { goto L_10db; }
    acc = param_hw_table_get(win_id, 0xDU, pos_x, pos_y);
    acc = vertical_cfg_fpu_scale_2(win_id);
    goto L_106d;
L_10db:;
    acc = vertical_cfg_fpu_scale_2(win_id);
    fp_acc = (fp_acc * mem_fpu_rd64_bits(mem_rd64(0xA6B8U, (uint16_t)(0xcea))));
    goto L_11ad;
    acc = (uint16_t)(0x12U);
L_10f8:;
    acc = param_vertical_cfg_get(win_id, acc, 0U, 0U);
    acc = param_inst_master_get(0U, 0xBU, frame_bp - 6, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    goto L_0efe;
    acc = (uint16_t)(0x13U);
    goto L_10f8;
    acc = (uint16_t)(0x14U);
L_1138:;
    acc = param_vertical_cfg_get(win_id, acc, 0U, 0U);
    acc = param_inst_master_get(0U, 0xBU, frame_bp - 6, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    acc = rom_fpu_check_exception(1U, cur_val);
    acc = cal_scale_fpu_calc_6(0U, 0U, 0U, 0U, 0U);
    goto L_0ed0;
    acc = (uint16_t)(0x15U);
    goto L_1138;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA6B8U, (uint16_t)(0xcf2)));
    goto L_11ad;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA6B8U, (uint16_t)(0xcfa)));
    goto L_11ad;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA6B8U, (uint16_t)(0xd02)));
    goto L_11ad;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA6B8U, (uint16_t)(0xd0a)));
    goto L_11ad;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x18)));
    acc = rom_fpu_check_exception(2U, pos_x, pos_y);
    acc = step125_fpu_scale_6(0U, 0U, 0U, 0U);
L_11ad:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
L_11b0:;
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (fp_acc));
L_11b3:;
    return acc;
}

/* ============================================================================
 * A785:04E9 (phys 0xA7D39..0xA83A1, size=1641B)
 * Parameter DB Class 29 (vertical_cfg) SET handler
 * ============================================================================ */
uint16_t param_vertical_cfg_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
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
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA785U, ext_seg = 0xA785U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)val_off; (void)val_seg; (void)cur_val; (void)limit_val; (void)slot_idx; (void)status; (void)fp_tmp;
    acc = (uint16_t)(attr_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA785U, (uint16_t)(0xcca))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xA785U, (uint16_t)(0xcc6))));
    data_reg = (uint16_t)(mem_rd16(0xA785U, (uint16_t)(0xcc8)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x23U)) { goto L_0514; }
    goto L_0b4c;
L_0514:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0565;
    case 1U: goto L_067a;
    case 2U: goto L_0b4c;
    case 3U: goto L_0740;
    case 4U: goto L_0750;
    case 5U: goto L_075f;
    case 6U: goto L_0788;
    case 7U: goto L_0797;
    case 8U: goto L_07e5;
    case 9U: goto L_0886;
    case 10U: goto L_08ff;
    case 11U: goto L_09c6;
    case 12U: goto L_0a01;
    case 13U: goto L_0a43;
    case 14U: goto L_0a7e;
    case 15U: goto L_0ab3;
    case 16U: goto L_0ae8;
    case 17U: goto L_0afe;
    case 18U: goto L_0b4c;
    case 19U: goto L_0b4c;
    case 20U: goto L_0b4c;
    case 21U: goto L_0b4c;
    case 22U: goto L_0b4c;
    case 23U: goto L_0b4c;
    case 24U: goto L_0b4c;
    case 25U: goto L_0b4c;
    case 26U: goto L_0b4c;
    case 27U: goto L_0b4c;
    case 28U: goto L_0b06;
    case 29U: goto L_0b3f;
    case 30U: goto L_0b4c;
    case 31U: goto L_0b4c;
    case 32U: goto L_0b4c;
    case 33U: goto L_0b4c;
    case 34U: goto L_0b4c;
    case 35U: goto L_097f;
    default: break;
    }
L_0565:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    fp_acc = -(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))));
    rec_off = (uint16_t)(int16_t)(fp_acc);
    limit_val = (uint16_t)(0x45U);
    acc = (uint16_t)(attr_id);
    tmp_val = (uint16_t)(acc);
    dst_reg = (uint16_t)(0x0004U);
    data_seg = 0x26E9U;
    fp_acc = mem_fpu_rd32(0x26E9U, 0x0004U);
    acc = rom_fpu_check_exception(0U);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA785U, (uint16_t)(0xce2)));
    acc = rom_fpu_check_exception(1U, 0xE0C0U);
    fp_acc = (double)(int16_t)(rec_off);
    acc = rom_fpu_check_exception(0U);
    acc = step125_fpu_scale(0U, 0U, 0U, 0U, 0U);
    cur_val = (uint16_t)(acc);
    acc = vertical_cfg_fpu_scale_2(attr_id);
    flags = (uint16_t)(int16_t)((double)(int16_t)(rec_off));
    dst_reg = (uint16_t)(0x0004U);
    data_seg = 0x26E9U;
    fp_acc = mem_fpu_rd32(0x26E9U, 0x0004U);
    acc = rom_fpu_check_exception(0U);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA785U, (uint16_t)(0xce2)));
    acc = rom_fpu_check_exception(1U, 0xE0C0U);
    fp_acc = (double)(int16_t)(rec_off);
    fp_acc = ((double)(int16_t)(rec_off) / (double)(int16_t)(flags));
    acc = rom_fpu_check_exception(0U);
    acc = step125_fpu_scale(0U, 0U, 0U, 0U, 0U);
    cur_val = (uint16_t)(acc);
    acc = call_bank1_api(0xD035U, 0x0000U, 0U, 0U, 0U, 0U); /* tbc_stop_and_sync */
    attr_val = (uint16_t)(acc);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0xa, 0x1130U, 0x6U, 0x1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
L_061d:;
    acc = ui_panel_process_2();
    acc = trace_desc_coord_2(attr_id);
    if ((attr_val) != (0x1U)) { goto L_0638; }
    attr_val = (uint16_t)(0x2U);
L_0638:;
    acc = param_timebase_set(0U, 0xDU, frame_bp - 0xe, 0x1130U);
    acc = ui_refresh_all_primary();
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x1CU, 0x10U, 0U, frame_bp - 0xc); /* param_db_get */
    if ((step_cnt) != (0x0U)) { goto L_0672; }
    goto L_0b4c;
L_0672:;
    acc = ui_refresh_all_secondary();
    goto L_0b4c;
L_067a:;
    limit_val = (uint16_t)(0x44U);
    acc = (uint16_t)(attr_id);
    tmp_val = (uint16_t)(acc);
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x26E9U;
    fp_acc = mem_fpu_rd32(0x26E9U, 0x0000U);
    acc = rom_fpu_check_exception(0U);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA785U, (uint16_t)(0xccc)));
    acc = rom_fpu_check_exception(1U, 0x2U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    acc = rom_fpu_check_exception(0U);
    acc = step125_fpu_scale(0U, 0U, 0U, 0U, 0U);
    cur_val = (uint16_t)(acc);
    acc = vertical_cfg_fpu_scale_2(attr_id);
    flags = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))));
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x26E9U;
    fp_acc = mem_fpu_rd32(0x26E9U, 0x0000U);
    acc = rom_fpu_check_exception(0U);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA785U, (uint16_t)(0xccc)));
    acc = rom_fpu_check_exception(1U, 0x2U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))) / (double)(int16_t)(flags));
    acc = rom_fpu_check_exception(0U);
    acc = step125_fpu_scale(0U, 0U, 0U, 0U, 0U);
    cur_val = (uint16_t)(acc);
    acc = call_bank1_api(0xD035U, 0x0000U, 0U, 0U, 0U, 0U); /* tbc_stop_and_sync */
    attr_val = (uint16_t)(acc);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0xa, 0x1130U, 0x6U, 0x1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 4), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))) / mem_fpu_rd64_bits(mem_rd64(0xA785U, (uint16_t)(0xd1a))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 8), (fp_acc));
    goto L_061d;
L_0740:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x14), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
    goto L_0b4c;
L_0750:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x12), (uint16_t)(acc));
    goto L_0b4c;
L_075f:;
    acc = (uint16_t)(attr_id);
    acc = (uint16_t)(((uint16_t)(acc) >> ((0x1U) & 15U)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA785U, (uint16_t)(0xcca))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    src_reg = (uint16_t)(acc);
    src_reg = (uint16_t)((src_reg) + (mem_rd16(0xA785U, (uint16_t)(0xcc6))));
    ext_seg = (uint16_t)(mem_rd16(0xA785U, (uint16_t)(0xcc8)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    mem_wr16(ext_seg, (uint16_t)(src_reg + 0xc), (uint16_t)(acc));
    mem_wr16(ext_seg, (uint16_t)(src_reg + 0xe), (uint16_t)(data_reg));
    goto L_0b4c;
L_0788:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(acc));
    goto L_0b4c;
L_0797:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg))) != (0x0U)) { goto L_07a6; }
    tmp_val = (uint16_t)(0x3FU);
    goto L_07ab;
L_07a6:;
    tmp_val = (uint16_t)(0x3EU);
L_07ab:;
    acc = (uint16_t)(attr_id);
    cur_val = (uint16_t)(acc);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 8, 0x1130U, 0x4U, 0x1U);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1c), (uint16_t)(acc));
    acc = inst_master_coord(0x1U);
    goto L_0b4c;
L_07e5:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0x1U)) { goto L_07f6; }
    cur_val = (uint16_t)(0xFFFFU);
    goto L_07fb;
L_07f6:;
    cur_val = (uint16_t)(0x1U);
L_07fb:;
    limit_val = (uint16_t)(0x40U);
    acc = (uint16_t)(attr_id);
    tmp_val = (uint16_t)(acc);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0xa, 0x1130U, 0x6U, 0x1U);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1e), (uint16_t)(acc));
    acc = param_inst_master_get(0U, 0x29U, frame_bp - 0xe, 0x1130U);
    if ((attr_val) == (0x3U)) { goto L_0852; }
    if ((mem_rd16(0x3C00U, 0x1F52U)) != (0x0U)) { goto L_0852; }
    goto L_0b4c;
L_0852:;
    acc = cal_disp_ipc_send_2(0U, attr_id);
    step_cnt = (uint16_t)(acc);
    if ((step_cnt) != (0x8000U)) { goto L_086d; }
    goto L_0b4c;
L_086d:;
    acc = cal_disp_fpu_scale_4(step_cnt, attr_id, 0U, 0U, 0U);
    acc = ui_refresh_all_primary();
    goto L_0b4c;
L_0886:;
    limit_val = (uint16_t)(0x33U);
    acc = (uint16_t)(attr_id);
    tmp_val = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    cur_val = (uint16_t)(acc);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0xa, 0x1130U, 0x6U, 0x1U);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x20), (uint16_t)(acc));
    if (((attr_id) & (0x1U)) == (0U)) { goto L_08e5; }
    acc = (uint16_t)(attr_id);
    acc = (uint16_t)((acc) + (0xFFFFU));
    { uint32_t prod = (uint32_t)acc * (uint32_t)(mem_rd16(0xA785U, (uint16_t)(0xcca))); acc = (uint16_t)prod; data_reg = (uint16_t)(prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA785U, (uint16_t)(0xcc6))));
    data_seg = (uint16_t)(mem_rd16(0xA785U, (uint16_t)(0xcc8)));
L_08dc:;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x20), (uint16_t)(acc));
    goto L_0b4c;
L_08e5:;
    acc = (uint16_t)(attr_id);
    acc = (uint16_t)((acc) + 1U);
    { uint32_t prod = (uint32_t)acc * (uint32_t)(mem_rd16(0xA785U, (uint16_t)(0xcca))); acc = (uint16_t)prod; data_reg = (uint16_t)(prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA785U, (uint16_t)(0xcc6))));
    data_seg = (uint16_t)(mem_rd16(0xA785U, (uint16_t)(0xcc8)));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    goto L_08dc;
L_08ff:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg))) != (0x0U)) { goto L_090e; }
    tmp_val = (uint16_t)(0x42U);
    goto L_0913;
L_090e:;
    tmp_val = (uint16_t)(0x41U);
L_0913:;
    acc = (uint16_t)(attr_id);
    cur_val = (uint16_t)(acc);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 8, 0x1130U, 0x4U, 0x1U);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x22), (uint16_t)(acc));
    if (((attr_id) & (0x1U)) == (0U)) { goto L_0965; }
    acc = (uint16_t)(attr_id);
    acc = (uint16_t)((acc) + (0xFFFFU));
    { uint32_t prod = (uint32_t)acc * (uint32_t)(mem_rd16(0xA785U, (uint16_t)(0xcca))); acc = (uint16_t)prod; data_reg = (uint16_t)(prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA785U, (uint16_t)(0xcc6))));
    data_seg = (uint16_t)(mem_rd16(0xA785U, (uint16_t)(0xcc8)));
L_095c:;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x22), (uint16_t)(acc));
    goto L_0b4c;
L_0965:;
    acc = (uint16_t)(attr_id);
    acc = (uint16_t)((acc) + 1U);
    { uint32_t prod = (uint32_t)acc * (uint32_t)(mem_rd16(0xA785U, (uint16_t)(0xcca))); acc = (uint16_t)prod; data_reg = (uint16_t)(prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA785U, (uint16_t)(0xcc6))));
    data_seg = (uint16_t)(mem_rd16(0xA785U, (uint16_t)(0xcc8)));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    goto L_095c;
L_097f:;
    limit_val = (uint16_t)(0x6BU);
    acc = (uint16_t)(attr_id);
    tmp_val = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg))) != (0x0U)) { goto L_0999; }
    cur_val = (uint16_t)(0x0U);
    goto L_099e;
L_0999:;
    cur_val = (uint16_t)(0x1U);
L_099e:;
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0xa, 0x1130U, 0x6U, 0x1U);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x24), (uint16_t)(acc));
    goto L_0b4c;
L_09c6:;
    limit_val = (uint16_t)(0x34U);
L_09cb:;
    acc = (uint16_t)(attr_id);
    tmp_val = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    cur_val = (uint16_t)(acc);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0xa, 0x1130U, 0x6U, 0x1U);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x26), (uint16_t)(acc));
    goto L_0b4c;
L_0a01:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg))) != (0x0U)) { goto L_0a10; }
    tmp_val = (uint16_t)(0x3BU);
    goto L_0a15;
L_0a10:;
    tmp_val = (uint16_t)(0x3AU);
L_0a15:;
    acc = (uint16_t)(attr_id);
    cur_val = (uint16_t)(acc);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 8, 0x1130U, 0x4U, 0x1U);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1c), (uint16_t)(acc));
    goto L_0b4c;
L_0a43:;
    limit_val = (uint16_t)(0x35U);
    acc = (uint16_t)(attr_id);
    tmp_val = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    cur_val = (uint16_t)(acc);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0xa, 0x1130U, 0x6U, 0x1U);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1e), (uint16_t)(acc));
    goto L_0b4c;
L_0a7e:;
    limit_val = (uint16_t)(0x36U);
    acc = (uint16_t)(attr_id);
    tmp_val = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    cur_val = (uint16_t)(acc);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0xa, 0x1130U, 0x6U, 0x1U);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    goto L_08dc;
L_0ab3:;
    limit_val = (uint16_t)(0x39U);
    acc = (uint16_t)(attr_id);
    tmp_val = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    cur_val = (uint16_t)(acc);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0xa, 0x1130U, 0x6U, 0x1U);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    goto L_095c;
L_0ae8:;
    limit_val = (uint16_t)(0x37U);
    acc = (uint16_t)(attr_id);
    tmp_val = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    cur_val = (uint16_t)(acc);
    goto L_099e;
L_0afe:;
    limit_val = (uint16_t)(0x38U);
    goto L_09cb;
L_0b06:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x18)));
    tmp_val = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x18))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x18), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(tmp_val);
    acc = rom_fpu_check_exception(0U);
    acc = wfm_alu_fpu_scale_8(attr_id, 0U, 0U, 0U, 0U, 0U);
    goto L_0b4c;
L_0b3f:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x18), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
L_0b4c:;
    return acc;
}

/* ============================================================================
 * A785:0B52 (phys 0xA83A2..0xA83DE, size=61B)
 * Vertical channel scale/offset class (Class 29): fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t vertical_cfg_fpu_scale_2(uint16_t wfm_id)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_acc; (void)fp_tmp;
    acc = param_hw_table_get(wfm_id, 0U, frame_bp - 4, 0x1130U);
    acc = param_vertical_cfg_get(wfm_id, 0x1CU, frame_bp - 8, 0x1130U);
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) * (double)(int16_t)(slot_idx));
    return acc;
}

/* ============================================================================
 * A785:0B8F (phys 0xA83DF..0xA8410, size=50B)
 * Vertical channel scale/offset class (Class 29): fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t vertical_cfg_fpu_calc(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA785U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)scale_idx; (void)status; (void)fp_tmp;
    acc = vertical_cfg_process(wfm_id);
    status = (uint16_t)(acc);
    acc = vertical_cfg_fpu_scale_2(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (fp_acc));
    fp_acc = 0.0;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (0.0));
    return acc;
}

/* ============================================================================
 * A785:0BC1 (phys 0xA8411..0xA844F, size=63B)
 * Vertical channel scale/offset class (Class 29): fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t vertical_cfg_fpu_scale_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA785U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)scale_idx; (void)status; (void)fp_tmp;
    acc = vertical_cfg_process(wfm_id);
    status = (uint16_t)(acc);
    acc = vertical_cfg_fpu_scale_2(acc);
    slot_idx = (uint16_t)(int16_t)(fp_acc);
    fp_acc = 1.0;
    fp_acc = (1.0 / (double)(int16_t)(slot_idx));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (fp_acc));
    fp_acc = 0.0;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (0.0));
    return acc;
}

/* ============================================================================
 * A785:0C00 (phys 0xA8450..0xA847E, size=47B)
 * Vertical channel scale/offset class (Class 29): fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t vertical_cfg_fpu_scale_4(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_seg; (void)sample_cnt; (void)scale_idx; (void)fp_tmp;
    acc = vertical_cfg_fpu_calc(wfm_id, frame_bp - 4, 0x1130U, frame_bp - 8, 0x1130U);
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) * (double)(int16_t)(buf_off));
    fp_acc = (fp_acc + (double)(int16_t)(slot_idx));
    return acc;
}

/* ============================================================================
 * A785:0C2F (phys 0xA847F..0xA84AD, size=47B)
 * Vertical channel scale/offset class (Class 29): fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t vertical_cfg_fpu_scale_5(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_seg; (void)sample_cnt; (void)scale_idx; (void)fp_tmp;
    acc = vertical_cfg_fpu_scale_3(wfm_id, frame_bp - 4, 0x1130U, frame_bp - 8, 0x1130U);
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) * (double)(int16_t)(buf_off));
    fp_acc = (fp_acc + (double)(int16_t)(slot_idx));
    return acc;
}

/* ============================================================================
 * A785:0C5E (phys 0xA84AE..0xA84FC, size=79B)
 * Vertical channel scale/offset class (Class 29): process
 * ============================================================================ */
uint16_t vertical_cfg_process(uint16_t slot_id)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)slot_idx;
    if ((int16_t)(slot_id) >= (int16_t)(0x8U)) { goto L_0c82; }
    acc = math_dep_process(slot_id, frame_bp - 0x18, 0x1130U);
    acc = (uint16_t)(status);
    goto L_0ca4;
L_0c82:;
    acc = acq_main_copy_buf(slot_id, frame_bp - 0xd0, 0x1130U, 0U);
    acc = cal_mgr_fpu_calc(frame_bp - 0xd0, 0x1130U);
L_0ca4:;
    slot_idx = (uint16_t)(acc);
    return acc;
}

/* ============================================================================
 * A785:0CAD (phys 0xA84FD..0xA8514, size=24B)
 * Vertical channel scale/offset class (Class 29): get_state
 * ============================================================================ */
uint16_t vertical_cfg_get_state(void)
{
    uint16_t acc = 0U, src_reg = 0U, ext_seg = 0xA785U;
    (void)src_reg; (void)ext_seg;
    src_reg = (uint16_t)(0x0170U);
    ext_seg = 0x3C00U;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0172U));
    acc = (uint16_t)((acc) + (mem_rd16(0x3C00U, 0x0170U)));
    return acc;
}

/* ============================================================================
 * A85C:0000 (phys 0xA85C0..0xA85F5, size=54B)
 * Probe attenuation & coupling class (Class 31): eval
 * ============================================================================ */
uint16_t probe_cfg_eval(uint16_t chan_id, uint16_t item_idx, uint16_t val_off)
{
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA85CU;
    (void)item_idx; (void)val_off;
    if ((chan_id) == (0x0U)) { goto L_0011; }
    if ((chan_id) != (0x1U)) { goto L_0030; }
L_0011:;
    acc = (uint16_t)(chan_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA85CU, (uint16_t)(0x822))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xA85CU, (uint16_t)(0x81e))));
    data_reg = (uint16_t)(mem_rd16(0xA85CU, (uint16_t)(0x820)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
    acc = (uint16_t)(0x1U);
    goto L_0032;
L_0030:;
    acc = (uint16_t)((acc) - (acc));
L_0032:;
    return acc;
}

/* ============================================================================
 * A85C:0036 (phys 0xA85F6..0xA86AF, size=186B)
 * Parameter DB Class 31 (probe_cfg) GET handler
 * ============================================================================ */
uint16_t param_probe_cfg_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA85CU, ext_seg = 0xA85CU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)val_off; (void)val_seg; (void)slot_idx; (void)status; (void)fp_tmp;
    acc = (uint16_t)(attr_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA85CU, (uint16_t)(0x822))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xA85CU, (uint16_t)(0x81e))));
    data_reg = (uint16_t)(mem_rd16(0xA85CU, (uint16_t)(0x820)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x7U)) { goto L_0061; }
    goto L_00ea;
L_0061:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0089;
    case 1U: goto L_00b5;
    case 2U: goto L_007a;
    case 3U: goto L_0096;
    case 4U: goto L_00c7;
    case 5U: goto L_00be;
    case 6U: goto L_00d6;
    case 7U: goto L_009f;
    default: break;
    }
L_007a:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xa)));
L_0081:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg), (fp_acc));
    goto L_00ea;
L_0089:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_00ea;
L_0096:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x12)));
    goto L_0081;
L_009f:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x12)));
L_00a6:;
    acc = rom_fpu_check_exception(0U);
    acc = cal_scale_fpu_calc_4(0U, 0U, 0U, 0U);
    goto L_0081;
L_00b5:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 2)));
    goto L_0081;
L_00be:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 2)));
    goto L_00a6;
L_00c7:;
    if ((attr_id) != (0x0U)) { goto L_00e5; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x1a)));
    goto L_0081;
L_00d6:;
    if ((attr_id) != (0x0U)) { goto L_00e5; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x1a)));
    goto L_00a6;
L_00e5:;
    acc = rom_fatal_trap(0U);
L_00ea:;
    return acc;
}

/* ============================================================================
 * A85C:00F0 (phys 0xA86B0..0xA8D63, size=1716B)
 * Parameter DB Class 31 (probe_cfg) SET handler
 * ============================================================================ */
uint16_t param_probe_cfg_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t attr_val = 0U;
    uint16_t buf_len = 0U;
    uint16_t cfg_word = 0U;
    uint16_t chan_idx = 0U;
    uint16_t col_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t delta_val = 0U;
    uint16_t dst_idx = 0U;
    uint16_t entry_id = 0U;
    uint16_t err_code = 0U;
    uint16_t flags = 0U;
    double fp_delta = 0.0;
    double fp_max = 0.0;
    double fp_min = 0.0;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t hdr_word = 0U;
    uint16_t mode_val = 0U;
    uint16_t offset_val = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t src_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tag_val = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, stack_sp = 0U, data_seg = 0xA85CU, ext_seg = 0xA85CU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)val_off; (void)val_seg; (void)buf_len; (void)cfg_word; (void)chan_idx; (void)col_idx; (void)delta_val; (void)dst_idx; (void)entry_id; (void)err_code; (void)hdr_word; (void)mode_val; (void)offset_val; (void)src_idx; (void)fp_tmp;
    acc = (uint16_t)(attr_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA85CU, (uint16_t)(0x822))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xA85CU, (uint16_t)(0x81e))));
    data_reg = (uint16_t)(mem_rd16(0xA85CU, (uint16_t)(0x820)));
    mode_val = (uint16_t)(acc);
    chan_idx = (uint16_t)(data_reg);
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x4U)) { goto L_011c; }
    goto L_079e;
L_011c:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_012f;
    case 1U: goto L_0334;
    case 2U: goto L_079e;
    case 3U: goto L_079e;
    case 4U: goto L_05e1;
    default: break;
    }
L_012f:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x44)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x44) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    { int16_t divisor = (int16_t)(mem_rd16(0xA85CU, (uint16_t)(0x824))); if (divisor != 0) { int32_t numer = ((int32_t)(int16_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA85CU, (uint16_t)(0x824))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    tmp_val = (uint16_t)(acc);
    if ((tmp_val) != (0xFA0U)) { goto L_0154; }
    tmp_val = (uint16_t)(0x1388U);
L_0154:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x44)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x44) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 2)));
    fp_offset = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 2))));
    fp_acc = (double)(int16_t)(mem_rd16(0xA85CU, (uint16_t)(0x826)));
    fp_acc = ((double)(int16_t)(mem_rd16(0xA85CU, (uint16_t)(0x826))) * fp_offset);
    fp_acc = (fp_acc / (double)(int16_t)(tmp_val));
    fp_val = (fp_acc);
    fp_acc = fp_val;
    cmp_lhs = ((fp_val) < (mem_fpu_rd64_bits(mem_rd64(0xA85CU, (uint16_t)(0x828))))) ? 0U : (((fp_val) > (mem_fpu_rd64_bits(mem_rd64(0xA85CU, (uint16_t)(0x828))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_018a; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA85CU, (uint16_t)(0x828)));
    goto L_01a1;
L_018a:;
    fp_acc = fp_val;
    cmp_lhs = ((fp_val) < (mem_fpu_rd64_bits(mem_rd64(0xA85CU, (uint16_t)(0x830))))) ? 0U : (((fp_val) > (mem_fpu_rd64_bits(mem_rd64(0xA85CU, (uint16_t)(0x830))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_01a5; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA85CU, (uint16_t)(0x830)));
L_01a1:;
    fp_val = (fp_acc);
L_01a5:;
    fp_acc = fp_val;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x44)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x44) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x12), (fp_val));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA85CU, (uint16_t)(0x838)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xA85CU, (uint16_t)(0x838))) * fp_val);
    fp_val = (fp_acc);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F7CB_0009(2U, frame_bp - 0x20, 0x1130U);
    acc = rom_memcpy_ds(5U, frame_bp - 0x4e, 0x1130U, frame_bp - 0x20, 0x1130U, 0x8U);
    cfg_word = (uint16_t)(0x47U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    err_code = (uint16_t)(acc);
    if ((attr_id) != (0x0U)) { goto L_0204; }
    entry_id = (uint16_t)(0x1U);
    goto L_0209;
L_0204:;
    entry_id = (uint16_t)(0x0U);
L_0209:;
    acc = call_bank1_api(0xD035U, 0x0000U, 0U, 0U, 0U, 0U); /* tbc_stop_and_sync */
    range_lo = (uint16_t)(acc);
    if ((mem_rd16(0xA85CU, (uint16_t)(0x872))) == (0x0U)) { goto L_0226; }
    acc = probe_cfg_eval_2(frame_bp - 0x4e, 0x1130U);
L_0226:;
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x54, 0x1130U, 0xEU, 0x1U);
    slot_idx = (uint16_t)(0x0U);
L_0244:;
    if ((int16_t)(slot_idx) < (int16_t)(0x8U)) { goto L_024d; }
    goto L_02e7;
L_024d:;
    step_cnt = (uint16_t)(0x1U);
    acc = param_wfm_attr_get(slot_idx, 0x1U, frame_bp - 0x22, 0x1130U);
    if ((step_cnt) != (0x0U)) { goto L_02e1; }
    acc = param_wfm_attr_get(slot_idx, 0x8U, frame_bp - 0x24, 0x1130U);
    if ((attr_val) == (0x2U)) { goto L_02e1; }
    acc = param_trace_state_get(slot_idx, 0x3U, frame_bp - 0x26, 0x1130U);
    acc = (uint16_t)(flags);
    if ((acc) != (attr_id)) { goto L_02e1; }
    acc = (uint16_t)(slot_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA85CU, (uint16_t)(0x844))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xA85CU, (uint16_t)(0x840))));
    data_reg = (uint16_t)(mem_rd16(0xA85CU, (uint16_t)(0x842)));
    acc = (uint16_t)((acc) + (0x28U));
    offset_val = (uint16_t)(acc);
    delta_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x9a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x9a) + 2U));
    acc = wfm_fpu_fpu_scale(slot_idx, mem_rd16(data_seg, (uint16_t)(dst_reg)), mem_rd16(data_seg, (uint16_t)(dst_reg)));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x9a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x9a) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
L_02e1:;
    slot_idx = (uint16_t)((slot_idx) + 1U);
    goto L_0244;
L_02e7:;
    acc = trig_ext_fpu_calc();
    acc = trig_holdoff_fpu_scale();
    acc = param_probe_cfg_get(0U, 0x1U, frame_bp - 0x86, 0x1130U);
    fp_acc = fp_delta;
    acc = rom_fpu_check_exception(0U);
    acc = cal_scale_fpu_calc_4(0U, 0U, 0U, 0U);
    fp_delta = (fp_delta);
    buf_len = (uint16_t)(0xFF9DU);
    acc = exec_cmd_001_trig_step_copy_buf(frame_bp - 0x96, 0x1130U);
    goto L_079e;
L_0334:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x44)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x44) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 2), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    acc = (uint16_t)(mem_rd16(0x2659U, 0x0048U));
    cur_val = (uint16_t)(acc);
    mem_wr16(0x2659U, 0x0048U, (uint16_t)(0x1U));
    if ((attr_id) != (0x0U)) { goto L_0371; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x44)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x44) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 2)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 2))) * mem_fpu_rd64_bits(mem_rd64(0xA85CU, (uint16_t)(0x84e))));
    dst_reg = (uint16_t)(0x0008U);
    data_seg = 0x2653U;
    mem_fpu_wr32(0x2653U, 0x0008U, (fp_acc));
    src_idx = (uint16_t)(0x1U);
    goto L_038b;
L_0371:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x44)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x44) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 2)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 2))) * mem_fpu_rd64_bits(mem_rd64(0xA85CU, (uint16_t)(0x84e))));
    dst_reg = (uint16_t)(0x000CU);
    data_seg = 0x2653U;
    mem_fpu_wr32(0x2653U, 0x000CU, (fp_acc));
    src_idx = (uint16_t)(0x0U);
L_038b:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x44)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x44) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    { int16_t divisor = (int16_t)(mem_rd16(0xA85CU, (uint16_t)(0x824))); if (divisor != 0) { int32_t numer = ((int32_t)(int16_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA85CU, (uint16_t)(0x824))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    tmp_val = (uint16_t)(acc);
    if ((tmp_val) != (0xFA0U)) { goto L_03aa; }
    tmp_val = (uint16_t)(0x1388U);
L_03aa:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x44)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x44) + 2U));
    fp_acc = (double)(int16_t)(mem_rd16(0xA85CU, (uint16_t)(0x826)));
    fp_acc = ((double)(int16_t)(mem_rd16(0xA85CU, (uint16_t)(0x826))) * mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 2))));
    fp_acc = (fp_acc / (double)(int16_t)(tmp_val));
    fp_min = (fp_acc);
    fp_acc = fp_min;
    cmp_lhs = ((fp_min) < (0.0)) ? 0U : (((fp_min) > (0.0)) ? 2U : 1U); cmp_rhs = 1U;
    fp_acc = fp_min;
    acc = rom_fpu_status_to_flags(0U);
    if ((cmp_lhs) == (cmp_rhs)) { goto L_03de; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA85CU, (uint16_t)(0x838)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xA85CU, (uint16_t)(0x838))) * fp_min);
    fp_min = (fp_acc);
L_03de:;
    fp_acc = fp_min;
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F7CB_0009(2U, frame_bp - 0x20, 0x1130U);
    acc = (uint16_t)(0x8U);
    acc = (uint16_t)(stack_sp);
    acc = (uint16_t)((acc) + (0x8U));
    acc = rom_memcpy_ds(5U, acc, 0x1130U, frame_bp - 0x20, 0x1130U, acc);
    acc = rom_sub_F7CB_0000(0U);
    fp_acc = (fp_min / mem_fpu_rd64_bits(mem_rd64(0xA85CU, (uint16_t)(0x838))));
    fp_min = (fp_acc);
    fp_acc = (double)(int16_t)(tmp_val);
    fp_acc = ((double)(int16_t)(tmp_val) * fp_min);
    fp_acc = (fp_acc / mem_fpu_rd64_bits(mem_rd64(0xA85CU, (uint16_t)(0x84e))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x44)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x44) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 2), (fp_acc));
    fp_acc = fp_min;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x12), (fp_min));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 2)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 2))) * mem_fpu_rd64_bits(mem_rd64(0xA85CU, (uint16_t)(0x85a))));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0xa), (fp_acc));
    dst_idx = (uint16_t)(0x46U);
    acc = rom_memcpy_ds(5U, frame_bp - 0x5c, 0x1130U, frame_bp - 0x20, 0x1130U, 0x8U);
    acc = call_bank1_api(0xD035U, 0x0000U, 0U, 0U, 0U, 0U); /* tbc_stop_and_sync */
    range_lo = (uint16_t)(acc);
    if ((mem_rd16(0xA85CU, (uint16_t)(0x872))) == (0x0U)) { goto L_0483; }
    acc = probe_cfg_eval_2(frame_bp - 0x5c, 0x1130U);
L_0483:;
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x60, 0x1130U, 0xCU, 0x1U);
    buf_len = (uint16_t)(0xFF9DU);
    if ((attr_id) != (0x0U)) { goto L_051e; }
    mem_wr16(0x2659U, 0x004AU, (uint16_t)(0x1U));
    acc = trig_holdoff_fpu_calc();
    acc = trig_holdoff_dispatch();
    acc = param_probe_cfg_get(acc, 0x1U, frame_bp - 0x86, 0x1130U);
    fp_acc = fp_delta;
    acc = rom_fpu_check_exception(0U);
    acc = cal_scale_fpu_calc_4(0U, 0U, 0U, 0U);
    fp_delta = (fp_delta);
    acc = exec_cmd_012_trig_step_copy_buf(frame_bp - 0x96, 0x1130U);
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x2659U;
    fp_acc = mem_fpu_rd64(0x2659U, 0x0000U);
    acc = rom_fpu_check_exception(0U);
    acc = cal_scale_fpu_calc_4(0U, 0U, 0U, 0U);
    fp_delta = (mem_fpu_rd64(0x2659U, 0x0000U));
    acc = exec_cmd_002_trig_lvl_copy_buf(frame_bp - 0x96, 0x1130U);
    goto L_05d4;
L_051e:;
    if ((mem_rd16(0x2659U, 0x004AU)) == (0x0U)) { goto L_052b; }
    goto L_05d4;
L_052b:;
    acc = trig_holdoff_dispatch_2();
    status = (uint16_t)(0x0U);
    tag_val = (uint16_t)(0x0U);
L_053a:;
    if ((int16_t)(tag_val) >= (int16_t)(0x8U)) { goto L_059a; }
    dst_reg = (uint16_t)(tag_val);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA85CU, (uint16_t)(0x86a))));
    data_seg = (uint16_t)(mem_rd16(0xA85CU, (uint16_t)(0x86c)));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg))) == (0x0U)) { goto L_0595; }
    status = (uint16_t)(0x1U);
    dst_reg = (uint16_t)(tag_val);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA85CU, (uint16_t)(0x86e))));
    data_seg = (uint16_t)(mem_rd16(0xA85CU, (uint16_t)(0x870)));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    acc = rom_fpu_check_exception(0U);
    acc = cal_scale_fpu_calc_4(0U, 0U, 0U, 0U);
    fp_delta = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg))));
    acc = (uint16_t)(tag_val);
    acc = (uint16_t)((acc) + 1U);
    hdr_word = (uint16_t)(acc);
    acc = exec_cmd_013_trig_lvl_copy_buf(frame_bp - 0x96, 0x1130U);
L_0595:;
    tag_val = (uint16_t)((tag_val) + 1U);
    goto L_053a;
L_059a:;
    if ((status) != (0x0U)) { goto L_05d4; }
    acc = ui_panel_process_2();
    acc = trace_desc_coord_3(attr_id);
    if ((range_lo) != (0x1U)) { goto L_05bb; }
    range_lo = (uint16_t)(0x2U);
L_05bb:;
    acc = param_timebase_set(0U, 0xDU, frame_bp - 0x46, 0x1130U);
    acc = ui_refresh_all_secondary();
L_05d4:;
    dst_reg = (uint16_t)(0x0048U);
    data_seg = 0x2659U;
    acc = (uint16_t)(cur_val);
    mem_wr16(0x2659U, 0x0048U, (uint16_t)(acc));
    goto L_079e;
L_05e1:;
    if ((attr_id) == (0x0U)) { goto L_05ef; }
    acc = rom_fatal_trap(0U);
    goto L_079e;
L_05ef:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x44)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x44) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x1a), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    if ((mem_rd16(0x2659U, 0x0048U)) != (0x0U)) { goto L_0615; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x44)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x44) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x1a)));
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x2659U;
    mem_fpu_wr64(0x2659U, 0x0000U, (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x1a)))));
L_0615:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x44)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x44) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x1a)));
    acc = rom_fpu_check_exception(0U);
    acc = trig_lvl_dispatch_2(0U, 0U, 0U, 0U, 0U);
    fp_scale = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x1a))));
    rec_seg = (uint16_t)(0x0U);
L_0635:;
    if ((int16_t)(rec_seg) >= (int16_t)(0x8U)) { goto L_066e; }
    acc = param_cursor_cfg_get(rec_seg, 0x11U, frame_bp - 0x26, 0x1130U);
    if ((flags) != (0x0U)) { goto L_0669; }
    acc = param_cursor_cfg_set(rec_seg, 0x1DU, frame_bp - 0x18, 0x1130U);
L_0669:;
    rec_seg = (uint16_t)((rec_seg) + 1U);
    goto L_0635;
L_066e:;
    fp_acc = fp_scale;
    fp_acc = (fp_scale * mem_fpu_rd64_bits(mem_rd64(0xA85CU, (uint16_t)(0x838))));
    fp_scale = (fp_acc);
    fp_acc = fp_scale;
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F7CB_0009(2U, frame_bp - 0x36, 0x1130U);
    acc = rom_memcpy_ds(5U, frame_bp - 0x68, 0x1130U, frame_bp - 0x36, 0x1130U, 0x8U);
    col_idx = (uint16_t)(0x48U);
    acc = call_bank1_api(0xD035U, 0x0000U, 0U, 0U, 0U, 0U); /* tbc_stop_and_sync */
    range_lo = (uint16_t)(acc);
    if ((mem_rd16(0xA85CU, (uint16_t)(0x872))) == (0x0U)) { goto L_06ca; }
    acc = probe_cfg_eval_3(frame_bp - 0x68, 0x1130U);
L_06ca:;
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x6a, 0x1130U, 0xAU, 0x1U);
    acc = trig_holdoff_dispatch_2();
    status = (uint16_t)(0x0U);
    tag_val = (uint16_t)(0x0U);
L_06f2:;
    if ((int16_t)(tag_val) >= (int16_t)(0x8U)) { goto L_075b; }
    dst_reg = (uint16_t)(tag_val);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA85CU, (uint16_t)(0x86a))));
    data_seg = (uint16_t)(mem_rd16(0xA85CU, (uint16_t)(0x86c)));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg))) == (0x0U)) { goto L_0756; }
    status = (uint16_t)(0x1U);
    acc = param_scale_engine_get(tag_val, 0U, frame_bp - 0x72, 0x1130U);
    fp_acc = fp_max;
    acc = rom_fpu_check_exception(0U);
    acc = cal_scale_fpu_calc_4(0U, 0U, 0U, 0U);
    fp_delta = (fp_max);
    acc = (uint16_t)(tag_val);
    acc = (uint16_t)((acc) + 1U);
    hdr_word = (uint16_t)(acc);
    buf_len = (uint16_t)(0xFF9DU);
    acc = exec_cmd_013_trig_lvl_copy_buf(frame_bp - 0x96, 0x1130U);
L_0756:;
    tag_val = (uint16_t)((tag_val) + 1U);
    goto L_06f2;
L_075b:;
    if ((status) != (0x0U)) { goto L_078a; }
    acc = ui_panel_process_2();
    if ((range_lo) != (0x1U)) { goto L_0771; }
    range_lo = (uint16_t)(0x2U);
L_0771:;
    acc = param_timebase_set(0U, 0xDU, frame_bp - 0x46, 0x1130U);
    acc = ui_refresh_all_secondary();
L_078a:;
    acc = trace_desc_coord_3(0U);
    mem_wr16(0x2659U, 0x004AU, (uint16_t)(0x0U));
L_079e:;
    return acc;
}

/* ============================================================================
 * A85C:07A4 (phys 0xA8D64..0xA8D9F, size=60B)
 * Probe attenuation & coupling class (Class 31): eval
 * ============================================================================ */
uint16_t probe_cfg_eval_2(uint16_t chan_id, uint16_t item_idx)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA85CU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)chan_id; (void)item_idx;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 6))) != (0x0U)) { goto L_07c6; }
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 4))) != (0x0U)) { goto L_07c6; }
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2))) > (uint16_t)(0xFU)) { goto L_07c6; }
    if ((uint16_t)(cmp_lhs) < (uint16_t)(cmp_rhs)) { goto L_07dc; }
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg))) <= (uint16_t)(0x4240U)) { goto L_07dc; }
L_07c6:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x4240U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0xFU));
L_07dc:;
    return acc;
}

/* ============================================================================
 * A85C:07E0 (phys 0xA8DA0..0xA8DDC, size=61B)
 * Probe attenuation & coupling class (Class 31): eval
 * ============================================================================ */
uint16_t probe_cfg_eval_3(uint16_t chan_id, uint16_t item_idx)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA85CU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)chan_id; (void)item_idx;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 6))) != (0x0U)) { goto L_0803; }
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 4))) != (0x0U)) { goto L_0803; }
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2))) > (uint16_t)(0x5F5U)) { goto L_0803; }
    if ((uint16_t)(cmp_lhs) < (uint16_t)(cmp_rhs)) { goto L_0819; }
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg))) <= (uint16_t)(0xE100U)) { goto L_0819; }
L_0803:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0xE100U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x5F5U));
L_0819:;
    return acc;
}

/* ============================================================================
 * A8E4:0000 (phys 0xA8E40..0xA90FC, size=701B)
 * Parameter DB Class 39 (graticule) GET handler
 * ============================================================================ */
uint16_t param_graticule_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA8E4U, ext_seg = 0xA8E4U;
    (void)attr_id;
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x13U)) { goto L_0013; }
    goto L_02b7;
L_0013:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0044;
    case 1U: goto L_0057;
    case 2U: goto L_005c;
    case 3U: goto L_0061;
    case 4U: goto L_0066;
    case 5U: goto L_006b;
    case 6U: goto L_008d;
    case 7U: goto L_0161;
    case 8U: goto L_0260;
    case 9U: goto L_0269;
    case 10U: goto L_0260;
    case 11U: goto L_0272;
    case 12U: goto L_0260;
    case 13U: goto L_0272;
    case 14U: goto L_027b;
    case 15U: goto L_0284;
    case 16U: goto L_027b;
    case 17U: goto L_028d;
    case 18U: goto L_0260;
    case 19U: goto L_02b0;
    default: break;
    }
L_0044:;
    acc = (uint16_t)((acc) - (acc));
L_0046:;
    acc = rom_sub_F74C_0086(1U, acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
L_0052:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_02b7;
L_0057:;
    acc = (uint16_t)(0x1U);
    goto L_0046;
L_005c:;
    acc = (uint16_t)(0x2U);
    goto L_0046;
L_0061:;
    acc = (uint16_t)(0x3U);
    goto L_0046;
L_0066:;
    acc = (uint16_t)(0x4U);
    goto L_0046;
L_006b:;
    acc = rom_sub_F74C_0086(1U, 0x5U);
L_0077:;
    step_cnt = (uint16_t)(acc);
    if ((int16_t)(step_cnt) < (int16_t)(0x64U)) { goto L_0085; }
    acc = (uint16_t)((acc) - (0x64U));
    goto L_0077;
L_0085:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(step_cnt);
    goto L_0052;
L_008d:;
    acc = rom_sub_F74C_0086(1U, 0U);
    status = (uint16_t)(acc);
    acc = rom_sub_F74C_0086(1U, 0x1U);
    slot_idx = (uint16_t)(acc);
    acc = rom_sub_F74C_0086(1U, 0x2U);
    cur_val = (uint16_t)(acc);
    acc = rom_str_copy(4U, val_off, val_seg, 0x40CU, 0xA8E4U);
    if ((int16_t)(status) >= (int16_t)(0xAU)) { goto L_00d9; }
    attr_val = (uint16_t)(0x1U);
    goto L_00de;
L_00d9:;
    attr_val = (uint16_t)(0x0U);
L_00de:;
    acc = (uint16_t)(attr_val);
    acc = (uint16_t)((acc) + (val_off));
    acc = rom_sprintf_fmt(5U, acc, val_seg, 0x415U, 0xA8E4U, status);
    if ((int16_t)(slot_idx) >= (int16_t)(0xAU)) { goto L_0106; }
    attr_val = (uint16_t)(0x4U);
    goto L_010b;
L_0106:;
    attr_val = (uint16_t)(0x3U);
L_010b:;
    acc = (uint16_t)(attr_val);
    acc = (uint16_t)((acc) + (val_off));
    acc = rom_sprintf_fmt(5U, acc, val_seg, 0x418U, 0xA8E4U, slot_idx);
    if ((int16_t)(cur_val) >= (int16_t)(0xAU)) { goto L_0133; }
    attr_val = (uint16_t)(0x7U);
    goto L_0138;
L_0133:;
    attr_val = (uint16_t)(0x6U);
L_0138:;
    acc = (uint16_t)(attr_val);
    acc = (uint16_t)((acc) + (val_off));
    acc = rom_sprintf_fmt(5U, acc, val_seg, 0x41BU, 0xA8E4U, cur_val);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 2), (uint8_t)(0x3AU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 5), (uint8_t)(0x3AU));
    goto L_02b7;
L_0161:;
    acc = rom_sub_F74C_0086(1U, 0x3U);
    tmp_val = (uint16_t)(acc);
    acc = rom_sub_F74C_0086(1U, 0x4U);
    limit_val = (uint16_t)(acc);
    acc = rom_sub_F74C_0086(1U, 0x5U);
L_018b:;
    step_cnt = (uint16_t)(acc);
    if ((int16_t)(step_cnt) < (int16_t)(0x64U)) { goto L_0199; }
    acc = (uint16_t)((acc) - (0x64U));
    goto L_018b;
L_0199:;
    acc = rom_str_copy(4U, val_off, val_seg, 0x41EU, 0xA8E4U);
    if ((int16_t)(limit_val) >= (int16_t)(0xAU)) { goto L_01b9; }
    attr_val = (uint16_t)(0x1U);
    goto L_01be;
L_01b9:;
    attr_val = (uint16_t)(0x0U);
L_01be:;
    acc = (uint16_t)(attr_val);
    acc = (uint16_t)((acc) + (val_off));
    acc = rom_sprintf_fmt(5U, acc, val_seg, 0x428U, 0xA8E4U, limit_val);
    if ((int16_t)(tmp_val) >= (int16_t)(0x1U)) { goto L_01e6; }
    tmp_val = (uint16_t)(0x1U);
    goto L_01f1;
L_01e6:;
    if ((int16_t)(tmp_val) <= (int16_t)(0xCU)) { goto L_0200; }
    tmp_val = (uint16_t)(0xCU);
L_01f1:;
    acc = rom_sub_F74C_0039(2U, 0x3U, tmp_val);
L_0200:;
    acc = (uint16_t)(tmp_val);
    acc = (uint16_t)((acc) - 1U);
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (mem_rd16(0xA8E4U, (uint16_t)(0x404))));
    acc = (uint16_t)(val_off);
    acc = (uint16_t)((acc) + (0x3U));
    acc = rom_str_copy(4U, acc, val_seg, acc, mem_rd16(0xA8E4U, (uint16_t)(0x406)));
    if ((int16_t)(step_cnt) >= (int16_t)(0xAU)) { goto L_0233; }
    attr_val = (uint16_t)(0x8U);
    goto L_0238;
L_0233:;
    attr_val = (uint16_t)(0x7U);
L_0238:;
    acc = (uint16_t)(attr_val);
    acc = (uint16_t)((acc) + (val_off));
    acc = rom_sprintf_fmt(5U, acc, val_seg, 0x42BU, 0xA8E4U, step_cnt);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 2), (uint8_t)(0x2DU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 6), (uint8_t)(0x2DU));
    goto L_02b7;
L_0260:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    goto L_02b7;
L_0269:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x17U));
    goto L_02b7;
L_0272:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x3BU));
    goto L_02b7;
L_027b:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x1U));
    goto L_02b7;
L_0284:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0xCU));
    goto L_02b7;
L_028d:;
    acc = rom_sub_F74C_0086(1U, 0x3U);
    src_reg = (uint16_t)(acc);
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)((src_reg) + (mem_rd16(0xA8E4U, (uint16_t)(0x408))));
    ext_seg = (uint16_t)(mem_rd16(0xA8E4U, (uint16_t)(0x40a)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    goto L_0052;
L_02b0:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x63U));
L_02b7:;
    return acc;
}

/* ============================================================================
 * A8E4:02BD (phys 0xA90FD..0xA91E1, size=229B)
 * Parameter DB Class 39 (graticule) SET handler
 * ============================================================================ */
uint16_t param_graticule_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA8E4U;
    (void)attr_id; (void)val_off; (void)val_seg; (void)status;
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x5U)) { goto L_02d0; }
    goto L_039c;
L_02d0:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_02e5;
    case 1U: goto L_0307;
    case 2U: goto L_031f;
    case 3U: goto L_0337;
    case 4U: goto L_034f;
    case 5U: goto L_0367;
    default: break;
    }
L_02e5:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = rom_sub_F74C_0039(2U, 0U, mem_rd16(data_seg, (uint16_t)(dst_reg)));
    slot_idx = (uint16_t)(0x26U);
L_02fa:;
    cur_val = (uint16_t)(0x24U);
    tmp_val = (uint16_t)(0x2CU);
    goto L_038b;
L_0307:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = rom_sub_F74C_0039(2U, 0x1U, mem_rd16(data_seg, (uint16_t)(dst_reg)));
    slot_idx = (uint16_t)(0x27U);
    goto L_02fa;
L_031f:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = rom_sub_F74C_0039(2U, 0x2U, mem_rd16(data_seg, (uint16_t)(dst_reg)));
    slot_idx = (uint16_t)(0x28U);
    goto L_02fa;
L_0337:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = rom_sub_F74C_0039(2U, 0x3U, mem_rd16(data_seg, (uint16_t)(dst_reg)));
    slot_idx = (uint16_t)(0x2AU);
    goto L_0381;
L_034f:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = rom_sub_F74C_0039(2U, 0x4U, mem_rd16(data_seg, (uint16_t)(dst_reg)));
    slot_idx = (uint16_t)(0x2BU);
    goto L_0381;
L_0367:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    status = (uint16_t)(acc);
    acc = rom_sub_F74C_0039(2U, 0x5U, acc);
    slot_idx = (uint16_t)(0x29U);
L_0381:;
    cur_val = (uint16_t)(0x25U);
    tmp_val = (uint16_t)(0x2DU);
L_038b:;
    acc = graticule_cfg_apply_param(slot_idx, cur_val, tmp_val);
L_039c:;
    return acc;
}

/* ============================================================================
 * A8E4:03A2 (phys 0xA91E2..0xA91EA, size=9B)
 * Graticule style/illumination class (Class 39): get_state
 * ============================================================================ */
uint16_t graticule_cfg_get_state(void)
{
    uint16_t acc = 0U;
    return acc;
}

/* ============================================================================
 * A8E4:03AB (phys 0xA91EB..0xA9243, size=89B)
 * Graticule style/illumination class (Class 39): apply_param
 * ============================================================================ */
uint16_t graticule_cfg_apply_param(uint16_t win_id, uint16_t elem_id, uint16_t pos_x)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)status;
    status = (uint16_t)(0x1U);
    acc = call_bank1_api(0xAAE8U, 0x0040U, 0x17U, 0x3U, win_id, frame_bp - 2); /* param_db_set */
    acc = call_bank1_api(0xAAE8U, 0x0040U, 0x17U, 0x3U, elem_id, frame_bp - 2); /* param_db_set */
    acc = call_bank1_api(0xAAE8U, 0x0040U, 0x17U, 0x3U, pos_x, frame_bp - 2); /* param_db_set */
    return acc;
}

/* ============================================================================
 * A927:0000 (phys 0xA9270..0xA92A5, size=54B)
 * Cursor mode & tracking class (Class 35): eval
 * ============================================================================ */
uint16_t cursor_cfg_eval(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx)
{
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA927U;
    (void)chan_id; (void)slot_idx;
    if ((int16_t)(meas_id) < (int16_t)(0x0U)) { goto L_0030; }
    if ((int16_t)(meas_id) >= (int16_t)(0x8U)) { goto L_0030; }
    acc = (uint16_t)(meas_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA927U, (uint16_t)(0x748))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xA927U, (uint16_t)(0x744))));
    data_reg = (uint16_t)(mem_rd16(0xA927U, (uint16_t)(0x746)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
    acc = (uint16_t)(0x1U);
    goto L_0032;
L_0030:;
    acc = (uint16_t)((acc) - (acc));
L_0032:;
    return acc;
}

/* ============================================================================
 * A927:0036 (phys 0xA92A6..0xA932B, size=134B)
 * Cursor mode & tracking class (Class 35): fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t cursor_cfg_fpu_calc(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off)
{
    uint16_t limit_val = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA927U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)slot_idx; (void)out_off; (void)fp_tmp;
    dst_reg = (uint16_t)(0x1C42U);
    data_seg = 0x3C00U;
    dst_reg = (uint16_t)((dst_reg) + (meas_id));
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg))) != (0x0U)) { goto L_00b6; }
    acc = acq_main_copy_buf(meas_id, frame_bp - 0xb6, 0x1130U, 0U);
    acc = (uint16_t)(chan_id);
    if ((acc) == (0x2AU)) { goto L_006f; }
    if ((acc) == (0x2CU)) { goto L_0076; }
    goto L_00b6;
L_006f:;
    fp_acc = (double)(int16_t)(status);
    goto L_00b0;
L_0076:;
    acc = cal_mgr_fpu_calc(frame_bp - 0xb6, 0x1130U);
    tmp_val = (uint16_t)(acc);
    acc = param_vertical_cfg_get(tmp_val, 0x8U, frame_bp - 0xba, 0x1130U);
    if ((limit_val) != (0x0U)) { goto L_00aa; }
    fp_acc = 1.0;
    goto L_00b0;
L_00aa:;
    fp_acc = (double)(int16_t)(mem_rd16(0xA927U, (uint16_t)(0x74e)));
L_00b0:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (fp_acc));
L_00b6:;
    return acc;
}

/* ============================================================================
 * A927:00BC (phys 0xA932C..0xA96A3, size=888B)
 * Parameter DB Class 35 (cursor_cfg) GET handler
 * ============================================================================ */
uint16_t param_cursor_cfg_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA927U, ext_seg = 0xA927U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp;
    if ((int16_t)(attr_id) < (int16_t)(0x8U)) { goto L_00e1; }
    acc = cursor_cfg_fpu_calc(attr_id, obj_id, val_off, val_seg);
    goto L_042e;
L_00e1:;
    acc = (uint16_t)(attr_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA927U, (uint16_t)(0x748))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xA927U, (uint16_t)(0x744))));
    data_reg = (uint16_t)(mem_rd16(0xA927U, (uint16_t)(0x746)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x30U)) { goto L_0104; }
    goto L_042e;
L_0104:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_016f;
    case 1U: goto L_017d;
    case 2U: goto L_0189;
    case 3U: goto L_0195;
    case 4U: goto L_01a1;
    case 5U: goto L_01ad;
    case 6U: goto L_01b9;
    case 7U: goto L_01c5;
    case 8U: goto L_01d1;
    case 9U: goto L_01d1;
    case 10U: goto L_01d1;
    case 11U: goto L_01d1;
    case 12U: goto L_01d1;
    case 13U: goto L_01d1;
    case 14U: goto L_01d1;
    case 15U: goto L_01d1;
    case 16U: goto L_01fb;
    case 17U: goto L_0208;
    case 18U: goto L_01ee;
    case 19U: goto L_0215;
    case 20U: goto L_0222;
    case 21U: goto L_022f;
    case 22U: goto L_023c;
    case 23U: goto L_0276;
    case 24U: goto L_0283;
    case 25U: goto L_0309;
    case 26U: goto L_0316;
    case 27U: goto L_0330;
    case 28U: goto L_0339;
    case 29U: goto L_03be;
    case 30U: goto L_03da;
    case 31U: goto L_03cd;
    case 32U: goto L_0290;
    case 33U: goto L_0299;
    case 34U: goto L_02b0;
    case 35U: goto L_02ba;
    case 36U: goto L_02f7;
    case 37U: goto L_02ee;
    case 38U: goto L_02f7;
    case 39U: goto L_0300;
    case 40U: goto L_03e9;
    case 41U: goto L_03f1;
    case 42U: goto L_03f9;
    case 43U: goto L_0402;
    case 44U: goto L_040b;
    case 45U: goto L_0346;
    case 46U: goto L_0380;
    case 47U: goto L_0414;
    case 48U: goto L_0421;
    default: break;
    }
L_016f:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
L_0178:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_042e;
L_017d:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)));
    goto L_0178;
L_0189:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 4)));
    goto L_0178;
L_0195:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 6)));
    goto L_0178;
L_01a1:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 8)));
    goto L_0178;
L_01ad:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xa)));
    goto L_0178;
L_01b9:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xc)));
    goto L_0178;
L_01c5:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xe)));
    goto L_0178;
L_01d1:;
    acc = (uint16_t)(obj_id);
    acc = (uint16_t)((acc) - (0x8U));
    tmp_val = (uint16_t)(acc);
    src_reg = (uint16_t)(tmp_val);
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)((src_reg) + (slot_idx));
    ext_seg = (uint16_t)(status);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x10)));
    goto L_0178;
L_01ee:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x24)));
    goto L_0178;
L_01fb:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x20)));
    goto L_0178;
L_0208:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x22)));
    goto L_0178;
L_0215:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x26)));
    goto L_0178;
L_0222:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x28)));
    goto L_0178;
L_022f:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x2a)));
    goto L_0178;
L_023c:;
    acc = param_channel_cfg_get(attr_id, 0x4U, frame_bp - 0xa, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x28)));
    step_cnt = (uint16_t)(acc);
    if ((step_cnt) != (0x1000U)) { goto L_0265; }
    step_cnt = (uint16_t)(0x1400U);
L_0265:;
    fp_acc = (double)(int16_t)(step_cnt);
    fp_acc = ((double)(int16_t)(step_cnt) * mem_fpu_rd64_bits(mem_rd64(0xA927U, (uint16_t)(0x750))));
    fp_acc = (fp_acc / (double)(int16_t)(limit_val));
    goto L_0428;
L_0276:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x2c)));
    goto L_0178;
L_0283:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x2e)));
    goto L_0178;
L_0290:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA927U, (uint16_t)(0x750)));
    goto L_0428;
L_0299:;
    acc = trig_mode_process(attr_id);
    acc = rom_fpu_load_i16(1U, acc);
    goto L_0428;
L_02b0:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    goto L_042e;
L_02ba:;
    acc = param_channel_cfg_get(attr_id, 0x4U, frame_bp - 0xa, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x28)));
    acc = (uint16_t)((acc) - (limit_val));
    step_cnt = (uint16_t)(acc);
    if ((int16_t)(step_cnt) >= (int16_t)(0x0U)) { goto L_02e5; }
    step_cnt = (uint16_t)(0x0U);
L_02e5:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(step_cnt);
    goto L_0178;
L_02ee:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA927U, (uint16_t)(0x758)));
    goto L_0428;
L_02f7:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA927U, (uint16_t)(0x760)));
    goto L_0428;
L_0300:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA927U, (uint16_t)(0x768)));
    goto L_0428;
L_0309:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x30)));
    goto L_0178;
L_0316:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x32)));
L_031d:;
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    goto L_0178;
L_0330:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x3a)));
    goto L_031d;
L_0339:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x4a)));
    goto L_0178;
L_0346:;
    acc = param_inst_master_get(0U, 0x28U, frame_bp - 6, 0x1130U);
    if ((cur_val) == (0x9U)) { goto L_036c; }
    if ((cur_val) == (0x5U)) { goto L_036c; }
    if ((cur_val) != (0x4U)) { goto L_0339; }
L_036c:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x4a)));
    if ((acc) != (0x7U)) { goto L_0339; }
L_0377:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(cur_val);
    goto L_0178;
L_0380:;
    acc = param_inst_master_get(0U, 0x28U, frame_bp - 6, 0x1130U);
    if ((cur_val) == (0x9U)) { goto L_03a6; }
    if ((cur_val) == (0x5U)) { goto L_03a6; }
    if ((cur_val) != (0x4U)) { goto L_03b1; }
L_03a6:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x4a)));
    if ((acc) == (0x7U)) { goto L_0377; }
L_03b1:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x4e)));
    goto L_0178;
L_03be:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x42)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x42)))));
    goto L_042e;
L_03cd:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x4c)));
    goto L_0178;
L_03da:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x4c)));
    fp_acc = ((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x4c))) / mem_fpu_rd64_bits(mem_rd64(0xA927U, (uint16_t)(0x770))));
    goto L_0428;
L_03e9:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA927U, (uint16_t)(0x778)));
    goto L_0428;
L_03f1:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA927U, (uint16_t)(0x780)));
    goto L_0428;
L_03f9:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x50)));
    goto L_0428;
L_0402:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x54)));
    goto L_0428;
L_040b:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x58)));
    goto L_0428;
L_0414:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x5c)));
    goto L_0178;
L_0421:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x5e)));
L_0428:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (fp_acc));
L_042e:;
    return acc;
}

/* ============================================================================
 * A927:0434 (phys 0xA96A4..0xA96F8, size=85B)
 * Cursor mode & tracking class (Class 35): fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t cursor_cfg_fpu_calc_2(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA927U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)slot_idx; (void)out_off; (void)status; (void)fp_acc; (void)fp_tmp;
    dst_reg = (uint16_t)(0x1C42U);
    data_seg = 0x3C00U;
    dst_reg = (uint16_t)((dst_reg) + (meas_id));
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg))) != (0x0U)) { goto L_0483; }
    acc = acq_main_copy_buf(meas_id, frame_bp - 0xb6, 0x1130U, 0x1U);
    acc = (uint16_t)(chan_id);
    if ((acc) != (0x2AU)) { goto L_0472; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    status = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))));
L_0472:;
    acc = acq_main_copy_buf_2(meas_id, frame_bp - 0xb6, 0x1130U);
L_0483:;
    return acc;
}

/* ============================================================================
 * A927:0489 (phys 0xA96F9..0xA99B2, size=698B)
 * Parameter DB Class 35 (cursor_cfg) SET handler
 * ============================================================================ */
uint16_t param_cursor_cfg_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA927U, ext_seg = 0xA927U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)limit_val; (void)status; (void)fp_tmp;
    if ((int16_t)(attr_id) < (int16_t)(0x8U)) { goto L_04ae; }
    acc = cursor_cfg_fpu_calc_2(attr_id, obj_id, val_off, val_seg);
L_04a8:;
    goto L_073d;
L_04ae:;
    acc = (uint16_t)(attr_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA927U, (uint16_t)(0x748))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xA927U, (uint16_t)(0x744))));
    data_reg = (uint16_t)(mem_rd16(0xA927U, (uint16_t)(0x746)));
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x30U)) { goto L_04d1; }
    goto L_073d;
L_04d1:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_053c;
    case 1U: goto L_054a;
    case 2U: goto L_0559;
    case 3U: goto L_0568;
    case 4U: goto L_0577;
    case 5U: goto L_0586;
    case 6U: goto L_0595;
    case 7U: goto L_05a4;
    case 8U: goto L_05b3;
    case 9U: goto L_05b3;
    case 10U: goto L_05b3;
    case 11U: goto L_05b3;
    case 12U: goto L_05b3;
    case 13U: goto L_05b3;
    case 14U: goto L_05b3;
    case 15U: goto L_05b3;
    case 16U: goto L_0611;
    case 17U: goto L_0620;
    case 18U: goto L_0602;
    case 19U: goto L_062f;
    case 20U: goto L_063e;
    case 21U: goto L_073d;
    case 22U: goto L_073d;
    case 23U: goto L_073d;
    case 24U: goto L_073d;
    case 25U: goto L_066c;
    case 26U: goto L_073d;
    case 27U: goto L_073d;
    case 28U: goto L_073d;
    case 29U: goto L_067b;
    case 30U: goto L_073d;
    case 31U: goto L_068b;
    case 32U: goto L_073d;
    case 33U: goto L_073d;
    case 34U: goto L_073d;
    case 35U: goto L_073d;
    case 36U: goto L_073d;
    case 37U: goto L_073d;
    case 38U: goto L_073d;
    case 39U: goto L_073d;
    case 40U: goto L_073d;
    case 41U: goto L_073d;
    case 42U: goto L_06f5;
    case 43U: goto L_0704;
    case 44U: goto L_0713;
    case 45U: goto L_073d;
    case 46U: goto L_073d;
    case 47U: goto L_0722;
    case 48U: goto L_0730;
    default: break;
    }
L_053c:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_073d;
L_054a:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(acc));
    goto L_073d;
L_0559:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(acc));
    goto L_073d;
L_0568:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(acc));
    goto L_073d;
L_0577:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(acc));
    goto L_073d;
L_0586:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(acc));
    goto L_073d;
L_0595:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(acc));
    goto L_073d;
L_05a4:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xe), (uint16_t)(acc));
    goto L_073d;
L_05b3:;
    acc = (uint16_t)(obj_id);
    acc = (uint16_t)((acc) - (0x8U));
    slot_idx = (uint16_t)(acc);
    dst_reg = (uint16_t)(slot_idx);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (tmp_val));
    data_seg = (uint16_t)(cur_val);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg))) != (0x0U)) { goto L_05f4; }
    status = (uint16_t)(0x0U);
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)((acc) + (0x14U));
    acc = param_channel_cfg_set(attr_id, acc, frame_bp - 2, 0x1130U);
    goto L_04a8;
L_05f4:;
    acc = trig_ext_fpu_scale(slot_idx);
    goto L_073d;
L_0602:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x24), (uint16_t)(acc));
    goto L_073d;
L_0611:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x20), (uint16_t)(acc));
    goto L_073d;
L_0620:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x22), (uint16_t)(acc));
    goto L_073d;
L_062f:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x26), (uint16_t)(acc));
    goto L_073d;
L_063e:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x28))) <= (int16_t)(0x0U)) { goto L_065d; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = wfm_fpu_fpu_scale(attr_id, mem_rd16(data_seg, (uint16_t)(dst_reg + 0x28)), mem_rd16(data_seg, (uint16_t)(dst_reg)));
L_065d:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x28), (uint16_t)(acc));
    goto L_073d;
L_066c:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x30), (uint16_t)(acc));
    goto L_073d;
L_067b:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x42), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    goto L_073d;
L_068b:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x4c), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0144U));
    if ((acc) != (0x1U)) { goto L_06b8; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    fp_acc = (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x4c)));
    fp_acc = ((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x4c))) * mem_fpu_rd64_bits(mem_rd64(0xA927U, (uint16_t)(0x780))));
    fp_acc = (fp_acc * mem_fpu_rd64_bits(mem_rd64(0xA927U, (uint16_t)(0x78c))));
    goto L_06cb;
L_06b8:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    fp_acc = (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x4c)));
    fp_acc = ((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x4c))) * mem_fpu_rd64_bits(mem_rd64(0xA927U, (uint16_t)(0x794))));
    fp_acc = (fp_acc * mem_fpu_rd64_bits(mem_rd64(0xA927U, (uint16_t)(0x79c))));
L_06cb:;
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    limit_val = (uint16_t)(acc);
    acc = call_bank1_api(0xAAE8U, 0x0040U, 0x2U, 0x7U, attr_id, frame_bp - 0xa); /* param_db_set */
    goto L_073d;
L_06f5:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x50), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
    goto L_073d;
L_0704:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x54), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
    goto L_073d;
L_0713:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x58), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
    goto L_073d;
L_0722:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x5c), (uint16_t)(acc));
    goto L_073d;
L_0730:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x5e), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
L_073d:;
    return acc;
}

/* ============================================================================
 * A9A2:0000 (phys 0xA9A20..0xA9A8F, size=112B)
 * Cursor position class (Class 34): fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t cursor_pos_fpu_calc(void)
{
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x18DEU));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x18F2U));
    slot_idx = (uint16_t)(acc);
    if ((status) != (0x1U)) { goto L_0030; }
    if ((slot_idx) != (0x1U)) { goto L_0030; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA9A2U, (uint16_t)(0x598)));
    goto L_0062;
L_0030:;
    if ((status) == (0x3U)) { goto L_003c; }
    if ((status) != (0x4U)) { goto L_005c; }
L_003c:;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x18F6U));
    slot_idx = (uint16_t)(acc);
    if ((slot_idx) != (0x1U)) { goto L_0054; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA9A2U, (uint16_t)(0x5a4)));
    goto L_0062;
L_0054:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA9A2U, (uint16_t)(0x5ac)));
    goto L_0062;
L_005c:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA9A2U, (uint16_t)(0x5b4)));
L_0062:;
    fp_val = (fp_acc);
    fp_acc = fp_val;
    return acc;
}

/* ============================================================================
 * A9A2:0070 (phys 0xA9A90..0xA9BF7, size=360B)
 * Parameter DB Class 34 (cursor_pos) GET handler
 * ============================================================================ */
uint16_t param_cursor_pos_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA9A2U, ext_seg = 0xA9A2U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)attr_id; (void)val_off; (void)val_seg; (void)slot_idx; (void)status; (void)fp_tmp;
    acc = (uint16_t)(mem_rd16(0xA9A2U, (uint16_t)(0x590)));
    data_reg = (uint16_t)(mem_rd16(0xA9A2U, (uint16_t)(0x592)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x11U)) { goto L_0093; }
    goto L_01d2;
L_0093:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0146;
    case 1U: goto L_00c0;
    case 2U: goto L_00cf;
    case 3U: goto L_00ff;
    case 4U: goto L_0117;
    case 5U: goto L_012e;
    case 6U: goto L_013a;
    case 7U: goto L_00db;
    case 8U: goto L_010b;
    case 9U: goto L_00e7;
    case 10U: goto L_01d2;
    case 11U: goto L_00f3;
    case 12U: goto L_018c;
    case 13U: goto L_0164;
    case 14U: goto L_01bd;
    case 15U: goto L_01c7;
    case 16U: goto L_0152;
    case 17U: goto L_015b;
    default: break;
    }
L_00c0:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)));
L_00ca:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_01d2;
L_00cf:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 4)));
    goto L_00ca;
L_00db:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x14)));
    goto L_00ca;
L_00e7:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x18)));
    goto L_00ca;
L_00f3:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x1a)));
    goto L_00ca;
L_00ff:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 6)));
    goto L_00ca;
L_010b:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x16)));
    goto L_00ca;
L_0117:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 8)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 8))));
    acc = cursor_pos_fpu_calc();
    fp_acc = (fp_acc * fp_val);
    goto L_01cc;
L_012e:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x10)));
    goto L_00ca;
L_013a:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x12)));
    goto L_00ca;
L_0146:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    goto L_00ca;
L_0152:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    goto L_01d2;
L_015b:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0xFFFU));
    goto L_01d2;
L_0164:;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x18DEU));
    if ((uint16_t)(acc) > (uint16_t)(0x4U)) { goto L_01d2; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0183;
    case 1U: goto L_0183;
    case 2U: goto L_0152;
    case 3U: goto L_0183;
    case 4U: goto L_0183;
    default: break;
    }
L_0183:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x1AU));
    goto L_01d2;
L_018c:;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x18DEU));
    if ((uint16_t)(acc) > (uint16_t)(0x4U)) { goto L_01d2; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_01ab;
    case 1U: goto L_01ab;
    case 2U: goto L_01b4;
    case 3U: goto L_01ab;
    case 4U: goto L_01ab;
    default: break;
    }
L_01ab:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0xE6U));
    goto L_01d2;
L_01b4:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0xFFU));
    goto L_01d2;
L_01bd:;
    acc = cursor_pos_fpu_calc();
    fp_acc = -(fp_acc);
    goto L_01cc;
L_01c7:;
    acc = cursor_pos_fpu_calc();
L_01cc:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg), (fp_acc));
L_01d2:;
    return acc;
}

/* ============================================================================
 * A9A2:01D8 (phys 0xA9BF8..0xA9FAF, size=952B)
 * Parameter DB Class 34 (cursor_pos) SET handler
 * ============================================================================ */
uint16_t param_cursor_pos_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t attr_val = 0U;
    uint16_t flags = 0U;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t rec_off = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA9A2U, ext_seg = 0xA9A2U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)attr_id; (void)val_off; (void)val_seg; (void)flags; (void)limit_val; (void)rec_off; (void)slot_idx; (void)status; (void)fp_tmp;
    acc = (uint16_t)(mem_rd16(0xA9A2U, (uint16_t)(0x590)));
    data_reg = (uint16_t)(mem_rd16(0xA9A2U, (uint16_t)(0x592)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0xBU)) { goto L_01fb; }
    goto L_056e;
L_01fb:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_034b;
    case 1U: goto L_032d;
    case 2U: goto L_033c;
    case 3U: goto L_03e6;
    case 4U: goto L_0496;
    case 5U: goto L_04ef;
    case 6U: goto L_052d;
    case 7U: goto L_024a;
    case 8U: goto L_0435;
    case 9U: goto L_02b3;
    case 10U: goto L_056e;
    case 11U: goto L_021c;
    default: break;
    }
L_021c:;
    step_cnt = (uint16_t)(0x50U);
    src_reg = (uint16_t)(0x18E2U);
    ext_seg = 0x3C00U;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x18E0U));
    acc = (uint16_t)((acc) + (mem_rd16(0x3C00U, 0x18E2U)));
    limit_val = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    tmp_val = (uint16_t)(acc);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1a), (uint16_t)(acc));
    goto L_056e;
L_024a:;
    limit_val = (uint16_t)(0x4FU);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg))) != (0x0U)) { goto L_025e; }
    tmp_val = (uint16_t)(0x0U);
    goto L_0263;
L_025e:;
    tmp_val = (uint16_t)(0x1U);
L_0263:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x14), (uint16_t)(acc));
    acc = (uint16_t)(frame_bp - 0x10);
L_027b:;
    acc = rom_ipc_send(2U, 0xF00DU, acc);
    acc = param_cursor_pos_get(0U, 0x4U, frame_bp - 0xc, 0x1130U);
    acc = (uint16_t)(0x4U);
L_02a4:;
    acc = param_cursor_pos_set(0U, acc, 0U, 0U);
    goto L_056e;
L_02b3:;
    limit_val = (uint16_t)(0x51U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg))) != (0x0U)) { goto L_02c7; }
    tmp_val = (uint16_t)(0x0U);
    goto L_02cc;
L_02c7:;
    tmp_val = (uint16_t)(0x1U);
L_02cc:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x18), (uint16_t)(acc));
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x10, 0x1130U, 0x4U, 0x1U);
    acc = param_cursor_pos_get(0U, 0x4U, frame_bp - 0xc, 0x1130U);
    acc = param_cursor_pos_set(0U, 0x4U, frame_bp - 0xc, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x16)));
    step_cnt = (uint16_t)(acc);
    acc = (uint16_t)(0x8U);
    goto L_02a4;
L_032d:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(acc));
    goto L_056e;
L_033c:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(acc));
    goto L_056e;
L_034b:;
    fp_val = (double)(0x49U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((uint16_t)(acc) > (uint16_t)(0x4U)) { goto L_038e; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_036d;
    case 1U: goto L_0374;
    case 2U: goto L_037b;
    case 3U: goto L_0382;
    case 4U: goto L_0389;
    default: break;
    }
L_036d:;
    attr_val = (uint16_t)(0x0U);
    goto L_038e;
L_0374:;
    attr_val = (uint16_t)(0x1U);
    goto L_038e;
L_037b:;
    attr_val = (uint16_t)(0x2U);
    goto L_038e;
L_0382:;
    attr_val = (uint16_t)(0x3U);
    goto L_038e;
L_0389:;
    attr_val = (uint16_t)(0x4U);
L_038e:;
    if ((attr_val) != (0x2U)) { goto L_03a4; }
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    acc = (uint16_t)((acc) + (mem_rd16(ext_seg, (uint16_t)(src_reg + 2))));
    step_cnt = (uint16_t)(acc);
L_03a4:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = param_cursor_pos_get(0U, 0xCU, frame_bp - 0x10, 0x1130U);
    acc = param_cursor_pos_get(0U, 0xDU, frame_bp - 0xe, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x16);
    goto L_027b;
L_03e6:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_03f6; }
    if ((acc) == (0x1U)) { goto L_03fd; }
    goto L_0402;
L_03f6:;
    step_cnt = (uint16_t)(0x0U);
    goto L_0402;
L_03fd:;
    step_cnt = (uint16_t)(0x1U);
L_0402:;
    limit_val = (uint16_t)(0x4DU);
    acc = (uint16_t)(step_cnt);
    tmp_val = (uint16_t)(acc);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x10, 0x1130U, 0x4U, 0x1U);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(acc));
    goto L_056e;
L_0435:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    if ((acc) != (0x1U)) { goto L_0447; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
L_0447:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0457; }
    if ((acc) == (0x1U)) { goto L_045e; }
    goto L_0463;
L_0457:;
    step_cnt = (uint16_t)(0x0U);
    goto L_0463;
L_045e:;
    step_cnt = (uint16_t)(0x1U);
L_0463:;
    limit_val = (uint16_t)(0x52U);
    acc = (uint16_t)(step_cnt);
    tmp_val = (uint16_t)(acc);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x10, 0x1130U, 0x4U, 0x1U);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x16), (uint16_t)(acc));
    goto L_056e;
L_0496:;
    acc = cursor_pos_fpu_calc();
    fp_scale = (fp_acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg))) / fp_scale);
    fp_val = (fp_acc);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = disp_cursor_fpu_scale(0U, 0U, 0U, 0U);
    tmp_val = (uint16_t)(acc);
    rec_off = (uint16_t)(0x4EU);
    flags = (uint16_t)(acc);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x1a, 0x1130U, 0x4U, 0x1U);
    fp_acc = fp_val;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 8), (fp_val));
    goto L_056e;
L_04ef:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    tmp_val = (uint16_t)(acc);
    if ((tmp_val) != (0x1U)) { goto L_0504; }
    limit_val = (uint16_t)(0x4AU);
    goto L_0509;
L_0504:;
    limit_val = (uint16_t)(0x4BU);
L_0509:;
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x10, 0x1130U, 0x2U, 0x1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(tmp_val);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(acc));
    goto L_056e;
L_052d:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    step_cnt = (uint16_t)(acc);
    limit_val = (uint16_t)(0x4CU);
    if ((step_cnt) != (0x0U)) { goto L_0547; }
    tmp_val = (uint16_t)(0x1U);
    goto L_054c;
L_0547:;
    tmp_val = (uint16_t)(0xFFFFU);
L_054c:;
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x10, 0x1130U, 0x4U, 0x1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(step_cnt);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x12), (uint16_t)(acc));
L_056e:;
    acc = ui_panel_process_2();
    acc = trace_desc_coord_3(0U);
    acc = trace_desc_coord_3(0x1U);
    return acc;
}

/* ============================================================================
 * A9FF:0000 (phys 0xA9FF0..0xAA025, size=54B)
 * Scale axis A class (Class 25): eval
 * ============================================================================ */
uint16_t scale_a_eval(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA9FFU;
    (void)buf_off; (void)buf_seg;
    if ((int16_t)(wfm_id) < (int16_t)(0x0U)) { goto L_0030; }
    if ((int16_t)(wfm_id) >= (int16_t)(0x2U)) { goto L_0030; }
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA9FFU, (uint16_t)(0x3d6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xA9FFU, (uint16_t)(0x3d2))));
    data_reg = (uint16_t)(mem_rd16(0xA9FFU, (uint16_t)(0x3d4)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
    acc = (uint16_t)(0x1U);
    goto L_0032;
L_0030:;
    acc = (uint16_t)((acc) - (acc));
L_0032:;
    return acc;
}

/* ============================================================================
 * A9FF:0036 (phys 0xAA026..0xAA0CD, size=168B)
 * Parameter DB Class 25 (scale_a) GET handler
 * ============================================================================ */
uint16_t param_scale_a_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA9FFU, ext_seg = 0xA9FFU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)val_off; (void)val_seg; (void)slot_idx; (void)status; (void)fp_tmp;
    acc = (uint16_t)(attr_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA9FFU, (uint16_t)(0x3d6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xA9FFU, (uint16_t)(0x3d2))));
    data_reg = (uint16_t)(mem_rd16(0xA9FFU, (uint16_t)(0x3d4)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) > (uint16_t)(0x8U)) { goto L_00d8; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0079;
    case 1U: goto L_0086;
    case 2U: goto L_008f;
    case 3U: goto L_009b;
    case 4U: goto L_00a4;
    case 5U: goto L_00ad;
    case 6U: goto L_00b6;
    case 7U: goto L_00c2;
    case 8U: goto L_00cb;
    default: break;
    }
L_0079:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
L_0082:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_00d8;
L_0086:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 2)));
    goto L_00d2;
L_008f:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xa)));
    goto L_0082;
L_009b:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xc)));
    goto L_00d2;
L_00a4:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x14)));
    goto L_00d2;
L_00ad:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x1c)));
    goto L_00d2;
L_00b6:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x24)));
    goto L_0082;
L_00c2:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x26)));
    goto L_00d2;
L_00cb:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x2e)));
L_00d2:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg), (fp_acc));
L_00d8:;
    return acc;
}

/* ============================================================================
 * A9FF:00DE (phys 0xAA0CE..0xAA256, size=393B)
 * Parameter DB Class 25 (scale_a) SET handler
 * ============================================================================ */
uint16_t param_scale_a_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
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
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA9FFU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)val_off; (void)val_seg; (void)flags; (void)rec_off; (void)slot_idx; (void)status; (void)step_cnt; (void)cmp_lhs; (void)cmp_rhs;
    acc = (uint16_t)(attr_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA9FFU, (uint16_t)(0x3d6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xA9FFU, (uint16_t)(0x3d2))));
    data_reg = (uint16_t)(mem_rd16(0xA9FFU, (uint16_t)(0x3d4)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x8U)) { goto L_0109; }
L_0109:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0124;
    default: break;
    }
L_0124:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    limit_val = (uint16_t)(acc);
    acc = (uint16_t)(attr_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA9FFU, (uint16_t)(0x3d6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA9FFU, (uint16_t)(0x3d2))));
    data_seg = (uint16_t)(mem_rd16(0xA9FFU, (uint16_t)(0x3d4)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    tmp_val = (uint16_t)(acc);
    if ((tmp_val) != (0xFFFFU)) { goto L_014e; }
    goto L_01d1;
L_014e:;
    acc = param_trace_desc_get(tmp_val, 0x1U, frame_bp - 0x14, 0x1130U);
    if ((attr_val) != (0x3U)) { goto L_018c; }
    attr_val = (uint16_t)(0x0U);
    acc = param_trace_desc_set(tmp_val, 0x1U, frame_bp - 0x14, 0x1130U);
    acc = meas_db_coord_3(tmp_val);
L_018c:;
    step_cnt = (uint16_t)(0x4U);
    acc = param_channel_cfg_set(tmp_val, 0xAU, frame_bp - 0xe, 0x1130U);
    step_cnt = (uint16_t)(0x8U);
    cur_val = (uint16_t)(0x0U);
L_01af:;
    if ((int16_t)(cur_val) >= (int16_t)(0x8U)) { goto L_01d1; }
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((acc) + (0x1CU));
    acc = param_channel_cfg_set(tmp_val, acc, frame_bp - 0xe, 0x1130U);
    cur_val = (uint16_t)((cur_val) + 1U);
    goto L_01af;
L_01d1:;
    if ((limit_val) != (0xFFFFU)) { goto L_01da; }
L_01da:;
    step_cnt = (uint16_t)(0x8U);
    acc = param_channel_cfg_set(limit_val, 0xAU, frame_bp - 0xe, 0x1130U);
    step_cnt = (uint16_t)(0xCU);
    cur_val = (uint16_t)(0x0U);
L_01fd:;
    if ((int16_t)(cur_val) >= (int16_t)(0x8U)) { goto L_021f; }
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((acc) + (0x1CU));
    acc = param_channel_cfg_set(limit_val, acc, frame_bp - 0xe, 0x1130U);
    cur_val = (uint16_t)((cur_val) + 1U);
    goto L_01fd;
L_021f:;
    acc = (uint16_t)(limit_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA9FFU, (uint16_t)(0x3dc))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xA9FFU, (uint16_t)(0x3d8))));
    data_reg = (uint16_t)(mem_rd16(0xA9FFU, (uint16_t)(0x3da)));
    rec_off = (uint16_t)(acc);
    flags = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x1a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x1a) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x30)));
    cmp_lhs = (uint16_t)(acc); cmp_rhs = (uint16_t)(0x3U);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x28)));
    cmp_lhs = (uint16_t)(acc); cmp_rhs = (uint16_t)(0x800U);
    acc = rom_report_instrument_error(5U, 0x127U, acc, 0U, acc, 0xFFFFU);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x1a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x1a) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x30), (uint16_t)(0x0U));
    return acc;
}

/* ============================================================================
 * 9A35:FF07 (phys 0xAA257..0xAA347, size=241B)
 * Trace vertical gain & offset: coord
 * ============================================================================ */
uint16_t trace_gain_coord(uint16_t wfm_id)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9A35U;
    (void)attr_val; (void)limit_val; (void)step_cnt; (void)data_reg;
    goto L_ff4e;
    step_cnt = (uint16_t)(0x0U);
    cur_val = (uint16_t)(0x0U);
L_ff13:;
    if ((int16_t)(cur_val) >= (int16_t)(0x8U)) { goto L_ff35; }
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_cursor_cfg_set(tmp_val, acc, frame_bp - 0x12, 0x1130U);
    cur_val = (uint16_t)((cur_val) + 1U);
    goto L_ff13;
L_ff35:;
    attr_val = (uint16_t)(0x3U);
    acc = param_trace_desc_set(tmp_val, 0x1U, frame_bp - 0x16, 0x1130U);
L_ff4e:;
    limit_val = (uint16_t)(0x1U);
    acc = param_trace_desc_set(tmp_val, 0x21U, frame_bp - 0x10, 0x1130U);
    acc = param_trace_desc_set(tmp_val, 0x1FU, frame_bp - 0x10, 0x1130U);
    if ((wfm_id) != (0x1U)) { goto L_ff88; }
    slot_idx = (uint16_t)(0x0U);
    goto L_ff8d;
L_ff88:;
    slot_idx = (uint16_t)(0x1U);
L_ff8d:;
    acc = (uint16_t)(slot_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9A35U, (uint16_t)(0x3d6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9A35U, (uint16_t)(0x3d2))));
    data_seg = (uint16_t)(mem_rd16(0x9A35U, (uint16_t)(0x3d4)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (tmp_val)) { goto L_ffbb; }
    acc = (uint16_t)(slot_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9A35U, (uint16_t)(0x3d6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9A35U, (uint16_t)(0x3d2))));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0xFFFFU));
L_ffbb:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(tmp_val);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = ui_panel_ipc_send();
    if ((tmp_val) != (0xFFFFU)) { goto L_ffec; }
    acc = (uint16_t)(slot_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9A35U, (uint16_t)(0x3d6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9A35U, (uint16_t)(0x3d2))));
    data_seg = (uint16_t)(mem_rd16(0x9A35U, (uint16_t)(0x3d4)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0xFFFFU)) { goto L_ffec; }
L_ffec:;
    acc = ui_refresh_all_primary();
    acc = ui_refresh_all_secondary();
    return acc;
}

/* ============================================================================
 * AA3D:0000 (phys 0xAA3D0..0xAA499, size=202B)
 * Parameter DB Class 30 (horiz_cfg) GET handler
 * ============================================================================ */
uint16_t param_horiz_cfg_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAA3DU, ext_seg = 0xAA3DU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)val_off; (void)val_seg; (void)slot_idx; (void)status; (void)fp_tmp;
    acc = (uint16_t)(attr_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xAA3DU, (uint16_t)(0x220))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xAA3DU, (uint16_t)(0x21c))));
    data_reg = (uint16_t)(mem_rd16(0xAA3DU, (uint16_t)(0x21e)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0xAU)) { goto L_002b; }
    goto L_00c4;
L_002b:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_004a;
    case 1U: goto L_0067;
    case 2U: goto L_0079;
    case 3U: goto L_0087;
    case 4U: goto L_0093;
    case 5U: goto L_00a5;
    case 6U: goto L_00b7;
    case 7U: goto L_0052;
    case 8U: goto L_0070;
    case 9U: goto L_009c;
    case 10U: goto L_00ae;
    default: break;
    }
L_004a:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    goto L_00be;
L_0052:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
L_0058:;
    acc = rom_fpu_check_exception(0U);
    acc = cal_scale_fpu_calc_4(0U, 0U, 0U, 0U);
    goto L_00be;
L_0067:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 8)));
    goto L_00be;
L_0070:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 8)));
    goto L_0058;
L_0079:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x10)));
L_0083:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_00c4;
L_0087:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x12)));
    goto L_0083;
L_0093:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x1c)));
    goto L_00be;
L_009c:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x1c)));
    goto L_0058;
L_00a5:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x14)));
    goto L_00be;
L_00ae:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x14)));
    goto L_0058;
L_00b7:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x24)));
L_00be:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg), (fp_acc));
L_00c4:;
    return acc;
}

/* ============================================================================
 * AA3D:00CA (phys 0xAA49A..0xAA542, size=169B)
 * Parameter DB Class 30 (horiz_cfg) SET handler
 * ============================================================================ */
uint16_t param_horiz_cfg_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAA3DU, ext_seg = 0xAA3DU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)val_off; (void)val_seg; (void)slot_idx; (void)status; (void)fp_acc; (void)fp_tmp;
    acc = (uint16_t)(attr_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xAA3DU, (uint16_t)(0x220))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xAA3DU, (uint16_t)(0x21c))));
    data_reg = (uint16_t)(mem_rd16(0xAA3DU, (uint16_t)(0x21e)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) > (uint16_t)(0x6U)) { goto L_016d; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0109;
    case 1U: goto L_0117;
    case 2U: goto L_0126;
    case 3U: goto L_0134;
    case 4U: goto L_0142;
    case 5U: goto L_0151;
    case 6U: goto L_0160;
    default: break;
    }
L_0109:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    goto L_016d;
L_0117:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 8), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    goto L_016d;
L_0126:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(acc));
    goto L_016d;
L_0134:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x12), (uint16_t)(acc));
    goto L_016d;
L_0142:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x1c), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    goto L_016d;
L_0151:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x14), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    goto L_016d;
L_0160:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x24), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
L_016d:;
    return acc;
}

/* ============================================================================
 * AA3D:0173 (phys 0xAA543..0xAA590, size=78B)
 * Parameter DB Class 32 (horiz_ext) GET handler
 * ============================================================================ */
uint16_t param_horiz_ext_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAA3DU, ext_seg = 0xAA3DU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)val_off; (void)val_seg; (void)slot_idx; (void)status; (void)fp_acc; (void)fp_tmp;
    acc = (uint16_t)(attr_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xAA3DU, (uint16_t)(0x226))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xAA3DU, (uint16_t)(0x222))));
    data_reg = (uint16_t)(mem_rd16(0xAA3DU, (uint16_t)(0x224)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = (uint16_t)(obj_id);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_01a1; }
    if ((acc) == (0x1U)) { goto L_01ae; }
    goto L_01bb;
L_01a1:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_01bb;
L_01ae:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 2)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 2)))));
L_01bb:;
    return acc;
}

/* ============================================================================
 * AA3D:01C1 (phys 0xAA591..0xAA5EA, size=90B)
 * Parameter DB Class 32 (horiz_ext) SET handler
 * ============================================================================ */
uint16_t param_horiz_ext_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAA3DU, ext_seg = 0xAA3DU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)val_off; (void)val_seg; (void)slot_idx; (void)status; (void)fp_acc; (void)fp_tmp;
    if ((attr_id) == (0x0U)) { goto L_01d5; }
    if ((attr_id) != (0x1U)) { goto L_0215; }
L_01d5:;
    acc = (uint16_t)(attr_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xAA3DU, (uint16_t)(0x226))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xAA3DU, (uint16_t)(0x222))));
    data_reg = (uint16_t)(mem_rd16(0xAA3DU, (uint16_t)(0x224)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = (uint16_t)(obj_id);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_01fb; }
    if ((acc) == (0x1U)) { goto L_0208; }
    goto L_0215;
L_01fb:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_0215;
L_0208:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 2), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
L_0215:;
    return acc;
}

/* ============================================================================
 * AA60:0000 (phys 0xAA600..0xAA6A5, size=166B)
 * Parameter DB Class 38 (tdr_cal) GET handler
 * ============================================================================ */
uint16_t param_tdr_cal_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAA60U, ext_seg = 0xAA60U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)attr_id; (void)val_off; (void)val_seg; (void)fp_tmp;
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0xDU)) { goto L_0010; }
    goto L_00a2;
L_0010:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0035;
    case 1U: goto L_0044;
    case 2U: goto L_004b;
    case 3U: goto L_005b;
    case 4U: goto L_0062;
    case 5U: goto L_0069;
    case 6U: goto L_0070;
    case 7U: goto L_00a2;
    case 8U: goto L_0077;
    case 9U: goto L_007e;
    case 10U: goto L_0085;
    case 11U: goto L_008a;
    case 12U: goto L_0092;
    case 13U: goto L_009b;
    default: break;
    }
L_0035:;
    src_reg = (uint16_t)(0x1C0AU);
    ext_seg = 0x3C00U;
L_003a:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_00a2;
L_0044:;
    src_reg = (uint16_t)(0x1C0CU);
    ext_seg = 0x3C00U;
    goto L_003a;
L_004b:;
    dst_reg = (uint16_t)(0x1C0EU);
    data_seg = 0x3C00U;
L_0050:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
L_0053:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg), (fp_acc));
    goto L_00a2;
L_005b:;
    src_reg = (uint16_t)(0x1C16U);
    ext_seg = 0x3C00U;
    goto L_003a;
L_0062:;
    src_reg = (uint16_t)(0x1C18U);
    ext_seg = 0x3C00U;
    goto L_003a;
L_0069:;
    dst_reg = (uint16_t)(0x1C1AU);
    data_seg = 0x3C00U;
    goto L_0050;
L_0070:;
    src_reg = (uint16_t)(0x1C22U);
    ext_seg = 0x3C00U;
    goto L_003a;
L_0077:;
    src_reg = (uint16_t)(0x1C26U);
    ext_seg = 0x3C00U;
    goto L_003a;
L_007e:;
    src_reg = (uint16_t)(0x1C28U);
    ext_seg = 0x3C00U;
    goto L_003a;
L_0085:;
    fp_acc = 0.0;
    goto L_0053;
L_008a:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xAA60U, (uint16_t)(0x218)));
    goto L_0053;
L_0092:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x6EU));
    goto L_00a2;
L_009b:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x4B00U));
L_00a2:;
    return acc;
}

/* ============================================================================
 * AA60:00A6 (phys 0xAA6A6..0xAA7F3, size=334B)
 * Parameter DB Class 38 (tdr_cal) SET handler
 * ============================================================================ */
uint16_t param_tdr_cal_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAA60U, ext_seg = 0xAA60U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)attr_id; (void)val_off; (void)val_seg; (void)fp_tmp;
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x9U)) { goto L_00b9; }
    goto L_01ee;
L_00b9:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_00d6;
    case 1U: goto L_00ee;
    case 2U: goto L_00f9;
    case 3U: goto L_0152;
    case 4U: goto L_016d;
    case 5U: goto L_0177;
    case 6U: goto L_01c0;
    case 7U: goto L_01ee;
    case 8U: goto L_01d7;
    case 9U: goto L_01e1;
    default: break;
    }
L_00d6:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = rom_sub_F4C5_0000(1U, mem_rd16(data_seg, (uint16_t)(dst_reg)));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x1C0AU);
    data_seg = 0x3C00U;
    goto L_01e9;
L_00ee:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x1C0CU);
    data_seg = 0x3C00U;
    goto L_01e9;
L_00f9:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg))));
    fp_acc = fp_val;
    cmp_lhs = ((fp_val) < (mem_fpu_rd64_bits(mem_rd64(0xAA60U, (uint16_t)(0x220))))) ? 0U : (((fp_val) > (mem_fpu_rd64_bits(mem_rd64(0xAA60U, (uint16_t)(0x220))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_011b; }
    slot_idx = (uint16_t)(0x2U);
    goto L_0138;
L_011b:;
    fp_acc = fp_val;
    cmp_lhs = ((fp_val) < (mem_fpu_rd64_bits(mem_rd64(0xAA60U, (uint16_t)(0x228))))) ? 0U : (((fp_val) > (mem_fpu_rd64_bits(mem_rd64(0xAA60U, (uint16_t)(0x228))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_0133; }
    slot_idx = (uint16_t)(0x1U);
    goto L_0138;
L_0133:;
    slot_idx = (uint16_t)(0x0U);
L_0138:;
    acc = rom_sub_F4C5_0096(1U, slot_idx);
    fp_acc = fp_val;
    dst_reg = (uint16_t)(0x1C0EU);
    data_seg = 0x3C00U;
L_014c:;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg), (fp_acc));
    goto L_01ee;
L_0152:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    status = (uint16_t)(acc);
    acc = rom_sub_F4C5_010A(1U, acc);
    dst_reg = (uint16_t)(0x1C16U);
    data_seg = 0x3C00U;
    acc = (uint16_t)(status);
    goto L_01ec;
L_016d:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x1C18U);
    data_seg = 0x3C00U;
    goto L_01e9;
L_0177:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg))) * mem_fpu_rd64_bits(mem_rd64(0xAA60U, (uint16_t)(0x234))));
    fp_acc = (fp_acc + mem_fpu_rd64_bits(mem_rd64(0xAA60U, (uint16_t)(0x23c))));
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F8BB_0000(0U);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F9CA_00A6(0U);
    mem_wr16(0x2BDAU, 0x2C0CU, (uint16_t)(acc));
    acc = rom_fpu_load_u16(1U, acc);
    fp_acc = (fp_acc * mem_fpu_rd64_bits(mem_rd64(0xAA60U, (uint16_t)(0x244))));
    dst_reg = (uint16_t)(0x1C1AU);
    data_seg = 0x3C00U;
    goto L_014c;
L_01c0:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = rom_sub_F4C5_0184(1U, mem_rd16(data_seg, (uint16_t)(dst_reg)));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x1C22U);
    data_seg = 0x3C00U;
    goto L_01e9;
L_01d7:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x1C26U);
    data_seg = 0x3C00U;
    goto L_01e9;
L_01e1:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x1C28U);
    data_seg = 0x3C00U;
L_01e9:;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
L_01ec:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
L_01ee:;
    return acc;
}

/* ============================================================================
 * AA85:0000 (phys 0xAA850..0xAA885, size=54B)
 * Scale axis B class (Class 26): eval
 * ============================================================================ */
uint16_t scale_b_eval(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAA85U;
    (void)buf_off; (void)buf_seg;
    if ((int16_t)(wfm_id) < (int16_t)(0x0U)) { goto L_0030; }
    if ((int16_t)(wfm_id) >= (int16_t)(0x2U)) { goto L_0030; }
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xAA85U, (uint16_t)(0x202))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xAA85U, (uint16_t)(0x1fe))));
    data_reg = (uint16_t)(mem_rd16(0xAA85U, (uint16_t)(0x200)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
    acc = (uint16_t)(0x1U);
    goto L_0032;
L_0030:;
    acc = (uint16_t)((acc) - (acc));
L_0032:;
    return acc;
}

/* ============================================================================
 * AA85:0036 (phys 0xAA886..0xAA95F, size=218B)
 * Parameter DB Class 26 (scale_b) GET handler
 * ============================================================================ */
uint16_t param_scale_b_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAA85U, ext_seg = 0xAA85U;
    (void)val_off; (void)val_seg; (void)slot_idx; (void)status;
    acc = (uint16_t)(attr_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xAA85U, (uint16_t)(0x202))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xAA85U, (uint16_t)(0x1fe))));
    data_reg = (uint16_t)(mem_rd16(0xAA85U, (uint16_t)(0x200)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0xAU)) { goto L_0061; }
    goto L_010a;
L_0061:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0080;
    case 1U: goto L_008d;
    case 2U: goto L_0099;
    case 3U: goto L_00a5;
    case 4U: goto L_00b1;
    case 5U: goto L_00bd;
    case 6U: goto L_00c9;
    case 7U: goto L_00d5;
    case 8U: goto L_00e1;
    case 9U: goto L_00ed;
    case 10U: goto L_00f9;
    default: break;
    }
L_0080:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
L_0089:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_010a;
L_008d:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)));
    goto L_0089;
L_0099:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 4)));
    goto L_0089;
L_00a5:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 6)));
    goto L_0089;
L_00b1:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 8)));
    goto L_0089;
L_00bd:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xa)));
    goto L_0089;
L_00c9:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xc)));
    goto L_0089;
L_00d5:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xe)));
    goto L_0089;
L_00e1:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x10)));
    goto L_0089;
L_00ed:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x12)));
    goto L_0089;
L_00f9:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x14)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x16)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
L_010a:;
    return acc;
}

/* ============================================================================
 * AA85:0110 (phys 0xAA960..0xAAA4D, size=238B)
 * Parameter DB Class 26 (scale_b) SET handler
 * ============================================================================ */
uint16_t param_scale_b_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAA85U, ext_seg = 0xAA85U;
    (void)val_off; (void)val_seg; (void)slot_idx; (void)status;
    acc = (uint16_t)(attr_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xAA85U, (uint16_t)(0x202))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xAA85U, (uint16_t)(0x1fe))));
    data_reg = (uint16_t)(mem_rd16(0xAA85U, (uint16_t)(0x200)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0xAU)) { goto L_013b; }
    goto L_01f8;
L_013b:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_015a;
    case 1U: goto L_0168;
    case 2U: goto L_0177;
    case 3U: goto L_0185;
    case 4U: goto L_0193;
    case 5U: goto L_01a1;
    case 6U: goto L_01af;
    case 7U: goto L_01bd;
    case 8U: goto L_01cb;
    case 9U: goto L_01d9;
    case 10U: goto L_01e7;
    default: break;
    }
L_015a:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_01f8;
L_0168:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(acc));
    goto L_01f8;
L_0177:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(acc));
    goto L_01f8;
L_0185:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(acc));
    goto L_01f8;
L_0193:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(acc));
    goto L_01f8;
L_01a1:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(acc));
    goto L_01f8;
L_01af:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(acc));
    goto L_01f8;
L_01bd:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xe), (uint16_t)(acc));
    goto L_01f8;
L_01cb:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(acc));
    goto L_01f8;
L_01d9:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x12), (uint16_t)(acc));
    goto L_01f8;
L_01e7:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x14), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x16), (uint16_t)(data_reg));
L_01f8:;
    return acc;
}

/* ============================================================================
 * AAA6:0000 (phys 0xAAA60..0xAAAD6, size=119B)
 * Parameter DB Class 37 (tdr_units) GET handler
 * ============================================================================ */
uint16_t param_tdr_units_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAAA6U, ext_seg = 0xAAA6U;
    (void)attr_id; (void)val_off; (void)val_seg;
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) > (uint16_t)(0x9U)) { goto L_0073; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_002a;
    case 1U: goto L_0039;
    case 2U: goto L_0040;
    case 3U: goto L_0073;
    case 4U: goto L_0047;
    case 5U: goto L_004e;
    case 6U: goto L_005c;
    case 7U: goto L_0055;
    case 8U: goto L_0063;
    case 9U: goto L_006c;
    default: break;
    }
L_002a:;
    src_reg = (uint16_t)(0x1C34U);
    ext_seg = 0x3C00U;
L_002f:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_0073;
L_0039:;
    src_reg = (uint16_t)(0x1C36U);
    ext_seg = 0x3C00U;
    goto L_002f;
L_0040:;
    src_reg = (uint16_t)(0x1C38U);
    ext_seg = 0x3C00U;
    goto L_002f;
L_0047:;
    src_reg = (uint16_t)(0x1C3AU);
    ext_seg = 0x3C00U;
    goto L_002f;
L_004e:;
    src_reg = (uint16_t)(0x1C3CU);
    ext_seg = 0x3C00U;
    goto L_002f;
L_0055:;
    src_reg = (uint16_t)(0x1C3EU);
    ext_seg = 0x3C00U;
    goto L_002f;
L_005c:;
    src_reg = (uint16_t)(0x1C40U);
    ext_seg = 0x3C00U;
    goto L_002f;
L_0063:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    goto L_0073;
L_006c:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x64U));
L_0073:;
    return acc;
}

/* ============================================================================
 * AAA6:0077 (phys 0xAAAD7..0xAAB49, size=115B)
 * Parameter DB Class 37 (tdr_units) SET handler
 * ============================================================================ */
uint16_t param_tdr_units_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAAA6U, ext_seg = 0xAAA6U;
    (void)attr_id; (void)val_off; (void)val_seg;
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) > (uint16_t)(0x7U)) { goto L_00e6; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_009d;
    case 1U: goto L_00a7;
    case 2U: goto L_00b1;
    case 3U: goto L_00e6;
    case 4U: goto L_00bb;
    case 5U: goto L_00c5;
    case 6U: goto L_00d9;
    case 7U: goto L_00cf;
    default: break;
    }
L_009d:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x1C34U);
    data_seg = 0x3C00U;
    goto L_00e1;
L_00a7:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x1C36U);
    data_seg = 0x3C00U;
    goto L_00e1;
L_00b1:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x1C38U);
    data_seg = 0x3C00U;
    goto L_00e1;
L_00bb:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x1C3AU);
    data_seg = 0x3C00U;
    goto L_00e1;
L_00c5:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x1C3CU);
    data_seg = 0x3C00U;
    goto L_00e1;
L_00cf:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x1C3EU);
    data_seg = 0x3C00U;
    goto L_00e1;
L_00d9:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x1C40U);
    data_seg = 0x3C00U;
L_00e1:;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
L_00e6:;
    return acc;
}

/* ============================================================================
 * AAA6:00EA (phys 0xAAB4A..0xAABC8, size=127B)
 * TDR units class (Class 37): ipc_send
 * ============================================================================ */
uint16_t tdr_units_ipc_send(void)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAAA6U;
    (void)attr_val; (void)cur_val; (void)flags; (void)limit_val; (void)slot_idx; (void)status; (void)step_cnt; (void)tmp_val;
    acc = (uint16_t)(mem_rd16(0xAAA6U, (uint16_t)(0x16a)));
    data_reg = (uint16_t)(mem_rd16(0xAAA6U, (uint16_t)(0x16c)));
    flags = (uint16_t)(acc);
    attr_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x10) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x3CU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(0x0U));
    acc = (uint16_t)(mem_rd16(0x264BU, 0x0010U));
    step_cnt = (uint16_t)(acc);
    limit_val = (uint16_t)(0xF004U);
    tmp_val = (uint16_t)(0x5U);
    cur_val = (uint16_t)(0x0U);
    slot_idx = (uint16_t)(0x0U);
    status = (uint16_t)(0x99U);
    acc = rom_ipc_send(5U, 0xF004U, frame_bp - 0xc, 0x1130U, 0xCU, 0x1U);
    return acc;
}

/* ============================================================================
 * AABF:0000 (phys 0xAABF0..0xAAC4B, size=92B)
 * Parameter DB Class 36 (tdr_cfg) GET handler
 * ============================================================================ */
uint16_t param_tdr_cfg_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAABFU, ext_seg = 0xAABFU;
    (void)attr_id; (void)val_off; (void)val_seg;
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) > (uint16_t)(0x6U)) { goto L_0058; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0024;
    case 1U: goto L_002b;
    case 2U: goto L_0044;
    case 3U: goto L_004b;
    case 4U: goto L_0058;
    case 5U: goto L_0032;
    case 6U: goto L_003b;
    default: break;
    }
L_0024:;
    src_reg = (uint16_t)(0x1C2AU);
    ext_seg = 0x3C00U;
    goto L_0050;
L_002b:;
    src_reg = (uint16_t)(0x1C2CU);
    ext_seg = 0x3C00U;
    goto L_0050;
L_0032:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    goto L_0058;
L_003b:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x1EU));
    goto L_0058;
L_0044:;
    src_reg = (uint16_t)(0x1C2EU);
    ext_seg = 0x3C00U;
    goto L_0050;
L_004b:;
    src_reg = (uint16_t)(0x1C30U);
    ext_seg = 0x3C00U;
L_0050:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
L_0058:;
    return acc;
}

/* ============================================================================
 * AABF:005C (phys 0xAAC4C..0xAAD17, size=204B)
 * Parameter DB Class 36 (tdr_cfg) SET handler
 * ============================================================================ */
uint16_t param_tdr_cfg_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAABFU, ext_seg = 0xAABFU;
    (void)attr_id; (void)val_off; (void)val_seg;
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x3U)) { goto L_006d; }
    goto L_0122;
L_006d:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_007e;
    case 1U: goto L_00e7;
    case 2U: goto L_00fe;
    case 3U: goto L_0115;
    default: break;
    }
L_007e:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((uint16_t)(acc) > (uint16_t)(0x3U)) { goto L_00b3; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0099;
    case 1U: goto L_00a0;
    case 2U: goto L_00a7;
    case 3U: goto L_00ae;
    default: break;
    }
L_0099:;
    status = (uint16_t)(0x60U);
    goto L_00b3;
L_00a0:;
    status = (uint16_t)(0x40U);
    goto L_00b3;
L_00a7:;
    status = (uint16_t)(0x20U);
    goto L_00b3;
L_00ae:;
    status = (uint16_t)(0x0U);
L_00b3:;
    acc = rom_sub_F509_0039(1U, status);
    if ((status) != (0x0U)) { goto L_00dd; }
    if ((mem_rd16(0x264BU, 0x0030U)) == (0x0U)) { goto L_00dd; }
    if ((mem_rd16(0x3C00U, 0x1C2AU)) != (0x0U)) { goto L_00dd; }
    acc = rom_sub_E539_00A7(0U);
L_00dd:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x1C2AU);
    data_seg = 0x3C00U;
    goto L_011d;
L_00e7:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = rom_sub_F509_0000(1U, mem_rd16(data_seg, (uint16_t)(dst_reg)));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x1C2CU);
    data_seg = 0x3C00U;
    goto L_011d;
L_00fe:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = rom_sub_F509_012B(1U, mem_rd16(data_seg, (uint16_t)(dst_reg)));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x1C2EU);
    data_seg = 0x3C00U;
    goto L_011d;
L_0115:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x1C30U);
    data_seg = 0x3C00U;
L_011d:;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
L_0122:;
    return acc;
}

/* ============================================================================
 * AAD3:0000 (phys 0xAAD30..0xAAD64, size=53B)
 * Scale axis C class (Class 27): dispatch (jump-table dispatch)
 * ============================================================================ */
uint16_t scale_c_dispatch(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAAD3U;
    (void)buf_off; (void)buf_seg;
    if ((int16_t)(wfm_id) < (int16_t)(0x0U)) { goto L_002f; }
    if ((int16_t)(wfm_id) >= (int16_t)(0x4EU)) { goto L_002f; }
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (mem_rd16(0xAAD3U, (uint16_t)(0x140))));
    data_reg = (uint16_t)(mem_rd16(0xAAD3U, (uint16_t)(0x142)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
    acc = (uint16_t)(0x1U);
    goto L_0031;
L_002f:;
    acc = (uint16_t)((acc) - (acc));
L_0031:;
    return acc;
}

/* ============================================================================
 * AAD3:0035 (phys 0xAAD65..0xAADAE, size=74B)
 * Parameter DB Class 27 (scale_c) GET handler
 * ============================================================================ */
uint16_t param_scale_c_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAAD3U, ext_seg = 0xAAD3U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)val_off; (void)val_seg; (void)slot_idx; (void)status;
    acc = (uint16_t)(attr_id);
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (mem_rd16(0xAAD3U, (uint16_t)(0x140))));
    data_reg = (uint16_t)(mem_rd16(0xAAD3U, (uint16_t)(0x142)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = (uint16_t)(obj_id);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0062; }
    if ((acc) == (0x1U)) { goto L_006d; }
    goto L_0079;
L_0062:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    goto L_0077;
L_006d:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)));
L_0077:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
L_0079:;
    return acc;
}

/* ============================================================================
 * AAD3:007F (phys 0xAADAF..0xAAE6E, size=192B)
 * Parameter DB Class 27 (scale_c) SET handler
 * ============================================================================ */
uint16_t param_scale_c_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAAD3U, ext_seg = 0xAAD3U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)val_off; (void)val_seg; (void)slot_idx; (void)status;
    acc = (uint16_t)(attr_id);
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (mem_rd16(0xAAD3U, (uint16_t)(0x140))));
    data_reg = (uint16_t)(mem_rd16(0xAAD3U, (uint16_t)(0x142)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = (uint16_t)(obj_id);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_00ad; }
    if ((acc) == (0x1U)) { goto L_00ba; }
    goto L_0139;
L_00ad:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_0139;
L_00ba:;
    acc = (uint16_t)(attr_id);
    base_reg = (uint16_t)(0xCEU);
    cnt_reg = (uint16_t)(0x6U);
L_00c3:;
    base_reg = (uint16_t)((base_reg) + 1U);
    base_reg = (uint16_t)((base_reg) + 1U);
    cmp_lhs = (uint16_t)(acc); cmp_rhs = (uint16_t)(mem_rd16(0xAAD3U, (uint16_t)(base_reg)));
    if (--cnt_reg != 0U) { goto L_00c3; }
    if ((cmp_lhs) != (cmp_rhs)) { goto L_012d; }
    acc = (uint16_t)((acc) + (0x600U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(dst_reg))) + ((uint8_t)(base_reg & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(base_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg))) + ((uint8_t)((base_reg >> 8) & 0xFFU))));
    mem_wr8(0x1130U, (uint16_t)(frame_bp + src_reg), (uint8_t)((mem_rd8(0x1130U, (uint16_t)(frame_bp + src_reg))) + ((uint8_t)(acc & 0xFFU))));
    frame_bp = (uint16_t)((frame_bp) + 1U);
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(((uint8_t)(acc & 0xFFU)) + ((uint8_t)((cnt_reg >> 8) & 0xFFU))) & 0xFFU));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(((uint8_t)(acc & 0xFFU)) + ((uint8_t)((cnt_reg >> 8) & 0xFFU))) & 0xFFU));
    data_reg = (uint16_t)((data_reg & 0x00FFU) | (((uint16_t)(((uint8_t)((data_reg >> 8) & 0xFFU)) + ((uint8_t)((base_reg >> 8) & 0xFFU))) & 0xFFU) << 8));
    data_reg = (uint16_t)((data_reg & 0x00FFU) | (((uint16_t)(((uint8_t)((data_reg >> 8) & 0xFFU)) + ((uint8_t)((base_reg >> 8) & 0xFFU))) & 0xFFU) << 8));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(dst_reg))) + ((uint8_t)(data_reg & 0xFFU))));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg))) + (data_reg)));
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_00f9; }
    dst_reg = (uint16_t)(0x009CU);
    data_seg = 0x265EU;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(0x265EU, 0x00B2U, (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
L_00f9:;
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1a), (uint16_t)(acc));
    goto L_0139;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x009CU);
    data_seg = 0x265EU;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(0x265EU, 0x0112U, (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(0x265EU, 0x019AU, (uint16_t)(acc));
    goto L_0139;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x009CU);
    data_seg = 0x265EU;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(0x265EU, 0x01B2U, (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(0x265EU, 0x01A6U, (uint16_t)(acc));
    goto L_0139;
L_012d:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(acc));
L_0139:;
    return acc;
}
