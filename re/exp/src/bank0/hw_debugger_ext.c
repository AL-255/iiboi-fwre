/**
 * @file hw_debugger_ext.c
 * @brief Tektronix 11801 Executive Processor (EXP Bank 0) — DTEX Hardware Debugger.
 *
 * Idiomatic C99 reconstruction of all DTEX Hardware Debugger routines (action list editor,
 * memory peek/poke/fill/copy, loop execution) in ROM 0x8D860..0x91FFF. Complements hw_debugger.c.
 *
 * Functions reconstructed in this module: 65
 */

#include "bank0_internal.h"

/**
 * @brief Debugger console i/o: Read/return compact state flag or constant
 * @address 8D86:00B0 (phys 0x8D910, 9 bytes)
 */
uint16_t dbg_io_get_state_flag(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex debugger action editor: Process subsystem entry/record
 * @address 8DEF:0000 (phys 0x8DEF0, 70 bytes)
 */
uint16_t dbg_ed_process_entry(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    acc = (uint16_t)(mode_arg);
    hi_word = (uint16_t)(flags_arg);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    count = (uint16_t)(0xCU);
L_0017:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    hi_word = (uint16_t)(rotl16((uint16_t)(hi_word), (uint8_t)(1U)));
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_0017;
    acc = (uint16_t)(0U);
    hi_word = (uint16_t)((uint16_t)(hi_word) & (uint16_t)(0xF000U));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = (uint16_t)(mode_arg);
    hi_word = (uint16_t)(flags_arg);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFFFFU));
    hi_word = (uint16_t)(0U);
    state_val = (uint16_t)((uint16_t)(state_val) | (uint16_t)(acc));
    cur_val = (uint16_t)((uint16_t)(cur_val) | (uint16_t)(hi_word));
    hi_word = (uint16_t)(cur_val);
    acc = (uint16_t)(state_val);
    return acc;
}

/**
 * @brief Dtex debugger action editor: Process subsystem entry/record (init)
 * @address 8DEF:0046 (phys 0x8DF36, 48 bytes)
 */
uint16_t dbg_ed_process_entry_init(void)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t cur_val = 0U;

    cur_val = (uint16_t)(0U);
L_0051:
    if ((int16_t)(cur_val) >= (int16_t)(0x17U)) goto L_0070;
    dst_off = (uint16_t)(cur_val);
    SET_LO(count, 4U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x8DEFU, 0x2DA6U)));
    data_seg = (uint16_t)(mem_rd16(0x8DEFU, 0x2DA8U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_0051;
L_0070:
    return acc;
}

/**
 * @brief Dtex debugger action editor: Execute extended subsystem routine
 * @address 8DEF:01DC (phys 0x8E0CC, 203 bytes)
 * @strings "%02x"
 */
uint16_t dbg_ed_exec_routine(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t extra_seg = 0x8DEFU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    uint16_t saved_val = 0U;
    uint16_t work_word = 0U;
    uint16_t match_flag = 0U;
    uint16_t retry_cnt = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = dbg_format_action_header(acc, stack_seg, mode_arg, flags_arg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    hi_word = (uint16_t)(stack_seg);
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    hi_word = (uint16_t)(stack_seg);
    work_word = (uint16_t)(acc);
    saved_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U))) == (uint16_t)(0U)) goto L_0222;
    acc = (uint16_t)(mem_rd16(0x8DEFU, 0x2DB2U));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2DB4U));
    goto L_022C;
L_0222:
    acc = (uint16_t)(mem_rd16(0x8DEFU, 0x2DB6U));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2DB8U));
L_022C:
    retry_cnt = (uint16_t)(acc);
    match_flag = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U)));
    cur_val = (uint16_t)(acc);
L_023B:
    acc = (uint16_t)(cur_val);
    cur_val = (uint16_t)((uint16_t)(cur_val) - 1U);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0287;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x46U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x46U) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    SET_HI(acc, 0U);
    acc = (uint16_t)(0x2FAEU);
    acc = sprintf_a(entry_seg, entry_off, acc, 0x8DEFU, acc);
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x46U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x46U) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x42U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x42U) + 2U));
    SET_LO(acc, mem_rd8(extra_seg, src_off));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    if ((int8_t)(mem_rd8(data_seg, dst_off)) < (int8_t)(0x20U)) goto L_0275;
    if ((int8_t)(mem_rd8(data_seg, dst_off)) <= (int8_t)(0x7EU)) goto L_027B;
L_0275:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x42U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x42U) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x2EU));
L_027B:
    work_word = (uint16_t)((uint16_t)(work_word) + 1U);
    retry_cnt = (uint16_t)((uint16_t)(retry_cnt) + 1U);
    entry_seg = (uint16_t)((uint16_t)(entry_seg) + (uint16_t)(3U));
    goto L_023B;
L_0287:
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = dbg_pad_line_spaces(acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = dtex_dispatch_state_init(acc, stack_seg);
    (void)saved_val;
    (void)match_flag;
    return acc;
}

/**
 * @brief Dtex debugger action editor: Execute subsystem operation
 * @address 8DEF:02A7 (phys 0x8E197, 160 bytes)
 * @strings "%04x"
 */
uint16_t dbg_ed_handle_operation(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    uint16_t saved_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = dbg_format_action_header(acc, stack_seg, mode_arg, flags_arg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    hi_word = (uint16_t)(stack_seg);
    saved_val = (uint16_t)(acc);
    entry_seg = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U))) == (uint16_t)(0U)) goto L_02E2;
    acc = (uint16_t)(mem_rd16(0x8DEFU, 0x2DB2U));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2DB4U));
    goto L_02EC;
L_02E2:
    acc = (uint16_t)(mem_rd16(0x8DEFU, 0x2DB6U));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2DB8U));
L_02EC:
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U)));
    cur_val = (uint16_t)(acc);
L_02FB:
    acc = (uint16_t)(cur_val);
    cur_val = (uint16_t)((uint16_t)(cur_val) - 1U);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0327;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x6U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x6U) + 2U));
    tmp_word = (uint16_t)((uint16_t)(tmp_word) + (uint16_t)(2U));
    acc = (uint16_t)(0x2FB3U);
    acc = sprintf_a(saved_val, entry_seg, acc, 0x8DEFU, mem_rd16(data_seg, dst_off));
    saved_val = (uint16_t)((uint16_t)(saved_val) + (uint16_t)(5U));
    goto L_02FB;
L_0327:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = dbg_pad_line_spaces(acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = dtex_dispatch_state_init(acc, stack_seg);
    (void)state_val;
    return acc;
}

/**
 * @brief DTEX hardware debugger interactive editor dispatcher
 * @address 8DEF:0347 (phys 0x8E237, 192 bytes)
 * @strings "DTEX_debuged : expected debug st"
 */
uint16_t dbg_dtex_editor_dispatch(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBAU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0397;
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = common_rom_e125_0000_fn(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x12U)), mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U)), acc, stack_seg);
    acc = (uint16_t)(8U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = dbg_copy_bytes(mem_rd16(0x8DEFU, 0x2DB2U), mem_rd16(0x8DEFU, 0x2DB4U), acc, stack_seg, acc);
    goto L_0401;
L_0397:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1AU);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBAU + 2U));
    acc = common_rom_e082_0000_fn(mem_rd16(data_seg, dst_off), mode_arg, flags_arg, acc, acc);
    acc = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBAU + 2U));
    acc = common_diag_report_status(mem_rd16(data_seg, dst_off), acc, mem_rd16(0x8DEFU, 0x2E82U), mem_rd16(0x8DEFU, 0x2E84U));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = (uint16_t)(8U);
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(6U));
    acc = dbg_copy_bytes(mem_rd16(0x8DEFU, 0x2DB2U), mem_rd16(0x8DEFU, 0x2DB4U), acc, hi_word, acc);
    acc = common_ui_draw_field(state_val, cur_val);
L_0401:
    return acc;
}

/**
 * @brief Dtex debugger action editor: handle 'DTEX_debuged : expected debug status'
 * @address 8DEF:0407 (phys 0x8E2F7, 192 bytes)
 * @strings "DTEX_debuged : expected debug st"
 */
uint16_t dbg_ed_dtex_debuged_expected(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBAU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0457;
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = common_rom_e125_009a_fn(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x12U)), mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U)), acc, stack_seg);
    acc = (uint16_t)(8U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = dbg_copy_words(mem_rd16(0x8DEFU, 0x2DB2U), mem_rd16(0x8DEFU, 0x2DB4U), acc, stack_seg, acc);
    goto L_04C1;
L_0457:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1AU);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBAU + 2U));
    acc = common_rom_e082_0000_fn(mem_rd16(data_seg, dst_off), mode_arg, flags_arg, acc, acc);
    acc = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBAU + 2U));
    acc = common_diag_report_status(mem_rd16(data_seg, dst_off), acc, mem_rd16(0x8DEFU, 0x2E82U), mem_rd16(0x8DEFU, 0x2E84U));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = (uint16_t)(8U);
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(6U));
    acc = dbg_copy_words(mem_rd16(0x8DEFU, 0x2DB2U), mem_rd16(0x8DEFU, 0x2DB4U), acc, hi_word, acc);
    acc = common_ui_draw_field(state_val, cur_val);
L_04C1:
    return acc;
}

/**
 * @brief Dtex debugger action editor: Execute subsystem operation (init)
 * @address 8DEF:04C7 (phys 0x8E3B7, 163 bytes)
 * @strings "DTEX_debuged : expected debug st"
 */
uint16_t dbg_ed_handle_operation_init(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBAU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_04FD;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x18U)));
    SET_HI(acc, 0U);
    acc = common_rom_e125_0136_fn(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x12U)), mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U)), acc);
    goto L_0545;
L_04FD:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1AU);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBAU + 2U));
    acc = common_rom_e082_0000_fn(mem_rd16(data_seg, dst_off), mode_arg, flags_arg, acc, acc);
    acc = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBAU + 2U));
    acc = common_diag_report_status(mem_rd16(data_seg, dst_off), acc, mem_rd16(0x8DEFU, 0x2E82U), mem_rd16(0x8DEFU, 0x2E84U));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = common_ui_draw_field(acc, hi_word);
L_0545:
    acc = (uint16_t)(8U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x18U)));
    SET_HI(acc, 0U);
    acc = dbg_fill_bytes(mem_rd16(0x8DEFU, 0x2DB6U), mem_rd16(0x8DEFU, 0x2DB8U), acc, acc);
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Dtex debugger action editor: Execute subsystem operation (reset)
 * @address 8DEF:056A (phys 0x8E45A, 157 bytes)
 * @strings "DTEX_debuged : expected debug st"
 */
uint16_t dbg_ed_handle_operation_reset(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBAU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_059D;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = common_rom_e125_01c3_fn(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x12U)), mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x18U)));
    goto L_05E5;
L_059D:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1AU);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBAU + 2U));
    acc = common_rom_e082_0000_fn(mem_rd16(data_seg, dst_off), mode_arg, flags_arg, acc, acc);
    acc = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBAU + 2U));
    acc = common_diag_report_status(mem_rd16(data_seg, dst_off), acc, mem_rd16(0x8DEFU, 0x2E82U), mem_rd16(0x8DEFU, 0x2E84U));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = common_ui_draw_field(acc, hi_word);
L_05E5:
    acc = (uint16_t)(8U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = dbg_fill_words(mem_rd16(0x8DEFU, 0x2DB6U), mem_rd16(0x8DEFU, 0x2DB8U), mem_rd16(data_seg, (uint16_t)(dst_off + 0x18U)), acc);
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Dtex debugger action editor: Execute extended subsystem routine (init)
 * @address 8DEF:0607 (phys 0x8E4F7, 204 bytes)
 * @strings "DTEX_debuged : expected debug st"
 */
uint16_t dbg_ed_exec_routine_init(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;

    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBAU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0663;
    acc = (uint16_t)(mem_rd16(0x8DEFU, 0x2DB2U));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2DB4U));
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U)));
    tmp_word = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U)));
    loop_idx = (uint16_t)(acc);
L_063A:
    acc = (uint16_t)(tmp_word);
    tmp_word = (uint16_t)((uint16_t)(tmp_word) - 1U);
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0647;
    goto L_06CD;
L_0647:
    acc = (uint16_t)(entry_seg);
    hi_word = (uint16_t)(entry_off);
    entry_seg = (uint16_t)((uint16_t)(entry_seg) + 1U);
    acc = (uint16_t)(loop_idx);
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + 1U);
    acc = io_in8_ptr(acc, acc, hi_word);
    goto L_063A;
L_0663:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1AU);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBAU + 2U));
    acc = common_rom_e082_0000_fn(mem_rd16(data_seg, dst_off), mode_arg, flags_arg, acc, acc);
    acc = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBAU + 2U));
    acc = common_diag_report_status(mem_rd16(data_seg, dst_off), acc, mem_rd16(0x8DEFU, 0x2E82U), mem_rd16(0x8DEFU, 0x2E84U));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = (uint16_t)(8U);
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(6U));
    acc = dbg_copy_bytes(mem_rd16(0x8DEFU, 0x2DB2U), mem_rd16(0x8DEFU, 0x2DB4U), acc, hi_word, acc);
    acc = common_ui_draw_field(state_val, cur_val);
L_06CD:
    return acc;
}

/**
 * @brief Dtex debugger action editor: Execute extended subsystem routine (reset)
 * @address 8DEF:06D3 (phys 0x8E5C3, 205 bytes)
 * @strings "DTEX_debuged : expected debug st"
 */
uint16_t dbg_ed_exec_routine_reset(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;

    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBAU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0730;
    acc = (uint16_t)(mem_rd16(0x8DEFU, 0x2DB2U));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2DB4U));
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U)));
    tmp_word = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U)));
    loop_idx = (uint16_t)(acc);
