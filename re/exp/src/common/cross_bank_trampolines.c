/**
 * @file cross_bank_trampolines.c
 * @brief Tektronix 11801 Executive Processor — Cross-Bank ROM Trampolines &
 *        Display Subsystem (DSY) Task 08 / Banked Service Shims.
 *
 * Covers Common segments EEB5..EFD0 (cross-bank call trampolines between Bank 0
 * and Bank 1) and FAD2..FC69 (banked math/UI shims and Task 08 DSY manager).
 */

#include "../include/hw_regs.h"
#include "common_internal.h"

/* ============================================================================
 * Decompiled Common ROM Functions (81 functions)
 * Reconstructed from firmware/exp_bank0_80286.bin (0xE0000..0xFFFFF).
 * ============================================================================ */

/**
 * @brief call_bank1_param_db_get @ EEB5:0000 (phys 0xEEB50, 61 B, 25 insns)
 *        Cross-bank trampoline to Bank 1 param_db_get (AAE8:0009)
 */
uint16_t call_bank1_param_db_get(uint16_t class_id, uint16_t param_id, uint16_t index, uint16_t out_off, uint16_t out_seg)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank1_param_db_get(class_id, param_id, index, out_off, out_seg);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank1_wfm_fpu_eval @ EEB5:003D (phys 0xEEB8D, 78 B, 30 insns)
 *        Cross-bank trampoline to Bank 1 waveform FPU evaluator (8B51:0CBC)
 */
uint16_t call_bank1_wfm_fpu_eval(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e, uint16_t arg_f, uint16_t arg_g, uint16_t arg_h)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank1_wfm_fpu_eval(arg_a, arg_b, arg_c, arg_d, arg_e, arg_f, arg_g, arg_h);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank1_tbc_stop_and_sync @ EEB5:008B (phys 0xEEBDB, 51 B, 21 insns)
 *        Cross-bank trampoline to Bank 1 tbc_stop_and_sync (D035:0000)
 */
uint16_t call_bank1_tbc_stop_and_sync(void)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank1_tbc_stop_and_sync();
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank1_tbc_resume_sync @ EEB5:00BE (phys 0xEEC0E, 49 B, 21 insns)
 *        Cross-bank trampoline to Bank 1 TBC resume/sync helper (D035:004E)
 */
uint16_t call_bank1_tbc_resume_sync(uint16_t arg_a)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank1_tbc_resume_sync(arg_a);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank1_param_db_query_range @ EEB5:00EF (phys 0xEEC3F, 72 B, 28 insns)
 *        Cross-bank trampoline to Bank 1 parameter range query (AAE8:0077)
 */
uint16_t call_bank1_param_db_query_range(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e, uint16_t arg_f)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank1_param_db_query_range(arg_a, arg_b, arg_c, arg_d, arg_e, arg_f);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank1_meas_class_get_attr @ EEB5:0137 (phys 0xEEC87, 61 B, 25 insns)
 *        Cross-bank trampoline to Bank 1 measurement class attribute query (8112:00A2)
 */
