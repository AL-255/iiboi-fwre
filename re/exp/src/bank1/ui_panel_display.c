/**
 * @file ui_panel_display.c
 * @brief Tektronix 11801 Executive Processor — Bank 1: UI Notifications, Readout Formatting, Engineering Units (%6EV/div) & Panel Refresh (8694..8B50).
 *
 * Physical ROM Region : 0x86940 .. 0x8B4F6 (78 functions)
 * Architecture        : Intel 80286 Real Mode + Intel 80287 FPU
 * Compiler            : Intel iC-86 (large memory model)
 */

#include "bank1_internal.h"
/* ============================================================================
 * 8694:0000 (phys 0x86940..0x86987, size=72B)
 * UI panel timer & 100ms refresh: eval
 * ============================================================================ */
uint16_t ui_timer_eval(uint16_t win_id, uint16_t elem_id, uint16_t pos_x)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8694U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)status;
    dst_reg = (uint16_t)(pos_x);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(mem_rd16(0x8694U, (uint16_t)(dst_reg + 0x564)));
    data_reg = (uint16_t)(mem_rd16(0x8694U, (uint16_t)(dst_reg + 0x566)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = (uint16_t)((acc) | (data_reg));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_003a; }
    acc = rom_str_copy(4U, win_id, elem_id, slot_idx, data_reg);
    acc = (uint16_t)(0x1U);
    goto L_0042;
L_003a:;
    acc = (uint16_t)((acc) - (acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)((uint8_t)(acc & 0xFFU)));
L_0042:;
    return acc;
}

/* ============================================================================
 * 8694:0048 (phys 0x86988..0x869F0, size=105B)
 * UI panel timer & 100ms refresh: process
 * ============================================================================ */
uint16_t ui_timer_process(void)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U;
    (void)src_reg; (void)dst_reg; (void)frame_bp;
    acc = ui_notify_init_fields(0x11U, 0x29U, 0x26U, 0x5U, 0U, 0x26U, 0U, 0xAU);
    frame_bp = (uint16_t)(0xBU);
    dst_reg = (uint16_t)(0x1U);
    src_reg = (uint16_t)(0x0U);
    return acc;
}

/* ============================================================================
 * 8694:00B1 (phys 0x869F1..0x86A1F, size=47B)
 * UI panel timer & 100ms refresh: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t ui_timer_fpu_calc(uint16_t wfm_id)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)status; (void)fp_acc; (void)fp_tmp;
    fp_acc = (double)(int16_t)(wfm_id);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F9CA_00A6(0U);
    status = (uint16_t)(acc);
    acc = exec_cmd_034_disp_list_process(frame_bp - 0x22, 0x1130U);
    return acc;
}

/* ============================================================================
 * 8694:00E0 (phys 0x86A20..0x86A42, size=35B)
 * UI panel timer & 100ms refresh: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t ui_timer_fpu_calc_2(uint16_t wfm_id)
{
    double fp_val = 0.0;
    uint16_t acc = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_val; (void)fp_acc; (void)fp_tmp;
    fp_acc = (double)(int16_t)(wfm_id);
    fp_val = ((double)(int16_t)(wfm_id));
    acc = exec_cmd_040_disp_list_fpu_compare(frame_bp - 0x22, 0x1130U);
    return acc;
}

/* ============================================================================
 * 8694:0103 (phys 0x86A43..0x86AAD, size=107B)
 * UI panel timer & 100ms refresh: process
 * ============================================================================ */
uint16_t ui_timer_process_2(void)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U;
    (void)src_reg; (void)dst_reg; (void)frame_bp;
    acc = ui_notify_init_fields(0x13U, 0x7BU, 0x25U, acc, 0U, 0x25U, 0U, 0x8U);
    frame_bp = (uint16_t)(0x9U);
    dst_reg = (uint16_t)(0x2U);
    src_reg = (uint16_t)(mem_rd16(0x8694U, (uint16_t)(0x554)));
    return acc;
}

/* ============================================================================
 * 8694:016E (phys 0x86AAE..0x86AD0, size=35B)
 * UI panel timer & 100ms refresh: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t ui_timer_fpu_calc_3(uint16_t wfm_id)
{
    double fp_val = 0.0;
    uint16_t acc = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_val; (void)fp_acc; (void)fp_tmp;
    fp_acc = (double)(int16_t)(wfm_id);
    fp_val = ((double)(int16_t)(wfm_id));
    acc = exec_cmd_124_graticule_tick_ipc_send(frame_bp - 0x22, 0x1130U);
    return acc;
}

/* ============================================================================
 * 8694:0191 (phys 0x86AD1..0x86B41, size=113B)
 * UI panel timer & 100ms refresh: process
 * ============================================================================ */
uint16_t ui_timer_process_3(void)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U;
    (void)src_reg; (void)dst_reg; (void)frame_bp;
    acc = ui_notify_init_fields(0xFU, 0xBAU, 0x24U, 0x1U, 0U, 0x24U, 0U, 0x5U);
    frame_bp = (uint16_t)(0x6U);
    dst_reg = (uint16_t)(0x2U);
    src_reg = (uint16_t)(mem_rd16(0x8694U, (uint16_t)(0x554)));
    return acc;
}

/* ============================================================================
 * 8694:0202 (phys 0x86B42..0x86B73, size=50B)
 * UI panel timer & 100ms refresh: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t ui_timer_fpu_calc_4(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8694U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)wfm_id; (void)buf_off; (void)status; (void)fp_acc; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F9CA_00A6(0U);
    status = (uint16_t)(acc);
    acc = exec_cmd_185_graticule_geom_process(frame_bp - 0x22, 0x1130U);
    return acc;
}

/* ============================================================================
 * 8694:0234 (phys 0x86B74..0x86BE1, size=110B)
 * UI panel timer & 100ms refresh: process
 * ============================================================================ */
uint16_t ui_timer_process_4(void)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U;
    (void)src_reg; (void)dst_reg; (void)frame_bp;
    acc = ui_notify_init_fields(0x14U, 0x87U, 0x27U, acc, 0U, 0x27U, 0U, 0x8U);
    frame_bp = (uint16_t)(0x9U);
    dst_reg = (uint16_t)(0x2U);
    src_reg = (uint16_t)(mem_rd16(0x8694U, (uint16_t)(0x554)));
    return acc;
}

/* ============================================================================
 * 8694:02A2 (phys 0x86BE2..0x86C52, size=113B)
 * UI panel timer & 100ms refresh: process
 * ============================================================================ */
uint16_t ui_timer_process_5(void)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U;
    (void)src_reg; (void)dst_reg; (void)frame_bp;
    acc = ui_notify_init_fields(0x16U, 0x89U, 0x27U, 0x2U, 0U, 0x27U, 0U, 0xCU);
    frame_bp = (uint16_t)(0xDU);
    dst_reg = (uint16_t)(0x2U);
    src_reg = (uint16_t)(mem_rd16(0x8694U, (uint16_t)(0x554)));
    return acc;
}

/* ============================================================================
 * 8694:0313 (phys 0x86C53..0x86CC3, size=113B)
 * UI panel timer & 100ms refresh: process
 * ============================================================================ */
uint16_t ui_timer_process_6(void)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U;
    (void)src_reg; (void)dst_reg; (void)frame_bp;
    acc = ui_notify_init_fields(0x17U, 0x8AU, 0x27U, 0x3U, 0U, 0x27U, 0U, 0xEU);
    frame_bp = (uint16_t)(0xFU);
    dst_reg = (uint16_t)(0x2U);
    src_reg = (uint16_t)(mem_rd16(0x8694U, (uint16_t)(0x554)));
    return acc;
}

/* ============================================================================
 * 8694:0384 (phys 0x86CC4..0x86D34, size=113B)
 * UI panel timer & 100ms refresh: process
 * ============================================================================ */
uint16_t ui_timer_process_7(void)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U;
    (void)src_reg; (void)dst_reg; (void)frame_bp;
    acc = ui_notify_init_fields(0x19U, 0x8CU, 0x27U, 0x5U, 0U, 0x27U, 0U, 0x12U);
    frame_bp = (uint16_t)(0x13U);
    dst_reg = (uint16_t)(0x2U);
    src_reg = (uint16_t)(mem_rd16(0x8694U, (uint16_t)(0x554)));
    return acc;
}

/* ============================================================================
 * 8694:03F5 (phys 0x86D35..0x86DB3, size=127B)
 * UI panel timer & 100ms refresh: query_param
 * ============================================================================ */
uint16_t ui_timer_query_param(uint16_t win_id, uint16_t elem_id, uint16_t pos_x, uint16_t pos_y, uint16_t attr_val, uint16_t color_id, uint16_t flags, uint16_t aux_val)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8694U;
    (void)pos_x; (void)pos_y; (void)attr_val; (void)color_id; (void)flags; (void)aux_val;
    if ((int16_t)(win_id) <= (int16_t)(0xFFFFU)) { goto L_0459; }
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x5U, 0x1U, mem_rd16(0x3C00U, 0x0158U), frame_bp - 2); /* param_db_get */
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    acc = (uint16_t)(status);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x1U));
    if ((elem_id) != (0x0U)) { goto L_043f; }
    acc = (uint16_t)(0x29U);
    goto L_0442;
L_043f:;
    acc = (uint16_t)(0x28U);
L_0442:;
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x5U, acc, 0U, 0U); /* param_db_get */
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x16)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x16) + 2U));
    acc = (uint16_t)(status);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_046e;
L_0459:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x16)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x16) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0xFFFFU));
L_046e:;
    return acc;
}

/* ============================================================================
 * 8694:0474 (phys 0x86DB4..0x86E57, size=164B)
 * UI panel timer & 100ms refresh: process
 * ============================================================================ */
uint16_t ui_timer_process_8(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8694U, ext_seg = 0x8694U;
    acc = ui_notify_init_fields(0x2AU, 0x137U, 0x2AU, 0xFFFFU, 0U, 0x2AU, 0U, 0x11U);
    acc = rom_sub_EEB5_022E(4U, 0U, 0x15U, frame_bp - 2, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(status);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(acc));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(status);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * 8694:0518 (phys 0x86E58..0x86E92, size=59B)
 * UI panel timer & 100ms refresh: process
 * ============================================================================ */
uint16_t ui_timer_process_9(uint16_t win_id, uint16_t elem_id)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8694U;
    (void)win_id;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = param_scale_b_get(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)), 0x4U, frame_bp - 2, 0x1130U);
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) - (0x9U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(acc));
    acc = rom_sub_EEB5_04DF(2U, dst_reg, elem_id);
    return acc;
}

/* ============================================================================
 * 86EC:0000 (phys 0x86EC0..0x871A6, size=743B)
 * Notify front-panel UI subsystem of instrument state change (exec cmd opcode 52)
 * ============================================================================ */
void ui_notify_change(void)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x86ECU, ext_seg = 0x86ECU;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    tmp_val = (uint16_t)(acc);
    if ((int16_t)(tmp_val) < (int16_t)(0x0U)) { goto L_001d; }
    if ((int16_t)(tmp_val) <= (int16_t)(0x4EU)) { goto L_0022; }
L_001d:;
    acc = rom_fatal_trap(0U);
L_0022:;
    inst_state_begin_batch();
    acc = (uint16_t)(mem_rd16(0x86ECU, (uint16_t)(0x5b6)));
    data_reg = (uint16_t)(mem_rd16(0x86ECU, (uint16_t)(0x5b8)));
    mem_wr16(0x1EDCU, 0x000CU, (uint16_t)(acc));
    mem_wr16(0x1EDCU, 0x000EU, (uint16_t)(data_reg));
    acc = (uint16_t)(mem_rd16(0x86ECU, (uint16_t)(0x5b6)));
    data_reg = (uint16_t)(mem_rd16(0x86ECU, (uint16_t)(0x5b8)));
    acc = (uint16_t)((acc) + (0x18U));
    mem_wr16(0x1EDCU, 0x0010U, (uint16_t)(acc));
    mem_wr16(0x1EDCU, 0x0012U, (uint16_t)(data_reg));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(0x86ECU, (uint16_t)(0x5be)));
    data_reg = (uint16_t)(mem_rd16(0x86ECU, (uint16_t)(0x5c0)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x14), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x16), (uint16_t)(data_reg));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(0x86ECU, (uint16_t)(0x5c2)));
    data_reg = (uint16_t)(mem_rd16(0x86ECU, (uint16_t)(0x5c4)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x14), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x16), (uint16_t)(data_reg));
    acc = (uint16_t)(tmp_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x86ECU, (uint16_t)(0x5c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x86ECU, (uint16_t)(dst_reg + 0x604)));
    if ((acc) != (0x1U)) { goto L_0112; }
    acc = param_meas_global_get(0U, 0x8U, frame_bp - 4, 0x1130U);
    if ((slot_idx) != (0x1U)) { goto L_00dd; }
    status = (uint16_t)(0xFFFFU);
    acc = param_meas_global_get(0U, 0xDU, frame_bp - 6, 0x1130U);
    acc = param_meas_desc_set(cur_val, 0x14U, frame_bp - 2, 0x1130U);
L_00dd:;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    if ((acc) == (0xFFFFU)) { goto L_00ec; }
    goto L_01b7;
L_00ec:;
    if ((mem_rd16(0x3C00U, 0x015CU)) == (0x0U)) { goto L_00fb; }
    acc = wfm_fpu_ipc_send();
L_00fb:;
    if ((tmp_val) == (0x5U)) { goto L_010a; }
    if ((tmp_val) == (0x6U)) { goto L_010a; }
    goto L_01b7;
L_010a:;
    tmp_val = (uint16_t)(0x2U);
    goto L_01b7;
L_0112:;
    acc = param_meas_global_get(0U, 0xEU, frame_bp - 2, 0x1130U);
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    if ((acc) != (0xFFFFU)) { goto L_0171; }
    if ((status) == (0x3E7U)) { goto L_013e; }
    tmp_val = (uint16_t)(0x2U);
L_013e:;
    acc = param_meas_global_get(0U, 0x8U, frame_bp - 4, 0x1130U);
    if ((slot_idx) != (0x1U)) { goto L_0171; }
    slot_idx = (uint16_t)(0xFFFFU);
    acc = param_meas_global_set(0U, 0x4U, frame_bp - 4, 0x1130U);
L_0171:;
    acc = param_meas_global_get(0U, 0x7U, frame_bp - 4, 0x1130U);
    if ((slot_idx) != (0x1U)) { goto L_01ab; }
    if ((status) != (0x3E7U)) { goto L_01ab; }
    status = (uint16_t)(0xFFFFU);
    acc = param_meas_global_set(0U, 0xEU, frame_bp - 2, 0x1130U);
L_01ab:;
    acc = call_bank1_api(0xADDAU, 0x0000U, 0U, 0U, 0U, 0U); /* meas_get_active_channel */
    mem_wr16(0x2685U, 0x0000U, (uint16_t)(acc));
