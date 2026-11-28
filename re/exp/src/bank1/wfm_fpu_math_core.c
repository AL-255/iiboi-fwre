/**
 * @file wfm_fpu_math_core.c
 * @brief Tektronix 11801 Executive Processor — Bank 1: 80287 FPU Waveform Math, Scaling, Interpolation & Cursor Math Core (8B51..901A).
 *
 * Physical ROM Region : 0x8B510 .. 0x9018D (98 functions)
 * Architecture        : Intel 80286 Real Mode + Intel 80287 FPU
 * Compiler            : Intel iC-86 (large memory model)
 */

#include "bank1_internal.h"
/* ============================================================================
 * 8B51:0000 (phys 0x8B510..0x8B594, size=133B)
 * Initialize 80287 FPU waveform math core tables and state
 * ============================================================================ */
void wfm_math_init(void)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0x8B51U, ext_seg = 0x8B51U;
    (void)src_reg; (void)dst_reg; (void)data_seg; (void)ext_seg;
    mem_wr16(0x1EDFU, 0x0028U, (uint16_t)(0x0U));
    mem_wr16(0x1EDFU, 0x002AU, (uint16_t)(0xFFFFU));
    mem_wr16(0x1EDFU, 0x002CU, (uint16_t)(0xFFFFU));
    src_reg = (uint16_t)(0x0010U);
    ext_seg = 0x264BU;
    dst_reg = (uint16_t)(0x001EU);
    data_seg = 0x1EDFU;
    acc = (uint16_t)(mem_rd16(0x264BU, 0x0010U));
    mem_wr16(0x1EDFU, 0x001EU, (uint16_t)(acc));
    mem_wr16(0x1EDFU, 0x0020U, (uint16_t)(0xF004U));
    mem_wr16(0x1EDFU, 0x0022U, (uint16_t)(0x9U));
    mem_wr16(0x1EDFU, 0x0024U, (uint16_t)(0x7U));
    mem_wr16(0x1EDFU, 0x0026U, (uint16_t)(0xFU));
    dst_reg = (uint16_t)(0x0008U);
    data_seg = 0x1EDFU;
    acc = (uint16_t)(mem_rd16(0x264BU, 0x0010U));
    mem_wr16(0x1EDFU, 0x0008U, (uint16_t)(acc));
    mem_wr16(0x1EDFU, 0x000AU, (uint16_t)(0xF004U));
    mem_wr16(0x1EDFU, 0x000EU, (uint16_t)(0x7U));
    mem_wr16(0x1EDFU, 0x0016U, (uint16_t)(0xCU));
    mem_wr16(0x1EDFU, 0x0018U, (uint16_t)(0x0U));
    return;
}

/* ============================================================================
 * 8B51:0085 (phys 0x8B595..0x8B60A, size=118B)
 * 80287 FPU waveform math core: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t wfm_fpu_fpu_calc(uint16_t wfm_id)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8B51U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)slot_idx; (void)status; (void)fp_acc; (void)fp_tmp;
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    data_reg = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d42)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(0x0U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x30)));
    if ((acc) != (0x1U)) { goto L_00ba; }
    src_reg = (uint16_t)(0x1U);
    goto L_00bc;
L_00ba:;
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_00bc:;
    src_reg = (uint16_t)(~(src_reg));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x28)));
    acc = (uint16_t)((acc) - 1U);
    acc = (uint16_t)((acc) & (src_reg));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(0x38U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xe), (uint16_t)(0x1C8U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x1C8U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(0x38U));
    acc = (uint16_t)(wfm_id);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x24), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x5c), (uint16_t)(0x0U));
    fp_acc = 0.0;
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x5e), (0.0));
    return acc;
}

/* ============================================================================
 * 8B51:00FB (phys 0x8B60B..0x8B633, size=41B)
 * 80287 FPU waveform math core: eval
 * ============================================================================ */
uint16_t wfm_fpu_eval(void)
{
    uint16_t acc = 0U;
    acc = rom_ipc_queue_create_b(2U, 0x52U, 0x1U);
    mem_wr16(0x1EDFU, 0x0000U, (uint16_t)(acc));
    acc = rom_vrtx_sem_post(1U, acc);
    return acc;
}

/* ============================================================================
 * 8B51:0124 (phys 0x8B634..0x8B657, size=36B)
 * 80287 FPU waveform math core: set_state
 * ============================================================================ */
uint16_t wfm_fpu_set_state(void)
{
    uint16_t acc = 0U;
    acc = rom_ipc_queue_create_a(3U, 0x51U, 0x1U, 0x6U);
    mem_wr16(0x1EDFU, 0x0002U, (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * 8B51:0148 (phys 0x8B658..0x8B6CB, size=116B)
 * Executive command opcode 89 handler: 80287 FPU waveform math core (ipc_send)
 * ============================================================================ */
uint16_t exec_cmd_089_wfm_fpu_ipc_send(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8B51U, ext_seg = 0x8B51U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)msg_off; (void)msg_seg; (void)cur_val; (void)slot_idx; (void)status; (void)src_reg; (void)ext_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 8))) != (0x0U)) { goto L_0169; }
    acc = wfm_fpu_eval_2();
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_01b6; }
    acc = wfm_fpu_dispatch();
    goto L_016e;
L_0169:;
    acc = wfm_fpu_ipc_send();
L_016e:;
    src_reg = (uint16_t)(0x0006U);
    ext_seg = 0x2F4AU;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    if ((acc) == (mem_rd16(0x2F4AU, 0x0006U))) { goto L_0188; }
    cur_val = (uint16_t)(acc);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0xF000U));
    goto L_018d;
L_0188:;
    cur_val = (uint16_t)(0xF000U);
L_018d:;
    slot_idx = (uint16_t)(0x5U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    status = (uint16_t)(acc);
    acc = rom_ipc_send(5U, mem_rd16(0x1897U, 0x0490U), frame_bp - 0x7a, 0x1130U, 0x7AU, 0U);
L_01b6:;
    return acc;
}

/* ============================================================================
 * 8B51:01BC (phys 0x8B6CC..0x8B7D9, size=270B)
 * 80287 FPU waveform math core: dispatch (jump-table dispatch)
 * ============================================================================ */
uint16_t wfm_fpu_dispatch(void)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8B51U, ext_seg = 0x8B51U;
    (void)attr_val; (void)cur_val; (void)slot_idx; (void)src_reg; (void)ext_seg;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    status = (uint16_t)(acc);
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0142U));
    cur_val = (uint16_t)(acc);
    attr_val = (uint16_t)(0x1U);
    if ((status) != (0xFFFFU)) { goto L_01ee; }
    acc = wfm_fpu_ipc_send();
    goto L_02c4;
L_01ee:;
    mem_wr16(0x326DU, 0x00E0U, (uint16_t)(0x1U));
    src_reg = (uint16_t)(0x015CU);
    ext_seg = 0x3C00U;
    dst_reg = (uint16_t)(0x00E2U);
    data_seg = 0x326DU;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x015CU));
    mem_wr16(0x326DU, 0x00E2U, (uint16_t)(acc));
    acc = call_bank1_api(0xB592U, 0x0928U, 0U, 0U, 0U, 0U); /* cursor_monitor_stop */
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    data_reg = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d42)));
    step_cnt = (uint16_t)(acc);
    limit_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xc) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x24)));
    tmp_val = (uint16_t)(acc);
    if ((uint16_t)(acc) <= (uint16_t)(0x3U)) { goto L_0234; }
    goto L_02b6;
L_0234:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0256;
    case 1U: goto L_0245;
    case 2U: goto L_0285;
    case 3U: goto L_0285;
    default: break;
    }
L_0245:;
    acc = wfm_fpu_process(status, step_cnt, limit_val);
L_0256:;
    acc = wfm_fpu_ipc_send_2(status, tmp_val, 0U, 0x1U);
    acc = wfm_fpu_ipc_send_2(status, tmp_val, acc, 0x1U);
    acc = call_bank1_api(0xB592U, 0x0A26U, 0U, 0U, 0U, 0U); /* cursor_monitor_start */
    goto L_02b6;
L_0285:;
    acc = wfm_fpu_ipc_send_3(status, 0U, tmp_val, 0x1U);
    acc = wfm_fpu_ipc_send_3(status, acc, tmp_val, 0x1U);
    mem_wr16(0x3C00U, 0x015CU, (uint16_t)(0x1U));
L_02b6:;
    mem_wr16(0x326DU, 0x00E0U, (uint16_t)(0x0U));
    acc = wfm_fpu_dispatch_6();
L_02c4:;
    return acc;
}

/* ============================================================================
 * 8B51:02CA (phys 0x8B7DA..0x8B80F, size=54B)
 * 80287 FPU waveform math core: ipc_send
 * ============================================================================ */
uint16_t wfm_fpu_ipc_send(void)
{
    uint16_t acc = 0U;
    if ((mem_rd16(0x3C00U, 0x015CU)) == (0x0U)) { goto L_02fc; }
    acc = call_bank1_api(0xB592U, 0x0928U, 0U, 0U, 0U, 0U); /* cursor_monitor_stop */
    acc = rom_ipc_send(5U, 0xF004U, mem_rd16(0x8B51U, (uint16_t)(0x2d14)), mem_rd16(0x8B51U, (uint16_t)(0x2d16)), 0xAU, 0x1U);
L_02fc:;
    return acc;
}

/* ============================================================================
 * 8B51:0300 (phys 0x8B810..0x8B8BB, size=172B)
 * Executive command opcode 91 handler: 80287 FPU waveform math core (coord)
 * ============================================================================ */
uint16_t exec_cmd_091_wfm_fpu_coord(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8B51U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)msg_off; (void)msg_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x015CU));
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    cur_val = (uint16_t)(acc);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    data_reg = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d42)));
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(data_reg);
    acc = wfm_fpu_eval_2();
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_03a6; }
    if ((slot_idx) == (0x0U)) { goto L_034e; }
    acc = wfm_fpu_ipc_send();
L_034e:;
    if ((status) != (0x1U)) { goto L_0376; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x30)));
    if ((acc) != (0x1U)) { goto L_0376; }
    acc = rom_report_instrument_error(5U, 0x121U, acc, 0U, acc, 0xFFFFU);
    goto L_0396;
L_0376:;
    if ((status) != (0x0U)) { goto L_038d; }
    acc = wfm_fpu_fpu_calc_7(cur_val, limit_val, tmp_val);
L_038d:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    acc = (uint16_t)(status);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x24), (uint16_t)(acc));
L_0396:;
    if ((slot_idx) == (0x0U)) { goto L_03a6; }
    acc = wfm_fpu_dispatch();
    acc = wfm_fpu_dispatch_6();
L_03a6:;
    return acc;
}

/* ============================================================================
 * 8B51:03AC (phys 0x8B8BC..0x8B9E9, size=302B)
 * Executive command opcode 107 handler: 80287 FPU waveform math core (coord)
 * ============================================================================ */
uint16_t exec_cmd_107_wfm_fpu_coord(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8B51U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)msg_off; (void)msg_seg;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    status = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = (uint16_t)((acc) + (0xFFFFU));
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x015CU));
    cur_val = (uint16_t)(acc);
    if ((cur_val) == (0x0U)) { goto L_03df; }
    acc = wfm_fpu_ipc_send();
L_03df:;
    acc = wfm_fpu_eval_2();
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_03eb; }
    goto L_04d4;
L_03eb:;
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    data_reg = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d42)));
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(data_reg);
    acc = param_inst_master_get(0U, 0x29U, frame_bp - 0xc, 0x1130U);
    if ((int16_t)(slot_idx) < (int16_t)(0x0U)) { goto L_0423; }
    if ((int16_t)(slot_idx) <= (int16_t)(0x7U)) { goto L_043b; }
L_0423:;
    acc = (uint16_t)(0xFBU);
L_042f:;
    acc = rom_report_instrument_error(1U, acc);
    goto L_04c4;
L_043b:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x30)));
    if ((acc) == (0x1U)) { goto L_04c4; }
    if ((step_cnt) != (0x3U)) { goto L_0469; }
    acc = trace_desc_coord_4(slot_idx);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0469; }
    acc = (uint16_t)(0xD4U);
    goto L_042f;
L_0469:;
    attr_val = (uint16_t)(0x1U);
    acc = param_wfm_attr_get(slot_idx, 0x1U, frame_bp - 0xe, 0x1130U);
    if ((attr_val) != (0x0U)) { goto L_04b3; }
    acc = (uint16_t)(slot_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    data_seg = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d42)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x30)));
    if ((acc) != (0x1U)) { goto L_04b3; }
    acc = (uint16_t)(0x121U);
    goto L_042f;
L_04b3:;
    acc = wfm_fpu_fpu_calc_7(slot_idx, limit_val, tmp_val);
L_04c4:;
    if ((cur_val) == (0x0U)) { goto L_04d4; }
    acc = wfm_fpu_dispatch();
    acc = wfm_fpu_dispatch_6();
L_04d4:;
    return acc;
}

/* ============================================================================
 * 8B51:04DA (phys 0x8B9EA..0x8BAEC, size=259B)
 * Executive command opcode 58 handler: 80287 FPU waveform math core (fpu_calc)
 * ============================================================================ */
uint16_t exec_cmd_058_wfm_fpu_fpu_calc(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t rec_off = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8B51U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)rec_off; (void)status; (void)fp_tmp;
    acc = wfm_fpu_eval_2();
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_04ee; }
    goto L_05d7;
L_04ee:;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    slot_idx = (uint16_t)(acc);
    acc = param_cursor_cfg_get(slot_idx, 0x19U, frame_bp - 0x10, 0x1130U);
    if ((flags) != (0x1U)) { goto L_052a; }
    acc = rom_report_instrument_error(5U, 0xD3U, acc, 0U, acc, 0xFFFFU);
    goto L_05d7;
L_052a:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 8))) != (0x0U)) { goto L_053d; }
    status = (uint16_t)(0x0U);
    fp_acc = 0.0;
    goto L_05a6;
L_053d:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    if ((acc) != (0x1U)) { goto L_05aa; }
    status = (uint16_t)(0x1U);
    acc = param_cursor_cfg_get(slot_idx, 0x12U, frame_bp - 6, 0x1130U);
    if ((cur_val) != (0x3U)) { goto L_0573; }
    tmp_val = (uint16_t)(0x6U);
    limit_val = (uint16_t)(0x4U);
    goto L_057d;
L_0573:;
    tmp_val = (uint16_t)(0x3U);
    limit_val = (uint16_t)(0x2U);
L_057d:;
    acc = param_cursor_cfg_get(slot_idx, tmp_val, frame_bp - 0xc, 0x1130U);
    acc = wfm_fpu_dispatch_11(slot_idx, limit_val, step_cnt, frame_bp - 0xe, 0x1130U);
L_05a6:;
    rec_off = (uint16_t)(int16_t)(fp_acc);
L_05aa:;
    acc = param_cursor_cfg_set(slot_idx, 0x30U, frame_bp - 0x14, 0x1130U);
    acc = param_cursor_cfg_set(slot_idx, 0x2FU, frame_bp - 2, 0x1130U);
    acc = wfm_fpu_dispatch_6();
L_05d7:;
    return acc;
}

/* ============================================================================
 * 8B51:05DD (phys 0x8BAED..0x8BB03, size=23B)
 * Executive command opcode 82 handler: 80287 FPU waveform math core (get_state)
 * ============================================================================ */
uint16_t exec_cmd_082_wfm_fpu_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U;
    acc = wfm_fpu_dispatch_2(msg_off, msg_seg);
    return acc;
}

/* ============================================================================
 * 8B51:05F4 (phys 0x8BB04..0x8BB1A, size=23B)
 * Executive command opcode 83 handler: 80287 FPU waveform math core (get_state)
 * ============================================================================ */
uint16_t exec_cmd_083_wfm_fpu_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U;
    acc = wfm_fpu_dispatch_2(msg_off, msg_seg);
    return acc;
}

/* ============================================================================
 * 8B51:060B (phys 0x8BB1B..0x8BD10, size=502B)
 * 80287 FPU waveform math core: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t wfm_fpu_dispatch_2(uint16_t wfm_id, uint16_t buf_off)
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
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8B51U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)wfm_id; (void)buf_off; (void)range_hi; (void)range_lo; (void)slot_idx; (void)fp_acc; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0142U));
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    cur_val = (uint16_t)(acc);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    data_reg = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d42)));
    rec_off = (uint16_t)(acc);
    flags = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x12) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x24)));
    rec_seg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    if ((acc) != (0x52U)) { goto L_0679; }
    step_cnt = (uint16_t)(0x0U);
    acc = (uint16_t)(cur_val);
    tmp_val = (uint16_t)(acc);
    acc = (uint16_t)(rec_off);
    acc = (uint16_t)((acc) + 1U);
    acc = (uint16_t)((acc) + 1U);
    mode_val = (uint16_t)(acc);
    chan_idx = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x265EU, 0x00B2U));
    goto L_069e;
L_0679:;
    step_cnt = (uint16_t)(0x1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x12) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)));
    tmp_val = (uint16_t)(acc);
    acc = (uint16_t)(rec_off);
    data_reg = (uint16_t)(flags);
    acc = (uint16_t)((acc) + (0x4U));
    mode_val = (uint16_t)(acc);
    chan_idx = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x265EU, 0x00B6U));
L_069e:;
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(dst_reg + 0x2e2c)));
    attr_val = (uint16_t)(acc);
    acc = (uint16_t)(rec_seg);
    if ((uint16_t)(acc) <= (uint16_t)(0x3U)) { goto L_06b3; }
    goto L_07f6;
L_06b3:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_06c4;
    case 1U: goto L_06c4;
    case 2U: goto L_079d;
    case 3U: goto L_079d;
    default: break;
    }
L_06c4:;
    acc = (uint16_t)(mode_val);
    data_reg = (uint16_t)(chan_idx);
    acc = (uint16_t)((acc) + (0x4U));
    range_hi = (uint16_t)(acc);
    range_lo = (uint16_t)(data_reg);
    acc = (uint16_t)(tmp_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    data_seg = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d42)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x28)));
    limit_val = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x12) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x30)));
    if ((acc) != (0x1U)) { goto L_0735; }
    acc = (uint16_t)(limit_val);
    acc = (uint16_t)((acc) - 1U);
    acc = (uint16_t)((acc) & (0xFFFEU));
    err_code = (uint16_t)(acc);
    if ((attr_val) != (0x1U)) { goto L_070f; }
    acc = (uint16_t)(status);
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    goto L_0767;
L_070f:;
    fp_acc = (double)(int16_t)(limit_val);
    fp_acc = ((double)(int16_t)(limit_val) / mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2d6e))));
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    dst_reg = (uint16_t)(acc);
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(dst_reg); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    status = (uint16_t)(acc);
    acc = (uint16_t)((acc) & (0xFFFEU));
    goto L_0767;
L_0735:;
    acc = (uint16_t)(limit_val);
    acc = (uint16_t)((acc) - 1U);
    err_code = (uint16_t)(acc);
    if ((attr_val) != (0x1U)) { goto L_0747; }
    acc = (uint16_t)(status);
    goto L_0767;
L_0747:;
    acc = wfm_fpu_dispatch_8(tmp_val);
    src_reg = (uint16_t)(acc);
    if ((attr_val) != (0x2U)) { goto L_075f; }
    acc = (uint16_t)(0x1U);
    goto L_0762;
L_075f:;
    acc = (uint16_t)(attr_val);
L_0762:;
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(status); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(src_reg); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
L_0767:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x1c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x1c) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg))) + (acc)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((int16_t)(acc) <= (int16_t)(err_code)) { goto L_077a; }
    acc = (uint16_t)(err_code);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_0786;
L_077a:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x1c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x1c) + 2U));
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg))) >= (int16_t)(0x0U)) { goto L_0786; }
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
L_0786:;
    acc = wfm_fpu_ipc_send_2(cur_val, rec_seg, step_cnt, mem_rd16(0x3C00U, 0x015CU));
    goto L_07f3;
L_079d:;
    if ((rec_seg) != (0x3U)) { goto L_07ae; }
    acc = (uint16_t)(mode_val);
    data_reg = (uint16_t)(chan_idx);
    acc = (uint16_t)((acc) + (0xAU));
    goto L_07b4;
L_07ae:;
    acc = (uint16_t)(mode_val);
    data_reg = (uint16_t)(chan_idx);
L_07b4:;
    range_hi = (uint16_t)(acc);
    range_lo = (uint16_t)(data_reg);
    acc = (uint16_t)(attr_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(status); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x1c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x1c) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg))) + (acc)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((int16_t)(acc) < (int16_t)(0x1FFU)) { goto L_07d2; }
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x1FFU));
    goto L_07de;
L_07d2:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x1c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x1c) + 2U));
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg))) >= (int16_t)(0x0U)) { goto L_07de; }
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
L_07de:;
    acc = wfm_fpu_ipc_send_3(cur_val, step_cnt, rec_seg, mem_rd16(0x3C00U, 0x015CU));
L_07f3:;
L_07f6:;
    acc = wfm_fpu_dispatch_6();
    return acc;
}

/* ============================================================================
 * 8B51:0801 (phys 0x8BD11..0x8BE24, size=276B)
 * 80287 FPU waveform math core: ipc_send
 * ============================================================================ */
uint16_t wfm_fpu_ipc_send_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8B51U, ext_seg = 0x8B51U;
    (void)limit_val; (void)step_cnt; (void)src_reg; (void)ext_seg;
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    data_reg = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d42)));
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    if ((buf_seg) != (0x0U)) { goto L_0836; }
    acc = (uint16_t)((acc) + 1U);
    acc = (uint16_t)((acc) + 1U);
    step_cnt = (uint16_t)(acc);
    limit_val = (uint16_t)(data_reg);
    slot_idx = (uint16_t)(0xFU);
    goto L_084a;
L_0836:;
    acc = (uint16_t)(tmp_val);
    data_reg = (uint16_t)(cur_val);
    acc = (uint16_t)((acc) + (0x4U));
    step_cnt = (uint16_t)(acc);
    limit_val = (uint16_t)(data_reg);
    slot_idx = (uint16_t)(0x10U);
L_084a:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xc) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    status = (uint16_t)(acc);
    if ((buf_off) != (0x1U)) { goto L_0873; }
    if ((buf_seg) != (0x1U)) { goto L_0873; }
    acc = wfm_fpu_process(wfm_id, tmp_val, cur_val);
    wfm_id = (uint16_t)(acc);
L_0873:;
    acc = wfm_fpu_fpu_calc_2(wfm_id, status, mem_rd16(0x8B51U, (uint16_t)(0x2d7a)), mem_rd16(0x8B51U, (uint16_t)(0x2d7c)), mem_rd16(0x8B51U, (uint16_t)(0x2d7e)), mem_rd16(0x8B51U, (uint16_t)(0x2d80)), mem_rd16(0x8B51U, (uint16_t)(0x2d82)), mem_rd16(0x8B51U, (uint16_t)(0x2d84)));
    mem_wr16(0x1EDFU, 0x001CU, (uint16_t)(acc));
    dst_reg = (uint16_t)(0x0010U);
    data_seg = 0x1EDFU;
    acc = (uint16_t)(slot_idx);
    mem_wr16(0x1EDFU, 0x0010U, (uint16_t)(acc));
    if ((mem_rd16(0x1EDFU, 0x001CU)) == (0x0U)) { goto L_08bf; }
    acc = (uint16_t)(0xDU);
    goto L_08c2;