uint16_t call_bank1_meas_class_get_attr(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank1_meas_class_get_attr(arg_a, arg_b, arg_c, arg_d, arg_e);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank1_meas_class_get_limits @ EEB5:0174 (phys 0xEECC4, 61 B, 25 insns)
 *        Cross-bank trampoline to Bank 1 measurement class limits query (81F6:00AC)
 */
uint16_t call_bank1_meas_class_get_limits(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank1_meas_class_get_limits(arg_a, arg_b, arg_c, arg_d, arg_e);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank1_comm_exec_bridge @ EEB5:01B1 (phys 0xEED01, 125 B, 45 insns)
 *        Cross-bank bridge dispatching remote command line & response
 */
uint16_t call_bank1_comm_exec_bridge(uint16_t arg_a, uint16_t arg_b)
{
    (void)arg_b;
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    uint16_t stk_sp = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    acc = (uint16_t)switch_rom_bank(1U);
    slot_a = (uint16_t)(acc);
    src = (uint16_t)(mem_read16(0xEEB5U, 0x7F2U));
    seg_es = mem_read16(0xEEB5U, (uint16_t)(0x7F2U + 2U));
    dst = (uint16_t)(mem_read16(0xEEB5U, 0x7EEU));
    seg_ds = mem_read16(0xEEB5U, (uint16_t)(0x7EEU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(mem_read16(seg_es, src))) { goto L_002D; }
    acc = (uint16_t)(1U);
    goto L_002F;
L_002D:
    acc = (uint16_t)(acc - acc);
L_002F:
    slot_b = (uint16_t)(acc);
    acc = (uint16_t)switch_rom_bank(slot_a);
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)switch_rom_bank(acc);
    slot_a = (uint16_t)(acc);
    if ((uint16_t)(slot_b) == (uint16_t)(0U)) { goto L_005E; }
    acc = (uint16_t)comm_parse_command_line(0U);
    goto L_0069;
L_005E:
    acc = (uint16_t)comm_format_and_send_reply(arg_a);
L_0069:
    stk_sp = (uint16_t)(stk_sp + 4U);
    acc = (uint16_t)switch_rom_bank(slot_a);
    return acc;
}

/**
 * @brief call_bank0_meas_ui_dispatch @ EEB5:022E (phys 0xEED7E, 57 B, 24 insns)
 *        Cross-bank trampoline to Bank 0 measurement UI dispatcher (B401:0000)
 */
uint16_t call_bank0_meas_ui_dispatch(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank0_meas_ui_dispatch(arg_a, arg_b, arg_c, arg_d);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank0_meas_ui_format_val @ EEB5:0267 (phys 0xEEDB7, 57 B, 24 insns)
 *        Cross-bank trampoline to Bank 0 measurement UI value formatter (B401:019B)
 */
uint16_t call_bank0_meas_ui_format_val(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank0_meas_ui_format_val(arg_a, arg_b, arg_c, arg_d);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank0_meas_ui_reset_state @ EEB5:02A0 (phys 0xEEDF0, 51 B, 22 insns)
 *        Cross-bank trampoline to Bank 0 measurement UI state reset (B401:0776)
 */
uint16_t call_bank0_meas_ui_reset_state(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank0_meas_ui_reset_state(arg_a, arg_b);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank0_meas_ui_update_label @ EEB5:02D3 (phys 0xEEE23, 65 B, 26 insns)
 *        Cross-bank trampoline to Bank 0 measurement UI label updater (B401:06A2)
 */
uint16_t call_bank0_meas_ui_update_label(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank0_meas_ui_update_label(arg_a, arg_b, arg_c, arg_d);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank0_hardcopy_start_job @ EEB8:02E4 (phys 0xEEE64, 51 B, 22 insns)
 *        Cross-bank trampoline to Bank 0 hardcopy job start (B0FE:08E8)
 */
uint16_t call_bank0_hardcopy_start_job(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank0_hardcopy_start_job(arg_a, arg_b);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank0_hardcopy_set_pen @ EEB8:0317 (phys 0xEEE97, 51 B, 22 insns)
 *        Cross-bank trampoline to Bank 0 plotter pen select (B0FE:0CDD)
 */
uint16_t call_bank0_hardcopy_set_pen(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank0_hardcopy_set_pen(arg_a, arg_b);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank0_hardcopy_move_abs @ EEB8:034A (phys 0xEEECA, 51 B, 22 insns)
 *        Cross-bank trampoline to Bank 0 plotter absolute move (B0FE:0CF8)
 */
uint16_t call_bank0_hardcopy_move_abs(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank0_hardcopy_move_abs(arg_a, arg_b);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank0_hardcopy_draw_vec @ EEB8:037D (phys 0xEEEFD, 51 B, 22 insns)
 *        Cross-bank trampoline to Bank 0 plotter vector draw (B0FE:0D13)
 */
uint16_t call_bank0_hardcopy_draw_vec(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank0_hardcopy_draw_vec(arg_a, arg_b);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank0_hardcopy_draw_text @ EEF3:0000 (phys 0xEEF30, 51 B, 22 insns)
 *        Cross-bank trampoline to Bank 0 plotter text draw (B0FE:0D2E)
 */
uint16_t call_bank0_hardcopy_draw_text(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank0_hardcopy_draw_text(arg_a, arg_b);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank0_hardcopy_set_clip @ EEB8:03E3 (phys 0xEEF63, 51 B, 22 insns)
 *        Cross-bank trampoline to Bank 0 plotter clip window (B0FE:0D48)
 */
uint16_t call_bank0_hardcopy_set_clip(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank0_hardcopy_set_clip(arg_a, arg_b);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank0_hardcopy_draw_grid @ EEB8:0416 (phys 0xEEF96, 51 B, 22 insns)
 *        Cross-bank trampoline to Bank 0 plotter graticule draw (B0FE:0D63)
 */
uint16_t call_bank0_hardcopy_draw_grid(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank0_hardcopy_draw_grid(arg_a, arg_b);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank0_hardcopy_end_page @ EEB8:0449 (phys 0xEEFC9, 51 B, 22 insns)
 *        Cross-bank trampoline to Bank 0 plotter page finish (B0FE:0D7E)
 */
uint16_t call_bank0_hardcopy_end_page(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank0_hardcopy_end_page(arg_a, arg_b);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank0_hardcopy_abort_job @ EEB8:047C (phys 0xEEFFC, 51 B, 22 insns)
 *        Cross-bank trampoline to Bank 0 hardcopy abort handler (B0FE:0AB6)
 */
uint16_t call_bank0_hardcopy_abort_job(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank0_hardcopy_abort_job(arg_a, arg_b);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank0_hardcopy_poll_status @ EEB5:04DF (phys 0xEF02F, 51 B, 22 insns)
 *        Cross-bank trampoline to Bank 0 hardcopy status poll (B0FE:0B59)
 */
uint16_t call_bank0_hardcopy_poll_status(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank0_hardcopy_poll_status(arg_a, arg_b);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank1_scale_vert_fpu_a @ EEB5:0512 (phys 0xEF062, 65 B, 27 insns)
 *        Cross-bank FPU trampoline to Bank 1 vertical scale helper A (CF28:0444)
 */
double call_bank1_scale_vert_fpu_a(double input_val, uint16_t arg_a)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    double result = bank1_scale_vert_fpu_a(input_val, arg_a);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank1_scale_vert_fpu_b @ EEB8:0523 (phys 0xEF0A3, 65 B, 27 insns)
 *        Cross-bank FPU trampoline to Bank 1 vertical scale helper B (CF28:0402)
 */
double call_bank1_scale_vert_fpu_b(double input_val, uint16_t arg_a)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    double result = bank1_scale_vert_fpu_b(input_val, arg_a);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank1_cal_disp_fpu_a @ EEB8:0564 (phys 0xEF0E4, 68 B, 28 insns)
 *        Cross-bank FPU trampoline to Bank 1 calibration display math A (CF28:033C)
 */
double call_bank1_cal_disp_fpu_a(double input_val, uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    double result = bank1_cal_disp_fpu_a(input_val, arg_a, arg_b, arg_c, arg_d, arg_e);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank1_cal_disp_fpu_b @ EEB5:05D8 (phys 0xEF128, 68 B, 28 insns)
 *        Cross-bank FPU trampoline to Bank 1 calibration display math B (CF28:037E)
 */
double call_bank1_cal_disp_fpu_b(double input_val, uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    double result = bank1_cal_disp_fpu_b(input_val, arg_a, arg_b, arg_c, arg_d, arg_e);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank1_cal_disp_fpu_c @ EEB5:061C (phys 0xEF16C, 68 B, 28 insns)
 *        Cross-bank FPU trampoline to Bank 1 calibration display math C (CF28:03C0)
 */
double call_bank1_cal_disp_fpu_c(double input_val, uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    double result = bank1_cal_disp_fpu_c(input_val, arg_a, arg_b, arg_c, arg_d, arg_e);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank1_cal_disp_fpu_d @ EF1B:0000 (phys 0xEF1B0, 68 B, 28 insns)
 *        Cross-bank FPU trampoline to Bank 1 calibration display math D (CF28:0486)
 */
double call_bank1_cal_disp_fpu_d(double input_val, uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    double result = bank1_cal_disp_fpu_d(input_val, arg_a, arg_b, arg_c, arg_d, arg_e);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank1_ui_panel_fpu_a @ EEB5:06A4 (phys 0xEF1F4, 68 B, 28 insns)
 *        Cross-bank FPU trampoline to Bank 1 UI panel math helper A (CF28:04C8)
 */
double call_bank1_ui_panel_fpu_a(double input_val, uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    double result = bank1_ui_panel_fpu_a(input_val, arg_a, arg_b, arg_c, arg_d, arg_e);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank1_ui_panel_fpu_b @ EEB5:06E8 (phys 0xEF238, 68 B, 28 insns)
 *        Cross-bank FPU trampoline to Bank 1 UI panel math helper B (CF28:050A)
 */
double call_bank1_ui_panel_fpu_b(double input_val, uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    double result = bank1_ui_panel_fpu_b(input_val, arg_a, arg_b, arg_c, arg_d, arg_e);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank1_exec_cmd_fpu_eval @ EEB5:072C (phys 0xEF27C, 68 B, 28 insns)
 *        Cross-bank FPU trampoline to Bank 1 executive command math eval (B251:062C)
 */
double call_bank1_exec_cmd_fpu_eval(double input_val, uint16_t arg_a, uint16_t arg_b)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    double result = bank1_exec_cmd_fpu_eval(input_val, arg_a, arg_b);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank1_scale_get_factor @ EEB5:0770 (phys 0xEF2C0, 66 B, 26 insns)
 *        Cross-bank trampoline to Bank 1 scale factor query (BADA:0145)
 */
uint16_t call_bank1_scale_get_factor(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank1_scale_get_factor(arg_a, arg_b, arg_c, arg_d);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank1_wfm_get_record @ EEB5:07B2 (phys 0xEF302, 78 B, 28 insns)
 *        Cross-bank trampoline to Bank 1 waveform record descriptor query (C99A:0796)
 */
uint16_t call_bank1_wfm_get_record(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank1_wfm_get_record(arg_a, arg_b);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief comm_format_and_send_reply @ EF35:0000 (phys 0xEF350, 1664 B, 407 insns)
 *        Format and transmit remote GPIB/RS-232 response packet
 */
uint16_t comm_format_and_send_reply(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    uint16_t slot_f = 0U;
    uint16_t slot_g = 0U;
    uint16_t slot_h = 0U;
    uint16_t slot_i = 0U;
    uint16_t slot_j = 0U;
    uint16_t slot_k = 0U;
    uint16_t slot_l = 0U;
    (void)slot_c;
    (void)slot_i;
    (void)slot_l;
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc + 5U);
    if ((uint16_t)(acc) <= (uint16_t)(5U)) { goto L_0018; }
    goto L_03AC;
L_0018:
    acc = (uint16_t)(acc << (1U & 0x1FU));
    base = (uint16_t)(acc);
    return acc;
    cnt = (uint16_t)(cnt + mem_read16(seg_ss, (uint16_t)(frame_bp + src)));
    base = set_hi8(base, (uint8_t)(hi8(base) + mem_read8(seg_ss, (uint16_t)(frame_bp + dst + 1U))));
    frame_bp = (uint16_t)(frame_bp + mem_read16(seg_ds, 0xA400U));
    acc = (uint16_t)(mem_read16(seg_ds, 0x702U));
    data = (uint16_t)(mem_read16(0xEF35U, 0x704U));
    dst = (uint16_t)(mem_read16(0xEF35U, 0x6FEU));
    seg_ds = mem_read16(0xEF35U, (uint16_t)(0x6FEU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    acc = (uint16_t)(mem_read16(0xEF35U, 0x702U));
    data = (uint16_t)(mem_read16(0xEF35U, 0x704U));
    dst = (uint16_t)(mem_read16(0xEF35U, 0x706U));
    seg_ds = mem_read16(0xEF35U, (uint16_t)(0x706U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    base = (uint16_t)(mem_read16(0xEF35U, 0x706U));
    seg_es = mem_read16(0xEF35U, (uint16_t)(0x706U + 2U));
    dst = (uint16_t)(mem_read16(seg_es, base));
    seg_ds = mem_read16(seg_es, (uint16_t)(base + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0x0400U));
    acc = (uint16_t)(mem_read16(0xEF35U, 0x70EU));
    data = (uint16_t)(mem_read16(0xEF35U, 0x710U));
    dst = (uint16_t)(mem_read16(0xEF35U, 0x70AU));
    seg_ds = mem_read16(0xEF35U, (uint16_t)(0x70AU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    acc = (uint16_t)(mem_read16(0xEF35U, 0x70EU));
    data = (uint16_t)(mem_read16(0xEF35U, 0x710U));
    acc = (uint16_t)(acc + 0x0400U);
    dst = (uint16_t)(mem_read16(0xEF35U, 0x712U));
    seg_ds = mem_read16(0xEF35U, (uint16_t)(0x712U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    acc = (uint16_t)(mem_read16(0xEF35U, 0x70EU));
    data = (uint16_t)(mem_read16(0xEF35U, 0x710U));
    dst = (uint16_t)(mem_read16(0xEF35U, 0x716U));
    seg_ds = mem_read16(0xEF35U, (uint16_t)(0x716U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    acc = (uint16_t)(mem_read16(0xEF35U, 0x70EU));
    data = (uint16_t)(mem_read16(0xEF35U, 0x710U));
    acc = (uint16_t)(acc + 1U);
    dst = (uint16_t)(mem_read16(0xEF35U, 0x71AU));
    seg_ds = mem_read16(0xEF35U, (uint16_t)(0x71AU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    acc = (uint16_t)(mem_read16(0xEF35U, 0x702U));
    data = (uint16_t)(mem_read16(0xEF35U, 0x704U));
    slot_d = (uint16_t)(acc);
    slot_c = (uint16_t)(data);
L_00C5:
    acc = (uint16_t)(mem_read16(0xEF35U, 0x702U));
    data = (uint16_t)(mem_read16(0xEF35U, 0x704U));
    acc = (uint16_t)(acc + 0x0640U);
    if ((uint16_t)(acc) <= (uint16_t)(slot_d)) { goto L_00EA; }
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 14U), (uint16_t)(1U));
    mem_write16(seg_ds, (uint16_t)(dst + 12U), (uint16_t)(0U));
    slot_d = (uint16_t)(slot_d + 0x0010U);
    goto L_00C5;
L_00EA:
    slot_d = (uint16_t)(slot_d - 0x0010U);
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    mem_write16(seg_ds, dst, (uint16_t)(0x300FU));
    acc = (uint16_t)(mem_read16(0xEF35U, 0x702U));
    data = (uint16_t)(mem_read16(0xEF35U, 0x704U));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 4U), (uint16_t)(data));
    dst = (uint16_t)(mem_read16(0xEF35U, 0x71EU));
    seg_ds = mem_read16(0xEF35U, (uint16_t)(0x71EU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    acc = (uint16_t)(mem_read16(0xEF35U, 0x726U));
    data = (uint16_t)(mem_read16(0xEF35U, 0x728U));
    dst = (uint16_t)(mem_read16(0xEF35U, 0x722U));
    seg_ds = mem_read16(0xEF35U, (uint16_t)(0x722U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    acc = (uint16_t)(mem_read16(0xEF35U, 0x72EU));
    data = (uint16_t)(mem_read16(0xEF35U, 0x730U));
    dst = (uint16_t)(mem_read16(0xEF35U, 0x72AU));
    seg_ds = mem_read16(0xEF35U, (uint16_t)(0x72AU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    acc = (uint16_t)(mem_read16(0xEF35U, 0x736U));
    data = (uint16_t)(mem_read16(0xEF35U, 0x738U));
    dst = (uint16_t)(mem_read16(0xEF35U, 0x732U));
    seg_ds = mem_read16(0xEF35U, (uint16_t)(0x732U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    dst = (uint16_t)(mem_read16(0xEF35U, 0x73AU));
    seg_ds = mem_read16(0xEF35U, (uint16_t)(0x73AU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
    acc = (uint16_t)(mem_read16(0xEF35U, 0x742U));
    data = (uint16_t)(mem_read16(0xEF35U, 0x744U));
    dst = (uint16_t)(mem_read16(0xEF35U, 0x73EU));
    seg_ds = mem_read16(0xEF35U, (uint16_t)(0x73EU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    dst = (uint16_t)(mem_read16(0xEF35U, 0x746U));
    seg_ds = mem_read16(0xEF35U, (uint16_t)(0x746U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xEF35U, 0x74AU));
    seg_ds = mem_read16(0xEF35U, (uint16_t)(0x74AU + 2U));
    mem_write8(seg_ds, dst, (uint8_t)(0x3BU));
    return acc;
    dst = (uint16_t)(mem_read16(0xEF35U, 0x746U));
    seg_ds = mem_read16(0xEF35U, (uint16_t)(0x746U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xEF35U, 0x74AU));
    seg_ds = mem_read16(0xEF35U, (uint16_t)(0x74AU + 2U));
    mem_write8(seg_ds, dst, (uint8_t)(0x3BU));
    dst = (uint16_t)(mem_read16(0xEF35U, 0x74EU));
    seg_ds = mem_read16(0xEF35U, (uint16_t)(0x74EU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
    acc = (uint16_t)(acc - acc);
    base = (uint16_t)(mem_read16(0xEF35U, 0x752U));
    seg_ds = mem_read16(0xEF35U, (uint16_t)(0x752U + 2U));
    dst = (uint16_t)(mem_read16(seg_ds, base));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    acc = (uint16_t)(mem_read16(0xEF35U, (uint16_t)(dst + 0x784U)));
    acc = (uint16_t)(acc + 1U);
    acc = (uint16_t)comm_tx_flush_with_wait(acc, slot_b, seg_ss, acc, mem_read16(0xEF35U, 0x756U));
    if ((acc) == 0U) { goto L_01C6; }
    return acc;
L_01C6:
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    slot_b = (uint16_t)(slot_b + 1U);
    base = (uint16_t)(mem_read16(0xEF35U, 0x742U));
    seg_es = mem_read16(0xEF35U, (uint16_t)(0x742U + 2U));
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_es, base)));
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    base = (uint16_t)(mem_read16(0xEF35U, 0x752U));
    seg_ds = mem_read16(0xEF35U, (uint16_t)(0x752U + 2U));
    dst = (uint16_t)(mem_read16(seg_ds, base));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(mem_read16(seg_ds, base));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
L_01F4:
    acc = (uint16_t)str_ncopy_far(slot_b, slot_a, 0U, 0U, 0U);
    acc = (uint16_t)rs232_tx_enable_irq();
    return acc;
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    if ((uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U))) != (uint16_t)(0U)) { goto L_0255; }
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)comm_tx_flush_with_wait(1U, slot_b, seg_ss, acc, mem_read16(0xEF35U, 0x756U));
    if ((acc) == 0U) { goto L_0241; }
L_0235:
    dst = (uint16_t)(mem_read16(0xEF35U, 0x746U));
    seg_ds = mem_read16(0xEF35U, (uint16_t)(0x746U + 2U));
L_023A:
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    return acc;
L_0241:
    base = (uint16_t)(mem_read16(0xEF35U, 0x742U));
    seg_es = mem_read16(0xEF35U, (uint16_t)(0x742U + 2U));
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_es, base)));
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
L_024E:
    acc = (uint16_t)rs232_tx_enable_irq();
    goto L_02AF;
L_0255:
    dst = (uint16_t)(mem_read16(0xEF35U, 0x746U));
    seg_ds = mem_read16(0xEF35U, (uint16_t)(0x746U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(1U)) { goto L_029B; }
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)comm_tx_flush_with_wait(2U, slot_b, seg_ss, acc, mem_read16(0xEF35U, 0x756U));
    if ((acc) != 0U) { goto L_0235; }
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    slot_b = (uint16_t)(slot_b + 1U);
    base = (uint16_t)(mem_read16(0xEF35U, 0x742U));
    seg_es = mem_read16(0xEF35U, (uint16_t)(0x742U + 2U));
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_es, base)));
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    dst = (uint16_t)(slot_b);
    mem_write8(seg_ds, dst, (uint8_t)(0x3BU));
    goto L_024E;
L_029B:
    dst = (uint16_t)(mem_read16(0xEF35U, 0x75AU));
    seg_ds = mem_read16(0xEF35U, (uint16_t)(0x75AU + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_02AF; }
    vrtx_delay_ms(mem_read16(seg_ds, dst));
L_02AF:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 14U)));
    acc = (uint16_t)(acc - 1U);
    src = (uint16_t)(acc);
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x10U)));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x12U)));
    slot_l = (uint16_t)(acc);
    slot_k = (uint16_t)(data);
    base = (uint16_t)(src);
    base = (uint16_t)(base + acc);
    seg_es = (uint16_t)(slot_k);
    dst = (uint16_t)(mem_read16(0xEF35U, 0x742U));
    seg_ds = mem_read16(0xEF35U, (uint16_t)(0x742U + 2U));
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_es, base)));
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    if ((int16_t)(src) <= 0) { goto L_0318; }
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)comm_tx_flush_with_wait(src, slot_b, seg_ss, acc, mem_read16(0xEF35U, 0x756U));
    if ((acc) == 0U) { goto L_02FB; }
    goto L_0235;
L_02FB:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)str_ncopy_far(slot_b, slot_a, mem_read16(seg_ds, (uint16_t)(dst + 0x10U)), mem_read16(seg_ds, (uint16_t)(dst + 0x12U)), src);
    acc = (uint16_t)rs232_tx_enable_irq();
L_0318:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    if ((uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 6U))) != (uint16_t)(0U)) { goto L_035F; }
    dst = (uint16_t)(mem_read16(0xEF35U, 0x746U));
    seg_ds = mem_read16(0xEF35U, (uint16_t)(0x746U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    acc = (uint16_t)(acc - acc);
    base = (uint16_t)(mem_read16(0xEF35U, 0x752U));
    seg_ds = mem_read16(0xEF35U, (uint16_t)(0x752U + 2U));
    dst = (uint16_t)(mem_read16(seg_ds, base));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    acc = (uint16_t)(mem_read16(0xEF35U, (uint16_t)(dst + 0x784U)));
    acc = (uint16_t)(acc + 1U);
    acc = (uint16_t)comm_tx_flush_with_wait(acc, slot_b, seg_ss, acc, mem_read16(0xEF35U, 0x756U));
    if ((uint16_t)(acc) != (uint16_t)(3U)) { goto L_035C; }
    return acc;
L_035C:
    goto L_01C6;
L_035F:
    dst = (uint16_t)(mem_read16(0xEF35U, 0x746U));
    seg_ds = mem_read16(0xEF35U, (uint16_t)(0x746U + 2U));
    return acc;
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    src = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 14U)));
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)comm_tx_flush_with_wait(src, slot_b, seg_ss, acc, mem_read16(0xEF35U, 0x756U));
    if ((acc) == 0U) { goto L_038F; }
    goto L_0235;
L_038F:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    goto L_01F4;
    dst = (uint16_t)(mem_read16(0xEF35U, 0x75EU));
    seg_ds = mem_read16(0xEF35U, (uint16_t)(0x75EU + 2U));
    goto L_023A;
    dst = (uint16_t)(mem_read16(0xEF35U, 0x75EU));
    seg_ds = mem_read16(0xEF35U, (uint16_t)(0x75EU + 2U));
    return acc;
L_03AC:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    if ((uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U))) != (uint16_t)(0U)) { goto L_03C8; }
    dst = (uint16_t)(mem_read16(0xEF35U, 0x74AU));
    seg_ds = mem_read16(0xEF35U, (uint16_t)(0x74AU + 2U));
    mem_write8(seg_ds, dst, (uint8_t)(0x2CU));
    dst = (uint16_t)(mem_read16(0xEF35U, 0x74EU));
    seg_ds = mem_read16(0xEF35U, (uint16_t)(0x74EU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    goto L_03F7;
L_03C8:
    dst = (uint16_t)(mem_read16(0xEF35U, 0x74AU));
    seg_ds = mem_read16(0xEF35U, (uint16_t)(0x74AU + 2U));
    mem_write8(seg_ds, dst, (uint8_t)(0x3BU));
    dst = (uint16_t)(mem_read16(0xEF35U, 0x74EU));
    seg_ds = mem_read16(0xEF35U, (uint16_t)(0x74EU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
    dst = (uint16_t)(mem_read16(0xEF35U, 0x746U));
    seg_ds = mem_read16(0xEF35U, (uint16_t)(0x746U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_03F7; }
    dst = (uint16_t)(mem_read16(0xEF35U, 0x75AU));
    seg_ds = mem_read16(0xEF35U, (uint16_t)(0x75AU + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_03F7; }
    vrtx_delay_ms(mem_read16(seg_ds, dst));
L_03F7:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xEF35U, 0x766U)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)(acc + mem_read16(0xEF35U, 0x762U));
    data = (uint16_t)(mem_read16(0xEF35U, 0x764U));
    slot_j = (uint16_t)(acc);
    slot_i = (uint16_t)(data);
    dst = (uint16_t)(mem_read16(0xEF35U, 0x746U));
    seg_ds = mem_read16(0xEF35U, (uint16_t)(0x746U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(1U)) { goto L_0464; }
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)comm_tx_flush_with_wait(2U, slot_b, seg_ss, acc, mem_read16(0xEF35U, 0x756U));
    if ((acc) == 0U) { goto L_0442; }
    goto L_0235;
L_0442:
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    slot_b = (uint16_t)(slot_b + 1U);
    base = (uint16_t)(mem_read16(0xEF35U, 0x742U));
    seg_es = mem_read16(0xEF35U, (uint16_t)(0x742U + 2U));
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_es, base)));
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    base = (uint16_t)(mem_read16(0xEF35U, 0x74AU));
    seg_es = mem_read16(0xEF35U, (uint16_t)(0x74AU + 2U));
    dst = (uint16_t)(slot_b);
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_es, base)));
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    acc = (uint16_t)rs232_tx_enable_irq();
L_0464:
    dst = (uint16_t)(mem_read16(0xEF35U, 0x746U));
    seg_ds = mem_read16(0xEF35U, (uint16_t)(0x746U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_047B; }
    dst = (uint16_t)(mem_read16(0xEF35U, 0x74AU));
    seg_ds = mem_read16(0xEF35U, (uint16_t)(0x74AU + 2U));
    if ((uint8_t)(mem_read8(seg_ds, dst)) == (uint8_t)(0x3BU)) { goto L_047B; }
    return acc;
L_047B:
    dst = (uint16_t)(mem_read16(0xEF35U, 0x74EU));
    seg_ds = mem_read16(0xEF35U, (uint16_t)(0x74EU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
    acc = (uint16_t)(slot_h);
    slot_g = (uint16_t)(acc);
    slot_f = (uint16_t)(data);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 4U)));
    slot_e = (uint16_t)(acc);
    dst = (uint16_t)(mem_read16(0xEF35U, 0x75EU));
    seg_ds = mem_read16(0xEF35U, (uint16_t)(0x75EU + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_04B8; }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xEF35U, 0x766U)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst + mem_read16(0xEF35U, 0x768U));
    seg_ds = (uint16_t)(mem_read16(0xEF35U, 0x76AU));
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    goto L_04CF;
L_04B8:
    acc = (uint16_t)(slot_e);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xEF35U, 0x766U)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst + mem_read16(0xEF35U, 0x768U));
    seg_ds = (uint16_t)(mem_read16(0xEF35U, 0x76AU));
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 4U)));
L_04CF:
    acc = (uint16_t)(slot_e);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xEF35U, 0x766U)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst + mem_read16(0xEF35U, 0x768U));
    seg_ds = (uint16_t)(mem_read16(0xEF35U, 0x76AU));
    acc = (uint16_t)memchr_far_index(slot_g, slot_f, mem_read16(seg_ds, (uint16_t)(dst + 6U)));
    acc = (uint16_t)(src);
    slot_g = (uint16_t)(slot_g + acc);
    dst = (uint16_t)(slot_j);
    seg_ds = seg_ds;
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 8U)));
    base = (uint16_t)(0x051FU);
    cnt = (uint16_t)(4U);
L_0514:
    base = (uint16_t)(base + 1U);
    base = (uint16_t)(base + 1U);
    cnt = (uint16_t)(cnt - 1U);
    if ((cnt != 0U)) { goto L_0514; }
    return acc;
}

/**
 * @brief comm_send_formatted_block @ EEB8:0E50 (phys 0xEF9D0, 288 B, 110 insns)
 *        Copy and transmit formatted remote I/O response block
 */
uint16_t comm_send_formatted_block(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    bool carry_flag = false;
    double fpu_st[8] = { 0.0 };
    base = (uint16_t)(mem_read16(0xEEB8U, 0x752U));
    seg_ds = mem_read16(0xEEB8U, (uint16_t)(0x752U + 2U));
    dst = (uint16_t)(mem_read16(seg_ds, base));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    acc = (uint16_t)(mem_read16(0xEEB8U, (uint16_t)(dst + 0x784U)));
    acc = (uint16_t)(acc + 1U);
    acc = (uint16_t)comm_tx_flush_with_wait(acc, (uint16_t)(frame_bp - 4U), seg_ss, acc, 0U);
    if ((uint16_t)(acc) == (uint16_t)(3U)) { goto L_0078; }
    dst = (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp - 4U)));
    seg_ds = mem_read16(seg_ss, (uint16_t)((uint16_t)(frame_bp - 4U) + 2U));
    mem_write16(seg_ss, (uint16_t)(frame_bp - 4U), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp - 4U)) + 1U));
    base = (uint16_t)(mem_read16(0xEEB8U, 0x742U));
    seg_es = mem_read16(0xEEB8U, (uint16_t)(0x742U + 2U));
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_es, base)));
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    base = (uint16_t)(mem_read16(0xEEB8U, 0x752U));
    seg_ds = mem_read16(0xEEB8U, (uint16_t)(0x752U + 2U));
    dst = (uint16_t)(mem_read16(seg_ds, base));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(mem_read16(seg_ds, base));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    acc = (uint16_t)memchr_far_index(mem_read16(seg_ss, (uint16_t)(frame_bp - 4U)), mem_read16(seg_ss, (uint16_t)(frame_bp - 2U)), mem_read16(0xEEB8U, (uint16_t)(dst + 0x774U)));
    acc = (uint16_t)rs232_tx_enable_irq();
    goto L_006F;
    dst = (uint16_t)(mem_read16(0xEEB8U, 0x746U));
    seg_ds = mem_read16(0xEEB8U, (uint16_t)(0x746U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
L_006F:
    dst = (uint16_t)(mem_read16(0xEEB8U, 0x770U));
    seg_ds = mem_read16(0xEEB8U, (uint16_t)(0x770U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
L_0078:
    return acc;
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0U + (uint16_t)carry_flag));
    rep_movsb_far(seg_es, &dst, seg_ds, &src, &cnt, false);
    mem_write8(0xEEB8U, (uint16_t)(base + src), (uint8_t)(mem_read8(0xEEB8U, (uint16_t)(base + src)) - lo8(acc) - (uint16_t)carry_flag));
    rep_movsb_far(seg_es, &dst, seg_ds, &src, &cnt, false);
    mem_write8(0xEEB8U, (uint16_t)(base + src), (uint8_t)(mem_read8(0xEEB8U, (uint16_t)(base + src)) + lo8(acc) + (uint16_t)carry_flag));
    rep_movsb_far(seg_es, &dst, seg_ds, &src, &cnt, false);
    mem_write8(0xEEB8U, (uint16_t)(base + src), (uint8_t)(mem_read8(0xEEB8U, (uint16_t)(base + src)) + lo8(acc)));
    rep_movsb_far(seg_es, &dst, seg_ds, &src, &cnt, false);
    rep_movsb_far(seg_es, &dst, seg_ds, &src, &cnt, false);
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0U));
    rep_movsb_far(seg_es, &dst, seg_ds, &src, &cnt, false);
    mem_write8(0xEEB8U, (uint16_t)(base + src), (uint8_t)(mem_read8(0xEEB8U, (uint16_t)(base + src)) | lo8(acc)));
    rep_movsb_far(seg_es, &dst, seg_ds, &src, &cnt, false);
    acc = set_lo8(acc, (uint8_t)(lo8(acc) | 0U));
    rep_movsb_far(seg_es, &dst, seg_ds, &src, &cnt, false);
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0U));
    acc = (uint16_t)(mem_read16(seg_ds, 0xA2EU));
    mem_write8(seg_ds, (uint16_t)(base + dst + 0x282EU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst + 0x282EU)) + hi8(acc)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) - 0xDAU));
    cnt = (uint16_t)(cnt - mem_read16(seg_ds, 0xA100U));
    cnt = set_hi8(cnt, (uint8_t)(hi8(cnt) | mem_read8(0xEEB8U, src)));
    fpu_st[0] = (double)mem_read_f32(seg_ss, (uint16_t)(frame_bp + dst)) - fpu_st[0];
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0U + (uint16_t)carry_flag));
    acc = (uint16_t)(mem_read16(seg_ds, 0x2A2EU));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) - 0xDAU));
    data = (uint16_t)(data - mem_read16(seg_ss, (uint16_t)(frame_bp + src)));
    mem_write8(seg_ds, (uint16_t)(base + dst + 0x182EU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst + 0x182EU)) + hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + dst + 0x1E2EU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst + 0x1E2EU)) + hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + dst + 0x1C2EU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst + 0x1C2EU)) + hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + dst + 0x202EU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst + 0x202EU)) + hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + dst + 0x62EU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst + 0x62EU)) + hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + dst + 0x282EU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst + 0x282EU)) + hi8(acc)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) - 0U - (uint16_t)carry_flag));
    mem_write8(seg_ds, (uint16_t)(base + dst + 0xC2EU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst + 0xC2EU)) + hi8(acc)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) - 0xDAU));
    cnt = (uint16_t)(cnt - mem_read16(seg_ds, (uint16_t)(base + src)));
    mem_write8(seg_ds, (uint16_t)(base + dst + 0x2EU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst + 0x2EU)) + hi8(acc)));
    acc = set_hi8(acc, (uint8_t)(hi8(acc) + lo8(acc)));
    rep_stosw_far(seg_es, &dst, acc, &cnt, false);
    acc = set_lo8(acc, (uint8_t)(lo8(acc) | mem_read8(seg_ds, (uint16_t)(base + src))));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    frame_bp = (uint16_t)(frame_bp | mem_read16(seg_ds, dst));
    acc = (uint16_t)(mem_read16(seg_ds, 0x8C2EU));
    acc = (uint16_t)(acc ^ 0x8FEFU);
    acc = (uint16_t)(acc ^ 0x92EFU);
    acc = (uint16_t)(acc ^ 0x95EFU);
    acc = (uint16_t)(acc ^ 0x01EFU);
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + lo8(acc)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src)) + lo8(acc)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src)) + lo8(acc)));
    mem_write8(seg_ds, dst, (uint8_t)(mem_read8(seg_ds, dst) + lo8(cnt)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) | mem_read8(seg_ds, (uint16_t)(base + src))));
    mem_write8(seg_ds, dst, (uint8_t)(mem_read8(seg_ds, dst) + lo8(cnt)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) | mem_read8(seg_ds, (uint16_t)(base + src))));
    cnt = set_lo8(cnt, (uint8_t)(lo8(cnt) | mem_read8(seg_ds, dst)));
    mem_write8(seg_ds, dst, (uint8_t)(mem_read8(seg_ds, dst) + hi8(acc)));
    base = set_hi8(base, (uint8_t)(hi8(base) + hi8(base)));
    return acc;
}