L_0706:
    acc = (uint16_t)(tmp_word);
    tmp_word = (uint16_t)((uint16_t)(tmp_word) - 1U);
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0713;
    goto L_079A;
L_0713:
    acc = (uint16_t)(entry_seg);
    hi_word = (uint16_t)(entry_off);
    entry_seg = (uint16_t)((uint16_t)(entry_seg) + (uint16_t)(2U));
    acc = io_in16_ptr(loop_idx, acc, hi_word);
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + (uint16_t)(2U));
    goto L_0706;
L_0730:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1AU);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBAU + 2U));
    acc = common_rom_e082_0000_fn(mem_rd16(data_seg, dst_off), mode_arg, flags_arg, acc, acc);
    acc = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBAU + 2U));
    acc = common_diag_report_status(mem_rd16(data_seg, dst_off), acc, mem_rd16(0x8DEFU, 0x2E82U), mem_rd16(0x8DEFU, 0x2E84U));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = (uint16_t)(8U);
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(6U));
    acc = dbg_copy_words(mem_rd16(0x8DEFU, 0x2DB2U), mem_rd16(0x8DEFU, 0x2DB4U), acc, hi_word, acc);
    acc = common_ui_draw_field(state_val, cur_val);
L_079A:
    return acc;
}

/**
 * @brief Dtex debugger action editor: Execute subsystem operation (setup)
 * @address 8DEF:07A0 (phys 0x8E690, 180 bytes)
 * @strings "DTEX_debuged : expected debug st"
 */
uint16_t dbg_ed_handle_operation_setup(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBAU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_07E7;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U)));
    tmp_word = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U)));
    loop_idx = (uint16_t)(acc);
L_07C3:
    acc = (uint16_t)(tmp_word);
    tmp_word = (uint16_t)((uint16_t)(tmp_word) - 1U);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_082F;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x18U)));
    SET_HI(acc, 0U);
    acc = (uint16_t)(loop_idx);
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + 1U);
    acc = io_out8(acc, acc);
    goto L_07C3;
L_07E7:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1AU);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBAU + 2U));
    acc = common_rom_e082_0000_fn(mem_rd16(data_seg, dst_off), mode_arg, flags_arg, acc, acc);
    acc = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBAU + 2U));
    acc = common_diag_report_status(mem_rd16(data_seg, dst_off), acc, mem_rd16(0x8DEFU, 0x2E82U), mem_rd16(0x8DEFU, 0x2E84U));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = common_ui_draw_field(acc, hi_word);
L_082F:
    acc = (uint16_t)(8U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x18U)));
    SET_HI(acc, 0U);
    acc = dbg_fill_bytes(mem_rd16(0x8DEFU, 0x2DB6U), mem_rd16(0x8DEFU, 0x2DB8U), acc, acc);
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Dtex debugger action editor: Execute subsystem operation (config)
 * @address 8DEF:0854 (phys 0x8E744, 174 bytes)
 * @strings "DTEX_debuged : expected debug st"
 */
uint16_t dbg_ed_handle_operation_config(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBAU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0898;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U)));
    tmp_word = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U)));
    loop_idx = (uint16_t)(acc);
L_0877:
    acc = (uint16_t)(tmp_word);
    tmp_word = (uint16_t)((uint16_t)(tmp_word) - 1U);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_08E0;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = io_out16(loop_idx, mem_rd16(data_seg, (uint16_t)(dst_off + 0x18U)));
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + (uint16_t)(2U));
    goto L_0877;
L_0898:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1AU);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBAU + 2U));
    acc = common_rom_e082_0000_fn(mem_rd16(data_seg, dst_off), mode_arg, flags_arg, acc, acc);
    acc = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBAU + 2U));
    acc = common_diag_report_status(mem_rd16(data_seg, dst_off), acc, mem_rd16(0x8DEFU, 0x2E82U), mem_rd16(0x8DEFU, 0x2E84U));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = common_ui_draw_field(acc, hi_word);
L_08E0:
    acc = (uint16_t)(8U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = dbg_fill_words(mem_rd16(0x8DEFU, 0x2DB6U), mem_rd16(0x8DEFU, 0x2DB8U), mem_rd16(data_seg, (uint16_t)(dst_off + 0x18U)), acc);
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Dtex debugger action editor: Execute extended subsystem routine (setup)
 * @address 8DEF:0902 (phys 0x8E7F2, 272 bytes)
 */
uint16_t dbg_ed_exec_routine_setup(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t extra_seg = 0x8DEFU;
    uint16_t stack_seg = 0U;
    uint16_t carry_bit = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    uint16_t saved_val = 0U;
    uint16_t work_word = 0U;
    uint16_t match_flag = 0U;
    uint16_t retry_cnt = 0U;
    uint16_t active_id = 0U;

    acc = (uint16_t)(0x1AU);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = memcpy_ds(acc, stack_seg, mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), acc);
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
    retry_cnt = (uint16_t)(acc);
    match_flag = (uint16_t)(hi_word);
    state_val = (uint16_t)(8U);
    cur_val = (uint16_t)(0U);
    saved_val = (uint16_t)(1U);
L_0940:
    if ((int16_t)(match_flag) < (int16_t)(0U)) goto L_094E;
    if ((int16_t)(match_flag) > (int16_t)(0U)) goto L_095A;
    if ((uint16_t)(retry_cnt) >= (uint16_t)(8U)) goto L_095A;
L_094E:
    acc = (uint16_t)(retry_cnt);
    hi_word = (uint16_t)(match_flag);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
L_095A:
    if ((uint16_t)(entry_off) == (uint16_t)(0U)) goto L_09A0;
    if ((uint16_t)(entry_seg) == (uint16_t)(0U)) goto L_0972;
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = dbg_dtex_editor_dispatch(acc, stack_seg);
    goto L_097C;
L_0972:
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = dbg_ed_exec_routine_init(acc, stack_seg);
L_097C:
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1EU))) == (uint16_t)(0U)) goto L_099A;
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = dbg_ed_exec_routine(acc, stack_seg);
L_099A:
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + (uint16_t)(8U));
    goto L_09DE;
L_09A0:
    if ((uint16_t)(entry_seg) == (uint16_t)(0U)) goto L_09B2;
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = dbg_ed_dtex_debuged_expected(acc, stack_seg);
    goto L_09BC;
L_09B2:
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = dbg_ed_exec_routine_reset(acc, stack_seg);
L_09BC:
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1EU))) == (uint16_t)(0U)) goto L_09DA;
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = dbg_ed_handle_operation(acc, stack_seg);
L_09DA:
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + (uint16_t)(0x10U));
L_09DE:
    tmp_word = (uint16_t)((uint16_t)(tmp_word) + (uint16_t)(0U) + carry_bit);
    retry_cnt = (uint16_t)((uint16_t)(retry_cnt) - (uint16_t)(8U));
    match_flag = (uint16_t)((uint16_t)(match_flag) - (uint16_t)(0U) - carry_bit);
    acc = dtex_enter_yes_continue();
    active_id = (uint16_t)(acc);
    if ((int16_t)(match_flag) < 0) goto L_0A09;
    if ((uint16_t)(match_flag) != (uint16_t)(0U)) goto L_0A00;
    if ((uint16_t)(retry_cnt) == (uint16_t)(0U)) goto L_0A09;
L_0A00:
    if ((uint16_t)(active_id) == (uint16_t)(0U)) goto L_0A09;
    goto L_0940;
L_0A09:
    acc = (uint16_t)(active_id);
    (void)saved_val;
    return acc;
}

/**
 * @brief Dtex debugger action editor: Execute extended subsystem routine (config)
 * @address 8DEF:0A12 (phys 0x8E902, 338 bytes)
 */
uint16_t dbg_ed_exec_routine_config(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t extra_seg = 0x8DEFU;
    uint16_t stack_seg = 0U;
    uint16_t carry_bit = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    uint16_t saved_val = 0U;
    uint16_t work_word = 0U;
    uint16_t match_flag = 0U;
    uint16_t retry_cnt = 0U;
    uint16_t active_id = 0U;

    acc = (uint16_t)(0x1AU);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = memcpy_ds(acc, stack_seg, mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), acc);
    saved_val = (uint16_t)(0U);
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x20U))) != (uint16_t)(0U)) goto L_0A4B;
    goto L_0B10;
L_0A4B:
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
    retry_cnt = (uint16_t)(acc);
    match_flag = (uint16_t)(hi_word);
    state_val = (uint16_t)(8U);
    cur_val = (uint16_t)(0U);
L_0A61:
    if ((int16_t)(match_flag) < (int16_t)(0U)) goto L_0A6F;
    if ((int16_t)(match_flag) > (int16_t)(0U)) goto L_0A7B;
    if ((uint16_t)(retry_cnt) >= (uint16_t)(8U)) goto L_0A7B;
L_0A6F:
    acc = (uint16_t)(retry_cnt);
    hi_word = (uint16_t)(match_flag);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
L_0A7B:
    if ((uint16_t)(entry_off) == (uint16_t)(0U)) goto L_0AB3;
    if ((uint16_t)(entry_seg) == (uint16_t)(0U)) goto L_0A93;
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = dbg_ed_handle_operation_init(acc, stack_seg);
    goto L_0A9D;
L_0A93:
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = dbg_ed_handle_operation_setup(acc, stack_seg);
L_0A9D:
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = dbg_ed_exec_routine(acc, stack_seg);
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + (uint16_t)(8U));
    goto L_0AE3;
L_0AB3:
    if ((uint16_t)(entry_seg) == (uint16_t)(0U)) goto L_0AC5;
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = dbg_ed_handle_operation_reset(acc, stack_seg);
    goto L_0ACF;
L_0AC5:
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = dbg_ed_handle_operation_config(acc, stack_seg);
L_0ACF:
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = dbg_ed_handle_operation(acc, stack_seg);
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + (uint16_t)(0x10U));
L_0AE3:
    tmp_word = (uint16_t)((uint16_t)(tmp_word) + (uint16_t)(0U) + carry_bit);
    retry_cnt = (uint16_t)((uint16_t)(retry_cnt) - (uint16_t)(8U));
    match_flag = (uint16_t)((uint16_t)(match_flag) - (uint16_t)(0U) - carry_bit);
    acc = dtex_enter_yes_continue();
    active_id = (uint16_t)(acc);
    if ((int16_t)(match_flag) < 0) goto L_0B5B;
    if ((uint16_t)(match_flag) != (uint16_t)(0U)) goto L_0B05;
    if ((uint16_t)(retry_cnt) == (uint16_t)(0U)) goto L_0B5B;
L_0B05:
    if ((uint16_t)(active_id) == (uint16_t)(0U)) goto L_0B0E;
    goto L_0A61;
L_0B0E:
    goto L_0B5B;
L_0B10:
    if ((uint16_t)(entry_off) == (uint16_t)(0U)) goto L_0B34;
    if ((uint16_t)(entry_seg) == (uint16_t)(0U)) goto L_0B28;
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = dbg_ed_handle_operation_init(acc, stack_seg);
    goto L_0B50;
L_0B28:
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = dbg_ed_handle_operation_setup(acc, stack_seg);
    goto L_0B50;
L_0B34:
    if ((uint16_t)(entry_seg) == (uint16_t)(0U)) goto L_0B46;
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = dbg_ed_handle_operation_reset(acc, stack_seg);
    goto L_0B50;
L_0B46:
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = dbg_ed_handle_operation_config(acc, stack_seg);
L_0B50:
    acc = dtex_enter_yes_continue();
    active_id = (uint16_t)(acc);
L_0B5B:
    acc = (uint16_t)(active_id);
    (void)saved_val;
    return acc;
}

/**
 * @brief Dtex debugger action editor: handle 'Verify failed - enter (y) yes to con'
 * @address 8DEF:0B64 (phys 0x8EA54, 378 bytes)
 * @strings "Verify failed - enter (y) yes to"
 */
uint16_t dbg_ed_verify_failed_enter(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t extra_seg = 0x8DEFU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    uint16_t saved_val = 0U;
    uint16_t work_word = 0U;
    uint16_t match_flag = 0U;
    uint16_t retry_cnt = 0U;

    acc = (uint16_t)(mem_rd16(0x8DEFU, 0x2DB2U));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2DB4U));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    acc = (uint16_t)(mem_rd16(0x8DEFU, 0x2DB6U));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2DB8U));
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    acc = (uint16_t)(mem_rd16(0x8DEFU, 0x2DB2U));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2DB4U));
    work_word = (uint16_t)(acc);
    saved_val = (uint16_t)(hi_word);
    acc = (uint16_t)(mem_rd16(0x8DEFU, 0x2DB6U));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2DB8U));
    retry_cnt = (uint16_t)(acc);
    match_flag = (uint16_t)(hi_word);
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U)));
    cur_val = (uint16_t)(acc);
    state_val = (uint16_t)(0U);
L_0BBF:
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU))) == (uint16_t)(0U)) goto L_0BE0;
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + 1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    entry_seg = (uint16_t)((uint16_t)(entry_seg) + 1U);
    SET_LO(acc, mem_rd8(extra_seg, src_off));
    goto L_0BF3;
L_0BE0:
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x14U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x14U) + 2U));
    retry_cnt = (uint16_t)((uint16_t)(retry_cnt) + (uint16_t)(2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x10U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x10U) + 2U));
    work_word = (uint16_t)((uint16_t)(work_word) + (uint16_t)(2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
L_0BF3:
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(extra_seg, src_off))) goto L_0BFA;
    state_val = (uint16_t)(1U);
L_0BFA:
    if ((uint16_t)(state_val) != (uint16_t)(0U)) goto L_0C03;
    goto L_0CC9;