L_08bf:;
    acc = (uint16_t)(0x7U);
L_08c2:;
    mem_wr16(0x1EDFU, 0x000CU, (uint16_t)(acc));
    if ((sample_cnt) == (0x0U)) { goto L_090f; }
    acc = rom_ipc_send(5U, 0xF004U, mem_rd16(0x8B51U, (uint16_t)(0x2d2c)), mem_rd16(0x8B51U, (uint16_t)(0x2d2e)), 0x16U, 0x1U);
    mem_wr16(0x1EDFU, 0x0028U, (uint16_t)(0x5U));
    src_reg = (uint16_t)(0x001CU);
    ext_seg = 0x1EDFU;
    dst_reg = (uint16_t)(0x002AU);
    data_seg = 0x1EDFU;
    acc = (uint16_t)(mem_rd16(0x1EDFU, 0x001CU));
    mem_wr16(0x1EDFU, 0x002AU, (uint16_t)(acc));
    dst_reg = (uint16_t)(0x002CU);
    data_seg = 0x1EDFU;
    acc = (uint16_t)(mem_rd16(0x1EDFU, 0x001CU));
    mem_wr16(0x1EDFU, 0x002CU, (uint16_t)(acc));
L_090f:;
    return acc;
}

/* ============================================================================
 * 8B51:0915 (phys 0x8BE25..0x8BF55, size=305B)
 * 80287 FPU waveform math core: ipc_send
 * ============================================================================ */
uint16_t wfm_fpu_ipc_send_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt)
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
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8B51U, ext_seg = 0x8B51U;
    (void)attr_val; (void)cur_val; (void)limit_val; (void)step_cnt; (void)tmp_val;
    attr_val = (uint16_t)(0x0U);
    flags = (uint16_t)(0x1U);
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    data_reg = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d42)));
    rec_seg = (uint16_t)(acc);
    rec_off = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x14)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x14) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    chan_idx = (uint16_t)(acc);
    if ((buf_off) != (0x0U)) { goto L_0959; }
    status = (uint16_t)(0xFU);
    acc = (uint16_t)(rec_seg);
    acc = (uint16_t)((acc) + 1U);
    acc = (uint16_t)((acc) + 1U);
    goto L_0967;
L_0959:;
    status = (uint16_t)(0x10U);
    acc = (uint16_t)(rec_seg);
    data_reg = (uint16_t)(rec_off);
    acc = (uint16_t)((acc) + (0x4U));
L_0967:;
    range_lo = (uint16_t)(acc);
    mode_val = (uint16_t)(data_reg);
    if ((buf_seg) != (0x2U)) { goto L_09a2; }
    slot_idx = (uint16_t)(0xFEU);
    acc = (uint16_t)(frame_bp - 0xe);
    data_reg = (uint16_t)(0x1130U);
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    acc = (uint16_t)(range_lo);
    data_reg = (uint16_t)(mode_val);
    step_cnt = (uint16_t)(acc);
    limit_val = (uint16_t)(data_reg);
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0144U));
    if ((acc) == (0x1U)) { goto L_09c1; }
    flags = (uint16_t)(0x2U);
    goto L_09c1;
L_09a2:;
    slot_idx = (uint16_t)(0xFFU);
    acc = (uint16_t)(range_lo);
    data_reg = (uint16_t)(mode_val);
    acc = (uint16_t)((acc) + (0xAU));
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    acc = (uint16_t)(frame_bp - 0xe);
    data_reg = (uint16_t)(0x1130U);
    step_cnt = (uint16_t)(acc);
    limit_val = (uint16_t)(data_reg);
L_09c1:;
    dst_reg = (uint16_t)(0x0010U);
    data_seg = 0x1EDFU;
    acc = (uint16_t)(status);
    mem_wr16(0x1EDFU, 0x0010U, (uint16_t)(acc));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    dst_reg = (uint16_t)(0x0012U);
    data_seg = 0x1EDFU;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(0x1EDFU, 0x0012U, (uint16_t)(acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xc) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    { int16_t divisor = (int16_t)(flags); if (divisor != 0) { int32_t numer = ((int32_t)(int16_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    mem_wr16(0x1EDFU, 0x0014U, (uint16_t)(acc));
    mem_wr16(0x1EDFU, 0x000CU, (uint16_t)(0xDU));
    dst_reg = (uint16_t)(0x001CU);
    data_seg = 0x1EDFU;
    acc = (uint16_t)(slot_idx);
    mem_wr16(0x1EDFU, 0x001CU, (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0144U));
    if ((acc) != (0x1U)) { goto L_0a0b; }
    acc = (uint16_t)((acc) - (acc));
    goto L_0a15;
L_0a0b:;
    dst_reg = (uint16_t)(chan_idx);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(dst_reg + 0x2e28)));
L_0a15:;
    mem_wr16(0x1EDFU, 0x001AU, (uint16_t)(acc));
    if ((sample_cnt) == (0x0U)) { goto L_0a40; }
    acc = rom_ipc_send(5U, 0xF004U, mem_rd16(0x8B51U, (uint16_t)(0x2d2c)), mem_rd16(0x8B51U, (uint16_t)(0x2d2e)), 0x16U, 0x1U);
L_0a40:;
    return acc;
}

/* ============================================================================
 * 8B51:0A46 (phys 0x8BF56..0x8C0CE, size=377B)
 * 80287 FPU waveform math core: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t wfm_fpu_fpu_calc_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags, uint16_t aux_val)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8B51U, ext_seg = 0x8B51U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)flags; (void)aux_val; (void)fp_val; (void)limit_val; (void)step_cnt; (void)cmp_lhs; (void)cmp_rhs; (void)fp_tmp;
    fp_acc = 0.0;
    fp_val = (0.0);
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    data_reg = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d42)));
    step_cnt = (uint16_t)(acc);
    limit_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x14)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x14) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    attr_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0144U));
    if ((acc) != (0x1U)) { goto L_0a85; }
    acc = (uint16_t)((acc) - (acc));
    goto L_0a8f;
L_0a85:;
    dst_reg = (uint16_t)(attr_val);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(dst_reg + 0x2e28)));
L_0a8f:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x16)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x16) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = param_channel_cfg_get(wfm_id, 0x1U, frame_bp - 0x10, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x14)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x14) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x30)));
    if ((acc) != (0x1U)) { goto L_0af8; }
    dst_reg = (uint16_t)(buf_off);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (tmp_val));
    data_seg = (uint16_t)(cur_val);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    status = (uint16_t)(acc);
    base_reg = (uint16_t)(0xAD4U);
    cnt_reg = (uint16_t)(0x3U);
L_0ac9:;
    base_reg = (uint16_t)((base_reg) + 1U);
    base_reg = (uint16_t)((base_reg) + 1U);
    cmp_lhs = (uint16_t)(acc); cmp_rhs = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(base_reg)));
    if (--cnt_reg != 0U) { goto L_0ac9; }
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg - 0x7fff), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg - 0x7fff))) + ((uint8_t)(acc & 0xFFU))));
    data_reg = (uint16_t)((data_reg & 0x00FFU) | (((uint16_t)(((uint8_t)((data_reg >> 8) & 0xFFU)) | ((uint8_t)(data_reg & 0xFFU))) & 0xFFU) << 8));
    data_reg = (uint16_t)((data_reg & 0x00FFU) | (((uint16_t)(((uint8_t)((data_reg >> 8) & 0xFFU)) | ((uint8_t)(data_reg & 0xFFU))) & 0xFFU) << 8));
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(((uint8_t)(cnt_reg & 0xFFU)) | (mem_rd8(0x1130U, (uint16_t)(frame_bp + dst_reg - 0x9ba)))) & 0xFFU));
    acc = (uint16_t)((acc) ^ (0x8000U));
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x7U) & 0xFFU));
    acc = (uint16_t)((uint16_t)((int16_t)(acc) >> (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    acc = (uint16_t)((acc) & (0x1FFU));
    status = (uint16_t)(acc);
    dst_reg = (uint16_t)(buf_off);
    dst_reg = (uint16_t)((dst_reg) + 1U);
    goto L_0b2d;
L_0af8:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x14)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x14) + 2U));
    fp_acc = (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x4c)));
    fp_val = ((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x4c))));
    acc = wfm_fpu_dispatch_8(wfm_id);
    src_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x14)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x14) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x2a))) == (0x0U)) { goto L_0b21; }
    acc = (uint16_t)(buf_off);
    acc = (uint16_t)((acc) - (mem_rd16(data_seg, (uint16_t)(dst_reg + 0x2c))));
    goto L_0b24;
L_0b21:;
    acc = (uint16_t)(buf_off);
L_0b24:;
    { int16_t divisor = (int16_t)(src_reg); if (divisor != 0) { int32_t numer = ((int32_t)(int16_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    status = (uint16_t)(acc);
    dst_reg = (uint16_t)(buf_off);
L_0b2d:;
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (tmp_val));
    data_seg = (uint16_t)(cur_val);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    slot_idx = (uint16_t)(acc);
    base_reg = (uint16_t)(0xB4BU);
    cnt_reg = (uint16_t)(0x3U);
L_0b40:;
    base_reg = (uint16_t)((base_reg) + 1U);
    base_reg = (uint16_t)((base_reg) + 1U);
    cmp_lhs = (uint16_t)(acc); cmp_rhs = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(base_reg)));
    if (--cnt_reg != 0U) { goto L_0b40; }
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg - 0x7fff), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg - 0x7fff))) + ((uint8_t)(acc & 0xFFU))));
    base_reg = (uint16_t)((base_reg) | (mem_rd16(data_seg, (uint16_t)(base_reg - 0x60f5))));
    base_reg = (uint16_t)((base_reg) | (mem_rd16(0x1130U, (uint16_t)(frame_bp + dst_reg - 0x20d2))));
    acc = call_far_rom(0x5EDDU, 0x9B2DU, ext_seg, 0U);
    cmp_lhs = ((fp_acc) < (mem_fpu_rd32_bits(mem_rd32(0x1130U, (uint16_t)(frame_bp + dst_reg + 0x46dd))))) ? 0U : (((fp_acc) > (mem_fpu_rd32_bits(mem_rd32(0x1130U, (uint16_t)(frame_bp + dst_reg + 0x46dd))))) ? 2U : 1U); cmp_rhs = 1U;
    fp_acc = (fp_acc * mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2d92))));
    fp_acc = (fp_acc / fp_offset);
    fp_scale = (fp_acc);
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)((acc) ^ (0x8000U));
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x7U) & 0xFFU));
    acc = (uint16_t)((uint16_t)((int16_t)(acc) >> (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    acc = (uint16_t)((acc) & (0x1FFU));
    acc = rom_fpu_load_i16(1U, acc);
    fp_acc = (fp_acc + fp_scale);
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    slot_idx = (uint16_t)(acc);
    acc = wfm_fpu_init_fields(status, slot_idx, buf_seg, sample_cnt, scale_idx, mode);
    return acc;
}

/* ============================================================================
 * 8B51:0BBF (phys 0x8C0CF..0x8C1CB, size=253B)
 * 80287 FPU waveform math core: init_fields
 * ============================================================================ */
uint16_t wfm_fpu_init_fields(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8B51U;
    (void)buf_seg; (void)sample_cnt; (void)scale_idx; (void)mode;
    status = (uint16_t)(0x1U);
    if ((buf_off) != (0x8000U)) { goto L_0bdd; }
    status = (uint16_t)(0xFFU);
    buf_off = (uint16_t)(0x0U);
    goto L_0c00;
L_0bdd:;
    if ((int16_t)(buf_off) >= (int16_t)(0x0U)) { goto L_0bef; }
    buf_off = (uint16_t)(0x0U);
    status = (uint16_t)(0x3U);
    goto L_0c00;
L_0bef:;
    if ((int16_t)(buf_off) <= (int16_t)(0x1FFU)) { goto L_0c00; }
    buf_off = (uint16_t)(0x1FFU);
    status = (uint16_t)(0x2U);
L_0c00:;
    if ((wfm_id) != (0x8000U)) { goto L_0c1e; }
    if ((status) != (0x1U)) { goto L_0c14; }
    status = (uint16_t)(0xFEU);
    goto L_0c41;
L_0c14:;
    acc = (uint16_t)((acc) - (acc));
    status = (uint16_t)(acc);
    wfm_id = (uint16_t)(acc);
    goto L_0c41;
L_0c1e:;
    if ((int16_t)(wfm_id) >= (int16_t)(0x0U)) { goto L_0c30; }
    status = (uint16_t)(0x5U);
    wfm_id = (uint16_t)(0x0U);
    goto L_0c41;
L_0c30:;
    if ((int16_t)(wfm_id) <= (int16_t)(0x1FFU)) { goto L_0c41; }
    status = (uint16_t)(0x4U);
    wfm_id = (uint16_t)(0x1FFU);
L_0c41:;
    if ((status) == (0xFFU)) { goto L_0ca3; }
    if ((status) == (0xFEU)) { goto L_0c86; }
    dst_reg = (uint16_t)(status);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(dst_reg + 0x2e32)));
    wfm_id = (uint16_t)((wfm_id) + (acc));
    src_reg = (uint16_t)(status);
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0144U));
    if ((acc) != (0x1U)) { goto L_0c76; }
    acc = (uint16_t)(buf_off);
    goto L_0c7f;
L_0c76:;
    acc = (uint16_t)(buf_off);
    { int16_t divisor = (int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d9c))); if (divisor != 0) { int32_t numer = ((int32_t)(int16_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
L_0c7f:;
    acc = (uint16_t)((acc) + (mem_rd16(0x8B51U, (uint16_t)(src_reg + 0x2e34))));
    goto L_0ca0;
L_0c86:;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0144U));
    if ((acc) != (0x1U)) { goto L_0c97; }
    acc = (uint16_t)(buf_off);
    goto L_0ca0;
L_0c97:;
    acc = (uint16_t)(buf_off);
    { int16_t divisor = (int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d9c))); if (divisor != 0) { int32_t numer = ((int32_t)(int16_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
L_0ca0:;
    buf_off = (uint16_t)(acc);
L_0ca3:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(wfm_id);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    acc = (uint16_t)(buf_off);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = (uint16_t)(status);
    return acc;
}

/* ============================================================================
 * 8B51:0CBC (phys 0x8C1CC..0x8C7B5, size=1514B)
 * 80287 FPU waveform math core: dispatch (jump-table dispatch)
 * ============================================================================ */
uint16_t wfm_fpu_dispatch_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags, uint16_t aux_val)
{
    uint16_t attr_val = 0U;
    uint16_t cfg_word = 0U;
    uint16_t chan_idx = 0U;
    uint16_t col_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t dst_idx = 0U;
    uint16_t entry_id = 0U;
    uint16_t err_code = 0U;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t mask_bits = 0U;
    uint16_t range_hi = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t row_idx = 0U;
    uint16_t slot_idx = 0U;
    uint16_t src_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8B51U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)scale_idx; (void)mode; (void)dst_idx; (void)err_code; (void)range_hi; (void)fp_tmp;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    status = (uint16_t)(acc);
    slot_idx = (uint16_t)(0x0U);
    cur_val = (uint16_t)(0x1FFU);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    data_reg = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d42)));
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(data_reg);
    rec_seg = (uint16_t)(0x0U);
    chan_idx = (uint16_t)(0x0U);
    entry_id = (uint16_t)(0x0U);
    cfg_word = (uint16_t)(0x0U);
    if ((wfm_id) != (0x0U)) { goto L_0d0b; }
    acc = (uint16_t)((acc) + 1U);
    acc = (uint16_t)((acc) + 1U);
    goto L_0d14;
L_0d0b:;
    acc = (uint16_t)(limit_val);
    data_reg = (uint16_t)(tmp_val);
    acc = (uint16_t)((acc) + (0x4U));
L_0d14:;
    err_code = (uint16_t)(acc);
    range_hi = (uint16_t)(data_reg);
    acc = (uint16_t)(buf_seg);
    if ((uint16_t)(acc) <= (uint16_t)(0x2U)) { goto L_0d25; }
    goto L_114b;
L_0d25:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0d34;
    case 1U: goto L_1117;
    case 2U: goto L_1136;
    default: break;
    }
L_0d34:;
    dst_idx = (uint16_t)(0x1U);
    if ((wfm_id) != (0x1U)) { goto L_0d68; }
    acc = wfm_fpu_process(status, limit_val, tmp_val);
    status = (uint16_t)(acc);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    data_reg = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d42)));
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(data_reg);
L_0d68:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x20)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x20) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    attr_val = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x28)));
    acc = (uint16_t)((acc) - 1U);
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x30)));
    if ((acc) == (0x1U)) { goto L_0d86; }
    goto L_0f5d;
L_0d86:;
    cur_val = (uint16_t)((cur_val) & (0xFFFEU));
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x26BEU, 0x0008U), 0x1U);
    acc = param_timebase_get(status, 0xDU, frame_bp - 0x26, 0x1130U);
    if ((mask_bits) != (0x1U)) { goto L_0dbb; }
    goto L_0e85;
L_0dbb:;
    acc = cursor_t16_process(status, mem_rd16(0x8B51U, (uint16_t)(0x2da2)), mem_rd16(0x8B51U, (uint16_t)(0x2da4)), mem_rd16(0x8B51U, (uint16_t)(0x2da6)), mem_rd16(0x8B51U, (uint16_t)(0x2da8)));
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0de1; }
    goto L_0e85;
L_0de1:;
    acc = rom_ipc_recv(5U, mem_rd16(0x1EDFU, 0x0002U), frame_bp - 0x16, 0x1130U, acc, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0de1; }
    acc = wfm_router_subscribe_impl(mem_rd16(0x1EDFU, 0x0004U), mem_rd16(0x1EDFU, 0x0002U), 0x1U, mem_rd16(0x1EDFU, 0x0006U));
    chan_idx = (uint16_t)(0x1U);
    rec_seg = (uint16_t)(0x1U);
L_0e28:;
    acc = rom_sub_F2EB_014F(5U, mem_rd16(0x1EDFU, 0x0002U), frame_bp - 0x1c, 0x1130U, 0x6U, 0xC8U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0e85; }
    acc = rom_sub_ECF2_00AE(0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0e5b; }
    if ((mem_rd16(0x26C3U, 0x0000U)) != (0x0U)) { goto L_0e28; }
L_0e5b:;
    acc = wfm_router_subscribe_impl(mem_rd16(0x1EDFU, 0x0004U), mem_rd16(0x1EDFU, 0x0002U), 0U, mem_rd16(0x1EDFU, 0x0006U));
    rec_seg = (uint16_t)(0x0U);
    chan_idx = (uint16_t)(0x0U);
L_0e85:;
    acc = param_channel_cfg_get(status, 0x1U, frame_bp - 0x30, 0x1130U);
    if ((buf_off) != (0x0U)) { goto L_0eb9; }
    dst_reg = (uint16_t)(attr_val);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (col_idx));
    data_seg = (uint16_t)(row_idx);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    step_cnt = (uint16_t)(acc);
    slot_idx = (uint16_t)(acc);
    rec_off = (uint16_t)(0x0U);
    goto L_0ed3;
L_0eb9:;
    dst_reg = (uint16_t)(attr_val);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + 1U);
    dst_reg = (uint16_t)((dst_reg) + 1U);
    dst_reg = (uint16_t)((dst_reg) + (col_idx));
    data_seg = (uint16_t)(row_idx);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    step_cnt = (uint16_t)(acc);
    slot_idx = (uint16_t)(acc);
    rec_off = (uint16_t)(0x6U);
L_0ed3:;
    if ((rec_seg) == (0x0U)) { goto L_0ef6; }
    acc = call_bank1_api(0xC7BFU, 0x07EFU, mem_rd16(0x1EDFU, 0x0004U), mem_rd16(0x1EDFU, 0x0002U), mem_rd16(0x1EDFU, 0x0006U), 0U); /* wfm_router_publish */
L_0ef6:;
    if ((chan_idx) == (0x0U)) { goto L_0f1c; }
    acc = wfm_router_subscribe_impl(mem_rd16(0x1EDFU, 0x0004U), mem_rd16(0x1EDFU, 0x0002U), 0U, mem_rd16(0x1EDFU, 0x0006U));
L_0f1c:;
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x26BEU, 0x0008U));
    acc = (uint16_t)(step_cnt);
    base_reg = (uint16_t)(0xF3FU);
    cnt_reg = (uint16_t)(0x3U);
L_0f34:;
    base_reg = (uint16_t)((base_reg) + 1U);
    base_reg = (uint16_t)((base_reg) + 1U);
    cmp_lhs = (uint16_t)(acc); cmp_rhs = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(base_reg)));
    if (--cnt_reg != 0U) { goto L_0f34; }
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0f55; }
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg - 0x7fff), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg - 0x7fff))) + ((uint8_t)(acc & 0xFFU))));
    if ((int16_t)(cmp_lhs) > (int16_t)(cmp_rhs)) { goto L_0f95; }
    base_reg = (uint16_t)((base_reg) - 1U);
    dst_reg = (uint16_t)((dst_reg) + (acc));
    src_reg = (uint16_t)((src_reg) + 1U);
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg))) + ((uint8_t)(acc & 0xFFU))));
    goto L_114b;
L_0f55:;
    slot_idx = (uint16_t)(0x0U);
    goto L_114b;
L_0f5d:;
    if ((buf_off) != (0x0U)) { goto L_0f76; }
    rec_off = (uint16_t)(0x2U);
    acc = (uint16_t)(attr_val);
    step_cnt = (uint16_t)(acc);
L_0f6e:;
    entry_id = (uint16_t)(0x1U);
    goto L_114b;
L_0f76:;
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x26BEU, 0x0008U), 0x1U);
L_0f95:;
    acc = param_timebase_get(0U, 0U, 0U, 0U);
    if ((mask_bits) != (0x1U)) { goto L_0fa6; }
    goto L_1066;
L_0fa6:;
    acc = cursor_t16_process(status, mem_rd16(0x8B51U, (uint16_t)(0x2da2)), mem_rd16(0x8B51U, (uint16_t)(0x2da4)), mem_rd16(0x8B51U, (uint16_t)(0x2da6)), mem_rd16(0x8B51U, (uint16_t)(0x2da8)));
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0fcc; }
    goto L_1066;
L_0fcc:;
    acc = rom_ipc_recv(5U, mem_rd16(0x1EDFU, 0x0002U), frame_bp - 0x16, 0x1130U, acc, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0fcc; }
    acc = wfm_router_subscribe_impl(mem_rd16(0x1EDFU, 0x0004U), mem_rd16(0x1EDFU, 0x0002U), 0x1U, mem_rd16(0x1EDFU, 0x0006U));
    chan_idx = (uint16_t)(0x1U);
    rec_seg = (uint16_t)(0x1U);
    acc = rom_sub_F2EB_014F(5U, mem_rd16(0x1EDFU, 0x0002U), frame_bp - 0x1c, 0x1130U, 0x6U, 0xC8U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_1066; }
    acc = rom_sub_ECF2_00AE(0U);
    acc = (uint16_t)((acc) | (acc));
    acc = wfm_router_subscribe_impl(mem_rd16(0x1EDFU, 0x0004U), mem_rd16(0x1EDFU, 0x0002U), 0U, mem_rd16(0x1EDFU, 0x0006U));
    rec_seg = (uint16_t)(0x0U);
    chan_idx = (uint16_t)(0x0U);