/**
 * @brief comm_tx_queue_drain @ EFAF:0000 (phys 0xEFAF0, 224 B, 70 insns)
 *        Drain pending bytes from remote TX ring buffer
 */
uint16_t comm_tx_queue_drain(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d)
{
    (void)arg_c;
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_cs = 0xEFAFU;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    dst = (uint16_t)(mem_read16(0xEFAFU, 0xC6U));
    seg_ds = mem_read16(0xEFAFU, (uint16_t)(0xC6U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    slot_b = (uint16_t)(slot_b + 0x0010U);
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(0x300FU)) { goto L_0036; }
    acc = (uint16_t)(mem_read16(0xEFAFU, 0xCAU));
    data = (uint16_t)(mem_read16(0xEFAFU, 0xCCU));
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
L_0036:
    dst = (uint16_t)(mem_read16(0xEFAFU, 0xCEU));
    seg_ds = mem_read16(0xEFAFU, (uint16_t)(0xCEU + 2U));
    acc = (uint16_t)(slot_b);
    data = (uint16_t)(slot_a);
    if ((uint16_t)(data) != (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)))) { goto L_004F; }
    if ((uint16_t)(acc) != (uint16_t)(mem_read16(seg_ds, dst))) { goto L_004F; }
L_004A:
    acc = (uint16_t)(1U);
    goto L_00BF;
L_004F:
    if ((uint16_t)(arg_d) != (uint16_t)(0U)) { goto L_006B; }
    acc = (uint16_t)comm_tx_ring_write_bytes(arg_a, arg_b);
    if ((uint16_t)(acc) == (uint16_t)(1U)) { goto L_004A; }
L_006B:
    src = (uint16_t)(mem_read16(0xEFAFU, 0xC6U));
    seg_es = mem_read16(0xEFAFU, (uint16_t)(0xC6U + 2U));
    dst = (uint16_t)(mem_read16(seg_es, src));
    seg_ds = mem_read16(seg_es, (uint16_t)(src + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0x800DU));
    dst = (uint16_t)(mem_read16(0xEFAFU, 0xC6U));
    seg_ds = mem_read16(0xEFAFU, (uint16_t)(0xC6U + 2U));
    src = (uint16_t)(mem_read16(seg_ds, dst));
    seg_es = mem_read16(seg_ds, (uint16_t)(dst + 2U));
    dst = (uint16_t)(arg_b);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    mem_write16(seg_es, (uint16_t)(src + 2U), (uint16_t)(acc));
    mem_write16(seg_es, (uint16_t)(src + 4U), (uint16_t)(data));
    src = (uint16_t)(mem_read16(0xEFAFU, 0xC6U));
    seg_es = mem_read16(0xEFAFU, (uint16_t)(0xC6U + 2U));
    dst = (uint16_t)(mem_read16(seg_es, src));
    seg_ds = mem_read16(seg_es, (uint16_t)(src + 2U));
    acc = (uint16_t)(arg_a);
    mem_write16(seg_ds, (uint16_t)(dst + 10U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 14U), (uint16_t)(0U));
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    mem_write16(seg_ds, dst, (uint16_t)(0x0400U));
    mem_write16(seg_ds, (uint16_t)(dst + 14U), (uint16_t)(0U));
    acc = (uint16_t)(slot_b);
    data = (uint16_t)(slot_a);
    dst = (uint16_t)(mem_read16(0xEFAFU, 0xC6U));
    seg_ds = mem_read16(0xEFAFU, (uint16_t)(0xC6U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    acc = (uint16_t)(acc - acc);
L_00BF:
    return acc;
    acc = indirect_far_call(seg_cs, mem_read16(seg_ds, src), 0U, 0U);
    mem_write8(seg_ds, (uint16_t)(src + 0x182EU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(src + 0x182EU)) + hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(src + 0x102EU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(src + 0x102EU)) + hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(src - 0xD2U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(src - 0xD2U)) + hi8(acc)));
    return acc;
}

/**
 * @brief comm_tx_ring_status @ EFBD:0000 (phys 0xEFBD0, 192 B, 67 insns)
 *        Query remote TX ring buffer occupancy and space
 */