L_0C03:
    acc = (uint16_t)(1U);
    acc = beeper_alert(acc);
    acc = (uint16_t)(0x1F4U);
    acc = vrtx_delay_ms(acc);
    acc = (uint16_t)(1U);
    acc = beeper_alert(acc);
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x20U))) != (uint16_t)(0U)) goto L_0C63;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x8U), (uint16_t)(0U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU))) == (uint16_t)(0U)) goto L_0C51;
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    acc = dbg_ed_exec_routine(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    goto L_0C60;
L_0C51:
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    acc = dbg_ed_handle_operation(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
L_0C60:
L_0C63:
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1EU))) != (uint16_t)(0U)) goto L_0C9F;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x8U), (uint16_t)(1U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU))) == (uint16_t)(0U)) goto L_0C8D;
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    acc = dbg_ed_exec_routine(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    goto L_0C9C;
L_0C8D:
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    acc = dbg_ed_handle_operation(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
L_0C9C:
L_0C9F:
    acc = (uint16_t)(0x2EC2U);
    acc = (uint16_t)(0x2FB8U);
    acc = dtex_copy_text_field_reset(acc, 0x8DEFU, acc, 0x8DEFU);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DC2U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DC2U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_0CC5;
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DC6U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DC6U + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x6EU)) goto L_0CD5;
L_0CC5:
    acc = (uint16_t)(0U);
    goto L_0CD8;
L_0CC9:
    cur_val = (uint16_t)((uint16_t)(cur_val) - 1U);
    if ((int16_t)(cur_val) <= (int16_t)(0U)) goto L_0CD5;
    goto L_0BBF;
L_0CD5:
    acc = (uint16_t)(1U);
L_0CD8:
    (void)tmp_word;
    (void)entry_off;
    (void)saved_val;
    (void)match_flag;
    return acc;
}

/**
 * @brief Dtex debugger action editor: Dispatch operation via switch jump table
 * @address 8DEF:0CDE (phys 0x8EBCE, 640 bytes)
 */
uint16_t dbg_ed_dispatch_state(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t extra_seg = 0x8DEFU;
    uint16_t carry_bit = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    uint16_t saved_val = 0U;
    uint16_t work_word = 0U;

    acc = (uint16_t)(1U);
    acc = dtex_sched_handle_operation_open(acc);
    acc = dtex_process_entry_setup();
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DCAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DCAU + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xF2U), (uint16_t)(0xFFFFU));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DCEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DCEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DAAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DAAU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
L_0D1F:
    acc = (uint16_t)(0xE0U);
    acc = (uint16_t)(0x8002U);
    acc = io_out8(acc, acc);
L_0D2F:
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1CU)));
    tmp_word = (uint16_t)(acc);
L_0D3D:
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1AU)));
    if ((uint16_t)(acc) <= (uint16_t)(3U)) goto L_0D50;
    goto L_0E65;
L_0D50:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_0D61;
        case 1U: goto L_0D6C;
        case 2U: goto L_0D73;
        case 3U: goto L_0D73;
        default: break;
    }
    /* popaw  */
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(0xD6CU));
    if (1) goto L_0D6C;
    if (1) return acc;
L_0D61:
    acc = dbg_ed_exec_routine_setup();
L_0D66:
    work_word = (uint16_t)(acc);
    goto L_0E65;
L_0D6C:
    acc = dbg_ed_exec_routine_config();
    goto L_0D66;
L_0D73:
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U)));
    saved_val = (uint16_t)(acc);
    entry_seg = (uint16_t)(hi_word);
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x12U)));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x14U), (uint16_t)(8U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)(0U));
L_0DA3:
    if ((int16_t)(loop_idx) < (int16_t)(0U)) goto L_0DB1;
    if ((int16_t)(loop_idx) > (int16_t)(0U)) goto L_0DC5;
    if ((uint16_t)(entry_off) >= (uint16_t)(8U)) goto L_0DC5;
L_0DB1:
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(entry_off);
    hi_word = (uint16_t)(loop_idx);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x14U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)(hi_word));
L_0DC5:
    acc = dbg_ed_exec_routine_config();
    work_word = (uint16_t)(acc);
    if ((uint16_t)(work_word) == (uint16_t)(0U)) goto L_0DDB;
    acc = dbg_ed_exec_routine_setup();
    work_word = (uint16_t)(acc);
L_0DDB:
    if ((uint16_t)(work_word) == (uint16_t)(0U)) goto L_0DF9;
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1AU)));
    if ((uint16_t)(acc) != (uint16_t)(3U)) goto L_0DF9;
    acc = dbg_ed_verify_failed_enter();
    work_word = (uint16_t)(acc);
L_0DF9:
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU))) != (uint16_t)(0U)) goto L_0E13;
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU))) == (uint16_t)(0U)) goto L_0E13;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x10U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U))) + (uint16_t)(0x10U)));
    goto L_0E1F;
L_0E13:
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x10U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U))) + (uint16_t)(8U)));
L_0E1F:
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x12U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x12U))) + (uint16_t)(0U) + carry_bit));
    entry_off = (uint16_t)((uint16_t)(entry_off) - (uint16_t)(8U));
    loop_idx = (uint16_t)((uint16_t)(loop_idx) - (uint16_t)(0U) - carry_bit);
    if ((uint16_t)(work_word) == (uint16_t)(0U)) goto L_0E45;
    if ((int16_t)(loop_idx) < 0) goto L_0E45;
    if ((uint16_t)(loop_idx) == (uint16_t)(0U)) goto L_0E3C;
    goto L_0DA3;
L_0E3C:
    if ((uint16_t)(entry_off) == (uint16_t)(0U)) goto L_0E45;
    goto L_0DA3;
L_0E45:
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(saved_val);
    hi_word = (uint16_t)(entry_seg);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x14U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)(hi_word));
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x10U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x12U), (uint16_t)(hi_word));
L_0E65:
    tmp_word = (uint16_t)((uint16_t)(tmp_word) - 1U);
    if ((uint16_t)(work_word) == (uint16_t)(0U)) goto L_0E77;
    if ((uint16_t)(tmp_word) == (uint16_t)(0U)) goto L_0E77;
    goto L_0D3D;
L_0E77:
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x26U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DAAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DAAU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
    if ((uint16_t)(work_word) == (uint16_t)(0U)) goto L_0EAB;
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U))));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0EAB;
    goto L_0D2F;
L_0EAB:
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U))));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0ED4;
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DCEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DCEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DAAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DAAU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
L_0ED4:
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DC2U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DC2U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_0F00;
    if ((uint16_t)(work_word) == (uint16_t)(0U)) goto L_0F00;
    if ((uint16_t)(mode_arg) != (uint16_t)(0U)) goto L_0F00;
    acc = (uint16_t)(0x2ED8U);
    acc = (uint16_t)(1U);
    acc = dtex_dispatch_state_reset(acc, acc, 0x8DEFU);
    acc = dtex_process_entry();
L_0F00:
    acc = (uint16_t)(0xC0U);
    acc = (uint16_t)(0x8002U);
    acc = io_out8(acc, acc);
    if ((uint16_t)(mode_arg) == (uint16_t)(0U)) goto L_0F1F;
    if ((uint16_t)(work_word) == (uint16_t)(0U)) goto L_0F1F;
    goto L_0D1F;
L_0F1F:
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DC2U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DC2U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_0F58;
    acc = dtex_process_entry_setup();
    acc = dbg_ed_process_entry_init();
    acc = dtex_process_entry_config();
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DCAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DCAU + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0xEEU), (uint8_t)(0x32U));
    acc = (uint16_t)(0x18U);
    acc = dtex_handle_operation_start(mem_rd16(0x8DEFU, 0x2DD2U), mem_rd16(0x8DEFU, 0x2DD4U), acc);
L_0F58:
    (void)base;
    return acc;
}

/**
 * @brief Dtex debugger action editor: Execute subsystem operation (open)
 * @address 8DEF:0F5E (phys 0x8EE4E, 124 bytes)
 */
uint16_t dbg_ed_handle_operation_open(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DD6U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DD6U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) >= (uint16_t)(7U)) goto L_0F90;
    acc = (uint16_t)(2U);
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(4U));
    { uint32_t prod = (uint32_t)acc * (uint32_t)(mem_rd16(0x8DEFU, 0x2DE0U)); acc = (uint16_t)prod; hi_word = (uint16_t)(prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x8DEFU, 0x2DDAU)));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2DDCU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x1DU));
    goto L_0FB4;
L_0F90:
    acc = (uint16_t)(2U);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DD6U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DD6U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xFFFFU));
    { uint32_t prod = (uint32_t)acc * (uint32_t)(mem_rd16(0x8DEFU, 0x2DE0U)); acc = (uint16_t)prod; hi_word = (uint16_t)(prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x8DEFU, 0x2DE2U)));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2DE4U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x24U));
L_0FB4:
    { uint32_t prod = (uint32_t)acc * (uint32_t)(mem_rd16(0x8DEFU, 0x2DDEU)); acc = (uint16_t)prod; hi_word = (uint16_t)(prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x8DEFU, 0x2DCAU)));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2DCCU));
    acc = dmm_handle_operation_stop(acc, hi_word, acc);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DD6U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DD6U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    frame_bp = (uint16_t)(acc);
    dst_off = (uint16_t)(hi_word);
    src_off = (uint16_t)(acc);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex debugger action editor: Execute subsystem operation (close)
 * @address 8DEF:0FDA (phys 0x8EECA, 119 bytes)
 */
uint16_t dbg_ed_handle_operation_close(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DD6U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DD6U + 2U));
    acc = (uint16_t)(mode_arg);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    if ((int16_t)(mode_arg) >= (int16_t)(7U)) goto L_1010;
    acc = (uint16_t)(3U);
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(4U));
    { uint32_t prod = (uint32_t)acc * (uint32_t)(mem_rd16(0x8DEFU, 0x2DE0U)); acc = (uint16_t)prod; hi_word = (uint16_t)(prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x8DEFU, 0x2DDAU)));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2DDCU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x1DU));
    goto L_1034;
L_1010:
    acc = (uint16_t)(3U);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DD6U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DD6U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xFFFFU));
    { uint32_t prod = (uint32_t)acc * (uint32_t)(mem_rd16(0x8DEFU, 0x2DE0U)); acc = (uint16_t)prod; hi_word = (uint16_t)(prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x8DEFU, 0x2DE2U)));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2DE4U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x24U));
L_1034:
    { uint32_t prod = (uint32_t)acc * (uint32_t)(mem_rd16(0x8DEFU, 0x2DDEU)); acc = (uint16_t)prod; hi_word = (uint16_t)(prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x8DEFU, 0x2DCAU)));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2DCCU));
    acc = dmm_handle_operation_stop(acc, hi_word, acc);
    frame_bp = (uint16_t)(acc);
    dst_off = (uint16_t)(hi_word);
    src_off = (uint16_t)(acc);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex debugger action editor: handle 'Write'
 * @address 8DEF:1051 (phys 0x8EF41, 1218 bytes)
 * @strings "Write", "Write/Read", "Wr/Rd/Verify"
 */
uint16_t dbg_ed_write(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t extra_seg = 0x8DEFU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t stack_sp = 0U;
    uint16_t carry_bit = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    hi_word = (uint16_t)(stack_seg);
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x9U)));
    /* cwde  */
    base = (uint16_t)(0x107FU);
    count = (uint16_t)(0x17U);
L_1071:
    base = (uint16_t)((uint16_t)(base) + 1U);
    base = (uint16_t)((uint16_t)(base) + 1U);
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_1071;
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(0x8DEFU, base))) goto L_107D;
    goto L_14B4;
L_107D:
    return indirect_call_near(0x8DEFU, mem_rd16(0x8DEFU, (uint16_t)(base + 0x2EU)));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off))));
    count = (uint16_t)((uint16_t)(count) + 1U);
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off))) + (uint8_t)(LO_BYTE(acc))));
    stack_sp = (uint16_t)((uint16_t)(stack_sp) + 1U);
    mem_wr8(data_seg, (uint16_t)(base + dst_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + dst_off))) + (uint8_t)(LO_BYTE(count))));
    stack_sp = (uint16_t)((uint16_t)(stack_sp) - 1U);
    mem_wr8(data_seg, dst_off, (uint8_t)((uint8_t)(mem_rd8(data_seg, dst_off)) + (uint8_t)(LO_BYTE(count))));
    src_off = (uint16_t)((uint16_t)(src_off) - 1U);
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) + (uint8_t)(LO_BYTE(hi_word))));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off))) + (uint8_t)(LO_BYTE(hi_word))));
    mem_wr8(data_seg, dst_off, (uint8_t)((uint8_t)(mem_rd8(data_seg, dst_off)) + (uint8_t)(LO_BYTE(hi_word))));
    acc = (uint16_t)((int16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off))) * (int16_t)(0x6CU));
    mem_wr8(data_seg, dst_off, (uint8_t)((uint8_t)(mem_rd8(data_seg, dst_off)) + (uint8_t)(HI_BYTE(count))));
    /* outsw dx, word ptr [si] */
    mem_wr8(stack_seg, (uint16_t)(frame_bp + src_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off))) + (uint8_t)(HI_BYTE(hi_word))));
    if (1) goto L_10A7;
L_10A7:
    if ((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off))) == (uint8_t)(0U)) goto L_10A9;
L_10A9:
    if ((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off))) == 0U) goto L_10AB;
L_10AB:
    if ((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off))) != 0U) goto L_10AD;
L_10AD:
    if ((int8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off))) < 0) goto L_10AF;