L_1066:;
    acc = param_channel_cfg_get(status, 0x1U, frame_bp - 0x30, 0x1130U);
    rec_off = (uint16_t)(0x6U);
    dst_reg = (uint16_t)(attr_val);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (col_idx));
    data_seg = (uint16_t)(row_idx);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    step_cnt = (uint16_t)(acc);
    slot_idx = (uint16_t)(acc);
    base_reg = (uint16_t)(0x10A3U);
    cnt_reg = (uint16_t)(0x3U);
L_1098:;
    base_reg = (uint16_t)((base_reg) + 1U);
    base_reg = (uint16_t)((base_reg) + 1U);
    cmp_lhs = (uint16_t)(acc); cmp_rhs = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(base_reg)));
    if (--cnt_reg != 0U) { goto L_1098; }
    if ((cmp_lhs) != (cmp_rhs)) { goto L_10b8; }
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg - 0x7fff), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg - 0x7fff))) + ((uint8_t)(acc & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(dst_reg - 0x42f0), (uint8_t)((mem_rd8(data_seg, (uint16_t)(dst_reg - 0x42f0))) + ((uint8_t)((base_reg >> 8) & 0xFFU))));
    base_reg = (uint16_t)((base_reg & 0x00FFU) | (((uint16_t)(((uint8_t)((base_reg >> 8) & 0xFFU)) + ((uint8_t)(acc & 0xFFU))) & 0xFFU) << 8));
    src_reg = (uint16_t)((src_reg) + 1U);
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg))) + ((uint8_t)(acc & 0xFFU))));
    goto L_10bd;
L_10b8:;
    slot_idx = (uint16_t)(0x0U);
L_10bd:;
    if ((rec_seg) == (0x0U)) { goto L_10e0; }
    acc = call_bank1_api(0xC7BFU, 0x07EFU, mem_rd16(0x1EDFU, 0x0004U), mem_rd16(0x1EDFU, 0x0002U), mem_rd16(0x1EDFU, 0x0006U), 0U); /* wfm_router_publish */
L_10e0:;
    if ((chan_idx) == (0x0U)) { goto L_1106; }
    acc = wfm_router_subscribe_impl(mem_rd16(0x1EDFU, 0x0004U), mem_rd16(0x1EDFU, 0x0002U), 0U, mem_rd16(0x1EDFU, 0x0006U));
L_1106:;
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x26BEU, 0x0008U));
    goto L_1146;
L_1117:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x20)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x20) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)));
    step_cnt = (uint16_t)(acc);
    attr_val = (uint16_t)(acc);
    rec_off = (uint16_t)(0x4U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x30)));
    if ((acc) == (0x1U)) { goto L_114b; }
    goto L_0f6e;
L_1136:;
    rec_off = (uint16_t)(0x8U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x20)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x20) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    step_cnt = (uint16_t)(acc);
    attr_val = (uint16_t)(acc);
L_1146:;
    cfg_word = (uint16_t)(0x1U);
L_114b:;
    acc = (uint16_t)(sample_cnt);
    if ((uint16_t)(acc) <= (uint16_t)(0x4U)) { goto L_1156; }
    goto L_1282;
L_1156:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_1169;
    case 1U: goto L_1189;
    case 2U: goto L_1282;
    case 3U: goto L_1282;
    case 4U: goto L_1189;
    default: break;
    }
L_1169:;
    acc = wfm_fpu_dispatch_9(status, rec_off, step_cnt, flags, aux_val);
L_1180:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
L_1183:;
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (fp_acc));
    goto L_129d;
L_1189:;
    acc = wfm_fpu_dispatch_11(status, rec_off, step_cnt, flags, aux_val);
    src_idx = (uint16_t)(int16_t)(fp_acc);
    if ((entry_id) == (0x0U)) { goto L_11fb; }
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    status = (uint16_t)(acc);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    data_seg = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d42)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x5c)));
    if ((acc) != (0x1U)) { goto L_11e8; }
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x5e)));
    fp_acc = ((double)(int16_t)(src_idx) - mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x5e))));
    src_idx = (uint16_t)(int16_t)(fp_acc);
L_11e8:;
    fp_acc = (double)(int16_t)(src_idx);
    acc = rom_fpu_check_exception(0U);
    acc = cal_scale_fpu_calc_4(0U, 0U, 0U, 0U);
    goto L_1180;
L_11fb:;
    if ((cfg_word) == (0x0U)) { goto L_127b; }
    fp_acc = (double)(int16_t)(src_idx);
    acc = rom_fpu_check_exception(1U, status);
    acc = cal_scale_fpu_calc_6(0U, 0U, 0U, 0U, 0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), ((double)(int16_t)(src_idx)));
    if ((sample_cnt) != (0x4U)) { goto L_129d; }
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    cmp_lhs = ((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))) < (mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2dae))))) ? 0U : (((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))) > (mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2dae))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_123a; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2db6)));
    goto L_1180;
L_123a:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    cmp_lhs = ((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))) < (mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2db6))))) ? 0U : (((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))) > (mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2db6))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_1253; }
    fp_acc = 0.0;
    goto L_1180;
L_1253:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    fp_acc = 1.0;
    fp_acc = (1.0 - mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))));
    fp_scale = (fp_acc);
    fp_acc = 1.0;
    fp_acc = (1.0 + mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))));
    fp_val = (fp_acc);
    fp_acc = (double)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2dbe)));
    fp_acc = ((double)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2dbe))) * fp_val);
    fp_acc = (fp_acc / fp_scale);
    goto L_1183;
L_127b:;
    fp_acc = (double)(int16_t)(src_idx);
    goto L_1180;
L_1282:;
    fp_acc = (double)(int16_t)(attr_val);
    fp_acc = ((double)(int16_t)(attr_val) * mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2d6e))));
    fp_acc = (fp_acc / (double)(int16_t)(cur_val));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (fp_acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x16)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x16) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x8U));
L_129d:;
    acc = (uint16_t)(slot_idx);
    return acc;
}

/* ============================================================================
 * 8B51:12A6 (phys 0x8C7B6..0x8C7E7, size=50B)
 * 80287 FPU waveform math core: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t wfm_fpu_fpu_calc_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_acc; (void)fp_tmp;
    acc = wfm_fpu_dispatch_3(wfm_id, buf_off, buf_seg, 0x1U, frame_bp - 4, 0x1130U, sample_cnt, scale_idx);
    fp_acc = (double)(int16_t)(status);
    return acc;
}

/* ============================================================================
 * 8B51:12D8 (phys 0x8C7E8..0x8C817, size=48B)
 * 80287 FPU waveform math core: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t wfm_fpu_fpu_calc_4(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_acc; (void)fp_tmp;
    acc = wfm_fpu_dispatch_3(wfm_id, buf_off, buf_seg, 0U, frame_bp - 4, 0x1130U, frame_bp - 6, 0x1130U);
    fp_acc = (double)(int16_t)(status);
    return acc;
}

/* ============================================================================
 * 8B51:1308 (phys 0x8C818..0x8C867, size=80B)
 * 80287 FPU waveform math core: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t wfm_fpu_fpu_calc_5(uint16_t wfm_id)
{
    uint16_t cur_val = 0U;
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, dst_reg = 0U, data_seg = 0x8B51U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)cur_val; (void)fp_val; (void)status; (void)fp_acc; (void)fp_tmp; (void)data_reg;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    cur_val = (uint16_t)(acc);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    data_seg = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d42)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x24)));
    tmp_val = (uint16_t)(acc);
    status = (uint16_t)(0x1U);
    fp_acc = (double)(int16_t)(wfm_id);
    fp_val = ((double)(int16_t)(wfm_id));
    base_reg = (uint16_t)(tmp_val);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    base_reg = (uint16_t)(((uint16_t)(base_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    acc = call_far_rom(0x8B51U, (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(base_reg + 0x2e4a))), acc, 0U);
    return acc;
}

/* ============================================================================
 * 8B51:1358 (phys 0x8C868..0x8C8B7, size=80B)
 * 80287 FPU waveform math core: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t wfm_fpu_fpu_calc_6(uint16_t wfm_id)
{
    uint16_t cur_val = 0U;
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, dst_reg = 0U, data_seg = 0x8B51U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)cur_val; (void)fp_val; (void)status; (void)fp_acc; (void)fp_tmp; (void)data_reg;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    cur_val = (uint16_t)(acc);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    data_seg = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d42)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x24)));
    tmp_val = (uint16_t)(acc);
    status = (uint16_t)(0x1U);
    fp_acc = (double)(int16_t)(wfm_id);
    fp_val = ((double)(int16_t)(wfm_id));
    base_reg = (uint16_t)(tmp_val);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    base_reg = (uint16_t)(((uint16_t)(base_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    acc = call_far_rom(0x8B51U, (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(base_reg + 0x2e4e))), acc, 0U);
    return acc;
}

/* ============================================================================
 * 8B51:13A8 (phys 0x8C8B8..0x8C941, size=138B)
 * Executive command opcode 94 handler: 80287 FPU waveform math core (fpu_calc)
 * ============================================================================ */
uint16_t exec_cmd_094_wfm_fpu_fpu_calc(uint16_t msg_off, uint16_t msg_seg)
{
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8B51U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)fp_tmp; (void)data_reg;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    status = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    acc = rom_fpu_check_exception(0U);
    acc = cal_scale_fpu_calc_3(0U, 0U, 0U, 0U);
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    data_seg = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d42)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x5c)));
    if ((acc) != (0x1U)) { goto L_1409; }
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x5e)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x5e))) + fp_val);
    fp_val = (fp_acc);
L_1409:;
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(2U, 0U, 0x3U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = wfm_fpu_dispatch_4(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)), 0U, 0U, 0U, 0U, 0U, 0U);
    acc = wfm_fpu_dispatch_6();
    return acc;
}

/* ============================================================================
 * 8B51:1432 (phys 0x8C942..0x8C9CC, size=139B)
 * Executive command opcode 95 handler: 80287 FPU waveform math core (fpu_calc)
 * ============================================================================ */
uint16_t exec_cmd_095_wfm_fpu_fpu_calc(uint16_t msg_off, uint16_t msg_seg)
{
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8B51U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)fp_tmp; (void)data_reg;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    status = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    acc = rom_fpu_check_exception(0U);
    acc = cal_scale_fpu_calc_3(0U, 0U, 0U, 0U);
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    data_seg = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d42)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x5c)));
    if ((acc) != (0x1U)) { goto L_1493; }
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x5e)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x5e))) + fp_val);
    fp_val = (fp_acc);
L_1493:;
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(2U, 0x1U, 0x3U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = wfm_fpu_dispatch_4(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)), 0U, 0U, 0U, 0U, 0U, 0U);
    acc = wfm_fpu_dispatch_6();
    return acc;
}

/* ============================================================================
 * 8B51:14BD (phys 0x8C9CD..0x8CA20, size=84B)
 * Executive command opcode 111 handler: 80287 FPU waveform math core (fpu_calc)
 * ============================================================================ */
uint16_t exec_cmd_111_wfm_fpu_fpu_calc(uint16_t msg_off, uint16_t msg_seg)
{
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8B51U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)status; (void)fp_acc; (void)fp_tmp;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    status = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    acc = rom_fpu_check_exception(1U, acc);
    acc = cal_scale_fpu_scale_9(0U, 0U, 0U, 0U, 0U);
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(2U, 0U, 0x2U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = wfm_fpu_dispatch_4(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)), 0U, 0U, 0U, 0U, 0U, 0U);
    acc = wfm_fpu_dispatch_6();
    return acc;
}

/* ============================================================================
 * 8B51:1511 (phys 0x8CA21..0x8CA75, size=85B)
 * Executive command opcode 112 handler: 80287 FPU waveform math core (fpu_calc)
 * ============================================================================ */
uint16_t exec_cmd_112_wfm_fpu_fpu_calc(uint16_t msg_off, uint16_t msg_seg)
{
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8B51U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)status; (void)fp_acc; (void)fp_tmp;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    status = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    acc = rom_fpu_check_exception(1U, acc);
    acc = cal_scale_fpu_scale_9(0U, 0U, 0U, 0U, 0U);
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(2U, 0x1U, 0x2U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = wfm_fpu_dispatch_4(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)), 0U, 0U, 0U, 0U, 0U, 0U);
    acc = wfm_fpu_dispatch_6();
    return acc;
}

/* ============================================================================
 * 8B51:1566 (phys 0x8CA76..0x8CB9D, size=296B)
 * 80287 FPU waveform math core: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t wfm_fpu_dispatch_4(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8B51U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_seg; (void)sample_cnt; (void)scale_idx; (void)attr_val; (void)step_cnt; (void)fp_tmp;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    status = (uint16_t)(acc);
    acc = wfm_fpu_eval_2();
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_1584; }
    goto L_1688;
L_1584:;
    acc = cursor_cfg_eval(status, frame_bp - 0xa, 0x1130U);
    if ((mode) != (0x0U)) { goto L_15a4; }
    acc = (uint16_t)(limit_val);
    data_reg = (uint16_t)(tmp_val);
    acc = (uint16_t)((acc) + 1U);
    acc = (uint16_t)((acc) + 1U);
    goto L_15ad;
L_15a4:;
    acc = (uint16_t)(limit_val);
    data_reg = (uint16_t)(tmp_val);
    acc = (uint16_t)((acc) + (0x4U));
L_15ad:;
    attr_val = (uint16_t)(acc);
    step_cnt = (uint16_t)(data_reg);
    if ((flags) != (0x2U)) { goto L_15be; }
    acc = (uint16_t)(0x8U);
    goto L_15c1;
L_15be:;
    acc = (uint16_t)(0x4U);
L_15c1:;
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(wfm_id);
    if ((uint16_t)(acc) > (uint16_t)(0x2U)) { goto L_160a; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_15f4;
    case 1U: goto L_15db;
    case 2U: goto L_160a;
    default: break;
    }
L_15db:;
    fp_acc = (double)(int16_t)(buf_off);
    acc = rom_fpu_check_exception(0U);
    acc = wfm_fpu_dispatch_12(status, slot_idx, 0U, 0U, 0U, 0U);
L_15ef:;
    goto L_162d;
L_15f4:;
    fp_acc = (double)(int16_t)(buf_off);
    acc = rom_fpu_check_exception(0U);
    acc = wfm_fpu_dispatch_10(status, slot_idx, 0U);
    goto L_15ef;
L_160a:;
    fp_acc = (double)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2dc0)));
    fp_acc = ((double)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2dc0))) / mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2d6e))));
    fp_acc = (fp_acc * (double)(int16_t)(buf_off));
    fp_acc = (fp_acc + mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2dc2))));
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
L_162d:;
    cur_val = (uint16_t)(acc);
    fp_acc = (double)(int16_t)(cur_val);
    buf_off = (uint16_t)(int16_t)((double)(int16_t)(cur_val));
    acc = rom_fpu_check_exception(0U);
    acc = wfm_fpu_fpu_compare(status, 0x2U, 0U, 0U, 0U, 0U);
    cur_val = (uint16_t)(acc);
    if ((flags) != (0x2U)) { goto L_165c; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_1665;
L_165c:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    acc = (uint16_t)(cur_val);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(acc));
L_1665:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x24)));
    if ((acc) != (flags)) { goto L_1688; }
    acc = wfm_fpu_ipc_send_3(status, mode, flags, mem_rd16(0x3C00U, 0x015CU));
L_1688:;
    return acc;
}

/* ============================================================================
 * 8B51:168E (phys 0x8CB9E..0x8CC24, size=135B)
 * Executive command opcode 92 handler: 80287 FPU waveform math core (fpu_calc)
 * ============================================================================ */
uint16_t exec_cmd_092_wfm_fpu_fpu_calc(uint16_t msg_off, uint16_t msg_seg)
{
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8B51U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)fp_tmp; (void)data_reg;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    status = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    acc = rom_fpu_check_exception(0U);
    acc = cal_scale_fpu_calc_3(0U, 0U, 0U, 0U);
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    data_seg = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d42)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x5c)));
    if ((acc) != (0x1U)) { goto L_16ef; }
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x5e)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x5e))) + fp_val);
    fp_val = (fp_acc);
L_16ef:;
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(2U, acc, 0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = wfm_fpu_dispatch_5(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)), 0U, 0U, 0U, 0U, 0U, 0U);
    acc = wfm_fpu_dispatch_6();
    return acc;
}

/* ============================================================================
 * 8B51:1715 (phys 0x8CC25..0x8CCAE, size=138B)
 * Executive command opcode 93 handler: 80287 FPU waveform math core (fpu_calc)
 * ============================================================================ */
uint16_t exec_cmd_093_wfm_fpu_fpu_calc(uint16_t msg_off, uint16_t msg_seg)
{
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8B51U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)fp_tmp; (void)data_reg;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    status = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    acc = rom_fpu_check_exception(0U);
    acc = cal_scale_fpu_calc_3(0U, 0U, 0U, 0U);
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    data_seg = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d42)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x5c)));
    if ((acc) != (0x1U)) { goto L_1776; }
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x5e)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x5e))) + fp_val);
    fp_val = (fp_acc);
L_1776:;
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(2U, 0x1U, 0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = wfm_fpu_dispatch_5(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)), 0U, 0U, 0U, 0U, 0U, 0U);
    acc = wfm_fpu_dispatch_6();
    return acc;
}

/* ============================================================================
 * 8B51:179F (phys 0x8CCAF..0x8CD13, size=101B)
 * Executive command opcode 113 handler: 80287 FPU waveform math core (fpu_calc)
 * ============================================================================ */
uint16_t exec_cmd_113_wfm_fpu_fpu_calc(uint16_t msg_off, uint16_t msg_seg)
{
    double fp_val = 0.0;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8B51U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)fp_acc; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    acc = wfm_fpu_eval_2();
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_17fe; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    if ((acc) != (0x1U)) { goto L_17db; }
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = cal_scale_fpu_calc_3(0U, 0U, 0U, 0U);
    fp_val = (fp_val);
L_17db:;
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(2U, 0U, 0x1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = wfm_fpu_dispatch_5(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)), 0U, 0U, 0U, 0U, 0U, 0U);
    acc = wfm_fpu_dispatch_6();
L_17fe:;
    return acc;
}

/* ============================================================================
 * 8B51:1804 (phys 0x8CD14..0x8CD76, size=99B)
 * Executive command opcode 114 handler: 80287 FPU waveform math core (fpu_calc)
 * ============================================================================ */
uint16_t exec_cmd_114_wfm_fpu_fpu_calc(uint16_t msg_off, uint16_t msg_seg)
{
    double fp_val = 0.0;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8B51U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)fp_acc; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    acc = wfm_fpu_eval_2();
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_1861; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    if ((acc) != (0x1U)) { goto L_1840; }
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = cal_scale_fpu_calc_3(0U, 0U, 0U, 0U);
    fp_val = (fp_val);
L_1840:;
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(2U, acc, 0x1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = wfm_fpu_dispatch_5(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)), 0U, 0U, 0U, 0U, 0U, 0U);
    acc = wfm_fpu_dispatch_6();
L_1861:;
    return acc;
}

/* ============================================================================
 * 8B51:1867 (phys 0x8CD77..0x8CF6B, size=501B)
 * 80287 FPU waveform math core: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t wfm_fpu_dispatch_5(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8B51U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_seg; (void)sample_cnt; (void)scale_idx; (void)attr_val; (void)step_cnt; (void)fp_tmp;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    status = (uint16_t)(acc);
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    data_reg = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d42)));
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(data_reg);
    acc = wfm_fpu_eval_2();
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_18a0; }
    goto L_1a56;
L_18a0:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x30)));
    if ((acc) != (0x1U)) { goto L_18b0; }
    wfm_id = (uint16_t)(0x2U);
L_18b0:;
    if ((mode) != (0x0U)) { goto L_18c7; }
    acc = (uint16_t)(limit_val);
    data_reg = (uint16_t)(tmp_val);
    acc = (uint16_t)((acc) + (0x6U));
    attr_val = (uint16_t)(acc);
    step_cnt = (uint16_t)(data_reg);
    goto L_18ea;
L_18c7:;
    acc = (uint16_t)(limit_val);
    data_reg = (uint16_t)(tmp_val);
    acc = (uint16_t)((acc) + (0x8U));
    attr_val = (uint16_t)(acc);
    step_cnt = (uint16_t)(data_reg);
    acc = wfm_fpu_process(slot_idx, limit_val, tmp_val);
    slot_idx = (uint16_t)(acc);
L_18ea:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x24)));
    cur_val = (uint16_t)(acc);
    if ((flags) != (0x0U)) { goto L_18fe; }
    acc = (uint16_t)(0x2U);
    goto L_1901;
L_18fe:;
    acc = (uint16_t)(0x3U);
L_1901:;
    rec_off = (uint16_t)(acc);
    acc = (uint16_t)(wfm_id);
    if ((uint16_t)(acc) > (uint16_t)(0x2U)) { goto L_194b; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_1935;
    case 1U: goto L_191b;
    case 2U: goto L_194b;
    default: break;
    }
L_191b:;
    fp_acc = (double)(int16_t)(buf_off);
    acc = rom_fpu_check_exception(0U);
    acc = wfm_fpu_dispatch_12(slot_idx, rec_off, 0U, 0U, 0U, 0U);
L_192f:;
    goto L_19f1;
L_1935:;
    fp_acc = (double)(int16_t)(buf_off);
    acc = rom_fpu_check_exception(0U);
    acc = wfm_fpu_dispatch_10(slot_idx, rec_off, 0U);
    goto L_192f;
L_194b:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x30)));
    if ((acc) != (0x1U)) { goto L_19b9; }
    fp_acc = (double)(int16_t)(buf_off);
    cmp_lhs = (((double)(int16_t)(buf_off)) < (mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2dca))))) ? 0U : ((((double)(int16_t)(buf_off)) > (mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2dca))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_196f; }
    rec_seg = (uint16_t)(0xC001U);
    goto L_19f4;
L_196f:;
    fp_acc = (double)(int16_t)(buf_off);
    cmp_lhs = (((double)(int16_t)(buf_off)) < (mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2d6e))))) ? 0U : ((((double)(int16_t)(buf_off)) > (mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2d6e))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_1987; }
    rec_seg = (uint16_t)(0x3FFFU);
    goto L_19f4;
L_1987:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x28)));
    acc = (uint16_t)((acc) - 1U);
    acc = (uint16_t)((acc) & (0xFFFEU));
    acc = rom_fpu_load_i16(1U, acc);
    fp_acc = (fp_acc * (double)(int16_t)(buf_off));
    fp_acc = (fp_acc / mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2dd2))));
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    rec_seg = (uint16_t)(acc);
    rec_seg = (uint16_t)(((uint16_t)(rec_seg) << ((0x1U) & 15U)));
    goto L_19f4;
L_19b9:;
    acc = (uint16_t)(slot_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    data_seg = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d42)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x28)));
    acc = (uint16_t)((acc) - 1U);
    acc = rom_fpu_load_i16(1U, acc);
    fp_acc = (fp_acc * (double)(int16_t)(buf_off));
    fp_acc = (fp_acc / mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2d6e))));
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
L_19f1:;
    rec_seg = (uint16_t)(acc);
L_19f4:;
    if ((flags) != (0x0U)) { goto L_1a00; }
    fp_acc = (double)(int16_t)(rec_seg);
    goto L_1a11;
L_1a00:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)((acc) + (rec_seg));
    acc = rom_fpu_load_i16(1U, acc);
L_1a11:;
    buf_off = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(buf_off);
    acc = rom_fpu_check_exception(0U);
    acc = wfm_fpu_fpu_compare(slot_idx, 0x3U, 0U, 0U, 0U, 0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    if ((cur_val) == (0x0U)) { goto L_1a3e; }
    if ((cur_val) != (0x1U)) { goto L_1a56; }
L_1a3e:;
    acc = wfm_fpu_ipc_send_2(status, cur_val, mode, mem_rd16(0x3C00U, 0x015CU));
L_1a56:;
    return acc;
}

/* ============================================================================
 * 8B51:1A5C (phys 0x8CF6C..0x8D17A, size=527B)
 * 80287 FPU waveform math core: dispatch (jump-table dispatch)
 * ============================================================================ */