L_01b7:;
    src_reg = (uint16_t)(0x006CU);
    ext_seg = 0x265EU;
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1EDCU;
    acc = (uint16_t)(mem_rd16(0x265EU, 0x006CU));
    mem_wr16(0x1EDCU, 0x0000U, (uint16_t)(acc));
    dst_reg = (uint16_t)(0x0002U);
    data_seg = 0x1EDCU;
    acc = (uint16_t)(mem_rd16(0x265EU, 0x0084U));
    mem_wr16(0x1EDCU, 0x0002U, (uint16_t)(acc));
    src_reg = (uint16_t)(mem_rd16(0x1EDCU, 0x0000U));
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)((src_reg) + (mem_rd16(0x86ECU, (uint16_t)(0x5e0))));
    ext_seg = (uint16_t)(mem_rd16(0x86ECU, (uint16_t)(0x5e2)));
    dst_reg = (uint16_t)(0x0004U);
    data_seg = 0x1EDCU;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(0x1EDCU, 0x0004U, (uint16_t)(acc));
    src_reg = (uint16_t)(mem_rd16(0x1EDCU, 0x0002U));
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)((src_reg) + (mem_rd16(0x86ECU, (uint16_t)(0x5e0))));
    dst_reg = (uint16_t)(0x0006U);
    data_seg = 0x1EDCU;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(0x1EDCU, 0x0006U, (uint16_t)(acc));
    acc = (uint16_t)(tmp_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x86ECU, (uint16_t)(0x5c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    acc = call_far_rom(0x86ECU, (uint16_t)(mem_rd16(0x86ECU, (uint16_t)(base_reg + 0x600))), acc, 0U);
    src_reg = (uint16_t)(0x006CU);
    ext_seg = 0x265EU;
    acc = (uint16_t)(mem_rd16(0x1EDCU, 0x0000U));
    if ((acc) != (mem_rd16(0x265EU, 0x006CU))) { goto L_0274; }
    acc = (uint16_t)(mem_rd16(0x1EDCU, 0x0002U));
    if ((acc) != (mem_rd16(0x265EU, 0x0084U))) { goto L_0274; }
    src_reg = (uint16_t)(mem_rd16(0x1EDCU, 0x0000U));
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)((src_reg) + (mem_rd16(0x86ECU, (uint16_t)(0x5e0))));
    ext_seg = (uint16_t)(mem_rd16(0x86ECU, (uint16_t)(0x5e2)));
    acc = (uint16_t)(mem_rd16(0x1EDCU, 0x0004U));
    if ((acc) != (mem_rd16(ext_seg, (uint16_t)(src_reg)))) { goto L_0274; }
    src_reg = (uint16_t)(mem_rd16(0x1EDCU, 0x0002U));
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)((src_reg) + (mem_rd16(0x86ECU, (uint16_t)(0x5e0))));
    acc = (uint16_t)(mem_rd16(0x1EDCU, 0x0006U));
    if ((acc) == (mem_rd16(ext_seg, (uint16_t)(src_reg)))) { goto L_027d; }
L_0274:;
    mem_wr16(0x315BU, 0x0000U, (uint16_t)(0x1U));
L_027d:;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((int16_t)(acc) <= (int16_t)(0x4EU)) { goto L_0291; }
    acc = (uint16_t)(0x7U);
    goto L_02a8;
L_0291:;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x86ECU, (uint16_t)(0x5c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0x86ECU, (uint16_t)(dst_reg + 0x60c))) & 0xFFU));
L_02a8:;
    mem_wr16(0x1EDCU, 0x0008U, (uint16_t)(acc));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((int16_t)(acc) <= (int16_t)(0x4EU)) { goto L_02c3; }
    acc = (uint16_t)(0x7U);
    goto L_02da;
L_02c3:;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x86ECU, (uint16_t)(0x5c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0x86ECU, (uint16_t)(dst_reg + 0x60c))) & 0xFFU));
L_02da:;
    mem_wr16(0x1EDCU, 0x000AU, (uint16_t)(acc));
    return;
}

/* ============================================================================
 * 86EC:02E7 (phys 0x871A7..0x8725D, size=183B)
 * UI notification & readout update: init_fields
 * ============================================================================ */
uint16_t ui_notify_init_fields(uint16_t win_id, uint16_t elem_id, uint16_t pos_x, uint16_t pos_y, uint16_t attr_val, uint16_t color_id, uint16_t flags, uint16_t aux_val)
{
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x86ECU, ext_seg = 0x86ECU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(win_id);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = (uint16_t)(elem_id);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(acc));
    acc = (uint16_t)(pos_x);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(acc));
    acc = (uint16_t)(pos_y);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(acc));
    acc = (uint16_t)(attr_val);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(acc));
    acc = (uint16_t)(color_id);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(acc));
    acc = (uint16_t)(flags);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(acc));
    acc = (uint16_t)(aux_val);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xe), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x1a)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x1c)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x12), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x1e)));
    acc = (uint16_t)((acc) | (mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x20))));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0343; }
    acc = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x1e)));
    data_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x20)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x14), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x16), (uint16_t)(data_reg));
L_0343:;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x22)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x24)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x26)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x28)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x2a)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x2c)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x2e)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x30)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xe), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x32)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x34)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x12), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x36)));
    acc = (uint16_t)((acc) | (mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x38))));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_039a; }
    acc = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x36)));
    data_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x38)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x14), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x16), (uint16_t)(data_reg));
L_039a:;
    return acc;
}

/* ============================================================================
 * 86EC:039E (phys 0x8725E..0x872B7, size=90B)
 * UI notification & readout update: eval
 * ============================================================================ */
uint16_t ui_notify_eval(uint16_t win_id, uint16_t elem_id, uint16_t pos_x)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, cnt_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x86ECU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)status;
    acc = (uint16_t)(mem_rd16(0x1EDCU, 0x0008U));
    if ((acc) != (0x4U)) { goto L_03b7; }
    acc = (uint16_t)(0x9F6U);
    goto L_03ba;
L_03b7:;
    acc = (uint16_t)(0x9F8U);
L_03ba:;
    data_reg = (uint16_t)(0x86ECU);
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(0x0008U);
    data_seg = 0x1EDCU;
    acc = (uint16_t)(0x4U);
    cnt_reg = (uint16_t)(pos_x);
    acc = (uint16_t)((uint16_t)((int16_t)(acc) >> (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    acc = (uint16_t)((acc) & (mem_rd16(0x1EDCU, 0x0008U)));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_03ea; }
    acc = rom_str_copy(4U, win_id, elem_id, slot_idx, data_reg);
    acc = (uint16_t)(0x1U);
    goto L_03f2;
L_03ea:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    acc = (uint16_t)((acc) - (acc));
L_03f2:;
    return acc;
}

/* ============================================================================
 * 86EC:03F8 (phys 0x872B8..0x87311, size=90B)
 * UI notification & readout update: eval
 * ============================================================================ */
uint16_t ui_notify_eval_2(uint16_t win_id, uint16_t elem_id, uint16_t pos_x)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, cnt_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x86ECU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)status;
    acc = (uint16_t)(mem_rd16(0x1EDCU, 0x000AU));
    if ((acc) != (0x4U)) { goto L_0411; }
    acc = (uint16_t)(0x9F6U);
    goto L_0414;
L_0411:;
    acc = (uint16_t)(0xA00U);
L_0414:;
    data_reg = (uint16_t)(0x86ECU);
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(0x000AU);
    data_seg = 0x1EDCU;
    acc = (uint16_t)(0x4U);
    cnt_reg = (uint16_t)(pos_x);
    acc = (uint16_t)((uint16_t)((int16_t)(acc) >> (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    acc = (uint16_t)((acc) & (mem_rd16(0x1EDCU, 0x000AU)));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0444; }
    acc = rom_str_copy(4U, win_id, elem_id, slot_idx, data_reg);
    acc = (uint16_t)(0x1U);
    goto L_044c;
L_0444:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    acc = (uint16_t)((acc) - (acc));
L_044c:;
    return acc;
}

/* ============================================================================
 * 86EC:0452 (phys 0x87312..0x8731B, size=10B)
 * UI notification & readout update: get_state
 * ============================================================================ */
uint16_t ui_notify_get_state(void)
{
    uint16_t acc = 0U;
    acc = rom_fatal_trap(0U);
    return acc;
}

/* ============================================================================
 * 86EC:0460 (phys 0x87320..0x87426, size=263B)
 * Executive command opcode 133 handler: UI notification & readout update (dispatch)
 * ============================================================================ */
uint16_t exec_cmd_133_ui_notify_dispatch(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x86ECU, ext_seg = 0x86ECU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_acc; (void)fp_tmp; (void)data_reg;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 6)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x86ECU, (uint16_t)(0x5f4))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x86ECU, (uint16_t)(0x5b6))));
    data_seg = (uint16_t)(mem_rd16(0x86ECU, (uint16_t)(0x5b8)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    slot_idx = (uint16_t)(acc);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x86ECU, (uint16_t)(0x5c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x86ECU, (uint16_t)(dst_reg + 0x60a)));
    if ((uint16_t)(acc) <= (uint16_t)(0x3U)) { goto L_0499; }
    goto L_0561;
L_0499:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0561;
    case 1U: goto L_052c;
    case 2U: goto L_0543;
    case 3U: goto L_04aa;
    default: break;
    }
L_04aa:;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    status = (uint16_t)(acc);
    acc = (uint16_t)((acc) + 1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(acc));
    if ((int16_t)(status) < (int16_t)(0x0U)) { goto L_04dc; }
    acc = (uint16_t)(msg_off);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_trace_state_get(status, 0x3U, acc, msg_seg);
    goto L_04e4;
L_04dc:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(0x0U));
L_04e4:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    if ((acc) != (0x1U)) { goto L_0519; }
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x86ECU, (uint16_t)(0x5fa))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x86ECU, (uint16_t)(0x5f6))));
    data_seg = (uint16_t)(mem_rd16(0x86ECU, (uint16_t)(0x5f8)));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x2a))) != (0x0U)) { goto L_0519; }
    acc = exec_cmd_013_trig_lvl_copy_buf(msg_off, msg_seg);
L_0514:;
    goto L_0561;
L_0519:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    acc = rom_fpu_check_exception(0U);
    acc = ui_menu_dispatch(0U);
    goto L_055e;
L_052c:;
    acc = (uint16_t)(slot_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x86ECU, (uint16_t)(0x5c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    acc = call_far_rom(0x86ECU, (uint16_t)(mem_rd16(0x86ECU, (uint16_t)(base_reg + 0x606))), acc, 0U);
    goto L_0514;
L_0543:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    acc = rom_fpu_check_exception(0U);
    acc = (uint16_t)(slot_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x86ECU, (uint16_t)(0x5c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    acc = call_far_rom(0x86ECU, (uint16_t)(mem_rd16(0x86ECU, (uint16_t)(base_reg + 0x606))), acc, 0U);
L_055e:;
L_0561:;
    return acc;
}

/* ============================================================================
 * 86EC:0567 (phys 0x87427..0x87454, size=46B)
 * UI notification & readout update: eval
 * ============================================================================ */
uint16_t ui_notify_eval_3(uint16_t win_id, uint16_t elem_id, uint16_t pos_x)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x86ECU;
    (void)win_id; (void)elem_id;
    if ((pos_x) != (0x0U)) { goto L_057e; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x31U));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 1), (uint8_t)(0x0U));
    goto L_0584;
L_057e:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
L_0584:;
    if ((pos_x) != (0x0U)) { goto L_058f; }
    acc = (uint16_t)(0x1U);
    goto L_0591;
L_058f:;
    acc = (uint16_t)((acc) - (acc));
L_0591:;
    return acc;
}

/* ============================================================================
 * 86EC:0595 (phys 0x87455..0x87470, size=28B)
 * UI notification & readout update: set_state
 * ============================================================================ */
uint16_t ui_notify_set_state(uint16_t win_id, uint16_t elem_id, uint16_t pos_x)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x86ECU;
    (void)win_id; (void)elem_id;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    if ((pos_x) != (0x0U)) { goto L_05ab; }
    acc = (uint16_t)(0x1U);
    goto L_05ad;
L_05ab:;
    acc = (uint16_t)((acc) - (acc));
L_05ad:;
    return acc;
}

/* ============================================================================
 * 878D:0000 (phys 0x878D0..0x87961, size=146B)
 * UI readout formatter & layout: process
 * ============================================================================ */
uint16_t ui_readout_process(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)status;
    status = (uint16_t)(0x0U);
    acc = param_meas_global_set(0U, 0x14U, frame_bp - 2, 0x1130U);
    acc = ui_notify_init_fields(0x1AU, 0x93U, 0xFU, 0x1U, mem_rd16(0x2685U, 0x0000U), 0x14U, 0x1U, 0x2U);
    return acc;
}

/* ============================================================================
 * 878D:0092 (phys 0x87962..0x879F3, size=146B)
 * UI readout formatter & layout: process
 * ============================================================================ */
uint16_t ui_readout_process_2(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)status;
    status = (uint16_t)(0x0U);
    acc = param_meas_global_set(0U, 0x14U, frame_bp - 2, 0x1130U);
    acc = ui_notify_init_fields(0x21U, 0x9AU, 0xFU, 0x25U, mem_rd16(0x2685U, 0x0000U), 0x14U, 0x3U, 0xBU);
    return acc;
}

/* ============================================================================
 * 878D:0124 (phys 0x879F4..0x87A85, size=146B)
 * UI readout formatter & layout: process
 * ============================================================================ */
uint16_t ui_readout_process_3(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)status;
    status = (uint16_t)(0x0U);
    acc = param_meas_global_set(0U, 0x14U, frame_bp - 2, 0x1130U);
    acc = ui_notify_init_fields(0x1EU, 0x96U, 0xFU, 0x29U, mem_rd16(0x2685U, 0x0000U), 0x14U, 0x2U, 0xBU);
    return acc;
}

/* ============================================================================
 * 878D:01B6 (phys 0x87A86..0x87ACD, size=72B)
 * UI readout formatter & layout: eval
 * ============================================================================ */
uint16_t ui_readout_eval(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx)
{
    uint16_t cur_val = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x878DU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)status;
    dst_reg = (uint16_t)(slot_idx);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(mem_rd16(0x878DU, (uint16_t)(dst_reg + 0x92a)));
    data_reg = (uint16_t)(mem_rd16(0x878DU, (uint16_t)(dst_reg + 0x92c)));
    cur_val = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = (uint16_t)((acc) | (data_reg));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_01f0; }
    acc = rom_str_copy(4U, meas_id, chan_id, cur_val, data_reg);
    acc = (uint16_t)(0x1U);
    goto L_01f8;
L_01f0:;
    acc = (uint16_t)((acc) - (acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)((uint8_t)(acc & 0xFFU)));
L_01f8:;
    return acc;
}

/* ============================================================================
 * 878D:01FE (phys 0x87ACE..0x87B80, size=179B)
 * UI readout formatter & layout: coord
 * ============================================================================ */
uint16_t ui_readout_coord(void)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)slot_idx;
    slot_idx = (uint16_t)(0x0U);
    acc = param_meas_global_set(0U, 0x14U, frame_bp - 4, 0x1130U);
    acc = param_meas_desc_get(mem_rd16(0x2685U, 0x0000U), 0x11U, frame_bp - 2, 0x1130U);
    if ((status) != (0x1U)) { goto L_0244; }
    acc = ui_readout_process_5();
    goto L_02ab;
L_0244:;
    acc = ui_notify_init_fields(0x1DU, 0x97U, 0xFU, 0x28U, mem_rd16(0x2685U, 0x0000U), 0x14U, 0x2U, 0xBU);
L_02ab:;
    return acc;
}

/* ============================================================================
 * 878D:02B1 (phys 0x87B81..0x87C12, size=146B)
 * UI readout formatter & layout: process
 * ============================================================================ */
uint16_t ui_readout_process_4(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)status;
    status = (uint16_t)(0x0U);
    acc = param_meas_global_set(0U, 0x14U, frame_bp - 2, 0x1130U);
    acc = ui_notify_init_fields(0x20U, 0x99U, 0xFU, 0x2AU, mem_rd16(0x2685U, 0x0000U), 0x14U, 0x2U, 0xBU);
    return acc;
}

/* ============================================================================
 * 878D:0343 (phys 0x87C13..0x87CA4, size=146B)
 * UI readout formatter & layout: process
 * ============================================================================ */
uint16_t ui_readout_process_5(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)status;
    status = (uint16_t)(0x0U);
    acc = param_meas_global_set(0U, 0x14U, frame_bp - 2, 0x1130U);
    acc = ui_notify_init_fields(0x1DU, 0x97U, 0xFU, 0x28U, mem_rd16(0x2685U, 0x0000U), 0x14U, 0x2U, 0xBU);
    return acc;
}

/* ============================================================================
 * 878D:03D5 (phys 0x87CA5..0x87D30, size=140B)
 * UI readout formatter & layout: process
 * ============================================================================ */