L_10AF:
    /* outsw dx, word ptr [si] */
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off - 0x1FEDU))) + carry_bit);
    count = (uint16_t)((uint16_t)(count) + (uint16_t)(acc) + carry_bit);
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off - 0x58EDU))) + carry_bit);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x62U) + carry_bit);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x10U) + carry_bit);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xF8U) + carry_bit);
    frame_bp = (uint16_t)((uint16_t)(frame_bp) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off))) + carry_bit);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x3FU) + carry_bit);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x90U) + carry_bit);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x79U) + carry_bit);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xB2U) + carry_bit);
    SET_LO(base, (uint8_t)(LO_BYTE(base)) + (uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off + 0x12U))) + carry_bit);
    acc = rom_far_call(0x3610U, 0xDD11U, stack_sp, hi_word);
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(dst_off) + carry_bit);
    mem_wr16(data_seg, (uint16_t)(base + dst_off + 0x13U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + dst_off + 0x13U))) + (uint16_t)(count) + carry_bit));
    acc = fpu_cmp(fpu_top(), fpu_rd_f32(stack_seg, (uint16_t)(frame_bp + src_off)));
    mem_wr16(data_seg, 0x3EC5U, (uint16_t)((uint16_t)(mem_rd16(data_seg, 0x3EC5U)) + (uint16_t)(frame_bp) + carry_bit));
    outb(0x002DU, (uint8_t)(LO_BYTE(acc)));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) > (uint16_t)(3U)) goto L_112E;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 1U: goto L_1106;
        case 2U: goto L_1112;
        case 3U: goto L_111E;
        default: break;
    }
    (void)int_disable();
    mem_wr8(data_seg, 0x1211U, (uint8_t)((uint8_t)(mem_rd8(data_seg, 0x1211U)) + (uint8_t)(LO_BYTE(acc)) + carry_bit));
    mem_wr16(data_seg, 0x2E11U, (uint16_t)((uint16_t)(mem_rd16(data_seg, 0x2E11U)) + (uint16_t)(base) + carry_bit));
    acc = (uint16_t)(mem_rd16(data_seg, 0x2E46U));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2E48U));
    goto L_1128;
L_1106:
    acc = (uint16_t)(mem_rd16(0x8DEFU, 0x2E4AU));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2E4CU));
    goto L_1128;
L_1112:
    acc = (uint16_t)(mem_rd16(0x8DEFU, 0x2E4EU));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2E50U));
    goto L_1128;
L_111E:
    acc = (uint16_t)(mem_rd16(0x8DEFU, 0x2E52U));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2E54U));
L_1128:
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
L_112E:
    cur_val = (uint16_t)(0U);
    goto L_14B4;
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1EU))) == (uint16_t)(0U)) goto L_1150;
    acc = (uint16_t)(mem_rd16(0x8DEFU, 0x2E56U));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2E58U));
    goto L_115A;
L_1150:
    acc = (uint16_t)(mem_rd16(0x8DEFU, 0x2E5AU));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2E5CU));
L_115A:
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
    cur_val = (uint16_t)(1U);
    goto L_14B4;
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x20U))) == (uint16_t)(0U)) goto L_1182;
    acc = (uint16_t)(mem_rd16(0x8DEFU, 0x2E56U));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2E58U));
    goto L_118C;
L_1182:
    acc = (uint16_t)(mem_rd16(0x8DEFU, 0x2E5AU));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2E5CU));
L_118C:
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
    cur_val = (uint16_t)(2U);
    goto L_14B4;
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU))) == (uint16_t)(0U)) goto L_11B4;
    acc = (uint16_t)(mem_rd16(0x8DEFU, 0x2E5EU));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2E60U));
    goto L_11BE;
L_11B4:
    acc = (uint16_t)(mem_rd16(0x8DEFU, 0x2E62U));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2E64U));
L_11BE:
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
    cur_val = (uint16_t)(3U);
    goto L_14B4;
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU))) == (uint16_t)(0U)) goto L_11E6;
    acc = (uint16_t)(mem_rd16(0x8DEFU, 0x2E66U));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2E68U));
    goto L_11F0;
L_11E6:
    acc = (uint16_t)(mem_rd16(0x8DEFU, 0x2E6AU));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2E6CU));
L_11F0:
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
    cur_val = (uint16_t)(4U);
    goto L_14B4;
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(0x2FE2U);
    acc = sprintf_a(entry_off, loop_idx, acc, 0x8DEFU, mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x12U)));
    acc = dtex_process_entry_stop(entry_off);
    acc = (uint16_t)(0x2FE7U);
    acc = str_len(entry_off, loop_idx);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(entry_off));
    hi_word = (uint16_t)(loop_idx);
    acc = sprintf_a(acc, hi_word, acc, 0x8DEFU);
    cur_val = (uint16_t)(5U);
    goto L_14B4;
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(0x2FECU);
    acc = sprintf_a(entry_off, loop_idx, acc, 0x8DEFU, mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U)));
    acc = dtex_process_entry_stop(entry_off);
    acc = (uint16_t)(0x2FF1U);
    acc = str_len(entry_off, loop_idx);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(entry_off));
    hi_word = (uint16_t)(loop_idx);
    acc = sprintf_a(acc, hi_word, acc, 0x8DEFU);
    cur_val = (uint16_t)(6U);
    goto L_14B4;
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(0x2FF6U);
    acc = sprintf_a(entry_off, loop_idx, acc, 0x8DEFU, mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU)));
    cur_val = (uint16_t)(7U);
    goto L_14B4;
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU))) == (uint16_t)(0U)) goto L_12F2;
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x18U)));
    SET_HI(acc, 0U);
    acc = (uint16_t)(0x2FF9U);
    goto L_1301;
L_12F2:
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(0x2FFEU);
L_1301:
    acc = sprintf_a(entry_off, loop_idx, acc, 0x8DEFU, mem_rd16(data_seg, (uint16_t)(dst_off + 0x18U)));
    acc = dtex_process_entry_stop(entry_off);
    acc = (uint16_t)(0x3003U);
    acc = str_len(entry_off, loop_idx);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(entry_off));
    hi_word = (uint16_t)(loop_idx);
    acc = sprintf_a(acc, hi_word, acc, 0x8DEFU);
    cur_val = (uint16_t)(8U);
    goto L_14B4;
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(0x3008U);
    acc = sprintf_a(entry_off, loop_idx, acc, 0x8DEFU, mem_rd16(data_seg, (uint16_t)(dst_off + 0x1CU)));
    cur_val = (uint16_t)(9U);
    goto L_14B4;
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DEAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DEAU + 2U));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DAAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DAAU + 2U));
    acc = (uint16_t)(0x300BU);
    acc = sprintf_a(entry_off, loop_idx, acc, 0x8DEFU, mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off));
    cur_val = (uint16_t)(0xAU);
    goto L_14B4;
    acc = (uint16_t)(mem_rd16(0x8DEFU, 0x2E6EU));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2E70U));
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
    cur_val = (uint16_t)(0xBU);
    goto L_14B4;
    acc = (uint16_t)(mem_rd16(0x8DEFU, 0x2E6EU));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2E70U));
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
    cur_val = (uint16_t)(0xCU);
    goto L_14B4;
    acc = (uint16_t)(mem_rd16(0x8DEFU, 0x2E6EU));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2E70U));
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
    cur_val = (uint16_t)(0xDU);
    goto L_14B4;
    acc = (uint16_t)(mem_rd16(0x8DEFU, 0x2E72U));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2E74U));
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
    cur_val = (uint16_t)(0xEU);
    goto L_14B4;
    acc = (uint16_t)(mem_rd16(0x8DEFU, 0x2E6EU));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2E70U));
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
    cur_val = (uint16_t)(0xFU);
    goto L_14B4;
    acc = (uint16_t)(mem_rd16(0x8DEFU, 0x2E6EU));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2E70U));
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
    cur_val = (uint16_t)(0x10U);
    goto L_14B4;
    acc = (uint16_t)(mem_rd16(0x8DEFU, 0x2E76U));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2E78U));
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
    cur_val = (uint16_t)(0x11U);
    goto L_14B4;
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DEEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DEEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)(0x3014U);
    acc = sprintf_a(entry_off, loop_idx, acc, 0x8DEFU, acc);
    cur_val = (uint16_t)(0x12U);
    goto L_14B4;
    acc = (uint16_t)(mem_rd16(0x8DEFU, 0x2E76U));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2E78U));
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
    cur_val = (uint16_t)(0x13U);
    goto L_14B4;
    acc = (uint16_t)(mem_rd16(0x8DEFU, 0x2E7AU));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2E7CU));
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
    cur_val = (uint16_t)(0x14U);
    goto L_14B4;
    acc = (uint16_t)(mem_rd16(0x8DEFU, 0x2E7EU));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2E80U));
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
    cur_val = (uint16_t)(0x15U);
    goto L_14B4;
    entry_off = (uint16_t)(0x3017U);
    loop_idx = (uint16_t)(0x8DEFU);
    cur_val = (uint16_t)(0x16U);
L_14B4:
    acc = (uint16_t)(cur_val);
    SET_LO(count, 4U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x8DEFU, 0x2DA6U)));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2DA8U));
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    acc = common_rom_f98b_0050_fn(acc, hi_word, entry_off, loop_idx);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_150D;
    acc = dmm_copy_text_field_reset(mode_arg, flags_arg, idx_arg, val_arg);
    acc = str_copy(tmp_word, state_val, entry_off, loop_idx);
L_150D:
    return acc;
}

/**
 * @brief Dtex debugger action editor: Execute subsystem operation (start)
 * @address 8DEF:1513 (phys 0x8F403, 89 bytes)
 */
uint16_t dbg_ed_handle_operation_start(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t extra_seg = 0x8DEFU;
    uint16_t frame_bp = 0U;
    uint16_t carry_bit = 0U;

    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU))) == (uint16_t)(0U)) goto L_1536;
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DAEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DAEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    goto L_1544;
L_1536:
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DAEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DAEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x12U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U)));
L_1544:
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DF2U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DF2U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU))) != (uint16_t)(0U)) goto L_1568;
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DF2U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DF2U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) - (uint16_t)(1U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U))) - (uint16_t)(0U) - carry_bit));
L_1568:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex debugger action editor: Process subsystem entry/record (reset)
 * @address 8DEF:156C (phys 0x8F45C, 79 bytes)
 */
uint16_t dbg_ed_process_entry_reset(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t extra_seg = 0x8DEFU;
    uint16_t carry_bit = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    src_off = (uint16_t)(mem_rd16(data_seg, dst_off));
    extra_seg = mem_rd16(data_seg, (uint16_t)(dst_off + 2U));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DF2U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DF2U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x10U))));
    hi_word = (uint16_t)((uint16_t)(hi_word) - (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x12U))) - carry_bit);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU))) != (uint16_t)(0U)) goto L_15A7;
    cur_val = (uint16_t)((uint16_t)(cur_val) >> ((1U) & 0x1FU));
    state_val = (uint16_t)(rotr16((uint16_t)(state_val), (uint8_t)(1U)));
L_15A7:
    state_val = (uint16_t)((uint16_t)(state_val) + (uint16_t)(1U));
    cur_val = (uint16_t)((uint16_t)(cur_val) + (uint16_t)(0U) + carry_bit);
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
    return acc;
}

/**
 * @brief Dtex debugger action editor: Process subsystem entry/record (setup)
 * @address 8DEF:15BB (phys 0x8F4AB, 71 bytes)
 */
uint16_t dbg_ed_process_entry_setup(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t extra_seg = 0x8DEFU;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    acc = dbg_ed_process_entry_reset();
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U)));
    if ((uint16_t)(hi_word) > (uint16_t)(cur_val)) goto L_15E8;
    if ((uint16_t)(hi_word) < (uint16_t)(cur_val)) goto L_15FC;
    if ((uint16_t)(acc) <= (uint16_t)(state_val)) goto L_15FC;
L_15E8:
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x14U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)(hi_word));
L_15FC:
    return acc;
}

/**
 * @brief Dtex debugger action editor: Execute subsystem operation (stop)
 * @address 8DEF:1602 (phys 0x8F4F2, 91 bytes)
 */
uint16_t dbg_ed_handle_operation_stop(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t extra_seg = 0x8DEFU;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    acc = dbg_ed_handle_operation_start();
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DF2U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DF2U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x12U)));
    if ((uint16_t)(hi_word) > (uint16_t)(cur_val)) goto L_1639;
    if ((uint16_t)(hi_word) < (uint16_t)(cur_val)) goto L_1652;
    if ((uint16_t)(acc) <= (uint16_t)(state_val)) goto L_1652;
L_1639:
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    src_off = (uint16_t)(mem_rd16(data_seg, dst_off));
    extra_seg = mem_rd16(data_seg, (uint16_t)(dst_off + 2U));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DF2U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DF2U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    mem_wr16(extra_seg, (uint16_t)(src_off + 0x10U), (uint16_t)(acc));
    mem_wr16(extra_seg, (uint16_t)(src_off + 0x12U), (uint16_t)(hi_word));
L_1652:
    acc = dbg_ed_process_entry_setup();
    return acc;
}

/**
 * @brief Dtex debugger action editor: Execute extended subsystem routine (open)
 * @address 8DEF:165D (phys 0x8F54D, 342 bytes)
 */
uint16_t dbg_ed_exec_routine_open(void)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t extra_seg = 0x8DEFU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    uint16_t saved_val = 0U;
    uint16_t work_word = 0U;
    uint16_t match_flag = 0U;
    uint16_t retry_cnt = 0U;
    uint16_t active_id = 0U;

    acc = (uint16_t)(mem_rd16(0x8DEFU, 0x2DCAU));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2DCCU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xFAU));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = (uint16_t)(mem_rd16(0x8DEFU, 0x2DDAU));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2DDCU));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    acc = (uint16_t)(mem_rd16(0x8DEFU, 0x2DF6U));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2DF8U));
    match_flag = (uint16_t)(acc);
    work_word = (uint16_t)(hi_word);
L_1698:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    if ((int16_t)(mem_rd16(data_seg, dst_off)) >= (int16_t)(0U)) goto L_16A3;
    goto L_17AD;