uint16_t wfm_fpu_dispatch_6(void)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, dst_reg = 0U, data_seg = 0x8B51U;
    (void)data_reg;
    if ((mem_rd16(0x3C00U, 0x015CU)) != (0x0U)) { goto L_1a71; }
    goto L_1c65;
L_1a71:;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    data_seg = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d42)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x24)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x30)));
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(status);
    if ((uint16_t)(acc) <= (uint16_t)(0x3U)) { goto L_1ab0; }
    goto L_1c65;
L_1ab0:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_1bc6;
    case 1U: goto L_1bc6;
    case 2U: goto L_1ac1;
    case 3U: goto L_1b87;
    default: break;
    }
L_1ac1:;
    acc = param_acq_display_set(0x20U, 0x3U, 0x2E72U, 0x8B51U);
    acc = param_acq_display_set(0x21U, 0x3U, 0x2E72U, 0x8B51U);
    acc = param_acq_display_set(0x22U, 0x3U, 0x2E72U, 0x8B51U);
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0188U));
    if ((acc) == (0x3U)) { goto L_1b0f; }
    goto L_1c65;
L_1b0f:;
    acc = param_acq_display_set(0x3BU, 0x3U, 0x2E72U, 0x8B51U);
    acc = param_acq_display_set(0x3CU, 0x3U, 0x2E72U, 0x8B51U);
    acc = param_acq_display_set(0x3DU, 0x3U, 0x2E72U, 0x8B51U);
    acc = param_acq_display_set(0x41U, 0x3U, 0x2E72U, 0x8B51U);
    acc = param_acq_display_set(0x42U, 0x3U, 0x2E72U, 0x8B51U);
    acc = (uint16_t)(0x43U);
    goto L_1c5c;
L_1b87:;
    if ((slot_idx) != (0x1U)) { goto L_1bc6; }
    acc = param_acq_display_set(0x2FU, 0x3U, 0x2E72U, 0x8B51U);
    acc = param_acq_display_set(0x30U, 0x3U, 0x2E72U, 0x8B51U);
    acc = (uint16_t)(0x31U);
    goto L_1c5c;
L_1bc6:;
    acc = param_acq_display_set(0x32U, 0x3U, 0x2E72U, 0x8B51U);
    acc = param_acq_display_set(0x33U, 0x3U, 0x2E72U, 0x8B51U);
    acc = param_acq_display_set(0x34U, 0x3U, 0x2E72U, 0x8B51U);
    acc = param_acq_display_set(0x3EU, 0x3U, 0x2E72U, 0x8B51U);
    acc = param_acq_display_set(0x3FU, 0x3U, 0x2E72U, 0x8B51U);
    acc = param_acq_display_set(0x40U, 0x3U, 0x2E72U, 0x8B51U);
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0186U));
    if ((acc) != (0x7U)) { goto L_1c65; }
    acc = (uint16_t)(0x3AU);
L_1c5c:;
    acc = param_acq_display_set(acc, 0U, 0U, 0U);
L_1c65:;
    return acc;
}

/* ============================================================================
 * 8B51:1C6B (phys 0x8D17B..0x8D368, size=494B)
 * 80287 FPU waveform math core: format_str (80287 FPU)
 * ============================================================================ */
uint16_t wfm_fpu_format_str(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt)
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
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8B51U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)cur_val; (void)limit_val; (void)slot_idx; (void)step_cnt; (void)fp_tmp;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    status = (uint16_t)(acc);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    data_reg = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d42)));
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x24)));
    tmp_val = (uint16_t)(acc);
    attr_val = (uint16_t)(0x0U);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x30)));
    if ((acc) != (0x1U)) { goto L_1ce7; }
    if ((tmp_val) != (0x0U)) { goto L_1ce7; }
    acc = (uint16_t)(buf_seg);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_1d04; }
    if ((acc) == (0x1U)) { goto L_1cf9; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2dd2)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2dd2))) / (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x28))));
L_1cc4:;
    rec_off = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(rec_off);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sprintf_fmt(4U, wfm_id, buf_off, 0x2E74U, 0x8B51U);
    goto L_1e50;
L_1ce7:;
    if ((buf_seg) != (0x1U)) { goto L_1d09; }
    if ((tmp_val) == (0x0U)) { goto L_1d09; }
    if ((tmp_val) == (0x1U)) { goto L_1d09; }
L_1cf9:;
    acc = (uint16_t)((acc) - (acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)((uint8_t)(acc & 0xFFU)));
    goto L_1e53;
L_1d04:;
    fp_acc = 1.0;
    goto L_1cc4;
L_1d09:;
    acc = (uint16_t)(tmp_val);
    if ((acc) == (0x1U)) { goto L_1d54; }
    if ((acc) != (0x2U)) { goto L_1d78; }
    acc = param_trace_desc_get(status, 0x4U, frame_bp - 0x12, 0x1130U);
    acc = param_trace_desc_get(status, 0x1CU, frame_bp - 0xe, 0x1130U);
    acc = param_acq_ctrl_get(attr_val, 0x2U, frame_bp - 0xe, 0x1130U);
    goto L_1dcd;
L_1d54:;
    if ((sample_cnt) != (0x1U)) { goto L_1d78; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)));
    status = (uint16_t)(acc);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    data_reg = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d42)));
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(data_reg);
L_1d78:;
    acc = param_cursor_cfg_get(status, 0x2DU, frame_bp - 0xe, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x32)));
    flags = (uint16_t)(int16_t)(mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x32))));
    if ((tmp_val) == (0x3U)) { goto L_1dcd; }
    if ((buf_seg) != (0x2U)) { goto L_1db9; }
    acc = wfm_fpu_dispatch_8(status);
    acc = rom_fpu_load_i16(1U, acc);
    goto L_1dc5;
L_1db9:;
    if ((buf_seg) != (0x1U)) { goto L_1dcd; }
    fp_acc = (double)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d9c)));
L_1dc5:;
    fp_acc = ((double)(int16_t)(flags) / fp_acc);
    flags = (uint16_t)(int16_t)(fp_acc);
L_1dcd:;
    dst_reg = (uint16_t)(buf_seg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    fp_acc = (double)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(dst_reg + 0x2e2c)));
    fp_acc = ((double)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(dst_reg + 0x2e2c))) / mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2d92))));
    fp_acc = (fp_acc * (double)(int16_t)(flags));
    flags = (uint16_t)(int16_t)(fp_acc);
    if ((tmp_val) != (0x2U)) { goto L_1e02; }
    fp_acc = (double)(int16_t)(flags);
    acc = rom_fpu_check_exception(1U, status);
    acc = cal_scale_get_state(0U, 0U, 0U, 0U, 0U);
    goto L_1e13;
L_1e02:;
    fp_acc = (double)(int16_t)(flags);
    acc = rom_fpu_check_exception(0U);
    acc = cal_scale_fpu_calc_4(0U, 0U, 0U, 0U);
L_1e13:;
    flags = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(flags);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sprintf_len(4U, wfm_id, buf_off, 0x2E7AU, 0x8B51U);
    acc = (uint16_t)((acc) + (wfm_id));
    data_reg = (uint16_t)(buf_off);
    step_cnt = (uint16_t)(acc);
    limit_val = (uint16_t)(data_reg);
    acc = param_acq_ctrl_get(attr_val, 0x3U, acc, data_reg);
L_1e50:;
    acc = (uint16_t)(0x1U);
L_1e53:;
    return acc;
}

/* ============================================================================
 * 8B51:1E59 (phys 0x8D369..0x8D385, size=29B)
 * 80287 FPU waveform math core: get_state
 * ============================================================================ */
uint16_t wfm_fpu_get_state(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t acc = 0U;
    acc = wfm_fpu_format_str(wfm_id, buf_off, buf_seg, 0U);
    return acc;
}

/* ============================================================================
 * 8B51:1E76 (phys 0x8D386..0x8D3A3, size=30B)
 * 80287 FPU waveform math core: get_state
 * ============================================================================ */
uint16_t wfm_fpu_get_state_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t acc = 0U;
    acc = wfm_fpu_format_str(wfm_id, buf_off, buf_seg, 0x1U);
    return acc;
}

/* ============================================================================
 * 8B51:1E94 (phys 0x8D3A4..0x8D44C, size=169B)
 * 80287 FPU waveform math core: format_str (80287 FPU)
 * ============================================================================ */
uint16_t wfm_fpu_format_str_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t cur_val = 0U;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8B51U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    status = (uint16_t)(acc);
    if ((buf_seg) != (0x5U)) { goto L_1eb1; }
    acc = (uint16_t)(0x1FU);
    goto L_1eb4;
L_1eb1:;
    acc = (uint16_t)(0x22U);
L_1eb4:;
    slot_idx = (uint16_t)(acc);
    acc = wfm_fpu_dispatch_7(status, slot_idx, frame_bp - 6, 0x1130U);
    fp_val = (fp_acc);
    if ((cur_val) != (0x8U)) { goto L_1ef2; }
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = rom_sprintf_fmt(4U, wfm_id, buf_off, 0x2E7EU, 0x8B51U);
    goto L_1f37;
L_1ef2:;
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = rom_sprintf_endptr(4U, wfm_id, buf_off, 0x2E84U, 0x8B51U);
    wfm_id = (uint16_t)(acc);
    buf_off = (uint16_t)(data_reg);
L_1f14:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg - 1))) != (0x20U)) { goto L_1f22; }
    wfm_id = (uint16_t)((wfm_id) - 1U);
    goto L_1f14;
L_1f22:;
    acc = param_acq_ctrl_get(cur_val, 0x3U, wfm_id, buf_off);
L_1f37:;
    return acc;
}

/* ============================================================================
 * 8B51:1F3D (phys 0x8D44D..0x8D67A, size=558B)
 * 80287 FPU waveform math core: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t wfm_fpu_dispatch_7(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8B51U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_seg; (void)sample_cnt; (void)limit_val; (void)fp_tmp;
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    data_reg = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d42)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x24)));
    cur_val = (uint16_t)(acc);
    if ((buf_off) == (0x20U)) { goto L_1f78; }
    if ((buf_off) == (0x21U)) { goto L_1f78; }
    if ((buf_off) != (0x1FU)) { goto L_1f7c; }
L_1f78:;
    acc = (uint16_t)((acc) - (acc));
    goto L_1f7f;
L_1f7c:;
    acc = (uint16_t)(0x1U);
L_1f7f:;
    tmp_val = (uint16_t)(acc);
    limit_val = (uint16_t)(0x1U);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2de2)));
    step_cnt = (uint16_t)(int16_t)(mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2de2))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x30)));
    if ((acc) != (0x1U)) { goto L_2010; }
    if ((cur_val) != (0x0U)) { goto L_2010; }
    acc = (uint16_t)(buf_off);
    acc = (uint16_t)((acc) - (0x1FU));
    if ((uint16_t)(acc) > (uint16_t)(0x5U)) { goto L_1fc2; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_2009;
    case 1U: goto L_1ffa;
    case 2U: goto L_2000;
    case 3U: goto L_2009;
    case 4U: goto L_1ffa;
    case 5U: goto L_2000;
    default: break;
    }
L_1fc2:;
    dst_reg = (uint16_t)(cur_val);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    if ((cur_val) != (0x2U)) { goto L_1fe5; }
    acc = (uint16_t)(0x1U);
    goto L_1fe7;
L_1fe5:;
    acc = (uint16_t)((acc) - (acc));
L_1fe7:;
    acc = wfm_fpu_dispatch_3(tmp_val, acc, 0U, 0U, 0U, 0U, 0U, 0U);
    fp_acc = (double)(int16_t)(step_cnt);
    goto L_2165;
L_1ffa:;
    fp_acc = 0.0;
    goto L_2165;
L_2000:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2d6e)));
    goto L_2165;
L_2009:;
    attr_val = (uint16_t)(0x2U);
    goto L_1fc2;
L_2010:;
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((acc) - 1U);
    if ((uint16_t)(acc) <= (uint16_t)(0x2U)) { goto L_201c; }
    goto L_20b7;
L_201c:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_2087;
    case 1U: goto L_202b;
    case 2U: goto L_202b;
    default: break;
    }
L_202b:;
    if ((cur_val) != (0x2U)) { goto L_2036; }
    acc = (uint16_t)(0x8U);
    goto L_2039;
L_2036:;
    acc = (uint16_t)(0x4U);
L_2039:;
    attr_val = (uint16_t)(acc);
    acc = (uint16_t)(buf_off);
    acc = (uint16_t)((acc) - (0x1FU));
    if ((uint16_t)(acc) <= (uint16_t)(0x5U)) { goto L_204a; }
    goto L_20f8;
L_204a:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_20f3;
    case 1U: goto L_205f;
    case 2U: goto L_207c;
    case 3U: goto L_20f3;
    case 4U: goto L_205f;
    case 5U: goto L_207c;
    default: break;
    }
L_205f:;
    acc = (uint16_t)((acc) - (acc));
L_2067:;
L_206b:;
    acc = wfm_fpu_dispatch_11(wfm_id, 0U, 0U, 0U, 0U);
    step_cnt = (uint16_t)(int16_t)(fp_acc);
    goto L_20f8;
L_207c:;
    acc = (uint16_t)(0x1FFU);
    goto L_2067;
L_2087:;
    if ((buf_off) == (0x24U)) { goto L_2093; }
    if ((buf_off) != (0x23U)) { goto L_20b7; }
L_2093:;
    acc = wfm_fpu_process(wfm_id, slot_idx, status);
    wfm_id = (uint16_t)(acc);
    acc = cursor_cfg_eval(wfm_id, frame_bp - 4, 0x1130U);
L_20b7:;
    acc = (uint16_t)(buf_off);
    acc = (uint16_t)((acc) - (0x20U));
    if ((uint16_t)(acc) > (uint16_t)(0x4U)) { goto L_20f3; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_20d5;
    case 1U: goto L_20e4;
    case 2U: goto L_20f3;
    case 3U: goto L_20d5;
    case 4U: goto L_20e4;
    default: break;
    }
L_20d5:;
    acc = (uint16_t)((acc) - (acc));
L_20dd:;
    goto L_206b;
L_20e4:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x28)));
    acc = (uint16_t)((acc) - 1U);
    goto L_20dd;
L_20f3:;
    attr_val = (uint16_t)(0x1U);
L_20f8:;
    if ((attr_val) != (0x1U)) { goto L_2101; }
    goto L_1fc2;
L_2101:;
    if ((cur_val) != (0x2U)) { goto L_211d; }
    fp_acc = (double)(int16_t)(step_cnt);
    acc = rom_fpu_check_exception(1U, wfm_id);
    acc = cal_scale_fpu_calc_6(0U, 0U, 0U, 0U, 0U);
    goto L_2165;
L_211d:;
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    data_seg = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d42)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x5c)));
    if ((acc) != (0x1U)) { goto L_2154; }
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x5e)));
    fp_acc = ((double)(int16_t)(step_cnt) - mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x5e))));
    step_cnt = (uint16_t)(int16_t)(fp_acc);
L_2154:;
    fp_acc = (double)(int16_t)(step_cnt);
    acc = rom_fpu_check_exception(0U);
    acc = cal_scale_fpu_calc_4(0U, 0U, 0U, 0U);
L_2165:;
    return acc;
}

/* ============================================================================
 * 8B51:216B (phys 0x8D67B..0x8D76C, size=242B)
 * 80287 FPU waveform math core: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t wfm_fpu_fpu_calc_7(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t cur_val = 0U;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8B51U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_off; (void)buf_seg; (void)fp_tmp; (void)data_reg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(wfm_id);
    if ((acc) != (mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)))) { goto L_2187; }
    goto L_2257;
L_2187:;
    tmp_val = (uint16_t)(0x1U);
    limit_val = (uint16_t)(0x1U);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    data_seg = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d42)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x28)));
    step_cnt = (uint16_t)(acc);
    acc = param_wfm_attr_get(wfm_id, 0x1U, frame_bp - 0x10, 0x1130U);
    acc = param_wfm_attr_get(status, 0x1U, frame_bp - 0x12, 0x1130U);
    if ((tmp_val) != (0x0U)) { goto L_2232; }
    if ((limit_val) != (0x0U)) { goto L_2232; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = wfm_fpu_dispatch_11(status, 0x2U, mem_rd16(data_seg, (uint16_t)(dst_reg + 8)), frame_bp - 4, 0x1130U);
    fp_val = (fp_acc);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = wfm_fpu_dispatch_12(wfm_id, 0x2U, 0U, 0U, 0U, 0U);
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_2220; }
    cur_val = (uint16_t)(0x0U);
    goto L_223d;
L_2220:;
    acc = (uint16_t)(step_cnt);
    acc = (uint16_t)((acc) - 1U);
    if ((int16_t)(acc) >= (int16_t)(cur_val)) { goto L_223d; }
L_2229:;
    acc = (uint16_t)(step_cnt);
    acc = (uint16_t)((acc) - 1U);
    cur_val = (uint16_t)(acc);
    goto L_223d;
L_2232:;
    if ((tmp_val) != (0x1U)) { goto L_2229; }
    cur_val = (uint16_t)(0x7FFFU);
L_223d:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = (uint16_t)(cur_val);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(acc));
    acc = (uint16_t)(wfm_id);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(acc));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x24))) != (0x0U)) { goto L_2257; }
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x24), (uint16_t)(0x1U));
L_2257:;
    return acc;
}

/* ============================================================================
 * 8B51:225D (phys 0x8D76D..0x8D800, size=148B)
 * 80287 FPU waveform math core: process
 * ============================================================================ */
uint16_t wfm_fpu_process(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8B51U;
    (void)buf_off; (void)buf_seg; (void)data_reg;
    status = (uint16_t)(0x1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)));
    slot_idx = (uint16_t)(acc);
    acc = param_wfm_attr_get(slot_idx, 0x1U, frame_bp - 2, 0x1130U);
    if ((status) == (0x1U)) { goto L_22ae; }
    acc = (uint16_t)(slot_idx);
    if ((acc) == (wfm_id)) { goto L_22bc; }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    data_seg = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d42)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x30)));
    if ((acc) != (0x1U)) { goto L_22bc; }
L_22ae:;
    acc = (uint16_t)(wfm_id);
    slot_idx = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(acc));
    goto L_22d0;
L_22bc:;
    acc = (uint16_t)(slot_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    data_seg = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d42)));
L_22d0:;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x28)));
    cur_val = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    if ((int16_t)(acc) < (int16_t)(cur_val)) { goto L_22e8; }
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((acc) - 1U);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(acc));
L_22e8:;
    acc = (uint16_t)(slot_idx);
    return acc;
}

/* ============================================================================
 * 8B51:22F1 (phys 0x8D801..0x8D84A, size=74B)
 * 80287 FPU waveform math core: eval
 * ============================================================================ */
uint16_t wfm_fpu_eval_2(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    if ((acc) != (0xFFFFU)) { goto L_2308; }
    acc = (uint16_t)(0x1U);
    goto L_230a;
L_2308:;
    acc = (uint16_t)((acc) - (acc));
L_230a:;
    status = (uint16_t)(acc);
    if ((status) == (0x0U)) { goto L_2328; }
    acc = rom_report_instrument_error(5U, 0xFAU, acc, 0U, acc, 0xFFFFU);
L_2328:;
    if ((status) != (0x0U)) { goto L_2333; }
    acc = (uint16_t)(0x1U);
    goto L_2335;
L_2333:;
    acc = (uint16_t)((acc) - (acc));
L_2335:;
    return acc;
}

/* ============================================================================
 * 8B51:233B (phys 0x8D84B..0x8D929, size=223B)
 * 80287 FPU waveform math core: fpu_compare (80287 FPU)
 * ============================================================================ */
uint16_t wfm_fpu_fpu_compare(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8B51U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)sample_cnt; (void)scale_idx; (void)mode; (void)fp_acc; (void)fp_tmp;
    fp_acc = (double)(int16_t)(buf_seg);
    cmp_lhs = (((double)(int16_t)(buf_seg)) < (mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2dea))))) ? 0U : ((((double)(int16_t)(buf_seg)) > (mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2dea))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_235c; }
    fp_acc = (double)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2df2)));
    goto L_237f;
L_235c:;
    fp_acc = (double)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2df4)));
    cmp_lhs = (((double)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2df4)))) < ((double)(int16_t)(buf_seg))) ? 0U : ((((double)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2df4)))) > ((double)(int16_t)(buf_seg))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_2375; }
    fp_acc = (double)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2df4)));
    goto L_237f;
L_2375:;
    fp_acc = (double)(int16_t)(buf_seg);
    fp_acc = ((double)(int16_t)(buf_seg) + mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2dc2))));
L_237f:;
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    status = (uint16_t)(acc);
    if ((buf_off) != (0x2U)) { goto L_239c; }
    slot_idx = (uint16_t)(0x1FFU);
    goto L_23cc;
L_239c:;
    acc = cursor_cfg_eval(wfm_id, frame_bp - 8, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x30)));
    if ((acc) != (0x1U)) { goto L_23bc; }
    src_reg = (uint16_t)(0x1U);
    goto L_23be;
L_23bc:;
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_23be:;
    src_reg = (uint16_t)(~(src_reg));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x28)));
    acc = (uint16_t)((acc) - 1U);
    acc = (uint16_t)((acc) & (src_reg));
    slot_idx = (uint16_t)(acc);
L_23cc:;
    acc = (uint16_t)(status);
    if ((int16_t)(acc) <= (int16_t)(slot_idx)) { goto L_23f1; }
    acc = rom_report_instrument_error(5U, 0x139AU, acc, 0U, acc, 0xFFFFU);
    acc = (uint16_t)(slot_idx);
    status = (uint16_t)(acc);
    goto L_2411;