uint16_t ui_readout_process_6(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)status;
    status = (uint16_t)(0x0U);
    acc = param_meas_global_set(0U, 0x14U, frame_bp - 2, 0x1130U);
    acc = ui_notify_init_fields(0x3DU, 0x127U, acc, 0xFU, mem_rd16(0x2685U, 0x0000U), 0x14U, 0x5U, 0x9U);
    return acc;
}

/* ============================================================================
 * 878D:0461 (phys 0x87D31..0x87DBF, size=143B)
 * UI readout formatter & layout: process
 * ============================================================================ */
uint16_t ui_readout_process_7(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)status;
    status = (uint16_t)(0x0U);
    acc = param_meas_global_set(0U, 0x14U, frame_bp - 2, 0x1130U);
    acc = ui_notify_init_fields(0x3EU, 0x134U, 0x10U, 0x3U, 0U, 0x14U, 0x6U, 0x9U);
    return acc;
}

/* ============================================================================
 * 878D:04F0 (phys 0x87DC0..0x87E51, size=146B)
 * UI readout formatter & layout: process
 * ============================================================================ */
uint16_t ui_readout_process_8(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)status;
    status = (uint16_t)(0x0U);
    acc = param_meas_global_set(0U, 0x14U, frame_bp - 2, 0x1130U);
    acc = ui_notify_init_fields(0x3FU, 0x97U, 0xFU, 0x28U, mem_rd16(0x2685U, 0x0000U), 0x14U, 0x2U, 0xBU);
    return acc;
}

/* ============================================================================
 * 878D:0582 (phys 0x87E52..0x87EE3, size=146B)
 * UI readout formatter & layout: process
 * ============================================================================ */
uint16_t ui_readout_process_9(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)status;
    status = (uint16_t)(0x1U);
    acc = param_meas_global_set(0U, 0x14U, frame_bp - 2, 0x1130U);
    acc = ui_notify_init_fields(0x40U, 0x13AU, 0xFU, 0x18U, mem_rd16(0x2685U, 0x0000U), 0x14U, 0x1U, 0x2U);
    return acc;
}

/* ============================================================================
 * 878D:0614 (phys 0x87EE4..0x87F75, size=146B)
 * UI readout formatter & layout: process
 * ============================================================================ */
uint16_t ui_readout_process_10(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)status;
    status = (uint16_t)(0x1U);
    acc = param_meas_global_set(0U, 0x14U, frame_bp - 2, 0x1130U);
    acc = ui_notify_init_fields(0x43U, 0x13CU, 0xFU, 0x2BU, mem_rd16(0x2685U, 0x0000U), 0x14U, 0x3U, 0xBU);
    return acc;
}

/* ============================================================================
 * 878D:06A6 (phys 0x87F76..0x88007, size=146B)
 * UI readout formatter & layout: process
 * ============================================================================ */
uint16_t ui_readout_process_11(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)status;
    status = (uint16_t)(0x1U);
    acc = param_meas_global_set(0U, 0x14U, frame_bp - 2, 0x1130U);
    acc = ui_notify_init_fields(0x42U, 0x140U, 0xFU, 0x2DU, mem_rd16(0x2685U, 0x0000U), 0x14U, 0x2U, 0xBU);
    return acc;
}

/* ============================================================================
 * 878D:0738 (phys 0x88008..0x88099, size=146B)
 * UI readout formatter & layout: process
 * ============================================================================ */
uint16_t ui_readout_process_12(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)status;
    status = (uint16_t)(0x1U);
    acc = param_meas_global_set(0U, 0x14U, frame_bp - 2, 0x1130U);
    acc = ui_notify_init_fields(0x45U, 0x140U, 0xFU, 0x2DU, mem_rd16(0x2685U, 0x0000U), 0x14U, 0x2U, 0xBU);
    return acc;
}

/* ============================================================================
 * 878D:07CA (phys 0x8809A..0x8812B, size=146B)
 * UI readout formatter & layout: process
 * ============================================================================ */
uint16_t ui_readout_process_13(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)status;
    status = (uint16_t)(0x1U);
    acc = param_meas_global_set(0U, 0x14U, frame_bp - 2, 0x1130U);
    acc = ui_notify_init_fields(0x46U, 0x13FU, 0xFU, 0x1FU, mem_rd16(0x2685U, 0x0000U), 0x14U, 0x5U, 0x9U);
    return acc;
}

/* ============================================================================
 * 878D:085C (phys 0x8812C..0x881D0, size=165B)
 * UI readout formatter & layout: process
 * ============================================================================ */
uint16_t ui_readout_process_14(void)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)slot_idx;
    slot_idx = (uint16_t)(0x0U);
    acc = param_meas_global_set(0U, 0x14U, frame_bp - 4, 0x1130U);
    acc = param_meas_global_get(0U, 0x4U, frame_bp - 2, 0x1130U);
    if ((status) == (0xFFFFU)) { goto L_08fb; }
    acc = ui_notify_init_fields(0x23U, 0x9CU, 0xDU, 0x1U, status, 0x14U, 0x7U, 0x2U);
L_08fb:;
    return acc;
}

/* ============================================================================
 * 8821:0000 (phys 0x88210..0x88410, size=513B)
 * UI menu & softkey state: update_param
 * ============================================================================ */
uint16_t ui_menu_update_param(void)
{
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8821U, ext_seg = 0x8821U;
    (void)limit_val; (void)data_reg;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    slot_idx = (uint16_t)(acc);
    inst_state_end_batch();
    if ((slot_idx) == (0xFFFFU)) { goto L_0037; }
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x5U, 0x1U, slot_idx, frame_bp - 2); /* param_db_get */
    goto L_003c;
L_0037:;
    status = (uint16_t)(0x0U);
L_003c:;
    if ((status) != (0x1U)) { goto L_00a7; }
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x5U, 0x28U, slot_idx, frame_bp - 6); /* param_db_get */
    acc = call_bank1_api(0xAAE8U, 0x0040U, 0x5U, 0x1EU, slot_idx, frame_bp - 6); /* param_db_set */
    mem_wr16(0x265EU, 0x00A8U, (uint16_t)(0x5U));
    mem_wr16(0x265EU, 0x00A4U, (uint16_t)(0x2U));
    acc = ui_menu_query_param_2(status);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x3U));
    goto L_01fb;
L_00a7:;
    if ((slot_idx) != (0xFFFFU)) { goto L_00b0; }
    goto L_0145;
L_00b0:;
    acc = (uint16_t)(slot_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8821U, (uint16_t)(0xcfe))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x8821U, (uint16_t)(0xcfa))));
    data_seg = (uint16_t)(mem_rd16(0x8821U, (uint16_t)(0xcfc)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x2a)));
    if ((acc) != (0x1U)) { goto L_0145; }
    mem_wr16(0x265EU, 0x00A8U, (uint16_t)(0x4U));
    mem_wr16(0x265EU, 0x00A4U, (uint16_t)(0x1U));
    acc = (uint16_t)(0x80U);
L_0135:;
    acc = ui_notify_init_fields(0x2U, acc, 0U, 0U, 0U, 0U, 0U, 0U);
    goto L_01fb;
L_0145:;
    mem_wr16(0x265EU, 0x00A8U, (uint16_t)(0x3U));
    mem_wr16(0x265EU, 0x00A4U, (uint16_t)(0x0U));
    if ((slot_idx) == (0xFFFFU)) { goto L_018c; }
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0xAU, 0x4U, slot_idx, frame_bp - 0xa); /* param_db_get */
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0xAU, 0x3U, slot_idx, frame_bp - 8); /* param_db_get */
    goto L_0196;
L_018c:;
    limit_val = (uint16_t)(0x0U);
    tmp_val = (uint16_t)(0x0U);
L_0196:;
    if ((tmp_val) != (0x0U)) { goto L_01f6; }
    acc = (uint16_t)((acc) - (acc));
    goto L_0135;
L_01f6:;
    acc = ui_menu_coord();
L_01fb:;
    return acc;
}

/* ============================================================================
 * 8821:0201 (phys 0x88411..0x88529, size=281B)
 * UI menu & softkey state: coord
 * ============================================================================ */
uint16_t ui_menu_coord(void)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    mem_wr16(0x265EU, 0x00A8U, (uint16_t)(0x3U));
    mem_wr16(0x265EU, 0x00A4U, (uint16_t)(0x0U));
    acc = param_cursor_cfg_get(mem_rd16(0x3C00U, 0x0158U), 0x10U, frame_bp - 6, 0x1130U);
    acc = param_scale_engine_get(cur_val, 0x2U, frame_bp - 2, 0x1130U);
    acc = param_scale_engine_get(cur_val, 0x7U, frame_bp - 4, 0x1130U);
    acc = param_trace_state_get(mem_rd16(0x3C00U, 0x0158U), 0x3U, frame_bp - 8, 0x1130U);
    if ((status) != (0x0U)) { goto L_02ae; }
    if ((slot_idx) != (0x0U)) { goto L_02ae; }
    acc = (uint16_t)(0x3AU);
    goto L_02db;
L_02ae:;
L_02db:;
    acc = ui_notify_init_fields(0x2U, 0U, 0x1FU, 0x5U, tmp_val, 0x1EU, 0x1U, 0x7U);
    return acc;
}

/* ============================================================================
 * 8821:031A (phys 0x8852A..0x88654, size=299B)
 * UI menu & softkey state: query_param (80287 FPU)
 * ============================================================================ */
uint16_t ui_menu_query_param(uint16_t win_id)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t rec_off = 0U;
    uint16_t slot_idx = 0U;
    uint16_t step_cnt = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8821U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_val; (void)slot_idx; (void)fp_acc; (void)fp_tmp; (void)data_reg;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    limit_val = (uint16_t)(acc);
    acc = ui_timer_query_param(limit_val, 0x1U, frame_bp - 0x26, 0x1130U, frame_bp - 0x28, 0x1130U, frame_bp - 0x2a, 0x1130U);
    fp_acc = (double)(int16_t)(win_id);
    fp_val = ((double)(int16_t)(win_id));
    if ((step_cnt) != (0x0U)) { goto L_036a; }
    cur_val = (uint16_t)(0x0U);
L_035d:;
    acc = exec_cmd_001_trig_step_copy_buf(frame_bp - 0x22, 0x1130U);
    goto L_043c;
L_036a:;
    if ((attr_val) != (0x1U)) { goto L_03e2; }
    acc = (uint16_t)(flags);
    if ((acc) == (0xFFFDU)) { goto L_03cf; }
    if ((acc) == (0xFFFFU)) { goto L_03cf; }
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x8U, 0x2U, flags, frame_bp - 0x2c); /* param_db_get */
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0U, 0x1U, rec_off, frame_bp - 0xa); /* param_db_get */
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0U, 0x2U, rec_off, frame_bp - 0x16); /* param_db_get */
    acc = exec_cmd_031_readout_pos_fpu_compare(frame_bp - 0x22, 0x1130U);
    goto L_043c;
L_03cf:;
    acc = (uint16_t)(limit_val);
    acc = (uint16_t)((acc) + 1U);
    cur_val = (uint16_t)(acc);
    acc = exec_cmd_340_tbc_cmd_get_state(frame_bp - 0x22, 0x1130U);
    goto L_043c;
L_03e2:;
    acc = (uint16_t)(limit_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8821U, (uint16_t)(0xcfe))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x8821U, (uint16_t)(0xcfa))));
    data_seg = (uint16_t)(mem_rd16(0x8821U, (uint16_t)(0xcfc)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x2a)));
    if ((acc) != (0x1U)) { goto L_0411; }
    acc = (uint16_t)(limit_val);
    acc = (uint16_t)((acc) + 1U);
    slot_idx = (uint16_t)(acc);
    acc = exec_cmd_127_trig_mode_fpu_calc(frame_bp - 0x22, 0x1130U);
    goto L_043c;
L_0411:;
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0xAU, 0x3U, limit_val, frame_bp - 0x1c); /* param_db_get */
    if ((cur_val) != (0x0U)) { goto L_0432; }
    goto L_035d;
L_0432:;
    acc = exec_cmd_012_trig_step_copy_buf(frame_bp - 0x22, 0x1130U);
L_043c:;
    return acc;
}

/* ============================================================================
 * 8821:0445 (phys 0x88655..0x887EE, size=410B)
 * UI menu & softkey state: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t ui_menu_dispatch(uint16_t win_id)
{
    uint16_t attr_val = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8821U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)cur_val; (void)fp_val; (void)limit_val; (void)slot_idx; (void)tmp_val; (void)fp_acc; (void)fp_tmp; (void)data_reg;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    attr_val = (uint16_t)(acc);
    acc = ui_timer_query_param(attr_val, 0x1U, frame_bp - 0x26, 0x1130U, frame_bp - 0x28, 0x1130U, frame_bp - 0x2a, 0x1130U);
    if ((flags) != (0x0U)) { goto L_048b; }
    fp_acc = (double)(int16_t)(win_id);
    fp_val = ((double)(int16_t)(win_id));
    tmp_val = (uint16_t)(0x0U);
    goto L_05cc;
L_048b:;
    if ((rec_off) == (0x1U)) { goto L_0494; }
    goto L_0525;
L_0494:;
    acc = (uint16_t)(rec_seg);
    acc = (uint16_t)((acc) + (0x3U));
    if ((uint16_t)(acc) > (uint16_t)(0x2U)) { goto L_04ca; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_05d9;
    case 1U: goto L_05d9;
    case 2U: goto L_04ae;
    default: break;
    }
L_04ae:;
    fp_acc = (double)(int16_t)(win_id);
    fp_val = ((double)(int16_t)(win_id));
    acc = (uint16_t)(attr_val);
    acc = (uint16_t)((acc) + 1U);
    limit_val = (uint16_t)(acc);
    acc = exec_cmd_339_cal_verify_get_state(frame_bp - 0x22, 0x1130U);
    goto L_05d6;
L_04ca:;
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x8U, 0x2U, rec_seg, frame_bp - 0x2c); /* param_db_get */
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0U, 0x1U, chan_idx, frame_bp - 0xa); /* param_db_get */
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0U, 0x2U, chan_idx, frame_bp - 0x16); /* param_db_get */
    fp_acc = (double)(int16_t)(win_id);
    fp_val = ((double)(int16_t)(win_id));
    acc = exec_cmd_033_readout_volt_copy_buf(frame_bp - 0x22, 0x1130U);
    goto L_05d6;
L_0525:;
    acc = (uint16_t)(attr_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8821U, (uint16_t)(0xcfe))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x8821U, (uint16_t)(0xcfa))));
    data_seg = (uint16_t)(mem_rd16(0x8821U, (uint16_t)(0xcfc)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x2a)));
    if ((acc) != (0x1U)) { goto L_05ac; }
    fp_acc = (double)(int16_t)(mem_rd16(0x8821U, (uint16_t)(0xd14)));
    fp_scale = ((double)(int16_t)(mem_rd16(0x8821U, (uint16_t)(0xd14))));
    fp_acc = (double)(int16_t)(win_id);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F8B7_0000(0U);
    cmp_lhs = (((double)(int16_t)(win_id)) < (fp_scale)) ? 0U : ((((double)(int16_t)(win_id)) > (fp_scale)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_0585; }
    fp_acc = 0.0;
    cmp_lhs = ((0.0) < ((double)(int16_t)(win_id))) ? 0U : (((0.0) > ((double)(int16_t)(win_id))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_057d; }
    fp_acc = (double)(int16_t)(mem_rd16(0x8821U, (uint16_t)(0xd16)));
    goto L_0589;
L_057d:;
    fp_acc = (double)(int16_t)(mem_rd16(0x8821U, (uint16_t)(0xd14)));
    goto L_0589;
L_0585:;
    fp_acc = (double)(int16_t)(win_id);
L_0589:;
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(attr_val);
    acc = (uint16_t)((acc) + 1U);
    slot_idx = (uint16_t)(acc);
    acc = exec_cmd_129_trig_mode_process(frame_bp - 0x22, 0x1130U);
    goto L_05d6;
L_05ac:;
    fp_acc = (double)(int16_t)(win_id);
    fp_val = ((double)(int16_t)(win_id));
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0xAU, 0x4U, attr_val, frame_bp - 0x1a); /* param_db_get */
L_05cc:;
    acc = exec_cmd_002_trig_lvl_copy_buf(frame_bp - 0x22, 0x1130U);
L_05d6:;
L_05d9:;
    return acc;
}