L_16A3:
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DE6U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DE6U + 2U));
    dst_off = (uint16_t)(mem_rd16(data_seg, src_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x8DEFU, 0x2DFAU)));
    data_seg = (uint16_t)(mem_rd16(0x8DEFU, 0x2DFCU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    SET_LO(count, 3U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x8DEFU, 0x2DFEU)));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2E00U));
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    active_id = (uint16_t)(acc);
    retry_cnt = (uint16_t)(hi_word);
    saved_val = (uint16_t)(1U);
L_16DF:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x16U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x16U) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0U)) goto L_16EA;
    goto L_1775;
L_16EA:
    if ((uint16_t)(saved_val) != (uint16_t)(0U)) goto L_16F3;
    goto L_1775;
L_16F3:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x12U) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_1775;
L_16FB:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x16U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x16U) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) == (uint8_t)(0U)) goto L_1760;
    if ((uint16_t)(saved_val) == (uint16_t)(0U)) goto L_1760;
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    SET_LO(acc, mem_rd8(extra_seg, (uint16_t)(src_off + 0x9U)));
    if ((uint8_t)(LO_BYTE(acc)) != (uint8_t)(mem_rd8(data_seg, dst_off))) goto L_175B;
    saved_val = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x8U))) == (uint8_t)(0x31U)) goto L_1728;
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x8U))) != (uint8_t)(0x30U)) goto L_1745;
L_1728:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x8U), (uint8_t)(0x32U));
    acc = (uint16_t)(2U);
    acc = dmm_handle_operation_stop(dst_off, cur_val, loop_idx);
L_1745:
    acc = dbg_ed_write(state_val, cur_val, loop_idx, tmp_word);
    goto L_16FB;
L_175B:
    active_id = (uint16_t)((uint16_t)(active_id) + 1U);
    goto L_16FB;
L_1760:
    entry_seg = (uint16_t)((uint16_t)(entry_seg) + (uint16_t)(8U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    active_id = (uint16_t)(acc);
    retry_cnt = (uint16_t)(hi_word);
    goto L_16DF;
L_1775:
    if ((uint16_t)(saved_val) == (uint16_t)(0U)) goto L_179E;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x8U))) != (uint8_t)(0x32U)) goto L_179E;
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x8U), (uint8_t)(0x31U));
    acc = (uint16_t)(1U);
    acc = dmm_handle_operation_stop(dst_off, cur_val, loop_idx);
L_179E:
    state_val = (uint16_t)((uint16_t)(state_val) + (uint16_t)(0xAU));
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + (uint16_t)(6U));
    match_flag = (uint16_t)((uint16_t)(match_flag) + (uint16_t)(2U));
    goto L_1698;
L_17AD:
    (void)entry_off;
    (void)work_word;
    (void)retry_cnt;
    return acc;
}

/**
 * @brief Dtex debugger action editor: Execute extended subsystem routine (close)
 * @address 8DEF:17B3 (phys 0x8F6A3, 342 bytes)
 */
uint16_t dbg_ed_exec_routine_close(void)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t extra_seg = 0x8DEFU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    uint16_t saved_val = 0U;
    uint16_t work_word = 0U;
    uint16_t match_flag = 0U;
    uint16_t retry_cnt = 0U;
    uint16_t active_id = 0U;

    acc = (uint16_t)(mem_rd16(0x8DEFU, 0x2DCAU));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2DCCU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x172U));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = (uint16_t)(mem_rd16(0x8DEFU, 0x2DE2U));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2DE4U));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    acc = (uint16_t)(mem_rd16(0x8DEFU, 0x2E02U));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2E04U));
    match_flag = (uint16_t)(acc);
    work_word = (uint16_t)(hi_word);
L_17EE:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    if ((int16_t)(mem_rd16(data_seg, dst_off)) >= (int16_t)(0U)) goto L_17F9;
    goto L_1903;
L_17F9:
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E06U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E06U + 2U));
    dst_off = (uint16_t)(mem_rd16(data_seg, src_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x8DEFU, 0x2E0AU)));
    data_seg = (uint16_t)(mem_rd16(0x8DEFU, 0x2E0CU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    SET_LO(count, 3U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x8DEFU, 0x2E0EU)));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2E10U));
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    active_id = (uint16_t)(acc);
    retry_cnt = (uint16_t)(hi_word);
    saved_val = (uint16_t)(1U);
L_1835:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x16U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x16U) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0U)) goto L_1840;
    goto L_18CB;
L_1840:
    if ((uint16_t)(saved_val) != (uint16_t)(0U)) goto L_1849;
    goto L_18CB;
L_1849:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x12U) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_18CB;
L_1851:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x16U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x16U) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) == (uint8_t)(0U)) goto L_18B6;
    if ((uint16_t)(saved_val) == (uint16_t)(0U)) goto L_18B6;
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    SET_LO(acc, mem_rd8(extra_seg, (uint16_t)(src_off + 0x9U)));
    if ((uint8_t)(LO_BYTE(acc)) != (uint8_t)(mem_rd8(data_seg, dst_off))) goto L_18B1;
    saved_val = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x8U))) == (uint8_t)(0x31U)) goto L_187E;
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x8U))) != (uint8_t)(0x30U)) goto L_189B;
L_187E:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x8U), (uint8_t)(0x32U));
    acc = (uint16_t)(2U);
    acc = dmm_handle_operation_stop(dst_off, cur_val, loop_idx);
L_189B:
    acc = dbg_ed_write(state_val, cur_val, loop_idx, tmp_word);
    goto L_1851;
L_18B1:
    active_id = (uint16_t)((uint16_t)(active_id) + 1U);
    goto L_1851;
L_18B6:
    entry_seg = (uint16_t)((uint16_t)(entry_seg) + (uint16_t)(8U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    active_id = (uint16_t)(acc);
    retry_cnt = (uint16_t)(hi_word);
    goto L_1835;
L_18CB:
    if ((uint16_t)(saved_val) == (uint16_t)(0U)) goto L_18F4;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x8U))) != (uint8_t)(0x32U)) goto L_18F4;
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x8U), (uint8_t)(0x31U));
    acc = (uint16_t)(1U);
    acc = dmm_handle_operation_stop(dst_off, cur_val, loop_idx);
L_18F4:
    state_val = (uint16_t)((uint16_t)(state_val) + (uint16_t)(0xAU));
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + (uint16_t)(6U));
    match_flag = (uint16_t)((uint16_t)(match_flag) + (uint16_t)(2U));
    goto L_17EE;
L_1903:
    (void)entry_off;
    (void)work_word;
    (void)retry_cnt;
    return acc;
}

/**
 * @brief Dtex debugger action editor: Execute subsystem operation (update)
 * @address 8DEF:1909 (phys 0x8F7F9, 91 bytes)
 */
uint16_t dbg_ed_handle_operation_update(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t extra_seg = 0x8DEFU;
    uint16_t frame_bp = 0U;

    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x22U)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x24U))));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_193C;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x26U)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U))));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_1931;
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E06U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E06U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    goto L_1960;
L_1931:
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E06U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E06U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(2U));
    goto L_1960;
L_193C:
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x26U)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U))));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_1957;
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E06U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E06U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    goto L_1960;
L_1957:
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E06U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E06U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(3U));
L_1960:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex debugger action editor: Dispatch operation via switch jump table (init)
 * @address 8DEF:1964 (phys 0x8F854, 84 bytes)
 */
uint16_t dbg_ed_dispatch_state_init(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t extra_seg = 0x8DEFU;
    uint16_t frame_bp = 0U;
    uint16_t stack_sp = 0U;
    uint16_t carry_bit = 0U;

    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1AU)));
    if ((uint16_t)(acc) > (uint16_t)(3U)) goto L_19B4;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 1U: goto L_1995;
        case 2U: goto L_19A0;
        case 3U: goto L_19AB;
        default: break;
    }
    SET_LO(base, mem_rd8(data_seg, (uint16_t)(base + dst_off)));
    { uint16_t swap_tmp = (uint16_t)(frame_bp); frame_bp = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    mem_wr16(data_seg, (uint16_t)(base + src_off - 0x54E7U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off - 0x54E7U))) - (uint16_t)(stack_sp) - carry_bit));
    mem_wr16(data_seg, 0x3EC5U, (uint16_t)((uint16_t)(mem_rd16(data_seg, 0x3EC5U)) - (uint16_t)(frame_bp) - carry_bit));
    outb(0x002DU, (uint8_t)(LO_BYTE(acc)));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    goto L_19B4;
L_1995:
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DE6U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DE6U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    goto L_19B4;
L_19A0:
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DE6U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DE6U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(2U));
    goto L_19B4;
L_19AB:
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DE6U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DE6U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(3U));
L_19B4:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    return acc;
}

/**
 * @brief Dtex debugger action editor: Execute subsystem operation (refresh)
 * @address 8DEF:19B8 (phys 0x8F8A8, 145 bytes)
 */
uint16_t dbg_ed_handle_operation_refresh(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t extra_seg = 0x8DEFU;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DEAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DEAU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) >= (uint16_t)(0x63U)) goto L_19D9;
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E02U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E02U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(1U));
    goto L_19E7;
L_19D9:
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E02U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E02U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0U));
L_19E7:
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DEAU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DEAU + 2U));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E12U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E12U + 2U));
    acc = (uint16_t)(0xFBU);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mem_rd16(data_seg, dst_off)));
    if ((uint16_t)(acc) < (uint16_t)(mem_rd16(extra_seg, src_off))) goto L_1A07;
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E02U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E02U + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(1U));
    goto L_1A11;
L_1A07:
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E02U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E02U + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(0U));
L_1A11:
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DEEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DEEU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_1A31;
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E02U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E02U + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(1U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x10U), (uint16_t)(1U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x12U), (uint16_t)(1U));
    goto L_1A45;
L_1A31:
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E02U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E02U + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x10U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x12U), (uint16_t)(0U));
L_1A45:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex debugger action editor: Execute subsystem operation (apply)
 * @address 8DEF:1A49 (phys 0x8F939, 91 bytes)
 */
uint16_t dbg_ed_handle_operation_apply(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t extra_seg = 0x8DEFU;
    uint16_t frame_bp = 0U;

    acc = dbg_ed_handle_operation_refresh();
    acc = dbg_ed_handle_operation_start();
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU))) == (uint16_t)(0U)) goto L_1A82;
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DAEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DAEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    if ((int16_t)(acc) <= (int16_t)(1U)) goto L_1A82;
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DF6U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DF6U + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(1U));
    goto L_1A8C;
L_1A82:
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DF6U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DF6U + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(0U));
L_1A8C:
    acc = dbg_ed_dispatch_state_init();
    acc = dbg_ed_exec_routine_open();
    acc = dbg_ed_handle_operation_update();
    acc = dbg_ed_exec_routine_close();
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex debugger action editor: Execute subsystem operation (commit)
 * @address 8DEF:1AA4 (phys 0x8F994, 189 bytes)
 */
uint16_t dbg_ed_handle_operation_commit(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t extra_seg = 0x8DEFU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    acc = (uint16_t)(0x2AU);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E16U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E16U + 2U));
    acc = common_ui_clear_field(mem_rd16(data_seg, dst_off), acc);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = (uint16_t)(0x2AU);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    acc = memcpy_ds(state_val, hi_word, mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), acc);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x26U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x28U), (uint16_t)(hi_word));
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DCEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DCEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x2U)))) goto L_1B19;
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(extra_seg, src_off))) goto L_1B19;
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    goto L_1B30;
L_1B19:
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    src_off = (uint16_t)(mem_rd16(data_seg, dst_off));
    extra_seg = mem_rd16(data_seg, (uint16_t)(dst_off + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x22U)));
    data_seg = mem_rd16(extra_seg, (uint16_t)((uint16_t)(src_off + 0x22U) + 2U));
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x26U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x28U), (uint16_t)(hi_word));
L_1B30:
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x22U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x24U), (uint16_t)(hi_word));
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DEAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DEAU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
    return acc;
}

/**
 * @brief Dtex debugger action editor: Execute subsystem operation (sync)
 * @address 8DEF:1B61 (phys 0x8FA51, 173 bytes)
 */
uint16_t dbg_ed_handle_operation_sync(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t extra_seg = 0x8DEFU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    acc = (uint16_t)(0x2AU);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E16U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E16U + 2U));
    acc = common_ui_clear_field(mem_rd16(data_seg, dst_off), acc);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = (uint16_t)(0x2AU);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    acc = memcpy_ds(state_val, hi_word, mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), acc);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x22U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x24U), (uint16_t)(hi_word));
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x26U)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U))));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_1BD6;
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    src_off = (uint16_t)(mem_rd16(data_seg, dst_off));
    extra_seg = mem_rd16(data_seg, (uint16_t)(dst_off + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x26U)));
    data_seg = mem_rd16(extra_seg, (uint16_t)((uint16_t)(src_off + 0x26U) + 2U));
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x22U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x24U), (uint16_t)(hi_word));
L_1BD6:
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x26U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x28U), (uint16_t)(hi_word));
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DEAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DEAU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DAAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DAAU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
    return acc;
}

/**
 * @brief Dtex debugger action editor: Execute subsystem operation (flush)
 * @address 8DEF:1D04 (phys 0x8FBF4, 145 bytes)
 */
uint16_t dbg_ed_handle_operation_flush(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t extra_seg = 0x8DEFU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DEAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DEAU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) <= (uint16_t)(1U)) goto L_1D8F;
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DCEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DCEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x26U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
L_1D2C:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x26U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    acc = common_ui_draw_field(dst_off, cur_val);
    acc = (uint16_t)(loop_idx);
    hi_word = (uint16_t)(tmp_word);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(hi_word));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_1D2C;
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DCEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DCEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x26U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x28U), (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DAAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DAAU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DEAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DEAU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
L_1D8F:
    (void)state_val;
    return acc;
}

/**
 * @brief Dtex debugger action editor: Process subsystem entry/record (config)
 * @address 8DEF:1D95 (phys 0x8FC85, 40 bytes)
 */