L_23f1:;
    if ((int16_t)(status) >= (int16_t)(0x0U)) { goto L_2411; }
    acc = rom_report_instrument_error(5U, 0x139AU, acc, 0U, acc, 0xFFFFU);
    status = (uint16_t)(0x0U);
L_2411:;
    acc = (uint16_t)(status);
    return acc;
}

/* ============================================================================
 * 8B51:241A (phys 0x8D92A..0x8D9B8, size=143B)
 * 80287 FPU waveform math core: dispatch (jump-table dispatch)
 * ============================================================================ */
uint16_t wfm_fpu_dispatch_8(uint16_t wfm_id)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8B51U;
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    data_seg = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d42)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x30)));
    if ((uint16_t)(acc) > (uint16_t)(0x3U)) { goto L_2485; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_244d;
    case 1U: goto L_2485;
    case 2U: goto L_2485;
    case 3U: goto L_2463;
    default: break;
    }
L_244d:;
    acc = param_channel_cfg_get(wfm_id, 0x8U, frame_bp - 2, 0x1130U);
    goto L_248a;
L_2463:;
    acc = param_channel_cfg_get(wfm_id, 0x4U, frame_bp - 2, 0x1130U);
    acc = (uint16_t)(status);
    { int16_t divisor = (int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2dc0))); if (divisor != 0) { int32_t numer = ((int32_t)(int16_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    status = (uint16_t)(acc);
    goto L_248a;
L_2485:;
    status = (uint16_t)(0x1U);
L_248a:;
    if ((status) == (0x0U)) { goto L_249c; }
    acc = (uint16_t)(status);
    mem_wr16(0x1EDFU, 0x002EU, (uint16_t)(acc));
    goto L_24a3;
L_249c:;
    acc = (uint16_t)(mem_rd16(0x1EDFU, 0x002EU));
L_24a3:;
    return acc;
}

/* ============================================================================
 * 8B51:24A9 (phys 0x8D9B9..0x8DA2C, size=116B)
 * 80287 FPU waveform math core: fpu_compare (80287 FPU)
 * ============================================================================ */
uint16_t wfm_fpu_fpu_compare_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt)
{
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)slot_idx; (void)status; (void)fp_tmp;
    fp_acc = (double)(int16_t)(wfm_id);
    fp_acc = ((double)(int16_t)(wfm_id) + mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2dc2))));
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F8BB_0000(0U);
    fp_val = (fp_acc);
    fp_acc = fp_val;
    cmp_lhs = ((fp_val) < (mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2dfa))))) ? 0U : (((fp_val) > (mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2dfa))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_24e5; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2dfa)));
    goto L_24fc;
L_24e5:;
    fp_acc = fp_val;
    cmp_lhs = ((fp_val) < (mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2e02))))) ? 0U : (((fp_val) > (mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2e02))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_2500; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2e02)));
L_24fc:;
    fp_val = (fp_acc);
L_2500:;
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F9CA_00C9(0U);
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    return acc;
}

/* ============================================================================
 * 8B51:251D (phys 0x8DA2D..0x8DA6D, size=65B)
 * 80287 FPU waveform math core: eval
 * ============================================================================ */
uint16_t wfm_fpu_eval_3(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t status = 0U;
    uint16_t acc = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    if ((int16_t)(buf_off) < (int16_t)(0xFFFFU)) { goto L_2532; }
    if ((int16_t)(cmp_lhs) > (int16_t)(cmp_rhs)) { goto L_2539; }
    if ((uint16_t)(wfm_id) >= (uint16_t)(0x8001U)) { goto L_2539; }
L_2532:;
    status = (uint16_t)(0x8001U);
    goto L_2555;
L_2539:;
    if ((int16_t)(buf_off) > (int16_t)(0x0U)) { goto L_2548; }
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_254f; }
    if ((uint16_t)(wfm_id) <= (uint16_t)(0x7FFFU)) { goto L_254f; }
L_2548:;
    status = (uint16_t)(0x7FFFU);
    goto L_2555;
L_254f:;
    acc = (uint16_t)(wfm_id);
    status = (uint16_t)(acc);
L_2555:;
    acc = (uint16_t)(status);
    return acc;
}

/* ============================================================================
 * 8B51:255E (phys 0x8DA6E..0x8DAED, size=128B)
 * 80287 FPU waveform math core: process
 * ============================================================================ */
uint16_t wfm_fpu_process_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8B51U;
    (void)slot_idx; (void)status;
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    data_seg = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d42)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x30)));
    if ((acc) == (0x1U)) { goto L_25b1; }
    if ((buf_off) != (0x2U)) { goto L_25bf; }
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    data_reg = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d42)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x2a))) == (0x0U)) { goto L_25c5; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x2c)));
    buf_seg = (uint16_t)((buf_seg) - (acc));
    goto L_25c5;
L_25b1:;
    acc = (uint16_t)(buf_seg);
    { int16_t divisor = (int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2e0a))); if (divisor != 0) { int32_t numer = ((int32_t)(int16_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    acc = (uint16_t)((acc) + (0x100U));
    goto L_25d8;
L_25bf:;
    if ((buf_off) != (0x3U)) { goto L_25b1; }
L_25c5:;
    acc = wfm_fpu_dispatch_8(wfm_id);
    dst_reg = (uint16_t)(acc);
    acc = (uint16_t)(buf_seg);
    { int16_t divisor = (int16_t)(dst_reg); if (divisor != 0) { int32_t numer = ((int32_t)(int16_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
L_25d8:;
    return acc;
}

/* ============================================================================
 * 8B51:25DE (phys 0x8DAEE..0x8DB91, size=164B)
 * 80287 FPU waveform math core: process
 * ============================================================================ */
uint16_t wfm_fpu_process_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, cnt_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8B51U;
    (void)cur_val; (void)slot_idx; (void)status; (void)tmp_val;
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    data_seg = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d42)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x30)));
    if ((acc) == (0x1U)) { goto L_265d; }
    if ((buf_off) == (0x4U)) { goto L_260e; }
    if ((buf_off) != (0x5U)) { goto L_2657; }
L_260e:;
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    data_reg = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d42)));
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    acc = wfm_fpu_dispatch_8(wfm_id);
    dst_reg = (uint16_t)(acc);
    acc = (uint16_t)(buf_seg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(dst_reg); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    buf_seg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x2a))) == (0x0U)) { goto L_2652; }
    if ((buf_off) != (0x4U)) { goto L_2652; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x2c)));
    acc = (uint16_t)((acc) + (buf_seg));
    goto L_267c;
L_2652:;
    acc = (uint16_t)(buf_seg);
    goto L_267c;
L_2657:;
    if ((buf_off) != (0x8U)) { goto L_2662; }
L_265d:;
    buf_seg = (uint16_t)((buf_seg) - (0x100U));
L_2662:;
    dst_reg = (uint16_t)(buf_seg);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x7U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    acc = (uint16_t)(dst_reg);
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = wfm_fpu_eval_3(acc, data_reg);
L_267c:;
    return acc;
}

/* ============================================================================
 * 8B51:2682 (phys 0x8DB92..0x8DCF3, size=354B)
 * 80287 FPU waveform math core: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t wfm_fpu_dispatch_9(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8B51U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)sample_cnt; (void)scale_idx; (void)slot_idx; (void)status; (void)fp_tmp;
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    data_reg = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d42)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    acc = (uint16_t)(buf_off);
    if ((uint16_t)(acc) <= (uint16_t)(0x8U)) { goto L_26b4; }
    goto L_27d8;
L_26b4:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_27cc;
    case 1U: goto L_27cc;
    case 2U: goto L_2715;
    case 3U: goto L_279e;
    case 4U: goto L_26cf;
    case 5U: goto L_27d8;
    case 6U: goto L_27cc;
    case 7U: goto L_27cc;
    case 8U: goto L_27c6;
    default: break;
    }
L_26cf:;
    acc = wfm_fpu_process_3(wfm_id, buf_off, buf_seg);
    buf_seg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xc) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x30)));
    if ((acc) != (0x1U)) { goto L_2715; }
    acc = wfm_fpu_process_2(wfm_id, 0x2U, buf_seg);
L_2700:;
    acc = (uint16_t)((acc) - (0x100U));
    acc = rom_fpu_load_i16(1U, acc);
    fp_acc = (fp_acc / mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2d92))));
    goto L_27de;
L_2715:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xc) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x2a))) == (0x0U)) { goto L_2724; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x2c)));
    buf_seg = (uint16_t)((buf_seg) - (acc));
L_2724:;
    acc = wfm_fpu_dispatch_8(wfm_id);
    acc = rom_fpu_load_i16(1U, acc);
    fp_scale = (fp_acc);
    fp_acc = (double)(int16_t)(buf_seg);
    fp_acc = ((double)(int16_t)(buf_seg) / fp_scale);
    fp_val = (fp_acc);
    fp_acc = (double)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2e0c)));
    fp_acc = (fp_val - (double)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2e0c))));
    fp_val = (fp_acc);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2d92)));
    fp_acc = (fp_val / mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2d92))));
    fp_val = (fp_acc);
    fp_acc = fp_val;
    cmp_lhs = ((fp_val) < (mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2de2))))) ? 0U : (((fp_val) > (mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2de2))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_277d; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2de2)));
    goto L_2794;
L_277d:;
    fp_acc = fp_val;
    cmp_lhs = ((fp_val) < (mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2e0e))))) ? 0U : (((fp_val) > (mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2e0e))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_2798; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2e0e)));
L_2794:;
    fp_val = (fp_acc);
L_2798:;
    fp_acc = fp_val;
    goto L_27de;
L_279e:;
    acc = wfm_fpu_dispatch_8(wfm_id);
    acc = rom_fpu_load_i16(1U, acc);
    fp_acc = (fp_acc * mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2d92))));
    fp_scale = (fp_acc);
    fp_acc = (double)(int16_t)(buf_seg);
    fp_acc = ((double)(int16_t)(buf_seg) / fp_scale);
    goto L_27de;
L_27c6:;
    acc = (uint16_t)(buf_seg);
    goto L_2700;
L_27cc:;
    fp_acc = (double)(int16_t)(buf_seg);
    fp_acc = ((double)(int16_t)(buf_seg) / mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2e16))));
    goto L_27de;
L_27d8:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2db6)));
L_27de:;
    return acc;
}

/* ============================================================================
 * 8B51:27E4 (phys 0x8DCF4..0x8DE3D, size=330B)
 * 80287 FPU waveform math core: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t wfm_fpu_dispatch_10(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t cur_val = 0U;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8B51U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)limit_val; (void)status; (void)tmp_val; (void)fp_tmp;
    fp_acc = 0.0;
    status = (uint16_t)(int16_t)(0.0);
    acc = (uint16_t)(buf_off);
    if ((uint16_t)(acc) <= (uint16_t)(0x8U)) { goto L_27fe; }
    goto L_2925;
L_27fe:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_2903;
    case 1U: goto L_2903;
    case 2U: goto L_2855;
    case 3U: goto L_28d6;
    case 4U: goto L_2819;
    case 5U: goto L_2925;
    case 6U: goto L_2903;
    case 7U: goto L_2903;
    case 8U: goto L_2835;
    default: break;
    }
L_2819:;
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    data_seg = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d42)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x30)));
    if ((acc) != (0x1U)) { goto L_2855; }
L_2835:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2d92)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2d92))) * (double)(int16_t)(buf_seg));
    acc = rom_fpu_check_exception(0U);
    acc = wfm_fpu_fpu_compare_2(0U, 0U, 0U, 0U);
    acc = (uint16_t)((acc) + (0x100U));
    data_reg = (uint16_t)((data_reg) + (0x0U));
    goto L_2922;
L_2855:;
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    data_reg = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d42)));
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x2a))) == (0x0U)) { goto L_287b; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x2c)));
    goto L_287d;
L_287b:;
    acc = (uint16_t)((acc) - (acc));
L_287d:;
    cur_val = (uint16_t)(acc);
    acc = wfm_fpu_dispatch_8(wfm_id);
    acc = rom_fpu_load_i16(1U, acc);
    fp_val = (fp_acc);
    fp_acc = (double)(int16_t)(buf_seg);
    fp_acc = ((double)(int16_t)(buf_seg) - mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2e0e))));
    fp_acc = (fp_acc * mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2d92))));
    fp_acc = (fp_acc * fp_val);
    acc = rom_fpu_check_exception(0U);
    acc = wfm_fpu_fpu_compare_2(0U, 0U, 0U, 0U);
    cur_val = (uint16_t)((cur_val) + (acc));
    if ((buf_off) != (0x4U)) { goto L_2925; }
    acc = wfm_fpu_process_2(wfm_id, 0x2U, cur_val);
    goto L_2922;
L_28d6:;
    acc = wfm_fpu_dispatch_8(wfm_id);
    acc = rom_fpu_load_i16(1U, acc);
    fp_acc = (fp_acc * (double)(int16_t)(buf_seg));
    fp_acc = (fp_acc * mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2d92))));
    acc = rom_fpu_check_exception(0U);
    acc = wfm_fpu_fpu_compare_2(0U, 0U, 0U, 0U);
    goto L_2922;
L_2903:;
    fp_acc = (double)(int16_t)(slot_idx);
    fp_acc = ((double)(int16_t)(slot_idx) * (double)(int16_t)(buf_seg));
    acc = rom_fpu_check_exception(0U);
    acc = wfm_fpu_fpu_compare_2(0U, 0U, 0U, 0U);
    acc = wfm_fpu_eval_3(acc, data_reg);
L_2922:;
    cur_val = (uint16_t)(acc);
L_2925:;
    acc = (uint16_t)(cur_val);
    return acc;
}

/* ============================================================================
 * 8B51:292E (phys 0x8DE3E..0x8DFC4, size=391B)
 * 80287 FPU waveform math core: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t wfm_fpu_dispatch_11(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8B51U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)limit_val; (void)slot_idx; (void)status; (void)tmp_val; (void)fp_acc; (void)fp_tmp;
    fp_acc = 0.0;
    slot_idx = (uint16_t)(int16_t)(0.0);
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    data_reg = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d42)));
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(data_reg);
    acc = (uint16_t)(buf_off);
    if ((uint16_t)(acc) <= (uint16_t)(0x9U)) { goto L_2960; }
    goto L_2a9a;
L_2960:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_29f4;
    case 1U: goto L_2a9a;
    case 2U: goto L_2a63;
    case 3U: goto L_2a63;
    case 4U: goto L_2a44;
    case 5U: goto L_2a44;
    case 6U: goto L_297d;
    case 7U: goto L_2991;
    case 8U: goto L_297d;
    case 9U: goto L_2991;
    default: break;
    }
L_297d:;
    acc = param_trace_desc_get(wfm_id, 0x6U, frame_bp - 8, 0x1130U);
L_2991:;
    acc = param_trace_desc_get(wfm_id, 0x8U, frame_bp - 4, 0x1130U);
    acc = param_trace_desc_get(wfm_id, 0x1CU, frame_bp - 0xa, 0x1130U);
    acc = param_acq_ctrl_get(cur_val, 0x2U, sample_cnt, scale_idx);
    if ((buf_off) == (0x9U)) { goto L_29dd; }
    if ((buf_off) == (0x8U)) { goto L_29dd; }
    goto L_2a9a;
L_29dd:;
    acc = wfm_fpu_process_3(wfm_id, buf_off, buf_seg);
    buf_seg = (uint16_t)(acc);
    goto L_2a9a;
L_29f4:;
    acc = param_trace_desc_get(wfm_id, 0x17U, frame_bp - 8, 0x1130U);
    acc = param_trace_desc_get(wfm_id, 0x18U, frame_bp - 4, 0x1130U);
    acc = param_trace_desc_get(wfm_id, 0x1DU, frame_bp - 0xa, 0x1130U);
    acc = param_acq_ctrl_get(cur_val, 0x2U, sample_cnt, scale_idx);
    goto L_2a97;
L_2a44:;
    acc = wfm_fpu_process_3(wfm_id, buf_off, buf_seg);
    buf_seg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x30)));
    if ((acc) == (0x1U)) { goto L_29f4; }
L_2a63:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x3a)));
    status = (uint16_t)(int16_t)(mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x3a))));
    if ((buf_off) == (0x2U)) { goto L_2a7a; }
    if ((buf_off) != (0x4U)) { goto L_2a85; }
L_2a7a:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x42)));
    slot_idx = (uint16_t)(int16_t)(mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x42))));
L_2a85:;
    acc = param_cursor_cfg_get(wfm_id, 0x2EU, sample_cnt, scale_idx);
L_2a97:;
L_2a9a:;
    acc = boxcar_fpu_scale_3(buf_seg, frame_bp - 8, 0x1130U, frame_bp - 4, 0x1130U);
    return acc;
}

/* ============================================================================
 * 8B51:2AB5 (phys 0x8DFC5..0x8E00A, size=70B)
 * 80287 FPU waveform math core: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t wfm_fpu_dispatch_12(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_seg; (void)sample_cnt; (void)scale_idx; (void)mode; (void)status; (void)fp_acc; (void)fp_tmp;
    fp_acc = 0.0;
    status = (uint16_t)(int16_t)(0.0);
    acc = (uint16_t)(buf_off);
    if ((uint16_t)(acc) <= (uint16_t)(0x9U)) { goto L_2acf; }
L_2acf:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 6U: goto L_2aec;
    case 8U: goto L_2aec;
    default: break;
    }
L_2aec:;
    acc = param_trace_desc_get(wfm_id, 0x6U, frame_bp - 8, 0x1130U);
    return acc;
}

/* ============================================================================
 * 8998:468B (phys 0x8E00B..0x8E150, size=326B)
 * Engineering-notation %6E unit formatter: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t unit_fmt_dispatch(uint16_t win_id, uint16_t elem_id, uint16_t pos_x)
{
    uint16_t cur_val = 0U;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8998U, ext_seg = 0x8998U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)limit_val; (void)tmp_val; (void)fp_tmp; (void)cnt_reg; (void)ext_seg;
    data_reg = (uint16_t)(0x839CU);
    cnt_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + src_reg)));
    ext_seg = mem_rd16(data_seg, (uint16_t)((base_reg + src_reg) + 2U));
    acc = (uint16_t)(0x8U);
L_4698:;
    acc = param_trace_desc_get(win_id, acc, 0U, 0U);
    goto L_46fe;
    acc = param_trace_desc_get(win_id, 0x17U, frame_bp - 8, 0x1130U);
    acc = (uint16_t)(0x18U);
    goto L_4698;
    acc = (uint16_t)(win_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8998U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0x8998U, (uint16_t)(0x2d40))));
    data_reg = (uint16_t)(mem_rd16(0x8998U, (uint16_t)(0x2d42)));
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x3a)));
    status = (uint16_t)(int16_t)(mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x3a))));
    if ((elem_id) == (0x2U)) { goto L_46f3; }
    if ((elem_id) != (0x4U)) { goto L_46fe; }
L_46f3:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x42)));
    slot_idx = (uint16_t)(int16_t)(mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x42))));
L_46fe:;
    if ((elem_id) != (0x8U)) { goto L_4720; }
    fp_acc = (double)(int16_t)(mem_rd16(0x8998U, (uint16_t)(0x2e1e)));
    fp_val = ((double)(int16_t)(mem_rd16(0x8998U, (uint16_t)(0x2e1e))));
    fp_acc = (double)(int16_t)(pos_x);
    fp_acc = ((double)(int16_t)(pos_x) - (double)(int16_t)(slot_idx));
    fp_acc = (fp_acc / (double)(int16_t)(status));
    fp_acc = (fp_acc + fp_val);
    goto L_472c;
L_4720:;
    fp_acc = (double)(int16_t)(pos_x);
    fp_acc = ((double)(int16_t)(pos_x) - (double)(int16_t)(slot_idx));
    fp_acc = (fp_acc / (double)(int16_t)(status));
L_472c:;
    acc = rom_fpu_check_exception(0U);
    acc = wfm_fpu_fpu_compare_2(0U, 0U, 0U, 0U);
    acc = wfm_fpu_eval_3(acc, data_reg);
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(elem_id);
    acc = (uint16_t)((acc) - (0x4U));
    if ((uint16_t)(acc) > (uint16_t)(0x5U)) { goto L_47c8; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    default: break;
    }
    acc = (uint16_t)(cur_val);
    { int16_t divisor = (int16_t)(mem_rd16(0x8998U, (uint16_t)(0x2e0a))); if (divisor != 0) { int32_t numer = ((int32_t)(int16_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    goto L_47c5;
    if ((cur_val) != (0x8001U)) { goto L_477f; }
    cur_val = (uint16_t)(0xFFFFU);
    goto L_47c8;
L_477f:;
    if ((cur_val) != (0x7FFFU)) { goto L_478d; }
    cur_val = (uint16_t)(0x200U);
    goto L_47c8;
L_478d:;
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((acc) - (0x8001U));
    data_reg = (uint16_t)((data_reg) - (0xFFFFU));
    acc = rom_sub_F9A4_0030(4U, acc, data_reg, 0x80U, 0x0U);
    goto L_47c5;
    acc = (uint16_t)(0x3U);
    goto L_47b9;
    acc = (uint16_t)(0x2U);
L_47b9:;
    acc = wfm_fpu_process_2(win_id, acc, 0U);
L_47c5:;
    cur_val = (uint16_t)(acc);
L_47c8:;
    acc = (uint16_t)(cur_val);
    return acc;
}

/* ============================================================================
 * 8B51:2C41 (phys 0x8E151..0x8E1FD, size=173B)
 * 80287 FPU waveform math core: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t wfm_fpu_fpu_scale(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8B51U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)cur_val; (void)slot_idx; (void)fp_tmp;
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0x8B51U, (uint16_t)(0x2d40))));
    data_reg = (uint16_t)(mem_rd16(0x8B51U, (uint16_t)(0x2d42)));
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(data_reg);
    if ((mem_rd16(0x3C00U, 0x015CU)) == (0x0U)) { goto L_2c7c; }
    dst_reg = (uint16_t)(0x0158U);
    data_seg = 0x3C00U;
    acc = (uint16_t)(wfm_id);
    if ((acc) != (mem_rd16(0x3C00U, 0x0158U))) { goto L_2c7c; }
    acc = (uint16_t)(0x1U);
    goto L_2c7e;
L_2c7c:;
    acc = (uint16_t)((acc) - (acc));
L_2c7e:;
    status = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_2c8a; }
    acc = wfm_fpu_ipc_send();
L_2c8a:;
    buf_off = (uint16_t)((buf_off) - 1U);
    buf_seg = (uint16_t)((buf_seg) - 1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    fp_acc = (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    fp_acc = ((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6))) / (double)(int16_t)(buf_off));
    fp_acc = (fp_acc * (double)(int16_t)(buf_seg));
    fp_acc = (fp_acc + mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2dc2))));
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(acc));
    fp_acc = (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    fp_acc = ((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8))) / (double)(int16_t)(buf_off));
    fp_acc = (fp_acc * (double)(int16_t)(buf_seg));
    fp_acc = (fp_acc + mem_fpu_rd64_bits(mem_rd64(0x8B51U, (uint16_t)(0x2dc2))));
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(acc));
    if ((status) == (0x0U)) { goto L_2ce8; }
    acc = wfm_fpu_dispatch();
L_2ce8:;
    return acc;
}

/* ============================================================================
 * 8B51:2CEE (phys 0x8E1FE..0x8E217, size=26B)
 * Executive command opcode 344 handler: 80287 FPU waveform math core (get_state)
 * ============================================================================ */