/* ============================================================================
 * 8821:05DF (phys 0x887EF..0x8885F, size=113B)
 * UI menu & softkey state: process
 * ============================================================================ */
uint16_t ui_menu_process(void)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U;
    (void)src_reg; (void)dst_reg; (void)frame_bp;
    acc = ui_notify_init_fields(0x4U, 0x15U, 0x22U, 0x4U, 0U, 0x22U, 0U, 0xEU);
    frame_bp = (uint16_t)(0xFU);
    dst_reg = (uint16_t)(0x1U);
    src_reg = (uint16_t)(mem_rd16(0x8821U, (uint16_t)(0xd18)));
    return acc;
}

/* ============================================================================
 * 8821:0650 (phys 0x88860..0x88882, size=35B)
 * UI menu & softkey state: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t ui_menu_fpu_calc(uint16_t wfm_id)
{
    double fp_val = 0.0;
    uint16_t acc = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_val; (void)fp_acc; (void)fp_tmp;
    fp_acc = (double)(int16_t)(wfm_id);
    fp_val = ((double)(int16_t)(wfm_id));
    acc = exec_cmd_020_disp_region_apply_param(frame_bp - 0x22, 0x1130U);
    return acc;
}

/* ============================================================================
 * 8821:0673 (phys 0x88883..0x888E2, size=96B)
 * UI menu & softkey state: update_param
 * ============================================================================ */
uint16_t ui_menu_update_param_2(uint16_t win_id)
{
    uint16_t slot_idx = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    slot_idx = (uint16_t)(acc);
    if ((slot_idx) != (0xFFFFU)) { goto L_0692; }
    acc = ui_menu_update_param();
    goto L_06cd;
L_0692:;
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x5U, 0x29U, slot_idx, frame_bp - 2); /* param_db_get */
    acc = call_bank1_api(0xAAE8U, 0x0040U, 0x5U, 0x1EU, slot_idx, frame_bp - 2); /* param_db_set */
    acc = ui_menu_query_param_2(win_id);
L_06cd:;
    return acc;
}

/* ============================================================================
 * 8821:06D3 (phys 0x888E3..0x888FB, size=25B)
 * UI menu & softkey state: get_state
 * ============================================================================ */
uint16_t ui_menu_get_state(uint16_t win_id, uint16_t elem_id, uint16_t pos_x)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8821U;
    (void)win_id; (void)elem_id;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    dst_reg = (uint16_t)(pos_x);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(mem_rd16(0x8821U, (uint16_t)(dst_reg + 0xd48)));
    return acc;
}

/* ============================================================================
 * 8821:06EC (phys 0x888FC..0x88BB8, size=701B)
 * UI menu & softkey state: query_param
 * ============================================================================ */
uint16_t ui_menu_query_param_2(uint16_t win_id)
{
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    status = (uint16_t)(acc);
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x5U, 0x1EU, status, frame_bp - 4); /* param_db_get */
    acc = (uint16_t)(slot_idx);
    if ((acc) != (0xFFFDU)) { goto L_0721; }
    goto L_0930;
L_0721:;
    if ((acc) != (0xFFFFU)) { goto L_0729; }
    goto L_086c;
L_0729:;
    mem_wr16(0x265EU, 0x00A0U, (uint16_t)(0x9U));
    mem_wr16(0x265EU, 0x009CU, (uint16_t)(0x7U));
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x5U, 0x1EU, status, frame_bp - 8); /* param_db_get */
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x8U, 0x2U, tmp_val, frame_bp - 0xa); /* param_db_get */
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0U, 0x3U, limit_val, frame_bp - 6); /* param_db_get */
    acc = trig_hw_process_3(status);
    mem_wr16(0x1EDEU, 0x0000U, (uint16_t)(acc));
    if ((mem_rd16(0x1EDEU, 0x0000U)) == (0x0U)) { goto L_07a1; }
    goto L_07ab;
L_07a1:;
L_07ab:;
    if ((mem_rd16(0x1EDEU, 0x0000U)) == (0x0U)) { goto L_07bd; }
    acc = (uint16_t)(0x1BU);
    goto L_07c0;
L_07bd:;
    acc = (uint16_t)(0x15U);
L_07c0:;
    if ((mem_rd16(0x1EDEU, 0x0000U)) == (0x0U)) { goto L_07d0; }
    acc = (uint16_t)(0x1AU);
    goto L_07d3;
L_07d0:;
    acc = (uint16_t)(0x14U);
L_07d3:;
    if ((mem_rd16(0x1EDEU, 0x0000U)) == (0x0U)) { goto L_07ed; }
    acc = (uint16_t)(0x17U);
    goto L_07ef;
L_07ed:;
    acc = (uint16_t)((acc) - (acc));
L_07ef:;
    if ((mem_rd16(0x1EDEU, 0x0000U)) == (0x0U)) { goto L_0812; }
    goto L_081c;
L_0812:;
L_081c:;
    if ((mem_rd16(0x1EDEU, 0x0000U)) == (0x0U)) { goto L_082e; }
    acc = (uint16_t)(0x19U);
    goto L_0831;
L_082e:;
    acc = (uint16_t)(0x13U);
L_0831:;
    if ((mem_rd16(0x1EDEU, 0x0000U)) == (0x0U)) { goto L_0841; }
    acc = (uint16_t)(0x18U);
    goto L_0844;
L_0841:;
    acc = (uint16_t)(0x12U);
L_0844:;
    if ((mem_rd16(0x1EDEU, 0x0000U)) == (0x0U)) { goto L_085e; }
    acc = (uint16_t)(0x16U);
    goto L_0861;
L_085e:;
    acc = (uint16_t)(0x1U);
L_0861:;
    acc = (uint16_t)(0x1EU);
    goto L_0997;
L_086c:;
    mem_wr16(0x265EU, 0x00A0U, (uint16_t)(0x8U));
    mem_wr16(0x265EU, 0x009CU, (uint16_t)(0x6U));
    if ((win_id) == (0x1U)) { goto L_08d9; }
L_08d2:;
    acc = (uint16_t)(0x1AU);
    goto L_0997;
L_08d9:;
    acc = (uint16_t)(0x5U);
    goto L_08d2;
L_0930:;
    mem_wr16(0x265EU, 0x00A0U, (uint16_t)(0xAU));
    mem_wr16(0x265EU, 0x009CU, (uint16_t)(0xAU));
    acc = (uint16_t)(0x68U);
L_0997:;
    acc = ui_notify_init_fields(0U, acc, 0U, 0U, 0U, 0U, 0U, 0U);
    return acc;
}

/* ============================================================================
 * 8821:09A9 (phys 0x88BB9..0x88CB1, size=249B)
 * UI menu & softkey state: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t ui_menu_dispatch_2(uint16_t win_id)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)cur_val; (void)fp_val; (void)tmp_val; (void)fp_acc; (void)fp_tmp;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    status = (uint16_t)(acc);
    fp_acc = (double)(int16_t)(win_id);
    fp_val = ((double)(int16_t)(win_id));
    acc = (uint16_t)(mem_rd16(0x265EU, 0x009CU));
    acc = (uint16_t)((acc) - (0x6U));
    if ((uint16_t)(acc) <= (uint16_t)(0x4U)) { goto L_09d5; }
    goto L_0a9c;
L_09d5:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_09e8;
    case 1U: goto L_09fc;
    case 2U: goto L_0a9c;
    case 3U: goto L_0a9c;
    case 4U: goto L_0a88;
    default: break;
    }
L_09e8:;
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) + 1U);
    tmp_val = (uint16_t)(acc);
    acc = exec_cmd_027_tbc_cmd_get_state(frame_bp - 0x24, 0x1130U);
    goto L_0a99;
L_09fc:;
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x5U, 0x1EU, status, frame_bp - 0x26); /* param_db_get */
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x8U, 0x2U, step_cnt, frame_bp - 0x28); /* param_db_get */
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0U, 0x1U, attr_val, frame_bp - 0xc); /* param_db_get */
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0U, 0x2U, attr_val, frame_bp - 0x18); /* param_db_get */
    if ((mem_rd16(0x1EDEU, 0x0000U)) == (0x0U)) { goto L_0a7c; }
    fp_acc = (double)(int16_t)(win_id);
    acc = rom_fpu_check_exception(1U, status);
    acc = cal_scale_fpu_calc(0U, 0U, 0U, 0U, 0U);
    fp_val = ((double)(int16_t)(win_id));
L_0a7c:;
    acc = exec_cmd_031_readout_pos_fpu_compare(frame_bp - 0x24, 0x1130U);
    goto L_0a99;
L_0a88:;
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) + 1U);
    cur_val = (uint16_t)(acc);
    acc = exec_cmd_180_cal_verify_fpu_scale(frame_bp - 0x24, 0x1130U);
L_0a99:;
L_0a9c:;
    return acc;
}

/* ============================================================================
 * 8821:0AA2 (phys 0x88CB2..0x88DA7, size=246B)
 * UI menu & softkey state: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t ui_menu_dispatch_3(uint16_t win_id)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)cur_val; (void)fp_val; (void)tmp_val; (void)fp_acc; (void)fp_tmp;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    status = (uint16_t)(acc);
    fp_acc = (double)(int16_t)(win_id);
    fp_val = ((double)(int16_t)(win_id));
    acc = (uint16_t)(mem_rd16(0x265EU, 0x00A0U));
    acc = (uint16_t)((acc) - (0x8U));
    if ((uint16_t)(acc) <= (uint16_t)(0x2U)) { goto L_0acf; }
    goto L_0b92;
L_0acf:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0ade;
    case 1U: goto L_0af2;
    case 2U: goto L_0b7e;
    default: break;
    }
L_0ade:;
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) + 1U);
    tmp_val = (uint16_t)(acc);
    acc = exec_cmd_029_cal_verify_get_state(frame_bp - 0x24, 0x1130U);
    goto L_0b8f;
L_0af2:;
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x5U, 0x1EU, status, frame_bp - 0x26); /* param_db_get */
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x8U, 0x2U, step_cnt, frame_bp - 0x28); /* param_db_get */
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0U, 0x1U, attr_val, frame_bp - 0xc); /* param_db_get */
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0U, 0x2U, attr_val, frame_bp - 0x18); /* param_db_get */
    if ((mem_rd16(0x1EDEU, 0x0000U)) == (0x0U)) { goto L_0b72; }
    fp_acc = (double)(int16_t)(win_id);
    acc = rom_fpu_check_exception(1U, status);
    acc = cal_scale_fpu_scale_9(0U, 0U, 0U, 0U, 0U);
    fp_val = ((double)(int16_t)(win_id));
L_0b72:;
    acc = exec_cmd_033_readout_volt_copy_buf(frame_bp - 0x24, 0x1130U);
    goto L_0b8f;
L_0b7e:;
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) + 1U);
    cur_val = (uint16_t)(acc);
    acc = exec_cmd_180_cal_verify_fpu_scale(frame_bp - 0x24, 0x1130U);
L_0b8f:;
L_0b92:;
    return acc;
}

/* ============================================================================
 * 8821:0B98 (phys 0x88DA8..0x88E16, size=111B)
 * UI menu & softkey state: process
 * ============================================================================ */
uint16_t ui_menu_process_2(void)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U;
    (void)src_reg; (void)dst_reg; (void)frame_bp;
    acc = ui_notify_init_fields(0x26U, 0x13U, 0x1FU, acc, 0U, 0x1EU, 0U, 0x2U);
    frame_bp = (uint16_t)(0x3U);
    dst_reg = (uint16_t)(0x2U);
    src_reg = (uint16_t)(mem_rd16(0x8821U, (uint16_t)(0xd3c)));
    return acc;
}

/* ============================================================================
 * 8821:0C07 (phys 0x88E17..0x88E76, size=96B)
 * UI menu & softkey state: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t ui_menu_fpu_calc_2(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8821U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_acc; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    acc = rom_fpu_check_exception(1U, acc);
    acc = rom_fpu_round_to_int16(0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(acc));
    acc = param_trace_state_get(mem_rd16(0x3C00U, 0x0158U), 0x3U, frame_bp - 2, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 6))) != (0x0U)) { goto L_0c53; }
    acc = exec_cmd_017_trig_sync_coord(dst_reg, buf_off);
    goto L_0c5e;
L_0c53:;
    acc = exec_cmd_018_trig_sync_coord(wfm_id, buf_off);
L_0c5e:;
    return acc;
}

/* ============================================================================
 * 8821:0C67 (phys 0x88E77..0x88EF8, size=130B)
 * UI menu & softkey state: process
 * ============================================================================ */
uint16_t ui_menu_process_3(void)
{
    uint16_t acc = 0U;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    if ((acc) != (0xFFFFU)) { goto L_0c7f; }
    acc = ui_menu_update_param();
    goto L_0ce5;
L_0c7f:;
    acc = ui_notify_init_fields(0x5U, 0x52U, 0x1CU, 0x1FU, 0U, 0x1CU, 0U, 0x20U);
L_0ce5:;
    return acc;
}

/* ============================================================================
 * 88F6:0000 (phys 0x88F60..0x88F86, size=39B)
 * UI front-panel indicator manager: eval
 * ============================================================================ */
uint16_t ui_panel_eval(uint16_t win_id)
{
    uint16_t acc = 0U;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0144U));
    if ((acc) != (0x1U)) { goto L_0015; }
    acc = (uint16_t)((acc) - (acc));
    goto L_0023;
L_0015:;
    if ((win_id) != (0x1U)) { goto L_0020; }
    acc = (uint16_t)(0x2U);
    goto L_0023;
L_0020:;
    acc = (uint16_t)(0x1U);
L_0023:;
    return acc;
}