uint16_t dbg_ed_process_entry_config(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t extra_seg = 0x8DEFU;
    uint16_t frame_bp = 0U;

    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x26U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DAAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DAAU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex debugger action editor: Process subsystem entry/record (open)
 * @address 8DEF:1DBD (phys 0x8FCAD, 40 bytes)
 */
uint16_t dbg_ed_process_entry_open(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t extra_seg = 0x8DEFU;
    uint16_t frame_bp = 0U;

    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x22U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x24U)));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DAAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DAAU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) - 1U));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex debugger action editor: Execute extended subsystem routine (start)
 * @address 8DEF:1DE5 (phys 0x8FCD5, 247 bytes)
 */
uint16_t dbg_ed_exec_routine_start(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t extra_seg = 0x8DEFU;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E1AU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E1AU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U))));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_1E53;
    acc = (uint16_t)(0xCU);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E16U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E16U + 2U));
    acc = common_ui_clear_field(mem_rd16(data_seg, dst_off), acc);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E1AU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E1AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    src_off = (uint16_t)(mem_rd16(data_seg, dst_off));
    extra_seg = mem_rd16(data_seg, (uint16_t)(dst_off + 2U));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DAEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DAEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    mem_wr16(extra_seg, (uint16_t)(src_off + 0x4U), (uint16_t)(acc));
    mem_wr16(extra_seg, (uint16_t)(src_off + 0x6U), (uint16_t)(hi_word));
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E1AU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E1AU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x8U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xAU), (uint16_t)(0U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E1AU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E1AU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E1EU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E1EU + 2U));
    goto L_1EC9;
L_1E53:
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E1EU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E1EU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U))));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_1ECE;
    acc = (uint16_t)(0xCU);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E16U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E16U + 2U));
    acc = common_ui_clear_field(mem_rd16(data_seg, dst_off), acc);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E1EU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E1EU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    src_off = (uint16_t)(mem_rd16(data_seg, dst_off));
    extra_seg = mem_rd16(data_seg, (uint16_t)(dst_off + 2U));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DAEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DAEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    mem_wr16(extra_seg, (uint16_t)(src_off + 0x4U), (uint16_t)(acc));
    mem_wr16(extra_seg, (uint16_t)(src_off + 0x6U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E1EU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E1EU + 2U));
    src_off = (uint16_t)(mem_rd16(data_seg, dst_off));
    extra_seg = mem_rd16(data_seg, (uint16_t)(dst_off + 2U));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E1AU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E1AU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    mem_wr16(extra_seg, (uint16_t)(src_off + 0x8U), (uint16_t)(acc));
    mem_wr16(extra_seg, (uint16_t)(src_off + 0xAU), (uint16_t)(hi_word));
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E1EU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E1EU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E1EU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E1EU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E1AU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E1AU + 2U));
L_1EC9:
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
L_1ECE:
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E1EU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E1EU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex debugger action editor: Execute extended subsystem routine (stop)
 * @address 8DEF:1EDC (phys 0x8FDCC, 323 bytes)
 */
uint16_t dbg_ed_exec_routine_stop(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    uint16_t saved_val = 0U;
    uint16_t work_word = 0U;
    uint16_t match_flag = 0U;
    uint16_t retry_cnt = 0U;
    uint16_t active_id = 0U;
    uint16_t res_code = 0U;

    acc = (uint16_t)(8U);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E16U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E16U + 2U));
    acc = common_ui_clear_field(mem_rd16(data_seg, dst_off), acc);
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x6U), (uint16_t)(0U));
    acc = dbg_ed_exec_routine_start();
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U))));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_1F2C;
    acc = (uint16_t)(entry_seg);
    hi_word = (uint16_t)(entry_off);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    goto L_1F5C;
L_1F2C:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
L_1F34:
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U))));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_1F4D;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    goto L_1F34;
L_1F4D:
    acc = (uint16_t)(entry_seg);
    hi_word = (uint16_t)(entry_off);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x6U), (uint16_t)(hi_word));
L_1F5C:
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DCEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DCEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    res_code = (uint16_t)(acc);
    active_id = (uint16_t)(hi_word);
    retry_cnt = (uint16_t)(0U);
    match_flag = (uint16_t)(0U);
L_1F76:
    acc = (uint16_t)(res_code);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(active_id));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_1F81;
    goto L_2004;
L_1F81:
    acc = (uint16_t)(0x2AU);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E16U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E16U + 2U));
    acc = common_ui_clear_field(mem_rd16(data_seg, dst_off), acc);
    work_word = (uint16_t)(acc);
    saved_val = (uint16_t)(hi_word);
    acc = (uint16_t)(0x2AU);
    acc = memcpy_ds(work_word, hi_word, res_code, active_id, acc);
    acc = (uint16_t)(retry_cnt);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(match_flag));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_1FC8;
    acc = (uint16_t)(work_word);
    hi_word = (uint16_t)(saved_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    goto L_1FE6;
L_1FC8:
    acc = (uint16_t)(work_word);
    hi_word = (uint16_t)(saved_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x14U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x14U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x26U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x28U), (uint16_t)(hi_word));
    acc = (uint16_t)(retry_cnt);
    hi_word = (uint16_t)(match_flag);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x10U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x10U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x22U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x24U), (uint16_t)(hi_word));
L_1FE6:
    acc = (uint16_t)(work_word);
    hi_word = (uint16_t)(saved_val);
    retry_cnt = (uint16_t)(acc);
    match_flag = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x18U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x18U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x26U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    res_code = (uint16_t)(acc);
    active_id = (uint16_t)(hi_word);
    goto L_1F76;
L_2004:
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DEAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DEAU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E12U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E12U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + (uint16_t)(acc)));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DEEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DEEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    return acc;
}

/**
 * @brief Dtex debugger action editor: Execute extended subsystem routine (update)
 * @address 8DEF:2108 (phys 0x8FFF8, 240 bytes)
 */
uint16_t dbg_ed_exec_routine_update(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t extra_seg = 0x8DEFU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    uint16_t saved_val = 0U;
    uint16_t work_word = 0U;
    uint16_t match_flag = 0U;

    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E1EU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E1EU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    match_flag = (uint16_t)(1U);
L_2128:
    acc = (uint16_t)(match_flag);
    if ((uint16_t)(acc) >= (uint16_t)(mode_arg)) goto L_215B;
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xFFFFU));
    if ((uint16_t)(acc) != (uint16_t)(match_flag)) goto L_2147;
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
L_2147:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    match_flag = (uint16_t)((uint16_t)(match_flag) + 1U);
    goto L_2128;
L_215B:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    match_flag = (uint16_t)(0U);
L_216E:
    acc = (uint16_t)(entry_seg);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(entry_off));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_21A2;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x26U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    work_word = (uint16_t)(acc);
    saved_val = (uint16_t)(hi_word);
    acc = common_ui_draw_field(dst_off, entry_off);
    acc = (uint16_t)(work_word);
    hi_word = (uint16_t)(saved_val);
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    match_flag = (uint16_t)((uint16_t)(match_flag) + 1U);
    goto L_216E;
L_21A2:
    if ((uint16_t)(mode_arg) != (uint16_t)(1U)) goto L_21C1;
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E1EU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E1EU + 2U));
    src_off = (uint16_t)(mem_rd16(data_seg, dst_off));
    extra_seg = mem_rd16(data_seg, (uint16_t)(dst_off + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    mem_wr16(extra_seg, src_off, (uint16_t)(acc));
    mem_wr16(extra_seg, (uint16_t)(src_off + 0x2U), (uint16_t)(hi_word));
    goto L_21D3;
L_21C1:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x6U), (uint16_t)(hi_word));
L_21D3:
    acc = common_ui_draw_field(state_val, cur_val);
    acc = (uint16_t)(match_flag);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E12U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E12U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) - (uint16_t)(acc)));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DEEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DEEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) - 1U));
    (void)tmp_word;
    (void)loop_idx;
    return acc;
}

/**
 * @brief Dtex debugger action editor: Process subsystem entry/record (close)
 * @address 8DEF:21F8 (phys 0x900E8, 54 bytes)
 */
uint16_t dbg_ed_process_entry_close(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DEEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DEEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    cur_val = (uint16_t)(acc);
    state_val = (uint16_t)(1U);
L_220F:
    acc = (uint16_t)(state_val);
    if ((uint16_t)(acc) > (uint16_t)(cur_val)) goto L_2228;
    acc = (uint16_t)(1U);
    acc = dbg_ed_exec_routine_update(acc);
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
    goto L_220F;
L_2228:
    return acc;
}

/**
 * @brief Dtex debugger action editor: Dispatch operation via switch jump table (reset)
 * @address 8DEF:222E (phys 0x9011E, 313 bytes)
 */
uint16_t dbg_ed_dispatch_state_reset(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t extra_seg = 0x8DEFU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DD6U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DD6U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    if ((uint16_t)(acc) <= (uint16_t)(8U)) goto L_2246;
    goto L_2357;
L_2246:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 1U: goto L_2282;
        case 2U: goto L_229E;
        case 3U: goto L_22B3;
        case 4U: goto L_22C8;
        case 5U: goto L_22DC;
        case 6U: goto L_2333;
        case 7U: goto L_2357;
        case 8U: goto L_2347;
        default: break;
    }
    /* popaw  */
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) & (uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off - 0x61DEU))));
    SET_HI(hi_word, (uint8_t)(HI_BYTE(hi_word)) & (uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off - 0x37DEU))));
    SET_LO(base, (uint8_t)(LO_BYTE(base)) & (uint8_t)(HI_BYTE(acc)));
    SET_HI(hi_word, (uint8_t)(HI_BYTE(hi_word)) & (uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off))));
    hi_word = (uint16_t)((uint16_t)(hi_word) & (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + 0x23U))));
    dst_off = (uint16_t)((uint16_t)(dst_off) + 1U);
    frame_bp = (uint16_t)((uint16_t)(frame_bp) & (uint16_t)(mem_rd16(data_seg, 0x3EC5U)));
    src_off = (uint16_t)(0xC42DU);
    acc = (uint16_t)((uint16_t)(acc) ^ (uint16_t)(0xC52EU));
    SET_HI(count, (uint8_t)(HI_BYTE(count)) & (uint8_t)(mem_rd8(data_seg, 0x58BU)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    mem_wr16(extra_seg, (uint16_t)(src_off + 0x10U), (uint16_t)(acc));
    mem_wr16(extra_seg, (uint16_t)(src_off + 0x12U), (uint16_t)(hi_word));
    acc = dbg_ed_process_entry_setup();
    goto L_2357;
L_2282:
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    src_off = (uint16_t)(mem_rd16(data_seg, dst_off));
    extra_seg = mem_rd16(data_seg, (uint16_t)(dst_off + 2U));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E22U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E22U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    mem_wr16(extra_seg, (uint16_t)(src_off + 0x14U), (uint16_t)(acc));
    mem_wr16(extra_seg, (uint16_t)(src_off + 0x16U), (uint16_t)(hi_word));
    goto L_2357;
L_229E:
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    src_off = (uint16_t)(mem_rd16(data_seg, dst_off));
    extra_seg = mem_rd16(data_seg, (uint16_t)(dst_off + 2U));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E26U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E26U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    mem_wr16(extra_seg, (uint16_t)(src_off + 0xEU), (uint16_t)(acc));
    goto L_2357;
L_22B3:
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    src_off = (uint16_t)(mem_rd16(data_seg, dst_off));
    extra_seg = mem_rd16(data_seg, (uint16_t)(dst_off + 2U));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E22U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E22U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    mem_wr16(extra_seg, (uint16_t)(src_off + 0x18U), (uint16_t)(acc));
    goto L_2357;
L_22C8:
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    src_off = (uint16_t)(mem_rd16(data_seg, dst_off));
    extra_seg = mem_rd16(data_seg, (uint16_t)(dst_off + 2U));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E26U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E26U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    mem_wr16(extra_seg, (uint16_t)(src_off + 0x1CU), (uint16_t)(acc));
    goto L_2357;
L_22DC:
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E26U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E26U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    cur_val = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DAAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DAAU + 2U));
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(data_seg, dst_off))) goto L_2357;
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DCEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DCEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    state_val = (uint16_t)(1U);
L_230A:
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DAAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DAAU + 2U));
    acc = (uint16_t)(state_val);
    if ((uint16_t)(acc) >= (uint16_t)(mem_rd16(data_seg, dst_off))) goto L_2357;
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x26U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
    goto L_230A;
L_2333:
    acc = dbg_ed_handle_operation_flush();
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E26U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E26U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = dbg_recall_saved_list(acc);
    goto L_2354;
L_2347:
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E26U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E26U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = dbg_ed_exec_routine_update(acc);
L_2354:
L_2357:
    acc = dbg_ed_handle_operation_open();
    acc = dbg_ed_handle_operation_apply();
    (void)cur_val;
    return acc;
}

/**
 * @brief Dtex debugger action editor: Update compact parameter/status word
 * @address 8DEF:2367 (phys 0x90257, 31 bytes)
 */
uint16_t dbg_ed_set_param_word(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t extra_seg = 0x8DEFU;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DE6U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DE6U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1AU), (uint16_t)(0U));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex debugger action editor: Update compact parameter/status word (init)
 * @address 8DEF:2386 (phys 0x90276, 31 bytes)
 */
uint16_t dbg_ed_set_param_word_init(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t extra_seg = 0x8DEFU;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DE6U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DE6U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1AU), (uint16_t)(1U));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex debugger action editor: Update compact parameter/status word (reset)
 * @address 8DEF:23A5 (phys 0x90295, 31 bytes)
 */
uint16_t dbg_ed_set_param_word_reset(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t extra_seg = 0x8DEFU;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DE6U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DE6U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(2U));
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1AU), (uint16_t)(2U));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex debugger action editor: Update compact parameter/status word (setup)
 * @address 8DEF:23C4 (phys 0x902B4, 31 bytes)
 */