uint16_t comm_tx_ring_status(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    bool carry_flag = false;
    (void)slot_a;
    src = (uint16_t)(mem_read16(0xEFBDU, 0xA8U));
    seg_es = mem_read16(0xEFBDU, (uint16_t)(0xA8U + 2U));
    dst = (uint16_t)(mem_read16(seg_es, src));
    seg_ds = mem_read16(seg_es, (uint16_t)(src + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 4U)));
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    dst = (uint16_t)(mem_read16(0xEFBDU, 0xACU));
    seg_ds = mem_read16(0xEFBDU, (uint16_t)(0xACU + 2U));
    if ((uint16_t)(acc) > (uint16_t)(mem_read16(seg_ds, dst))) { goto L_0060; }
    dst = (uint16_t)(mem_read16(0xEFBDU, 0xB0U));
    seg_ds = mem_read16(0xEFBDU, (uint16_t)(0xB0U + 2U));
    if ((uint16_t)(acc) < (uint16_t)(mem_read16(seg_ds, dst))) { goto L_0060; }
    dst = (uint16_t)(mem_read16(seg_es, src));
    seg_ds = mem_read16(seg_es, (uint16_t)(src + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 10U)));
    acc = (uint16_t)(acc + slot_b);
    acc = (uint16_t)(acc - 1U);
    dst = (uint16_t)(mem_read16(0xEFBDU, 0xB4U));
    seg_ds = mem_read16(0xEFBDU, (uint16_t)(0xB4U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    src = (uint16_t)(mem_read16(0xEFBDU, 0xACU));
    seg_es = mem_read16(0xEFBDU, (uint16_t)(0xACU + 2U));
    if ((uint16_t)(acc) <= (uint16_t)(mem_read16(seg_es, src))) { goto L_0060; }
    dst = (uint16_t)(mem_read16(0xEFBDU, 0xB0U));
    seg_ds = mem_read16(0xEFBDU, (uint16_t)(0xB0U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    dst = (uint16_t)(mem_read16(0xEFBDU, 0xB4U));
    seg_ds = mem_read16(0xEFBDU, (uint16_t)(0xB4U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
L_0060:
    src = (uint16_t)(mem_read16(0xEFBDU, 0xA8U));
    seg_es = mem_read16(0xEFBDU, (uint16_t)(0xA8U + 2U));
    dst = (uint16_t)(mem_read16(seg_es, src));
    seg_ds = mem_read16(seg_es, (uint16_t)(src + 2U));
    mem_write16(seg_ds, (uint16_t)(dst + 14U), (uint16_t)(1U));
    mem_write16(seg_ds, (uint16_t)(dst + 12U), (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xEFBDU, 0xA8U));
    seg_ds = mem_read16(0xEFBDU, (uint16_t)(0xA8U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    acc = (uint16_t)(acc + 0x0010U);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    dst = (uint16_t)(mem_read16(seg_es, src));
    seg_ds = mem_read16(seg_es, (uint16_t)(src + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(0x300FU)) { goto L_00A2; }
    acc = (uint16_t)(mem_read16(0xEFBDU, 0xB8U));
    data = (uint16_t)(mem_read16(0xEFBDU, 0xBAU));
    dst = (uint16_t)(mem_read16(0xEFBDU, 0xA8U));
    seg_ds = mem_read16(0xEFBDU, (uint16_t)(0xA8U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
L_00A2:
    return acc;
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc) + (uint16_t)carry_flag));
    rep_movsb_far(seg_es, &dst, seg_ds, &src, &cnt, false);
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0U));
    rep_movsb_far(seg_es, &dst, seg_ds, &src, &cnt, false);
    mem_write8(0xEFBDU, (uint16_t)(base + src), (uint8_t)(mem_read8(0xEFBDU, (uint16_t)(base + src)) + lo8(acc)));
    rep_movsb_far(seg_es, &dst, seg_ds, &src, &cnt, false);
    mem_write8(0xEFBDU, (uint16_t)(base + src), (uint8_t)(mem_read8(0xEFBDU, (uint16_t)(base + src)) | lo8(acc)));
    rep_movsb_far(seg_es, &dst, seg_ds, &src, &cnt, false);
    mem_write8(0xEFBDU, (uint16_t)(base + src), (uint8_t)(mem_read8(0xEFBDU, (uint16_t)(base + src)) - lo8(acc) - (uint16_t)carry_flag));
    rep_movsb_far(seg_es, &dst, seg_ds, &src, &cnt, false);
    return acc;
}

/**
 * @brief comm_tx_flush_with_wait @ EFC9:0000 (phys 0xEFC90, 112 B, 36 insns)
 *        Flush remote TX buffer with 80 ms VRTX retry sleep
 */
uint16_t comm_tx_flush_with_wait(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
L_0005:
    acc = (uint16_t)rs232_tx_flush_hw();
    dst = (uint16_t)(mem_read16(0xEFC9U, 0x5EU));
    seg_ds = mem_read16(0xEFC9U, (uint16_t)(0x5EU + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_0019; }
L_0014:
    acc = (uint16_t)(3U);
    goto L_0059;
L_0019:
    acc = (uint16_t)comm_tx_queue_drain(arg_a, arg_b, arg_c, arg_d);
    if ((acc) == 0U) { goto L_004F; }
    dst = (uint16_t)(arg_e);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(1U));
    dst = (uint16_t)(mem_read16(0xEFC9U, 0x5EU));
    seg_ds = mem_read16(0xEFC9U, (uint16_t)(0x5EU + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_0014; }
    acc = (uint16_t)rs232_tx_enable_irq();
    vrtx_sleep_80ms();
    goto L_0005;
L_004F:
    dst = (uint16_t)(arg_e);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(0U));
    acc = (uint16_t)(acc - acc);
L_0059:
    return acc;
    mem_write16(seg_ss, (uint16_t)(frame_bp + src), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + src)) - 1U));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) - 0xDAU));
    dst = (uint16_t)(dst - dst);
    return acc;
}

/**
 * @brief comm_tx_ring_write_bytes @ EFD0:0000 (phys 0xEFD00, 432 B, 57 insns)
 *        Append byte sequence to remote TX ring buffer
 */