/* ============================================================================
 * 88F6:0027 (phys 0x88F87..0x89122, size=412B)
 * UI front-panel indicator manager: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t ui_panel_fpu_scale(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t rec_off = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x88F6U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)flags; (void)rec_off; (void)fp_tmp;
    acc = param_inst_master_get(0U, 0xBU, frame_bp - 0x1a, 0x1130U);
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x88F6U, (uint16_t)(0x1350))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x88F6U, (uint16_t)(0x134c))));
    data_seg = (uint16_t)(mem_rd16(0x88F6U, (uint16_t)(0x134e)));
    src_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((buf_off) != (0x0U)) { goto L_007b; }
    acc = param_trace_desc_get(src_reg, 0x4U, frame_bp - 0x14, 0x1130U);
    acc = (uint16_t)(0x6U);
    goto L_0095;
L_007b:;
    acc = param_trace_desc_get(src_reg, 0x16U, frame_bp - 0x14, 0x1130U);
    acc = (uint16_t)(0x17U);
L_0095:;
    acc = param_trace_desc_get(src_reg, acc, 0U, 0U);
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) * mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x1352))));
    fp_offset = (fp_acc);
    fp_acc = (double)(int16_t)(slot_idx);
    fp_acc = ((double)(int16_t)(slot_idx) - fp_offset);
    fp_val = (fp_acc);
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) * mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x1352))));
    fp_offset = (fp_acc);
    fp_acc = (double)(int16_t)(slot_idx);
    fp_acc = ((double)(int16_t)(slot_idx) + fp_offset);
    fp_scale = (fp_acc);
    if ((buf_off) == (0x0U)) { goto L_00dc; }
    goto L_016d;
L_00dc:;
    acc = ui_panel_eval(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x88F6U, (uint16_t)(0x135a))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (0x1496U));
    data_reg = (uint16_t)(0x88F6U);
    rec_off = (uint16_t)(acc);
    flags = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x28)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x28) + 2U));
    fp_acc = (double)(int16_t)(status);
    acc = rom_fpu_check_exception(4U, mem_rd16(data_seg, (uint16_t)(dst_reg)), mem_rd16(data_seg, (uint16_t)(dst_reg + 6)), frame_bp - 0x20, 0x1130U);
    acc = ui_panel_ipc_send_5(src_reg, 0U, 0U, 0U, 0U, 0U, 0U, 0U);
    tmp_val = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x28)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x28) + 2U));
    fp_acc = fp_scale;
    acc = rom_fpu_check_exception(4U, mem_rd16(data_seg, (uint16_t)(dst_reg + 2)), mem_rd16(data_seg, (uint16_t)(dst_reg + 4)), mem_rd16(data_seg, (uint16_t)(dst_reg + 8)), mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)));
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(2U, step_cnt, limit_val);
    acc = ui_panel_ipc_send_4(src_reg, tmp_val, 0U, 0U, 0U, 0U, 0U);
    if ((src_reg) != (cur_val)) { goto L_01b8; }
    fp_acc = fp_scale;
    acc = rom_fpu_check_exception(0U);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = ui_panel_ipc_send_8(0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U);
    goto L_01b8;
L_016d:;
    fp_acc = (double)(int16_t)(status);
    acc = rom_fpu_check_exception(4U, src_reg, wfm_id, frame_bp - 0x20, 0x1130U);
    acc = ui_panel_ipc_send_6(frame_bp - 0x24, 0x1130U, 0U, 0U, 0U, 0U, 0U, 0U);
    tmp_val = (uint16_t)(acc);
    fp_acc = fp_scale;
    acc = rom_fpu_check_exception(3U, wfm_id, step_cnt, limit_val);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = ui_panel_ipc_send_7(tmp_val, 0U, 0U, 0U, 0U, 0U);
L_01b8:;
    acc = wfm_fpu_dispatch_6();
    return acc;
}

/* ============================================================================
 * 88F6:01C3 (phys 0x89123..0x891B6, size=148B)
 * UI front-panel indicator manager: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t ui_panel_fpu_calc(uint16_t wfm_id)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x88F6U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)slot_idx; (void)status; (void)fp_acc; (void)fp_tmp;
    src_reg = (uint16_t)(wfm_id);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x88F6U, (uint16_t)(0x1360))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0x88F6U, (uint16_t)(0x135c))));
    data_reg = (uint16_t)(mem_rd16(0x88F6U, (uint16_t)(0x135e)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = param_trace_desc_get(src_reg, 0x16U, frame_bp - 8, 0x1130U);
    acc = param_trace_desc_get(src_reg, 0x18U, frame_bp - 0x10, 0x1130U);
    acc = param_trace_desc_get(src_reg, 0x17U, frame_bp - 0xc, 0x1130U);
    acc = param_trace_desc_get(src_reg, 0x1DU, frame_bp - 0x12, 0x1130U);
    acc = (uint16_t)(step_cnt);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x4e), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x4a), (uint16_t)(acc));
    fp_acc = (double)(int16_t)(cur_val);
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x32), ((double)(int16_t)(cur_val)));
    fp_acc = (double)(int16_t)(limit_val);
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x3a), ((double)(int16_t)(limit_val)));
    fp_acc = (double)(int16_t)(tmp_val);
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x42), ((double)(int16_t)(tmp_val)));
    return acc;
}

/* ============================================================================
 * 88F6:0257 (phys 0x891B7..0x893DF, size=553B)
 * UI front-panel indicator manager: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t ui_panel_fpu_scale_2(uint16_t wfm_id, uint16_t buf_off)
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
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x88F6U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)chan_idx; (void)mode_val; (void)fp_tmp;
    acc = param_inst_master_get(0U, 0xBU, frame_bp - 0x1e, 0x1130U);
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x88F6U, (uint16_t)(0x1350))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x88F6U, (uint16_t)(0x134c))));
    data_seg = (uint16_t)(mem_rd16(0x88F6U, (uint16_t)(0x134e)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    src_reg = (uint16_t)(acc);
    if ((acc) != (0xFFFFU)) { goto L_0297; }
    status = (uint16_t)(0x0U);
    goto L_02ab;
L_0297:;
    acc = tbc_sync_fpu_compare(src_reg, buf_off, frame_bp - 0x18, 0x1130U);
    status = (uint16_t)(acc);
L_02ab:;
    if ((buf_off) != (0x0U)) { goto L_02b6; }
    acc = (uint16_t)(0x1FU);
    goto L_02b9;
L_02b6:;
    acc = (uint16_t)(0x2AU);
L_02b9:;
    rec_seg = (uint16_t)(acc);
    acc = param_trace_desc_get(src_reg, rec_seg, frame_bp - 4, 0x1130U);
    acc = (uint16_t)(slot_idx);
    if ((acc) == (status)) { goto L_02e6; }
    acc = param_trace_desc_set(src_reg, rec_seg, frame_bp - 2, 0x1130U);
L_02e6:;
    if ((status) != (0x0U)) { goto L_02ef; }
    goto L_0449;
L_02ef:;
    if ((buf_off) != (0x0U)) { goto L_02ff; }
    acc = (uint16_t)(0x6U);
    goto L_0302;
L_02ff:;
    acc = (uint16_t)(0x17U);
L_0302:;
    acc = param_trace_desc_get(src_reg, acc, 0U, 0U);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x88F6U, (uint16_t)(0x1360))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x88F6U, (uint16_t)(0x135c))));
    data_seg = (uint16_t)(mem_rd16(0x88F6U, (uint16_t)(0x135e)));
    fp_acc = (double)(int16_t)(cur_val);
    fp_acc = ((double)(int16_t)(cur_val) / mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x1362))));
    fp_acc = (fp_acc * (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x4c))));
    fp_min = (fp_acc);
    fp_acc = (double)(int16_t)(cur_val);
    fp_acc = ((double)(int16_t)(cur_val) * mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x1352))));
    fp_offset = (fp_acc);
    fp_acc = (double)(int16_t)(tmp_val);
    fp_acc = ((double)(int16_t)(tmp_val) - fp_offset);
    fp_acc = (fp_acc - fp_min);
    fp_val = (fp_acc);
    fp_acc = (double)(int16_t)(tmp_val);
    fp_acc = ((double)(int16_t)(tmp_val) + fp_offset);
    fp_acc = (fp_acc - fp_min);
    fp_scale = (fp_acc);
    if ((buf_off) == (0x0U)) { goto L_0368; }
    goto L_03fc;
L_0368:;
    acc = ui_panel_eval(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x88F6U, (uint16_t)(0x135a))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (0x1496U));
    data_reg = (uint16_t)(0x88F6U);
    mode_val = (uint16_t)(acc);
    chan_idx = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3e) + 2U));
    fp_acc = (double)(int16_t)(cur_val);
    acc = rom_fpu_check_exception(4U, mem_rd16(data_seg, (uint16_t)(dst_reg)), mem_rd16(data_seg, (uint16_t)(dst_reg + 6)), frame_bp - 0x24, 0x1130U);
    acc = ui_panel_ipc_send_5(src_reg, 0U, 0U, 0U, 0U, 0U, 0U, 0U);
    step_cnt = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3e) + 2U));
    fp_acc = fp_scale;
    acc = rom_fpu_check_exception(4U, mem_rd16(data_seg, (uint16_t)(dst_reg + 2)), mem_rd16(data_seg, (uint16_t)(dst_reg + 4)), mem_rd16(data_seg, (uint16_t)(dst_reg + 8)), mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)));
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(2U, flags, attr_val);
    acc = ui_panel_ipc_send_4(src_reg, step_cnt, 0U, 0U, 0U, 0U, 0U);
    if ((src_reg) == (limit_val)) { goto L_03e0; }
    goto L_0475;
L_03e0:;
    fp_acc = fp_scale;
    acc = rom_fpu_check_exception(0U);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = ui_panel_ipc_send_8(0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U);
    goto L_0475;
L_03fc:;
    fp_acc = (double)(int16_t)(cur_val);
    acc = rom_fpu_check_exception(4U, src_reg, wfm_id, frame_bp - 0x24, 0x1130U);
    acc = ui_panel_ipc_send_6(frame_bp - 0x28, 0x1130U, 0U, 0U, 0U, 0U, 0U, 0U);
    step_cnt = (uint16_t)(acc);
    fp_acc = fp_scale;
    acc = rom_fpu_check_exception(3U, wfm_id, flags, attr_val);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = ui_panel_ipc_send_7(step_cnt, 0U, 0U, 0U, 0U, 0U);
    goto L_0475;
L_0449:;
    if ((slot_idx) != (0x1U)) { goto L_0475; }
    acc = ui_panel_ipc_send_2(wfm_id, buf_off);
    acc = ui_panel_ipc_send_3(wfm_id, buf_off);
    if ((src_reg) != (limit_val)) { goto L_0475; }
    acc = ui_panel_ipc_send_9();
L_0475:;
    acc = wfm_fpu_dispatch_6();
    return acc;
}

/* ============================================================================
 * 88F6:0480 (phys 0x893E0..0x89491, size=178B)
 * UI front-panel indicator manager: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t ui_panel_fpu_scale_3(uint16_t wfm_id)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x88F6U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)limit_val; (void)tmp_val; (void)fp_tmp;
    src_reg = (uint16_t)(wfm_id);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x88F6U, (uint16_t)(0x1360))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0x88F6U, (uint16_t)(0x135c))));
    data_reg = (uint16_t)(mem_rd16(0x88F6U, (uint16_t)(0x135e)));
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(data_reg);
    acc = param_trace_desc_get(src_reg, 0x1DU, frame_bp - 2, 0x1130U);
    acc = (uint16_t)(status);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x4e), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x4a), (uint16_t)(acc));
    acc = tbc_sync_fpu_compare(src_reg, 0x1U, frame_bp - 6, 0x1130U);
    if ((acc) != (0x1U)) { goto L_0508; }
    acc = param_trace_desc_get(src_reg, 0x17U, frame_bp - 0xa, 0x1130U);
    fp_acc = (double)(int16_t)(slot_idx);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x32), ((double)(int16_t)(slot_idx)));
    fp_acc = (double)(int16_t)(slot_idx);
    fp_acc = ((double)(int16_t)(slot_idx) / mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x136a))));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x3a), (fp_acc));
    fp_acc = (double)(int16_t)(cur_val);
    goto L_0528;
L_0508:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x1372)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x32), (mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x1372)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x1372)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x1372))) / mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x136a))));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x3a), (fp_acc));
    fp_acc = 0.0;
L_0528:;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x42), (fp_acc));
    return acc;
}

/* ============================================================================
 * 88F6:0532 (phys 0x89492..0x897E6, size=853B)
 * UI front-panel indicator manager: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t ui_panel_dispatch(uint16_t win_id)
{
    uint16_t attr_val = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    double fp_delta = 0.0;
    double fp_max = 0.0;
    double fp_min = 0.0;
    double fp_offset = 0.0;
    double fp_ratio = 0.0;
    double fp_scale = 0.0;
    double fp_sum = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t mode_val = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x88F6U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp; (void)data_reg;
    acc = (uint16_t)(win_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x88F6U, (uint16_t)(0x1350))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x88F6U, (uint16_t)(0x134c))));
    data_seg = (uint16_t)(mem_rd16(0x88F6U, (uint16_t)(0x134e)));
    src_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((src_reg) != (0xFFFFU)) { goto L_0570; }
    rec_off = (uint16_t)(0x0U);
    status = (uint16_t)(0x0U);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x1372)));
    tmp_val = (uint16_t)(int16_t)(mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x1372))));
    slot_idx = (uint16_t)(0x0U);
    goto L_05e0;
L_0570:;
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x88F6U, (uint16_t)(0x1360))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x88F6U, (uint16_t)(0x135c))));
    data_seg = (uint16_t)(mem_rd16(0x88F6U, (uint16_t)(0x135e)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x2e)));
    rec_off = (uint16_t)(acc);
    acc = param_trace_state_get(src_reg, 0x4U, frame_bp - 2, 0x1130U);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x88F6U, (uint16_t)(0x1360))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x88F6U, (uint16_t)(0x135c))));
    data_seg = (uint16_t)(mem_rd16(0x88F6U, (uint16_t)(0x135e)));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x2a))) == (0x0U)) { goto L_05c4; }
    acc = trig_mode_fpu_scale_2(src_reg, frame_bp - 0xa, 0x1130U);
    goto L_05ce;
L_05c4:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x1372)));
    tmp_val = (uint16_t)(int16_t)(mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x1372))));
L_05ce:;
    acc = param_channel_cfg_get(src_reg, 0x24U, frame_bp - 4, 0x1130U);
L_05e0:;
    acc = (uint16_t)(rec_off);
    acc = (uint16_t)((acc) - (0x2U));
    if ((uint16_t)(acc) <= (uint16_t)(0x3U)) { goto L_05ee; }
    goto L_06b9;
L_05ee:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0642;
    case 1U: goto L_05ff;
    case 2U: goto L_0612;
    case 3U: goto L_0633;
    default: break;
    }
L_05ff:;
    fp_acc = 0.0;
    fp_delta = (0.0);
    cur_val = (uint16_t)(0x200U);
    fp_acc = 0.0;
    fp_offset = (0.0);
L_0612:;
    acc = ui_panel_ipc_send_2(win_id, 0x1U);
    acc = ui_panel_ipc_send_3(win_id, 0x1U);
    goto L_0881;
L_0633:;
    acc = ui_panel_ipc_send_3(win_id, 0x1U);
L_0642:;
    acc = trig_ext_process(src_reg, frame_bp - 0x52, 0x1130U);
    acc = param_wfm_store_get(rec_seg, 0x6U, frame_bp - 0xe, 0x1130U);
    fp_acc = (double)(int16_t)(limit_val);
    fp_scale = ((double)(int16_t)(limit_val));
    fp_acc = fp_scale;
    fp_acc = (fp_scale * mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x1362))));
    fp_val = (fp_acc);
    acc = param_wfm_store_get(rec_seg, 0x10U, frame_bp - 0x26, 0x1130U);
    acc = param_wfm_store_get(rec_seg, 0xFU, frame_bp - 0x3e, 0x1130U);
    acc = param_wfm_store_get(rec_seg, 0x1U, frame_bp - 6, 0x1130U);
    goto L_079f;
L_06b9:;
    if ((status) != (0x0U)) { goto L_06cb; }
    mode_val = (uint16_t)(0x0U);
    dst_reg = (uint16_t)(0x0008U);
    data_seg = 0x2653U;
    goto L_06d5;
L_06cb:;
    mode_val = (uint16_t)(0x1U);
    dst_reg = (uint16_t)(0x000CU);
    data_seg = 0x2653U;
L_06d5:;
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    fp_val = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))));
    acc = (uint16_t)(mode_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x88F6U, (uint16_t)(0x1386))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x88F6U, (uint16_t)(0x1382))));
    data_seg = (uint16_t)(mem_rd16(0x88F6U, (uint16_t)(0x1384)));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 2)));
    fp_scale = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 2))));
    if ((int16_t)(src_reg) <= (int16_t)(0xFFFFU)) { goto L_0716; }
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x88F6U, (uint16_t)(0x1360))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x88F6U, (uint16_t)(0x135c))));
    data_seg = (uint16_t)(mem_rd16(0x88F6U, (uint16_t)(0x135e)));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x42)));
    goto L_076b;
L_0716:;
    acc = (uint16_t)(mode_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x88F6U, (uint16_t)(0x1386))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x88F6U, (uint16_t)(0x1382))));
    data_seg = (uint16_t)(mem_rd16(0x88F6U, (uint16_t)(0x1384)));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x1a)));
    fp_offset = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x1a))));
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x015AU));
    if ((uint16_t)(acc) > (uint16_t)(0x2U)) { goto L_076f; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_076f;
    case 1U: goto L_074d;
    case 2U: goto L_0755;
    default: break;
    }
L_074d:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x138c)));
    goto L_075b;
L_0755:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x1394)));
L_075b:;
    fp_acc = (fp_acc * fp_scale);
    fp_ratio = (fp_acc);
    fp_acc = fp_offset;
    fp_acc = (fp_offset - fp_ratio);
L_076b:;
    fp_offset = (fp_acc);
L_076f:;
    acc = (uint16_t)(mode_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x88F6U, (uint16_t)(0x1386))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x88F6U, (uint16_t)(0x1382))));
    data_seg = (uint16_t)(mem_rd16(0x88F6U, (uint16_t)(0x1384)));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x12)));
    fp_delta = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x12))));
    acc = (uint16_t)(mode_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x88F6U, (uint16_t)(0x1386))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x88F6U, (uint16_t)(0x1382))));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    cur_val = (uint16_t)(acc);
L_079f:;
    if ((cur_val) != (0x1000U)) { goto L_07ab; }
    cur_val = (uint16_t)(0x1400U);
L_07ab:;
    fp_acc = (double)(int16_t)(tmp_val);
    fp_acc = (fp_val / (double)(int16_t)(tmp_val));
    fp_val = (fp_acc);
    fp_acc = (double)(int16_t)(tmp_val);
    fp_acc = (fp_scale / (double)(int16_t)(tmp_val));
    fp_scale = (fp_acc);
    fp_acc = fp_scale;
    acc = rom_fpu_check_exception(4U, src_reg, win_id, frame_bp - 0x4a, 0x1130U);
    acc = ui_panel_ipc_send_6(frame_bp - 0x4e, 0x1130U, rec_off, 0U, 0U, 0U, 0U, 0U);
    chan_idx = (uint16_t)(acc);
    if ((rec_off) != (0x5U)) { goto L_07f1; }
    goto L_087c;
L_07f1:;
    fp_acc = (double)(int16_t)(cur_val);
    fp_acc = ((double)(int16_t)(cur_val) * mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x139c))));
    fp_acc = (fp_acc / mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x13a4))));
    fp_sum = (fp_acc);
    fp_acc = (double)(int16_t)(tmp_val);
    fp_acc = (fp_sum / (double)(int16_t)(tmp_val));
    fp_sum = (fp_acc);
    fp_acc = (double)(int16_t)(slot_idx);
    fp_acc = ((double)(int16_t)(slot_idx) + fp_sum);
    fp_acc = (fp_acc * fp_delta);
    fp_acc = (fp_acc + fp_offset);
    fp_min = (fp_acc);
    fp_acc = fp_min;
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F8B7_0000(0U);
    cmp_lhs = ((fp_min) < (mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x13ac))))) ? 0U : (((fp_min) > (mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x13ac))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_084a; }
    fp_acc = 0.0;
    fp_min = (0.0);
L_084a:;
    fp_acc = fp_min;
    fp_acc = (fp_min + fp_val);
    fp_max = (fp_acc);
    fp_acc = fp_max;
    acc = rom_fpu_check_exception(3U, win_id, attr_val, step_cnt);
    fp_acc = fp_min;
    acc = rom_fpu_check_exception(0U);
    acc = ui_panel_ipc_send_7(chan_idx, 0U, 0U, 0U, 0U, 0U);
L_087c:;
    acc = wfm_fpu_dispatch_6();
L_0881:;
    return acc;
}

/* ============================================================================
 * 88F6:0887 (phys 0x897E7..0x89929, size=323B)
 * UI front-panel indicator manager: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t ui_panel_dispatch_2(uint16_t win_id)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x88F6U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)attr_val; (void)flags; (void)fp_tmp;
    src_reg = (uint16_t)(win_id);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x88F6U, (uint16_t)(0x1360))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0x88F6U, (uint16_t)(0x135c))));
    data_reg = (uint16_t)(mem_rd16(0x88F6U, (uint16_t)(0x135e)));
    flags = (uint16_t)(acc);
    attr_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x24)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x24) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x2e)));
    tmp_val = (uint16_t)(acc);
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x2a))) == (0x0U)) { goto L_08c8; }
    acc = trig_mode_fpu_scale_2(src_reg, frame_bp - 0xa, 0x1130U);
    goto L_08d2;
L_08c8:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x1372)));
    cur_val = (uint16_t)(int16_t)(mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x1372))));
L_08d2:;
    acc = (uint16_t)(tmp_val);
    if ((uint16_t)(acc) <= (uint16_t)(0x5U)) { goto L_08dd; }
    goto L_09c4;
L_08dd:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0963;
    case 1U: goto L_0963;
    case 2U: goto L_08f2;
    case 3U: goto L_09c4;
    case 4U: goto L_09c4;
    case 5U: goto L_08f2;
    default: break;
    }
L_08f2:;
    acc = trig_ext_process(src_reg, frame_bp - 0x1e, 0x1130U);
    acc = param_wfm_store_get(limit_val, 0x6U, frame_bp - 6, 0x1130U);
    acc = param_wfm_store_get(limit_val, 0x10U, frame_bp - 0x12, 0x1130U);
    acc = param_wfm_store_get(limit_val, 0xFU, frame_bp - 0x1a, 0x1130U);
    fp_acc = (double)(int16_t)(slot_idx);
    fp_acc = ((double)(int16_t)(slot_idx) / (double)(int16_t)(cur_val));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x24)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x24) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x32), (fp_acc));
    fp_acc = fp_scale;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x3a), (fp_scale));
    if ((tmp_val) == (0x5U)) { goto L_09c4; }
    fp_acc = fp_val;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x42), (fp_val));
    goto L_09c4;
L_0963:;
    acc = param_trace_state_get(src_reg, 0x4U, frame_bp - 2, 0x1130U);
    if ((status) != (0x0U)) { goto L_097f; }
    acc = (uint16_t)((acc) - (acc));
    goto L_0982;
L_097f:;
    acc = (uint16_t)(0x1U);
L_0982:;
    step_cnt = (uint16_t)(acc);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x88F6U, (uint16_t)(0x1386))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x88F6U, (uint16_t)(0x1382))));
    data_seg = (uint16_t)(mem_rd16(0x88F6U, (uint16_t)(0x1384)));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 2)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 2))) / (double)(int16_t)(cur_val));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x24)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x24) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x32), (fp_acc));
    acc = (uint16_t)(step_cnt);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x88F6U, (uint16_t)(0x1386))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x88F6U, (uint16_t)(0x1382))));
    data_seg = (uint16_t)(mem_rd16(0x88F6U, (uint16_t)(0x1384)));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x12)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x24)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x24) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x3a), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x12)))));
L_09c4:;
    return acc;
}

/* ============================================================================
 * 88F6:09CA (phys 0x8992A..0x89950, size=39B)
 * UI front-panel indicator manager: ipc_send
 * ============================================================================ */