uint16_t dbg_ed_set_param_word_setup(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t extra_seg = 0x8DEFU;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DE6U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DE6U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(3U));
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1AU), (uint16_t)(3U));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex debugger action editor: Process subsystem entry/record (start)
 * @address 8DEF:23E3 (phys 0x902D3, 43 bytes)
 */
uint16_t dbg_ed_process_entry_start(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t extra_seg = 0x8DEFU;
    uint16_t frame_bp = 0U;

    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1EU))) == (uint16_t)(0U)) goto L_23FD;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1EU), (uint16_t)(0U));
    goto L_240A;
L_23FD:
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1EU), (uint16_t)(1U));
L_240A:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex debugger action editor: Process subsystem entry/record (stop)
 * @address 8DEF:240E (phys 0x902FE, 43 bytes)
 */
uint16_t dbg_ed_process_entry_stop(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t extra_seg = 0x8DEFU;
    uint16_t frame_bp = 0U;

    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x20U))) == (uint16_t)(0U)) goto L_2428;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x20U), (uint16_t)(0U));
    goto L_2435;
L_2428:
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x20U), (uint16_t)(1U));
L_2435:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex debugger action editor: Execute subsystem operation (clear)
 * @address 8DEF:2439 (phys 0x90329, 110 bytes)
 */
uint16_t dbg_ed_handle_operation_clear(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t extra_seg = 0x8DEFU;
    uint16_t frame_bp = 0U;

    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU))) == (uint16_t)(0U)) goto L_2477;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xAU), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x14U), (uint16_t)(1U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)(0U));
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DAEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DAEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    if ((int16_t)(acc) <= (int16_t)(1U)) goto L_249E;
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DF6U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DF6U + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(0U));
    goto L_249E;
L_2477:
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xAU), (uint16_t)(1U));
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DAEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DAEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    if ((int16_t)(acc) <= (int16_t)(1U)) goto L_249E;
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DF6U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DF6U + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(1U));
L_249E:
    acc = dbg_ed_handle_operation_stop();
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex debugger action editor: Process subsystem entry/record (update)
 * @address 8DEF:24A7 (phys 0x90397, 48 bytes)
 */
uint16_t dbg_ed_process_entry_update(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t extra_seg = 0x8DEFU;
    uint16_t frame_bp = 0U;

    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU))) == (uint16_t)(0U)) goto L_24C1;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(0U));
    goto L_24CE;
L_24C1:
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(1U));
L_24CE:
    acc = dbg_ed_handle_operation_stop();
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex debugger action editor: Process subsystem entry/record (refresh)
 * @address 8DEF:24D7 (phys 0x903C7, 38 bytes)
 */
uint16_t dbg_ed_process_entry_refresh(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(1U);
    acc = dtex_dispatch_state_reset(acc, mode_arg, flags_arg);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DCAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DCAU + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xF2U), (uint16_t)(0U));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex debugger action editor: Process subsystem entry/record (apply)
 * @address 8DEF:24FD (phys 0x903ED, 60 bytes)
 */
uint16_t dbg_ed_process_entry_apply(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;

    SET_LO(entry_off, 0xFBU);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x9U), (uint8_t)(6U));
    loop_idx = (uint16_t)(1U);
    tmp_word = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DEEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DEEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(0U);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = dbg_ed_process_entry_refresh(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    return acc;
}

/**
 * @brief Dtex debugger action editor: Execute subsystem operation (drain)
 * @address 8DEF:2539 (phys 0x90429, 101 bytes)
 */
uint16_t dbg_ed_handle_operation_drain(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t extra_seg = 0x8DEFU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;

    SET_LO(entry_off, 0xFBU);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x9U), (uint8_t)(4U));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DF2U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DF2U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU))) == (uint16_t)(0U)) goto L_2577;
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DAEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DAEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)));
    goto L_2585;
L_2577:
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DAEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DAEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U)));
L_2585:
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = dbg_ed_process_entry_refresh(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    return acc;
}

/**
 * @brief Dtex debugger action editor: Process subsystem entry/record (commit)
 * @address 8DEF:259E (phys 0x9048E, 56 bytes)
 */
uint16_t dbg_ed_process_entry_commit(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;

    SET_LO(entry_off, 0xFBU);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x9U), (uint8_t)(4U));
    loop_idx = (uint16_t)(1U);
    tmp_word = (uint16_t)(0U);
    acc = dbg_ed_process_entry_reset();
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = dbg_ed_process_entry_refresh(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    return acc;
}

/**
 * @brief Dtex debugger action editor: Process subsystem entry/record (sync)
 * @address 8DEF:25D6 (phys 0x904C6, 66 bytes)
 */
uint16_t dbg_ed_process_entry_sync(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t extra_seg = 0x8DEFU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;

    SET_LO(entry_off, 0xFBU);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x9U), (uint8_t)(6U));
    loop_idx = (uint16_t)(0U);
    tmp_word = (uint16_t)(0U);
    base = (uint16_t)(mem_rd16(0x8DEFU, 0x2DAEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DAEU + 2U));
    src_off = (uint16_t)(mem_rd16(extra_seg, base));
    data_seg = mem_rd16(extra_seg, (uint16_t)(base + 2U));
    dst_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_off + 0x4U)));
    dst_off = (uint16_t)((uint16_t)(dst_off) - 1U);
    acc = (uint16_t)(dst_off);
    /* cdq  */
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = dbg_ed_process_entry_refresh(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    return acc;
}

/**
 * @brief Dtex debugger action editor: Process subsystem entry/record (flush)
 * @address 8DEF:2618 (phys 0x90508, 42 bytes)
 */
uint16_t dbg_ed_process_entry_flush(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t extra_seg = 0x8DEFU;
    uint16_t frame_bp = 0U;

    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU))) == (uint16_t)(0U)) goto L_2631;
    acc = (uint16_t)(0x2EC6U);
    goto L_2635;
L_2631:
    acc = (uint16_t)(0x2ECEU);
L_2635:
    acc = dbg_ed_process_entry_refresh(acc, 0x8DEFU);
    frame_bp = (uint16_t)(0x8DEFU);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex debugger action editor: Process subsystem entry/record (clear)
 * @address 8DEF:2642 (phys 0x90532, 55 bytes)
 */
uint16_t dbg_ed_process_entry_clear(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;

    SET_LO(entry_off, 0xFBU);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x9U), (uint8_t)(6U));
    loop_idx = (uint16_t)(1U);
    tmp_word = (uint16_t)(0U);
    state_val = (uint16_t)(0xFFFFU);
    cur_val = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = dbg_ed_process_entry_refresh(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    return acc;
}

/**
 * @brief Dtex debugger action editor: Process subsystem entry/record (drain)
 * @address 8DEF:2679 (phys 0x90569, 60 bytes)
 */
uint16_t dbg_ed_process_entry_drain(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;

    SET_LO(entry_off, 0xFBU);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x9U), (uint8_t)(6U));
    loop_idx = (uint16_t)(1U);
    tmp_word = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DEAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DEAU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(0U);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = dbg_ed_process_entry_refresh(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    return acc;
}

/**
 * @brief Dtex debugger action editor: Invoke subsystem helper action
 * @address 8DEF:26B5 (phys 0x905A5, 20 bytes)
 */
uint16_t dbg_ed_call_sub_action(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0U);
    acc = dbg_ed_dispatch_state(acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex debugger action editor: Invoke subsystem helper action (init)
 * @address 8DEF:26C9 (phys 0x905B9, 21 bytes)
 */
uint16_t dbg_ed_call_sub_action_init(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(1U);
    acc = dbg_ed_dispatch_state(acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex debugger action editor: Execute subsystem operation (read)
 * @address 8DEF:26DE (phys 0x905CE, 92 bytes)
 */
uint16_t dbg_ed_handle_operation_read(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t extra_seg = 0x8DEFU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    cur_val = (uint16_t)(1U);
L_26EB:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x6U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x6U) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) == (uint8_t)(0U)) goto L_2734;
    if ((uint16_t)(cur_val) == (uint16_t)(0U)) goto L_2734;
L_2707:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x6U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x6U) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) == (uint8_t)(0U)) goto L_272E;
    if ((uint16_t)(cur_val) == (uint16_t)(0U)) goto L_272E;
    tmp_word = (uint16_t)((uint16_t)(tmp_word) + 1U);
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    if ((uint16_t)(acc) != (uint16_t)(flags_arg)) goto L_2707;
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x4U))));
    cur_val = (uint16_t)(0U);
    goto L_2707;
L_272E:
    mode_arg = (uint16_t)((uint16_t)(mode_arg) + (uint16_t)(8U));
    goto L_26EB;
L_2734:
    (void)state_val;
    return acc;
}

/**
 * @brief Dtex debugger action editor: Dispatch operation via switch jump table (setup)
 * @address 8DEF:273A (phys 0x9062A, 581 bytes)
 */
uint16_t dbg_ed_dispatch_state_setup(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t stack_sp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    acc = (uint16_t)(mode_arg);
    base = (uint16_t)(0x2759U);
    count = (uint16_t)(0xFU);
L_274B:
    base = (uint16_t)((uint16_t)(base) + 1U);
    base = (uint16_t)((uint16_t)(base) + 1U);
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_274B;
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(0x8DEFU, base))) goto L_2757;
    goto L_2879;
L_2757:
    (void)cur_val;
    (void)state_val;
    return indirect_call_near(0x8DEFU, mem_rd16(0x8DEFU, (uint16_t)(base + 0x1EU)));
    count = (uint16_t)((uint16_t)(count) + 1U);
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off))) + (uint8_t)(LO_BYTE(acc))));
    stack_sp = (uint16_t)((uint16_t)(stack_sp) + 1U);
    mem_wr8(data_seg, (uint16_t)(base + dst_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + dst_off))) + (uint8_t)(LO_BYTE(count))));
    stack_sp = (uint16_t)((uint16_t)(stack_sp) - 1U);
    mem_wr8(stack_seg, frame_bp, (uint8_t)((uint8_t)(mem_rd8(stack_seg, frame_bp)) + (uint8_t)(LO_BYTE(count))));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off))) + (uint8_t)(LO_BYTE(hi_word))));
    mem_wr8(data_seg, dst_off, (uint8_t)((uint8_t)(mem_rd8(data_seg, dst_off)) + (uint8_t)(LO_BYTE(hi_word))));
    /* insw word ptr es:[di], dx */
    mem_wr8(data_seg, base, (uint8_t)((uint8_t)(mem_rd8(data_seg, base)) + (uint8_t)(HI_BYTE(count))));
    if (0) goto L_2775;
L_2775:
    if ((uint8_t)(mem_rd8(data_seg, base)) != 0U) goto L_2777;
L_2777:
    if ((int8_t)(mem_rd8(data_seg, base)) < 0) goto L_2779;
L_2779:
    { uint16_t swap_tmp = (uint16_t)(dst_off); dst_off = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    /* daa  */
    { uint16_t swap_tmp = (uint16_t)(dst_off); dst_off = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    /* daa  */
    { uint16_t swap_tmp = (uint16_t)(dst_off); dst_off = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    /* daa  */
    { uint16_t swap_tmp = (uint16_t)(dst_off); dst_off = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    /* daa  */
    { uint16_t swap_tmp = (uint16_t)(dst_off); dst_off = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    /* daa  */
    { uint16_t swap_tmp = (uint16_t)(dst_off); dst_off = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    /* daa  */
    { uint16_t swap_tmp = (uint16_t)(dst_off); dst_off = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    /* daa  */
    { uint16_t swap_tmp = (uint16_t)(dst_off); dst_off = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    /* daa  */
    { uint16_t swap_tmp = (uint16_t)(dst_off); dst_off = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    /* daa  */
    { uint16_t swap_tmp = (uint16_t)(dst_off); dst_off = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    /* daa  */
    /* daa  */
    mem_wr8(data_seg, base, (uint8_t)((uint8_t)(mem_rd8(data_seg, base)) - (uint8_t)(HI_BYTE(acc))));
    mem_wr8(data_seg, base, (uint8_t)((uint8_t)(mem_rd8(data_seg, base)) - (uint8_t)(HI_BYTE(acc))));
    mem_wr8(data_seg, base, (uint8_t)((uint8_t)(mem_rd8(data_seg, base)) - (uint8_t)(HI_BYTE(acc))));
    mem_wr8(data_seg, base, (uint8_t)((uint8_t)(mem_rd8(data_seg, base)) - (uint8_t)(HI_BYTE(acc))));
    mem_wr8(data_seg, 0x3EC5U, (uint8_t)((uint8_t)(mem_rd8(data_seg, 0x3EC5U)) - (uint8_t)(HI_BYTE(count))));
    /* salc  */
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0x3D83U));
    mem_wr8(data_seg, (uint16_t)(src_off + 0xAU), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(src_off + 0xAU))) + (uint8_t)(HI_BYTE(hi_word))));
    acc = dbg_ed_handle_operation_open();
    acc = dtex_call_sub_action();
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E06U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E06U + 2U));
    dst_off = (uint16_t)(mem_rd16(data_seg, src_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x8DEFU, 0x2E0AU)));
    data_seg = (uint16_t)(mem_rd16(0x8DEFU, 0x2E0CU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    SET_LO(count, 3U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x8DEFU, 0x2E0EU)));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2E10U));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = dbg_ed_handle_operation_read(acc, hi_word);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DC2U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DC2U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_27EE;
    goto L_2979;
L_27EE:
    acc = dbg_ed_handle_operation_apply();
    if ((uint16_t)(mode_arg) == (uint16_t)(0x54U)) goto L_2802;
    if ((uint16_t)(mode_arg) == (uint16_t)(0x4CU)) goto L_2802;
    goto L_2979;