uint16_t exec_cmd_344_wfm_fpu_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8B51U;
    (void)msg_off; (void)msg_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = rom_sub_EEB5_01B1(2U, mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1c)), mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1e)));
    return acc;
}

/* ============================================================================
 * 8E3A:0000 (phys 0x8E3A0..0x8E3CC, size=45B)
 * Executive command opcode 126 handler: Waveform FPU interpolation helper (apply_param)
 * ============================================================================ */
uint16_t exec_cmd_126_wfm_interp_a_apply_param(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8E3AU;
    (void)msg_off; (void)msg_seg; (void)status;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    status = (uint16_t)(acc);
    acc = call_bank1_api(0xAAE8U, 0x0040U, 0x9U, 0x2U, 0U, frame_bp - 2); /* param_db_set */
    return acc;
}

/* ============================================================================
 * 8E3D:0000 (phys 0x8E3D0..0x8E4C8, size=249B)
 * Executive command opcode 102 handler: Waveform interpolation & resampling (update_param)
 * ============================================================================ */
uint16_t exec_cmd_102_wfm_interp_update_param(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8E3DU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)msg_off; (void)msg_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = (uint16_t)((acc) + (0xFFFFU));
    src_reg = (uint16_t)(acc);
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_001c; }
    if ((int16_t)(src_reg) < (int16_t)(0x8U)) { goto L_0031; }
L_001c:;
    acc = (uint16_t)(0xFBU);
L_0028:;
    acc = rom_report_instrument_error(1U, acc);
    goto L_00f0;
L_0031:;
    slot_idx = (uint16_t)(0x1U);
    acc = call_bank1_api(0xAAE8U, 0x0009U, acc, 0x1U, src_reg, frame_bp - 4); /* param_db_get */
    if ((slot_idx) != (0x1U)) { goto L_005d; }
    acc = (uint16_t)(0x10DU);
    goto L_0028;
L_005d:;
    tmp_val = (uint16_t)(0x0U);
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x1U, 0x8U, src_reg, frame_bp - 0xa); /* param_db_get */
    if ((tmp_val) == (0x1U)) { goto L_0092; }
    if ((tmp_val) == (0x3U)) { goto L_0092; }
    acc = (uint16_t)(0x11BU);
    goto L_0028;
L_0092:;
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x16U, 0xDU, 0U, frame_bp - 6); /* param_db_get */
    acc = call_bank1_api(0xD035U, 0x0000U, 0U, 0U, 0U, 0U); /* tbc_stop_and_sync */
    acc = call_bank1_api(0xAAE8U, 0x0040U, 0x2U, 0x28U, src_reg, frame_bp - 2); /* param_db_set */
    acc = call_bank1_api(0xAAE8U, 0x0040U, 0x5U, 0x2CU, src_reg, frame_bp - 2); /* param_db_set */
    acc = call_bank1_api(0xAAE8U, 0x0040U, 0x16U, 0xDU, 0U, frame_bp - 6); /* param_db_set */
L_00f0:;
    return acc;
}

/* ============================================================================
 * 8E3D:00F9 (phys 0x8E4C9..0x8E586, size=190B)
 * Executive command opcode 103 handler: Waveform interpolation & resampling (update_param)
 * ============================================================================ */
uint16_t exec_cmd_103_wfm_interp_update_param(void)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t acc = 0U, src_reg = 0U, frame_bp = 0U;
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x16U, 0xDU, 0U, frame_bp - 8); /* param_db_get */
    acc = call_bank1_api(0xD035U, 0x0000U, 0U, 0U, 0U, 0U); /* tbc_stop_and_sync */
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_0120:;
    if ((int16_t)(src_reg) >= (int16_t)(0x8U)) { goto L_0199; }
    slot_idx = (uint16_t)(0x1U);
    acc = call_bank1_api(0xAAE8U, 0x0009U, acc, 0x1U, src_reg, frame_bp - 4); /* param_db_get */
    cur_val = (uint16_t)(0x0U);
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x1U, 0x8U, src_reg, frame_bp - 6); /* param_db_get */
    if ((slot_idx) != (0x0U)) { goto L_0196; }
    if ((cur_val) == (0x1U)) { goto L_016a; }
    if ((cur_val) != (0x3U)) { goto L_0196; }
L_016a:;
    acc = call_bank1_api(0xAAE8U, 0x0040U, 0x2U, 0x28U, src_reg, frame_bp - 2); /* param_db_set */
    acc = call_bank1_api(0xAAE8U, 0x0040U, 0x5U, 0x2CU, src_reg, frame_bp - 2); /* param_db_set */
L_0196:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0120;
L_0199:;
    acc = call_bank1_api(0xAAE8U, 0x0040U, 0x16U, 0xDU, 0U, frame_bp - 8); /* param_db_set */
    return acc;
}

/* ============================================================================
 * 8E3D:01B7 (phys 0x8E587..0x8E60D, size=135B)
 * Executive command opcode 96 handler: Waveform interpolation & resampling (query_param)
 * ============================================================================ */
uint16_t exec_cmd_096_wfm_interp_query_param(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8E3DU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)msg_off; (void)msg_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = (uint16_t)((acc) + (0xFFFFU));
    src_reg = (uint16_t)(acc);
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_01d3; }
    if ((int16_t)(src_reg) < (int16_t)(0x8U)) { goto L_01e1; }
L_01d3:;
    acc = (uint16_t)(0xFBU);
    goto L_022f;
L_01e1:;
    slot_idx = (uint16_t)(0x1U);
    acc = call_bank1_api(0xAAE8U, 0x0009U, acc, 0x1U, src_reg, frame_bp - 4); /* param_db_get */
    if ((slot_idx) != (0x1U)) { goto L_020d; }
    acc = (uint16_t)(0x10DU);
    goto L_022f;
L_020d:;
    acc = wfm_sched_ctl_copy_buf(src_reg, 0xFFFFU);
    status = (uint16_t)(acc);
    if ((status) != (0xFFFFU)) { goto L_0238; }
    acc = (uint16_t)(0xFFU);
L_022f:;
    acc = rom_report_instrument_error(1U, acc);
L_0238:;
    return acc;
}

/* ============================================================================
 * 8E3D:023E (phys 0x8E60E..0x8E68C, size=127B)
 * Executive command opcode 97 handler: Waveform interpolation & resampling (query_param)
 * ============================================================================ */
uint16_t exec_cmd_097_wfm_interp_query_param(void)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, frame_bp = 0U;
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_0248:;
    if ((int16_t)(src_reg) >= (int16_t)(0x8U)) { goto L_02b7; }
    slot_idx = (uint16_t)(0x1U);
    acc = call_bank1_api(0xAAE8U, 0x0009U, acc, 0x1U, src_reg, frame_bp - 4); /* param_db_get */
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x5U, 0x1U, src_reg, frame_bp - 6); /* param_db_get */
    if ((slot_idx) != (0x0U)) { goto L_02b4; }
    if ((cur_val) == (0x1U)) { goto L_02b4; }
    acc = wfm_sched_ctl_copy_buf(src_reg, 0xFFFFU);
    status = (uint16_t)(acc);
    if ((status) != (0xFFFFU)) { goto L_02b4; }
    acc = rom_report_instrument_error(5U, 0xFFU, acc, 0U, acc, 0xFFFFU);
    goto L_02b7;
L_02b4:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0248;
L_02b7:;
    return acc;
}

/* ============================================================================
 * 8E3D:02BD (phys 0x8E68D..0x8E764, size=216B)
 * Executive command opcode 98 handler: Waveform interpolation & resampling (query_param)
 * ============================================================================ */
uint16_t exec_cmd_098_wfm_interp_query_param(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8E3DU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)msg_off; (void)msg_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = (uint16_t)((acc) + (0xFFFFU));
    src_reg = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)));
    slot_idx = (uint16_t)(acc);
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_02df; }
    if ((int16_t)(src_reg) < (int16_t)(0x8U)) { goto L_02ee; }
L_02df:;
    acc = (uint16_t)(0xFBU);
    goto L_0386;
L_02ee:;
    if ((int16_t)(slot_idx) < (int16_t)(0x1U)) { goto L_02fb; }
    if ((int16_t)(slot_idx) <= (int16_t)(0x100U)) { goto L_0309; }
L_02fb:;
    acc = (uint16_t)(0x101U);
    goto L_0386;
L_0309:;
    cur_val = (uint16_t)(0x1U);
    acc = call_bank1_api(0xAAE8U, 0x0009U, acc, 0x1U, src_reg, frame_bp - 6); /* param_db_get */
    if ((cur_val) != (0x1U)) { goto L_0335; }
    acc = (uint16_t)(0x10DU);
    goto L_0386;
L_0335:;
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x5U, 0x1U, src_reg, frame_bp - 8); /* param_db_get */
    if ((tmp_val) == (0x1U)) { goto L_037a; }
    acc = wfm_sched_ctl_copy_buf(src_reg, slot_idx);
    status = (uint16_t)(acc);
    if ((status) != (0xFFFFU)) { goto L_0374; }
    acc = (uint16_t)(0xFFU);
    goto L_0386;
L_0374:;
    if ((status) != (0xFFFEU)) { goto L_038f; }
L_037a:;
    acc = (uint16_t)(0x11AU);
L_0386:;
    acc = rom_report_instrument_error(1U, acc);
L_038f:;
    return acc;
}

/* ============================================================================
 * 8E3D:0395 (phys 0x8E765..0x8E7E6, size=130B)
 * Executive command opcode 105 handler: Waveform interpolation & resampling (query_param)
 * ============================================================================ */
uint16_t exec_cmd_105_wfm_interp_query_param(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8E3DU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)msg_off; (void)msg_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    src_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    if ((int16_t)(src_reg) < (int16_t)(0x1U)) { goto L_03ac; }
    if ((int16_t)(src_reg) <= (int16_t)(0x100U)) { goto L_03c3; }
L_03ac:;
    acc = (uint16_t)(0x101U);
L_03b8:;
    acc = rom_report_instrument_error(1U, acc);
    goto L_0411;
L_03c3:;
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x4U, 0xDU, src_reg, frame_bp - 2); /* param_db_get */
    if ((status) != (0x0U)) { goto L_03ed; }
    acc = (uint16_t)(0x10EU);
    goto L_03b8;
L_03ed:;
    acc = wfm_interp_query_param_2(src_reg);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0408; }
    acc = (uint16_t)(0x119U);
    goto L_03b8;
L_0408:;
    acc = wfm_interp_query_param(src_reg);
L_0411:;
    return acc;
}

/* ============================================================================
 * 8E3D:0417 (phys 0x8E7E7..0x8E89D, size=183B)
 * Waveform interpolation & resampling: query_param
 * ============================================================================ */
uint16_t wfm_interp_query_param(uint16_t wfm_id)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, src_reg = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)attr_val; (void)cur_val; (void)limit_val; (void)step_cnt;
    cur_val = (uint16_t)(0x0U);
    limit_val = (uint16_t)(0x1U);
    step_cnt = (uint16_t)(0x1U);
L_042e:;
    acc = param_db_dispatch(0x8U, 0x1U, frame_bp - 0xc, 0x1130U, frame_bp - 6, 0x1130U);
    src_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_04b9; }
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x8U, 0x2U, src_reg, frame_bp - 2); /* param_db_get */
    acc = (uint16_t)(status);
    if ((acc) != (wfm_id)) { goto L_042e; }
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x8U, 0x7U, src_reg, frame_bp - 4); /* param_db_get */
    tmp_val = (uint16_t)(0x1U);
    acc = call_bank1_api(0xAAE8U, 0x0009U, acc, 0x1U, slot_idx, frame_bp - 8); /* param_db_get */
    if ((tmp_val) != (0x0U)) { goto L_042e; }
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)((acc) + 1U);
    attr_val = (uint16_t)(acc);
    acc = exec_cmd_066_ui_status_update_param(frame_bp - 0x2e, 0x1130U);
    goto L_042e;
L_04b9:;
    acc = param_db_dispatch_2(0x4U, wfm_id);
    return acc;
}

/* ============================================================================
 * 8E3D:04CE (phys 0x8E89E..0x8E95F, size=194B)
 * Executive command opcode 106 handler: Waveform interpolation & resampling (query_param)
 * ============================================================================ */
uint16_t exec_cmd_106_wfm_interp_query_param(void)
{
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, src_reg = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)flags; (void)limit_val; (void)slot_idx; (void)step_cnt; (void)tmp_val;
    tmp_val = (uint16_t)(0x1U);
    limit_val = (uint16_t)(0x1U);
    flags = (uint16_t)(0x1U);
    slot_idx = (uint16_t)(0x0U);
L_04ea:;
    acc = param_db_dispatch(0x8U, 0x1U, frame_bp - 0x30, 0x1130U, frame_bp - 6, 0x1130U);
    src_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_0556; }
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x8U, 0x7U, src_reg, frame_bp - 4); /* param_db_get */
    cur_val = (uint16_t)(0x1U);
    acc = call_bank1_api(0xAAE8U, 0x0009U, acc, 0x1U, status, frame_bp - 8); /* param_db_get */
    if ((cur_val) != (0x0U)) { goto L_04ea; }
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) + 1U);
    step_cnt = (uint16_t)(acc);
    acc = exec_cmd_066_ui_status_update_param(frame_bp - 0x2e, 0x1130U);
    goto L_04ea;
L_0556:;
    slot_idx = (uint16_t)(0x0U);
L_055b:;
    acc = param_db_dispatch(0x4U, 0xDU, frame_bp - 0xc, 0x1130U, frame_bp - 6, 0x1130U);
    src_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_058a; }
    acc = param_db_dispatch_2(0x4U, src_reg);
    goto L_055b;
L_058a:;
    return acc;
}

/* ============================================================================
 * 8E3D:0590 (phys 0x8E960..0x8E9A8, size=73B)
 * Executive command opcode 109 handler: Waveform interpolation & resampling (process)
 * ============================================================================ */
uint16_t exec_cmd_109_wfm_interp_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8E3DU;
    (void)msg_off; (void)msg_seg; (void)tmp_val;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x20)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1c)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1e)));
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(data_reg);
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_05af:;
    if ((int16_t)(src_reg) >= (int16_t)(status)) { goto L_05d3; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (cur_val));
    data_seg = (uint16_t)(slot_idx);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    tmp_val = (uint16_t)(acc);
    acc = exec_cmd_066_ui_status_update_param(frame_bp - 0x2a, 0x1130U);
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_05af;
L_05d3:;
    return acc;
}

/* ============================================================================
 * 8E3D:05D9 (phys 0x8E9A9..0x8E9E9, size=65B)
 * Executive command opcode 110 handler: Waveform interpolation & resampling (process)
 * ============================================================================ */
uint16_t exec_cmd_110_wfm_interp_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8E3DU;
    (void)msg_off; (void)msg_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x20)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1c)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1e)));
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(data_reg);
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_05f8:;
    if ((int16_t)(src_reg) >= (int16_t)(status)) { goto L_0614; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (cur_val));
    data_seg = (uint16_t)(slot_idx);
    acc = wfm_interp_query_param(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_05f8;
L_0614:;
    return acc;
}

/* ============================================================================
 * 8E3D:061A (phys 0x8E9EA..0x8EA87, size=158B)
 * Waveform interpolation & resampling: query_param
 * ============================================================================ */
uint16_t wfm_interp_query_param_2(uint16_t wfm_id)
{
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, src_reg = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)limit_val; (void)step_cnt; (void)tmp_val;
    limit_val = (uint16_t)(0x0U);
    step_cnt = (uint16_t)(0x1U);
L_062c:;
    acc = param_db_dispatch(0x8U, 0x1U, frame_bp - 0xc, 0x1130U, frame_bp - 0xa, 0x1130U);
    src_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_06af; }
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x8U, 0x2U, src_reg, frame_bp - 2); /* param_db_get */
    acc = (uint16_t)(status);
    if ((acc) != (wfm_id)) { goto L_062c; }
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x8U, 0x7U, src_reg, frame_bp - 6); /* param_db_get */
    tmp_val = (uint16_t)(0x0U);
L_0685:;
    acc = param_db_dispatch(0x8U, 0x7U, frame_bp - 6, 0x1130U, frame_bp - 8, 0x1130U);
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_062c; }
    if ((src_reg) == (slot_idx)) { goto L_0685; }
    acc = (uint16_t)((acc) - (acc));
    goto L_06b2;
L_06af:;
    acc = (uint16_t)(0x1U);
L_06b2:;
    return acc;
}

/* ============================================================================
 * 8EA9:0000 (phys 0x8EA90..0x8EBE0, size=337B)
 * Executive command opcode 160 handler: 80287 FPU cursor math core (dispatch)
 * ============================================================================ */
uint16_t exec_cmd_160_wfm_cursor_fpu_dispatch(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8EA9U;
    (void)msg_off; (void)msg_seg; (void)cur_val; (void)status;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    tmp_val = (uint16_t)(acc);
    status = (uint16_t)(0x1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    if ((uint16_t)(acc) <= (uint16_t)(0x4U)) { goto L_0025; }
    goto L_014b;
L_0025:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0038;
    case 1U: goto L_0079;
    case 2U: goto L_00a5;
    case 3U: goto L_00ee;
    case 4U: goto L_012e;
    default: break;
    }
L_0038:;
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x16U, 0x14U, 0U, frame_bp - 4); /* param_db_get */
    if ((slot_idx) != (0x1U)) { goto L_0064; }
    acc = (uint16_t)(0x3U);
    goto L_013e;
L_0064:;
    acc = (uint16_t)(0x12BU);
L_0070:;
    acc = rom_report_instrument_error(1U, acc);
    goto L_0148;
L_0079:;
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x16U, 0x15U, 0U, frame_bp - 4); /* param_db_get */
    if ((slot_idx) != (0x1U)) { goto L_0064; }
    acc = (uint16_t)(0x9U);
    goto L_013e;
L_00a5:;
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x16U, 0x14U, 0U, frame_bp - 4); /* param_db_get */
    if ((slot_idx) != (0x1U)) { goto L_0064; }
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x16U, 0x15U, 0U, frame_bp - 4); /* param_db_get */
    if ((slot_idx) != (0x1U)) { goto L_0064; }
    acc = (uint16_t)(0x17U);
    goto L_013e;
L_00ee:;
    if ((tmp_val) != (0xFFFFU)) { goto L_0103; }
    acc = (uint16_t)(0xFAU);
    goto L_0070;
L_0103:;
    acc = call_bank1_api(0xAAE8U, 0x0009U, acc, 0x16U, 0U, frame_bp - 4); /* param_db_get */
    if ((slot_idx) == (0x1U)) { goto L_0121; }
    goto L_0064;
L_0121:;
    acc = (uint16_t)(0xEU);
    goto L_013e;
L_012e:;
    cur_val = (uint16_t)(0x2U);
    acc = (uint16_t)(0xDU);
L_013e:;
    acc = call_bank1_api(0xAAE8U, 0x0040U, 0x16U, acc, 0U, 0U); /* param_db_set */
L_0148:;
L_014b:;
    return acc;
}

/* ============================================================================
 * 8EA9:0151 (phys 0x8EBE1..0x8EC47, size=103B)
 * 80287 FPU cursor math core: eval
 * ============================================================================ */
uint16_t wfm_cursor_fpu_eval(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, cnt_reg = 0U;
    slot_idx = (uint16_t)(0x0U);
    status = (uint16_t)(0x0U);
L_0163:;
    if ((uint16_t)(meas_id) <= (uint16_t)(0x1U)) { goto L_017a; }
    status = (uint16_t)((status) + 1U);
    acc = (uint16_t)(meas_id);
    acc = (uint16_t)((acc) & (0x1U));
    slot_idx = (uint16_t)((slot_idx) | (acc));
    meas_id = (uint16_t)(((uint16_t)(meas_id) >> ((0x1U) & 15U)));
    goto L_0163;
L_017a:;
    if ((int16_t)(chan_id) >= (int16_t)(0x0U)) { goto L_018c; }
    if ((slot_idx) == (0x0U)) { goto L_018c; }
    acc = (uint16_t)(chan_id);
    acc = (uint16_t)((acc) + 1U);
    goto L_018f;
L_018c:;
    acc = (uint16_t)(chan_id);
L_018f:;
    status = (uint16_t)((status) + (acc));
    acc = (uint16_t)(status);
    if ((int16_t)(acc) < (int16_t)(0xEU)) { goto L_019f; }
    status = (uint16_t)(0xEU);
L_019f:;
    if ((int16_t)(status) > (int16_t)(0x0U)) { goto L_01aa; }
    acc = (uint16_t)(0x1U);
    goto L_01b2;
L_01aa:;
    acc = (uint16_t)(0x1U);
    cnt_reg = (uint16_t)(status);
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
L_01b2:;
    return acc;
}

/* ============================================================================
 * 8EA9:01B8 (phys 0x8EC48..0x8ECEB, size=164B)
 * Executive command opcode 176 handler: 80287 FPU cursor math core (process)
 * ============================================================================ */