uint16_t comm_tx_ring_write_bytes(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    src = (uint16_t)(mem_read16(0xEFD0U, 0x98U));
    seg_es = mem_read16(0xEFD0U, (uint16_t)(0x98U + 2U));
    dst = (uint16_t)(mem_read16(0xEFD0U, 0x94U));
    seg_ds = mem_read16(0xEFD0U, (uint16_t)(0x94U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    if ((uint16_t)(acc) <= (uint16_t)(mem_read16(seg_es, src))) { goto L_0075; }
    src = (uint16_t)(mem_read16(0xEFD0U, 0x9CU));
    seg_es = mem_read16(0xEFD0U, (uint16_t)(0x9CU + 2U));
    acc = (uint16_t)(acc + arg_a);
    if ((uint16_t)(acc) > (uint16_t)(mem_read16(seg_es, src))) { goto L_004D; }
L_0026:
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    dst = (uint16_t)(arg_b);
    seg_ds = seg_ds;
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    src = (uint16_t)(mem_read16(0xEFD0U, 0x94U));
    seg_es = mem_read16(0xEFD0U, (uint16_t)(0x94U + 2U));
L_0035:
    acc = (uint16_t)(arg_a);
    acc = (uint16_t)(acc + mem_read16(seg_es, src));
    data = (uint16_t)(mem_read16(seg_es, (uint16_t)(src + 2U)));
    dst = (uint16_t)(mem_read16(0xEFD0U, 0x94U));
    seg_ds = mem_read16(0xEFD0U, (uint16_t)(0x94U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    acc = (uint16_t)(acc - acc);
    goto L_008F;
L_004D:
    src = (uint16_t)(mem_read16(0xEFD0U, 0x98U));
    seg_es = mem_read16(0xEFD0U, (uint16_t)(0x98U + 2U));
    dst = (uint16_t)(mem_read16(0xEFD0U, 0xA0U));
    seg_ds = mem_read16(0xEFD0U, (uint16_t)(0xA0U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    acc = (uint16_t)(acc + arg_a);
    if ((uint16_t)(acc) > (uint16_t)(mem_read16(seg_es, src))) { goto L_008C; }
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    dst = (uint16_t)(arg_b);
    seg_ds = seg_ds;
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    src = (uint16_t)(mem_read16(0xEFD0U, 0xA0U));
    seg_es = mem_read16(0xEFD0U, (uint16_t)(0xA0U + 2U));
    goto L_0035;
L_0075:
    src = (uint16_t)(mem_read16(0xEFD0U, 0x98U));
    seg_es = mem_read16(0xEFD0U, (uint16_t)(0x98U + 2U));
    dst = (uint16_t)(mem_read16(0xEFD0U, 0x94U));
    seg_ds = mem_read16(0xEFD0U, (uint16_t)(0x94U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    acc = (uint16_t)(acc + arg_a);
    if ((uint16_t)(acc) <= (uint16_t)(mem_read16(seg_es, src))) { goto L_0026; }
L_008C:
    acc = (uint16_t)(1U);
L_008F:
    return acc;
    mem_write16(seg_ds, src, (uint16_t)(mem_read16(seg_ds, src) - 1U));
    mem_write8(seg_ds, (uint16_t)(src + 0x82EU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(src + 0x82EU)) + hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(src + 0x42EU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(src + 0x42EU)) + hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(src + 0x2EU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(src + 0x2EU)) + hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(src - 0xD2U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(src - 0xD2U)) + hi8(acc)));
    return acc;
}

/**
 * @brief call_bank1_indirect_dispatch @ FAD2:0000 (phys 0xFAD20, 81 B, 30 insns)
 *        Cross-bank indirect function-pointer dispatcher in Bank 1
 */
uint16_t call_bank1_indirect_dispatch(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    acc = (uint16_t)switch_rom_bank(1U);
    slot_a = (uint16_t)(acc);
    acc = (uint16_t)(arg_a);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xFAD2U, 0xD70U)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    src = (uint16_t)(acc);
    src = (uint16_t)(src + mem_read16(0xFAD2U, 0xD6CU));
    seg_es = (uint16_t)(mem_read16(0xFAD2U, 0xD6EU));
    dst = (uint16_t)(mem_read16(seg_es, src));
    seg_ds = mem_read16(seg_es, (uint16_t)(src + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x12U)));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x14U)));
    slot_c = (uint16_t)(acc);
    slot_b = (uint16_t)(data);
    acc = (uint16_t)switch_rom_bank(slot_a);
    acc = (uint16_t)(slot_c);
    data = (uint16_t)(slot_b);
    return acc;
}

/**
 * @brief call_bank1_meas_fpu_scale_cmp @ FAD2:0051 (phys 0xFAD71, 52 B, 22 insns)
 *        Cross-bank trampoline to Bank 1 meas_fpu_scale_and_compare (B4CD:07EF)
 */
uint16_t call_bank1_meas_fpu_scale_cmp(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank1_meas_fpu_scale_and_compare(arg_a, arg_b);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief ipc_send_msg_locked @ FAD2:0085 (phys 0xFADA5, 78 B, 30 insns)
 *        Acquire VRTX lock, send IPC message, and release lock
 */
uint16_t ipc_send_msg_locked(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    (void)slot_a;
    slot_b = (uint16_t)(0xF000U);
    slot_a = (uint16_t)(3U);
    vrtx_lock();
    dst = (uint16_t)(mem_read16(0xFAD2U, 0xD72U));
    seg_ds = mem_read16(0xFAD2U, (uint16_t)(0xD72U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_0043; }
    acc = (uint16_t)(acc - acc);
    dst = (uint16_t)(mem_read16(0xFAD2U, 0xD76U));
    seg_ds = mem_read16(0xFAD2U, (uint16_t)(0xD76U + 2U));
    acc = (uint16_t)ipc_send_msg(mem_read16(seg_ds, dst), slot_b, seg_ss, 0x007AU, acc);
    dst = (uint16_t)(mem_read16(0xFAD2U, 0xD72U));
    seg_ds = mem_read16(0xFAD2U, (uint16_t)(0xD72U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
L_0043:
    vrtx_unlock();
    return acc;
}

/**
 * @brief call_bank1_param_scale_apply @ FAD2:00D3 (phys 0xFADF3, 57 B, 23 insns)
 *        Cross-bank trampoline to Bank 1 parameter scale apply (9CBA:1B1B)
 */
uint16_t call_bank1_param_scale_apply(uint16_t arg_a)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank1_param_scale_apply(arg_a);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank1_wfm_math_get_info @ FAD2:010C (phys 0xFAE2C, 61 B, 25 insns)
 *        Cross-bank trampoline to Bank 1 waveform math info query (C190:0D98)
 */
uint16_t call_bank1_wfm_math_get_info(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank1_wfm_math_get_info(arg_a, arg_b, arg_c, arg_d, arg_e);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank1_scale_vert_update @ FAD2:0149 (phys 0xFAE69, 57 B, 23 insns)
 *        Cross-bank trampoline to Bank 1 vertical scale update (C52B:1442)
 */
uint16_t call_bank1_scale_vert_update(uint16_t arg_a)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank1_scale_vert_update(arg_a);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank1_cal_disp_refresh @ FAD2:0182 (phys 0xFAEA2, 57 B, 23 insns)
 *        Cross-bank trampoline to Bank 1 calibration display refresh (A317:175B)
 */
uint16_t call_bank1_cal_disp_refresh(uint16_t arg_a)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank1_cal_disp_refresh(arg_a);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank1_wfm_math_op_a @ FAD2:01BB (phys 0xFAEDB, 66 B, 26 insns)
 *        Cross-bank trampoline to Bank 1 waveform math op A (C190:0D39)
 */
uint16_t call_bank1_wfm_math_op_a(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank1_wfm_math_op_a(arg_a, arg_b, arg_c, arg_d);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank1_wfm_math_op_b @ FAD2:01FD (phys 0xFAF1D, 66 B, 26 insns)
 *        Cross-bank trampoline to Bank 1 waveform math op B (C190:0B2B)
 */
uint16_t call_bank1_wfm_math_op_b(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank1_wfm_math_op_b(arg_a, arg_b);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank1_wfm_math_op_c @ FAD2:023F (phys 0xFAF5F, 78 B, 30 insns)
 *        Cross-bank trampoline to Bank 1 waveform math op C (C190:0B6C)
 */
uint16_t call_bank1_wfm_math_op_c(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e, uint16_t arg_f)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank1_wfm_math_op_c(arg_a, arg_b, arg_c, arg_d, arg_e, arg_f);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank1_wfm_math_op_d @ FAD2:028D (phys 0xFAFAD, 66 B, 26 insns)
 *        Cross-bank trampoline to Bank 1 waveform math op D (C190:0C44)
 */
uint16_t call_bank1_wfm_math_op_d(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank1_wfm_math_op_d(arg_a, arg_b);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank1_wfm_math_op_e @ FAD2:02CF (phys 0xFAFEF, 60 B, 24 insns)
 *        Cross-bank trampoline to Bank 1 waveform math op E (C190:07ED)
 */
uint16_t call_bank1_wfm_math_op_e(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank1_wfm_math_op_e(arg_a, arg_b);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank1_wfm_math_op_f @ FAD2:030B (phys 0xFB02B, 52 B, 22 insns)
 *        Cross-bank trampoline to Bank 1 waveform math op F (C190:0DFA)
 */
uint16_t call_bank1_wfm_math_op_f(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank1_wfm_math_op_f(arg_a, arg_b);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank1_param_class_commit @ FAD2:033F (phys 0xFB05F, 52 B, 22 insns)
 *        Cross-bank trampoline to Bank 1 parameter class commit (AB45:0BAE)
 */
uint16_t call_bank1_param_class_commit(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank1_param_class_commit(arg_a, arg_b);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank1_param_db_set @ FAD2:0373 (phys 0xFB093, 61 B, 25 insns)
 *        Cross-bank trampoline to Bank 1 param_db_set (AAE8:0040)
 */
uint16_t call_bank1_param_db_set(uint16_t class_id, uint16_t param_id, uint16_t index, uint16_t val_off, uint16_t val_seg)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank1_param_db_set(class_id, param_id, index, val_off, val_seg);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank1_cal_dsp_get_const @ FAD2:03B0 (phys 0xFB0D0, 57 B, 23 insns)
 *        Cross-bank trampoline to Bank 1 DSP calibration constant get (CD11:06D9)
 */
uint16_t call_bank1_cal_dsp_get_const(uint16_t arg_a)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank1_cal_dsp_get_const(arg_a);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank1_cal_dsp_set_mode @ FAD2:03E9 (phys 0xFB109, 57 B, 23 insns)
 *        Cross-bank trampoline to Bank 1 DSP calibration mode set (CD11:0709)
 */
uint16_t call_bank1_cal_dsp_set_mode(uint16_t arg_a)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank1_cal_dsp_set_mode(arg_a);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank1_cal_dsp_reset @ FAD2:0422 (phys 0xFB142, 57 B, 23 insns)
 *        Cross-bank trampoline to Bank 1 DSP calibration reset (CD11:06F5)
 */
uint16_t call_bank1_cal_dsp_reset(uint16_t arg_a)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank1_cal_dsp_reset(arg_a);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank1_cal_dsp_query_state @ FAD2:045B (phys 0xFB17B, 57 B, 23 insns)
 *        Cross-bank trampoline to Bank 1 DSP calibration state query (CD11:06BD)
 */
uint16_t call_bank1_cal_dsp_query_state(uint16_t arg_a)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank1_cal_dsp_query_state(arg_a);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank1_acq_state_query @ FAD2:0494 (phys 0xFB1B4, 51 B, 21 insns)
 *        Cross-bank trampoline to Bank 1 acquisition state query (A261:071F)
 */
uint16_t call_bank1_acq_state_query(void)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank1_acq_state_query();
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank1_display_unlock_update @ FAD2:04C7 (phys 0xFB1E7, 60 B, 24 insns)
 *        Cross-bank trampoline to Bank 1 display_unlock_update (86EC:0000)
 */
uint16_t call_bank1_display_unlock_update(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank1_display_unlock_update(arg_a, arg_b);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank1_wfm_fpu_update @ FAD2:0503 (phys 0xFB223, 57 B, 23 insns)
 *        Cross-bank trampoline to Bank 1 waveform FPU update (C7BF:107D)
 */
uint16_t call_bank1_wfm_fpu_update(uint16_t arg_a)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank1_wfm_fpu_update(arg_a);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank1_cal_disp_status @ FAD2:053C (phys 0xFB25C, 63 B, 25 insns)
 *        Cross-bank trampoline to Bank 1 calibration display status (AA85:0000)
 */
uint16_t call_bank1_cal_disp_status(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank1_cal_disp_status(arg_a, arg_b, arg_c);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief call_bank1_cal_copy_label @ FAD2:057B (phys 0xFB29B, 80 B, 34 insns)
 *        Cross-bank trampoline copying label string and invoking Bank 1 (85ED:0317)
 */
uint16_t call_bank1_cal_copy_label(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t seg_ss = 0U;
    uint16_t stk_sp = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    acc = (uint16_t)switch_rom_bank(1U);
    slot_b = (uint16_t)(acc);
    acc = (uint16_t)(0x0022U);
    stk_sp = (uint16_t)(stk_sp - acc);
    acc = (uint16_t)(stk_sp);
    acc = (uint16_t)(acc + 8U);
    memcpy_far_ds(acc, seg_ss, arg_a);
    acc = (uint16_t)bank1_cal_copy_label(0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U);
    slot_a = (uint16_t)(acc);
    acc = (uint16_t)switch_rom_bank(slot_b);
    acc = (uint16_t)(slot_a);
    return acc;
}

/**
 * @brief call_bank1_wfm_fpu_commit @ FAD2:05CB (phys 0xFB2EB, 63 B, 25 insns)
 *        Cross-bank trampoline to Bank 1 waveform FPU commit (8B51:1E94)
 */
uint16_t call_bank1_wfm_fpu_commit(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank1_wfm_fpu_commit(arg_a, arg_b, arg_c);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief dsy_touch_menu_refresh @ FAD2:060A (phys 0xFB32A, 223 B, 82 insns)
 *        Refresh Bank 0 touchscreen menu state using Bank 1 parameters
 */
uint16_t dsy_touch_menu_refresh(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t seg_ss = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    uint16_t slot_f = 0U;
    uint16_t slot_g = 0U;
    uint16_t slot_h = 0U;
    uint16_t slot_i = 0U;
    (void)slot_f;
    (void)slot_g;
    if ((int16_t)(arg_a) <= (int16_t)(8U)) { goto L_0011; }
    goto L_00D9;
L_0011:
    if ((int16_t)(arg_a) >= (int16_t)(0U)) { goto L_001A; }
    goto L_00D9;
L_001A:
    acc = (uint16_t)call_bank1_wfm_fpu_update(arg_a);
    slot_d = (uint16_t)(acc);
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)call_bank1_param_db_get(acc, 1U, slot_d, slot_c, seg_ss);
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)call_bank1_param_db_get(acc, 2U, slot_d, slot_b, seg_ss);
    acc = (uint16_t)(slot_b);
    acc = (uint16_t)(acc + slot_c);
    slot_a = (uint16_t)(acc);
    if ((int16_t)(slot_a) < (int16_t)(0U)) { goto L_00D9; }
    if ((int16_t)(slot_a) >= (int16_t)(0x0088U)) { goto L_00D9; }
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)switch_rom_bank(acc);
    slot_i = (uint16_t)(acc);
    acc = (uint16_t)bank0_touch_menu_refresh(slot_c, slot_b);
    acc = (uint16_t)bank0_touch_menu_update();
    slot_e = (uint16_t)(acc);
    acc = (uint16_t)banked_svc_helper_a(acc);
    if ((acc) == 0U) { goto L_00CE; }
    acc = (uint16_t)dsy_touch_menu_layout_build(slot_a, slot_e);
    if ((acc) == 0U) { goto L_00B7; }
    acc = (uint16_t)(slot_e);
    slot_f = (uint16_t)(acc);
    goto L_00BC;
L_00B7:
    slot_f = (uint16_t)(2U);
L_00BC:
    slot_g = (uint16_t)(0x0034U);
    acc = (uint16_t)call_bank1_display_unlock_update(slot_h, seg_ss);
L_00CE:
    acc = (uint16_t)switch_rom_bank(slot_i);
L_00D9:
    return acc;
}

/**
 * @brief call_bank1_wfm_math_init @ FAD2:06E9 (phys 0xFB409, 63 B, 25 insns)
 *        Cross-bank trampoline to Bank 1 waveform math init (C190:040C)
 */
uint16_t call_bank1_wfm_math_init(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = bank1_wfm_math_init(arg_a, arg_b, arg_c);
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief dsy_touch_menu_layout_build @ FAD2:0728 (phys 0xFB448, 1080 B, 50 insns)
 *        Build touchscreen menu layout descriptor table
 */
uint16_t dsy_touch_menu_layout_build(uint16_t arg_a, uint16_t arg_b)
{
    (void)arg_a;
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t stk_sp = 0U;
    bool carry_flag = false;
    acc = (uint16_t)(arg_b);
    base = (uint16_t)(0x0744U);
    cnt = (uint16_t)(0x001BU);
L_000E:
    base = (uint16_t)(base + 1U);
    base = (uint16_t)(base + 1U);
    cnt = (uint16_t)(cnt - 1U);
    if ((cnt != 0U)) { goto L_000E; }
    if ((uint16_t)(acc) == (uint16_t)(mem_read16(0xFAD2U, base))) { goto L_001A; }
    return acc;
L_001A:
    return acc;
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(cnt)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src)) + lo8(cnt)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst)) + hi8(acc)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst)) + hi8(cnt)));
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) + hi8(cnt)));
    mem_write8(seg_ds, dst, (uint8_t)(mem_read8(seg_ds, dst) + hi8(cnt)));
    mem_write8(seg_ds, 0x2F00U, (uint8_t)(mem_read8(seg_ds, 0x2F00U) + hi8(cnt)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + hi8(data)));
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + hi8(data)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src)) + hi8(data)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst)) + hi8(data)));
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) + hi8(data)));
    mem_write8(seg_ds, dst, (uint8_t)(mem_read8(seg_ds, dst) + hi8(data)));
    mem_write8(seg_ds, base, (uint8_t)(mem_read8(seg_ds, base) + hi8(data)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst)) + lo8(cnt)));
    stk_sp = (uint16_t)(stk_sp - 1U);
    mem_write8(seg_ds, dst, (uint8_t)(mem_read8(seg_ds, dst) + lo8(cnt)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src)) + hi8(cnt)));
    acc = (uint16_t)((int16_t)(mem_read16(seg_ds, (uint16_t)(base + src))) * (int16_t)(0x006CU));
    mem_write8(seg_ds, dst, (uint8_t)(mem_read8(seg_ds, dst) + hi8(cnt)));
    mem_write8(seg_ds, base, (uint8_t)(mem_read8(seg_ds, base) + hi8(cnt)));
    mem_write16(seg_ss, (uint16_t)(frame_bp + dst), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + dst)) - cnt - (uint16_t)carry_flag));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst)) ^ lo8(cnt)));
    data = set_lo8(data, (uint8_t)(7U));
    mem_write16(seg_ds, 0x490AU, (uint16_t)(mem_read16(seg_ds, 0x490AU) | frame_bp));
    cnt = set_lo8(cnt, (uint8_t)(lo8(cnt) | mem_read8(seg_ds, (uint16_t)(base + dst + 10U))));
    cnt = (uint16_t)((uint16_t)(frame_bp + src));
    acc = (uint16_t)(acc + 1U);
    mem_write8(seg_ss, (uint16_t)(frame_bp + src + 8U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src + 8U)) | lo8(base)));
    return acc;
}

/**
 * @brief dsy_param_value_fetch @ FAD2:0B60 (phys 0xFB880, 200 B, 65 insns)
 *        Fetch parameter database entry for DSY menu display
 */
uint16_t dsy_param_value_fetch(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    (void)data;
    dst = (uint16_t)(mem_read16(0xFAD2U, 0xD80U));
    seg_ds = mem_read16(0xFAD2U, (uint16_t)(0xD80U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc + mem_read16(0xFAD2U, 0xD84U));
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)call_bank1_param_db_get(0x001AU, acc, acc, acc, mem_read16(0xFAD2U, 0xD86U));
    if ((uint16_t)(arg_b) == (uint16_t)(0U)) { goto L_005A; }
    dst = (uint16_t)(mem_read16(0xFAD2U, 0xD80U));
    seg_ds = mem_read16(0xFAD2U, (uint16_t)(0xD80U + 2U));
    acc = (uint16_t)(arg_a);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    acc = (uint16_t)(arg_a);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xFAD2U, 0xD8CU)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    src = (uint16_t)(acc);
    dst = (uint16_t)(mem_read16(0xFAD2U, (uint16_t)(src + 0xD9EU)));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xFAD2U, 0xD88U));
    seg_ds = (uint16_t)(mem_read16(0xFAD2U, 0xD8AU));
    acc = (uint16_t)(arg_a);
    goto L_00C2;