L_2802:
    acc = (uint16_t)(1U);
    acc = dtex_sched_handle_operation_config(acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2E36U);
    acc = diag_draw_polygons(acc, 0x8DEFU, acc, acc);
    acc = dtex_sched_handle_operation_start();
    goto L_2979;
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DD6U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DD6U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_283B;
    acc = dbg_ed_handle_operation_open();
    acc = dtex_call_sub_action();
L_283B:
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DE6U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DE6U + 2U));
    dst_off = (uint16_t)(mem_rd16(data_seg, src_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x8DEFU, 0x2DFAU)));
    data_seg = (uint16_t)(mem_rd16(0x8DEFU, 0x2DFCU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    SET_LO(count, 3U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x8DEFU, 0x2DFEU)));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2E00U));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = dbg_ed_handle_operation_read(acc, hi_word);
    acc = dbg_ed_exec_routine_open();
    goto L_2979;
L_2879:
    acc = (uint16_t)(mode_arg);
    base = (uint16_t)(0x288DU);
    count = (uint16_t)(8U);
L_2882:
    base = (uint16_t)((uint16_t)(base) + 1U);
    base = (uint16_t)((uint16_t)(base) + 1U);
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_2882;
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(0x8DEFU, base))) goto L_28E5;
    (void)cur_val;
    (void)state_val;
    return indirect_call_near(0x8DEFU, mem_rd16(0x8DEFU, (uint16_t)(base + 0x10U)));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off))));
    frame_bp = (uint16_t)((uint16_t)(frame_bp) - 1U);
    mem_wr8(stack_seg, (uint16_t)(frame_bp + src_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off))) + (uint8_t)(LO_BYTE(hi_word))));
    acc = (uint16_t)((int16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off))) * (int16_t)(0x6CU));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off))) + (uint8_t)(HI_BYTE(hi_word))));
    if ((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off))) == (uint8_t)(0U)) goto L_289D;
L_289D:
    if ((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off))) == 0U) goto L_289F;
L_289F:
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) >> ((LO_BYTE(count)) & 0x1FU)));
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_28CB;
    fpu_set_ctrl_word((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off))));
    frame_bp = (uint16_t)(0xB628U);
    mem_wr8(data_seg, (uint16_t)(base - 0x34D8U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base - 0x34D8U))) - (uint8_t)(HI_BYTE(count))));
    SET_HI(acc, (uint8_t)(HI_BYTE(acc)) - (uint8_t)(LO_BYTE(acc)));
    SET_HI(base, (uint8_t)(HI_BYTE(base)) - (uint8_t)(LO_BYTE(acc)));
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    (void)int_disable();
    mem_wr16(data_seg, (uint16_t)(base + src_off), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off))) + (uint16_t)(acc)));
    goto L_28E5;
    tmp_word = (uint16_t)(2U);
    goto L_28E5;
    tmp_word = (uint16_t)(3U);
    goto L_28E5;
    tmp_word = (uint16_t)(4U);
    goto L_28E5;
L_28CB:
    tmp_word = (uint16_t)(5U);
    goto L_28E5;
    tmp_word = (uint16_t)(6U);
    goto L_28E5;
    tmp_word = (uint16_t)(7U);
    goto L_28E5;
    tmp_word = (uint16_t)(9U);
L_28E5:
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DD6U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DD6U + 2U));
    acc = (uint16_t)(tmp_word);
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(data_seg, dst_off))) goto L_28FD;
    acc = dbg_ed_handle_operation_open();
    acc = dtex_call_sub_action();
    goto L_2979;
L_28FD:
    acc = dbg_ed_handle_operation_open();
    acc = dtex_handle_operation_close();
    acc = dbg_ed_handle_operation_close(tmp_word);
    if ((uint16_t)(tmp_word) == (uint16_t)(7U)) goto L_291E;
    if ((uint16_t)(tmp_word) != (uint16_t)(9U)) goto L_2943;
L_291E:
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E06U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E06U + 2U));
    dst_off = (uint16_t)(mem_rd16(data_seg, src_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x8DEFU, 0x2E0AU)));
    data_seg = (uint16_t)(mem_rd16(0x8DEFU, 0x2E0CU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    SET_LO(count, 3U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x8DEFU, 0x2E0EU)));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2E10U));
    goto L_2966;
L_2943:
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DE6U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DE6U + 2U));
    dst_off = (uint16_t)(mem_rd16(data_seg, src_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x8DEFU, 0x2DFAU)));
    data_seg = (uint16_t)(mem_rd16(0x8DEFU, 0x2DFCU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    SET_LO(count, 3U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x8DEFU, 0x2DFEU)));
    hi_word = (uint16_t)(mem_rd16(0x8DEFU, 0x2E00U));
L_2966:
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = dbg_ed_handle_operation_read(acc, hi_word);
L_2979:
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Dtex debugger action editor: Process subsystem entry/record (read)
 * @address 8DEF:297F (phys 0x9086F, 60 bytes)
 */
uint16_t dbg_ed_process_entry_read(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t extra_seg = 0x8DEFU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;

    cur_val = (uint16_t)(0x16U);
L_298A:
    if ((uint16_t)(cur_val) == (uint16_t)(0U)) goto L_29A8;
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mode_arg = (uint16_t)((uint16_t)(mode_arg) + 1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    flags_arg = (uint16_t)((uint16_t)(flags_arg) + 1U);
    SET_LO(acc, mem_rd8(extra_seg, src_off));
    if ((uint8_t)(LO_BYTE(acc)) != (uint8_t)(mem_rd8(data_seg, dst_off))) goto L_29A8;
    cur_val = (uint16_t)((uint16_t)(cur_val) - 1U);
    goto L_298A;
L_29A8:
    if ((uint16_t)(cur_val) == (uint16_t)(0U)) goto L_29B3;
    acc = (uint16_t)(1U);
    goto L_29B5;
L_29B3:
    acc = (uint16_t)(0U);
L_29B5:
    return acc;
}

/**
 * @brief Dtex debugger action editor: Execute extended subsystem routine (refresh)
 * @address 8DEF:29BB (phys 0x908AB, 696 bytes)
 */
uint16_t dbg_ed_exec_routine_refresh(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t extra_seg = 0x8DEFU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    uint16_t saved_val = 0U;
    uint16_t work_word = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E2AU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E2AU + 2U));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBAU + 2U));
    acc = dfw_handle_operation_init(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), acc, stack_seg);
    acc = (uint16_t)(loop_idx);
    hi_word = (uint16_t)(tmp_word);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DAEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DAEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DEAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DEAU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_2A1B;
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E2EU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E2EU + 2U));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DAEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DAEU + 2U));
    acc = dbg_ed_process_entry_read(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_2A1B;
    goto L_2B78;
L_2A1B:
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DEAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DEAU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_2A3C;
    acc = dbg_ed_handle_operation_flush();
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DCEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DCEU + 2U));
    acc = common_ui_draw_field(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
L_2A3C:
    acc = (uint16_t)(0x2AU);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E16U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E16U + 2U));
    acc = common_ui_clear_field(mem_rd16(data_seg, dst_off), acc);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DCEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DCEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    acc = (uint16_t)(0x2AU);
    acc = (uint16_t)(0x2EDEU);
    acc = memcpy_ds(mem_rd16(data_seg, dst_off), hi_word, acc, 0x8DEFU, acc);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    work_word = (uint16_t)(acc);
    saved_val = (uint16_t)(hi_word);
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DAEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DAEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x20U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x20U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x10U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x12U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    work_word = (uint16_t)(acc);
    saved_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x20U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x20U) + 2U));
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E2AU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E2AU + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x6U), (uint16_t)(acc));
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DAEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DAEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DF2U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DF2U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    entry_seg = (uint16_t)(0U);
L_2AD9:
    if ((int16_t)(entry_seg) >= (int16_t)(0xBU)) goto L_2AF7;
    dst_off = (uint16_t)(entry_seg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x8DEFU, 0x2DF6U)));
    data_seg = (uint16_t)(mem_rd16(0x8DEFU, 0x2DF8U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    entry_seg = (uint16_t)((uint16_t)(entry_seg) + 1U);
    goto L_2AD9;
L_2AF7:
    entry_seg = (uint16_t)(0U);
L_2AFC:
    if ((int16_t)(entry_seg) >= (int16_t)(0xCU)) goto L_2B1A;
    dst_off = (uint16_t)(entry_seg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x8DEFU, 0x2E02U)));
    data_seg = (uint16_t)(mem_rd16(0x8DEFU, 0x2E04U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    entry_seg = (uint16_t)((uint16_t)(entry_seg) + 1U);
    goto L_2AFC;
L_2B1A:
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DAEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DAEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x12U)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U))));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_2B34;
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DF6U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DF6U + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x6U), (uint16_t)(0U));
L_2B34:
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DAEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DAEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U))) == (uint16_t)(0U)) goto L_2B4C;
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DF6U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DF6U + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x8U), (uint16_t)(0U));
L_2B4C:
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DAEU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DAEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    if ((int16_t)(acc) > (int16_t)(1U)) goto L_2B66;
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DF6U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DF6U + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(0U));
L_2B66:
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DAAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DAAU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DEAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DEAU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
L_2B78:
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DD6U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DD6U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DEEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DEEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E1AU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E1AU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
L_2B94:
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E1EU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E1EU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(hi_word));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_2BD6;
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E1EU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E1EU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DAEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DAEU + 2U));
    acc = dbg_ed_process_entry_read(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_2BD6;
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E1EU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E1EU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    goto L_2B94;
L_2BD6:
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E1EU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E1EU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U))));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_2C15;
    src_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E1EU));
    extra_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E1EU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
L_2BF5:
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(cur_val));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_2C15;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DEEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DEEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
    goto L_2BF5;
L_2C15:
    acc = dbg_ed_process_entry_init();
    acc = (uint16_t)(0x18U);
    acc = dtex_handle_operation_start(mem_rd16(0x8DEFU, 0x2DD2U), mem_rd16(0x8DEFU, 0x2DD4U), acc);
    acc = dbg_ed_handle_operation_apply();
    acc = (uint16_t)(0U);
    acc = diag_draw_polygons(mem_rd16(0x8DEFU, 0x2E32U), mem_rd16(0x8DEFU, 0x2E34U), acc, acc);
    acc = (uint16_t)(1U);
    acc = dtex_sched_handle_operation_config(acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2E36U);
    acc = diag_draw_polygons(acc, 0x8DEFU, acc, acc);
    acc = dtex_sched_handle_operation_start();
    (void)saved_val;
    (void)work_word;
    return acc;
}

/**
 * @brief Format Hardware measurement mode label
 * @address 8DEF:2C73 (phys 0x90B63, 237 bytes)
 * @strings "Low-Level Hardware Debugger"
 */
uint16_t acq_menu_format_hw_mode(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    acc = diag_prepare_screen();
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DBAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DBAU + 2U));
    acc = dfw_process_entry_init(mem_rd16(data_seg, dst_off), acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)((uint16_t)(frame_bp - 0x49U));
    acc = diag_scr_copy_text_field(acc, stack_seg, acc, stack_seg);
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    acc = diag_scr_copy_text_field(acc, hi_word, mem_rd16(0x8DEFU, 0x2EBEU), mem_rd16(0x8DEFU, 0x2EC0U));
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    tmp_word = (uint16_t)((uint16_t)(tmp_word) - 1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x14U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x14U) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    acc = (uint16_t)((uint16_t)(frame_bp - 0x49U));
    acc = diag_scr_process_entry(acc, stack_seg);
    acc = dtex_input_value_out();
    acc = dtex_set_param_word();
    acc = dbg_ed_exec_routine_refresh();
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DC2U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DC2U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
L_2CF4:
    acc = dtex_send_ipc_msg();
    SET_LO(loop_idx, LO_BYTE(acc));
    if ((uint8_t)(LO_BYTE(loop_idx)) == (uint8_t)(0xFFU)) goto L_2D27;
    SET_LO(acc, LO_BYTE(loop_idx));
    SET_HI(acc, 0U);
    acc = dtex_dispatch_state_stop(acc);
    if ((uint8_t)(LO_BYTE(loop_idx)) == (uint8_t)(0xDU)) goto L_2D22;
    if ((uint8_t)(LO_BYTE(loop_idx)) == (uint8_t)(0x3CU)) goto L_2D22;
    if ((uint8_t)(LO_BYTE(loop_idx)) != (uint8_t)(0x3EU)) goto L_2D27;
L_2D22:
    acc = dbg_ed_dispatch_state_reset();
L_2D27:
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DC2U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DC2U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_2CF4;
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DAEU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DAEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E2EU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E2EU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    acc = dtex_process_entry_open();
    acc = (uint16_t)(4U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    (void)state_val;
    return acc;
}

/**
 * @brief Dtex debugger action editor: Process subsystem entry/record (write)
 * @address 8DEF:2D60 (phys 0x90C50, 69 bytes)
 */
uint16_t dbg_ed_process_entry_write(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8DEFU;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E1AU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E1AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E1EU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E1EU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E2EU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E2EU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2DEAU));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2DEAU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x8DEFU, 0x2E12U));
    data_seg = mem_rd16(0x8DEFU, (uint16_t)(0x2E12U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Debugger execution engine: Process subsystem entry/record
 * @address 90F1:0000 (phys 0x90F10, 69 bytes)
 */
uint16_t dbg_exec_process_entry(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    SET_LO(tmp_word, 0x16U);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x5U), (uint8_t)(5U));
    acc = (uint16_t)(flags_arg);
    SET_LO(state_val, LO_BYTE(acc));
    acc = (uint16_t)(idx_arg);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x3U), (uint8_t)(LO_BYTE(acc)));
    acc = (uint16_t)(val_arg);
    SET_LO(cur_val, LO_BYTE(acc));
    acc = (uint16_t)(cmd_arg);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x1U), (uint8_t)(LO_BYTE(acc)));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = common_rom_e082_0000_fn(mode_arg, acc, stack_seg, acc, acc);
    return acc;
}