uint16_t ui_panel_ipc_send(void)
{
    uint16_t acc = 0U;
    acc = ui_panel_ipc_send_9();
    acc = rom_ipc_send(5U, 0xF00CU, 0x14BAU, 0x88F6U, 0xCCU, 0x1U);
    return acc;
}

/* ============================================================================
 * 88F6:09F1 (phys 0x89951..0x899B8, size=104B)
 * UI front-panel indicator manager: ipc_send
 * ============================================================================ */
uint16_t ui_panel_ipc_send_2(uint16_t win_id, uint16_t elem_id)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U;
    (void)data_reg;
    acc = ui_panel_eval(win_id);
    status = (uint16_t)(acc);
    acc = (uint16_t)(elem_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x88F6U, (uint16_t)(0x13b6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x88F6U, (uint16_t)(0x13b4))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (dst_reg));
    acc = (uint16_t)((acc) + (0x1590U));
    acc = rom_ipc_send(5U, 0xF00CU, acc, 0x88F6U, 0xAU, 0x1U);
    if ((elem_id) != (0x0U)) { goto L_0a53; }
    acc = rom_ipc_send(5U, 0xF00CU, 0x1586U, 0x88F6U, 0xAU, 0x1U);
L_0a53:;
    return acc;
}

/* ============================================================================
 * 88F6:0A59 (phys 0x899B9..0x89A01, size=73B)
 * UI front-panel indicator manager: ipc_send
 * ============================================================================ */
uint16_t ui_panel_ipc_send_3(uint16_t win_id, uint16_t elem_id)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U;
    (void)data_reg;
    acc = ui_panel_eval(win_id);
    status = (uint16_t)(acc);
    acc = (uint16_t)(elem_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x88F6U, (uint16_t)(0x13ba))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x88F6U, (uint16_t)(0x13b8))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (dst_reg));
    acc = (uint16_t)((acc) + (0x15CCU));
    acc = rom_ipc_send(5U, 0xF00CU, acc, 0x88F6U, 0x24U, 0x1U);
    return acc;
}

/* ============================================================================
 * 88F6:0AA2 (phys 0x89A02..0x89B33, size=306B)
 * UI front-panel indicator manager: ipc_send (80287 FPU)
 * ============================================================================ */
uint16_t ui_panel_ipc_send_4(uint16_t win_id, uint16_t elem_id, uint16_t pos_x, uint16_t pos_y, uint16_t attr_val, uint16_t color_id, uint16_t flags)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)pos_y; (void)attr_val; (void)color_id; (void)cur_val; (void)tmp_val; (void)fp_acc; (void)fp_tmp;
    fp_acc = (double)(int16_t)(pos_x);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F8B7_0000(0U);
    cmp_lhs = (((double)(int16_t)(pos_x)) < (mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x13bc))))) ? 0U : ((((double)(int16_t)(pos_x)) > (mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x13bc))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_0acf; }
    fp_acc = 0.0;
    pos_x = (uint16_t)(int16_t)(0.0);
L_0acf:;
    fp_acc = (double)(int16_t)(flags);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F8B7_0000(0U);
    cmp_lhs = (((double)(int16_t)(flags)) < (mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x13bc))))) ? 0U : ((((double)(int16_t)(flags)) > (mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x13bc))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_0af4; }
    fp_acc = 0.0;
    flags = (uint16_t)(int16_t)(0.0);
L_0af4:;
    if ((elem_id) != (0x2U)) { goto L_0b2a; }
    fp_acc = (double)(int16_t)(pos_x);
    acc = rom_fpu_check_exception(1U, win_id);
    acc = cal_scale_fpu_calc_6(0U, 0U, 0U, 0U, 0U);
    pos_x = (uint16_t)(int16_t)((double)(int16_t)(pos_x));
    fp_acc = (double)(int16_t)(flags);
    acc = rom_fpu_check_exception(1U, win_id);
    acc = cal_scale_fpu_calc_6(0U, 0U, 0U, 0U, 0U);
    flags = (uint16_t)(int16_t)((double)(int16_t)(flags));
L_0b2a:;
    acc = rom_memcpy_ds(5U, frame_bp - 0x50, 0x1130U, 0x16A4U, 0x88F6U, 0x18U);
    fp_acc = (double)(int16_t)(pos_x);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sprintf_len(4U, frame_bp - 0x38, 0x1130U, mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x26)), mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x28)));
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x22)));
    tmp_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x1e)));
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)((acc) + (0x18U));
    acc = rom_ipc_send(5U, 0xF00CU, frame_bp - 0x50, 0x1130U, acc, 0x1U);
    fp_acc = (double)(int16_t)(flags);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sprintf_len(4U, frame_bp - 0x38, 0x1130U, mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x26)), mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x28)));
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x24)));
    tmp_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x20)));
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)((acc) + (0x18U));
    acc = rom_ipc_send(5U, 0xF00CU, frame_bp - 0x50, 0x1130U, acc, 0x1U);
    return acc;
}

/* ============================================================================
 * 88F6:0BD4 (phys 0x89B34..0x89CBB, size=392B)
 * UI front-panel indicator manager: dispatch (jump-table dispatch)
 * ============================================================================ */
uint16_t ui_panel_dispatch_3(uint16_t win_id, uint16_t elem_id, uint16_t pos_x, uint16_t pos_y, uint16_t attr_val, uint16_t color_id)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x88F6U;
    (void)pos_x; (void)pos_y; (void)attr_val; (void)color_id;
    if ((win_id) != (0xFFFFU)) { goto L_0bef; }
    if ((elem_id) != (0x1DU)) { goto L_0bef; }
    slot_idx = (uint16_t)(0x7U);
    goto L_0c16;
L_0bef:;
    acc = param_trace_desc_get(win_id, elem_id, frame_bp - 2, 0x1130U);
    acc = param_acq_ctrl_get(status, 0x2U, frame_bp - 4, 0x1130U);
L_0c16:;
    acc = (uint16_t)(slot_idx);
    if ((uint16_t)(acc) > (uint16_t)(0x8U)) { goto L_0c39; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0c39;
    case 1U: goto L_0cd3;
    case 2U: goto L_0ce6;
    case 3U: goto L_0c39;
    case 4U: goto L_0c39;
    case 5U: goto L_0c39;
    case 6U: goto L_0d2c;
    case 7U: goto L_0c4d;
    case 8U: goto L_0d3f;
    default: break;
    }
L_0c39:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x13F8U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x88F6U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x1432U));
    goto L_0d50;
L_0c4d:;
    acc = param_inst_master_get(0U, 0x28U, frame_bp - 6, 0x1130U);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((acc) - (0x4U));
    if ((uint16_t)(acc) <= (uint16_t)(0x5U)) { goto L_0c6f; }
    goto L_0d53;
L_0c6f:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0c98;
    case 1U: goto L_0cc0;
    case 2U: goto L_0d53;
    case 3U: goto L_0c84;
    case 4U: goto L_0d53;
    case 5U: goto L_0cac;
    default: break;
    }
L_0c84:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x1428U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x88F6U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x1482U));
    goto L_0d50;
L_0c98:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x1410U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x88F6U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x145AU));
    goto L_0d50;
L_0cac:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x1416U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x88F6U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x1464U));
    goto L_0d50;
L_0cc0:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x141CU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x88F6U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x146EU));
    goto L_0d50;
L_0cd3:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x13FEU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x88F6U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x143CU));
    goto L_0d50;
L_0ce6:;
    acc = param_inst_master_get(0U, 0x29U, frame_bp - 8, 0x1130U);
    if ((tmp_val) != (0x2U)) { goto L_0d13; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x1404U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x88F6U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x1446U));
    goto L_0d50;
L_0d13:;
    if ((tmp_val) != (0x3U)) { goto L_0d53; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x140AU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x88F6U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x1450U));
    goto L_0d50;
L_0d2c:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x1422U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x88F6U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x1478U));
    goto L_0d50;
L_0d3f:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x142EU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x88F6U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x148CU));
L_0d50:;
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x88F6U));
L_0d53:;
    acc = (uint16_t)(slot_idx);
    return acc;
}

/* ============================================================================
 * 88F6:0D5C (phys 0x89CBC..0x89D9F, size=228B)
 * UI front-panel indicator manager: ipc_send (80287 FPU)
 * ============================================================================ */
uint16_t ui_panel_ipc_send_5(uint16_t win_id, uint16_t elem_id, uint16_t pos_x, uint16_t pos_y, uint16_t attr_val, uint16_t color_id, uint16_t flags, uint16_t aux_val)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x88F6U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)pos_x; (void)pos_y; (void)attr_val; (void)cur_val; (void)tmp_val; (void)fp_acc; (void)fp_tmp;
    acc = rom_memcpy_ds(5U, frame_bp - 0x50, 0x1130U, 0x16BCU, 0x88F6U, 0x18U);
    acc = ui_panel_dispatch_3(win_id, 0x1BU, aux_val, mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x1a)), frame_bp - 0x56, 0x1130U);
    step_cnt = (uint16_t)(acc);
    if ((step_cnt) != (0x2U)) { goto L_0db5; }
    fp_acc = (double)(int16_t)(elem_id);
    acc = rom_fpu_check_exception(1U, win_id);
    acc = cal_scale_get_state(0U, 0U, 0U, 0U, 0U);
    elem_id = (uint16_t)(int16_t)((double)(int16_t)(elem_id));