L_005A:
    acc = (uint16_t)(arg_a);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xFAD2U, 0xD8CU)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    src = (uint16_t)(acc);
    dst = (uint16_t)(mem_read16(0xFAD2U, 0xD80U));
    seg_ds = mem_read16(0xFAD2U, (uint16_t)(0xD80U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xFAD2U, 0xD8CU)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    dst = (uint16_t)(acc);
    acc = (uint16_t)(mem_read16(0xFAD2U, (uint16_t)(dst + 0xD9EU)));
    if ((uint16_t)(acc) != (uint16_t)(mem_read16(0xFAD2U, (uint16_t)(src + 0xD9EU)))) { goto L_009F; }
    dst = (uint16_t)(mem_read16(0xFAD2U, 0xD80U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xFAD2U, 0xD8CU)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    dst = (uint16_t)(acc);
    if ((uint16_t)(mem_read16(0xFAD2U, (uint16_t)(dst + 0xDA2U))) == (uint16_t)(0U)) { goto L_009F; }
    dst = (uint16_t)(mem_read16(0xFAD2U, 0xD80U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    goto L_00C4;
L_009F:
    acc = (uint16_t)(arg_a);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xFAD2U, 0xD8CU)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    dst = (uint16_t)(acc);
    src = (uint16_t)(mem_read16(0xFAD2U, (uint16_t)(dst + 0xD9EU)));
    src = (uint16_t)(src << (1U & 0x1FU));
    src = (uint16_t)(src + mem_read16(0xFAD2U, 0xD88U));
    seg_es = (uint16_t)(mem_read16(0xFAD2U, 0xD8AU));
    dst = (uint16_t)(mem_read16(0xFAD2U, 0xD80U));
    seg_ds = mem_read16(0xFAD2U, (uint16_t)(0xD80U + 2U));
    acc = (uint16_t)(mem_read16(seg_es, src));
L_00C2:
    mem_write16(seg_ds, dst, (uint16_t)(acc));
L_00C4:
    return acc;
}

/**
 * @brief dsy_get_active_panel_id @ FAD2:0C28 (phys 0xFB948, 16 B, 10 insns)
 *        Return currently active DSY panel identifier
 */
uint16_t dsy_get_active_panel_id(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    dst = (uint16_t)(mem_read16(0xFAD2U, 0xD80U));
    seg_ds = mem_read16(0xFAD2U, (uint16_t)(0xD80U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    return acc;
}

/**
 * @brief dsy_dispatch_touch_panel_event @ FAD2:0C38 (phys 0xFB958, 246 B, 82 insns)
 *        Dispatch touchscreen/measurement panel event across Bank 0/1
 */
uint16_t dsy_dispatch_touch_panel_event(void)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    (void)data;
    dst = (uint16_t)(mem_read16(0xFAD2U, 0xD80U));
    seg_ds = mem_read16(0xFAD2U, (uint16_t)(0xD80U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
    dst = (uint16_t)(mem_read16(0xFAD2U, 0xD8EU));
    seg_ds = mem_read16(0xFAD2U, (uint16_t)(0xD8EU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)bank1_param_db_get(0x001AU, acc, acc, slot_b, seg_ss);
    slot_a = (uint16_t)(0U);
L_0034:
    if ((int16_t)(slot_a) >= (int16_t)(9U)) { goto L_0085; }
    acc = (uint16_t)(slot_a);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xFAD2U, 0xD8CU)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    dst = (uint16_t)(acc);
    if ((uint16_t)(mem_read16(0xFAD2U, (uint16_t)(dst + 0xDA0U))) == (uint16_t)(0U)) { goto L_006C; }
    acc = (uint16_t)(slot_a);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xFAD2U, 0xD8CU)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    src = (uint16_t)(acc);
    dst = (uint16_t)(mem_read16(0xFAD2U, (uint16_t)(src + 0xD9EU)));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xFAD2U, 0xD88U));
    seg_ds = (uint16_t)(mem_read16(0xFAD2U, 0xD8AU));
    acc = (uint16_t)(slot_a);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
L_006C:
    dst = (uint16_t)(slot_a);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xFAD2U, 0xD84U));
    seg_ds = (uint16_t)(mem_read16(0xFAD2U, 0xD86U));
    acc = (uint16_t)(slot_b);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    slot_a = (uint16_t)(slot_a + 1U);
    goto L_0034;
L_0085:
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)switch_rom_bank(acc);
    slot_c = (uint16_t)(acc);
    acc = (uint16_t)bank0_touch_panel_event(1U);
    src = (uint16_t)(acc);
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)bank0_touch_panel_event(acc);
    acc = (uint16_t)(acc + src);
    dst = (uint16_t)(mem_read16(0xFAD2U, 0xD92U));
    seg_ds = mem_read16(0xFAD2U, (uint16_t)(0xD92U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    acc = (uint16_t)switch_rom_bank(slot_c);
    dst = (uint16_t)(mem_read16(0xFAD2U, 0xD96U));
    seg_ds = mem_read16(0xFAD2U, (uint16_t)(0xD96U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xFAD2U, 0xD9AU));
    seg_ds = mem_read16(0xFAD2U, (uint16_t)(0xD9AU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)switch_rom_bank(acc);
    slot_c = (uint16_t)(acc);
    acc = (uint16_t)bank0_meas_panel_dispatch();
    acc = (uint16_t)switch_rom_bank(slot_c);
    return acc;
}

/**
 * @brief call_bank1_fpu_indirect_thunk @ FAD2:0D2E (phys 0xFBA4E, 178 B, 76 insns)
 *        Cross-bank FPU indirect call thunk into Bank 1
 */
uint16_t call_bank1_fpu_indirect_thunk(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e)
{
    (void)arg_b;
    (void)arg_e;
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_cs = 0xFAD2U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    bool carry_flag = false;
    double fpu_st[8] = { 0.0 };
    acc = (uint16_t)switch_rom_bank(1U);
    slot_b = (uint16_t)(acc);
    acc = indirect_far_call(seg_cs, arg_a, arg_c, arg_d);
    slot_a = (uint16_t)(acc);
    acc = (uint16_t)switch_rom_bank(slot_b);
    acc = (uint16_t)(slot_a);
    return acc;
    acc = indirect_far_call(seg_cs, mem_read16(seg_ds, (uint16_t)(base + src + 0x4A01U)), 0U, 0U);
    acc = set_lo8(acc, (uint8_t)(lo8(acc) | mem_read8(seg_ds, (uint16_t)(base + src))));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) - 0U - (uint16_t)carry_flag));
    base = (uint16_t)(base - 1U);
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0x97U));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) - lo8(acc) - (uint16_t)carry_flag));
    mem_write8(seg_ds, (uint16_t)(base + dst + 0x4128U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst + 0x4128U)) + hi8(acc)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + hi8(acc)));
    mem_write16(seg_ds, (uint16_t)(base + src), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src)) & acc));
    mem_write16(seg_ds, (uint16_t)(base + src), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src)) & acc));
    mem_write16(seg_ds, (uint16_t)(base + src), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src)) & acc));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst + 0x31U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst + 0x31U)) + lo8(base)));
    fpu_st[0] += (double)(int16_t)mem_read16(seg_ds, (uint16_t)(base + src));
    acc = set_hi8(acc, (uint8_t)(hi8(acc) ^ lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(dst + 0x32U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(dst + 0x32U)) + hi8(cnt)));
    cnt = (uint16_t)(cnt - 1U);
    if ((cnt != 0U)) { goto L_006E; }
L_006E:
    acc = set_lo8(acc, (uint8_t)(lo8(acc) ^ mem_read8(seg_ds, (uint16_t)(base + src))));
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, dst, (uint8_t)(mem_read8(seg_ds, dst) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, 0x100U, (uint8_t)(mem_read8(seg_ds, 0x100U) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, base, (uint8_t)(mem_read8(seg_ds, base) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    base = set_hi8(base, (uint8_t)(hi8(base) + hi8(base)));
    return acc;
}

/**
 * @brief dsy_init_cmd_queue @ FBB0:0000 (phys 0xFBB00, 36 B, 18 insns)
 *        Create Task 08 DSY command message queue
 */
uint16_t dsy_init_cmd_queue(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    acc = (uint16_t)ipc_create_msg_queue(0x002CU, 0x0016U, 0x007AU);
    dst = (uint16_t)(mem_read16(0xFBB0U, 0x24EU));
    seg_ds = mem_read16(0xFBB0U, (uint16_t)(0x24EU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    return acc;
}

/**
 * @brief dsy_init_event_queue @ FBB0:0024 (phys 0xFBB24, 36 B, 18 insns)
 *        Create Task 08 DSY event message queue
 */
uint16_t dsy_init_event_queue(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    acc = (uint16_t)ipc_create_msg_queue(0x002DU, 5U, 0x001CU);
    dst = (uint16_t)(mem_read16(0xFBB0U, 0x252U));
    seg_ds = mem_read16(0xFBB0U, (uint16_t)(0x252U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    return acc;
}

/**
 * @brief dsy_init_reply_queue @ FBB0:0048 (phys 0xFBB48, 36 B, 18 insns)
 *        Create Task 08 DSY reply message queue
 */
uint16_t dsy_init_reply_queue(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    acc = (uint16_t)ipc_create_msg_queue(0x002EU, 1U, 0x0040U);
    dst = (uint16_t)(mem_read16(0xFBB0U, 0x256U));
    seg_ds = mem_read16(0xFBB0U, (uint16_t)(0x256U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    return acc;
}

/**
 * @brief dsy_init_signal_queue @ FBB0:006C (phys 0xFBB6C, 32 B, 16 insns)
 *        Create Task 08 DSY wakeup signal queue
 */
uint16_t dsy_init_signal_queue(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    acc = (uint16_t)ipc_create_signal_queue(0x002FU, 1U);
    dst = (uint16_t)(mem_read16(0xFBB0U, 0x25AU));
    seg_ds = mem_read16(0xFBB0U, (uint16_t)(0x25AU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    return acc;
}

/**
 * @brief task08_dsy_manager @ FBB0:008C (phys 0xFBB8C, 500 B, 167 insns)
 *        VRTX Task 8 (prio 70, Bank 1, FPU): Display Subsystem manager
 */
uint16_t task08_dsy_manager(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t stk_sp = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    uint16_t slot_f = 0U;
    uint16_t slot_g = 0U;
    uint16_t slot_h = 0U;
    uint16_t slot_i = 0U;
    bool carry_flag = false;
    (void)slot_e;
    (void)slot_h;
    acc = (uint16_t)mem_pool_alloc_block(0xCE00U);
    dst = (uint16_t)(mem_read16(0xFBB0U, 0x25EU));
    seg_ds = mem_read16(0xFBB0U, (uint16_t)(0x25EU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xFBB0U, 0x262U));
    seg_ds = mem_read16(0xFBB0U, (uint16_t)(0x262U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + 1U));
    dst = (uint16_t)(mem_read16(0xFBB0U, 0x266U));
    seg_ds = mem_read16(0xFBB0U, (uint16_t)(0x266U + 2U));
    vrtx_qwait(mem_read16(seg_ds, dst));
    acc = (uint16_t)dsy_dispatch_touch_panel_event();
    slot_a = (uint16_t)(0U);
L_003F:
    if ((int16_t)(slot_a) >= (int16_t)(0x0064U)) { goto L_0064; }
    dst = (uint16_t)(slot_a);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xFBB0U, 0x26AU));
    seg_ds = (uint16_t)(mem_read16(0xFBB0U, 0x26CU));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(0U));
    slot_a = (uint16_t)(slot_a + 1U);
    goto L_003F;
L_0064:
    dst = (uint16_t)(mem_read16(0xFBB0U, 0x26EU));
    seg_ds = mem_read16(0xFBB0U, (uint16_t)(0x26EU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    slot_a = (uint16_t)(0U);
L_0072:
    if ((int16_t)(slot_a) < (int16_t)(6U)) { goto L_007B; }
    goto L_01B7;
L_007B:
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)switch_rom_bank(acc);
    acc = (uint16_t)bank0_touch_panel_init(slot_a);
    acc = (uint16_t)switch_rom_bank(slot_g);
    slot_g = (uint16_t)(acc);
    slot_b = (uint16_t)(1U);
    dst = (uint16_t)(slot_a);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xFBB0U, 0x272U));
    seg_ds = (uint16_t)(mem_read16(0xFBB0U, 0x274U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    slot_f = (uint16_t)(acc);
    slot_e = (uint16_t)(data);
L_00C0:
    dst = (uint16_t)(slot_f);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc | mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    if ((acc) == 0U) { goto L_00D3; }
    slot_b = (uint16_t)(slot_b + 1U);
    slot_f = (uint16_t)(slot_f + 6U);
    goto L_00C0;
L_00D3:
    acc = (uint16_t)(slot_a);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xFBB0U, 0x27CU)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)(acc + mem_read16(0xFBB0U, 0x276U));
    data = (uint16_t)(mem_read16(0xFBB0U, 0x278U));
    slot_i = (uint16_t)(acc);
    slot_h = (uint16_t)(data);
    acc = (uint16_t)(slot_b);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xFBB0U, 0x27AU)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    dst = (uint16_t)(mem_read16(0xFBB0U, 0x25EU));
    seg_ds = mem_read16(0xFBB0U, (uint16_t)(0x25EU + 2U));
    acc = (uint16_t)dsy_alloc_panel_buffer(mem_read16(seg_ds, dst), acc);
    slot_d = (uint16_t)(acc);
    slot_c = (uint16_t)(data);
    dst = (uint16_t)(slot_i);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 6U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 8U), (uint16_t)(data));
    acc = (uint16_t)(slot_a);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xFBB0U, 0x27CU)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst + mem_read16(0xFBB0U, 0x276U));
    seg_ds = (uint16_t)(mem_read16(0xFBB0U, 0x278U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(0U));
    dst = (uint16_t)(slot_a);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xFBB0U, 0x272U));
    seg_ds = (uint16_t)(mem_read16(0xFBB0U, 0x274U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    slot_f = (uint16_t)(acc);
    slot_e = (uint16_t)(data);
L_014B:
    dst = (uint16_t)(slot_f);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc | mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    if ((acc) == 0U) { goto L_01A5; }
    memcpy_far_ds(slot_d, slot_c, dst);
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)switch_rom_bank(acc);
    slot_g = (uint16_t)(acc);
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    acc = (uint16_t)bank0_touch_panel_teardown(mem_read16(seg_ds, dst), mem_read16(seg_ds, (uint16_t)(dst + 2U)), mem_read16(seg_ds, (uint16_t)(dst + 4U)), 5U);
    acc = (uint16_t)switch_rom_bank(slot_g);
    slot_f = (uint16_t)(slot_f + 6U);
    slot_d = (uint16_t)(slot_d + 6U);
    goto L_014B;
L_01A5:
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(0U));
    slot_a = (uint16_t)(slot_a + 1U);
    goto L_0072;
L_01B7:
    acc = (uint16_t)dsy_handle_panel_message();
    return acc;
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0x97U));
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) - lo8(acc) - (uint16_t)carry_flag));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src + 0x2FU), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src + 0x2FU)) + lo8(cnt)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + mem_read8(seg_ds, (uint16_t)(base + src))));
    data = (uint16_t)(data - 1U);
    mem_write8(seg_ss, (uint16_t)(frame_bp + src + 0x2FU), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src + 0x2FU)) + lo8(cnt)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    data = (uint16_t)(data - 1U);
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, src)));
    { uint16_t swap_tmp = dst; dst = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    mem_write8(seg_ds, (uint16_t)(src - 0x68FCU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(src - 0x68FCU)) - lo8(cnt) - (uint16_t)carry_flag));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) - lo8(cnt) - (uint16_t)carry_flag));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src + 0x2FU), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src + 0x2FU)) + lo8(cnt)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + mem_read8(seg_ds, (uint16_t)(base + src))));
    stk_sp = (uint16_t)(stk_sp ^ data);
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst - 0x6706U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst - 0x6706U)) + hi8(data)));
    mem_write16(seg_ss, (uint16_t)(frame_bp + src + 0x2FU), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + src + 0x2FU)) + cnt));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src)) + lo8(cnt)));
    base = set_hi8(base, (uint8_t)(hi8(base) + hi8(base)));
    return acc;
}

/**
 * @brief dsy_handle_panel_message @ FBD8:0000 (phys 0xFBD80, 816 B, 258 insns)
 *        Task 08 DSY incoming panel/touch message dispatcher
 */