uint16_t exec_cmd_176_wfm_cursor_fpu_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8EA9U;
    (void)msg_off; (void)msg_seg;
    acc = param_math_expr_get(0U, 0x10U, frame_bp - 6, 0x1130U);
    acc = param_math_expr_get(0U, 0xFU, frame_bp - 4, 0x1130U);
    acc = param_math_expr_get(0U, 0xBU, frame_bp - 2, 0x1130U);
    if ((mem_rd16(0x265EU, 0x013EU)) != (0x0U)) { goto L_021e; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = wfm_cursor_fpu_eval(status, mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    status = (uint16_t)(acc);
    goto L_0227;
L_021e:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    status = (uint16_t)((status) + (acc));
L_0227:;
    acc = (uint16_t)(status);
    if ((int16_t)(acc) >= (int16_t)(slot_idx)) { goto L_0234; }
    acc = (uint16_t)(slot_idx);
    goto L_023f;
L_0234:;
    acc = (uint16_t)(status);
    if ((int16_t)(acc) <= (int16_t)(cur_val)) { goto L_0242; }
    acc = (uint16_t)(cur_val);
L_023f:;
    status = (uint16_t)(acc);
L_0242:;
    acc = param_math_expr_set(0U, 0xBU, frame_bp - 2, 0x1130U);
    return acc;
}

/* ============================================================================
 * 8EA9:025C (phys 0x8ECEC..0x8ED90, size=165B)
 * Executive command opcode 177 handler: 80287 FPU cursor math core (fpu_compare)
 * ============================================================================ */
uint16_t exec_cmd_177_wfm_cursor_fpu_fpu_compare(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8EA9U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)status; (void)fp_acc; (void)fp_tmp;
    acc = param_math_expr_get(0U, 0x10U, frame_bp - 6, 0x1130U);
    acc = param_math_expr_get(0U, 0xFU, frame_bp - 4, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    status = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = (double)(int16_t)(slot_idx);
    cmp_lhs = (((double)(int16_t)(slot_idx)) < (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))))) ? 0U : ((((double)(int16_t)(slot_idx)) > (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_02ba; }
    acc = (uint16_t)(slot_idx);
    goto L_02cf;
L_02ba:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = (double)(int16_t)(cur_val);
    cmp_lhs = (((double)(int16_t)(cur_val)) < (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))))) ? 0U : ((((double)(int16_t)(cur_val)) > (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_02e7; }
    acc = (uint16_t)(cur_val);
L_02cf:;
    status = (uint16_t)(acc);
    acc = rom_report_instrument_error(5U, 0x13AAU, acc, 0U, acc, 0xFFFFU);
L_02e7:;
    acc = param_math_expr_set(0U, 0xBU, frame_bp - 2, 0x1130U);
    return acc;
}

/* ============================================================================
 * 8EA9:0301 (phys 0x8ED91..0x8EE34, size=164B)
 * Executive command opcode 178 handler: 80287 FPU cursor math core (process)
 * ============================================================================ */
uint16_t exec_cmd_178_wfm_cursor_fpu_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8EA9U;
    (void)msg_off; (void)msg_seg;
    acc = param_math_expr_get(0U, 0x12U, frame_bp - 6, 0x1130U);
    acc = param_math_expr_get(0U, 0x11U, frame_bp - 4, 0x1130U);
    acc = param_math_expr_get(0U, 0xCU, frame_bp - 2, 0x1130U);
    if ((mem_rd16(0x265EU, 0x0142U)) != (0x0U)) { goto L_0367; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = wfm_cursor_fpu_eval(status, mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    status = (uint16_t)(acc);
    goto L_0370;
L_0367:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    status = (uint16_t)((status) + (acc));
L_0370:;
    acc = (uint16_t)(status);
    if ((int16_t)(acc) >= (int16_t)(slot_idx)) { goto L_037d; }
    acc = (uint16_t)(slot_idx);
    goto L_0388;
L_037d:;
    acc = (uint16_t)(status);
    if ((int16_t)(acc) <= (int16_t)(cur_val)) { goto L_038b; }
    acc = (uint16_t)(cur_val);
L_0388:;
    status = (uint16_t)(acc);
L_038b:;
    acc = param_math_expr_set(0U, 0xCU, frame_bp - 2, 0x1130U);
    return acc;
}

/* ============================================================================
 * 8EA9:03A5 (phys 0x8EE35..0x8EED9, size=165B)
 * Executive command opcode 179 handler: 80287 FPU cursor math core (fpu_compare)
 * ============================================================================ */
uint16_t exec_cmd_179_wfm_cursor_fpu_fpu_compare(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8EA9U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)status; (void)fp_acc; (void)fp_tmp;
    acc = param_math_expr_get(0U, 0x12U, frame_bp - 6, 0x1130U);
    acc = param_math_expr_get(0U, 0x11U, frame_bp - 4, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    status = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = (double)(int16_t)(slot_idx);
    cmp_lhs = (((double)(int16_t)(slot_idx)) < (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))))) ? 0U : ((((double)(int16_t)(slot_idx)) > (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_0403; }
    acc = (uint16_t)(slot_idx);
    goto L_0418;
L_0403:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = (double)(int16_t)(cur_val);
    cmp_lhs = (((double)(int16_t)(cur_val)) < (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))))) ? 0U : ((((double)(int16_t)(cur_val)) > (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_0430; }
    acc = (uint16_t)(cur_val);
L_0418:;
    status = (uint16_t)(acc);
    acc = rom_report_instrument_error(5U, 0x13ABU, acc, 0U, acc, 0xFFFFU);
L_0430:;
    acc = param_math_expr_set(0U, 0xCU, frame_bp - 2, 0x1130U);
    return acc;
}

/* ============================================================================
 * 8EA9:044A (phys 0x8EEDA..0x8EF8F, size=182B)
 * Executive command opcode 182 handler: 80287 FPU cursor math core (coord)
 * ============================================================================ */
uint16_t exec_cmd_182_wfm_cursor_fpu_coord(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8EA9U;
    (void)msg_off; (void)msg_seg; (void)tmp_val;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    status = (uint16_t)(acc);
    if ((status) != (0xFFFFU)) { goto L_047a; }
    acc = rom_report_instrument_error(5U, 0xFAU, acc, 0U, acc, 0xFFFFU);
    goto L_04fa;
L_047a:;
    acc = param_math_expr_get(0U, 0x2U, frame_bp - 4, 0x1130U);
    acc = param_trace_desc_get(status, 0xFU, frame_bp - 6, 0x1130U);
    if ((cur_val) == (0x0U)) { goto L_04af; }
    tmp_val = (uint16_t)(0x1U);
    goto L_04b4;
L_04af:;
    tmp_val = (uint16_t)(0x0U);
L_04b4:;
    acc = param_math_expr_set(0U, 0x2U, frame_bp - 8, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 6))) != (0x0U)) { goto L_04db; }
    acc = dsp_win_coord(status);
    goto L_04e3;
L_04db:;
    acc = dsp_win_coord_2(status);
L_04e3:;
    acc = param_math_expr_set(0U, 0x2U, frame_bp - 4, 0x1130U);
L_04fa:;
    return acc;
}

/* ============================================================================
 * 8EA9:0500 (phys 0x8EF90..0x8F0C9, size=314B)
 * Executive command opcode 181 handler: 80287 FPU cursor math core (coord)
 * ============================================================================ */
uint16_t exec_cmd_181_wfm_cursor_fpu_coord(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8EA9U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)msg_off; (void)msg_seg; (void)tmp_val;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    status = (uint16_t)(acc);
    if ((status) != (0xFFFFU)) { goto L_0530; }
    acc = rom_report_instrument_error(5U, 0xFAU, acc, 0U, acc, 0xFFFFU);
    goto L_0634;
L_0530:;
    acc = param_math_expr_get(0U, 0x2U, frame_bp - 4, 0x1130U);
    acc = param_trace_desc_get(status, 0xFU, frame_bp - 6, 0x1130U);
    if ((cur_val) == (0x0U)) { goto L_0565; }
    tmp_val = (uint16_t)(0x1U);
    goto L_056a;
L_0565:;
    tmp_val = (uint16_t)(0x0U);
L_056a:;
    acc = param_math_expr_set(0U, 0x2U, frame_bp - 8, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0590; }
    if ((acc) == (0x1U)) { goto L_05cf; }
    goto L_0620;
L_0590:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 8))) != (0x0U)) { goto L_05b5; }
    acc = dsp_win_get_state_7(status);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_060b; }
    acc = dsp_win_get_state(status);
L_05b0:;
    goto L_0620;
L_05b5:;
    acc = dsp_win_get_state_5(status);
    if ((acc) != (0x1U)) { goto L_060b; }
    acc = dsp_win_get_state_3(status);
    goto L_05b0;
L_05cf:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 8))) != (0x0U)) { goto L_05f1; }
    acc = dsp_win_get_state_8(status);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_060b; }
    acc = dsp_win_get_state_2(status);
    goto L_05b0;
L_05f1:;
    acc = dsp_win_get_state_6(status);
    if ((acc) != (0x1U)) { goto L_060b; }
    acc = dsp_win_get_state_4(status);
    goto L_05b0;
L_060b:;
    acc = rom_report_instrument_error(5U, 0xF8U, acc, 0U, acc, 0xFFFFU);
L_0620:;
    acc = param_math_expr_set(0U, 0x2U, frame_bp - 4, 0x1130U);
L_0634:;
    return acc;
}

/* ============================================================================
 * 8F0E:0000 (phys 0x8F0E0..0x8F16B, size=140B)
 * 80287 FPU waveform scaling & offset: process
 * ============================================================================ */
uint16_t wfm_scale_fpu_process(uint16_t wfm_id)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8F0EU;
    (void)dst_reg; (void)data_seg;
    if ((int16_t)(wfm_id) < (int16_t)(0x0U)) { goto L_001a; }
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x2B2EU;
    acc = (uint16_t)(wfm_id);
    if ((int16_t)(acc) < (int16_t)(mem_rd16(0x2B2EU, 0x0000U))) { goto L_0033; }
L_001a:;
    acc = (uint16_t)(0xE6U);
L_0026:;
    acc = rom_report_instrument_error(1U, acc);
    acc = (uint16_t)((acc) - (acc));
    goto L_0086;
L_0033:;
    acc = param_wfm_attr_get(wfm_id, 0x1U, frame_bp - 4, 0x1130U);
    if ((slot_idx) == (0x0U)) { goto L_005b; }
    acc = (uint16_t)(0xE7U);
    goto L_0026;
L_005b:;
    acc = param_trace_state_get(wfm_id, 0x3U, frame_bp - 2, 0x1130U);
    if ((status) == (0x1U)) { goto L_0083; }
    acc = (uint16_t)(0x105U);
    goto L_0026;
L_0083:;
    acc = (uint16_t)(0x1U);
L_0086:;
    return acc;
}

/* ============================================================================
 * 8F0E:008C (phys 0x8F16C..0x8F254, size=233B)
 * Executive command opcode 267 handler: 80287 FPU waveform scaling & offset (coord)
 * ============================================================================ */
uint16_t exec_cmd_267_wfm_scale_fpu_coord(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8F0EU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = (uint16_t)((acc) + (0xFFFFU));
    status = (uint16_t)(acc);
    acc = wfm_scale_fpu_process(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_00b0; }
    goto L_016f;
L_00b0:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 8))) != (0x0U)) { goto L_00fa; }
    acc = trig_hw_process_3(status);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_00e0; }
    acc = rom_report_instrument_error(5U, 0x112U, acc, 0U, acc, 0xFFFFU);
    goto L_016f;
L_00e0:;
    acc = param_scale_engine_get(status, 0x2U, frame_bp - 4, 0x1130U);
    if ((slot_idx) == (0x0U)) { goto L_016f; }
L_00fa:;
    limit_val = (uint16_t)(0x0U);
    acc = param_meas_global_get(acc, 0U, frame_bp - 8, 0x1130U);
    if ((tmp_val) != (0x1U)) { goto L_0156; }
    acc = param_meas_global_get(0U, 0xDU, frame_bp - 6, 0x1130U);
    acc = param_meas_desc_get(cur_val, 0x11U, frame_bp - 0xc, 0x1130U);
    acc = (uint16_t)(cur_val);
    if ((acc) != (status)) { goto L_0156; }
    if ((step_cnt) != (0x1U)) { goto L_0156; }
    acc = meas_global_process_2();
    limit_val = (uint16_t)(0x1U);
L_0156:;
    acc = exec_cmd_268_wfm_scale_fpu_coord(msg_off, msg_seg);
    if ((limit_val) != (0x1U)) { goto L_016f; }
    acc = meas_global_get_state();
L_016f:;
    return acc;
}

/* ============================================================================
 * 8F0E:0175 (phys 0x8F255..0x8F2E9, size=149B)
 * Executive command opcode 268 handler: 80287 FPU waveform scaling & offset (coord)
 * ============================================================================ */
uint16_t exec_cmd_268_wfm_scale_fpu_coord(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8F0EU, ext_seg = 0x8F0EU;
    (void)src_reg; (void)ext_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = (uint16_t)((acc) + (0xFFFFU));
    status = (uint16_t)(acc);
    acc = (uint16_t)(msg_off);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_scale_engine_set(status, 0x2U, acc, msg_seg);
    acc = param_scale_engine_get(status, 0x7U, frame_bp - 4, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 8))) != (0x0U)) { goto L_01e4; }
    if ((slot_idx) != (0x1U)) { goto L_01e4; }
    if ((int16_t)(status) >= (int16_t)(0x8U)) { goto L_01d6; }
    acc = exec_cmd_282_wfm_scale_fpu_ipc_send(dst_reg, msg_seg);
    goto L_01e1;
L_01d6:;
    acc = exec_cmd_345_wfm_scale_fpu_coord(msg_off, msg_seg);
L_01e1:;
L_01e4:;
    if ((int16_t)(status) >= (int16_t)(0x8U)) { goto L_0204; }
    src_reg = (uint16_t)(0x006CU);
    ext_seg = 0x265EU;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(0x265EU, 0x006CU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(acc));
    ui_notify_change();
L_0204:;
    return acc;
}

/* ============================================================================
 * 8F0E:020A (phys 0x8F2EA..0x8F31C, size=51B)
 * Executive command opcode 269 handler: 80287 FPU waveform scaling & offset (process)
 * ============================================================================ */
uint16_t exec_cmd_269_wfm_scale_fpu_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8F0EU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)status;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = (uint16_t)((acc) + (0xFFFFU));
    status = (uint16_t)(acc);
    acc = wfm_scale_fpu_process(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0237; }
    acc = exec_cmd_270_wfm_scale_fpu_process(msg_off, msg_seg);
L_0237:;
    return acc;
}

/* ============================================================================
 * 8F0E:023D (phys 0x8F31D..0x8F37A, size=94B)
 * Executive command opcode 270 handler: 80287 FPU waveform scaling & offset (process)
 * ============================================================================ */
uint16_t exec_cmd_270_wfm_scale_fpu_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8F0EU, ext_seg = 0x8F0EU;
    (void)src_reg; (void)ext_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = (uint16_t)((acc) + (0xFFFFU));
    status = (uint16_t)(acc);
    acc = (uint16_t)(msg_off);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_scale_engine_set(status, 0x7U, acc, msg_seg);
    if ((int16_t)(status) >= (int16_t)(0x8U)) { goto L_0295; }
    dst_reg = (uint16_t)(0x0158U);
    data_seg = 0x3C00U;
    acc = (uint16_t)(status);
    if ((acc) != (mem_rd16(0x3C00U, 0x0158U))) { goto L_0295; }
    src_reg = (uint16_t)(0x006CU);
    ext_seg = 0x265EU;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(0x265EU, 0x0084U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(acc));
    ui_notify_change();
L_0295:;
    return acc;
}

/* ============================================================================
 * 8F0E:029B (phys 0x8F37B..0x8F3B8, size=62B)
 * Executive command opcode 271 handler: 80287 FPU waveform scaling & offset (process)
 * ============================================================================ */
uint16_t exec_cmd_271_wfm_scale_fpu_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8F0EU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = (uint16_t)((acc) + (0xFFFFU));
    status = (uint16_t)(acc);
    acc = wfm_scale_fpu_process(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_02d3; }
    acc = (uint16_t)(msg_off);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_scale_engine_set(status, 0x6U, acc, msg_seg);
L_02d3:;
    return acc;
}

/* ============================================================================
 * 8F0E:02D9 (phys 0x8F3B9..0x8F3E9, size=49B)
 * Executive command opcode 272 handler: 80287 FPU waveform scaling & offset (process)
 * ============================================================================ */
uint16_t exec_cmd_272_wfm_scale_fpu_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8F0EU;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = (uint16_t)((acc) + (0xFFFFU));
    status = (uint16_t)(acc);
    acc = (uint16_t)(msg_off);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_scale_engine_set(status, 0x6U, acc, msg_seg);
    return acc;
}

/* ============================================================================
 * 8F0E:030A (phys 0x8F3EA..0x8F41C, size=51B)
 * Executive command opcode 273 handler: 80287 FPU waveform scaling & offset (process)
 * ============================================================================ */
uint16_t exec_cmd_273_wfm_scale_fpu_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8F0EU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)status;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = (uint16_t)((acc) + (0xFFFFU));
    status = (uint16_t)(acc);
    acc = wfm_scale_fpu_process(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0337; }
    acc = exec_cmd_275_wfm_scale_fpu_fpu_compare(msg_off, msg_seg);
L_0337:;
    return acc;
}

/* ============================================================================
 * 8F0E:033D (phys 0x8F41D..0x8F509, size=237B)
 * Executive command opcode 275 handler: 80287 FPU waveform scaling & offset (fpu_compare)
 * ============================================================================ */
uint16_t exec_cmd_275_wfm_scale_fpu_fpu_compare(uint16_t msg_off, uint16_t msg_seg)
{
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8F0EU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = (uint16_t)((acc) + (0xFFFFU));
    status = (uint16_t)(acc);
    acc = param_scale_engine_get(status, 0x6U, frame_bp - 4, 0x1130U);
    if ((slot_idx) != (0x1U)) { goto L_03b0; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    acc = rom_fpu_check_exception(1U, status);
    acc = cal_scale_fpu_scale_9(0U, 0U, 0U, 0U, 0U);
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    acc = param_scale_engine_get(status, 0xDU, frame_bp - 0x14, 0x1130U);
    acc = param_scale_engine_get(status, 0xEU, frame_bp - 0x1c, 0x1130U);
    goto L_03cf;
L_03b0:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8F0EU, (uint16_t)(0xd78)));
    fp_scale = (mem_fpu_rd64_bits(mem_rd64(0x8F0EU, (uint16_t)(0xd78))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8F0EU, (uint16_t)(0xd80)));
    fp_offset = (mem_fpu_rd64_bits(mem_rd64(0x8F0EU, (uint16_t)(0xd80))));
L_03cf:;
    fp_acc = fp_val;
    cmp_lhs = ((fp_val) < (fp_scale)) ? 0U : (((fp_val) > (fp_scale)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_03e4; }
    fp_acc = fp_scale;
    goto L_03f7;
L_03e4:;
    fp_acc = fp_val;
    cmp_lhs = ((fp_val) < (fp_offset)) ? 0U : (((fp_val) > (fp_offset)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_0410; }
    fp_acc = fp_offset;
L_03f7:;
    fp_val = (fp_acc);
    acc = rom_report_instrument_error(5U, 0x13BAU, acc, 0U, acc, 0xFFFFU);
L_0410:;
    acc = param_scale_engine_set(status, 0x4U, frame_bp - 0xc, 0x1130U);
    return acc;
}

/* ============================================================================
 * 8F0E:042A (phys 0x8F50A..0x8F6D7, size=462B)
 * Executive command opcode 274 handler: 80287 FPU waveform scaling & offset (fpu_scale)
 * ============================================================================ */
uint16_t exec_cmd_274_wfm_scale_fpu_fpu_scale(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t rec_off = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8F0EU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)fp_tmp; (void)data_reg;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    status = (uint16_t)(acc);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8F0EU, (uint16_t)(0xd8c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x8F0EU, (uint16_t)(0xd88))));
    data_seg = (uint16_t)(mem_rd16(0x8F0EU, (uint16_t)(0xd8a)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x20)));
    slot_idx = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    cur_val = (uint16_t)(acc);
    acc = param_scale_engine_get(slot_idx, 0x6U, frame_bp - 8, 0x1130U);
    if ((tmp_val) != (0x1U)) { goto L_04a0; }
    acc = param_scale_engine_get(slot_idx, 0xDU, frame_bp - 0x10, 0x1130U);
    acc = param_scale_engine_get(slot_idx, 0xEU, frame_bp - 0x18, 0x1130U);
    goto L_04b4;
L_04a0:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8F0EU, (uint16_t)(0xd78)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(0x8F0EU, (uint16_t)(0xd78))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8F0EU, (uint16_t)(0xd80)));
    fp_scale = (mem_fpu_rd64_bits(mem_rd64(0x8F0EU, (uint16_t)(0xd80))));
L_04b4:;
    acc = param_scale_engine_get(slot_idx, 0x4U, frame_bp - 0x20, 0x1130U);
    fp_acc = fp_offset;
    cmp_lhs = ((fp_offset) < (fp_val)) ? 0U : (((fp_offset) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) > (uint16_t)(cmp_rhs)) { goto L_04e0; }
    if ((int16_t)(cur_val) >= (int16_t)(0x0U)) { goto L_04e0; }
    goto L_05f2;
L_04e0:;
    fp_acc = fp_offset;
    cmp_lhs = ((fp_offset) < (fp_scale)) ? 0U : (((fp_offset) > (fp_scale)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) < (uint16_t)(cmp_rhs)) { goto L_04f8; }
    if ((int16_t)(cur_val) <= (int16_t)(0x0U)) { goto L_04f8; }
    goto L_05f2;
L_04f8:;
    acc = scale_b_eval(0U, frame_bp - 0x24, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x24)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x24) + 2U));
    acc = param_scale_c_get(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0x1U, frame_bp - 0x26, 0x1130U);
    if ((tmp_val) != (0x1U)) { goto L_058a; }
    acc = tbc_sync_fpu_compare(status, 0U, frame_bp - 0x2a, 0x1130U);
    if ((step_cnt) != (0x0U)) { goto L_0549; }
    fp_acc = (double)(int16_t)(attr_val);
    fp_acc = ((double)(int16_t)(attr_val) * mem_fpu_rd64_bits(mem_rd64(0x8F0EU, (uint16_t)(0xd8e))));
    goto L_059e;
L_0549:;
    fp_acc = (double)(int16_t)(attr_val);
    fp_acc = ((double)(int16_t)(attr_val) * mem_fpu_rd64_bits(mem_rd64(0x8F0EU, (uint16_t)(0xd96))));
    flags = (uint16_t)(int16_t)(fp_acc);
    acc = vertical_cfg_process(status);
    acc = vertical_cfg_fpu_scale_2(acc);
    fp_acc = (fp_acc * mem_fpu_rd64_bits(mem_rd64(0x8F0EU, (uint16_t)(0xd9e))));
    rec_off = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(flags);
    cmp_lhs = (((double)(int16_t)(flags)) < ((double)(int16_t)(rec_off))) ? 0U : ((((double)(int16_t)(flags)) > ((double)(int16_t)(rec_off))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_05a2; }
    fp_acc = (double)(int16_t)(rec_off);
    goto L_059e;
L_058a:;
    if ((step_cnt) != (0x0U)) { goto L_0598; }
    fp_acc = (double)(int16_t)(mem_rd16(0x8F0EU, (uint16_t)(0xda6)));
    goto L_059e;
L_0598:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8F0EU, (uint16_t)(0xd8e)));
L_059e:;
    flags = (uint16_t)(int16_t)(fp_acc);
L_05a2:;
    fp_acc = (double)(int16_t)(flags);
    fp_acc = ((double)(int16_t)(flags) * (double)(int16_t)(cur_val));
    fp_acc = (fp_acc + fp_offset);
    fp_offset = (fp_acc);
    fp_acc = fp_offset;
    cmp_lhs = ((fp_offset) < (fp_val)) ? 0U : (((fp_offset) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_05c7; }
    fp_acc = fp_val;
    goto L_05da;
L_05c7:;
    fp_acc = fp_offset;
    cmp_lhs = ((fp_offset) < (fp_scale)) ? 0U : (((fp_offset) > (fp_scale)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_05de; }
    fp_acc = fp_scale;
L_05da:;
    fp_offset = (fp_acc);
L_05de:;
    acc = param_scale_engine_set(slot_idx, 0x4U, frame_bp - 0x20, 0x1130U);
L_05f2:;
    return acc;
}

/* ============================================================================
 * 8F0E:05F8 (phys 0x8F6D8..0x8F70A, size=51B)
 * Executive command opcode 276 handler: 80287 FPU waveform scaling & offset (process)
 * ============================================================================ */
uint16_t exec_cmd_276_wfm_scale_fpu_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8F0EU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)status;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = (uint16_t)((acc) + (0xFFFFU));
    status = (uint16_t)(acc);
    acc = wfm_scale_fpu_process(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0625; }
    acc = exec_cmd_278_wfm_scale_fpu_fpu_compare(msg_off, msg_seg);