L_0db5:;
    fp_acc = (double)(int16_t)(elem_id);
    acc = rom_fpu_check_exception(0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x18)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x18) + 2U));
    acc = rom_sprintf_len(4U, frame_bp - 0x38, 0x1130U, mem_rd16(data_seg, (uint16_t)(dst_reg)), mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(flags);
    tmp_val = (uint16_t)(acc);
    acc = (uint16_t)(color_id);
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)((acc) + (0x18U));
    acc = rom_ipc_send(5U, 0xF00CU, frame_bp - 0x50, 0x1130U, acc, 0x1U);
    acc = rom_memcpy_ds(5U, frame_bp - 0x50, 0x1130U, 0x16D4U, 0x88F6U, 0x50U);
    acc = (uint16_t)(color_id);
    acc = (uint16_t)((acc) + 1U);
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)((acc) + (0x18U));
    acc = rom_ipc_send(5U, 0xF00CU, frame_bp - 0x50, 0x1130U, acc, 0x1U);
    acc = (uint16_t)(step_cnt);
    return acc;
}

/* ============================================================================
 * 88F6:0E40 (phys 0x89DA0..0x89E8A, size=235B)
 * UI front-panel indicator manager: ipc_send (80287 FPU)
 * ============================================================================ */
uint16_t ui_panel_ipc_send_6(uint16_t win_id, uint16_t elem_id, uint16_t pos_x, uint16_t pos_y, uint16_t attr_val, uint16_t color_id, uint16_t flags, uint16_t aux_val)
{
    uint16_t cur_val = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x88F6U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)elem_id; (void)pos_x; (void)pos_y; (void)slot_idx; (void)tmp_val; (void)fp_acc; (void)fp_tmp;
    if ((color_id) != (0x1U)) { goto L_0e5f; }
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0144U));
    if ((int16_t)(acc) <= (int16_t)(0x1U)) { goto L_0e5f; }
    acc = (uint16_t)(0x1U);
    goto L_0e61;
L_0e5f:;
    acc = (uint16_t)((acc) - (acc));
L_0e61:;
    rec_seg = (uint16_t)(acc);
    acc = (uint16_t)(rec_seg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x88F6U, (uint16_t)(0x13c4))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (0x16F0U));
    acc = rom_memcpy_ds(5U, frame_bp - 0x50, 0x1130U, acc, 0x88F6U, 0x18U);
    acc = ui_panel_dispatch_3(attr_val, 0x1DU, flags, aux_val, mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x1a)), mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x1c)));
    step_cnt = (uint16_t)(acc);
    if ((step_cnt) != (0x7U)) { goto L_0ebd; }
    fp_acc = (double)(int16_t)(win_id);
    acc = rom_fpu_check_exception(0U);
    acc = cal_scale_fpu_calc_4(0U, 0U, 0U, 0U);
    win_id = (uint16_t)(int16_t)((double)(int16_t)(win_id));
L_0ebd:;
    if ((mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x1e))) != (0x1U)) { goto L_0ec8; }
    acc = (uint16_t)(0x3FU);
    goto L_0ecb;
L_0ec8:;
    acc = (uint16_t)(0x20U);
L_0ecb:;
    slot_idx = (uint16_t)((uint8_t)(acc & 0xFFU));
    fp_acc = (double)(int16_t)(win_id);
    acc = rom_fpu_check_exception(0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x1a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x1a) + 2U));
    acc = rom_sprintf_len(4U, frame_bp - 0x37, 0x1130U, mem_rd16(data_seg, (uint16_t)(dst_reg)), mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    acc = (uint16_t)((acc) + 1U);
    rec_off = (uint16_t)(acc);
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(rec_off);
    { int16_t divisor = (int16_t)(mem_rd16(0x88F6U, (uint16_t)(0x13c6))); if (divisor != 0) { int32_t numer = ((int32_t)(int16_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    dst_reg = (uint16_t)(acc);
    acc = (uint16_t)(0x1DU);
    acc = (uint16_t)((acc) - (dst_reg));
    tmp_val = (uint16_t)(acc);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((acc) + (0x18U));
    acc = rom_ipc_send(5U, 0xF00CU, frame_bp - 0x50, 0x1130U, acc, 0x1U);
    acc = (uint16_t)(step_cnt);
    return acc;
}

/* ============================================================================
 * 88F6:0F2B (phys 0x89E8B..0x8A062, size=472B)
 * UI front-panel indicator manager: ipc_send (80287 FPU)
 * ============================================================================ */
uint16_t ui_panel_ipc_send_7(uint16_t win_id, uint16_t elem_id, uint16_t pos_x, uint16_t pos_y, uint16_t attr_val, uint16_t color_id)
{
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t rec_off = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)pos_x; (void)pos_y; (void)attr_val; (void)limit_val; (void)rec_off; (void)tmp_val; (void)fp_tmp;
    if ((mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x1c))) != (0x1U)) { goto L_0f4a; }
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0144U));
    if ((int16_t)(acc) <= (int16_t)(0x1U)) { goto L_0f4a; }
    acc = (uint16_t)(0x1U);
    goto L_0f4c;
L_0f4a:;
    acc = (uint16_t)((acc) - (acc));
L_0f4c:;
    status = (uint16_t)(acc);
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x88F6U, (uint16_t)(0x13c4))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (0x1720U));
    acc = rom_memcpy_ds(5U, frame_bp - 0x52, 0x1130U, acc, 0x88F6U, 0x18U);
    if ((win_id) != (0x7U)) { goto L_0f9d; }
    fp_acc = (double)(int16_t)(elem_id);
    acc = rom_fpu_check_exception(0U);
    acc = cal_scale_fpu_calc_4(0U, 0U, 0U, 0U);
    elem_id = (uint16_t)(int16_t)((double)(int16_t)(elem_id));
    fp_acc = (double)(int16_t)(color_id);
    acc = rom_fpu_check_exception(0U);
    acc = cal_scale_fpu_calc_4(0U, 0U, 0U, 0U);
    goto L_0fe9;
L_0f9d:;
    if ((win_id) != (0x2U)) { goto L_0fed; }
    fp_acc = (double)(int16_t)(elem_id);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F8B7_0000(0U);
    cmp_lhs = (((double)(int16_t)(elem_id)) < (mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x13bc))))) ? 0U : ((((double)(int16_t)(elem_id)) > (mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x13bc))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_0fc8; }
    fp_acc = 0.0;
    elem_id = (uint16_t)(int16_t)(0.0);
L_0fc8:;
    fp_acc = (double)(int16_t)(color_id);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F8B7_0000(0U);
    cmp_lhs = (((double)(int16_t)(color_id)) < (mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x13bc))))) ? 0U : ((((double)(int16_t)(color_id)) > (mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x13bc))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_0fed; }
    fp_acc = 0.0;
L_0fe9:;
    color_id = (uint16_t)(int16_t)(fp_acc);
L_0fed:;
    acc = rom_str_ncopy(5U, frame_bp - 0x74, 0x1130U, mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x1e)), mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x20)), 0x20U);
    fp_acc = (double)(int16_t)(elem_id);
    cmp_lhs = (((double)(int16_t)(elem_id)) < (mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x13c8))))) ? 0U : ((((double)(int16_t)(elem_id)) > (mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x13c8))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((cmp_lhs) != (cmp_rhs)) { goto L_101b; }
    fp_acc = (double)(int16_t)(color_id);
    goto L_101f;
L_101b:;
    fp_acc = (double)(int16_t)(elem_id);
L_101f:;
    fp_val = (fp_acc);
    fp_acc = (double)(int16_t)(color_id);
    fp_acc = ((double)(int16_t)(color_id) - (double)(int16_t)(elem_id));
    fp_acc = (fp_acc / fp_val);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F8B7_0000(0U);
    cmp_lhs = ((fp_acc) < (mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x13d0))))) ? 0U : (((fp_acc) > (mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x13d0))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_104d; }
    rec_off = (uint16_t)(0x39U);
L_104d:;
    fp_acc = (double)(int16_t)(elem_id);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sprintf_len(4U, frame_bp - 0x3a, 0x1130U, frame_bp - 0x74, 0x1130U);
    flags = (uint16_t)(acc);
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(flags);
    { int16_t divisor = (int16_t)(mem_rd16(0x88F6U, (uint16_t)(0x13c6))); if (divisor != 0) { int32_t numer = ((int32_t)(int16_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    dst_reg = (uint16_t)(acc);
    acc = (uint16_t)(0x5U);
    acc = (uint16_t)((acc) - (dst_reg));
    tmp_val = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_108a; }
    tmp_val = (uint16_t)(0x0U);
L_108a:;
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((acc) + (0x18U));
    acc = rom_ipc_send(5U, 0xF00CU, frame_bp - 0x52, 0x1130U, acc, 0x1U);
    fp_acc = (double)(int16_t)(color_id);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sprintf_len(4U, frame_bp - 0x3a, 0x1130U, frame_bp - 0x74, 0x1130U);
    flags = (uint16_t)(acc);
    cur_val = (uint16_t)(acc);
    if ((status) == (0x0U)) { goto L_10d2; }
    acc = (uint16_t)(0x62U);
    goto L_10d5;
L_10d2:;
    acc = (uint16_t)(0x5CU);
L_10d5:;
    limit_val = (uint16_t)(acc);
    acc = (uint16_t)(0x37U);
    acc = (uint16_t)((acc) - (flags));
    tmp_val = (uint16_t)(acc);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((acc) + (0x18U));
    acc = rom_ipc_send(5U, 0xF00CU, frame_bp - 0x52, 0x1130U, acc, 0x1U);
    return acc;
}

/* ============================================================================
 * 88F6:1103 (phys 0x8A063..0x8A0B7, size=85B)
 * UI front-panel indicator manager: process
 * ============================================================================ */
uint16_t ui_panel_process(uint16_t win_id)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)slot_idx;
    slot_idx = (uint16_t)(0x0U);
    acc = param_trace_desc_get(win_id, 0x1U, frame_bp - 2, 0x1130U);
    if ((status) != (0x3U)) { goto L_1152; }
    acc = param_channel_cfg_set(win_id, 0x28U, frame_bp - 4, 0x1130U);
    acc = param_wfm_attr_set(win_id, 0x2U, frame_bp - 4, 0x1130U);
L_1152:;
    return acc;
}

/* ============================================================================
 * 88F6:1158 (phys 0x8A0B8..0x8A0F3, size=60B)
 * UI front-panel indicator manager: process
 * ============================================================================ */
uint16_t ui_panel_process_2(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, frame_bp = 0U;
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_1160:;
    if ((int16_t)(src_reg) >= (int16_t)(0x8U)) { goto L_118e; }
    status = (uint16_t)(0x1U);
    acc = param_wfm_attr_get(src_reg, 0x1U, frame_bp - 2, 0x1130U);
    if ((status) != (0x0U)) { goto L_118b; }
    acc = ui_panel_process(src_reg);
L_118b:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_1160;
L_118e:;
    return acc;
}

/* ============================================================================
 * 88F6:1194 (phys 0x8A0F4..0x8A271, size=382B)
 * UI front-panel indicator manager: ipc_send (80287 FPU)
 * ============================================================================ */
uint16_t ui_panel_ipc_send_8(uint16_t win_id, uint16_t elem_id, uint16_t pos_x, uint16_t pos_y, uint16_t attr_val, uint16_t color_id, uint16_t flags, uint16_t aux_val)
{
    uint16_t cfg_word = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t entry_id = 0U;
    uint16_t err_code = 0U;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t mask_bits = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t src_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)elem_id; (void)pos_x; (void)pos_y; (void)color_id; (void)flags; (void)aux_val; (void)chan_idx; (void)cur_val; (void)limit_val; (void)rec_off; (void)rec_seg; (void)slot_idx; (void)status; (void)step_cnt; (void)tmp_val; (void)fp_tmp;
    acc = param_inst_master_get(0U, 0x1U, frame_bp - 0x1c, 0x1130U);
    acc = param_inst_master_get(0U, 0xBU, frame_bp - 0x18, 0x1130U);
    acc = param_trace_desc_get(range_lo, 0x1U, frame_bp - 0x32, 0x1130U);
    if ((mask_bits) != (0x1U)) { goto L_11e6; }
L_11de:;
    acc = ui_panel_ipc_send_9();
    goto L_130c;
L_11e6:;
    acc = param_inst_master_get(0U, 0x29U, frame_bp - 0x34, 0x1130U);
    if ((src_idx) != (0x2U)) { goto L_11de; }
    fp_acc = (double)(int16_t)(attr_val);
    fp_acc = ((double)(int16_t)(attr_val) - (double)(int16_t)(win_id));
    fp_offset = (fp_acc);
    fp_acc = (double)(int16_t)(win_id);
    fp_acc = ((double)(int16_t)(win_id) / fp_offset);
    fp_acc = (fp_acc * mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x1362))));
    fp_acc = (fp_acc + mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x1352))));
    fp_acc = -(fp_acc);
    fp_val = (fp_acc);
    fp_acc = fp_val;
    cmp_lhs = ((fp_val) < (mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x138c))))) ? 0U : (((fp_val) > (mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x138c))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) > (uint16_t)(cmp_rhs)) { goto L_11de; }
    fp_acc = fp_val;
    cmp_lhs = ((fp_val) < (mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x13d8))))) ? 0U : (((fp_val) > (mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x13d8))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) < (uint16_t)(cmp_rhs)) { goto L_11de; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x1352)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x1352))) + fp_val);
    fp_val = (fp_acc);
    if ((err_code) != (0x2U)) { goto L_1292; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x13e0)));
    fp_scale = (mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x13e0))));
    cfg_word = (uint16_t)(0x3U);
    acc = param_cursor_cfg_get(range_lo, 0U, frame_bp - 0x1a, 0x1130U);
    if ((range_hi) != (0x1U)) { goto L_128a; }
    acc = (uint16_t)(0x2U);
    goto L_128d;
L_128a:;
    acc = (uint16_t)(0x1U);
L_128d:;
    slot_idx = (uint16_t)(acc);
    goto L_12a6;
L_1292:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x13e8)));
    fp_scale = (mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x13e8))));
    cfg_word = (uint16_t)(0x6U);
    slot_idx = (uint16_t)(0x0U);
L_12a6:;
    fp_acc = fp_val;
    fp_acc = (fp_val * fp_scale);
    fp_acc = (fp_acc + mem_fpu_rd64_bits(mem_rd64(0x88F6U, (uint16_t)(0x13f0))));
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    entry_id = (uint16_t)(acc);
    acc = (uint16_t)(cfg_word);
    acc = (uint16_t)((acc) + (entry_id));
    acc = (uint16_t)((acc) - (0x1BU));
    limit_val = (uint16_t)(acc);
    chan_idx = (uint16_t)(0xDU);
    rec_seg = (uint16_t)(0x5U);
    status = (uint16_t)(0x16U);
    step_cnt = (uint16_t)(0xFFF0U);
    tmp_val = (uint16_t)(0x8U);
    cur_val = (uint16_t)(0xFFFFU);
    rec_off = (uint16_t)(0x14U);
    acc = rom_ipc_send(5U, 0xF004U, frame_bp - 0x16, 0x1130U, 0x16U, 0x1U);
L_130c:;
    return acc;
}

/* ============================================================================
 * 88F6:1312 (phys 0x8A272..0x8A2A7, size=54B)
 * UI front-panel indicator manager: ipc_send
 * ============================================================================ */
uint16_t ui_panel_ipc_send_9(void)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)cur_val; (void)slot_idx; (void)status;
    cur_val = (uint16_t)(0x7U);
    slot_idx = (uint16_t)(0x5U);
    status = (uint16_t)(0x14U);
    acc = rom_ipc_send(5U, 0xF004U, frame_bp - 0xa, 0x1130U, 0xAU, 0x1U);
    return acc;
}