uint16_t dsy_handle_panel_message(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_cs = 0xFBD8U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    uint16_t slot_f = 0U;
    uint16_t slot_g = 0U;
    uint16_t slot_h = 0U;
    (void)slot_g;
    dst = (uint16_t)(mem_read16(0xFBD8U, 0x8C2U));
    seg_ds = mem_read16(0xFBD8U, (uint16_t)(0x8C2U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xFBD8U, 0x8C6U));
    seg_ds = mem_read16(0xFBD8U, (uint16_t)(0x8C6U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xFBD8U, 0x8CAU));
    seg_ds = mem_read16(0xFBD8U, (uint16_t)(0x8CAU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    acc = (uint16_t)dsy_lookup_panel_slot();
L_0029:
    dst = (uint16_t)(mem_read16(0xFBD8U, 0x8CEU));
    seg_ds = mem_read16(0xFBD8U, (uint16_t)(0x8CEU + 2U));
    acc = (uint16_t)ipc_recv_msg(mem_read16(seg_ds, dst), slot_f, seg_ss, 0x007AU, 1U);
    acc = (uint16_t)(slot_e);
    acc = (uint16_t)(acc - 1U);
    if ((uint16_t)(acc) <= (uint16_t)(6U)) { goto L_0051; }
    goto L_02D5;
L_0051:
    acc = (uint16_t)(acc << (1U & 0x1FU));
    base = (uint16_t)(acc);
    return acc;
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst + 1U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst + 1U)) + lo8(acc)));
    cnt = set_hi8(cnt, (uint8_t)(hi8(cnt) + mem_read8(seg_ss, (uint16_t)(frame_bp + 2U))));
    base = set_hi8(base, (uint8_t)(hi8(base) + hi8(base)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src + 0x7BDU), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src + 0x7BDU)) + lo8(base)));
    return acc;
    dst = (uint16_t)(mem_read16(0xFBD8U, 0x8C6U));
    seg_ds = mem_read16(0xFBD8U, (uint16_t)(0x8C6U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    vrtx_unlock();
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)switch_rom_bank(acc);
    mem_write16(seg_ss, (uint16_t)(frame_bp - 0xA4U), (uint16_t)(acc));
    acc = (uint16_t)banked_svc_helper_b();
L_008F:
    acc = (uint16_t)switch_rom_bank(mem_read16(seg_ss, (uint16_t)(frame_bp - 0xA4U)));
    dst = (uint16_t)(mem_read16(0xFBD8U, 0x8D2U));
    seg_ds = mem_read16(0xFBD8U, (uint16_t)(0x8D2U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    goto L_02D5;
    dst = (uint16_t)(mem_read16(0xFBD8U, 0x8CAU));
    seg_ds = mem_read16(0xFBD8U, (uint16_t)(0x8CAU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
    acc = (uint16_t)str_ncopy_far(mem_read16(0xFBD8U, 0x8D6U), mem_read16(0xFBD8U, 0x8D8U), slot_a, seg_ss, 0x006EU);
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)switch_rom_bank(acc);
    mem_write16(seg_ss, (uint16_t)(frame_bp - 0xA4U), (uint16_t)(acc));
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)bank0_touch_panel_teardown(mem_read16(0xFBD8U, 0x8DAU), mem_read16(0xFBD8U, 0x8DCU), acc, acc);
L_00F0:
    acc = (uint16_t)switch_rom_bank(mem_read16(seg_ss, (uint16_t)(frame_bp - 0xA4U)));
    goto L_02D5;
    acc = (uint16_t)str_ncopy_far(mem_read16(0xFBD8U, 0x8D6U), mem_read16(0xFBD8U, 0x8D8U), slot_d, slot_c, 0x00DCU);
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)switch_rom_bank(acc);
    mem_write16(seg_ss, (uint16_t)(frame_bp - 0xA4U), (uint16_t)(acc));
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)bank0_touch_panel_teardown(mem_read16(0xFBD8U, 0x8DAU), mem_read16(0xFBD8U, 0x8DCU), acc, acc);
    goto L_008F;
    acc = (uint16_t)(slot_f);
    slot_h = (uint16_t)(acc);
    slot_g = (uint16_t)(data);
    src = (uint16_t)(slot_h);
    seg_es = seg_ds;
    dst = (uint16_t)(mem_read16(0xFBD8U, 0x8DEU));
    seg_ds = mem_read16(0xFBD8U, (uint16_t)(0x8DEU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(mem_read16(seg_es, (uint16_t)(src + 6U)))) { goto L_0176; }
    dst = (uint16_t)(mem_read16(0xFBD8U, 0x8E2U));
    seg_ds = mem_read16(0xFBD8U, (uint16_t)(0x8E2U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(mem_read16(seg_es, (uint16_t)(src + 8U)))) { goto L_0176; }
    dst = (uint16_t)(mem_read16(0xFBD8U, 0x8E6U));
    seg_ds = mem_read16(0xFBD8U, (uint16_t)(0x8E6U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
    goto L_0198;
L_0176:
    dst = (uint16_t)(mem_read16(0xFBD8U, 0x8E6U));
    seg_ds = mem_read16(0xFBD8U, (uint16_t)(0x8E6U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    src = (uint16_t)(slot_h);
    seg_es = seg_ds;
    dst = (uint16_t)(mem_read16(0xFBD8U, 0x8DEU));
    seg_ds = mem_read16(0xFBD8U, (uint16_t)(0x8DEU + 2U));
    acc = (uint16_t)(mem_read16(seg_es, (uint16_t)(src + 6U)));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xFBD8U, 0x8E2U));
    seg_ds = mem_read16(0xFBD8U, (uint16_t)(0x8E2U + 2U));
    acc = (uint16_t)(mem_read16(seg_es, (uint16_t)(src + 8U)));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
L_0198:
    dst = (uint16_t)(slot_h);
    seg_ds = seg_ds;
    acc = (uint16_t)dsy_update_active_panel(mem_read16(seg_ds, (uint16_t)(dst + 6U)), mem_read16(seg_ds, (uint16_t)(dst + 8U)), mem_read16(seg_ds, (uint16_t)(dst + 4U)));
    vrtx_lock();
    dst = (uint16_t)(mem_read16(0xFBD8U, 0x8EAU));
    seg_ds = mem_read16(0xFBD8U, (uint16_t)(0x8EAU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + 1U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((int16_t)(acc) < (int16_t)(0x0015U)) { goto L_01C3; }
    mem_write16(seg_ds, dst, (uint16_t)(0U));
L_01C3:
    src = (uint16_t)(mem_read16(0xFBD8U, 0x8EEU));
    seg_es = mem_read16(0xFBD8U, (uint16_t)(0x8EEU + 2U));
    dst = (uint16_t)(mem_read16(0xFBD8U, 0x8EAU));
    seg_ds = mem_read16(0xFBD8U, (uint16_t)(0x8EAU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(mem_read16(seg_es, src))) { goto L_01E6; }
    dst = (uint16_t)(mem_read16(0xFBD8U, 0x8EEU));
    seg_ds = mem_read16(0xFBD8U, (uint16_t)(0x8EEU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + 1U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((int16_t)(acc) < (int16_t)(0x0015U)) { goto L_01E6; }
    mem_write16(seg_ds, dst, (uint16_t)(0U));
L_01E6:
    base = (uint16_t)(mem_read16(0xFBD8U, 0x8EAU));
    seg_ds = mem_read16(0xFBD8U, (uint16_t)(0x8EAU + 2U));
    dst = (uint16_t)(mem_read16(seg_ds, base));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xFBD8U, 0x8F2U));
    seg_ds = (uint16_t)(mem_read16(0xFBD8U, 0x8F4U));
    src = (uint16_t)(mem_read16(0xFBD8U, 0x8DEU));
    seg_es = mem_read16(0xFBD8U, (uint16_t)(0x8DEU + 2U));
    acc = (uint16_t)(mem_read16(seg_es, src));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    seg_ds = (uint16_t)(mem_read16(0xFBD8U, 0x8ECU));
    dst = (uint16_t)(mem_read16(seg_ds, base));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xFBD8U, 0x8F2U));
    seg_ds = (uint16_t)(mem_read16(0xFBD8U, 0x8F4U));
    src = (uint16_t)(mem_read16(0xFBD8U, 0x8E2U));
    seg_es = mem_read16(0xFBD8U, (uint16_t)(0x8E2U + 2U));
    acc = (uint16_t)(mem_read16(seg_es, src));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(acc));
    vrtx_unlock();
    goto L_02D5;
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)switch_rom_bank(acc);
    mem_write16(seg_ss, (uint16_t)(frame_bp - 0xA4U), (uint16_t)(acc));
    acc = (uint16_t)banked_svc_helper_c(4U);
    acc = (uint16_t)banked_svc_helper_b();
    goto L_00F0;
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)switch_rom_bank(acc);
    mem_write16(seg_ss, (uint16_t)(frame_bp - 0xA4U), (uint16_t)(acc));
    acc = (uint16_t)banked_svc_helper_c(5U);
    goto L_00F0;
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)switch_rom_bank(acc);
    mem_write16(seg_ss, (uint16_t)(frame_bp - 0xA4U), (uint16_t)(acc));
    mem_write16(seg_ss, (uint16_t)(frame_bp - 0x9EU), (uint16_t)(0x0034U));
    if ((uint16_t)(slot_b) != (uint16_t)(0U)) { goto L_02A0; }
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)banked_svc_helper_d(7U, acc);
    mem_write16(seg_ss, (uint16_t)(frame_bp - 0x9CU), (uint16_t)(5U));
    goto L_02B6;
L_02A0:
    acc = (uint16_t)banked_svc_helper_e(5U);
    if ((acc) == 0U) { goto L_02C4; }
    mem_write16(seg_ss, (uint16_t)(frame_bp - 0x9CU), (uint16_t)(2U));
L_02B6:
    acc = (uint16_t)banked_svc_helper_f((uint16_t)(frame_bp - 0xA2U), seg_ss);
L_02C4:
    acc = (uint16_t)switch_rom_bank(mem_read16(seg_ss, (uint16_t)(frame_bp - 0xA4U)));
    acc = (uint16_t)ipc_send_msg_locked();
L_02D5:
    if ((uint16_t)(slot_f) == (uint16_t)(0xF000U)) { goto L_02E7; }
    vrtx_qsignal(slot_f);
L_02E7:
    vrtx_lock();
    dst = (uint16_t)(mem_read16(0xFBD8U, 0x8C6U));
    seg_ds = mem_read16(0xFBD8U, (uint16_t)(0x8C6U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_0322; }
    dst = (uint16_t)(mem_read16(0xFBD8U, 0x8C2U));
    seg_ds = mem_read16(0xFBD8U, (uint16_t)(0x8C2U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_0322; }
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) - 1U));
    vrtx_unlock();
    acc = (uint16_t)ipc_send_msg(0xF00CU, 0x0912U, seg_cs, 0x000AU, 1U);
    goto L_02E7;
L_0322:
    vrtx_unlock();
    goto L_0029;
    return acc;
}

/**
 * @brief dsy_update_active_panel @ FBD8:0330 (phys 0xFC0B0, 763 B, 283 insns)
 *        Update and redraw active touchscreen menu panel
 */
uint16_t dsy_update_active_panel(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_cs = 0xFBD8U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    uint16_t slot_f = 0U;
    uint16_t slot_g = 0U;
    uint16_t slot_h = 0U;
    uint16_t slot_i = 0U;
    uint16_t slot_j = 0U;
    uint16_t slot_k = 0U;
    uint16_t slot_l = 0U;
    uint16_t slot_m = 0U;
    uint16_t slot_n = 0U;
    uint16_t slot_o = 0U;
    uint16_t slot_p = 0U;
    uint16_t slot_q = 0U;
    uint16_t slot_r = 0U;
    uint16_t slot_s = 0U;
    uint16_t slot_t = 0U;
    uint16_t slot_u = 0U;
    uint16_t slot_v = 0U;
    uint16_t slot_w = 0U;
    uint16_t slot_x = 0U;
    uint16_t slot_y = 0U;
    uint16_t slot_z = 0U;
    (void)slot_d;
    (void)slot_e;
    (void)slot_f;
    (void)slot_g;
    (void)slot_h;
    (void)slot_j;
    (void)slot_k;
    (void)slot_y;
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)switch_rom_bank(acc);
    slot_z = (uint16_t)(acc);
    acc = (uint16_t)bank0_touch_panel_redraw(arg_a, arg_b, slot_n, seg_ss, slot_o, seg_ss, slot_p, seg_ss, slot_q, seg_ss, slot_r, seg_ss, slot_u, seg_ss, slot_v, seg_ss, slot_w, seg_ss, slot_x, seg_ss, arg_c);
    acc = (uint16_t)switch_rom_bank(slot_z);
    if ((uint16_t)(slot_r) != (uint16_t)(0U)) { goto L_0071; }
    if ((uint16_t)(slot_r) != (uint16_t)(0U)) { goto L_0096; }
    if ((uint16_t)(arg_b) == (uint16_t)(9U)) { goto L_0096; }
L_0071:
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)switch_rom_bank(acc);
    slot_z = (uint16_t)(acc);
    acc = (uint16_t)banked_svc_helper_c(5U);
    acc = (uint16_t)switch_rom_bank(slot_z);
L_0096:
    dst = (uint16_t)(mem_read16(0xFBD8U, 0x8F6U));
    seg_ds = mem_read16(0xFBD8U, (uint16_t)(0x8F6U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(1U)) { goto L_00CA; }
    if ((uint16_t)(arg_c) != (uint16_t)(1U)) { goto L_00CA; }
    acc = (uint16_t)(slot_n);
    acc = (uint16_t)(acc | slot_m);
    if ((acc) != 0U) { goto L_00B3; }
    goto L_02F5;
L_00B3:
    acc = (uint16_t)(slot_n);
    data = (uint16_t)(slot_m);
    if ((uint16_t)(data) != (uint16_t)(mem_read16(0xFBD8U, 0x8FCU))) { goto L_00CA; }
    if ((uint16_t)(acc) != (uint16_t)(mem_read16(0xFBD8U, 0x8FAU))) { goto L_00CA; }
    goto L_02F5;
L_00CA:
    acc = (uint16_t)(slot_n);
    data = (uint16_t)(slot_m);
    if ((uint16_t)(data) != (uint16_t)(mem_read16(0xFBD8U, 0x8FCU))) { goto L_00E1; }
    if ((uint16_t)(acc) != (uint16_t)(mem_read16(0xFBD8U, 0x8FAU))) { goto L_00E1; }
    goto L_02F5;
L_00E1:
    acc = (uint16_t)(slot_n);
    acc = (uint16_t)(acc | slot_m);
    if ((acc) == 0U) { goto L_00EC; }
    goto L_0230;
L_00EC:
    if ((int16_t)(arg_b) < (int16_t)(0x0012U)) { goto L_00F5; }
    goto L_0230;
L_00F5:
    dst = (uint16_t)(mem_read16(0xFBD8U, 0x8CEU));
    seg_ds = mem_read16(0xFBD8U, (uint16_t)(0x8CEU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    slot_i = (uint16_t)(acc);
    slot_h = (uint16_t)(0xF00AU);
    slot_g = (uint16_t)(0x0015U);
    acc = (uint16_t)(arg_a);
    slot_f = (uint16_t)(acc);
    acc = (uint16_t)(arg_b);
    slot_e = (uint16_t)(acc);
    dst = (uint16_t)(mem_read16(0xFBD8U, 0x8FEU));
    seg_ds = mem_read16(0xFBD8U, (uint16_t)(0x8FEU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    slot_d = (uint16_t)(acc);
    acc = (uint16_t)ipc_send_msg(0xF00AU, slot_i, seg_ss, 0x0010U, 1U);
    dst = (uint16_t)(mem_read16(0xFBD8U, 0x8FEU));
    seg_ds = mem_read16(0xFBD8U, (uint16_t)(0x8FEU + 2U));
    acc = (uint16_t)ipc_recv_msg(mem_read16(seg_ds, dst), slot_c, seg_ss, 0x0016U, 1U);
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)switch_rom_bank(acc);
    slot_z = (uint16_t)(acc);
    acc = (uint16_t)banked_svc_helper_c(4U);
    acc = (uint16_t)switch_rom_bank(slot_z);
    acc = (uint16_t)ipc_send_msg_locked();
    if ((int16_t)(slot_b) > (int16_t)(0U)) { goto L_0187; }
    goto L_02F5;
L_0187:
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)call_bank1_param_db_get(0x001CU, 0x000BU, acc, slot_s, seg_ss);
    if ((uint16_t)(slot_b) != (uint16_t)(1U)) { goto L_01E2; }
    acc = (uint16_t)(slot_a);
    if ((uint16_t)(acc) != (uint16_t)(slot_s)) { goto L_01B0; }
    goto L_02F5;
L_01B0:
    slot_k = (uint16_t)(0x0038U);
L_01B5:
    acc = (uint16_t)(acc + 1U);
    slot_j = (uint16_t)(acc);
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)switch_rom_bank(acc);
    slot_z = (uint16_t)(acc);
    acc = (uint16_t)banked_svc_helper_f(slot_l, seg_ss);
    acc = (uint16_t)switch_rom_bank(slot_z);
    goto L_02F5;
L_01E2:
    slot_t = (uint16_t)(0U);
L_01E7:
    acc = (uint16_t)(slot_b);
    acc = (uint16_t)(acc - 1U);
    if ((int16_t)(acc) <= (int16_t)(slot_t)) { goto L_0208; }
    src = (uint16_t)(slot_t);
    src = (uint16_t)(src << (1U & 0x1FU));
    dst = (uint16_t)(frame_bp);
    dst = (uint16_t)(dst + src);
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst - 0x10U)));
    if ((uint16_t)(acc) == (uint16_t)(slot_s)) { goto L_0208; }
    slot_t = (uint16_t)(slot_t + 1U);
    goto L_01E7;