L_0625:;
    return acc;
}

/* ============================================================================
 * 8F0E:062B (phys 0x8F70B..0x8F794, size=138B)
 * Executive command opcode 278 handler: 80287 FPU waveform scaling & offset (fpu_compare)
 * ============================================================================ */
uint16_t exec_cmd_278_wfm_scale_fpu_fpu_compare(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8F0EU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)slot_idx; (void)fp_acc; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = (uint16_t)((acc) + (0xFFFFU));
    status = (uint16_t)(acc);
    fp_acc = 1.0;
    cmp_lhs = ((1.0) < (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))))) ? 0U : (((1.0) > (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_0669; }
    slot_idx = (uint16_t)(0x1U);
L_0652:;
    acc = rom_report_instrument_error(5U, 0x13B9U, acc, 0U, acc, 0xFFFFU);
    goto L_069b;
L_0669:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = (double)(int16_t)(mem_rd16(0x8F0EU, (uint16_t)(0xda8)));
    cmp_lhs = (((double)(int16_t)(mem_rd16(0x8F0EU, (uint16_t)(0xda8)))) < (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))))) ? 0U : ((((double)(int16_t)(mem_rd16(0x8F0EU, (uint16_t)(0xda8)))) > (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_0684; }
    slot_idx = (uint16_t)(0x7U);
    goto L_0652;
L_0684:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    slot_idx = (uint16_t)(acc);
L_069b:;
    acc = param_scale_engine_set(status, 0x8U, frame_bp - 4, 0x1130U);
    return acc;
}

/* ============================================================================
 * 8F0E:06B5 (phys 0x8F795..0x8F80C, size=120B)
 * Executive command opcode 277 handler: 80287 FPU waveform scaling & offset (process)
 * ============================================================================ */
uint16_t exec_cmd_277_wfm_scale_fpu_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8F0EU;
    (void)msg_off; (void)msg_seg; (void)status; (void)data_reg;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    status = (uint16_t)(acc);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8F0EU, (uint16_t)(0xd8c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x8F0EU, (uint16_t)(0xd88))));
    data_seg = (uint16_t)(mem_rd16(0x8F0EU, (uint16_t)(0xd8a)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x20)));
    slot_idx = (uint16_t)(acc);
    acc = param_scale_engine_get(slot_idx, 0x8U, frame_bp - 6, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    cur_val = (uint16_t)((cur_val) + (acc));
    if ((int16_t)(cur_val) >= (int16_t)(0x1U)) { goto L_0708; }
    cur_val = (uint16_t)(0x1U);
    goto L_0713;
L_0708:;
    if ((int16_t)(cur_val) <= (int16_t)(0x7U)) { goto L_0713; }
    cur_val = (uint16_t)(0x7U);
L_0713:;
    acc = param_scale_engine_set(slot_idx, 0x8U, frame_bp - 6, 0x1130U);
    return acc;
}

/* ============================================================================
 * 8F0E:072D (phys 0x8F80D..0x8F83F, size=51B)
 * Executive command opcode 291 handler: 80287 FPU waveform scaling & offset (process)
 * ============================================================================ */
uint16_t exec_cmd_291_wfm_scale_fpu_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8F0EU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)status;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = (uint16_t)((acc) + (0xFFFFU));
    status = (uint16_t)(acc);
    acc = wfm_scale_fpu_process(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_075a; }
    acc = exec_cmd_293_wfm_scale_fpu_fpu_compare(msg_off, msg_seg);
L_075a:;
    return acc;
}

/* ============================================================================
 * 8F0E:0760 (phys 0x8F840..0x8F8C9, size=138B)
 * Executive command opcode 293 handler: 80287 FPU waveform scaling & offset (fpu_compare)
 * ============================================================================ */
uint16_t exec_cmd_293_wfm_scale_fpu_fpu_compare(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8F0EU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)slot_idx; (void)fp_acc; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = (uint16_t)((acc) + (0xFFFFU));
    status = (uint16_t)(acc);
    fp_acc = 1.0;
    cmp_lhs = ((1.0) < (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))))) ? 0U : (((1.0) > (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_079e; }
    slot_idx = (uint16_t)(0x1U);
L_0787:;
    acc = rom_report_instrument_error(5U, 0x13BCU, acc, 0U, acc, 0xFFFFU);
    goto L_07d0;
L_079e:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = (double)(int16_t)(mem_rd16(0x8F0EU, (uint16_t)(0xdaa)));
    cmp_lhs = (((double)(int16_t)(mem_rd16(0x8F0EU, (uint16_t)(0xdaa)))) < (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))))) ? 0U : ((((double)(int16_t)(mem_rd16(0x8F0EU, (uint16_t)(0xdaa)))) > (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_07b9; }
    slot_idx = (uint16_t)(0xFU);
    goto L_0787;
L_07b9:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    slot_idx = (uint16_t)(acc);
L_07d0:;
    acc = param_scale_engine_set(status, 0x5U, frame_bp - 4, 0x1130U);
    return acc;
}

/* ============================================================================
 * 8F0E:07EA (phys 0x8F8CA..0x8F941, size=120B)
 * Executive command opcode 292 handler: 80287 FPU waveform scaling & offset (process)
 * ============================================================================ */
uint16_t exec_cmd_292_wfm_scale_fpu_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8F0EU;
    (void)msg_off; (void)msg_seg; (void)status; (void)data_reg;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    status = (uint16_t)(acc);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8F0EU, (uint16_t)(0xd8c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x8F0EU, (uint16_t)(0xd88))));
    data_seg = (uint16_t)(mem_rd16(0x8F0EU, (uint16_t)(0xd8a)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x20)));
    slot_idx = (uint16_t)(acc);
    acc = param_scale_engine_get(slot_idx, 0x5U, frame_bp - 6, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    cur_val = (uint16_t)((cur_val) + (acc));
    if ((int16_t)(cur_val) >= (int16_t)(0x1U)) { goto L_083d; }
    cur_val = (uint16_t)(0x1U);
    goto L_0848;
L_083d:;
    if ((int16_t)(cur_val) <= (int16_t)(0xFU)) { goto L_0848; }
    cur_val = (uint16_t)(0xFU);
L_0848:;
    acc = param_scale_engine_set(slot_idx, 0x5U, frame_bp - 6, 0x1130U);
    return acc;
}

/* ============================================================================
 * 8F0E:0862 (phys 0x8F942..0x8F97F, size=62B)
 * Executive command opcode 279 handler: 80287 FPU waveform scaling & offset (process)
 * ============================================================================ */
uint16_t exec_cmd_279_wfm_scale_fpu_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8F0EU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = (uint16_t)((acc) + (0xFFFFU));
    status = (uint16_t)(acc);
    acc = wfm_scale_fpu_process(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_089a; }
    acc = (uint16_t)(msg_off);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_scale_engine_set(status, 0x3U, acc, msg_seg);
L_089a:;
    return acc;
}

/* ============================================================================
 * 8F0E:08A0 (phys 0x8F980..0x8F9B0, size=49B)
 * Executive command opcode 280 handler: 80287 FPU waveform scaling & offset (process)
 * ============================================================================ */
uint16_t exec_cmd_280_wfm_scale_fpu_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8F0EU;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = (uint16_t)((acc) + (0xFFFFU));
    status = (uint16_t)(acc);
    acc = (uint16_t)(msg_off);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_scale_engine_set(status, 0x3U, acc, msg_seg);
    return acc;
}

/* ============================================================================
 * 8F0E:08D1 (phys 0x8F9B1..0x8FAFC, size=332B)
 * Executive command opcode 345 handler: 80287 FPU waveform scaling & offset (coord)
 * ============================================================================ */
uint16_t exec_cmd_345_wfm_scale_fpu_coord(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8F0EU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)msg_off; (void)msg_seg; (void)attr_val; (void)cur_val; (void)slot_idx; (void)step_cnt;
    step_cnt = (uint16_t)(0x1U);
    attr_val = (uint16_t)(0x0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = (uint16_t)((acc) + (0xFFFFU));
    status = (uint16_t)(acc);
L_08ef:;
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x2822U, 0x0000U), 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0919; }
    acc = rom_sub_ECF2_00AE(0U);
    if ((acc) != (0x1U)) { goto L_0912; }
    goto L_0a17;
L_0912:;
    acc = rom_vrtx_task_yield(0U);
    goto L_08ef;
L_0919:;
    acc = call_bank1_api(0xAC25U, 0x0870U, 0xDC4U, 0x8F0EU, 0U, 0U); /* meas_ipc_notify */
    acc = call_bank1_api(0xAC25U, 0x0870U, 0xDC8U, 0x8F0EU, 0U, 0U); /* meas_ipc_notify */
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    if ((acc) != (0x159U)) { goto L_0952; }
    acc = param_scale_engine_set(status, 0x7U, frame_bp - 0x1a, 0x1130U);
L_0952:;
    acc = exec_trace_cmd_coord_4(status);
    cur_val = (uint16_t)(0x1BU);
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) + (0x4U));
    slot_idx = (uint16_t)(acc);
    acc = call_bank1_api(0xAC25U, 0x0870U, frame_bp - 6, 0x1130U, 0U, 0U); /* meas_ipc_notify */
L_0978:;
    acc = rom_ipc_recv(5U, mem_rd16(0x1B5FU, 0x0002U), frame_bp - 0x10, 0x1130U, acc, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0978; }
    acc = scale_eng_ipc_send_2(status, frame_bp - 0x18, 0x1130U);
    if ((acc) == (0x1U)) { goto L_09dc; }
    acc = param_scale_engine_set(status, 0U, frame_bp - 0x18, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    if ((acc) != (0x119U)) { goto L_09dc; }
    acc = rom_report_instrument_error(5U, 0x1D1U, acc, 0U, acc, 0xFFFFU);
L_09dc:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    if ((acc) != (0x159U)) { goto L_09fb; }
    acc = param_scale_engine_set(status, 0x7U, frame_bp - 0x1c, 0x1130U);
L_09fb:;
    acc = call_bank1_api(0xAC25U, 0x0870U, 0xDC6U, 0x8F0EU, 0U, 0U); /* meas_ipc_notify */
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x2822U, 0x0000U));
L_0a17:;
    return acc;
}

/* ============================================================================
 * 8F0E:0A1D (phys 0x8FAFD..0x8FB8F, size=147B)
 * Executive command opcode 281 handler: 80287 FPU waveform scaling & offset (coord)
 * ============================================================================ */
uint16_t exec_cmd_281_wfm_scale_fpu_coord(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8F0EU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = (uint16_t)((acc) + (0xFFFFU));
    status = (uint16_t)(acc);
    acc = wfm_scale_fpu_process(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0aaa; }
    acc = param_scale_engine_get(status, 0x2U, frame_bp - 4, 0x1130U);
    acc = param_scale_engine_get(status, 0x7U, frame_bp - 6, 0x1130U);
    if ((slot_idx) != (0x0U)) { goto L_0a95; }
    if ((cur_val) != (0x1U)) { goto L_0a95; }
    if ((int16_t)(status) >= (int16_t)(0x8U)) { goto L_0a88; }
    acc = exec_cmd_282_wfm_scale_fpu_ipc_send(msg_off, msg_seg);
L_0a83:;
    goto L_0aaa;
L_0a88:;
    acc = exec_cmd_345_wfm_scale_fpu_coord(msg_off, msg_seg);
    goto L_0a83;
L_0a95:;
    acc = rom_report_instrument_error(5U, 0xEDU, acc, 0U, acc, 0xFFFFU);
L_0aaa:;
    return acc;
}

/* ============================================================================
 * 8F0E:0AB0 (phys 0x8FB90..0x8FC4F, size=192B)
 * Executive command opcode 282 handler: 80287 FPU waveform scaling & offset (ipc_send)
 * ============================================================================ */
uint16_t exec_cmd_282_wfm_scale_fpu_ipc_send(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8F0EU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)msg_off; (void)msg_seg; (void)cur_val; (void)slot_idx;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = (uint16_t)((acc) + (0xFFFFU));
    status = (uint16_t)(acc);
L_0ac4:;
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x2822U, 0x0000U), 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0aee; }
    acc = rom_sub_ECF2_00AE(0U);
    if ((acc) != (0x1U)) { goto L_0ae7; }
    goto L_0b6a;
L_0ae7:;
    acc = rom_vrtx_task_yield(0U);
    goto L_0ac4;
L_0aee:;
    cur_val = (uint16_t)(0x1BU);
    acc = wfm_router_process_2(status);
    slot_idx = (uint16_t)(acc);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 6, 0x1130U, 0x4U, 0x1U);
    acc = scale_eng_ipc_send_2(status, frame_bp - 0xe, 0x1130U);
    limit_val = (uint16_t)(acc);
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x2822U, 0x0000U));
    if ((limit_val) == (0x1U)) { goto L_0b6a; }
    acc = param_scale_engine_set(status, 0U, frame_bp - 0xe, 0x1130U);
    acc = rom_report_instrument_error(5U, 0x1D1U, acc, 0U, acc, 0xFFFFU);
L_0b6a:;
    return acc;
}

/* ============================================================================
 * 8F0E:0B70 (phys 0x8FC50..0x8FD3C, size=237B)
 * Executive command opcode 283 handler: 80287 FPU waveform scaling & offset (fpu_compare)
 * ============================================================================ */
uint16_t exec_cmd_283_wfm_scale_fpu_fpu_compare(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8F0EU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = (uint16_t)((acc) + (0xFFFFU));
    status = (uint16_t)(acc);
    acc = wfm_scale_fpu_process(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0b94; }
    goto L_0c57;
L_0b94:;
    acc = param_scale_engine_get(status, 0x2U, frame_bp - 4, 0x1130U);
    acc = param_scale_engine_get(status, 0x7U, frame_bp - 6, 0x1130U);
    if ((slot_idx) != (0x0U)) { goto L_0bdf; }
    if ((cur_val) != (0x0U)) { goto L_0bdf; }
    acc = rom_report_instrument_error(5U, 0x11CU, acc, 0U, acc, 0xFFFFU);
    goto L_0c57;
L_0bdf:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    acc = rom_fpu_check_exception(1U, status);
    acc = cal_scale_fpu_scale_9(0U, 0U, 0U, 0U, 0U);
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    fp_acc = fp_val;
    cmp_lhs = ((fp_val) < (mem_fpu_rd64_bits(mem_rd64(0x8F0EU, (uint16_t)(0xdb4))))) ? 0U : (((fp_val) > (mem_fpu_rd64_bits(mem_rd64(0x8F0EU, (uint16_t)(0xdb4))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_0c13; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8F0EU, (uint16_t)(0xdb4)));
    goto L_0c2a;
L_0c13:;
    fp_acc = fp_val;
    cmp_lhs = ((fp_val) < (mem_fpu_rd64_bits(mem_rd64(0x8F0EU, (uint16_t)(0xdbc))))) ? 0U : (((fp_val) > (mem_fpu_rd64_bits(mem_rd64(0x8F0EU, (uint16_t)(0xdbc))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_0c43; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8F0EU, (uint16_t)(0xdbc)));
L_0c2a:;
    fp_val = (fp_acc);
    acc = rom_report_instrument_error(5U, 0x13BDU, acc, 0U, acc, 0xFFFFU);
L_0c43:;
    acc = param_scale_engine_set(status, 0x9U, frame_bp - 0xe, 0x1130U);
L_0c57:;
    return acc;
}

/* ============================================================================
 * 8F0E:0C5D (phys 0x8FD3D..0x8FE4A, size=270B)
 * Executive command opcode 284 handler: 80287 FPU waveform scaling & offset (fpu_compare)
 * ============================================================================ */
uint16_t exec_cmd_284_wfm_scale_fpu_fpu_compare(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8F0EU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = (uint16_t)((acc) + (0xFFFFU));
    status = (uint16_t)(acc);
    acc = wfm_scale_fpu_process(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0c81; }
    goto L_0d65;
L_0c81:;
    acc = param_scale_engine_get(status, 0x2U, frame_bp - 4, 0x1130U);
    acc = param_scale_engine_get(status, 0x7U, frame_bp - 6, 0x1130U);
    if ((slot_idx) != (0x0U)) { goto L_0ccd; }
    if ((cur_val) != (0x0U)) { goto L_0ccd; }
    acc = rom_report_instrument_error(5U, 0x11CU, acc, 0U, acc, 0xFFFFU);
    goto L_0d65;
L_0ccd:;
    acc = param_scale_engine_get(status, 0xDU, frame_bp - 0x16, 0x1130U);
    acc = param_scale_engine_get(status, 0xEU, frame_bp - 0x1e, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    acc = rom_fpu_check_exception(1U, status);
    acc = cal_scale_fpu_scale_9(0U, 0U, 0U, 0U, 0U);
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    fp_acc = fp_val;
    cmp_lhs = ((fp_val) < (fp_scale)) ? 0U : (((fp_val) > (fp_scale)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_0d25; }
    fp_acc = fp_scale;
    goto L_0d38;
L_0d25:;
    fp_acc = fp_val;
    cmp_lhs = ((fp_val) < (fp_offset)) ? 0U : (((fp_val) > (fp_offset)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_0d51; }
    fp_acc = fp_offset;
L_0d38:;
    fp_val = (fp_acc);
    acc = rom_report_instrument_error(5U, 0x13BEU, acc, 0U, acc, 0xFFFFU);
L_0d51:;
    acc = param_scale_engine_set(status, 0xAU, frame_bp - 0xe, 0x1130U);
L_0d65:;
    return acc;
}

/* ============================================================================
 * 8FEC:0000 (phys 0x8FEC0..0x9018D, size=718B)
 * Executive command opcode 145 handler: 80287 FPU waveform normalization (copy_buf)
 * ============================================================================ */
uint16_t exec_cmd_145_wfm_norm_fpu_copy_buf(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t attr_val = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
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
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8FECU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)flags; (void)range_lo; (void)status; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1c)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1e)));
    rec_seg = (uint16_t)(acc);
    rec_off = (uint16_t)(data_reg);
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x4U, 0xDU, cur_val, frame_bp - 0xe); /* param_db_get */
    if ((slot_idx) == (0x0U)) { goto L_006d; }
    acc = wfm_interp_query_param_2(cur_val);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0062; }
    acc = (uint16_t)(0x119U);
L_0056:;
    acc = rom_report_instrument_error(1U, acc);
    goto L_02c8;
L_0062:;
    acc = wfm_interp_query_param(cur_val);
L_006d:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x34)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x34) + 2U));
    acc = wfm_store_coord(cur_val, mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0xFFFFU)) { goto L_0090; }
    acc = (uint16_t)(0xFFU);
    goto L_0056;
L_0090:;
    acc = param_wfm_store_set(cur_val, 0x1U, rec_seg, rec_off);
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x4U, 0x2U, cur_val, frame_bp - 0x38); /* param_db_get */
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x34)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x34) + 2U));
    acc = rom_fill_invalid_wfm(4U, mode_val, chan_idx, 0x8000U, mem_rd16(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x34)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x34) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    limit_val = (uint16_t)(acc);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x16)));
    fp_scale = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x16))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x1e)));
    fp_offset = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x1e))));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    tmp_val = (uint16_t)(acc);
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 6)));
    step_cnt = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 6))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xa)));
    attr_val = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xa))));
    if ((limit_val) != (0x0U)) { goto L_0110; }
    range_lo = (uint16_t)(0x4U);
    goto L_0115;
L_0110:;
    range_lo = (uint16_t)(0x2U);
L_0115:;
    acc = param_wfm_store_set(cur_val, 0x12U, frame_bp - 0x3a, 0x1130U);
    acc = (uint16_t)(rec_seg);
    acc = (uint16_t)((acc) + (0xEU));
    acc = param_wfm_store_set(cur_val, 0x14U, acc, rec_off);
    acc = (uint16_t)(rec_seg);
    acc = (uint16_t)((acc) + (0x12U));
    acc = param_wfm_store_set(cur_val, 0x13U, acc, rec_off);
    if ((limit_val) == (0x4U)) { goto L_016d; }
    if ((limit_val) == (0x5U)) { goto L_016d; }
    if ((limit_val) != (0x9U)) { goto L_01a2; }
L_016d:;
    fp_acc = fp_scale;
    acc = rom_fpu_check_exception(1U, limit_val);
    acc = cal_scale_dispatch(0U, 0U, 0U, 0U, 0U);
    fp_scale = (fp_scale);
    fp_acc = fp_offset;
    acc = rom_fpu_check_exception(1U, limit_val);
    acc = cal_scale_dispatch(0U, 0U, 0U, 0U, 0U);
    fp_offset = (fp_offset);
    limit_val = (uint16_t)(0x7U);
L_01a2:;
    acc = param_wfm_store_set(cur_val, 0xCU, frame_bp - 0x14, 0x1130U);
    acc = param_wfm_store_set(cur_val, 0xFU, frame_bp - 0x24, 0x1130U);
    acc = param_wfm_store_set(cur_val, 0x10U, frame_bp - 0x2c, 0x1130U);
    if ((tmp_val) != (0x3U)) { goto L_0237; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x34)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x34) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x12)));
    acc = rom_fpu_check_exception(0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x34)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x34) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xe)));
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(attr_val);
    acc = rom_fpu_check_exception(0U);
    acc = cal_scale_fpu_scale_6(0U, 0U, 0U, 0U, 0U);
    attr_val = (uint16_t)(int16_t)((double)(int16_t)(attr_val));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x34)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x34) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xe)));
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(step_cnt);
    acc = rom_fpu_check_exception(0U);
    acc = cal_scale_fpu_scale_4(0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U);
    step_cnt = (uint16_t)(int16_t)((double)(int16_t)(step_cnt));
    tmp_val = (uint16_t)(0x2U);
L_0237:;
    acc = param_wfm_store_set(cur_val, 0xBU, frame_bp - 0x12, 0x1130U);
    acc = param_wfm_store_set(cur_val, 0x5U, frame_bp - 0x1c, 0x1130U);
    fp_acc = (double)(int16_t)(step_cnt);
    fp_acc = ((double)(int16_t)(step_cnt) * mem_fpu_rd64_bits(mem_rd64(0x8FECU, (uint16_t)(0x2ce))));
    flags = (uint16_t)(int16_t)(fp_acc);
    acc = param_wfm_store_set(cur_val, 0x4U, frame_bp - 0x30, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x34)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x34) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) == (0x1000U)) { goto L_0298; }
    if ((acc) == (0x2000U)) { goto L_0298; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8FECU, (uint16_t)(0x2d6)));
    goto L_029e;
L_0298:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8FECU, (uint16_t)(0x2de)));
L_029e:;
    fp_val = (fp_acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x34)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x34) + 2U));
    fp_acc = (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    fp_acc = ((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg))) * fp_scale);
    fp_acc = (fp_acc / fp_val);
    status = (uint16_t)(int16_t)(fp_acc);
    acc = param_wfm_store_set(cur_val, 0x6U, frame_bp - 4, 0x1130U);
L_02c8:;
    return acc;
}