/* ============================================================================
 * 8A6B:0000 (phys 0x8A6B0..0x8AA01, size=850B)
 * Executive command opcode 66 handler: UI status bar updater (update_param)
 * ============================================================================ */
uint16_t exec_cmd_066_ui_status_update_param(uint16_t msg_off, uint16_t msg_seg)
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
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8A6BU;
    (void)msg_off; (void)msg_seg; (void)mask_bits; (void)rec_off; (void)tmp_val; (void)data_reg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    status = (uint16_t)(acc);
    if ((int16_t)(status) < (int16_t)(0x1U)) { goto L_001d; }
    if ((int16_t)(status) <= (int16_t)(0x8U)) { goto L_0035; }
L_001d:;
    acc = (uint16_t)(0xFBU);
L_0029:;
    acc = rom_report_instrument_error(1U, acc);
    goto L_034c;
L_0035:;
    status = (uint16_t)((status) - 1U);
    step_cnt = (uint16_t)(0x1U);
    acc = call_bank1_api(0xAAE8U, 0x0009U, acc, 0x1U, status, frame_bp - 0x2a); /* param_db_get */
    if ((step_cnt) == (0x0U)) { goto L_0066; }
    acc = (uint16_t)(0x10DU);
    goto L_0029;
L_0066:;
    acc = meas_db_coord(frame_bp - 0x38, 0x1130U, frame_bp - 0x3a, 0x1130U, frame_bp - 0x3c, 0x1130U);
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8A6BU, (uint16_t)(0x402))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x8A6BU, (uint16_t)(0x3fe))));
    data_seg = (uint16_t)(mem_rd16(0x8A6BU, (uint16_t)(0x400)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0xAU, 0x3U, status, frame_bp - 0x2c); /* param_db_get */
    if ((attr_val) != (0x1U)) { goto L_00c5; }
    acc = meas_db_commit(status, 0U, 0x1U);
L_00c5:;
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x5U, 0x1U, status, frame_bp - 0x36); /* param_db_get */
    if ((mode_val) != (0x1U)) { goto L_0150; }
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0162U));
    if ((acc) != (0x1U)) { goto L_0150; }
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x1U, 0xFU, status, frame_bp - 0x32); /* param_db_get */
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x1U, 0x10U, status, frame_bp - 0x34); /* param_db_get */
    if ((rec_seg) == (0x1U)) { goto L_0137; }
    if ((rec_seg) == (0x3U)) { goto L_0137; }
    if ((chan_idx) == (0x1U)) { goto L_0137; }
    if ((chan_idx) != (0x3U)) { goto L_0150; }
L_0137:;
    rec_off = (uint16_t)(0x0U);
    acc = param_inst_master_set(0U, 0x10U, frame_bp - 0x30, 0x1130U);
L_0150:;
    acc = wfm_sched_slot_ipc_send_3(status, 0x4U);
    acc = histogram_coord(status);
    step_cnt = (uint16_t)(0x1U);
    acc = call_bank1_api(0xAAE8U, 0x0040U, acc, 0x1U, status, frame_bp - 0x2a); /* param_db_set */
    mask_bits = (uint16_t)(0x0U);
    entry_id = (uint16_t)(0x0U);
L_018e:;
    if ((int16_t)(entry_id) >= (int16_t)(0x8U)) { goto L_01b0; }
    acc = (uint16_t)(entry_id);
    acc = (uint16_t)((acc) + (0x3U));
    acc = param_inst_master_set(0U, acc, frame_bp - 0x42, 0x1130U);
    entry_id = (uint16_t)((entry_id) + 1U);
    goto L_018e;
L_01b0:;
    mask_bits = (uint16_t)(0x1U);
    entry_id = (uint16_t)(0x0U);
L_01ba:;
    if ((int16_t)(entry_id) >= (int16_t)(0x8U)) { goto L_022c; }
    acc = call_bank1_api(0xAAE8U, 0x0009U, acc, 0x1U, entry_id, frame_bp - 0x2a); /* param_db_get */
    if ((step_cnt) != (0x0U)) { goto L_0227; }
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0xAU, 0x3U, entry_id, frame_bp - 0x2c); /* param_db_get */
    if ((attr_val) != (0x1U)) { goto L_0227; }
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0xAU, 0x4U, entry_id, frame_bp - 0x40); /* param_db_get */
    acc = (uint16_t)(cfg_word);
    acc = (uint16_t)((acc) + 1U);
    acc = (uint16_t)((acc) + 1U);
    acc = param_inst_master_set(0U, acc, frame_bp - 0x42, 0x1130U);
L_0227:;
    entry_id = (uint16_t)((entry_id) + 1U);
    goto L_01ba;
L_022c:;
    dst_reg = (uint16_t)(0x0158U);
    data_seg = 0x3C00U;
    acc = (uint16_t)(status);
    if ((acc) != (mem_rd16(0x3C00U, 0x0158U))) { goto L_023f; }
    flags = (uint16_t)(0x1U);
    goto L_0244;
L_023f:;
    flags = (uint16_t)(0x0U);
L_0244:;
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x265EU;
    acc = (uint16_t)(status);
    if ((acc) == (mem_rd16(0x265EU, 0x0000U))) { goto L_0265; }
    if ((acc) == (mem_rd16(0x265EU, 0x0036U))) { goto L_0265; }
    if ((flags) != (0x0U)) { goto L_025e; }
    goto L_033b;
L_025e:;
    cur_val = (uint16_t)(0x1U);
    goto L_027e;
L_0265:;
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8A6BU, (uint16_t)(0x414))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x8A6BU, (uint16_t)(0x410))));
    data_seg = (uint16_t)(mem_rd16(0x8A6BU, (uint16_t)(0x412)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    cur_val = (uint16_t)(acc);
L_027e:;
    if ((flags) != (0x1U)) { goto L_0303; }
    acc = ui_status_process(cur_val);
    slot_idx = (uint16_t)(acc);
    if ((slot_idx) == (0xFFFFU)) { goto L_02ac; }
L_0298:;
    acc = (uint16_t)((acc) + 1U);
    tmp_val = (uint16_t)(acc);
L_029c:;
    acc = exec_cmd_056_meas_db_coord(frame_bp - 0x28, 0x1130U);
    goto L_033b;
L_02ac:;
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8A6BU, (uint16_t)(0x416))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x8A6BU, (uint16_t)(0x40c))));
    data_seg = (uint16_t)(mem_rd16(0x8A6BU, (uint16_t)(0x40e)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0xFFFFU));
    if ((cur_val) != (0x1U)) { goto L_02d1; }
    cur_val = (uint16_t)(0x0U);
    goto L_02e3;
L_02d1:;
    acc = call_bank1_api(0x8AADU, 0x0000U, frame_bp - 0x28, 0x1130U, 0U, 0U); /* display_panel_reconfigure */
    cur_val = (uint16_t)(0x1U);
L_02e3:;
    acc = ui_panel_ipc_send();
    acc = ui_status_process(cur_val);
    slot_idx = (uint16_t)(acc);
    if ((int16_t)(slot_idx) >= (int16_t)(0x0U)) { goto L_0298; }
    tmp_val = (uint16_t)(0xFFFFU);
    goto L_029c;
L_0303:;
    acc = ui_status_process(cur_val);
    slot_idx = (uint16_t)(acc);
    if ((slot_idx) != (0xFFFFU)) { goto L_0328; }
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0144U));
    if ((acc) != (0x2U)) { goto L_0328; }
    acc = ui_panel_ipc_send();
L_0328:;
    acc = param_scale_a_set(cur_val, 0U, frame_bp - 4, 0x1130U);
L_033b:;
    acc = meas_db_process_2(range_lo, range_hi, err_code);
L_034c:;
    return acc;
}

/* ============================================================================
 * 8A6B:0352 (phys 0x8AA02..0x8AA5A, size=89B)
 * UI status bar updater: process
 * ============================================================================ */
uint16_t ui_status_process(uint16_t win_id)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8A6BU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)slot_idx; (void)status; (void)tmp_val; (void)data_reg;
    status = (uint16_t)(0x0U);
    slot_idx = (uint16_t)(0x0U);
L_0364:;
    acc = param_db_dispatch(acc, 0x1U, frame_bp - 2, 0x1130U, frame_bp - 4, 0x1130U);
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_03a2; }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8A6BU, (uint16_t)(0x414))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x8A6BU, (uint16_t)(0x410))));
    data_seg = (uint16_t)(mem_rd16(0x8A6BU, (uint16_t)(0x412)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    tmp_val = (uint16_t)(acc);
    if ((acc) != (win_id)) { goto L_0364; }
    acc = (uint16_t)(cur_val);
    goto L_03a5;
L_03a2:;
    acc = (uint16_t)(0xFFFFU);
L_03a5:;
    return acc;
}

/* ============================================================================
 * 8A6B:03AB (phys 0x8AA5B..0x8AAAC, size=82B)
 * Executive command opcode 108 handler: UI status bar updater (query_param)
 * ============================================================================ */
uint16_t exec_cmd_108_ui_status_query_param(void)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)cur_val;
    status = (uint16_t)(0x0U);
L_03b8:;
    if ((int16_t)(status) > (int16_t)(0x7U)) { goto L_03f7; }
    slot_idx = (uint16_t)(0x1U);
    acc = call_bank1_api(0xAAE8U, 0x0009U, acc, 0x1U, status, frame_bp - 4); /* param_db_get */
    if ((slot_idx) != (0x0U)) { goto L_03f2; }
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) + 1U);
    cur_val = (uint16_t)(acc);
    acc = exec_cmd_066_ui_status_update_param(frame_bp - 0x26, 0x1130U);
L_03f2:;
    status = (uint16_t)((status) + 1U);
    goto L_03b8;
L_03f7:;
    return acc;
}

/* ============================================================================
 * 8B27:0000 (phys 0x8B270..0x8B29A, size=43B)
 * Executive command opcode 341,342 handler: UI full-panel refresh coordinator (process)
 * ============================================================================ */
uint16_t exec_cmd_341_ui_refresh_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8B27U;
    (void)msg_off; (void)msg_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    if ((acc) != (0x155U)) { goto L_0017; }
    acc = ui_refresh_all_primary();
    goto L_0027;
L_0017:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    if ((acc) != (0x156U)) { goto L_0027; }
    acc = ui_refresh_all_secondary();
L_0027:;
    return acc;
}

/* ============================================================================
 * 8B27:002B (phys 0x8B29B..0x8B358, size=190B)
 * Refresh primary front-panel UI controls and readouts
 * ============================================================================ */
uint16_t ui_refresh_all_primary(void)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8B27U;
    (void)data_reg;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0142U));
    status = (uint16_t)(acc);
    if ((mem_rd16(0x264BU, 0x001EU)) != (0x0U)) { goto L_004a; }
    goto L_00e3;
L_004a:;
    limit_val = (uint16_t)(0x0U);
L_004f:;
    dst_reg = (uint16_t)(0x0144U);
    data_seg = 0x3C00U;
    acc = (uint16_t)(limit_val);
    if ((int16_t)(acc) < (int16_t)(mem_rd16(0x3C00U, 0x0144U))) { goto L_005e; }
    goto L_00e3;
L_005e:;
    status = (uint16_t)((status) ^ (acc));
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B27U, (uint16_t)(0x298))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x8B27U, (uint16_t)(0x294))));
    data_seg = (uint16_t)(mem_rd16(0x8B27U, (uint16_t)(0x296)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    slot_idx = (uint16_t)(acc);
    if ((slot_idx) == (0xFFFFU)) { goto L_00dd; }
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x1U, 0xFU, slot_idx, frame_bp - 8); /* param_db_get */
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x5U, 0x20U, slot_idx, frame_bp - 6); /* param_db_get */
    if ((tmp_val) == (0x2U)) { goto L_00c2; }
    if ((tmp_val) != (0x3U)) { goto L_00cf; }
    if ((cur_val) != (0x1U)) { goto L_00cf; }
L_00c2:;
    acc = ui_panel_fpu_scale(status, 0U);
    goto L_00da;
L_00cf:;
    acc = ui_panel_fpu_scale_2(status, 0U);
L_00da:;
L_00dd:;
    limit_val = (uint16_t)((limit_val) + 1U);
    goto L_004f;
L_00e3:;
    return acc;
}

/* ============================================================================
 * 8B27:00E9 (phys 0x8B359..0x8B4F6, size=414B)
 * Refresh secondary front-panel UI status indicators
 * ============================================================================ */
uint16_t ui_refresh_all_secondary(void)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8B27U;
    (void)data_reg;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0142U));
    status = (uint16_t)(acc);
    if ((mem_rd16(0x264BU, 0x0020U)) != (0x0U)) { goto L_0108; }
    goto L_0281;
L_0108:;
    cur_val = (uint16_t)(0x0U);
L_010d:;
    dst_reg = (uint16_t)(0x0144U);
    data_seg = 0x3C00U;
    acc = (uint16_t)(cur_val);
    if ((int16_t)(acc) < (int16_t)(mem_rd16(0x3C00U, 0x0144U))) { goto L_011c; }
    goto L_01ce;
L_011c:;
    status = (uint16_t)((status) ^ (acc));
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8B27U, (uint16_t)(0x298))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x8B27U, (uint16_t)(0x294))));
    data_seg = (uint16_t)(mem_rd16(0x8B27U, (uint16_t)(0x296)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    slot_idx = (uint16_t)(acc);
    if ((slot_idx) == (0xFFFFU)) { goto L_01bd; }
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x5U, 0x1U, slot_idx, frame_bp - 0xa); /* param_db_get */
    if ((limit_val) != (0x1U)) { goto L_01bd; }
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x1U, 0x10U, slot_idx, frame_bp - 8); /* param_db_get */
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x5U, 0x20U, slot_idx, frame_bp - 0xe); /* param_db_get */
    if ((tmp_val) == (0x2U)) { goto L_019e; }
    if ((tmp_val) != (0x3U)) { goto L_01af; }
    if ((attr_val) != (0x1U)) { goto L_01af; }
L_019e:;
    acc = ui_panel_fpu_scale(status, 0x1U);
L_01aa:;
    goto L_01c8;
L_01af:;
    acc = ui_panel_fpu_scale_2(status, 0x1U);
    goto L_01aa;
L_01bd:;
    acc = ui_panel_dispatch(status);
L_01c8:;
    cur_val = (uint16_t)((cur_val) + 1U);
    goto L_010d;
L_01ce:;
    slot_idx = (uint16_t)(0x0U);
L_01d3:;
    if ((int16_t)(slot_idx) < (int16_t)(0x8U)) { goto L_01dc; }
    goto L_0281;
L_01dc:;
    step_cnt = (uint16_t)(0x1U);
    acc = call_bank1_api(0xAAE8U, 0x0009U, acc, 0x1U, slot_idx, frame_bp - 0xc); /* param_db_get */
    if ((step_cnt) != (0x0U)) { goto L_027b; }
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x5U, 0x1U, slot_idx, frame_bp - 0xa); /* param_db_get */
    if ((limit_val) != (0x1U)) { goto L_0270; }
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x1U, 0x10U, slot_idx, frame_bp - 8); /* param_db_get */
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x5U, 0x20U, slot_idx, frame_bp - 0xe); /* param_db_get */
    if ((tmp_val) == (0x2U)) { goto L_025c; }
    if ((tmp_val) != (0x3U)) { goto L_0266; }
    if ((attr_val) != (0x1U)) { goto L_0266; }
L_025c:;
    acc = ui_panel_fpu_calc(slot_idx);
    goto L_0278;
L_0266:;
    acc = ui_panel_fpu_scale_3(slot_idx);
    goto L_0278;
L_0270:;
    acc = ui_panel_dispatch_2(slot_idx);
L_0278:;
L_027b:;
    slot_idx = (uint16_t)((slot_idx) + 1U);
    goto L_01d3;
L_0281:;
    return acc;
}