L_0208:
    acc = (uint16_t)(slot_b);
    acc = (uint16_t)(acc - 1U);
    if ((uint16_t)(acc) != (uint16_t)(slot_t)) { goto L_0218; }
    slot_t = (uint16_t)(0U);
    goto L_021B;
L_0218:
    slot_t = (uint16_t)(slot_t + 1U);
L_021B:
    slot_k = (uint16_t)(0x0038U);
    src = (uint16_t)(slot_t);
    src = (uint16_t)(src << (1U & 0x1FU));
    dst = (uint16_t)(frame_bp);
    dst = (uint16_t)(dst + src);
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst - 0x10U)));
    goto L_01B5;
L_0230:
    acc = (uint16_t)(slot_n);
    acc = (uint16_t)(acc | slot_m);
    if ((acc) != 0U) { goto L_023B; }
    goto L_02F5;
L_023B:
    if ((int16_t)(slot_p) >= (int16_t)(0U)) { goto L_0244; }
    goto L_02D0;
L_0244:
    acc = (uint16_t)(slot_w);
    acc = (uint16_t)(acc - slot_u);
    acc = (uint16_t)(acc + 1U);
    if ((int16_t)(mem_read16(0xFBD8U, 0x902U)) != 0) { int32_t num = ((int32_t)(int16_t)data << 16) | acc; acc = (uint16_t)(num / (int16_t)(mem_read16(0xFBD8U, 0x902U))); data = (uint16_t)(num % (int16_t)(mem_read16(0xFBD8U, 0x902U))); }
    if ((int16_t)(mem_read16(0xFBD8U, 0x904U)) != 0) { int32_t num = ((int32_t)(int16_t)data << 16) | acc; acc = (uint16_t)(num / (int16_t)(mem_read16(0xFBD8U, 0x904U))); data = (uint16_t)(num % (int16_t)(mem_read16(0xFBD8U, 0x904U))); }
    dst = (uint16_t)(acc);
    acc = (uint16_t)(slot_u);
    if ((int16_t)(mem_read16(0xFBD8U, 0x902U)) != 0) { int32_t num = ((int32_t)(int16_t)data << 16) | acc; acc = (uint16_t)(num / (int16_t)(mem_read16(0xFBD8U, 0x902U))); data = (uint16_t)(num % (int16_t)(mem_read16(0xFBD8U, 0x902U))); }
    acc = (uint16_t)(acc + dst);
    slot_y = (uint16_t)(acc);
    dst = (uint16_t)(slot_n);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 10U)));
    acc = (uint16_t)(acc | mem_read16(seg_ds, (uint16_t)(dst + 12U)));
    if ((acc) != 0U) { goto L_0284; }
    goto L_02C6;
L_0284:
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)switch_rom_bank(acc);
    slot_z = (uint16_t)(acc);
    dst = (uint16_t)(slot_n);
    seg_ds = seg_ds;
    base = (uint16_t)(slot_n);
    seg_es = seg_ds;
    acc = indirect_far_call(seg_cs, mem_read16(seg_es, (uint16_t)(base + 10U)), slot_p, dst);
    acc = (uint16_t)switch_rom_bank(slot_z);
L_02C6:
    acc = (uint16_t)dsy_teardown_panel_context(0U, 0U, 0U, 0U, 0U, 0U);
    goto L_02F0;
L_02D0:
    if ((uint16_t)(slot_p) != (uint16_t)(0xFFFFU)) { goto L_02E1; }
    dst = (uint16_t)(slot_n);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x12U)));
    mem_write16(seg_ds, (uint16_t)(dst + 0x10U), (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x10U)) - acc));
    goto L_02F0;
L_02E1:
    if ((uint16_t)(slot_p) != (uint16_t)(0xFFFEU)) { goto L_02F0; }
    dst = (uint16_t)(slot_n);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x12U)));
    mem_write16(seg_ds, (uint16_t)(dst + 0x10U), (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x10U)) + acc));
L_02F0:
    acc = (uint16_t)ipc_send_msg_locked();
L_02F5:
    return acc;
}

/**
 * @brief dsy_teardown_panel_context @ FBD8:062B (phys 0xFC3AB, 563 B, 187 insns)
 *        Free dynamic touchscreen panel and release display resources
 */
uint16_t dsy_teardown_panel_context(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e, uint16_t arg_f)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    (void)slot_c;
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc | mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    if ((acc) != 0U) { goto L_0015; }
    goto L_00B9;
L_0015:
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)switch_rom_bank(acc);
    slot_e = (uint16_t)(acc);
    acc = (uint16_t)banked_svc_helper_c(5U);
    acc = (uint16_t)switch_rom_bank(slot_e);
    dst = (uint16_t)(mem_read16(0xFBD8U, 0x906U));
    seg_ds = mem_read16(0xFBD8U, (uint16_t)(0x906U + 2U));
    acc = (uint16_t)dsy_alloc_panel_buffer(mem_read16(seg_ds, dst), 0x000AU);
    slot_d = (uint16_t)(acc);
    slot_c = (uint16_t)(data);
    dst = (uint16_t)(mem_read16(0xFBD8U, 0x90AU));
    seg_ds = mem_read16(0xFBD8U, (uint16_t)(0x90AU + 2U));
    mem_write16(seg_ds, (uint16_t)(dst + 0x38U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 0x3AU), (uint16_t)(data));
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    acc = (uint16_t)(arg_c);
    mem_write16(seg_ds, (uint16_t)(dst + 4U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 6U), (uint16_t)(0U));
    mem_write16(seg_ds, (uint16_t)(dst + 8U), (uint16_t)(0U));
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)switch_rom_bank(acc);
    slot_e = (uint16_t)(acc);
    acc = (uint16_t)bank0_touch_panel_teardown(slot_b, slot_a, arg_c, arg_d);
    acc = (uint16_t)switch_rom_bank(slot_e);
L_00B9:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 4U)));
    acc = (uint16_t)(acc | mem_read16(seg_ds, (uint16_t)(dst + 6U)));
    if ((acc) != 0U) { goto L_0119; }
    if ((uint16_t)(arg_f) != (uint16_t)(0U)) { goto L_00DC; }
    if ((uint16_t)(arg_e) == (uint16_t)(9U)) { goto L_00DC; }
    if ((uint16_t)(arg_e) == (uint16_t)(6U)) { goto L_00DC; }
    if ((uint16_t)(arg_e) != (uint16_t)(7U)) { goto L_00F1; }
L_00DC:
    if ((uint16_t)(arg_f) == (uint16_t)(1U)) { goto L_00F1; }
    if ((uint16_t)(arg_f) == (uint16_t)(2U)) { goto L_00F1; }
    if ((uint16_t)(arg_f) == (uint16_t)(3U)) { goto L_00F1; }
    goto L_01FD;
L_00F1:
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)switch_rom_bank(acc);
    slot_e = (uint16_t)(acc);
    acc = (uint16_t)banked_svc_helper_c(4U);
    acc = (uint16_t)switch_rom_bank(slot_e);
    goto L_01FD;
L_0119:
    src = (uint16_t)(arg_a);
    seg_es = seg_ds;
    dst = (uint16_t)(mem_read16(0xFBD8U, 0x90AU));
    seg_ds = mem_read16(0xFBD8U, (uint16_t)(0x90AU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x28U)));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x2AU)));
    if ((uint16_t)(data) != (uint16_t)(mem_read16(seg_es, (uint16_t)(src + 6U)))) { goto L_0147; }
    if ((uint16_t)(acc) != (uint16_t)(mem_read16(seg_es, (uint16_t)(src + 4U)))) { goto L_0147; }
    dst = (uint16_t)(mem_read16(0xFBD8U, 0x90EU));
    seg_ds = mem_read16(0xFBD8U, (uint16_t)(0x90EU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    if ((uint16_t)(data) != (uint16_t)(arg_b)) { goto L_0147; }
    if ((uint16_t)(acc) == (uint16_t)(arg_a)) { goto L_00F1; }
L_0147:
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)switch_rom_bank(acc);
    slot_e = (uint16_t)(acc);
    acc = (uint16_t)banked_svc_helper_c(4U);
    acc = (uint16_t)switch_rom_bank(slot_e);
    dst = (uint16_t)(mem_read16(0xFBD8U, 0x906U));
    seg_ds = mem_read16(0xFBD8U, (uint16_t)(0x906U + 2U));
    acc = (uint16_t)dsy_alloc_panel_buffer(mem_read16(seg_ds, dst), 0x000AU);
    slot_d = (uint16_t)(acc);
    slot_c = (uint16_t)(data);
    dst = (uint16_t)(mem_read16(0xFBD8U, 0x90AU));
    seg_ds = mem_read16(0xFBD8U, (uint16_t)(0x90AU + 2U));
    mem_write16(seg_ds, (uint16_t)(dst + 0x2EU), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 0x30U), (uint16_t)(data));
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 4U)));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 6U)));
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    acc = (uint16_t)(arg_c);
    mem_write16(seg_ds, (uint16_t)(dst + 4U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 6U), (uint16_t)(0U));
    mem_write16(seg_ds, (uint16_t)(dst + 8U), (uint16_t)(0U));
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 4U)));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 6U)));
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)switch_rom_bank(acc);
    slot_e = (uint16_t)(acc);
    acc = (uint16_t)bank0_touch_panel_teardown(slot_b, slot_a, arg_c, arg_d);
    acc = (uint16_t)switch_rom_bank(slot_e);
    acc = (uint16_t)(arg_a);
    data = (uint16_t)(arg_b);
    dst = (uint16_t)(mem_read16(0xFBD8U, 0x90EU));
    seg_ds = mem_read16(0xFBD8U, (uint16_t)(0x90EU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
L_01FD:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 8U)));
    if ((uint16_t)(acc) != (uint16_t)(1U)) { goto L_022D; }
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)switch_rom_bank(acc);
    slot_e = (uint16_t)(acc);
    acc = (uint16_t)banked_svc_helper_c(4U);
    acc = (uint16_t)switch_rom_bank(slot_e);
L_022D:
    return acc;
}

/**
 * @brief dsy_lookup_panel_slot @ FBD8:085E (phys 0xFC5DE, 51 B, 20 insns)
 *        Look up panel descriptor slot in DSY state table
 */
uint16_t dsy_lookup_panel_slot(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    dst = (uint16_t)(mem_read16(0xFBD8U, 0x8E6U));
    seg_ds = mem_read16(0xFBD8U, (uint16_t)(0x8E6U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    acc = (uint16_t)(0xFFFFU);
    dst = (uint16_t)(mem_read16(0xFBD8U, 0x8E2U));
    seg_ds = mem_read16(0xFBD8U, (uint16_t)(0x8E2U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xFBD8U, 0x8DEU));
    seg_ds = mem_read16(0xFBD8U, (uint16_t)(0x8DEU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    acc = (uint16_t)(acc - acc);
    dst = (uint16_t)(mem_read16(0xFBD8U, 0x8EEU));
    seg_ds = mem_read16(0xFBD8U, (uint16_t)(0x8EEU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xFBD8U, 0x8EAU));
    seg_ds = mem_read16(0xFBD8U, (uint16_t)(0x8EAU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    return acc;
}

/**
 * @brief dsy_alloc_panel_buffer @ FBD8:0891 (phys 0xFC611, 4096 B, 65 insns)
 *        Allocate panel buffer from low-RAM memory pool with panic check
 */
uint16_t dsy_alloc_panel_buffer(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    bool carry_flag = false;
    acc = (uint16_t)mem_pool_get_typed_block(arg_a, arg_b);
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    acc = (uint16_t)(acc | data);
    if ((acc) != 0U) { goto L_0025; }
    fatal_panic_vector();
L_0025:
    acc = (uint16_t)(slot_b);
    data = (uint16_t)(slot_a);
    return acc;
    mem_write16(seg_ds, src, (uint16_t)(mem_read16(seg_ds, src) ^ base));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst + 0x26U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst + 0x26U)) + lo8(cnt)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write16(seg_ds, (uint16_t)(base + src - 0x68FCU), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src - 0x68FCU)) ^ data));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src)) - lo8(acc) - (uint16_t)carry_flag));
    mem_write8(seg_ds, (uint16_t)(src + 0x31U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(src + 0x31U)) + lo8(base)));
    data = (uint16_t)(data - 1U);
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0x92U));
    acc = set_hi8(acc, (uint8_t)(0x5EU));
    mem_write8(seg_ds, (uint16_t)(src + 0x31U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(src + 0x31U)) + lo8(base)));
    mem_write8(seg_ds, (uint16_t)(src + 0x31U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(src + 0x31U)) + lo8(base)));
    mem_write8(seg_ds, (uint16_t)(src + 0x31U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(src + 0x31U)) + lo8(base)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0U));
    mem_write16(seg_ds, 0x5C00U, (uint16_t)(mem_read16(seg_ds, 0x5C00U) ^ acc));
    mem_write16(seg_ds, (uint16_t)(base + src), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src)) ^ cnt));
    mem_write8(seg_ds, (uint16_t)(src + 0x31U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(src + 0x31U)) + lo8(base)));
    mem_write16(seg_ds, (uint16_t)(base + src), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src)) + acc));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst + 0x4FAU), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst + 0x4FAU)) + hi8(data)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src + 0x2FU), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src + 0x2FU)) + lo8(cnt)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) ^ mem_read8(seg_ds, (uint16_t)(base + src))));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + mem_read8(seg_ds, (uint16_t)(base + src))));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    data = (uint16_t)(data - 1U);
    mem_write16(seg_ss, (uint16_t)(frame_bp + src + 0x2FU), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + src + 0x2FU)) + cnt));
    mem_write8(seg_ds, (uint16_t)(src + 0x31U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(src + 0x31U)) + lo8(base)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + hi8(data)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) | 0xF0U));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    base = set_hi8(base, (uint8_t)(hi8(base) + hi8(base)));
    return acc;
}
