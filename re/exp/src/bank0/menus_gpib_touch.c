/**
 * @file menus_gpib_touch.c
 * @brief Tektronix 11801 Executive Processor (EXP Bank 0) — GPIB/Channel UI, Dynamic Panels & Touchscreen Framework.
 *
 * Idiomatic C99 reconstruction of all Hardcopy UI, Numeric Formatter, Channel Selector,
 * Dynamic Panel, Softkey Bar, and Touchscreen Grid routines in ROM 0xCC850..0xDFFFF.
 * Complements menus_storage_cal.c.
 *
 * Functions reconstructed in this module: 125
 */

#include "bank0_internal.h"

/**
 * @brief Hardcopy device ui: Update touchscreen/softkey menu field
 * @address CC85:0E70 (phys 0xCD6C0, 38 bytes)
 */
uint16_t hc_ui_update_touch_field(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    state_val = (uint16_t)(0xE2U);
    acc = (uint16_t)(mode_arg);
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Hardcopy device ui: Process subsystem entry/record
 * @address CC85:0E96 (phys 0xCD6E6, 51 bytes)
 */
uint16_t hc_ui_process_entry(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1BU);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)(cur_val);
    if ((uint16_t)(acc) != (uint16_t)(mode_arg)) goto L_0EC1;
    acc = (uint16_t)(1U);
    goto L_0EC3;
L_0EC1:
    acc = (uint16_t)(0U);
L_0EC3:
    return acc;
}

/**
 * @brief Hardcopy device ui: Update compact parameter/status word
 * @address CC85:10D0 (phys 0xCD920, 18 bytes)
 */
uint16_t hc_ui_set_param_word(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCC85U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xCC85U, 0x176U));
    data_seg = mem_rd16(0xCC85U, (uint16_t)(0x176U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Hardcopy device ui: Update compact parameter/status word (init)
 * @address CC85:10E2 (phys 0xCD932, 18 bytes)
 */
uint16_t hc_ui_set_param_word_init(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCC85U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xCC85U, 0x176U));
    data_seg = mem_rd16(0xCC85U, (uint16_t)(0x176U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Hardcopy device ui: Process subsystem entry/record (init)
 * @address CC85:10F4 (phys 0xCD944, 53 bytes)
 */
uint16_t hc_ui_process_entry_init(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCC85U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    dst_off = (uint16_t)(mem_rd16(0xCC85U, 0x17AU));
    data_seg = mem_rd16(0xCC85U, (uint16_t)(0x17AU + 2U));
    acc = (uint16_t)(0x12U);
    acc = (uint16_t)(0x23U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((uint16_t)(cur_val) == (uint16_t)(2U)) goto L_1121;
    acc = (uint16_t)(1U);
    goto L_1123;
L_1121:
    acc = (uint16_t)(0U);
L_1123:
    return acc;
}

/**
 * @brief Hardcopy device ui: Execute subsystem operation
 * @address CC85:1129 (phys 0xCD979, 91 bytes)
 */
uint16_t hc_ui_handle_operation(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCC85U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x29U);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    dst_off = (uint16_t)(mem_rd16(0xCC85U, 0x17AU));
    data_seg = mem_rd16(0xCC85U, (uint16_t)(0x17AU + 2U));
    acc = (uint16_t)(0x12U);
    acc = (uint16_t)(0x23U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((uint16_t)(cur_val) != (uint16_t)(3U)) goto L_117C;
    if ((uint16_t)(state_val) == (uint16_t)(3U)) goto L_1177;
    if ((uint16_t)(state_val) != (uint16_t)(0U)) goto L_117C;
L_1177:
    acc = (uint16_t)(1U);
    goto L_117E;
L_117C:
    acc = (uint16_t)(0U);
L_117E:
    return acc;
}

/**
 * @brief Hardcopy device ui: Update compact parameter/status word (reset)
 * @address CC85:1184 (phys 0xCD9D4, 28 bytes)
 */
uint16_t hc_ui_set_param_word_reset(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCC85U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xCC85U, 0x176U));
    data_seg = mem_rd16(0xCC85U, (uint16_t)(0x176U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_119A;
    acc = (uint16_t)(1U);
    goto L_119C;
L_119A:
    acc = (uint16_t)(0U);
L_119C:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Hardcopy device ui: Update compact parameter/status word (setup)
 * @address CC85:11A0 (phys 0xCD9F0, 28 bytes)
 */
uint16_t hc_ui_set_param_word_setup(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCC85U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xCC85U, 0x176U));
    data_seg = mem_rd16(0xCC85U, (uint16_t)(0x176U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_11B6;
    acc = (uint16_t)(1U);
    goto L_11B8;
L_11B6:
    acc = (uint16_t)(0U);
L_11B8:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Hardcopy device ui: Update touchscreen/softkey menu field (init)
 * @address CC85:11BC (phys 0xCDA0C, 59 bytes)
 */
uint16_t hc_ui_update_touch_field_init(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCC85U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    state_val = (uint16_t)(0x34U);
    cur_val = (uint16_t)(5U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    acc = (uint16_t)(0x2C4U);
    acc = chan_ui_send_ipc_msg(acc, 0xCC85U);
    dst_off = (uint16_t)(mem_rd16(0xCC85U, 0x176U));
    data_seg = mem_rd16(0xCC85U, (uint16_t)(0x176U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Hardcopy device ui: Update touchscreen/softkey menu field (reset)
 * @address CC85:11F7 (phys 0xCDA47, 41 bytes)
 */
uint16_t hc_ui_update_touch_field_reset(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCC85U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    cur_val = (uint16_t)(0x19U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(0xCC85U, 0x176U));
    data_seg = mem_rd16(0xCC85U, (uint16_t)(0x176U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    (void)cur_val;
    return acc;
}

/**
 * @brief Hardcopy device ui: Update touchscreen/softkey menu field (setup)
 * @address CC85:1220 (phys 0xCDA70, 38 bytes)
 */
uint16_t hc_ui_update_touch_field_setup(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    state_val = (uint16_t)(0x3AU);
    acc = (uint16_t)(mode_arg);
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Ui numeric/string formatter: Update touchscreen/softkey menu field
 * @address CDCC:004E (phys 0xCDD0E, 133 bytes)
 */
uint16_t ui_fmt_update_touch_field(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCDCCU;
    uint16_t extra_seg = 0xCDCCU;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    tmp_word = (uint16_t)(0x34U);
    src_off = (uint16_t)(mem_rd16(0xCDCCU, 0x1058U));
    data_seg = mem_rd16(0xCDCCU, (uint16_t)(0x1058U + 2U));
    dst_off = (uint16_t)(mem_rd16(data_seg, src_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xCDCCU, 0x105CU)));
    data_seg = (uint16_t)(mem_rd16(0xCDCCU, 0x105EU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(4U)) goto L_00A7;
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x22U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_00A7;
    src_off = (uint16_t)(mem_rd16(0xCDCCU, 0x1058U));
    data_seg = mem_rd16(0xCDCCU, (uint16_t)(0x1058U + 2U));
    dst_off = (uint16_t)(mem_rd16(data_seg, src_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xCDCCU, 0x105CU)));
    data_seg = (uint16_t)(mem_rd16(0xCDCCU, 0x105EU));
    mem_wr16(data_seg, dst_off, (uint16_t)(2U));
L_00A7:
    src_off = (uint16_t)(mem_rd16(0xCDCCU, 0x1058U));
    extra_seg = mem_rd16(0xCDCCU, (uint16_t)(0x1058U + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xCDCCU, 0x105CU)));
    data_seg = (uint16_t)(mem_rd16(0xCDCCU, 0x105EU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    state_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)state_val;
    (void)tmp_word;
    return acc;
}

/**
 * @brief Ui numeric/string formatter: Update touchscreen/softkey menu field (init)
 * @address CDCC:00D3 (phys 0xCDD93, 28 bytes)
 */
uint16_t ui_fmt_update_touch_field_init(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = common_rom_fad2_0b60_fn(mode_arg, flags_arg);
    acc = ui_fmt_update_touch_field();
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Ui numeric/string formatter: Update compact parameter/status word
 * @address CDCC:00EF (phys 0xCDDAF, 26 bytes)
 */
uint16_t ui_fmt_set_param_word(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCDCCU;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xCDCCU, 0x105CU)));
    data_seg = (uint16_t)(mem_rd16(0xCDCCU, 0x105EU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Ui numeric/string formatter: Process subsystem entry/record
 * @address CDCC:0109 (phys 0xCDDC9, 46 bytes)
 */
uint16_t ui_fmt_process_entry(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    acc = (uint16_t)(mode_arg);
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(0U);
    SET_LO(cur_val, 0U);
    acc = (uint16_t)(0xF000U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = common_rom_e29d_008a_fn(acc, stack_seg, acc);
    (void)state_val;
    return acc;
}

/**
 * @brief Ui numeric/string formatter: Wait for and process VRTX queue message
 * @address CDCC:0137 (phys 0xCDDF7, 235 bytes)
 */
uint16_t ui_fmt_wait_queue_msg(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCDCCU;
    uint16_t extra_seg = 0xCDCCU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    (void)mode_arg;

    src_off = (uint16_t)(mem_rd16(0xCDCCU, 0x1060U));
    extra_seg = mem_rd16(0xCDCCU, (uint16_t)(0x1060U + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    src_off = (uint16_t)(mem_rd16(0xCDCCU, 0x1064U));
    extra_seg = mem_rd16(0xCDCCU, (uint16_t)(0x1064U + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(acc));
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x22U);
    dst_off = (uint16_t)(mem_rd16(0xCDCCU, 0x1068U));
    data_seg = mem_rd16(0xCDCCU, (uint16_t)(0x1068U + 2U));
    acc = ipc_send_msg(mem_rd16(data_seg, dst_off), dst_off, flags_arg, acc, acc);
    dst_off = (uint16_t)(mem_rd16(0xCDCCU, 0x106CU));
    data_seg = mem_rd16(0xCDCCU, (uint16_t)(0x106CU + 2U));
    acc = vrtx_qsignal(mem_rd16(data_seg, dst_off));
    dst_off = (uint16_t)(mem_rd16(0xCDCCU, 0x1064U));
    data_seg = mem_rd16(0xCDCCU, (uint16_t)(0x1064U + 2U));
    acc = vrtx_qwait(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x40U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    dst_off = (uint16_t)(mem_rd16(0xCDCCU, 0x1060U));
    data_seg = mem_rd16(0xCDCCU, (uint16_t)(0x1060U + 2U));
    acc = common_ipc_recv_msg(mem_rd16(data_seg, dst_off), acc, stack_seg, acc, acc);
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_021A;
    entry_seg = (uint16_t)(0xF000U);
    entry_off = (uint16_t)(1U);
    tmp_word = (uint16_t)(0U);
L_01C2:
    acc = (uint16_t)(tmp_word);
    if ((int16_t)(acc) >= (int16_t)(cur_val)) goto L_0215;
    acc = (uint16_t)(0U);
    acc = (uint16_t)(tmp_word);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCDCCU, 0x1070U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(frame_bp);
    hi_word = (uint16_t)(stack_seg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(dst_off));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0x3CU));
    acc = (uint16_t)(0x6EU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = common_rom_e55f_07a1_fn(acc, stack_seg, acc, acc, hi_word, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x7AU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    dst_off = (uint16_t)(mem_rd16(0xCDCCU, 0x1072U));
    data_seg = mem_rd16(0xCDCCU, (uint16_t)(0x1072U + 2U));
    acc = ipc_send_msg(mem_rd16(data_seg, dst_off), acc, stack_seg, acc, acc);
    tmp_word = (uint16_t)((uint16_t)(tmp_word) + 1U);
    goto L_01C2;
L_0215:
    acc = (uint16_t)(1U);
    goto L_021C;
L_021A:
    acc = (uint16_t)(0U);
L_021C:
    (void)entry_off;
    return acc;
}

/**
 * @brief Ui numeric/string formatter: Process subsystem entry/record (init)
 * @address CDCC:0222 (phys 0xCDEE2, 59 bytes)
 */
uint16_t ui_fmt_process_entry_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    cur_val = (uint16_t)(0U);
    state_val = (uint16_t)(0U);
L_0234:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&mode_arg);
    acc = (uint16_t)(1U);
    acc = common_rom_eeb5_00ef_fn(acc, acc, acc, stack_seg, acc, stack_seg);
    if ((int16_t)(acc) < (int16_t)(0U)) goto L_0254;
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_0234;
L_0254:
    acc = (uint16_t)(cur_val);
    return acc;
}

/**
 * @brief Ui numeric/string formatter: Execute subsystem operation
 * @address CDCC:025D (phys 0xCDF1D, 193 bytes)
 */
uint16_t ui_fmt_handle_operation(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCDCCU;
    uint16_t extra_seg = 0xCDCCU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    (void)mode_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xFF9DU));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x12U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xFF9DU));
    src_off = (uint16_t)(mem_rd16(0xCDCCU, 0x1076U));
    extra_seg = mem_rd16(0xCDCCU, (uint16_t)(0x1076U + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    if ((int16_t)(mem_rd16(data_seg, dst_off)) >= (int16_t)(0U)) goto L_0288;
    goto L_0310;
L_0288:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x1EU);
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((int16_t)(cur_val) < (int16_t)(0U)) goto L_030B;
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(2U);
    acc = (uint16_t)(8U);
    acc = trampoline_b1_aae8_0009(acc, acc, cur_val, acc, stack_seg);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = trampoline_b1_aae8_0009(acc, acc, state_val, flags_arg, idx_arg);
    acc = (uint16_t)(2U);
    acc = (uint16_t)(0U);
    acc = trampoline_b1_aae8_0009(acc, acc, state_val, val_arg, cmd_arg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((int16_t)(acc) < (int16_t)(0xFFFFU)) goto L_02FF;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x12U) + 2U));
    if ((int16_t)(mem_rd16(data_seg, dst_off)) >= (int16_t)(0U)) goto L_0304;
L_02FF:
    acc = (uint16_t)(0xFF9EU);
    goto L_0306;
L_0304:
    acc = (uint16_t)(0U);
L_0306:
    tmp_word = (uint16_t)(acc);
    goto L_0315;
L_030B:
    acc = (uint16_t)(cur_val);
    goto L_0306;
L_0310:
    tmp_word = (uint16_t)(0xFF9DU);
L_0315:
    acc = (uint16_t)(tmp_word);
    return acc;
}

/**
 * @brief Ui numeric/string formatter: Format display/output text string
 * @address CDCC:031E (phys 0xCDFDE, 98 bytes)
 */
uint16_t ui_fmt_format_label_text(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCDCCU;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    acc = (uint16_t)(flags_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mode_arg));
    acc = chan_id_to_group(acc);
    mode_arg = (uint16_t)(acc);
    if ((int16_t)(flags_arg) <= (int16_t)(9U)) goto L_0345;
    state_val = (uint16_t)(0x10ECU);
    goto L_034A;
L_0345:
    state_val = (uint16_t)(0x10F2U);
L_034A:
    cur_val = (uint16_t)(0xCDCCU);
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xCDCCU, 0x107AU)));
    data_seg = (uint16_t)(mem_rd16(0xCDCCU, 0x107CU));
    acc = sprintf_b(idx_arg, val_arg, state_val, cur_val, mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), flags_arg);
    return acc;
}

/**
 * @brief Ui numeric/string formatter: Format mode/state string via switch table
 * @address CDCC:0380 (phys 0xCE040, 975 bytes)
 * @strings "%s%s%s"
 */
uint16_t ui_fmt_format_mode_switch(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCDCCU;
    uint16_t extra_seg = 0xCDCCU;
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
    uint16_t field_off = 0U;

    field_off = (uint16_t)(0U);
    res_code = (uint16_t)(0U);
    acc = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    /* cwde  */
    SET_LO(active_id, LO_BYTE(acc));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1BU);
    acc = trampoline_b1_aae8_0009(acc, acc, cmd_arg, acc, stack_seg);
    acc = (uint16_t)(cur_val);
    if ((uint16_t)(acc) <= (uint16_t)(0xAU)) goto L_03C9;
    goto L_071D;
L_03C9:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_03E8;
        case 1U: goto L_06EB;
        case 2U: goto L_06EB;
        case 3U: goto L_04E4;
        case 4U: goto L_06EB;
        case 5U: goto L_06EB;
        case 6U: goto L_068F;
        case 7U: goto L_059C;
        case 8U: goto L_068F;
        case 9U: goto L_059C;
        case 10U: goto L_06EB;
        default: break;
    }
    acc = rom_far_call(0xCDCCU, 0xEED8U);
    goto L_03DE;
    SET_LO(acc, inb(0x0004U));
    goto L_03E2;
    (void)base;
    (void)hi_word;
    return rom_far_call(0xCDCCU, 0x03E4U);
L_03DE:
    mem_wr16(data_seg, 0x59CU, (uint16_t)(extra_seg));
L_03E2:
    mem_wr16(data_seg, 0x59CU, (uint16_t)(0U));
    (void)base;
    (void)hi_word;
    return rom_far_call(0xCDCCU, 0x03EEU);
L_03E8:
    dst_off = (uint16_t)(mem_rd16(0xCDCCU, 0x1076U));
    data_seg = mem_rd16(0xCDCCU, (uint16_t)(0x1076U + 2U));
    if ((int16_t)(mem_rd16(data_seg, dst_off)) < (int16_t)(0U)) goto L_0449;
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(0xFU);
    acc = (uint16_t)(1U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((uint16_t)(entry_off) != (uint16_t)(2U)) goto L_0417;
    field_off = (uint16_t)(0x11A1U);
    goto L_044F;
L_0417:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    dst_off = (uint16_t)(mem_rd16(0xCDCCU, 0x1076U));
    data_seg = mem_rd16(0xCDCCU, (uint16_t)(0x1076U + 2U));
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0xAU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((uint16_t)(entry_seg) != (uint16_t)(0U)) goto L_0441;
    field_off = (uint16_t)(0x11A8U);
    goto L_044F;
L_0441:
    field_off = (uint16_t)(0x11ADU);
    goto L_044F;
L_0449:
    field_off = (uint16_t)(0x11B4U);
L_044F:
    res_code = (uint16_t)(0xCDCCU);
    dst_off = (uint16_t)(cur_val);
    SET_LO(count, 3U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    acc = sprintf_b(mode_arg, flags_arg, mem_rd16(0xCDCCU, (uint16_t)(dst_off + 0x108CU)), mem_rd16(0xCDCCU, (uint16_t)(dst_off + 0x108EU)), field_off, res_code);
    dst_off = (uint16_t)(mem_rd16(0xCDCCU, 0x1076U));
    data_seg = mem_rd16(0xCDCCU, (uint16_t)(0x1076U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) goto L_0489;
    goto L_0585;
L_0489:
    acc = (uint16_t)((uint16_t)(uintptr_t)&match_flag);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x28U);
    acc = (uint16_t)(0x1CU);
L_0499:
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0x15U);
    acc = trampoline_b1_aae8_0009(acc, acc, match_flag, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
L_04C1:
    dst_off = (uint16_t)(cur_val);
    SET_LO(count, 3U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    acc = sprintf_b(idx_arg, val_arg, mem_rd16(0xCDCCU, (uint16_t)(dst_off + 0x1090U)), mem_rd16(0xCDCCU, (uint16_t)(dst_off + 0x1092U)), acc, stack_seg);
    goto L_0743;
L_04E4:
    dst_off = (uint16_t)(mem_rd16(0xCDCCU, 0x1076U));
    data_seg = mem_rd16(0xCDCCU, (uint16_t)(0x1076U + 2U));
    if ((int16_t)(mem_rd16(data_seg, dst_off)) < (int16_t)(0U)) goto L_0545;
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(0xFU);
    acc = (uint16_t)(1U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((uint16_t)(entry_off) != (uint16_t)(2U)) goto L_0513;
    field_off = (uint16_t)(0x11B9U);
    goto L_054B;
L_0513:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    dst_off = (uint16_t)(mem_rd16(0xCDCCU, 0x1076U));
    data_seg = mem_rd16(0xCDCCU, (uint16_t)(0x1076U + 2U));
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0xAU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((uint16_t)(entry_seg) != (uint16_t)(0U)) goto L_053D;
    field_off = (uint16_t)(0x11C0U);
    goto L_054B;
L_053D:
    field_off = (uint16_t)(0x11C5U);
    goto L_054B;
L_0545:
    field_off = (uint16_t)(0x11CCU);
L_054B:
    res_code = (uint16_t)(0xCDCCU);
    dst_off = (uint16_t)(cur_val);
    SET_LO(count, 3U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    acc = sprintf_b(mode_arg, flags_arg, mem_rd16(0xCDCCU, (uint16_t)(dst_off + 0x108CU)), mem_rd16(0xCDCCU, (uint16_t)(dst_off + 0x108EU)), field_off, res_code);
    dst_off = (uint16_t)(mem_rd16(0xCDCCU, 0x1076U));
    data_seg = mem_rd16(0xCDCCU, (uint16_t)(0x1076U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(0xFFFFU)) goto L_0585;
    goto L_0489;
L_0585:
    acc = (uint16_t)((uint16_t)(uintptr_t)&match_flag);
    dst_off = (uint16_t)(mem_rd16(0xCDCCU, 0x1076U));
    data_seg = mem_rd16(0xCDCCU, (uint16_t)(0x1076U + 2U));
    acc = (uint16_t)(0x2DU);
    acc = (uint16_t)(0x23U);
    goto L_0499;
L_059C:
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = ui_fmt_handle_operation(acc, stack_seg, acc, stack_seg, acc);
    if ((int16_t)(acc) >= (int16_t)(0U)) goto L_05BA;
    goto L_065A;
L_05BA:
    field_off = (uint16_t)(0x11D1U);
    res_code = (uint16_t)(0xCDCCU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&active_id);
    acc = ui_fmt_format_label_text(tmp_word, loop_idx, acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(0xCDCCU, 0x1076U));
    data_seg = mem_rd16(0xCDCCU, (uint16_t)(0x1076U + 2U));
    acc = common_rom_fad2_0149_fn(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0647;
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    dst_off = (uint16_t)(mem_rd16(0xCDCCU, 0x1076U));
    data_seg = mem_rd16(0xCDCCU, (uint16_t)(0x1076U + 2U));
    acc = (uint16_t)(0x1CU);
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0x15U);
    acc = trampoline_b1_aae8_0009(acc, acc, retry_cnt, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    dst_off = (uint16_t)(cur_val);
    SET_LO(count, 3U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    acc = sprintf_b(idx_arg, val_arg, mem_rd16(0xCDCCU, (uint16_t)(dst_off + 0x1090U)), mem_rd16(0xCDCCU, (uint16_t)(dst_off + 0x1092U)), acc, stack_seg);
    goto L_065A;
L_0647:
    acc = (uint16_t)(0x11D3U);
    acc = sprintf_b(idx_arg, val_arg, acc, 0xCDCCU);
L_065A:
    acc = (uint16_t)((uint16_t)(uintptr_t)&active_id);
    dst_off = (uint16_t)(cur_val);
    SET_LO(count, 3U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)(0x11D5U);
    acc = sprintf_b(mode_arg, flags_arg, acc, 0xCDCCU, mem_rd16(0xCDCCU, (uint16_t)(dst_off + 0x108CU)), mem_rd16(0xCDCCU, (uint16_t)(dst_off + 0x108EU)), field_off, res_code, acc, stack_seg);
    goto L_0743;
L_068F:
    dst_off = (uint16_t)(cur_val);
    SET_LO(count, 3U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    acc = sprintf_b(mode_arg, flags_arg, mem_rd16(0xCDCCU, (uint16_t)(dst_off + 0x108CU)), mem_rd16(0xCDCCU, (uint16_t)(dst_off + 0x108EU)));
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    dst_off = (uint16_t)(mem_rd16(0xCDCCU, 0x1076U));
    data_seg = mem_rd16(0xCDCCU, (uint16_t)(0x1076U + 2U));
    acc = (uint16_t)(0x1CU);
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0x15U);
    acc = trampoline_b1_aae8_0009(acc, acc, retry_cnt, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    goto L_04C1;
L_06EB:
    dst_off = (uint16_t)(cur_val);
    SET_LO(count, 3U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    acc = sprintf_b(mode_arg, flags_arg, mem_rd16(0xCDCCU, (uint16_t)(dst_off + 0x108CU)), mem_rd16(0xCDCCU, (uint16_t)(dst_off + 0x108EU)));
    dst_off = (uint16_t)(cur_val);
    SET_LO(count, 3U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    goto L_0735;
L_071D:
    acc = (uint16_t)(0x11DCU);
    acc = sprintf_b(mode_arg, flags_arg, acc, 0xCDCCU);
    acc = (uint16_t)(0x11E0U);
L_0735:
    acc = sprintf_b(idx_arg, val_arg, acc, 0xCDCCU);
L_0743:
    acc = (uint16_t)(mode_arg);
    hi_word = (uint16_t)(flags_arg);
    (void)base;
    (void)hi_word;
    return acc;
}

/**
 * @brief Ui numeric/string formatter: Format mode/state string via switch table (init)
 * @address CDCC:074F (phys 0xCE40F, 360 bytes)
 * @strings "%7E", "%9E", "%9I"
 */
uint16_t ui_fmt_format_mode_switch_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCDCCU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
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

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(2U);
    acc = (uint16_t)(0x1AU);
    acc = trampoline_b1_aae8_0009(acc, acc, idx_arg, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(4U);
    acc = (uint16_t)(0x1AU);
    acc = trampoline_b1_aae8_0009(acc, acc, idx_arg, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0x1AU);
    acc = trampoline_b1_aae8_0009(acc, acc, idx_arg, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(9U);
    acc = (uint16_t)(0x1AU);
    acc = trampoline_b1_aae8_0009(acc, acc, idx_arg, acc, stack_seg);
    acc = (uint16_t)(loop_idx);
    if ((uint16_t)(acc) <= (uint16_t)(4U)) goto L_07C8;
    goto L_08AB;
L_07C8:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 1U: goto L_0810;
        case 2U: goto L_085A;
        case 3U: goto L_087C;
        case 4U: goto L_0835;
        default: break;
    }
    fpu_push((double)(int16_t)(mem_rd32(data_seg, base)));
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) + (uint8_t)(LO_BYTE(count)) + carry_bit));
    hi_word = (uint16_t)(0U);
    mem_wr8(data_seg, (uint16_t)(src_off + 0x8U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(src_off + 0x8U))) | (uint8_t)(HI_BYTE(base))));
    acc = (uint16_t)((uint16_t)(acc) ^ (uint16_t)(0x1608U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = trampoline_b1_aae8_0009(cur_val, state_val, tmp_word, acc);
    fpu_wait();
    fpu_push(fpu_rd_f32(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    acc = fpu_push_double();
    acc = (uint16_t)(0x11E2U);
L_07FE:
    acc = sprintf_len(mode_arg, flags_arg, acc, 0xCDCCU);
    goto L_08AB;
L_0810:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = trampoline_b1_aae8_0009(cur_val, state_val, tmp_word, acc, stack_seg);
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x14U)));
    acc = fpu_push_double();
    acc = (uint16_t)(0x11E6U);
    goto L_07FE;
L_0835:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = trampoline_b1_aae8_0009(cur_val, state_val, tmp_word, acc, stack_seg);
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x14U)));
    acc = fpu_push_double(0xCDCCU);
    acc = (uint16_t)(0x11EAU);
    goto L_07FE;
L_085A:
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = trampoline_b1_aae8_0009(cur_val, state_val, tmp_word, acc, stack_seg);
    acc = (uint16_t)(saved_val);
    /* cdq  */
    acc = (uint16_t)(0x11EEU);
    goto L_089C;
L_087C:
    acc = (uint16_t)((uint16_t)(uintptr_t)&match_flag);
    acc = trampoline_b1_aae8_0009(cur_val, state_val, tmp_word, acc, stack_seg);
    acc = (uint16_t)(0x11F2U);
L_089C:
    acc = sprintf_len(mode_arg, flags_arg, acc, 0xCDCCU, match_flag, work_word);
L_08AB:
    acc = (uint16_t)(mode_arg);
    hi_word = (uint16_t)(flags_arg);
    (void)hi_word;
    return acc;
}

/**
 * @brief Ui numeric/string formatter: Compute and format 80287 floating-point value
 * @address CDCC:08B7 (phys 0xCE577, 72 bytes)
 * @strings "%4.2F"
 */
uint16_t ui_fmt_format_float_val(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2AU);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    fpu_wait();
    fpu_push(fpu_rd_f32(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    acc = fpu_push_double();
    acc = (uint16_t)(0x11F6U);
    acc = sprintf_len(mode_arg, flags_arg, acc, 0xCDCCU);
    acc = (uint16_t)(mode_arg);
    hi_word = (uint16_t)(flags_arg);
    (void)hi_word;
    return acc;
}

/**
 * @brief Ui numeric/string formatter: Compute and format 80287 floating-point value (init)
 * @address CDCC:08FF (phys 0xCE5BF, 72 bytes)
 * @strings "%7EV"
 */
uint16_t ui_fmt_format_float_val_init(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(4U);
    acc = (uint16_t)(0x22U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    acc = fpu_push_double();
    acc = (uint16_t)(0x11FCU);
    acc = sprintf_len(mode_arg, flags_arg, acc, 0xCDCCU);
    acc = (uint16_t)(mode_arg);
    hi_word = (uint16_t)(flags_arg);
    (void)hi_word;
    return acc;
}

/**
 * @brief Ui numeric/string formatter: Compute and format 80287 floating-point value (reset)
 * @address CDCC:0947 (phys 0xCE607, 71 bytes)
 * @strings "%7E"
 */
uint16_t ui_fmt_format_float_val_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x1DU);
    acc = trampoline_b1_aae8_0009(acc, flags_arg, mode_arg, acc, stack_seg);
    fpu_wait();
    fpu_push(fpu_rd_f32(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    acc = fpu_push_double();
    acc = (uint16_t)(0x1201U);
    acc = sprintf_len(idx_arg, val_arg, acc, 0xCDCCU);
    acc = (uint16_t)(idx_arg);
    hi_word = (uint16_t)(val_arg);
    (void)hi_word;
    return acc;
}

/**
 * @brief Ui numeric/string formatter: Dispatch operation via switch jump table
 * @address CDCC:098E (phys 0xCE64E, 194 bytes)
 */
uint16_t ui_fmt_dispatch_state(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, mode_arg, acc, stack_seg);
    acc = (uint16_t)(cur_val);
    if ((uint16_t)(acc) > (uint16_t)(3U)) return acc;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        default: break;
    }
    (void)base;
    return acc;
}

/**
 * @brief Ui numeric/string formatter: Format display/output text string (init)
 * @address CDCC:0A50 (phys 0xCE710, 296 bytes)
 */
uint16_t ui_fmt_format_label_text_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    uint16_t saved_val = 0U;
    uint16_t work_word = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xAU);
    acc = trampoline_b1_aae8_0009(acc, acc, idx_arg, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = ui_fmt_dispatch_state(acc);
    if ((uint16_t)(val_arg) == (uint16_t)(1U)) goto L_0A8A;
    goto L_0B1A;
L_0A8A:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = str_len(acc, stack_seg);
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(1U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = str_len(acc, stack_seg);
    loop_idx = (uint16_t)(acc);
    acc = (uint16_t)(3U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = ui_fmt_handle_operation_init(acc, stack_seg, cmd_arg, acc, stack_seg, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x1213U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = sprintf_b(acc, stack_seg, acc, 0xCDCCU, work_word, work_word, acc, stack_seg, saved_val, saved_val, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0x121FU);
    acc = sprintf_b(mode_arg, flags_arg, acc, 0xCDCCU, cmd_arg, acc, stack_seg);
    goto L_0B6C;
L_0B1A:
    if ((int16_t)(val_arg) < (int16_t)(2U)) goto L_0B59;
    acc = (uint16_t)(0U);
    acc = (uint16_t)(val_arg);
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(cmd_arg); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x1224U);
    acc = sprintf_b(mode_arg, flags_arg, acc, 0xCDCCU, cmd_arg, cmd_arg, acc, stack_seg, cmd_arg, cmd_arg, acc, stack_seg, acc, acc, acc);
    goto L_0B6C;
L_0B59:
    acc = (uint16_t)(0x1234U);
    acc = sprintf_b(mode_arg, flags_arg, acc, 0xCDCCU);
L_0B6C:
    acc = (uint16_t)(mode_arg);
    hi_word = (uint16_t)(flags_arg);
    (void)hi_word;
    (void)loop_idx;
    (void)entry_off;
    return acc;
}

/**
 * @brief Ui numeric/string formatter: Compute and format 80287 floating-point value (setup)
 * @address CDCC:0B78 (phys 0xCE838, 653 bytes)
 * @strings "%1d:%s", "%7E%s", "%6E%s"
 */
uint16_t ui_fmt_format_float_val_setup(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCDCCU;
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
    uint16_t field_off = 0U;
    uint16_t field_seg = 0U;
    uint16_t byte_val = 0U;
    uint16_t next_idx = 0U;
    uint16_t delta_val = 0U;

    src_off = (uint16_t)(idx_arg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xAU);
    acc = trampoline_b1_aae8_0009(acc, acc, src_off, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(src_off);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)(0x1236U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_b(acc, stack_seg, acc, 0xCDCCU, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = ui_fmt_dispatch_state(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&field_off);
    acc = (uint16_t)(0x1FU);
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, src_off, acc, stack_seg);
    if ((uint16_t)(field_off) == (uint16_t)(0U)) goto L_0C4D;
    acc = (uint16_t)((uint16_t)(uintptr_t)&byte_val);
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, src_off, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    acc = (uint16_t)(0x1CU);
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, src_off, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0x15U);
    acc = trampoline_b1_aae8_0009(acc, acc, retry_cnt, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    fpu_wait();
    fpu_push(fpu_rd_f32(stack_seg, (uint16_t)(frame_bp - 0x314U)));
    acc = fpu_push_double(acc, stack_seg);
    acc = (uint16_t)(0x123DU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = sprintf_len(acc, stack_seg, acc, 0xCDCCU);
    goto L_0C52;
L_0C4D:
    SET_LO(tmp_word, 0U);
L_0C52:
    acc = (uint16_t)(src_off);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCDCCU, 0x1082U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0xCDCCU, 0x107EU)));
    hi_word = (uint16_t)(mem_rd16(0xCDCCU, 0x1080U));
    delta_val = (uint16_t)(acc);
    next_idx = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&field_seg);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, src_off, acc, stack_seg);
    if ((uint16_t)(field_seg) != (uint16_t)(1U)) goto L_0CED;
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = (uint16_t)(0x10U);
    acc = (uint16_t)(1U);
    acc = trampoline_b1_aae8_0009(acc, acc, src_off, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&res_code);
    acc = (uint16_t)(0x20U);
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, src_off, acc, stack_seg);
    if ((uint16_t)(work_word) == (uint16_t)(2U)) goto L_0CCC;
    if ((uint16_t)(work_word) != (uint16_t)(3U)) goto L_0CD4;
    if ((uint16_t)(res_code) == (uint16_t)(0U)) goto L_0CD4;
L_0CCC:
    active_id = (uint16_t)(1U);
    goto L_0D09;
L_0CD4:
    acc = (uint16_t)((uint16_t)(uintptr_t)&active_id);
    acc = (uint16_t)(0x2AU);
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, src_off, acc, stack_seg);
    goto L_0D09;
L_0CED:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x318U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x318U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2EU)));
    if ((uint16_t)(acc) == (uint16_t)(4U)) goto L_0D03;
    if ((uint16_t)(acc) == (uint16_t)(3U)) goto L_0D03;
    acc = (uint16_t)(1U);
    goto L_0D05;
L_0D03:
    acc = (uint16_t)(0U);
L_0D05:
    active_id = (uint16_t)(acc);
L_0D09:
    if ((uint16_t)(active_id) != (uint16_t)(0U)) goto L_0D13;
    goto L_0DCA;
L_0D13:
    if ((uint16_t)(field_seg) != (uint16_t)(1U)) goto L_0D73;
    acc = (uint16_t)((uint16_t)(uintptr_t)&match_flag);
    acc = (uint16_t)(0x1CU);
    acc = (uint16_t)(0x23U);
    acc = trampoline_b1_aae8_0009(acc, acc, src_off, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0x15U);
    acc = trampoline_b1_aae8_0009(acc, acc, match_flag, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x318U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x318U) + 2U));
    fpu_wait();
    fpu_push(fpu_rd_f64(data_seg, (uint16_t)(dst_off + 0x32U)));
    acc = fpu_push_double(acc, stack_seg);
    acc = (uint16_t)(0x1243U);
L_0D62:
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = sprintf_len(acc, stack_seg, acc, 0xCDCCU);
    goto L_0DCF;
L_0D73:
    acc = (uint16_t)((uint16_t)(uintptr_t)&match_flag);
    acc = (uint16_t)(0x2DU);
    acc = (uint16_t)(0x23U);
    acc = trampoline_b1_aae8_0009(acc, acc, src_off, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0x15U);
    acc = trampoline_b1_aae8_0009(acc, acc, match_flag, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x318U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x318U) + 2U));
    fpu_wait();
    fpu_push(fpu_rd_f64(data_seg, (uint16_t)(dst_off + 0x32U)));
    acc = fpu_push_double(acc, stack_seg);
    acc = common_rom_eeb5_0512_fn();
    acc = fpu_push_double();
    acc = (uint16_t)(0x1249U);
    goto L_0D62;
L_0DCA:
    SET_LO(loop_idx, 0U);
L_0DCF:
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x124FU);
    acc = sprintf_b(mode_arg, flags_arg, acc, 0xCDCCU, acc, stack_seg, acc, stack_seg, acc, stack_seg, acc, stack_seg);
    acc = (uint16_t)(mode_arg);
    hi_word = (uint16_t)(flags_arg);
    (void)next_idx;
    (void)delta_val;
    return acc;
}

/**
 * @brief Ui numeric/string formatter: handle 'Trace %1d%^10s%20P%s'
 * @address CDCC:0E05 (phys 0xCEAC5, 78 bytes)
 * @strings "Trace %1d%^10s%20P%s"
 */
uint16_t ui_fmt_trace(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)(0xAU);
    acc = (uint16_t)(2U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = ui_fmt_format_label_text_init(acc, stack_seg, mode_arg, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)(0x1270U);
    acc = sprintf_a(mem_rd16(0xCDCCU, 0x1084U), mem_rd16(0xCDCCU, 0x1086U), acc, 0xCDCCU, acc, acc, acc, acc, hi_word);
    dst_off = (uint16_t)(acc);
    hi_word = (uint16_t)(0U);
    acc = (uint16_t)(dst_off);
    return acc;
}

/**
 * @brief Ui numeric/string formatter: Execute subsystem operation (init)
 * @address CDCC:0E53 (phys 0xCEB13, 143 bytes)
 */
uint16_t ui_fmt_handle_operation_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCDCCU;
    uint16_t extra_seg = 0xCDCCU;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    cur_val = (uint16_t)(0U);
    state_val = (uint16_t)(0U);
L_0E65:
    acc = (uint16_t)(state_val);
    if ((int16_t)(acc) >= (int16_t)(chan_arg)) goto L_0E91;
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mode_arg));
    data_seg = (uint16_t)(flags_arg);
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(val_arg));
    data_seg = (uint16_t)(cmd_arg);
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    cur_val = (uint16_t)((uint16_t)(cur_val) + (uint16_t)(acc));
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
    goto L_0E65;
L_0E91:
    state_val = (uint16_t)(0U);
L_0E96:
    if ((int16_t)(idx_arg) <= (int16_t)(0U)) goto L_0EDC;
    if ((int16_t)(cur_val) <= (int16_t)(0U)) goto L_0EDC;
    src_off = (uint16_t)(state_val);
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(val_arg));
    extra_seg = (uint16_t)(cmd_arg);
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mode_arg));
    data_seg = (uint16_t)(flags_arg);
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((int16_t)(acc) >= (int16_t)(mem_rd16(extra_seg, src_off))) goto L_0ECF;
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mode_arg));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
    cur_val = (uint16_t)((uint16_t)(cur_val) - 1U);
    idx_arg = (uint16_t)((uint16_t)(idx_arg) - 1U);
L_0ECF:
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    /* cdq  */
    { int16_t d = (int16_t)(chan_arg); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    state_val = (uint16_t)(hi_word);
    goto L_0E96;
L_0EDC:
    return acc;
}

/**
 * @brief Ui numeric/string formatter: Update compact parameter/status word (init)
 * @address CDCC:0EE2 (phys 0xCEBA2, 22 bytes)
 */
uint16_t ui_fmt_set_param_word_init(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(mem_rd16(0xCDCCU, 0x1088U));
    hi_word = (uint16_t)(mem_rd16(0xCDCCU, 0x108AU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x32U));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)hi_word;
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Ui numeric/string formatter: Process subsystem entry/record (reset)
 * @address CDCC:0EF8 (phys 0xCEBB8, 79 bytes)
 */
uint16_t ui_fmt_process_entry_reset(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1AU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1AU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)(mode_arg);
    if ((uint16_t)(acc) == (uint16_t)(cur_val)) goto L_0F3A;
    if ((uint16_t)(acc) != (uint16_t)(state_val)) goto L_0F3F;
L_0F3A:
    acc = (uint16_t)(1U);
    goto L_0F41;
L_0F3F:
    acc = (uint16_t)(0U);
L_0F41:
    return acc;
}

/**
 * @brief Ui numeric/string formatter: Process subsystem entry/record (setup)
 * @address CDCC:0F47 (phys 0xCEC07, 57 bytes)
 */
uint16_t ui_fmt_process_entry_setup(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    src_off = (uint16_t)(0U);
L_0F4F:
    if ((int16_t)(src_off) >= (int16_t)(8U)) goto L_0F70;
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(1U);
    acc = trampoline_b1_aae8_0009(acc, acc, src_off, acc, stack_seg);
    if ((uint16_t)(cur_val) == (uint16_t)(1U)) goto L_0F70;
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_0F4F;
L_0F70:
    if ((int16_t)(src_off) <= (int16_t)(7U)) goto L_0F78;
    src_off = (uint16_t)(0xFFFFU);
L_0F78:
    acc = (uint16_t)(src_off);
    return acc;
}

/**
 * @brief Ui numeric/string formatter: Format display/output text string (reset)
 * @address CDCC:0F80 (phys 0xCEC40, 116 bytes)
 */
uint16_t ui_fmt_format_label_text_reset(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCDCCU;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = gpib_menu_set_param(acc, stack_seg, acc, stack_seg);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(tmp_word));
    acc = chan_id_to_group(acc);
    state_val = (uint16_t)(acc);
    if ((int16_t)(tmp_word) <= (int16_t)(9U)) goto L_0FB9;
    entry_off = (uint16_t)(0x1286U);
    goto L_0FBE;
L_0FB9:
    entry_off = (uint16_t)(0x128CU);
L_0FBE:
    loop_idx = (uint16_t)(0xCDCCU);
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xCDCCU, 0x107AU)));
    data_seg = (uint16_t)(mem_rd16(0xCDCCU, 0x107CU));
    acc = sprintf_b(mode_arg, flags_arg, entry_off, loop_idx, mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), tmp_word);
    return acc;
}

/**
 * @brief Ui numeric/string formatter: Execute subsystem operation (reset)
 * @address CDCC:0FF4 (phys 0xCECB4, 100 bytes)
 */
uint16_t ui_fmt_handle_operation_reset(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    loop_idx = (uint16_t)(1U);
    cur_val = (uint16_t)(0U);
L_1006:
    if ((int16_t)(cur_val) >= (int16_t)(8U)) goto L_104F;
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(1U);
    acc = trampoline_b1_aae8_0009(acc, acc, cur_val, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0x19U);
    acc = (uint16_t)(0x23U);
    acc = trampoline_b1_aae8_0009(acc, acc, cur_val, acc, stack_seg);
    if ((uint16_t)(state_val) != (uint16_t)(0U)) goto L_104A;
    if ((uint16_t)(tmp_word) != (uint16_t)(3U)) goto L_104A;
    loop_idx = (uint16_t)(0U);
L_104A:
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_1006;
L_104F:
    acc = (uint16_t)(loop_idx);
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Update compact parameter/status word
 * @address CEF6:0000 (phys 0xCEF60, 36 bytes)
 */
uint16_t chan_ui_set_param_word(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x26U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)(cur_val);
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Process subsystem entry/record
 * @address CEF6:0024 (phys 0xCEF84, 39 bytes)
 */
uint16_t chan_ui_process_entry(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x24U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)(cur_val);
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Process subsystem entry/record (init)
 * @address CEF6:004B (phys 0xCEFAB, 50 bytes)
 */
uint16_t chan_ui_process_entry_init(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x24U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xCEF6U, (uint16_t)(dst_off + 0x1614U)));
    hi_word = (uint16_t)(mem_rd16(0xCEF6U, (uint16_t)(dst_off + 0x1616U)));
    (void)hi_word;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Process subsystem entry/record (reset)
 * @address CEF6:007D (phys 0xCEFDD, 38 bytes)
 */
uint16_t chan_ui_process_entry_reset(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCEF6U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15A4U));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15A4U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0098;
    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15A8U));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15A8U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) goto L_009D;
L_0098:
    acc = (uint16_t)(1U);
    goto L_009F;
L_009D:
    acc = (uint16_t)(0U);
L_009F:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Update compact parameter/status word (init)
 * @address CEF6:00A3 (phys 0xCF003, 18 bytes)
 */
uint16_t chan_ui_set_param_word_init(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCEF6U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15A4U));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15A4U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Execute subsystem operation
 * @address CEF6:00B5 (phys 0xCF015, 94 bytes)
 */
uint16_t chan_ui_handle_operation(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x18U);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x17U);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)(tmp_word);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(cur_val));
    cur_val = (uint16_t)(acc);
    state_val = (uint16_t)(0x88U);
    if ((int16_t)(cur_val) < (int16_t)(0U)) goto L_0106;
    if ((int16_t)(acc) < (int16_t)(state_val)) goto L_010A;
L_0106:
    acc = (uint16_t)(0U);
    goto L_010D;
L_010A:
    acc = (uint16_t)(cur_val);
L_010D:
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Execute subsystem operation (init)
 * @address CEF6:0189 (phys 0xCF0E9, 91 bytes)
 */
uint16_t chan_ui_handle_operation_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCEF6U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    src_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15ACU));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15ACU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, src_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCEF6U, 0x15B0U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0xCEF6U, (uint16_t)(dst_off + 0x15E4U)));
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x17U);
    acc = (uint16_t)(0x1CU);
    acc = common_rom_fad2_0373_fn(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(cur_val));
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x18U);
    acc = (uint16_t)(0x1CU);
    acc = common_rom_fad2_0373_fn(acc, acc, acc, acc, stack_seg);
    (void)hi_word;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Handle menu softkey/panel action
 * @address CEF6:01E4 (phys 0xCF144, 81 bytes)
 */
uint16_t chan_ui_handle_menu_item(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = gpib_menu_set_param(acc, stack_seg, acc, stack_seg);
    acc = (uint16_t)(tmp_word);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(state_val));
    acc = chan_id_to_group(acc);
    loop_idx = (uint16_t)(acc);
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(0xCEF6U, 0x15B2U)); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(loop_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCEF6U, 0x15B0U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0xCEF6U, (uint16_t)(dst_off + 0x15E6U))));
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Dispatch operation via switch jump table
 * @address CEF6:0235 (phys 0xCF195, 107 bytes)
 */
uint16_t chan_ui_dispatch_state(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCEF6U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(flags_arg);
    base = (uint16_t)(0x24EU);
    count = (uint16_t)(9U);
L_0243:
    base = (uint16_t)((uint16_t)(base) + 1U);
    base = (uint16_t)((uint16_t)(base) + 1U);
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_0243;
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(0xCEF6U, base))) goto L_0294;
    (void)frame_bp;
    return indirect_call_near(0xCEF6U, mem_rd16(0xCEF6U, (uint16_t)(base + 0x12U)));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) ^ (uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))));
    acc = (uint16_t)((uint16_t)(acc) ^ (uint16_t)(0x3700U));
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) + (uint8_t)(HI_BYTE(count))));
    acc = (uint16_t)((int16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off))) * (int16_t)(0x6AU));
    /* insb byte ptr es:[di], dx */
    mem_wr8(data_seg, dst_off, (uint8_t)((uint8_t)(mem_rd8(data_seg, dst_off)) + (uint8_t)(HI_BYTE(count))));
    /* outsb dx, byte ptr [si] */
    mem_wr8(data_seg, (uint16_t)(src_off + 0x2U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(src_off + 0x2U))) + (uint8_t)(HI_BYTE(hi_word))));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(src_off + 0x2U))) == (uint8_t)(0U)) goto L_0268;
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(src_off + 0x2U))) == (uint8_t)(0U)) goto L_026A;
L_0268:
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(src_off + 0x2U))) == (uint8_t)(0U)) goto L_026C;
L_026A:
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(src_off + 0x2U))) == (uint8_t)(0U)) goto L_026E;
L_026C:
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(src_off + 0x2U))) == (uint8_t)(0U)) goto L_0270;
L_026E:
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(src_off + 0x2U))) == (uint8_t)(0U)) goto L_0272;
L_0270:
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(src_off + 0x2U))) == (uint8_t)(0U)) goto L_0274;
L_0272:
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(src_off + 0x2U))) == (uint8_t)(0U)) return acc;
L_0274:
    src_off = (uint16_t)(mode_arg);
L_0277:
    if ((int16_t)(src_off) >= (int16_t)(0x88U)) goto L_0299;
    acc = common_dsy_send_packet(src_off, flags_arg);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0291;
    acc = (uint16_t)(src_off);
    goto L_029C;
L_0291:
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_0277;
L_0294:
    acc = fatal_panic_vector();
L_0299:
    acc = (uint16_t)(0xFFFFU);
L_029C:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)frame_bp;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Process subsystem entry/record (setup)
 * @address CEF6:02A0 (phys 0xCF200, 50 bytes)
 */
uint16_t chan_ui_process_entry_setup(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCEF6U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCEF6U, 0x15B0U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    base = (uint16_t)(acc);
    src_off = (uint16_t)(flags_arg);
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)(mode_arg);
    SET_LO(count, 6U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xCEF6U, 0x15B4U)));
    data_seg = (uint16_t)(mem_rd16(0xCEF6U, 0x15B6U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(src_off));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mem_rd16(0xCEF6U, (uint16_t)(base + 0x15E4U))));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)hi_word;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Update touchscreen/softkey menu field
 * @address CEF6:02D2 (phys 0xCF232, 49 bytes)
 */
uint16_t chan_ui_update_touch_field(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    loop_idx = (uint16_t)(0x4EU);
    tmp_word = (uint16_t)(2U);
    acc = (uint16_t)(mode_arg);
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(flags_arg);
    state_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Update touchscreen/softkey menu field (init)
 * @address CEF6:0303 (phys 0xCF263, 62 bytes)
 */
uint16_t chan_ui_update_touch_field_init(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    tmp_word = (uint16_t)(0xDEU);
    acc = (uint16_t)(flags_arg);
    state_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    tmp_word = (uint16_t)(0xDFU);
    acc = (uint16_t)(mode_arg);
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Dispatch operation via switch jump table (init)
 * @address CEF6:0374 (phys 0xCF2D4, 284 bytes)
 */
uint16_t chan_ui_dispatch_state_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCEF6U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t carry_bit = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0x6CU));
    if ((uint16_t)(acc) > (uint16_t)(3U)) goto L_03B4;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_03A3;
        case 2U: goto L_03B4;
        default: break;
    }
    mem_wr16(data_seg, 0x9803U, (uint16_t)(acc));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_off - 0x67FDU))));
    frame_bp = (uint16_t)((uint16_t)(frame_bp) + (uint16_t)(mem_rd16(data_seg, 0x3EC5U)));
    SET_LO(acc, mem_rd8(data_seg, src_off)); src_off = (uint16_t)(src_off + 1U);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x5C7U) + carry_bit);
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) + (uint8_t)(LO_BYTE(acc))));
    goto L_03C6;
L_03A3:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = delay_menu_set_param(acc, stack_seg, acc, stack_seg);
    goto L_03C3;
L_03B4:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_menu_set_param(acc, stack_seg, acc, stack_seg);
L_03C3:
L_03C6:
    if ((uint16_t)(mode_arg) != (uint16_t)(0x6DU)) goto L_03CF;
    goto L_0453;
L_03CF:
    if ((uint16_t)(mode_arg) == (uint16_t)(0x6FU)) goto L_0453;
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(cur_val));
    tmp_word = (uint16_t)(acc);
    acc = chan_id_to_group(acc);
    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15ACU));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15ACU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    if ((int16_t)(tmp_word) < (int16_t)(0U)) goto L_040D;
    if ((int16_t)(tmp_word) >= (int16_t)(0x88U)) goto L_040D;
    acc = common_dsy_send_packet(tmp_word, mode_arg);
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0453;
L_040D:
    acc = (uint16_t)(0U);
    acc = chan_ui_dispatch_state(acc, mode_arg);
    tmp_word = (uint16_t)(acc);
    if ((uint16_t)(tmp_word) == (uint16_t)(0U)) goto L_0453;
    acc = chan_id_to_group(acc);
    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15ACU));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15ACU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    src_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15ACU));
    acc = (uint16_t)(mem_rd16(data_seg, src_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCEF6U, 0x15B0U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0xCEF6U, (uint16_t)(dst_off + 0x15E4U)));
    state_val = (uint16_t)(acc);
    acc = (uint16_t)(tmp_word);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(state_val));
    cur_val = (uint16_t)(acc);
L_0453:
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0x6CU));
    if ((uint16_t)(acc) > (uint16_t)(3U)) goto L_047F;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 1U: goto L_048A;
        case 2U: goto L_047F;
        case 3U: goto L_048A;
        default: break;
    }
    /* outsw dx, word ptr [si] */
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x8AU));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x7FU));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x8AU));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xFFU));
L_0470:
    if ((uint8_t)(LO_BYTE(acc)) == 0U) goto L_0470;
    acc = chan_ui_update_touch_field_init(state_val, 0U);
    goto L_048A;
L_047F:
    acc = chan_ui_handle_operation_init(tmp_word);
L_048A:
    (void)hi_word;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Invoke subsystem helper action
 * @address CEF6:0490 (phys 0xCF3F0, 35 bytes)
 */
uint16_t chan_ui_call_sub_action(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCEF6U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = common_rom_fad2_053c_fn(acc, acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Dispatch operation via switch jump table (reset)
 * @address CEF6:04B3 (phys 0xCF413, 106 bytes)
 */
uint16_t chan_ui_dispatch_state_reset(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCEF6U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t carry_bit = 0U;

    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0x2BU));
    if ((uint16_t)(acc) > (uint16_t)(0x22U)) goto L_0517;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_0512;
        case 1U: goto L_0512;
        case 2U: goto L_0512;
        case 3U: goto L_0512;
        case 4U: goto L_0512;
        case 5U: goto L_0512;
        case 6U: goto L_0512;
        case 7U: goto L_0512;
        case 8U: goto L_0512;
        case 9U: goto L_0512;
        case 10U: goto L_0512;
        case 11U: goto L_0517;
        case 12U: goto L_0512;
        case 13U: goto L_0517;
        case 14U: goto L_0517;
        case 15U: goto L_0517;
        case 16U: goto L_0517;
        case 17U: goto L_0517;
        case 18U: goto L_0517;
        case 19U: goto L_0517;
        case 20U: goto L_0517;
        case 21U: goto L_0517;
        case 22U: goto L_0517;
        case 23U: goto L_0517;
        case 24U: goto L_0517;
        case 25U: goto L_0517;
        case 26U: goto L_0517;
        case 27U: goto L_0517;
        case 28U: goto L_0517;
        case 29U: goto L_0517;
        case 30U: goto L_0517;
        case 31U: goto L_0517;
        case 32U: goto L_0512;
        case 33U: goto L_0512;
        case 34U: goto L_0512;
        default: break;
    }
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(mem_rd8(data_seg, dst_off)) + carry_bit);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(mem_rd8(data_seg, dst_off)) + carry_bit);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(mem_rd8(data_seg, dst_off)) + carry_bit);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(mem_rd8(data_seg, dst_off)) + carry_bit);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(mem_rd8(data_seg, dst_off)) + carry_bit);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(mem_rd8(data_seg, dst_off)) + carry_bit);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(mem_rd8(data_seg, dst_off)) + carry_bit);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(mem_rd8(data_seg, dst_off)) + carry_bit);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(mem_rd8(data_seg, dst_off)) + carry_bit);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(mem_rd8(data_seg, dst_off)) + carry_bit);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(mem_rd8(data_seg, dst_off)) + carry_bit);
    stack_seg = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x512U));
    stack_seg = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x517U));
    stack_seg = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x517U));
    stack_seg = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x517U));
    stack_seg = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x517U));
    stack_seg = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x517U));
    stack_seg = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x517U));
    stack_seg = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x517U));
    stack_seg = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x517U));
    stack_seg = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x517U));
    stack_seg = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x512U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(mem_rd8(data_seg, dst_off)) + carry_bit);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(mem_rd8(data_seg, dst_off)) + carry_bit);
L_0512:
    acc = (uint16_t)(1U);
    goto L_0519;
L_0517:
    acc = (uint16_t)(0U);
L_0519:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)base;
    (void)src_off;
    (void)stack_seg;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Dispatch operation via switch jump table (setup)
 * @address CEF6:051D (phys 0xCF47D, 193 bytes)
 */
uint16_t chan_ui_dispatch_state_setup(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCEF6U;
    uint16_t extra_seg = 0xCEF6U;
    uint16_t cur_val = 0U;

    acc = chan_ui_call_sub_action();
    cur_val = (uint16_t)(acc);
    if ((uint16_t)(mode_arg) != (uint16_t)(0x34U)) goto L_0538;
    mode_arg = (uint16_t)(0x6AU);
    goto L_0543;
L_0538:
    if ((uint16_t)(mode_arg) != (uint16_t)(0x33U)) goto L_0543;
    mode_arg = (uint16_t)(0x69U);
L_0543:
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0x2BU));
    if ((uint16_t)(acc) <= (uint16_t)(0x22U)) goto L_0551;
    goto L_05D5;
L_0551:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_05BA;
        case 1U: goto L_05BA;
        case 2U: goto L_05BA;
        case 3U: goto L_05BA;
        case 4U: goto L_05BA;
        case 5U: goto L_05BA;
        case 6U: goto L_05BA;
        case 7U: goto L_05B2;
        case 8U: goto L_05AA;
        case 9U: goto L_05A4;
        case 10U: goto L_05B2;
        case 11U: goto L_05D5;
        case 12U: goto L_05B2;
        case 13U: goto L_05D5;
        case 14U: goto L_05D5;
        case 15U: goto L_05D5;
        case 16U: goto L_05D5;
        case 17U: goto L_05D5;
        case 18U: goto L_05D5;
        case 19U: goto L_05D5;
        case 20U: goto L_05D5;
        case 21U: goto L_05D5;
        case 22U: goto L_05D5;
        case 23U: goto L_05D5;
        case 24U: goto L_05D5;
        case 25U: goto L_05D5;
        case 26U: goto L_05D5;
        case 27U: goto L_05D5;
        case 28U: goto L_05D5;
        case 29U: goto L_05D5;
        case 30U: goto L_05D5;
        case 31U: goto L_05D5;
        case 32U: goto L_05D5;
        case 33U: goto L_05D5;
        case 34U: goto L_05BA;
        default: break;
    }
    hi_word = (uint16_t)(0xBA05U);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x5BAU));
    hi_word = (uint16_t)(0xBA05U);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x5BAU));
    hi_word = (uint16_t)(0xB205U);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x5AAU));
    mem_copy8(extra_seg, dst_off, data_seg, src_off, 1U);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x5B2U));
    /* aad 5 */
    SET_LO(hi_word, 5U);
    /* aad 5 */
    /* aad 5 */
    /* aad 5 */
    /* aad 5 */
    /* aad 5 */
    /* aad 5 */
    /* aad 5 */
    /* aad 5 */
    /* aad 5 */
    /* aad 5 */
    /* aad 5 */
    /* aad 5 */
    /* aad 5 */
    /* aad 5 */
    /* aad 5 */
    /* aad 5 */
    /* aad 5 */
    /* aad 5 */
    /* aad 5 */
    /* aad 5 */
    /* aad 5 */
    hi_word = (uint16_t)(0x2B05U);
    SET_LO(base, (uint8_t)(LO_BYTE(base)) >> ((0x34U) & 0x1FU));
L_05A4:
    goto L_05BE;
L_05AA:
L_05AE:
    if ((uint16_t)(mode_arg) != (uint16_t)(0x69U)) return acc;
    goto L_05D5;
L_05B2:
    acc = (uint16_t)(mode_arg);
    goto L_05AE;
L_05BA:
L_05BE:
    if ((uint16_t)(mode_arg) != (uint16_t)(0x6EU)) return acc;
    acc = chan_ui_handle_operation();
    acc = common_dsy_send_packet(acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) return acc;
L_05D5:
    acc = (uint16_t)(1U);
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Update touchscreen/softkey menu field (reset)
 * @address CEF6:05DE (phys 0xCF53E, 55 bytes)
 */
uint16_t chan_ui_update_touch_field_reset(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    acc = chan_ui_call_sub_action();
    acc = chan_ui_dispatch_state_reset(acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_060F;
    state_val = (uint16_t)(0x34U);
    cur_val = (uint16_t)(2U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
L_060F:
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Update touchscreen/softkey menu field (setup)
 * @address CEF6:0615 (phys 0xCF575, 103 bytes)
 */
uint16_t chan_ui_update_touch_field_setup(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    acc = chan_ui_call_sub_action();
    loop_idx = (uint16_t)(acc);
    acc = chan_ui_dispatch_state_reset(acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0676;
    if ((uint16_t)(mode_arg) == (uint16_t)(0x6EU)) goto L_0644;
    if ((uint16_t)(mode_arg) == (uint16_t)(0x6AU)) goto L_0644;
    if ((uint16_t)(mode_arg) != (uint16_t)(0x69U)) goto L_065E;
L_0644:
    acc = chan_ui_handle_operation();
    acc = common_dsy_send_packet(acc);
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_065E;
    loop_idx = (uint16_t)(2U);
L_065E:
    state_val = (uint16_t)(0x34U);
    acc = (uint16_t)(loop_idx);
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
L_0676:
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Send IPC/VRTX notification message
 * @address CEF6:067C (phys 0xCF5DC, 70 bytes)
 */
uint16_t chan_ui_send_ipc_msg(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCEF6U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    state_val = (uint16_t)(1U);
    tmp_word = (uint16_t)(0xF000U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = str_copy(acc, stack_seg, mode_arg, flags_arg);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x7AU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15B8U));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15B8U + 2U));
    acc = ipc_send_msg(mem_rd16(data_seg, dst_off), acc, stack_seg, acc, acc);
    (void)state_val;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Process subsystem entry/record (config)
 * @address CEF6:06C2 (phys 0xCF622, 57 bytes)
 */
uint16_t chan_ui_process_entry_config(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&mode_arg);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x17U);
    acc = (uint16_t)(0x1CU);
    acc = common_rom_fad2_0373_fn(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&flags_arg);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x18U);
    acc = (uint16_t)(0x1CU);
    acc = common_rom_fad2_0373_fn(acc, acc, acc, acc, stack_seg);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Dispatch operation via switch jump table (config)
 * @address CEF6:06FB (phys 0xCF65B, 98 bytes)
 */
uint16_t chan_ui_dispatch_state_config(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCEF6U;
    uint16_t extra_seg = 0xCEF6U;
    uint16_t carry_bit = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)(mode_arg);
    if ((uint16_t)(acc) > (uint16_t)(4U)) goto L_0745;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_071C;
        case 1U: goto L_0723;
        case 2U: goto L_0730;
        case 3U: goto L_0737;
        case 4U: goto L_073E;
        default: break;
    }
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) - (uint8_t)(7U) - carry_bit);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(mem_rd16(data_seg, base)));
    mem_wr8(data_seg, base, (uint8_t)((uint8_t)(mem_rd8(data_seg, base)) ^ (uint8_t)(LO_BYTE(acc))));
    /* aaa  */
    extra_seg = (uint16_t)(acc);
    extra_seg = (uint16_t)(0U);
L_071C:
    cur_val = (uint16_t)(0x59U);
    goto L_074A;
L_0723:
    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15BCU));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15BCU + 2U));
L_0728:
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    cur_val = (uint16_t)(acc);
    goto L_074A;
L_0730:
    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15C0U));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15C0U + 2U));
    goto L_0728;
L_0737:
    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15C4U));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15C4U + 2U));
    goto L_0728;
L_073E:
    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15C8U));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15C8U + 2U));
    goto L_0728;
L_0745:
    acc = fatal_panic_vector();
L_074A:
    if ((uint16_t)(cur_val) != (uint16_t)(0x59U)) goto L_0755;
    acc = (uint16_t)(1U);
    goto L_0757;
L_0755:
    acc = (uint16_t)(0U);
L_0757:
    (void)extra_seg;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Update compact parameter/status word (reset)
 * @address CEF6:075D (phys 0xCF6BD, 36 bytes)
 */
uint16_t chan_ui_set_param_word_reset(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCEF6U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xCEF6U, 0x15CCU)));
    data_seg = (uint16_t)(mem_rd16(0xCEF6U, 0x15CEU));
    if ((int16_t)(mem_rd16(data_seg, dst_off)) <= (int16_t)(0U)) goto L_077B;
    acc = (uint16_t)(1U);
    goto L_077D;
L_077B:
    acc = (uint16_t)(0U);
L_077D:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Update touchscreen/softkey menu field (config)
 * @address CEF6:0781 (phys 0xCF6E1, 40 bytes)
 */
uint16_t chan_ui_update_touch_field_config(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCEF6U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15ACU));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15ACU + 2U));
    acc = chan_ui_process_entry_setup(mem_rd16(data_seg, dst_off), mode_arg);
    acc = (uint16_t)(7U);
    acc = common_rom_fad2_02cf_fn(acc, acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Update touchscreen/softkey menu field (open)
 * @address CEF6:07A9 (phys 0xCF709, 66 bytes)
 */
uint16_t chan_ui_update_touch_field_open(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCEF6U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15ACU));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15ACU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCEF6U, 0x15B0U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(6U);
    acc = common_rom_fad2_02cf_fn(acc, mem_rd16(0xCEF6U, (uint16_t)(dst_off + 0x15E4U)));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_07E5;
    acc = chan_ui_set_param_word_reset(mode_arg);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_07E5;
    acc = (uint16_t)(1U);
    goto L_07E7;
L_07E5:
    acc = (uint16_t)(0U);
L_07E7:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)hi_word;
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Process subsystem entry/record (open)
 * @address CEF6:07EB (phys 0xCF74B, 57 bytes)
 */
uint16_t chan_ui_process_entry_open(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCEF6U;
    uint16_t frame_bp = 0U;

    src_off = (uint16_t)(0U);
L_07F2:
    if ((int16_t)(src_off) >= (int16_t)(0x88U)) goto L_081E;
    if ((int16_t)(src_off) >= (int16_t)(0x88U)) goto L_081B;
    acc = (uint16_t)(src_off);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCEF6U, 0x15D4U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xCEF6U, 0x15D0U)));
    data_seg = (uint16_t)(mem_rd16(0xCEF6U, 0x15D2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_081B;
    acc = (uint16_t)(1U);
    goto L_0820;
L_081B:
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_07F2;
L_081E:
    acc = (uint16_t)(0U);
L_0820:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)hi_word;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Update touchscreen/softkey menu field (close)
 * @address CEF6:0824 (phys 0xCF784, 192 bytes)
 */
uint16_t chan_ui_update_touch_field_close(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCEF6U;
    uint16_t extra_seg = 0xCEF6U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15CCU));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15CCU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)));
    loop_idx = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    tmp_word = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    state_val = (uint16_t)(acc);
    src_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15CCU));
    extra_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15CCU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x2U))));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(state_val));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(tmp_word));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(loop_idx));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_085C;
    goto L_08DC;
L_085C:
    base = (uint16_t)(mode_arg);
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    src_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15ACU));
    extra_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15ACU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    SET_LO(count, 6U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xCEF6U, 0x15B4U)));
    data_seg = (uint16_t)(mem_rd16(0xCEF6U, 0x15B6U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(base));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    cur_val = (uint16_t)(acc);
    if ((int16_t)(cur_val) < (int16_t)(0U)) goto L_088B;
    if ((int16_t)(cur_val) < (int16_t)(0x88U)) goto L_0890;
L_088B:
    acc = fatal_panic_vector();
L_0890:
    if ((int16_t)(cur_val) >= (int16_t)(0x88U)) goto L_08B5;
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCEF6U, 0x15D4U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xCEF6U, 0x15D0U)));
    data_seg = (uint16_t)(mem_rd16(0xCEF6U, 0x15D2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_08B5;
    acc = (uint16_t)(1U);
    goto L_08B7;
L_08B5:
    acc = (uint16_t)(0U);
L_08B7:
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_08DC;
    acc = common_dsy_send_packet(cur_val, flags_arg);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_08DC;
    acc = chan_ui_process_entry_reset();
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_08DC;
    acc = (uint16_t)(1U);
    goto L_08DE;
L_08DC:
    acc = (uint16_t)(0U);
L_08DE:
    (void)hi_word;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Update touchscreen/softkey menu field (start)
 * @address CEF6:08E4 (phys 0xCF844, 14 bytes)
 */
uint16_t chan_ui_update_touch_field_start(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = chan_ui_process_entry_reset();
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Update touchscreen/softkey menu field (stop)
 * @address CEF6:08F2 (phys 0xCF852, 46 bytes)
 */
uint16_t chan_ui_update_touch_field_stop(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;

    acc = chan_ui_handle_operation();
    acc = common_dsy_send_packet(acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_091A;
    acc = chan_ui_process_entry_reset();
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_091A;
    acc = (uint16_t)(1U);
    goto L_091C;
L_091A:
    acc = (uint16_t)(0U);
L_091C:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Handle menu softkey/panel action (init)
 * @address CEF6:0920 (phys 0xCF880, 293 bytes)
 */
uint16_t chan_ui_handle_menu_item_init(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCEF6U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x22U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(tmp_word) != (uint16_t)(0U)) goto L_0948;
L_0943:
    acc = (uint16_t)(0U);
    goto L_0A3F;
L_0948:
    if ((uint16_t)(tmp_word) == (uint16_t)(2U)) goto L_0951;
    goto L_0A3C;
L_0951:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = delay_menu_set_param(acc, stack_seg, acc, stack_seg);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(state_val));
    state_val = (uint16_t)(acc);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCEF6U, 0x15D4U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xCEF6U, 0x15D0U)));
    data_seg = (uint16_t)(mem_rd16(0xCEF6U, 0x15D2U));
    if (((mem_rd16(data_seg, dst_off)) & (0x100U)) == 0U) goto L_0988;
    acc = (uint16_t)(1U);
    goto L_098A;
L_0988:
    acc = (uint16_t)(0U);
L_098A:
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_09AC;
    acc = (uint16_t)(state_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCEF6U, 0x15D4U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xCEF6U, 0x15D0U)));
    data_seg = (uint16_t)(mem_rd16(0xCEF6U, 0x15D2U));
    if (((mem_rd16(data_seg, dst_off)) & (0x10U)) == 0U) goto L_09AC;
    goto L_0A3C;
L_09AC:
    acc = (uint16_t)(state_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCEF6U, 0x15D4U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xCEF6U, 0x15D0U)));
    data_seg = (uint16_t)(mem_rd16(0xCEF6U, 0x15D2U));
    if (((mem_rd16(data_seg, dst_off)) & (0x100U)) == 0U) goto L_09CB;
    acc = (uint16_t)(1U);
    goto L_09CD;
L_09CB:
    acc = (uint16_t)(0U);
L_09CD:
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_09D5;
    goto L_0943;
L_09D5:
    acc = (uint16_t)(state_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCEF6U, 0x15D4U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xCEF6U, 0x15D0U)));
    data_seg = (uint16_t)(mem_rd16(0xCEF6U, 0x15D2U));
    if (((mem_rd16(data_seg, dst_off)) & (8U)) != 0U) goto L_09F2;
    goto L_0943;
L_09F2:
    acc = (uint16_t)(state_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCEF6U, 0x15D4U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xCEF6U, 0x15D0U)));
    if (((mem_rd16(data_seg, dst_off)) & (0x100U)) == 0U) goto L_0A0C;
    acc = (uint16_t)(1U);
    goto L_0A0E;
L_0A0C:
    acc = (uint16_t)(0U);
L_0A0E:
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0A32;
    acc = (uint16_t)(state_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCEF6U, 0x15D4U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xCEF6U, 0x15D0U)));
    data_seg = (uint16_t)(mem_rd16(0xCEF6U, 0x15D2U));
    if (((mem_rd16(data_seg, dst_off)) & (0x20U)) == 0U) goto L_0A32;
    acc = (uint16_t)(1U);
    goto L_0A34;
L_0A32:
    acc = (uint16_t)(0U);
L_0A34:
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0A3C;
    goto L_0943;
L_0A3C:
    acc = (uint16_t)(1U);
L_0A3F:
    (void)hi_word;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Update touchscreen/softkey menu field (update)
 * @address CEF6:0A45 (phys 0xCF9A5, 62 bytes)
 */
uint16_t chan_ui_update_touch_field_update(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCEF6U;
    uint16_t cur_val = 0U;

    acc = chan_ui_handle_operation();
    cur_val = (uint16_t)(acc);
    base = (uint16_t)(mode_arg);
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    src_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15ACU));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15ACU + 2U));
    dst_off = (uint16_t)(mem_rd16(data_seg, src_off));
    SET_LO(count, 6U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xCEF6U, 0x15B4U)));
    data_seg = (uint16_t)(mem_rd16(0xCEF6U, 0x15B6U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(base));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(cur_val)) goto L_0A7B;
    acc = (uint16_t)(1U);
    goto L_0A7D;
L_0A7B:
    acc = (uint16_t)(0U);
L_0A7D:
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Handle menu softkey/panel action (reset)
 * @address CEF6:0A83 (phys 0xCF9E3, 80 bytes)
 */
uint16_t chan_ui_handle_menu_item_reset(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCEF6U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = delay_menu_set_param(acc, stack_seg, acc, stack_seg);
    acc = (uint16_t)(cur_val);
    state_val = (uint16_t)((uint16_t)(state_val) + (uint16_t)(acc));
    base = (uint16_t)(mode_arg);
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    src_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15ACU));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15ACU + 2U));
    dst_off = (uint16_t)(mem_rd16(data_seg, src_off));
    SET_LO(count, 6U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xCEF6U, 0x15B4U)));
    data_seg = (uint16_t)(mem_rd16(0xCEF6U, 0x15B6U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(base));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(state_val)) goto L_0ACB;
    acc = (uint16_t)(1U);
    goto L_0ACD;
L_0ACB:
    acc = (uint16_t)(0U);
L_0ACD:
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Update compact parameter/status word (setup)
 * @address CEF6:0AD3 (phys 0xCFA33, 28 bytes)
 */
uint16_t chan_ui_set_param_word_setup(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCEF6U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15ACU));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15ACU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(mode_arg)) goto L_0AE9;
    acc = (uint16_t)(1U);
    goto L_0AEB;
L_0AE9:
    acc = (uint16_t)(0U);
L_0AEB:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Process subsystem entry/record (close)
 * @address CEF6:0AEF (phys 0xCFA4F, 45 bytes)
 */
uint16_t chan_ui_process_entry_close(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCEF6U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15A4U));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15A4U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(1U)) goto L_0B11;
    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15A8U));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15A8U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((int16_t)(acc) <= (int16_t)(0xFFFFU)) goto L_0B16;
    if ((int16_t)(acc) >= (int16_t)(3U)) goto L_0B16;
L_0B11:
    acc = (uint16_t)(1U);
    goto L_0B18;
L_0B16:
    acc = (uint16_t)(0U);
L_0B18:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Update compact parameter/status word (config)
 * @address CEF6:0B1C (phys 0xCFA7C, 28 bytes)
 */
uint16_t chan_ui_set_param_word_config(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCEF6U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15A4U));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15A4U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(2U)) goto L_0B32;
    acc = (uint16_t)(1U);
    goto L_0B34;
L_0B32:
    acc = (uint16_t)(0U);
L_0B34:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Update compact parameter/status word (open)
 * @address CEF6:0B38 (phys 0xCFA98, 28 bytes)
 */
uint16_t chan_ui_set_param_word_open(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCEF6U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15A4U));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15A4U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(3U)) goto L_0B4E;
    acc = (uint16_t)(1U);
    goto L_0B50;
L_0B4E:
    acc = (uint16_t)(0U);
L_0B50:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Update compact parameter/status word (close)
 * @address CEF6:0B54 (phys 0xCFAB4, 28 bytes)
 */
uint16_t chan_ui_set_param_word_close(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCEF6U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15A4U));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15A4U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(4U)) goto L_0B6A;
    acc = (uint16_t)(1U);
    goto L_0B6C;
L_0B6A:
    acc = (uint16_t)(0U);
L_0B6C:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Update touchscreen/softkey menu field (refresh)
 * @address CEF6:0B70 (phys 0xCFAD0, 31 bytes)
 */
uint16_t chan_ui_update_touch_field_refresh(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = chan_ui_dispatch_state_setup(mode_arg);
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0B89;
    acc = (uint16_t)(1U);
    goto L_0B8B;
L_0B89:
    acc = (uint16_t)(0U);
L_0B8B:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Update compact parameter/status word (start)
 * @address CEF6:0B8F (phys 0xCFAEF, 30 bytes)
 */
uint16_t chan_ui_set_param_word_start(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCEF6U;
    uint16_t frame_bp = 0U;

    src_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15ACU));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15ACU + 2U));
    dst_off = (uint16_t)(mem_rd16(data_seg, src_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xCEF6U, 0x15CCU)));
    data_seg = (uint16_t)(mem_rd16(0xCEF6U, 0x15CEU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)frame_bp;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Read/return compact state flag or constant
 * @address CEF6:0BAD (phys 0xCFB0D, 12 bytes)
 */
uint16_t chan_ui_get_state_flag(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(2U);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Format display text (%^5d)
 * @address CEF6:0BB9 (phys 0xCFB19, 61 bytes)
 * @strings "%^5d"
 */
uint16_t chan_ui_format_display_text(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCEF6U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15ACU));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15ACU + 2U));
    acc = chan_ui_process_entry_setup(mem_rd16(data_seg, dst_off), mode_arg);
    acc = (uint16_t)(0x1656U);
    acc = sprintf_b(mem_rd16(0xCEF6U, 0x15D6U), mem_rd16(0xCEF6U, 0x15D8U), acc, 0xCEF6U, acc);
    acc = (uint16_t)(mem_rd16(0xCEF6U, 0x15D6U));
    hi_word = (uint16_t)(mem_rd16(0xCEF6U, 0x15D8U));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)hi_word;
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Format display/output text string
 * @address CEF6:0BF6 (phys 0xCFB56, 137 bytes)
 */
uint16_t chan_ui_format_label_text(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x20U);
    acc = trampoline_b1_aae8_0009(acc, acc, mode_arg, acc, stack_seg);
    if ((uint16_t)(mode_arg) != (uint16_t)(0U)) goto L_0C22;
    state_val = (uint16_t)(0x165BU);
    goto L_0C27;
L_0C22:
    state_val = (uint16_t)(0x1670U);
L_0C27:
    cur_val = (uint16_t)(0xCEF6U);
    if ((uint16_t)(tmp_word) == (uint16_t)(0U)) goto L_0C52;
    acc = (uint16_t)(0x1685U);
    acc = sprintf_b(mem_rd16(0xCEF6U, 0x15D6U), mem_rd16(0xCEF6U, 0x15D8U), acc, 0xCEF6U, state_val, cur_val, tmp_word);
    goto L_0C6F;
L_0C52:
    acc = (uint16_t)(0x1690U);
    acc = sprintf_b(mem_rd16(0xCEF6U, 0x15D6U), mem_rd16(0xCEF6U, 0x15D8U), acc, 0xCEF6U, state_val, cur_val);
L_0C6F:
    acc = (uint16_t)(mem_rd16(0xCEF6U, 0x15D6U));
    hi_word = (uint16_t)(mem_rd16(0xCEF6U, 0x15D8U));
    (void)hi_word;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Format display text (%^20s) (init)
 * @address CEF6:0C7F (phys 0xCFBDF, 285 bytes)
 * @strings "%^20s"
 */
uint16_t chan_ui_format_display_text_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCEF6U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    acc = (uint16_t)(mode_arg);
    if ((uint16_t)(acc) == (uint16_t)(0x69U)) goto L_0D0A;
    if ((uint16_t)(acc) == (uint16_t)(0x6AU)) goto L_0C9C;
    acc = fatal_panic_vector();
    goto L_0D79;
L_0C9C:
    acc = chan_ui_handle_operation();
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCEF6U, 0x15D4U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xCEF6U, 0x15D0U)));
    data_seg = (uint16_t)(mem_rd16(0xCEF6U, 0x15D2U));
    if (((mem_rd16(data_seg, dst_off)) & (0x100U)) == 0U) goto L_0D03;
    acc = chan_ui_handle_operation();
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCEF6U, 0x15D4U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xCEF6U, 0x15D0U)));
    data_seg = (uint16_t)(mem_rd16(0xCEF6U, 0x15D2U));
    if (((mem_rd16(data_seg, dst_off)) & (0x100U)) == 0U) goto L_0CF5;
    acc = chan_ui_handle_operation();
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCEF6U, 0x15D4U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xCEF6U, 0x15D0U)));
    data_seg = (uint16_t)(mem_rd16(0xCEF6U, 0x15D2U));
    if (((mem_rd16(data_seg, dst_off)) & (0x20U)) == 0U) goto L_0CF5;
    acc = (uint16_t)(1U);
    goto L_0CF7;
L_0CF5:
    acc = (uint16_t)(0U);
L_0CF7:
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0D03;
    state_val = (uint16_t)(0x1693U);
    goto L_0D76;
L_0D03:
    state_val = (uint16_t)(0x169FU);
    goto L_0D76;
L_0D0A:
    acc = chan_ui_handle_operation();
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCEF6U, 0x15D4U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xCEF6U, 0x15D0U)));
    data_seg = (uint16_t)(mem_rd16(0xCEF6U, 0x15D2U));
    if (((mem_rd16(data_seg, dst_off)) & (0x100U)) == 0U) goto L_0D71;
    acc = chan_ui_handle_operation();
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCEF6U, 0x15D4U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xCEF6U, 0x15D0U)));
    data_seg = (uint16_t)(mem_rd16(0xCEF6U, 0x15D2U));
    if (((mem_rd16(data_seg, dst_off)) & (0x100U)) == 0U) goto L_0D63;
    acc = chan_ui_handle_operation();
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCEF6U, 0x15D4U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xCEF6U, 0x15D0U)));
    data_seg = (uint16_t)(mem_rd16(0xCEF6U, 0x15D2U));
    if (((mem_rd16(data_seg, dst_off)) & (8U)) == 0U) goto L_0D63;
    acc = (uint16_t)(1U);
    goto L_0D65;
L_0D63:
    acc = (uint16_t)(0U);
L_0D65:
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0D71;
    state_val = (uint16_t)(0x16A6U);
    goto L_0D76;
L_0D71:
    state_val = (uint16_t)(0x16B0U);
L_0D76:
    cur_val = (uint16_t)(0xCEF6U);
L_0D79:
    acc = (uint16_t)(0x16B5U);
    acc = sprintf_b(mem_rd16(0xCEF6U, 0x15D6U), mem_rd16(0xCEF6U, 0x15D8U), acc, 0xCEF6U, state_val, cur_val);
    (void)hi_word;
    return acc;
}

/**
 * @brief Format selected channel banner string
 * @address CEF6:0D9C (phys 0xCFCFC, 93 bytes)
 * @strings "Selected Channel -- %s%-2d"
 */
uint16_t chan_ui_format_selected_channel(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = gpib_menu_set_param(acc, stack_seg, acc, stack_seg);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(tmp_word));
    acc = chan_id_to_group(acc);
    state_val = (uint16_t)(acc);
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(0x16BBU);
    acc = sprintf_b(mem_rd16(0xCEF6U, 0x15D6U), mem_rd16(0xCEF6U, 0x15D8U), acc, 0xCEF6U, mem_rd16(0xCEF6U, (uint16_t)(dst_off + 0x1600U)), mem_rd16(0xCEF6U, (uint16_t)(dst_off + 0x1602U)), tmp_word);
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: handle 'Selected Channel -- %s%-2d'
 * @address CEF6:0DF9 (phys 0xCFD59, 93 bytes)
 * @strings "Selected Channel -- %s%-2d"
 */
uint16_t chan_ui_selected_channel(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = delay_menu_set_param(acc, stack_seg, acc, stack_seg);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(tmp_word));
    acc = chan_id_to_group(acc);
    state_val = (uint16_t)(acc);
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(0x16DAU);
    acc = sprintf_b(mem_rd16(0xCEF6U, 0x15D6U), mem_rd16(0xCEF6U, 0x15D8U), acc, 0xCEF6U, mem_rd16(0xCEF6U, (uint16_t)(dst_off + 0x1600U)), mem_rd16(0xCEF6U, (uint16_t)(dst_off + 0x1602U)), tmp_word);
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: handle 'Off'
 * @address CEF6:0E56 (phys 0xCFDB6, 86 bytes)
 * @strings "Off", "Mode", "Divide By Two"
 */
uint16_t chan_ui_off(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2EU);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_0E80;
    acc = (uint16_t)(0x171CU);
    goto L_0E84;
L_0E80:
    acc = (uint16_t)(0x171FU);
L_0E84:
    acc = (uint16_t)(0x1717U);
    acc = (uint16_t)(0x1709U);
    acc = (uint16_t)(0x16F9U);
    acc = sprintf_b(mem_rd16(0xCEF6U, 0x15D6U), mem_rd16(0xCEF6U, 0x15D8U), acc, 0xCEF6U, acc, 0xCEF6U, acc, 0xCEF6U, acc, 0xCEF6U);
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Update touchscreen/softkey menu field (apply)
 * @address CEF6:0FAD (phys 0xCFF0D, 58 bytes)
 */
uint16_t chan_ui_update_touch_field_apply(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCEF6U;
    uint16_t frame_bp = 0U;

    base = (uint16_t)(mode_arg);
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    src_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15ACU));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15ACU + 2U));
    dst_off = (uint16_t)(mem_rd16(data_seg, src_off));
    SET_LO(count, 6U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xCEF6U, 0x15B4U)));
    data_seg = (uint16_t)(mem_rd16(0xCEF6U, 0x15B6U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(base));
    acc = chan_ui_handle_operation_init(mem_rd16(data_seg, dst_off));
    acc = chan_ui_update_touch_field_setup(flags_arg);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)frame_bp;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Update touchscreen/softkey menu field (commit)
 * @address CEF6:0FE7 (phys 0xCFF47, 55 bytes)
 */
uint16_t chan_ui_update_touch_field_commit(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCEF6U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15ACU));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15ACU + 2U));
    acc = chan_ui_process_entry_setup(mem_rd16(data_seg, dst_off), mode_arg);
    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15ACU));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15ACU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCEF6U, 0x15B0U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = chan_ui_update_touch_field(mem_rd16(0xCEF6U, (uint16_t)(dst_off + 0x15E4U)), acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)hi_word;
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Update compact parameter/status word (stop)
 * @address CEF6:101E (phys 0xCFF7E, 19 bytes)
 */
uint16_t chan_ui_set_param_word_stop(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCEF6U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15ACU));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15ACU + 2U));
    acc = (uint16_t)(mode_arg);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Format display text (%2d) (reset)
 * @address CEF6:1031 (phys 0xCFF91, 115 bytes)
 * @strings "%2d", "%1d"
 */
uint16_t chan_ui_format_display_text_reset(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCEF6U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15ACU));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15ACU + 2U));
    acc = chan_ui_process_entry_setup(mem_rd16(data_seg, dst_off), mode_arg);
    state_val = (uint16_t)(acc);
    tmp_word = (uint16_t)(7U);
    if ((int16_t)(state_val) <= (int16_t)(9U)) goto L_1060;
    acc = (uint16_t)(0x1723U);
    goto L_1067;
L_1060:
    acc = (uint16_t)(0x1727U);
L_1067:
    acc = sprintf_b(mem_rd16(0xCEF6U, 0x15D6U), mem_rd16(0xCEF6U, 0x15D8U), acc, 0xCEF6U, state_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = str_copy(acc, stack_seg, mem_rd16(0xCEF6U, 0x15D6U), mem_rd16(0xCEF6U, 0x15D8U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = expr_menu_process_entry_init(acc, stack_seg);
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Copy/measure string field
 * @address CEF6:10A4 (phys 0xD0004, 90 bytes)
 */
uint16_t chan_ui_copy_text_field(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCEF6U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15ACU));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15ACU + 2U));
    acc = (uint16_t)(mode_arg);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    tmp_word = (uint16_t)(6U);
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCEF6U, 0x15B0U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0xCEF6U, (uint16_t)(dst_off + 0x15E4U)));
    state_val = (uint16_t)(acc);
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = str_copy(acc, stack_seg, mem_rd16(0xCEF6U, (uint16_t)(dst_off + 0x1600U)), mem_rd16(0xCEF6U, (uint16_t)(dst_off + 0x1602U)));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = expr_menu_process_entry_init(acc, stack_seg);
    (void)hi_word;
    (void)state_val;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Update touchscreen/softkey menu field (sync)
 * @address CEF6:10FE (phys 0xD005E, 38 bytes)
 */
uint16_t chan_ui_update_touch_field_sync(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    state_val = (uint16_t)(0x34U);
    acc = (uint16_t)(mode_arg);
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: handle 'Terminate the selected channel and p'
 * @address CEF6:1124 (phys 0xD0084, 64 bytes)
 * @strings "Terminate the selected channel a", "Connect the calibrator output to"
 */
uint16_t chan_ui_terminate_the_selected(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCEF6U;
    uint16_t frame_bp = 0U;

    if ((uint16_t)(mode_arg) != (uint16_t)(0x6AU)) goto L_1135;
    acc = (uint16_t)(0x172BU);
    goto L_1145;
L_1135:
    if ((uint16_t)(mode_arg) != (uint16_t)(0x37U)) goto L_1141;
    acc = (uint16_t)(0x1769U);
    goto L_1145;
L_1141:
    acc = (uint16_t)(0x17BAU);
L_1145:
    acc = chan_ui_send_ipc_msg(acc, 0xCEF6U);
    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15A4U));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15A4U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15A8U));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15A8U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xFFFFU));
    frame_bp = (uint16_t)(0xCEF6U);
    dst_off = (uint16_t)(0xCEF6U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: handle 'Connect the calibrator output to the'
 * @address CEF6:1164 (phys 0xD00C4, 40 bytes)
 * @strings "Connect the calibrator output to"
 */
uint16_t chan_ui_connect_the_calibrator(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCEF6U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x180FU);
    acc = chan_ui_send_ipc_msg(acc, 0xCEF6U);
    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15A8U));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15A8U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(3U));
    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15A4U));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15A4U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(2U));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Update touchscreen/softkey menu field (flush)
 * @address CEF6:118C (phys 0xD00EC, 40 bytes)
 * @strings "Connect the calibrator output to"
 */
uint16_t chan_ui_update_touch_field_flush(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCEF6U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x1864U);
    acc = chan_ui_send_ipc_msg(acc, 0xCEF6U);
    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15A8U));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15A8U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(3U));
    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15A4U));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15A4U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(3U));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Update touchscreen/softkey menu field (clear)
 * @address CEF6:11B4 (phys 0xD0114, 40 bytes)
 * @strings "Connect the calibrator output to"
 */
uint16_t chan_ui_update_touch_field_clear(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCEF6U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x18B9U);
    acc = chan_ui_send_ipc_msg(acc, 0xCEF6U);
    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15A4U));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15A4U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(4U));
    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15A8U));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15A8U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xFFFFU));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Update touchscreen/softkey menu field (drain)
 * @address CEF6:11DC (phys 0xD013C, 56 bytes)
 */
uint16_t chan_ui_update_touch_field_drain(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    loop_idx = (uint16_t)(0x101U);
    acc = (uint16_t)(mode_arg);
    tmp_word = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = gpib_menu_set_param(acc, stack_seg, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)tmp_word;
    (void)loop_idx;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Update touchscreen/softkey menu field (read)
 * @address CEF6:1214 (phys 0xD0174, 229 bytes)
 */
uint16_t chan_ui_update_touch_field_read(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCEF6U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;

    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15A4U));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15A4U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(2U)) goto L_122D;
    if ((uint16_t)(acc) != (uint16_t)(3U)) goto L_1247;
L_122D:
    acc = chan_ui_dispatch_state_open(mode_arg, flags_arg, idx_arg, mode_arg);
    acc = (uint16_t)(1U);
    goto L_12F3;
L_1247:
    if ((uint16_t)(val_arg) != (uint16_t)(0xF1U)) goto L_128D;
    acc = chan_ui_handle_operation();
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCEF6U, 0x15D4U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xCEF6U, 0x15D0U)));
    data_seg = (uint16_t)(mem_rd16(0xCEF6U, 0x15D2U));
    if (((mem_rd16(data_seg, dst_off)) & (0x100U)) == 0U) goto L_128D;
    acc = chan_ui_handle_operation();
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCEF6U, 0x15D4U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xCEF6U, 0x15D0U)));
    data_seg = (uint16_t)(mem_rd16(0xCEF6U, 0x15D2U));
    if (((mem_rd16(data_seg, dst_off)) & (0x20U)) == 0U) goto L_128D;
    entry_off = (uint16_t)(0x166U);
    goto L_1293;
L_128D:
    acc = (uint16_t)(val_arg);
    entry_off = (uint16_t)(acc);
L_1293:
    if ((uint16_t)(val_arg) != (uint16_t)(0xF6U)) goto L_12B2;
    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15A4U));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15A4U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_12AD;
    loop_idx = (uint16_t)(0U);
    goto L_12B2;
L_12AD:
    loop_idx = (uint16_t)(1U);
L_12B2:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = gpib_menu_set_param(acc, stack_seg, acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15A8U));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15A8U + 2U));
    if ((int16_t)(mem_rd16(data_seg, dst_off)) < (int16_t)(0U)) goto L_12DC;
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((int16_t)(acc) > (int16_t)(2U)) goto L_12DC;
    tmp_word = (uint16_t)(0U);
    goto L_12E1;
L_12DC:
    tmp_word = (uint16_t)(1U);
L_12E1:
    acc = chan_ui_set_param_word_init();
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
L_12F3:
    (void)hi_word;
    (void)tmp_word;
    (void)loop_idx;
    (void)entry_off;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Update touchscreen/softkey menu field (write)
 * @address CEF6:12F9 (phys 0xD0259, 61 bytes)
 */
uint16_t chan_ui_update_touch_field_write(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;

    entry_off = (uint16_t)(0x103U);
    acc = (uint16_t)(mode_arg);
    tmp_word = (uint16_t)(acc);
    loop_idx = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = gpib_menu_set_param(acc, stack_seg, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)tmp_word;
    (void)loop_idx;
    (void)entry_off;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Update touchscreen/softkey menu field (load)
 * @address CEF6:1336 (phys 0xD0296, 61 bytes)
 */
uint16_t chan_ui_update_touch_field_load(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;

    entry_off = (uint16_t)(0x103U);
    acc = (uint16_t)(mode_arg);
    tmp_word = (uint16_t)(acc);
    loop_idx = (uint16_t)(1U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = gpib_menu_set_param(acc, stack_seg, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)tmp_word;
    (void)loop_idx;
    (void)entry_off;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Update touchscreen/softkey menu field (store)
 * @address CEF6:1373 (phys 0xD02D3, 44 bytes)
 */
uint16_t chan_ui_update_touch_field_store(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCEF6U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)(0x68U);
    acc = chan_ui_terminate_the_selected(cur_val);
    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15A8U));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15A8U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Update touchscreen/softkey menu field (fetch)
 * @address CEF6:139F (phys 0xD02FF, 56 bytes)
 */
uint16_t chan_ui_update_touch_field_fetch(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    loop_idx = (uint16_t)(0x138U);
    acc = (uint16_t)(mode_arg);
    tmp_word = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = gpib_menu_set_param(acc, stack_seg, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)tmp_word;
    (void)loop_idx;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Dispatch operation via switch jump table (open)
 * @address CEF6:13D7 (phys 0xD0337, 380 bytes)
 * @strings "Terminate the selected channel a", "Connect the calibrator output th", "Connect the calibrator output th"
 */
uint16_t chan_ui_dispatch_state_open(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCEF6U;
    uint16_t carry_bit = 0U;
    uint16_t cur_val = 0U;

    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15A4U));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15A4U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(4U)) goto L_1401;
    acc = (uint16_t)(0xF6U);
    acc = chan_ui_update_touch_field_read(mode_arg, flags_arg, idx_arg, acc);
    goto L_154D;
L_1401:
    acc = chan_ui_handle_operation();
    cur_val = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15A8U));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15A8U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) > (uint16_t)(4U)) goto L_1483;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 1U: goto L_1447;
        case 2U: goto L_144D;
        case 3U: goto L_1452;
        case 4U: goto L_145F;
        default: break;
    }
    mem_wr8(data_seg, src_off, (uint8_t)((uint8_t)(mem_rd8(data_seg, src_off)) - (uint8_t)(LO_BYTE(hi_word))));
    dst_off = (uint16_t)((uint16_t)(dst_off) + 1U);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x4DU) + carry_bit);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x52U) + carry_bit);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x5FU) + carry_bit);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x2EU) + carry_bit);
    dst_off = (uint16_t)(mem_rd16(data_seg, 0x15DEU));
    data_seg = mem_rd16(data_seg, (uint16_t)(0x15DEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
L_1434:
    acc = chan_ui_update_touch_field_read(mode_arg, flags_arg, idx_arg, val_arg);
    goto L_147C;
L_1447:
    acc = (uint16_t)(0xF1U);
L_144A:
    goto L_1434;
L_144D:
    acc = (uint16_t)(0xFEU);
    goto L_144A;
L_1452:
    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15DEU));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15DEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    acc = (uint16_t)(0U);
    goto L_1473;
L_145F:
    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15A4U));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15A4U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(2U)) goto L_1470;
    acc = (uint16_t)(1U);
    goto L_1473;
L_1470:
    acc = (uint16_t)(2U);
L_1473:
    acc = chan_ui_update_touch_field_fetch(acc);
L_147C:
    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15DEU));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15DEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
L_1483:
    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15DEU));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15DEU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_1496;
    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15A8U));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15A8U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(4U));
L_1496:
    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15A8U));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15A8U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    if ((uint16_t)(acc) <= (uint16_t)(4U)) goto L_14A8;
    goto L_152B;
L_14A8:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_14BB;
        case 1U: goto L_14DD;
        case 2U: goto L_14F6;
        case 3U: goto L_1513;
        case 4U: goto L_14F6;
        default: break;
    }
    base = (uint16_t)(0xDD14U);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xF6U) + carry_bit);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x13U) + carry_bit);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x14F6U) + carry_bit);
L_14BB:
    acc = (uint16_t)(0x6AU);
    acc = common_dsy_send_packet(cur_val, acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_1530;
    acc = (uint16_t)(0x190EU);
L_14D2:
    acc = chan_ui_send_ipc_msg(acc, 0xCEF6U);
    goto L_154D;
L_14DD:
    acc = (uint16_t)(0x37U);
    acc = common_dsy_send_packet(cur_val, acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_1530;
    acc = (uint16_t)(0x194CU);
    goto L_14D2;
L_14F6:
    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15DEU));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15DEU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_150C;
    acc = (uint16_t)(0x1C1U);
    acc = ui_fmt_process_entry(acc);
L_150C:
    acc = chan_ui_set_param_word_init();
    goto L_1530;
L_1513:
    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15A4U));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15A4U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(2U)) goto L_1525;
    acc = (uint16_t)(0x199DU);
    goto L_14D2;
L_1525:
    acc = (uint16_t)(0x1A07U);
    goto L_14D2;
L_152B:
    acc = fatal_panic_vector(0xCEF6U, 0xCEF6U);
L_1530:
    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15A8U));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15A8U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(3U)) goto L_1544;
    if ((uint16_t)(acc) == (uint16_t)(5U)) goto L_1544;
    goto L_1496;
L_1544:
    dst_off = (uint16_t)(mem_rd16(0xCEF6U, 0x15A8U));
    data_seg = mem_rd16(0xCEF6U, (uint16_t)(0x15A8U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xFFFFU));
L_154D:
    (void)base;
    return acc;
}

/**
 * @brief Gpib/delay/channel selector ui: Update touchscreen/softkey menu field (emit)
 * @address CEF6:1553 (phys 0xD04B3, 80 bytes)
 */
uint16_t chan_ui_update_touch_field_emit(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2EU);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_1580;
    cur_val = (uint16_t)(1U);
    goto L_1585;
L_1580:
    cur_val = (uint16_t)(0U);
L_1585:
    tmp_word = (uint16_t)(0x141U);
    acc = (uint16_t)(cur_val);
    state_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)state_val;
    (void)tmp_word;
    return acc;
}

/**
 * @brief Menu panel layout manager: Dispatch IPC/queue event via jump table
 * @address D09E:0000 (phys 0xD09E0, 1576 bytes)
 */
uint16_t panel_ui_dispatch_ipc_event(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xD09EU;
    uint16_t extra_seg = 0xD09EU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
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
    uint16_t res_code = 0U;
    uint16_t field_off = 0U;
    uint16_t field_seg = 0U;
    uint16_t byte_val = 0U;
    uint16_t next_idx = 0U;
    uint16_t delta_val = 0U;
    uint16_t bound_val = 0U;
    uint16_t chk_word = 0U;
    uint16_t slot_val = 0U;
    uint16_t item_val = 0U;
    uint16_t mode_val = 0U;
    uint16_t flag_bits = 0U;
    uint16_t mask_val = 0U;
    uint16_t row_val = 0U;
    uint16_t col_val = 0U;
    uint16_t len_val = 0U;
    uint16_t pos_val = 0U;
    uint16_t span_val = 0U;
    uint16_t step_val = 0U;
    uint16_t buf_off = 0U;
    uint16_t buf_seg = 0U;
    uint16_t ptr_off = 0U;
    uint16_t ptr_seg = 0U;
    uint16_t aux_word = 0U;
    uint16_t sub_val = 0U;
    uint16_t prev_val = 0U;
    uint16_t last_val = 0U;
    uint16_t head_val = 0U;
    uint16_t tail_val = 0U;
    uint16_t cnt_val = 0U;
    uint16_t sum_val = 0U;
    uint16_t hi_tmp = 0U;
    uint16_t lo_tmp = 0U;
    uint16_t cmp_val = 0U;
    uint16_t sel_val = 0U;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U))));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0021;
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x6U))));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0021;
    goto L_0622;
L_0021:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD09EU, 0x17F6U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD09EU, 0x17F2U)));
    data_seg = (uint16_t)(mem_rd16(0xD09EU, 0x17F4U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U))));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_004E;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    acc = dyn_panel_dispatch_ipc_event(acc);
L_004E:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU))));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0060;
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0xAU))));
L_0060:
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x12U)));
    data_seg = mem_rd16(extra_seg, (uint16_t)((uint16_t)(src_off + 0x12U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U))));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_007A;
    acc = touch_ui_dispatch_state(src_off, flags_arg);
L_007A:
    dst_off = (uint16_t)(mem_rd16(0xD09EU, 0x17F8U));
    data_seg = mem_rd16(0xD09EU, (uint16_t)(0x17F8U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    ptr_seg = (uint16_t)(acc);
    ptr_off = (uint16_t)(0xF004U);
    buf_seg = (uint16_t)(0x18U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&ptr_seg);
    acc = (uint16_t)(0xF00CU);
    acc = ipc_send_msg(acc, acc, stack_seg, acc, acc);
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x12U)));
    data_seg = mem_rd16(extra_seg, (uint16_t)((uint16_t)(src_off + 0x12U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(4U)) goto L_00C6;
    goto L_0214;
L_00C6:
    acc = (uint16_t)(val_arg);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x14U), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x12U)));
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(0xD09EU, 0x17FCU)); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    delta_val = (uint16_t)(acc);
    if ((int16_t)(acc) <= (int16_t)(val_arg)) goto L_00E4;
    delta_val = (uint16_t)(0U);
    goto L_00ED;
L_00E4:
    acc = (uint16_t)(val_arg);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(delta_val));
    delta_val = (uint16_t)(acc);
L_00ED:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(delta_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x12U))));
    if ((int16_t)(acc) <= (int16_t)(0xBU)) goto L_0104;
    acc = (uint16_t)(0xBU);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x12U))));
    delta_val = (uint16_t)(acc);
L_0104:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(0x12U);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U))));
    bound_val = (uint16_t)(acc);
    acc = (uint16_t)(delta_val);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU))));
    byte_val = (uint16_t)(acc);
    acc = (uint16_t)(bound_val);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU))));
    next_idx = (uint16_t)(acc);
    acc = (uint16_t)(delta_val);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xAU), (uint16_t)(acc));
    acc = (uint16_t)(bound_val);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(acc));
    mode_val = (uint16_t)(0x80U);
    acc = (uint16_t)(delta_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD09EU, 0x17FEU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    chk_word = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x12U)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD09EU, 0x17FEU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(chk_word));
    item_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U)));
    SET_LO(count, 5U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mode_val));
    slot_val = (uint16_t)(acc);
    if ((int16_t)(slot_val) <= (int16_t)(0x2BFU)) goto L_0165;
    slot_val = (uint16_t)(0x2BFU);
L_0165:
    acc = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(bound_val));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x12U)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(delta_val));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(4U);
    acc = touch_grid_bind_region(acc, mem_rd16(0xD09EU, 0x1800U), mem_rd16(0xD09EU, 0x1802U), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), acc, delta_val, bound_val, acc, acc, acc, acc, acc, acc);
    if ((uint16_t)(byte_val) != (uint16_t)(0U)) goto L_01AC;
    if ((uint16_t)(next_idx) == (uint16_t)(0U)) goto L_01C3;
L_01AC:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = panel_ui_dispatch_state(mem_rd16(data_seg, (uint16_t)(dst_off + 0x22U)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x24U)), byte_val, next_idx);
L_01C3:
    dst_off = (uint16_t)(mem_rd16(0xD09EU, 0x17F8U));
    data_seg = mem_rd16(0xD09EU, (uint16_t)(0x17F8U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    buf_off = (uint16_t)(acc);
    step_val = (uint16_t)(0xF004U);
    span_val = (uint16_t)(0xBU);
    pos_val = (uint16_t)(8U);
    len_val = (uint16_t)(0U);
    acc = (uint16_t)(chk_word);
    col_val = (uint16_t)(acc);
    acc = (uint16_t)(mode_val);
    row_val = (uint16_t)(acc);
    acc = (uint16_t)(item_val);
    mask_val = (uint16_t)(acc);
    acc = (uint16_t)(slot_val);
    flag_bits = (uint16_t)(acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x14U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&buf_off);
    acc = (uint16_t)(0xF00CU);
    acc = ipc_send_msg(acc, acc, stack_seg, acc, acc);
    goto L_0254;
L_0214:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(5U)) goto L_0254;
    acc = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0xD09EU, 0x1804U));
    data_seg = mem_rd16(0xD09EU, (uint16_t)(0x1804U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x42U)));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x40U)));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    acc = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(5U);
    acc = touch_grid_bind_region(acc, mem_rd16(0xD09EU, 0x1800U), mem_rd16(0xD09EU, 0x1802U), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), acc, acc, acc, acc, acc, acc, acc, acc, acc);
L_0254:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    src_off = (uint16_t)(mem_rd16(data_seg, dst_off));
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(mem_rd16(0xD09EU, 0x1808U)));
    extra_seg = (uint16_t)(mem_rd16(0xD09EU, 0x180AU));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x22U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x24U)));
L_0271:
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(hi_word));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_027E;
    goto L_0539;
L_027E:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    if ((uint16_t)(acc) <= (uint16_t)(4U)) goto L_028D;
    goto L_052E;
L_028D:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 1U: goto L_0383;
        case 2U: goto L_041D;
        case 3U: goto L_0483;
        case 4U: goto L_04DF;
        default: break;
    }
    SET_LO(acc, mem_rd8(data_seg, 0x8302U));
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(mem_rd16(data_seg, dst_off)));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x83U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xDFU));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x8BU));
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    carry_bit = 0U;
    hi_word = (uint16_t)(tmp_word);
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x12U)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U))));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_02BE;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)(1U));
    goto L_02D4;
L_02BE:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x12U))), mem_rd16(data_seg, (uint16_t)(dst_off + 0x44U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)(acc));
L_02D4:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U))) != (uint16_t)(0U)) goto L_031F;
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0xEU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x48U), (uint16_t)(acc));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x48U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4AU), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x48U)));
    if ((int16_t)(acc) >= (int16_t)(0xC8U)) goto L_02FC;
    goto L_052E;
L_02FC:
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x46U)));
    if ((uint16_t)(acc) != (uint16_t)(5U)) goto L_030D;
L_0304:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU))) + 1U));
    goto L_052E;
L_030D:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U)));
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
L_0316:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU))) + (uint16_t)(acc)));
    goto L_052E;
L_031F:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x18U)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1AU))));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0331;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1CU), (uint16_t)(1U));
    goto L_0347;
L_0331:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x18U))), mem_rd16(data_seg, (uint16_t)(dst_off + 0x44U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1CU), (uint16_t)(acc));
L_0347:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1EU)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x20U))));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0359;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x22U), (uint16_t)(1U));
    goto L_036F;
L_0359:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x1EU))), mem_rd16(data_seg, (uint16_t)(dst_off + 0x44U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x22U), (uint16_t)(acc));
L_036F:
    acc = panel_ui_dispatch_ipc_event_init(state_val, cur_val, loop_idx);
    goto L_052B;
L_0383:
    acc = (uint16_t)(loop_idx);
    hi_word = (uint16_t)(tmp_word);
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU)));
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x26U))); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    field_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U)));
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x28U))); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    field_seg = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x12U)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U))));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_03BA;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)(1U));
    goto L_03D0;
L_03BA:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x12U))), mem_rd16(data_seg, (uint16_t)(dst_off + 0x48U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)(acc));
L_03D0:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U))) != (uint16_t)(0U)) goto L_0409;
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0xEU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x32U), (uint16_t)(acc));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x32U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x34U), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x32U)));
    if ((int16_t)(acc) >= (int16_t)(0xC8U)) goto L_03F8;
    goto L_052E;
L_03F8:
    src_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    acc = (uint16_t)(field_seg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(field_off); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(src_off); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    goto L_0316;
L_0409:
    acc = panel_ui_copy_text_field(state_val, cur_val, entry_seg);
    goto L_052B;
L_041D:
    acc = (uint16_t)(loop_idx);
    hi_word = (uint16_t)(tmp_word);
    work_word = (uint16_t)(acc);
    saved_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x10U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x10U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU))));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_043B;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(1U));
    goto L_0451;
L_043B:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x10U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x10U) + 2U));
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x10U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x10U) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x8U))), mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x10U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x10U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(acc));
L_0451:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x10U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x10U) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU))) != (uint16_t)(0U)) goto L_046F;
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0xEU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1AU), (uint16_t)(acc));
L_0464:
    if ((int16_t)(acc) >= (int16_t)(0xC8U)) goto L_046C;
    goto L_052E;
L_046C:
    goto L_0304;
L_046F:
    acc = panel_ui_send_ipc_msg(state_val, cur_val);
    goto L_052B;
L_0483:
    acc = (uint16_t)(loop_idx);
    hi_word = (uint16_t)(tmp_word);
    retry_cnt = (uint16_t)(acc);
    match_flag = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x14U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x14U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU))));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_04A1;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(1U));
    goto L_04B7;
L_04A1:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x14U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x14U) + 2U));
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x14U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x14U) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x8U))), mem_rd16(data_seg, (uint16_t)(dst_off + 0x18U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x14U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x14U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(acc));
L_04B7:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x14U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x14U) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU))) != (uint16_t)(0U)) goto L_04CC;
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0xEU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1CU), (uint16_t)(acc));
    goto L_0464;
L_04CC:
    acc = panel_ui_dispatch_ipc_event_reset(state_val, cur_val);
    goto L_052B;
L_04DF:
    acc = (uint16_t)(loop_idx);
    hi_word = (uint16_t)(tmp_word);
    res_code = (uint16_t)(acc);
    active_id = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x18U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x18U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U))));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_04FD;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xAU), (uint16_t)(1U));
    goto L_0513;
L_04FD:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x18U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x18U) + 2U));
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x18U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x18U) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x6U))), mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x18U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x18U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xAU), (uint16_t)(acc));
L_0513:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x18U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x18U) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU))) == (uint16_t)(0U)) goto L_052E;
    acc = panel_ui_send_ipc_msg_init(state_val, cur_val);
L_052B:
L_052E:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    goto L_0271;
L_0539:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(4U)) goto L_05A1;
    dst_off = (uint16_t)(mem_rd16(0xD09EU, 0x17F8U));
    data_seg = mem_rd16(0xD09EU, (uint16_t)(0x17F8U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    sel_val = (uint16_t)(acc);
    cmp_val = (uint16_t)(0xF004U);
    lo_tmp = (uint16_t)(0x1CU);
    hi_tmp = (uint16_t)(8U);
    sum_val = (uint16_t)(0U);
    acc = (uint16_t)(chk_word);
    cnt_val = (uint16_t)(acc);
    acc = (uint16_t)(mode_val);
    tail_val = (uint16_t)(acc);
    acc = (uint16_t)(item_val);
    head_val = (uint16_t)(acc);
    acc = (uint16_t)(slot_val);
    last_val = (uint16_t)(acc);
    prev_val = (uint16_t)(0xAU);
    sub_val = (uint16_t)(0U);
    aux_word = (uint16_t)(0xEU);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x18U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&sel_val);
    acc = (uint16_t)(0xF00CU);
    acc = ipc_send_msg(acc, acc, stack_seg, acc, acc);
L_05A1:
    buf_seg = (uint16_t)(6U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&ptr_seg);
    acc = (uint16_t)(0xF00CU);
    acc = ipc_send_msg(acc, acc, stack_seg, acc, acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD09EU, 0x17F6U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD09EU, 0x17F2U)));
    data_seg = (uint16_t)(mem_rd16(0xD09EU, 0x17F4U));
    acc = (uint16_t)(mode_arg);
    hi_word = (uint16_t)(flags_arg);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD09EU, 0x17F6U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD09EU, 0x17F2U)));
    data_seg = (uint16_t)(mem_rd16(0xD09EU, 0x17F4U));
    acc = (uint16_t)(idx_arg);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD09EU, 0x180CU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD09EU, 0x1804U)));
    data_seg = (uint16_t)(mem_rd16(0xD09EU, 0x1806U));
    src_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)));
    extra_seg = mem_rd16(data_seg, (uint16_t)((uint16_t)(dst_off + 0x8U) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x3U)));
    /* cwde  */
    mem_wr16(extra_seg, src_off, (uint16_t)(acc));
L_0622:
    (void)carry_bit;
    (void)entry_off;
    (void)saved_val;
    (void)work_word;
    (void)match_flag;
    (void)retry_cnt;
    (void)active_id;
    (void)res_code;
    (void)flag_bits;
    (void)mask_val;
    (void)row_val;
    (void)col_val;
    (void)len_val;
    (void)pos_val;
    (void)span_val;
    (void)step_val;
    (void)buf_seg;
    (void)ptr_off;
    (void)aux_word;
    (void)sub_val;
    (void)prev_val;
    (void)last_val;
    (void)head_val;
    (void)tail_val;
    (void)cnt_val;
    (void)sum_val;
    (void)hi_tmp;
    (void)lo_tmp;
    (void)cmp_val;
    return acc;
}

/**
 * @brief Menu panel layout manager: Dispatch IPC/queue event via jump table (init)
 * @address D09E:0628 (phys 0xD1008, 1367 bytes)
 */
uint16_t panel_ui_dispatch_ipc_event_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xD09EU;
    uint16_t extra_seg = 0xD09EU;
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
    uint16_t field_off = 0U;
    uint16_t field_seg = 0U;
    uint16_t byte_val = 0U;
    uint16_t next_idx = 0U;
    uint16_t delta_val = 0U;
    uint16_t bound_val = 0U;
    uint16_t chk_word = 0U;
    uint16_t slot_val = 0U;
    uint16_t item_val = 0U;
    uint16_t mode_val = 0U;
    uint16_t flag_bits = 0U;
    uint16_t mask_val = 0U;
    uint16_t row_val = 0U;
    uint16_t col_val = 0U;
    uint16_t len_val = 0U;
    uint16_t pos_val = 0U;
    uint16_t span_val = 0U;
    uint16_t step_val = 0U;
    uint16_t buf_off = 0U;
    uint16_t buf_seg = 0U;
    uint16_t ptr_off = 0U;
    uint16_t ptr_seg = 0U;
    uint16_t aux_word = 0U;
    uint16_t sub_val = 0U;
    (void)mode_arg;

    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD09EU, 0x180EU)));
    data_seg = (uint16_t)(mem_rd16(0xD09EU, 0x1810U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    tmp_word = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0675;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x22U)));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0668;
    acc = common_rom_f5f3_0a17_fn(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
L_0662:
    goto L_0AA3;
L_0668:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = common_rom_f5f3_0ab2_fn(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    goto L_0662;
L_0675:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x26U)));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_068E;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    loop_idx = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2AU)));
    entry_off = (uint16_t)(acc);
    goto L_06EA;
L_068E:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1CU))) != (uint16_t)(0U)) goto L_06A3;
    entry_off = (uint16_t)(2U);
    loop_idx = (uint16_t)(6U);
    goto L_06EA;
L_06A3:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x22U))) != (uint16_t)(0U)) goto L_06E0;
    dst_off = (uint16_t)(mem_rd16(0xD09EU, 0x1812U));
    data_seg = mem_rd16(0xD09EU, (uint16_t)(0x1812U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_06D4;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(2U)) goto L_06D4;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    if ((int16_t)(acc) >= (int16_t)(0x14U)) goto L_06D4;
    loop_idx = (uint16_t)(0xEU);
    goto L_06D9;
L_06D4:
    loop_idx = (uint16_t)(0xAU);
L_06D9:
    entry_off = (uint16_t)(6U);
    goto L_06EA;
L_06E0:
    entry_off = (uint16_t)(0xAU);
    loop_idx = (uint16_t)(0xEU);
L_06EA:
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0xEU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x48U), (uint16_t)(acc));
    if ((int16_t)(acc) >= (int16_t)(0xC8U)) goto L_0705;
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x48U)));
    goto L_070C;
L_0705:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x48U)));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
L_070C:
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4AU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x46U)));
    if ((uint16_t)(acc) == (uint16_t)(5U)) goto L_071D;
    goto L_07DD;
L_071D:
    dst_off = (uint16_t)(mem_rd16(0xD09EU, 0x17F8U));
    data_seg = mem_rd16(0xD09EU, (uint16_t)(0x17F8U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    slot_val = (uint16_t)(acc);
    chk_word = (uint16_t)(0xF004U);
    bound_val = (uint16_t)(0xFU);
    acc = (uint16_t)(tmp_word);
    delta_val = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x48U)));
    if ((int16_t)(acc) < (int16_t)(0xC8U)) goto L_0745;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4AU), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4AU))) + 1U));
L_0745:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4AU)));
    next_idx = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4EU)));
    retry_cnt = (uint16_t)(acc);
    active_id = (uint16_t)(0U);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x50U)));
    byte_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x52U)));
    field_seg = (uint16_t)(acc);
    acc = (uint16_t)(loop_idx);
    field_off = (uint16_t)(acc);
    acc = (uint16_t)(entry_off);
    res_code = (uint16_t)(acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x16U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&slot_val);
    acc = (uint16_t)(0xF00CU);
    acc = ipc_send_msg(acc, acc, stack_seg, acc, acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x50U)));
    mode_val = (uint16_t)(acc);
    src_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4EU)));
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(mem_rd16(0xD09EU, 0x1816U)));
    extra_seg = (uint16_t)(mem_rd16(0xD09EU, 0x1818U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x52U)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, src_off)));
    flag_bits = (uint16_t)(acc);
    if ((uint16_t)(flag_bits) != (uint16_t)(0x2C0U)) goto L_07B7;
    flag_bits = (uint16_t)((uint16_t)(flag_bits) - 1U);
L_07B7:
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    dst_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_off + 0x4EU)));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD09EU, 0x1816U)));
    data_seg = (uint16_t)(mem_rd16(0xD09EU, 0x1818U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mode_val));
    mask_val = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x52U)));
    goto L_0904;
L_07DD:
    dst_off = (uint16_t)(mem_rd16(0xD09EU, 0x181AU));
    data_seg = mem_rd16(0xD09EU, (uint16_t)(0x181AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x46U)));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    if ((uint16_t)(acc) > (uint16_t)(3U)) goto L_084E;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 1U: goto L_082D;
        case 2U: goto L_082D;
        case 3U: goto L_0838;
        default: break;
    }
    count = (uint16_t)((uint16_t)(count) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off))));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0x2D08U));
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) | (uint8_t)(HI_BYTE(base))));
    mem_wr8(data_seg, (uint16_t)(base + src_off + 0x1U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off + 0x1U))) | (uint8_t)(HI_BYTE(base))));
    dst_off = (uint16_t)(mem_rd16(0xD09EU, 0x181EU));
    data_seg = mem_rd16(0xD09EU, (uint16_t)(0x181EU + 2U));
    acc = common_rom_fbd8_0891_fn(mem_rd16(data_seg, dst_off), acc);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(0xD09EU, 0x181AU));
    data_seg = mem_rd16(0xD09EU, (uint16_t)(0x181AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    goto L_084E;
L_082D:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4EU)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x50U)));
    goto L_0848;
L_0838:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x4EU))), mem_rd16(data_seg, (uint16_t)(dst_off + 0x44U)));
L_0848:
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
L_084E:
    acc = (uint16_t)(flags_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x4CU));
    acc = (uint16_t)(flags_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x4AU));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U)));
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD09EU, 0x1822U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD09EU, 0x1822U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = panel_ui_send_ipc_msg_reset(state_val, cur_val, acc, acc, acc, acc, loop_idx, entry_off, mem_rd16(data_seg, (uint16_t)(dst_off + 0x26U)), tmp_word, mem_rd16(data_seg, (uint16_t)(dst_off + 0x48U)), acc, idx_arg, acc);
    dst_off = (uint16_t)(mem_rd16(0xD09EU, 0x181AU));
    data_seg = mem_rd16(0xD09EU, (uint16_t)(0x181AU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_08BA;
    acc = common_ui_draw_field(state_val, cur_val);
L_08BA:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD09EU, 0x17FEU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    mode_val = (uint16_t)(acc);
    src_off = (uint16_t)(flags_arg);
    dst_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_off + 0xCU)));
    SET_LO(count, 5U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)(0x2C0U);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(dst_off));
    flag_bits = (uint16_t)(acc);
    if ((uint16_t)(flag_bits) != (uint16_t)(0x2C0U)) goto L_08E4;
    flag_bits = (uint16_t)((uint16_t)(flag_bits) - 1U);
L_08E4:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD09EU, 0x17FEU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mode_val));
    mask_val = (uint16_t)(acc);
    src_off = (uint16_t)(flags_arg);
    dst_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_off + 0x10U)));
    SET_LO(count, 5U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)(flag_bits);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(dst_off));
L_0904:
    row_val = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x48U)));
    if ((int16_t)(acc) < (int16_t)(0xC8U)) goto L_0923;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4AU)));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(acc));
    col_val = (uint16_t)(1U);
    goto L_0928;
L_0923:
    col_val = (uint16_t)(0U);
L_0928:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2CU)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2EU))));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0936;
    goto L_0AA3;
L_0936:
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x2CU))), mem_rd16(data_seg, (uint16_t)(dst_off + 0x44U)));
    item_val = (uint16_t)(acc);
    if ((uint16_t)(item_val) != (uint16_t)(0U)) goto L_09B8;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x34U)));
    if ((uint16_t)(acc) != (uint16_t)(0xFFFFU)) goto L_095A;
    goto L_0AA3;
L_095A:
    dst_off = (uint16_t)(mem_rd16(0xD09EU, 0x17F8U));
    data_seg = mem_rd16(0xD09EU, (uint16_t)(0x17F8U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    aux_word = (uint16_t)(acc);
    ptr_seg = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x34U)));
    ptr_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x30U)));
    buf_seg = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x32U)));
    buf_off = (uint16_t)(acc);
    acc = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(0xD09EU, 0x1824U));
    data_seg = mem_rd16(0xD09EU, (uint16_t)(0x1824U + 2U));
    acc = vrtx_qaccept_or_pend(mem_rd16(data_seg, dst_off), acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&sub_val);
    acc = common_rom_fad2_0051_fn(acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(0xD09EU, 0x1824U));
    data_seg = mem_rd16(0xD09EU, (uint16_t)(0x1824U + 2U));
    acc = vrtx_qsignal(mem_rd16(data_seg, dst_off));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x34U), (uint16_t)(0xFFFFU));
    goto L_0AA3;
L_09B8:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x34U)));
    if ((uint16_t)(acc) != (uint16_t)(item_val)) goto L_09C6;
    goto L_0AA3;
L_09C6:
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) goto L_0A1E;
    dst_off = (uint16_t)(mem_rd16(0xD09EU, 0x17F8U));
    data_seg = mem_rd16(0xD09EU, (uint16_t)(0x17F8U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    aux_word = (uint16_t)(acc);
    ptr_seg = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x34U)));
    ptr_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x30U)));
    buf_seg = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x32U)));
    buf_off = (uint16_t)(acc);
    acc = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(0xD09EU, 0x1824U));
    data_seg = mem_rd16(0xD09EU, (uint16_t)(0x1824U + 2U));
    acc = vrtx_qaccept_or_pend(mem_rd16(data_seg, dst_off), acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&sub_val);
    acc = common_rom_fad2_0051_fn(acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(0xD09EU, 0x1824U));
    data_seg = mem_rd16(0xD09EU, (uint16_t)(0x1824U + 2U));
    acc = vrtx_qsignal(mem_rd16(data_seg, dst_off));
L_0A1E:
    dst_off = (uint16_t)(mem_rd16(0xD09EU, 0x17F8U));
    data_seg = mem_rd16(0xD09EU, (uint16_t)(0x17F8U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    aux_word = (uint16_t)(acc);
    ptr_seg = (uint16_t)(0U);
    acc = (uint16_t)(item_val);
    ptr_off = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x30U)));
    buf_seg = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x32U)));
    buf_off = (uint16_t)(acc);
    step_val = (uint16_t)(8U);
    span_val = (uint16_t)(0U);
    acc = (uint16_t)(tmp_word);
    len_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x48U)));
    if ((int16_t)(acc) >= (int16_t)(0xC8U)) goto L_0A62;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU)));
    goto L_0A68;
L_0A62:
    acc = (uint16_t)(item_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x3E8U));
L_0A68:
    pos_val = (uint16_t)(acc);
    acc = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(0xD09EU, 0x1824U));
    data_seg = mem_rd16(0xD09EU, (uint16_t)(0x1824U + 2U));
    acc = vrtx_qaccept_or_pend(mem_rd16(data_seg, dst_off), acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&sub_val);
    acc = common_rom_fad2_0051_fn(acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(0xD09EU, 0x1824U));
    data_seg = mem_rd16(0xD09EU, (uint16_t)(0x1824U + 2U));
    acc = vrtx_qsignal(mem_rd16(data_seg, dst_off));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(item_val);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x34U), (uint16_t)(acc));
L_0AA3:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    entry_seg = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    saved_val = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(4U)) goto L_0ACE;
    acc = (uint16_t)(entry_seg);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU))));
    entry_seg = (uint16_t)(acc);
    acc = (uint16_t)(saved_val);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU))));
    saved_val = (uint16_t)(acc);
L_0ACE:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(entry_seg));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    work_word = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(saved_val));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    match_flag = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1CU)));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0B24;
    acc = (uint16_t)(flags_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x36U));
L_0B15:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = touch_grid_bind_region(mem_rd16(data_seg, dst_off), acc, idx_arg, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x44U)), entry_seg, saved_val, work_word, match_flag, mode_val, flag_bits, mask_val, row_val);
    goto L_0B79;
L_0B24:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(4U)) goto L_0B33;
    if ((uint16_t)(acc) != (uint16_t)(5U)) goto L_0B60;
L_0B33:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    goto L_0B15;
L_0B60:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = touch_grid_clear_region(mem_rd16(data_seg, dst_off), entry_seg, saved_val, work_word, match_flag);
L_0B79:
    (void)retry_cnt;
    (void)active_id;
    (void)res_code;
    (void)field_off;
    (void)field_seg;
    (void)byte_val;
    (void)next_idx;
    (void)delta_val;
    (void)bound_val;
    (void)chk_word;
    (void)col_val;
    (void)len_val;
    (void)pos_val;
    (void)span_val;
    (void)step_val;
    (void)buf_off;
    (void)buf_seg;
    (void)ptr_off;
    (void)ptr_seg;
    (void)aux_word;
    return acc;
}

/**
 * @brief Menu panel layout manager: Copy/measure string field
 * @address D09E:0B7F (phys 0xD155F, 1428 bytes)
 */
uint16_t panel_ui_copy_text_field(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xD09EU;
    uint16_t extra_seg = 0xD09EU;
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
    uint16_t field_off = 0U;
    uint16_t field_seg = 0U;
    uint16_t byte_val = 0U;
    uint16_t next_idx = 0U;
    uint16_t delta_val = 0U;
    uint16_t bound_val = 0U;
    uint16_t chk_word = 0U;
    uint16_t slot_val = 0U;
    uint16_t item_val = 0U;
    uint16_t mode_val = 0U;
    uint16_t flag_bits = 0U;
    uint16_t mask_val = 0U;
    uint16_t row_val = 0U;
    uint16_t col_val = 0U;
    uint16_t len_val = 0U;
    uint16_t pos_val = 0U;
    uint16_t span_val = 0U;
    uint16_t step_val = 0U;
    uint16_t buf_off = 0U;
    uint16_t buf_seg = 0U;
    uint16_t ptr_off = 0U;
    uint16_t ptr_seg = 0U;
    uint16_t aux_word = 0U;
    uint16_t sub_val = 0U;
    uint16_t prev_val = 0U;
    (void)mode_arg;

    span_val = (uint16_t)(0x1828U);
    pos_val = (uint16_t)(0xD09EU);
    buf_off = (uint16_t)(0x182EU);
    step_val = (uint16_t)(0xD09EU);
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU)));
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x26U))); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    saved_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U)));
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x28U))); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    res_code = (uint16_t)(acc);
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD09EU, 0x180EU)));
    data_seg = (uint16_t)(mem_rd16(0xD09EU, 0x1810U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    col_val = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0xEU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x32U), (uint16_t)(acc));
    if ((int16_t)(acc) >= (int16_t)(0xC8U)) goto L_0BE2;
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x32U)));
    goto L_0BE9;
L_0BE2:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x32U)));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
L_0BE9:
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x34U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x2AU))), mem_rd16(data_seg, (uint16_t)(dst_off + 0x48U)));
    item_val = (uint16_t)(acc);
    acc = (uint16_t)(saved_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(res_code); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    if ((int16_t)(acc) < (int16_t)(item_val)) goto L_0C1F;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4AU), (uint16_t)(0U));
    acc = (uint16_t)(item_val);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4CU), (uint16_t)(acc));
    flag_bits = (uint16_t)(0U);
    goto L_0C5B;
L_0C1F:
    acc = (uint16_t)(res_code);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(saved_val); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4CU), (uint16_t)(acc));
    flag_bits = (uint16_t)(1U);
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4AU))) >= (int16_t)(0U)) goto L_0C3F;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4AU), (uint16_t)(0U));
    goto L_0C5B;
L_0C3F:
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(item_val);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4AU))));
    if ((int16_t)(acc) >= (int16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x4CU)))) goto L_0C5B;
    acc = (uint16_t)(item_val);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x4CU))));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4AU), (uint16_t)(acc));
L_0C5B:
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x26U)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x28U))); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD09EU, 0x17F6U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    mode_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD09EU, 0x1822U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    match_flag = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x26U)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD09EU, 0x1822U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    retry_cnt = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x26U)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(saved_val); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD09EU, 0x1822U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(match_flag));
    active_id = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    field_seg = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    byte_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(res_code); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(field_seg));
    next_idx = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4AU)));
    len_val = (uint16_t)(acc);
    prev_val = (uint16_t)(0U);
    acc = (uint16_t)(field_seg);
    field_off = (uint16_t)(acc);
L_0CC6:
    acc = (uint16_t)(field_off);
    if ((int16_t)(acc) < (int16_t)(next_idx)) goto L_0CD1;
    goto L_10F8;
L_0CD1:
    acc = (uint16_t)(match_flag);
    work_word = (uint16_t)(acc);
L_0CD7:
    acc = (uint16_t)(work_word);
    if ((int16_t)(acc) < (int16_t)(active_id)) goto L_0CE2;
    goto L_10EF;
L_0CE2:
    if ((uint16_t)(flag_bits) == (uint16_t)(0U)) goto L_0D23;
    dst_off = (uint16_t)(retry_cnt);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(active_id);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(dst_off));
    if ((int16_t)(acc) > (int16_t)(work_word)) goto L_0D23;
    if ((uint16_t)(saved_val) == (uint16_t)(1U)) goto L_0D08;
    acc = (uint16_t)(next_idx);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(byte_val));
    if ((int16_t)(acc) > (int16_t)(field_off)) goto L_0D23;
L_0D08:
    if ((uint16_t)(saved_val) == (uint16_t)(1U)) goto L_0D11;
    goto L_0E0B;
L_0D11:
    dst_off = (uint16_t)(byte_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(next_idx);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(dst_off));
    if ((int16_t)(acc) > (int16_t)(field_off)) goto L_0D23;
    goto L_0E0B;
L_0D23:
    acc = (uint16_t)(len_val);
    if ((int16_t)(acc) < (int16_t)(item_val)) goto L_0D2E;
    goto L_0DD1;
L_0D2E:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x18U)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1AU))));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0D40;
    mask_val = (uint16_t)(1U);
    goto L_0D56;
L_0D40:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x18U))), len_val, mem_rd16(data_seg, (uint16_t)(dst_off + 0x48U)));
    mask_val = (uint16_t)(acc);
L_0D56:
    if ((uint16_t)(mask_val) != (uint16_t)(0U)) goto L_0D68;
    state_val = (uint16_t)(2U);
    cur_val = (uint16_t)(6U);
    goto L_0DAC;
L_0D68:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1EU)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x20U))));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0D7A;
    row_val = (uint16_t)(1U);
    goto L_0D90;
L_0D7A:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x1EU))), len_val, mem_rd16(data_seg, (uint16_t)(dst_off + 0x48U)));
    row_val = (uint16_t)(acc);
L_0D90:
    if ((uint16_t)(row_val) != (uint16_t)(0U)) goto L_0DA2;
    state_val = (uint16_t)(6U);
    cur_val = (uint16_t)(0xAU);
    goto L_0DAC;
L_0DA2:
    state_val = (uint16_t)(0xAU);
    cur_val = (uint16_t)(0xEU);
L_0DAC:
    dst_off = (uint16_t)(mem_rd16(0xD09EU, 0x181AU));
    data_seg = mem_rd16(0xD09EU, (uint16_t)(0x181AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x2EU))), len_val, mem_rd16(data_seg, (uint16_t)(dst_off + 0x48U)));
    bound_val = (uint16_t)(acc);
    delta_val = (uint16_t)(hi_word);
    goto L_0F61;
L_0DD1:
    mask_val = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(0xD09EU, 0x181EU));
    data_seg = mem_rd16(0xD09EU, (uint16_t)(0x181EU + 2U));
    acc = common_rom_fbd8_0891_fn(mem_rd16(data_seg, dst_off), acc);
    bound_val = (uint16_t)(acc);
    delta_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(0xD09EU, 0x181AU));
    data_seg = mem_rd16(0xD09EU, (uint16_t)(0x181AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x24U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x24U) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    cur_val = (uint16_t)(0U);
    state_val = (uint16_t)(0U);
    goto L_0F61;
L_0E0B:
    if ((uint16_t)(saved_val) == (uint16_t)(1U)) goto L_0E20;
    dst_off = (uint16_t)(retry_cnt);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(active_id);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(dst_off));
    if ((uint16_t)(acc) == (uint16_t)(work_word)) goto L_0E3B;
L_0E20:
    if ((uint16_t)(saved_val) == (uint16_t)(1U)) goto L_0E29;
    goto L_0ECB;
L_0E29:
    dst_off = (uint16_t)(byte_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(next_idx);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(dst_off));
    if ((uint16_t)(acc) == (uint16_t)(field_off)) goto L_0E3B;
    goto L_0ECB;
L_0E3B:
    dst_off = (uint16_t)(mem_rd16(0xD09EU, 0x181EU));
    data_seg = mem_rd16(0xD09EU, (uint16_t)(0x181EU + 2U));
    acc = common_rom_fbd8_0891_fn(mem_rd16(data_seg, dst_off), mode_val);
    bound_val = (uint16_t)(acc);
    delta_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(0xD09EU, 0x181AU));
    data_seg = mem_rd16(0xD09EU, (uint16_t)(0x181AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x26U)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD09EU, 0x1822U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(0xD09EU, 0x17FCU)); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    buf_seg = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(bound_val));
    hi_word = (uint16_t)(delta_val);
    slot_val = (uint16_t)(acc);
    chk_word = (uint16_t)(hi_word);
    acc = (uint16_t)(0x20U);
    acc = memset_bytes(bound_val, delta_val, acc, mode_val);
    acc = str_copy(slot_val, chk_word, buf_off, step_val);
    len_val = (uint16_t)(0xFFFFU);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4AU))) == (uint16_t)(0U)) goto L_0EB9;
    goto L_0F52;
L_0EB9:
    state_val = (uint16_t)(2U);
    cur_val = (uint16_t)(6U);
    mask_val = (uint16_t)(0U);
    goto L_0F61;
L_0ECB:
    dst_off = (uint16_t)(mem_rd16(0xD09EU, 0x181EU));
    data_seg = mem_rd16(0xD09EU, (uint16_t)(0x181EU + 2U));
    acc = common_rom_fbd8_0891_fn(mem_rd16(data_seg, dst_off), mode_val);
    bound_val = (uint16_t)(acc);
    delta_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(0xD09EU, 0x181AU));
    data_seg = mem_rd16(0xD09EU, (uint16_t)(0x181AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x26U)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD09EU, 0x1822U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(0xD09EU, 0x17FCU)); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    buf_seg = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(bound_val));
    hi_word = (uint16_t)(delta_val);
    slot_val = (uint16_t)(acc);
    chk_word = (uint16_t)(hi_word);
    acc = (uint16_t)(0x20U);
    acc = memset_bytes(bound_val, delta_val, acc, mode_val);
    acc = str_copy(slot_val, chk_word, span_val, pos_val);
    len_val = (uint16_t)(0xFFFEU);
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(item_val);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4CU))));
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x4AU)))) goto L_0F52;
    goto L_0EB9;
L_0F52:
    state_val = (uint16_t)(6U);
    cur_val = (uint16_t)(0xAU);
    mask_val = (uint16_t)(1U);
L_0F61:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(prev_val);
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x36U))));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x38U)));
    acc = (uint16_t)(flags_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x34U));
    acc = (uint16_t)(0U);
    acc = panel_ui_send_ipc_msg_reset(bound_val, delta_val, work_word, field_off, retry_cnt, byte_val, cur_val, state_val, acc, col_val, mem_rd16(data_seg, (uint16_t)(dst_off + 0x32U)), acc, idx_arg, acc);
    dst_off = (uint16_t)(mem_rd16(0xD09EU, 0x181AU));
    data_seg = mem_rd16(0xD09EU, (uint16_t)(0x181AU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0FBE;
    acc = common_ui_draw_field(bound_val, delta_val);
L_0FBE:
    acc = (uint16_t)(work_word);
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(0xD09EU, 0x1822U)); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    tmp_word = (uint16_t)(acc);
    acc = (uint16_t)(field_off);
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(0xD09EU, 0x17FCU)); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    loop_idx = (uint16_t)(acc);
    acc = (uint16_t)(tmp_word);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD09EU, 0x17FEU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    ptr_off = (uint16_t)(acc);
    dst_off = (uint16_t)(loop_idx);
    SET_LO(count, 5U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)(0x2C0U);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(dst_off));
    ptr_seg = (uint16_t)(acc);
    if ((uint16_t)(ptr_seg) != (uint16_t)(0x2C0U)) goto L_0FFA;
    ptr_seg = (uint16_t)((uint16_t)(ptr_seg) - 1U);
L_0FFA:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x26U)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD09EU, 0x17FEU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(ptr_off));
    aux_word = (uint16_t)(acc);
    src_off = (uint16_t)(flags_arg);
    dst_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_off + 0x28U)));
    SET_LO(count, 5U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)(ptr_seg);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(dst_off));
    sub_val = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(4U)) goto L_1039;
    acc = (uint16_t)(tmp_word);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU))));
    tmp_word = (uint16_t)(acc);
    acc = (uint16_t)(loop_idx);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU))));
    loop_idx = (uint16_t)(acc);
L_1039:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x26U)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(tmp_word));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    entry_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(loop_idx));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    entry_seg = (uint16_t)(acc);
    if ((uint16_t)(mask_val) != (uint16_t)(1U)) goto L_108B;
    acc = (uint16_t)(flags_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x3AU));
L_107C:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = touch_grid_bind_region(mem_rd16(data_seg, dst_off), acc, idx_arg, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)), len_val, tmp_word, loop_idx, entry_off, acc, ptr_off, ptr_seg, aux_word, sub_val);
    goto L_10E0;
L_108B:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(4U)) goto L_109A;
    if ((uint16_t)(acc) != (uint16_t)(5U)) goto L_10C7;
L_109A:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    goto L_107C;
L_10C7:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = touch_grid_clear_region(mem_rd16(data_seg, dst_off), tmp_word, loop_idx, entry_off, entry_seg);
L_10E0:
    len_val = (uint16_t)((uint16_t)(len_val) + 1U);
    prev_val = (uint16_t)((uint16_t)(prev_val) + 1U);
    acc = (uint16_t)(retry_cnt);
    work_word = (uint16_t)((uint16_t)(work_word) + (uint16_t)(acc));
    goto L_0CD7;
L_10EF:
    acc = (uint16_t)(byte_val);
    field_off = (uint16_t)((uint16_t)(field_off) + (uint16_t)(acc));
    goto L_0CC6;
L_10F8:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x32U)));
    if ((int16_t)(acc) < (int16_t)(0xC8U)) goto L_110D;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x34U)));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(acc));
L_110D:
    (void)buf_seg;
    return acc;
}

/**
 * @brief Menu panel layout manager: Send IPC/VRTX notification message
 * @address D09E:1113 (phys 0xD1AF3, 183 bytes)
 */
uint16_t panel_ui_send_ipc_msg(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xD09EU;
    uint16_t extra_seg = 0xD09EU;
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
    (void)mode_arg;
    (void)flags_arg;

    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0xEU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1AU), (uint16_t)(acc));
    if ((int16_t)(acc) < (int16_t)(0xC8U)) goto L_1133;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU))) + 1U));
L_1133:
    dst_off = (uint16_t)(mem_rd16(0xD09EU, 0x17F8U));
    data_seg = mem_rd16(0xD09EU, (uint16_t)(0x17F8U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    active_id = (uint16_t)(acc);
    retry_cnt = (uint16_t)(0xF004U);
    match_flag = (uint16_t)(0x10U);
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD09EU, 0x180EU)));
    data_seg = (uint16_t)(mem_rd16(0xD09EU, 0x1810U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    work_word = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1AU)));
    saved_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x12U)));
    entry_seg = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U)));
    entry_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U)));
    loop_idx = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x18U)));
    tmp_word = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1CU)));
    state_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1EU)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x20U))));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_1192;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x22U)));
    goto L_11A8;
L_1192:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x1EU))), mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x22U), (uint16_t)(acc));
L_11A8:
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x16U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&active_id);
    acc = (uint16_t)(0xF00CU);
    acc = ipc_send_msg(acc, acc, stack_seg, acc, acc);
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    (void)entry_off;
    (void)entry_seg;
    (void)saved_val;
    (void)work_word;
    (void)match_flag;
    (void)retry_cnt;
    return acc;
}

/**
 * @brief Menu panel layout manager: Dispatch IPC/queue event via jump table (reset)
 * @address D09E:11CA (phys 0xD1BAA, 635 bytes)
 */
uint16_t panel_ui_dispatch_ipc_event_reset(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xD09EU;
    uint16_t extra_seg = 0xD09EU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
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
    uint16_t res_code = 0U;
    uint16_t field_off = 0U;
    uint16_t field_seg = 0U;
    uint16_t byte_val = 0U;
    uint16_t next_idx = 0U;
    uint16_t delta_val = 0U;
    uint16_t bound_val = 0U;
    uint16_t chk_word = 0U;
    uint16_t slot_val = 0U;
    uint16_t item_val = 0U;
    uint16_t mode_val = 0U;
    uint16_t flag_bits = 0U;
    uint16_t mask_val = 0U;
    uint16_t row_val = 0U;
    uint16_t col_val = 0U;
    uint16_t len_val = 0U;
    (void)mode_arg;
    (void)flags_arg;

    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0xEU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1CU), (uint16_t)(acc));
    if ((int16_t)(acc) < (int16_t)(0xC8U)) goto L_11EA;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU))) + 1U));
L_11EA:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1AU)));
    if ((uint16_t)(acc) != (uint16_t)(5U)) goto L_125B;
    dst_off = (uint16_t)(mem_rd16(0xD09EU, 0x17F8U));
    data_seg = mem_rd16(0xD09EU, (uint16_t)(0x17F8U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    len_val = (uint16_t)(acc);
    col_val = (uint16_t)(0xF004U);
    row_val = (uint16_t)(0xFU);
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD09EU, 0x180EU)));
    data_seg = (uint16_t)(mem_rd16(0xD09EU, 0x1810U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    mask_val = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1CU)));
    flag_bits = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x20U)));
    delta_val = (uint16_t)(acc);
    bound_val = (uint16_t)(0U);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU)));
    mode_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U)));
    item_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U)));
    slot_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U)));
    chk_word = (uint16_t)(acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x16U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&len_val);
    goto L_1432;
L_125B:
    dst_off = (uint16_t)(mem_rd16(0xD09EU, 0x17F8U));
    data_seg = mem_rd16(0xD09EU, (uint16_t)(0x17F8U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    next_idx = (uint16_t)(acc);
    byte_val = (uint16_t)(0xF004U);
    field_seg = (uint16_t)(0x11U);
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD09EU, 0x180EU)));
    data_seg = (uint16_t)(mem_rd16(0xD09EU, 0x1810U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    field_off = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1CU)));
    res_code = (uint16_t)(acc);
    active_id = (uint16_t)(0xFEU);
    retry_cnt = (uint16_t)(2U);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU)));
    match_flag = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U)));
    work_word = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U)));
    saved_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U)));
    entry_seg = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1AU)));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(2U));
    if ((uint16_t)(acc) <= (uint16_t)(2U)) goto L_12BF;
    goto L_1423;
L_12BF:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 1U: goto L_130C;
        case 2U: goto L_1384;
        default: break;
    }
    /* into  */
    SET_LO(count, (uint8_t)(LO_BYTE(count)) + (uint8_t)(mem_rd8(data_seg, src_off)) + carry_bit);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_off - 0x3AEDU))) + carry_bit);
    if ((int16_t)(acc) <= (int16_t)(0U)) goto L_12DF;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x20U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x22U)));
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
L_12DF:
    acc = str_len(acc, hi_word);
    entry_off = (uint16_t)(acc);
    cur_val = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1EU), (uint16_t)(acc));
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = str_ncopy(acc, stack_seg, tmp_word, state_val, cur_val);
    goto L_1423;
L_130C:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x20U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x22U)));
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    acc = str_len(acc, hi_word);
    cur_val = (uint16_t)(acc);
    if ((int16_t)(cur_val) <= (int16_t)(0x37U)) goto L_134B;
    cur_val = (uint16_t)(0x37U);
L_1333:
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = str_ncopy(acc, stack_seg, tmp_word, state_val, cur_val);
    goto L_1375;
L_134B:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(cur_val);
    if ((int16_t)(acc) >= (int16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1EU)))) goto L_1333;
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = common_rom_faca_0052_fn(acc, stack_seg, tmp_word, state_val, mem_rd16(data_seg, (uint16_t)(dst_off + 0x1EU)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1EU)));
    cur_val = (uint16_t)(acc);
L_1375:
    acc = (uint16_t)(cur_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1EU), (uint16_t)(acc));
    entry_off = (uint16_t)(acc);
    goto L_1423;
L_1384:
    dst_off = (uint16_t)(mem_rd16(0xD09EU, 0x181AU));
    data_seg = mem_rd16(0xD09EU, (uint16_t)(0x181AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x20U))), mem_rd16(data_seg, (uint16_t)(dst_off + 0x18U)));
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    acc = str_len(acc, hi_word);
    cur_val = (uint16_t)(acc);
    if ((int16_t)(cur_val) <= (int16_t)(0x37U)) goto L_13D3;
    cur_val = (uint16_t)(0x37U);
L_13BB:
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = str_ncopy(acc, stack_seg, tmp_word, state_val, cur_val);
    goto L_13FD;
L_13D3:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(cur_val);
    if ((int16_t)(acc) >= (int16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1EU)))) goto L_13BB;
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = common_rom_faca_0052_fn(acc, stack_seg, tmp_word, state_val, mem_rd16(data_seg, (uint16_t)(dst_off + 0x1EU)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1EU)));
    cur_val = (uint16_t)(acc);
L_13FD:
    acc = (uint16_t)(cur_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1EU), (uint16_t)(acc));
    entry_off = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0xD09EU, 0x181AU));
    data_seg = mem_rd16(0xD09EU, (uint16_t)(0x181AU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_1423;
    acc = common_ui_draw_field(tmp_word, state_val);
L_1423:
    acc = (uint16_t)(1U);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x18U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&next_idx);
L_1432:
    acc = (uint16_t)(0xF00CU);
    acc = ipc_send_msg(acc, acc, stack_seg, acc, acc);
    (void)entry_off;
    (void)entry_seg;
    (void)saved_val;
    (void)work_word;
    (void)match_flag;
    (void)retry_cnt;
    (void)active_id;
    (void)res_code;
    (void)field_off;
    (void)field_seg;
    (void)byte_val;
    (void)delta_val;
    (void)bound_val;
    (void)chk_word;
    (void)slot_val;
    (void)item_val;
    (void)mode_val;
    (void)flag_bits;
    (void)mask_val;
    (void)row_val;
    (void)col_val;
    return acc;
}

/**
 * @brief Menu panel layout manager: Send IPC/VRTX notification message (init)
 * @address D09E:1445 (phys 0xD1E25, 152 bytes)
 */
uint16_t panel_ui_send_ipc_msg_init(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xD09EU;
    uint16_t extra_seg = 0xD09EU;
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
    (void)mode_arg;
    (void)flags_arg;

    dst_off = (uint16_t)(mem_rd16(0xD09EU, 0x17F8U));
    data_seg = mem_rd16(0xD09EU, (uint16_t)(0x17F8U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    match_flag = (uint16_t)(acc);
    work_word = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU)));
    if ((int16_t)(acc) < (int16_t)(0xC8U)) goto L_146D;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U)));
L_146D:
    state_val = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U)));
    saved_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU)));
    entry_seg = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U)));
    entry_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x12U)));
    loop_idx = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U)));
    tmp_word = (uint16_t)(acc);
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD09EU, 0x180EU)));
    data_seg = (uint16_t)(mem_rd16(0xD09EU, 0x1810U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(0xD09EU, 0x1824U));
    data_seg = mem_rd16(0xD09EU, (uint16_t)(0x1824U + 2U));
    acc = vrtx_qaccept_or_pend(mem_rd16(data_seg, dst_off), acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    acc = common_rom_fad2_0051_fn(acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(0xD09EU, 0x1824U));
    data_seg = mem_rd16(0xD09EU, (uint16_t)(0x1824U + 2U));
    acc = vrtx_qsignal(mem_rd16(data_seg, dst_off));
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    (void)entry_off;
    (void)entry_seg;
    (void)saved_val;
    (void)work_word;
    (void)match_flag;
    return acc;
}

/**
 * @brief Menu panel layout manager: Send IPC/VRTX notification message (reset)
 * @address D09E:14DD (phys 0xD1EBD, 444 bytes)
 */
uint16_t panel_ui_send_ipc_msg_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg, uint16_t slot_arg, uint16_t len_arg, uint16_t status_arg, uint16_t mask_arg, uint16_t off_arg, uint16_t seg_arg, uint16_t row_arg, uint16_t col_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xD09EU;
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
    uint16_t field_off = 0U;
    uint16_t field_seg = 0U;
    uint16_t byte_val = 0U;
    uint16_t next_idx = 0U;
    uint16_t delta_val = 0U;
    uint16_t bound_val = 0U;
    uint16_t chk_word = 0U;
    (void)seg_arg;

    acc = (uint16_t)(cmd_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(chan_arg); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    cur_val = (uint16_t)(acc);
    next_idx = (uint16_t)(0U);
    delta_val = (uint16_t)(0U);
    acc = str_len(mode_arg, flags_arg);
    chk_word = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0xD09EU, 0x17F8U));
    data_seg = mem_rd16(0xD09EU, (uint16_t)(0x17F8U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    field_off = (uint16_t)(acc);
    res_code = (uint16_t)(0xF004U);
    active_id = (uint16_t)(0x11U);
    acc = (uint16_t)(mask_arg);
    retry_cnt = (uint16_t)(acc);
    work_word = (uint16_t)(0xFEU);
    saved_val = (uint16_t)(2U);
    acc = (uint16_t)(idx_arg);
    entry_seg = (uint16_t)(acc);
    acc = (uint16_t)(slot_arg);
    loop_idx = (uint16_t)(acc);
    acc = (uint16_t)(len_arg);
    tmp_word = (uint16_t)(acc);
    acc = (uint16_t)(cmd_arg);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x103U), (uint8_t)(LO_BYTE(acc)));
    acc = (uint16_t)(0U);
    field_seg = (uint16_t)(acc);
    bound_val = (uint16_t)(acc);
L_155D:
    acc = (uint16_t)(next_idx);
    if ((int16_t)(acc) < (int16_t)(cur_val)) goto L_1569;
    goto L_1693;
L_1569:
    if ((int16_t)(off_arg) < (int16_t)(0xC8U)) goto L_1575;
    acc = (uint16_t)(1U);
    goto L_1577;
L_1575:
    acc = (uint16_t)(0U);
L_1577:
    byte_val = (uint16_t)(acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_1584;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x20U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x20U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
L_1584:
    acc = (uint16_t)(next_idx);
    if ((int16_t)(acc) <= (int16_t)(chk_word)) goto L_1597;
    acc = (uint16_t)(0x1834U);
    goto L_15A2;
L_1597:
    acc = (uint16_t)(next_idx);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mode_arg));
    hi_word = (uint16_t)(flags_arg);
L_15A2:
    acc = (uint16_t)(frame_bp);
    hi_word = (uint16_t)(stack_seg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(bound_val));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0x102U));
    acc = common_rom_faca_0052_fn(acc, hi_word, acc, hi_word, 0xD09EU);
    acc = (uint16_t)(frame_bp);
    hi_word = (uint16_t)(stack_seg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(bound_val));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0x102U));
    acc = common_rom_faca_0000_fn(len_arg, row_arg, col_arg, field_seg, acc, hi_word, cmd_arg);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_15FC;
    if ((uint16_t)(bound_val) != (uint16_t)(0U)) goto L_15F3;
    acc = (uint16_t)(field_seg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(val_arg));
    entry_off = (uint16_t)(acc);
L_15F3:
    acc = (uint16_t)(cmd_arg);
    bound_val = (uint16_t)((uint16_t)(bound_val) + (uint16_t)(acc));
    goto L_1602;
L_15FC:
    byte_val = (uint16_t)(1U);
L_1602:
    acc = (uint16_t)(cur_val);
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(0xD09EU, 0x17FCU)); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(cmd_arg);
    next_idx = (uint16_t)((uint16_t)(next_idx) + (uint16_t)(acc));
    acc = (uint16_t)(next_idx);
    if ((int16_t)(acc) < (int16_t)(dst_off)) goto L_1632;
    if ((uint16_t)(status_arg) != (uint16_t)(0U)) goto L_1632;
    slot_arg = (uint16_t)(0xAU);
    len_arg = (uint16_t)(0U);
    byte_val = (uint16_t)(1U);
L_1632:
    if ((uint16_t)(byte_val) != (uint16_t)(0U)) goto L_1642;
    acc = (uint16_t)(next_idx);
    if ((int16_t)(acc) < (int16_t)(cur_val)) goto L_168C;
L_1642:
    if ((uint16_t)(bound_val) == (uint16_t)(0U)) goto L_1678;
    acc = (uint16_t)(bound_val);
    SET_LO(state_val, LO_BYTE(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x20U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x20U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    match_flag = (uint16_t)(acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(bound_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x18U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&field_off);
    acc = (uint16_t)(0xF00CU);
    acc = ipc_send_msg(acc, acc, stack_seg, acc, acc);
L_1678:
    acc = (uint16_t)(slot_arg);
    loop_idx = (uint16_t)(acc);
    acc = (uint16_t)(len_arg);
    tmp_word = (uint16_t)(acc);
    bound_val = (uint16_t)(0U);
L_168C:
    field_seg = (uint16_t)((uint16_t)(field_seg) + 1U);
    goto L_155D;
L_1693:
    (void)tmp_word;
    (void)loop_idx;
    (void)entry_off;
    (void)entry_seg;
    (void)saved_val;
    (void)work_word;
    (void)match_flag;
    (void)retry_cnt;
    (void)active_id;
    (void)res_code;
    (void)delta_val;
    return acc;
}

/**
 * @brief Menu panel layout manager: Dispatch operation via switch jump table
 * @address D09E:1699 (phys 0xD2079, 345 bytes)
 */
uint16_t panel_ui_dispatch_state(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xD09EU;
    uint16_t extra_seg = 0xD09EU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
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

L_16A1:
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(flags_arg));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_16AC;
    goto L_17EC;
L_16AC:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    if ((uint16_t)(acc) <= (uint16_t)(4U)) goto L_16BB;
    goto L_17DB;
L_16BB:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_16CE;
        case 1U: goto L_1712;
        case 2U: goto L_173B;
        case 3U: goto L_178E;
        case 4U: goto L_17AE;
        default: break;
    }
    /* into  */
    SET_LO(hi_word, (uint8_t)(LO_BYTE(hi_word)) + (uint8_t)(mem_rd8(data_seg, base)) + carry_bit);
    stack_seg = (uint16_t)(mem_rd16(data_seg, base));
    dst_off = mem_scan8(extra_seg, dst_off, LO_BYTE(acc), count);
    stack_seg = (uint16_t)(stack_seg);
L_16CE:
    acc = (uint16_t)(mode_arg);
    hi_word = (uint16_t)(flags_arg);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(idx_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0xAU))));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xAU), (uint16_t)(acc));
    acc = (uint16_t)(val_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0xCU))));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(acc));
    acc = (uint16_t)(idx_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD09EU, 0x1822U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x30U))));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x30U), (uint16_t)(acc));
    acc = (uint16_t)(val_arg);
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x32U))));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x32U), (uint16_t)(acc));
    goto L_17DB;
L_1712:
    acc = (uint16_t)(mode_arg);
    hi_word = (uint16_t)(flags_arg);
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    acc = (uint16_t)(idx_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0xAU))));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xAU), (uint16_t)(acc));
    acc = (uint16_t)(val_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0xCU))));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(acc));
    goto L_17DB;
L_173B:
    acc = (uint16_t)(mode_arg);
    hi_word = (uint16_t)(flags_arg);
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    acc = (uint16_t)(idx_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD09EU, 0x17FEU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x12U))));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x12U), (uint16_t)(acc));
    src_off = (uint16_t)(val_arg);
    SET_LO(count, 5U);
    src_off = (uint16_t)((uint16_t)(src_off) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U)));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x14U), (uint16_t)(acc));
    src_off = (uint16_t)(entry_seg);
    acc = (uint16_t)(idx_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD09EU, 0x17FEU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x16U))));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)(acc));
    src_off = (uint16_t)(val_arg);
    SET_LO(count, 5U);
    src_off = (uint16_t)((uint16_t)(src_off) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x18U)));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(acc));
    goto L_17DB;
L_178E:
    acc = (uint16_t)(mode_arg);
    hi_word = (uint16_t)(flags_arg);
    work_word = (uint16_t)(acc);
    saved_val = (uint16_t)(hi_word);
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x10U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x10U) + 2U));
    acc = (uint16_t)(idx_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD09EU, 0x1822U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0xEU))));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x10U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x10U) + 2U));
    goto L_17CC;
L_17AE:
    acc = (uint16_t)(mode_arg);
    hi_word = (uint16_t)(flags_arg);
    retry_cnt = (uint16_t)(acc);
    match_flag = (uint16_t)(hi_word);
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x14U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x14U) + 2U));
    acc = (uint16_t)(idx_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD09EU, 0x1822U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0xEU))));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x14U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x14U) + 2U));
L_17CC:
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(acc));
    acc = (uint16_t)(val_arg);
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x10U))));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x10U), (uint16_t)(acc));
L_17DB:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    mode_arg = (uint16_t)(acc);
    flags_arg = (uint16_t)(hi_word);
    goto L_16A1;
L_17EC:
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    (void)entry_off;
    (void)saved_val;
    (void)work_word;
    (void)match_flag;
    (void)retry_cnt;
    return acc;
}

/**
 * @brief Dynamic panel allocator: Dispatch IPC/queue event via jump table
 * @address D222:0067 (phys 0xD2287, 985 bytes)
 */
uint16_t dyn_panel_dispatch_ipc_event(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xD222U;
    uint16_t extra_seg = 0xD222U;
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
    uint16_t field_off = 0U;
    uint16_t field_seg = 0U;
    uint16_t byte_val = 0U;
    uint16_t next_idx = 0U;
    uint16_t delta_val = 0U;
    uint16_t bound_val = 0U;
    uint16_t chk_word = 0U;
    uint16_t slot_val = 0U;
    uint16_t item_val = 0U;
    uint16_t mode_val = 0U;
    uint16_t flag_bits = 0U;
    uint16_t mask_val = 0U;
    uint16_t row_val = 0U;
    uint16_t col_val = 0U;
    uint16_t len_val = 0U;
    uint16_t pos_val = 0U;
    uint16_t span_val = 0U;
    uint16_t step_val = 0U;
    uint16_t buf_off = 0U;

    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD222U, 0xB30U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD222U, 0xB2CU)));
    data_seg = (uint16_t)(mem_rd16(0xD222U, 0xB2EU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U))));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_008D;
    goto L_043A;
L_008D:
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD222U, 0xB30U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD222U, 0xB2CU)));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD222U, 0xB30U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD222U, 0xB2CU)));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0U));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x12U)));
    data_seg = mem_rd16(extra_seg, (uint16_t)((uint16_t)(src_off + 0x12U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    acc = touch_grid_handle_operation(mode_arg);
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD222U, 0xB32U)));
    data_seg = (uint16_t)(mem_rd16(0xD222U, 0xB34U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(3U)) goto L_00F5;
    goto L_0233;
L_00F5:
    dst_off = (uint16_t)(mem_rd16(0xD222U, 0xB36U));
    data_seg = mem_rd16(0xD222U, (uint16_t)(0xB36U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    step_val = (uint16_t)(acc);
    span_val = (uint16_t)(1U);
    row_val = (uint16_t)(2U);
    acc = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(0xD222U, 0xB3AU));
    data_seg = mem_rd16(0xD222U, (uint16_t)(0xB3AU + 2U));
    acc = vrtx_qaccept_or_pend(mem_rd16(data_seg, dst_off), acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x22U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x24U)));
L_0125:
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(hi_word));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_01AB;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    if ((uint16_t)(acc) == (uint16_t)(1U)) goto L_0141;
    if ((uint16_t)(acc) == (uint16_t)(5U)) goto L_0172;
    goto L_01A0;
L_0141:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x34U)));
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) goto L_01A0;
    pos_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x30U)));
    len_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x32U)));
    col_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&buf_off);
    acc = common_rom_fad2_0051_fn(acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x34U), (uint16_t)(0xFFFFU));
    goto L_01A0;
L_0172:
    acc = (uint16_t)(entry_seg);
    hi_word = (uint16_t)(entry_off);
    retry_cnt = (uint16_t)(acc);
    match_flag = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x14U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x14U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U)));
    pos_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU)));
    len_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U)));
    col_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&buf_off);
    acc = common_rom_fad2_0051_fn(acc, stack_seg);
L_01A0:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    goto L_0125;
L_01AB:
    dst_off = (uint16_t)(mem_rd16(0xD222U, 0xB3AU));
    data_seg = mem_rd16(0xD222U, (uint16_t)(0xB3AU + 2U));
    acc = vrtx_qsignal(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(mode_arg) != (uint16_t)(4U)) goto L_01E8;
    dst_off = (uint16_t)(mem_rd16(0xD222U, 0xB36U));
    data_seg = mem_rd16(0xD222U, (uint16_t)(0xB36U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    next_idx = (uint16_t)(acc);
    byte_val = (uint16_t)(0xF004U);
    field_seg = (uint16_t)(0xAU);
    field_off = (uint16_t)(8U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&next_idx);
    goto L_0368;
L_01E8:
    dst_off = (uint16_t)(mem_rd16(0xD222U, 0xB36U));
    data_seg = mem_rd16(0xD222U, (uint16_t)(0xB36U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    item_val = (uint16_t)(acc);
    slot_val = (uint16_t)(0xF004U);
    chk_word = (uint16_t)(7U);
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD222U, 0xB32U)));
    data_seg = (uint16_t)(mem_rd16(0xD222U, 0xB34U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    bound_val = (uint16_t)(acc);
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD222U, 0xB3EU)));
    data_seg = (uint16_t)(mem_rd16(0xD222U, 0xB40U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    delta_val = (uint16_t)(acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&item_val);
    goto L_0368;
L_0233:
    dst_off = (uint16_t)(mem_rd16(0xD222U, 0xB36U));
    data_seg = mem_rd16(0xD222U, (uint16_t)(0xB36U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    mask_val = (uint16_t)(acc);
    flag_bits = (uint16_t)(0xF004U);
    mode_val = (uint16_t)(0x18U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&mask_val);
    acc = (uint16_t)(0xF00CU);
    acc = ipc_send_msg(acc, acc, stack_seg, acc, acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x22U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x24U)));
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    acc = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(0xD222U, 0xB3AU));
    data_seg = mem_rd16(0xD222U, (uint16_t)(0xB3AU + 2U));
    acc = vrtx_qaccept_or_pend(mem_rd16(data_seg, dst_off), acc);
L_0282:
    acc = (uint16_t)(entry_seg);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(entry_off));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_028D;
    goto L_0348;
L_028D:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    if ((uint16_t)(acc) <= (uint16_t)(4U)) goto L_029C;
    goto L_0337;
L_029C:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 1U: goto L_02CA;
        case 2U: goto L_02E5;
        case 3U: goto L_0300;
        case 4U: goto L_031B;
        default: break;
    }
    /* scasw ax, word ptr es:[di] */
    SET_LO(count, (uint8_t)(LO_BYTE(count)) + (uint8_t)(LO_BYTE(hi_word)));
    SET_HI(acc, (uint8_t)(HI_BYTE(acc)) + (uint8_t)(HI_BYTE(count)));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))));
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off))));
    count = (uint16_t)((uint16_t)(count) + (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off - 0xBBAU))));
    hi_word = (uint16_t)(entry_off);
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    acc = dyn_panel_send_ipc_msg(acc, hi_word, loop_idx);
    goto L_0334;
L_02CA:
    acc = (uint16_t)(entry_seg);
    hi_word = (uint16_t)(entry_off);
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    acc = dyn_panel_send_ipc_msg_init(acc, hi_word, loop_idx);
    goto L_0334;
L_02E5:
    acc = (uint16_t)(entry_seg);
    hi_word = (uint16_t)(entry_off);
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    acc = dyn_panel_send_ipc_msg_reset(acc, hi_word);
    goto L_0334;
L_0300:
    acc = (uint16_t)(entry_seg);
    hi_word = (uint16_t)(entry_off);
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    acc = dyn_panel_send_ipc_msg_setup(acc, hi_word);
    goto L_0334;
L_031B:
    acc = (uint16_t)(entry_seg);
    hi_word = (uint16_t)(entry_off);
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    acc = dyn_panel_handle_operation(acc, hi_word);
L_0334:
L_0337:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    goto L_0282;
L_0348:
    dst_off = (uint16_t)(mem_rd16(0xD222U, 0xB3AU));
    data_seg = mem_rd16(0xD222U, (uint16_t)(0xB3AU + 2U));
    acc = vrtx_qsignal(mem_rd16(data_seg, dst_off));
    mode_val = (uint16_t)(6U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&mask_val);
L_0368:
    acc = (uint16_t)(0xF00CU);
    acc = ipc_send_msg(acc, acc, stack_seg, acc, acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1EU)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x20U))));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0387;
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0xEU))));
L_0387:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    if ((uint16_t)(acc) == (uint16_t)(1U)) goto L_039A;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0418;
L_039A:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x22U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x24U)));
L_03A3:
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(hi_word));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_03FA;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    work_word = (uint16_t)(acc);
    saved_val = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(hi_word));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_03E4;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x10U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x10U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    if ((uint16_t)(acc) != (uint16_t)(2U)) goto L_03E4;
    acc = (uint16_t)(work_word);
    res_code = (uint16_t)(acc);
    active_id = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x18U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x18U) + 2U));
    acc = common_ui_draw_field(mem_rd16(data_seg, (uint16_t)(dst_off + 0x36U)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x38U)));
L_03E4:
    acc = common_ui_draw_field(entry_seg, entry_off);
    acc = (uint16_t)(work_word);
    hi_word = (uint16_t)(saved_val);
    goto L_03A3;
L_03FA:
    acc = common_ui_draw_field(loop_idx, tmp_word);
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x12U)));
    data_seg = mem_rd16(extra_seg, (uint16_t)((uint16_t)(src_off + 0x12U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0U));
L_0418:
    acc = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(0xD222U, 0xB3AU));
    data_seg = mem_rd16(0xD222U, (uint16_t)(0xB3AU + 2U));
    acc = vrtx_qaccept_or_pend(mem_rd16(data_seg, dst_off), acc);
    dst_off = (uint16_t)(mem_rd16(0xD222U, 0xB3AU));
    data_seg = mem_rd16(0xD222U, (uint16_t)(0xB3AU + 2U));
    acc = vrtx_qsignal(mem_rd16(data_seg, dst_off));
L_043A:
    (void)cur_val;
    (void)state_val;
    (void)match_flag;
    (void)retry_cnt;
    (void)active_id;
    (void)res_code;
    (void)field_off;
    (void)field_seg;
    (void)byte_val;
    (void)delta_val;
    (void)bound_val;
    (void)chk_word;
    (void)slot_val;
    (void)mode_val;
    (void)flag_bits;
    (void)row_val;
    (void)col_val;
    (void)len_val;
    (void)pos_val;
    (void)span_val;
    (void)step_val;
    return acc;
}

/**
 * @brief Dynamic panel allocator: Send IPC/VRTX notification message
 * @address D222:0440 (phys 0xD2660, 651 bytes)
 */
uint16_t dyn_panel_send_ipc_msg(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xD222U;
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
    uint16_t field_off = 0U;
    uint16_t field_seg = 0U;
    uint16_t byte_val = 0U;
    uint16_t next_idx = 0U;
    uint16_t delta_val = 0U;
    uint16_t bound_val = 0U;
    uint16_t chk_word = 0U;
    uint16_t slot_val = 0U;
    uint16_t item_val = 0U;
    uint16_t mode_val = 0U;
    uint16_t flag_bits = 0U;
    uint16_t mask_val = 0U;
    uint16_t row_val = 0U;
    uint16_t col_val = 0U;
    uint16_t len_val = 0U;
    uint16_t pos_val = 0U;
    uint16_t span_val = 0U;
    uint16_t step_val = 0U;
    (void)idx_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    cur_val = (uint16_t)(acc);
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_0459;
    goto L_05E4;
L_0459:
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD222U, 0xB32U)));
    data_seg = (uint16_t)(mem_rd16(0xD222U, 0xB34U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    tmp_word = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x48U)));
    if ((int16_t)(acc) < (int16_t)(0xC8U)) goto L_04CF;
    dst_off = (uint16_t)(mem_rd16(0xD222U, 0xB36U));
    data_seg = mem_rd16(0xD222U, (uint16_t)(0xB36U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    res_code = (uint16_t)(acc);
    active_id = (uint16_t)(0xF004U);
    retry_cnt = (uint16_t)(7U);
    acc = (uint16_t)(tmp_word);
    match_flag = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x48U)));
    state_val = (uint16_t)(acc);
L_049B:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(state_val);
    if ((int16_t)(acc) > (int16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4AU)))) goto L_04C7;
    work_word = (uint16_t)(acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&res_code);
    acc = (uint16_t)(0xF00CU);
    acc = ipc_send_msg(acc, acc, stack_seg, acc, acc);
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
    goto L_049B;
L_04C7:
    mask_val = (uint16_t)(1U);
    goto L_059E;
L_04CF:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x24U))) == (uint16_t)(0U)) goto L_04DB;
    goto L_0596;
L_04DB:
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x46U)));
    if ((uint16_t)(acc) == (uint16_t)(5U)) goto L_0532;
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x4CU));
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x4AU));
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U)));
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD222U, 0xB42U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD222U, 0xB42U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)(0xB48U);
    acc = panel_ui_send_ipc_msg_reset(acc, 0xD222U, acc, acc, acc, acc, acc, acc, acc, tmp_word, mem_rd16(data_seg, (uint16_t)(dst_off + 0x48U)), acc, flags_arg, acc);
    goto L_058F;
L_0532:
    dst_off = (uint16_t)(mem_rd16(0xD222U, 0xB36U));
    data_seg = mem_rd16(0xD222U, (uint16_t)(0xB36U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    flag_bits = (uint16_t)(acc);
    mode_val = (uint16_t)(0xF004U);
    item_val = (uint16_t)(0xFU);
    acc = (uint16_t)(tmp_word);
    slot_val = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x48U)));
    chk_word = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4EU)));
    field_off = (uint16_t)(acc);
    field_seg = (uint16_t)(0U);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x50U)));
    bound_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x52U)));
    delta_val = (uint16_t)(acc);
    next_idx = (uint16_t)(0U);
    byte_val = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x16U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&flag_bits);
    acc = (uint16_t)(0xF00CU);
    acc = ipc_send_msg(acc, acc, stack_seg, acc, acc);
L_058F:
    mask_val = (uint16_t)(0U);
    goto L_059E;
L_0596:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4CU), (uint16_t)(0xFFFFU));
L_059E:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x34U)));
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) goto L_05F2;
    dst_off = (uint16_t)(mem_rd16(0xD222U, 0xB36U));
    data_seg = mem_rd16(0xD222U, (uint16_t)(0xB36U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    span_val = (uint16_t)(acc);
    pos_val = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x34U)));
    len_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x30U)));
    col_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x32U)));
    row_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&step_val);
    acc = common_rom_fad2_0051_fn(acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x34U), (uint16_t)(0xFFFFU));
    goto L_05F2;
L_05E4:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = common_rom_f5f3_0ab2_fn(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
L_05F2:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x24U))) == (uint16_t)(0U)) goto L_05FE;
    goto L_06C5;
L_05FE:
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    loop_idx = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    entry_off = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(4U)) goto L_0619;
    if ((uint16_t)(acc) != (uint16_t)(5U)) goto L_067B;
L_0619:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(4U)) goto L_0635;
    acc = (uint16_t)(loop_idx);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU))));
    loop_idx = (uint16_t)(acc);
    acc = (uint16_t)(entry_off);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU))));
    entry_off = (uint16_t)(acc);
L_0635:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(loop_idx));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    entry_seg = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(entry_off));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    saved_val = (uint16_t)(acc);
    acc = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = touch_grid_bind_region(mem_rd16(data_seg, dst_off), mem_rd16(0xD222U, 0xB44U), mem_rd16(0xD222U, 0xB46U), mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)), acc, loop_idx, entry_off, entry_seg, saved_val, acc, acc, acc, acc);
    goto L_06C5;
L_067B:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(4U)) goto L_0697;
    acc = (uint16_t)(loop_idx);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU))));
    loop_idx = (uint16_t)(acc);
    acc = (uint16_t)(entry_off);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU))));
    entry_off = (uint16_t)(acc);
L_0697:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(loop_idx));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    entry_seg = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(entry_off));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    saved_val = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = touch_grid_clear_region(mem_rd16(data_seg, dst_off), loop_idx, entry_off, entry_seg, acc);
L_06C5:
    (void)hi_word;
    (void)work_word;
    (void)match_flag;
    (void)retry_cnt;
    (void)active_id;
    (void)field_off;
    (void)field_seg;
    (void)byte_val;
    (void)next_idx;
    (void)delta_val;
    (void)bound_val;
    (void)chk_word;
    (void)slot_val;
    (void)item_val;
    (void)mode_val;
    (void)mask_val;
    (void)row_val;
    (void)col_val;
    (void)len_val;
    (void)pos_val;
    (void)span_val;
    return acc;
}

/**
 * @brief Dynamic panel allocator: Send IPC/VRTX notification message (init)
 * @address D222:06CB (phys 0xD28EB, 584 bytes)
 */
uint16_t dyn_panel_send_ipc_msg_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xD222U;
    uint16_t extra_seg = 0xD222U;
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
    uint16_t field_off = 0U;
    uint16_t field_seg = 0U;
    uint16_t byte_val = 0U;
    uint16_t next_idx = 0U;
    uint16_t delta_val = 0U;
    uint16_t bound_val = 0U;
    uint16_t chk_word = 0U;
    uint16_t slot_val = 0U;
    uint16_t item_val = 0U;
    uint16_t mode_val = 0U;
    (void)idx_arg;

    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD222U, 0xB32U)));
    data_seg = (uint16_t)(mem_rd16(0xD222U, 0xB34U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    state_val = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x32U)));
    if ((int16_t)(acc) < (int16_t)(0xC8U)) goto L_0747;
    dst_off = (uint16_t)(mem_rd16(0xD222U, 0xB36U));
    data_seg = mem_rd16(0xD222U, (uint16_t)(0xB36U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    active_id = (uint16_t)(acc);
    retry_cnt = (uint16_t)(0xF004U);
    match_flag = (uint16_t)(7U);
    acc = (uint16_t)(state_val);
    work_word = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x32U)));
    cur_val = (uint16_t)(acc);
L_0718:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(cur_val);
    if ((int16_t)(acc) <= (int16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x34U)))) goto L_0726;
    goto L_083A;
L_0726:
    saved_val = (uint16_t)(acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&active_id);
    acc = (uint16_t)(0xF00CU);
    acc = ipc_send_msg(acc, acc, stack_seg, acc, acc);
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_0718;
L_0747:
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU)));
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x26U))); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    res_code = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U)));
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x28U))); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    delta_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD222U, 0xB42U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    field_seg = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x26U)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD222U, 0xB42U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    byte_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x26U)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(res_code); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD222U, 0xB42U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(field_seg));
    next_idx = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    chk_word = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    slot_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(delta_val); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(chk_word));
    item_val = (uint16_t)(acc);
    mode_val = (uint16_t)(0U);
    acc = (uint16_t)(chk_word);
    bound_val = (uint16_t)(acc);
L_07B3:
    acc = (uint16_t)(bound_val);
    if ((int16_t)(acc) >= (int16_t)(item_val)) goto L_083A;
    acc = (uint16_t)(field_seg);
    field_off = (uint16_t)(acc);
L_07C1:
    acc = (uint16_t)(field_off);
    if ((int16_t)(acc) >= (int16_t)(next_idx)) goto L_0831;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x24U))) != (uint16_t)(0U)) goto L_0812;
    acc = (uint16_t)(mode_val);
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x36U))));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x38U)));
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x34U));
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xB49U);
    acc = panel_ui_send_ipc_msg_reset(acc, 0xD222U, field_off, bound_val, byte_val, slot_val, acc, acc, acc, state_val, mem_rd16(data_seg, (uint16_t)(dst_off + 0x32U)), acc, flags_arg, acc);
    goto L_0826;
L_0812:
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mode_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x36U))));
    data_seg = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x38U)));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xFFFFU));
L_0826:
    mode_val = (uint16_t)((uint16_t)(mode_val) + 1U);
    acc = (uint16_t)(byte_val);
    field_off = (uint16_t)((uint16_t)(field_off) + (uint16_t)(acc));
    goto L_07C1;
L_0831:
    acc = (uint16_t)(slot_val);
    bound_val = (uint16_t)((uint16_t)(bound_val) + (uint16_t)(acc));
    goto L_07B3;
L_083A:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x24U))) == (uint16_t)(0U)) goto L_0846;
    goto L_090D;
L_0846:
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    tmp_word = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    loop_idx = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(4U)) goto L_0861;
    if ((uint16_t)(acc) != (uint16_t)(5U)) goto L_08C3;
L_0861:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(4U)) goto L_087D;
    acc = (uint16_t)(tmp_word);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU))));
    tmp_word = (uint16_t)(acc);
    acc = (uint16_t)(loop_idx);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU))));
    loop_idx = (uint16_t)(acc);
L_087D:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(tmp_word));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    entry_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(loop_idx));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    entry_seg = (uint16_t)(acc);
    acc = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = touch_grid_bind_region(mem_rd16(data_seg, dst_off), mem_rd16(0xD222U, 0xB44U), mem_rd16(0xD222U, 0xB46U), mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)), acc, tmp_word, loop_idx, entry_off, entry_seg, acc, acc, acc, acc);
    goto L_090D;
L_08C3:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(4U)) goto L_08DF;
    acc = (uint16_t)(tmp_word);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU))));
    tmp_word = (uint16_t)(acc);
    acc = (uint16_t)(loop_idx);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU))));
    loop_idx = (uint16_t)(acc);
L_08DF:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(tmp_word));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    entry_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(loop_idx));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    entry_seg = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = touch_grid_clear_region(mem_rd16(data_seg, dst_off), tmp_word, loop_idx, entry_off, acc);
L_090D:
    (void)saved_val;
    (void)work_word;
    (void)match_flag;
    (void)retry_cnt;
    return acc;
}

/**
 * @brief Dynamic panel allocator: Send IPC/VRTX notification message (reset)
 * @address D222:0913 (phys 0xD2B33, 198 bytes)
 */
uint16_t dyn_panel_send_ipc_msg_reset(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xD222U;
    uint16_t extra_seg = 0xD222U;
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
    uint16_t field_off = 0U;
    uint16_t field_seg = 0U;
    uint16_t byte_val = 0U;
    uint16_t next_idx = 0U;
    (void)mode_arg;
    (void)flags_arg;

    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    dst_off = (uint16_t)(mem_rd16(data_seg, src_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD222U, 0xB32U)));
    data_seg = (uint16_t)(mem_rd16(0xD222U, 0xB34U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(3U)) goto L_0963;
    dst_off = (uint16_t)(mem_rd16(0xD222U, 0xB36U));
    data_seg = mem_rd16(0xD222U, (uint16_t)(0xB36U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    next_idx = (uint16_t)(acc);
    byte_val = (uint16_t)(0xF004U);
    field_seg = (uint16_t)(7U);
    field_off = (uint16_t)(3U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1AU)));
    res_code = (uint16_t)(acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&next_idx);
    goto L_09C6;
L_0963:
    dst_off = (uint16_t)(mem_rd16(0xD222U, 0xB36U));
    data_seg = mem_rd16(0xD222U, (uint16_t)(0xB36U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    active_id = (uint16_t)(acc);
    retry_cnt = (uint16_t)(0xF004U);
    match_flag = (uint16_t)(0x10U);
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD222U, 0xB32U)));
    data_seg = (uint16_t)(mem_rd16(0xD222U, 0xB34U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    work_word = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1AU)));
    saved_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x12U)));
    entry_seg = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U)));
    entry_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U)));
    loop_idx = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x18U)));
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(0U);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x22U)));
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x16U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&active_id);
L_09C6:
    acc = (uint16_t)(0xF00CU);
    acc = ipc_send_msg(acc, acc, stack_seg, acc, acc);
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    (void)entry_off;
    (void)entry_seg;
    (void)saved_val;
    (void)work_word;
    (void)match_flag;
    (void)retry_cnt;
    (void)res_code;
    (void)field_off;
    (void)field_seg;
    (void)byte_val;
    return acc;
}

/**
 * @brief Dynamic panel allocator: Send IPC/VRTX notification message (setup)
 * @address D222:09D9 (phys 0xD2BF9, 239 bytes)
 */
uint16_t dyn_panel_send_ipc_msg_setup(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xD222U;
    uint16_t extra_seg = 0xD222U;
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
    uint16_t field_off = 0U;
    uint16_t field_seg = 0U;
    uint16_t byte_val = 0U;
    uint16_t next_idx = 0U;
    uint16_t delta_val = 0U;
    uint16_t bound_val = 0U;
    (void)mode_arg;
    (void)flags_arg;

    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    dst_off = (uint16_t)(mem_rd16(data_seg, src_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD222U, 0xB32U)));
    data_seg = (uint16_t)(mem_rd16(0xD222U, 0xB34U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(3U)) goto L_0A2A;
    dst_off = (uint16_t)(mem_rd16(0xD222U, 0xB36U));
    data_seg = mem_rd16(0xD222U, (uint16_t)(0xB36U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(0xF004U);
    tmp_word = (uint16_t)(7U);
    state_val = (uint16_t)(3U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1CU)));
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    goto L_0AB5;
L_0A2A:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x12U))) == (uint16_t)(0U)) goto L_0A36;
    goto L_0AC2;
L_0A36:
    dst_off = (uint16_t)(mem_rd16(0xD222U, 0xB36U));
    data_seg = mem_rd16(0xD222U, (uint16_t)(0xB36U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    bound_val = (uint16_t)(acc);
    delta_val = (uint16_t)(0xF004U);
    next_idx = (uint16_t)(0x11U);
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD222U, 0xB32U)));
    data_seg = (uint16_t)(mem_rd16(0xD222U, 0xB34U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    byte_val = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1CU)));
    field_seg = (uint16_t)(acc);
    field_off = (uint16_t)(0xFEU);
    res_code = (uint16_t)(2U);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU)));
    active_id = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U)));
    retry_cnt = (uint16_t)(acc);
    match_flag = (uint16_t)(0U);
    work_word = (uint16_t)(0U);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1EU)));
    saved_val = (uint16_t)(acc);
    acc = (uint16_t)(0x20U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = memset_bytes(acc, stack_seg, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x1EU)));
    acc = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1EU)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x18U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&bound_val);
L_0AB5:
    acc = (uint16_t)(0xF00CU);
    acc = ipc_send_msg(acc, acc, stack_seg, acc, acc);
L_0AC2:
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    (void)saved_val;
    (void)work_word;
    (void)match_flag;
    (void)retry_cnt;
    (void)active_id;
    (void)res_code;
    (void)field_off;
    (void)field_seg;
    (void)byte_val;
    (void)next_idx;
    (void)delta_val;
    return acc;
}

/**
 * @brief Dynamic panel allocator: Execute subsystem operation
 * @address D222:0AC8 (phys 0xD2CE8, 99 bytes)
 */
uint16_t dyn_panel_handle_operation(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xD222U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    uint16_t saved_val = 0U;
    (void)mode_arg;
    (void)flags_arg;

    dst_off = (uint16_t)(mem_rd16(0xD222U, 0xB36U));
    data_seg = mem_rd16(0xD222U, (uint16_t)(0xB36U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U)));
    loop_idx = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU)));
    tmp_word = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U)));
    state_val = (uint16_t)(acc);
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    dst_off = (uint16_t)(mem_rd16(data_seg, src_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD222U, 0xB32U)));
    data_seg = (uint16_t)(mem_rd16(0xD222U, 0xB34U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(3U)) goto L_0B13;
    cur_val = (uint16_t)(0U);
    goto L_0B18;
L_0B13:
    cur_val = (uint16_t)(1U);
L_0B18:
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = common_rom_fad2_0051_fn(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    (void)entry_off;
    (void)entry_seg;
    return acc;
}

/**
 * @brief Softkey bar controller: Dispatch IPC/queue event via jump table
 * @address D2D7:0000 (phys 0xD2D70, 541 bytes)
 */
uint16_t softkey_ui_dispatch_ipc_event(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xD2D7U;
    uint16_t extra_seg = 0xD2D7U;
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
    uint16_t field_off = 0U;
    uint16_t field_seg = 0U;

    dst_off = (uint16_t)(mem_rd16(0xD2D7U, 0x5E2U));
    data_seg = mem_rd16(0xD2D7U, (uint16_t)(0x5E2U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    field_seg = (uint16_t)(acc);
    field_off = (uint16_t)(0xF004U);
    res_code = (uint16_t)(0x18U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&field_seg);
    acc = (uint16_t)(0xF00CU);
    acc = ipc_send_msg(acc, acc, stack_seg, acc, acc);
    cur_val = (uint16_t)(0U);
L_003A:
    if ((int16_t)(cur_val) < (int16_t)(6U)) goto L_0043;
    goto L_01F9;
L_0043:
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD2D7U, 0x5EAU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD2D7U, 0x5E6U)));
    data_seg = (uint16_t)(mem_rd16(0xD2D7U, 0x5E8U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(hi_word));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_006B;
L_0066:
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_003A;
L_006B:
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x12U)));
    data_seg = mem_rd16(extra_seg, (uint16_t)((uint16_t)(src_off + 0x12U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    saved_val = (uint16_t)(acc);
    entry_seg = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x18U))));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_008F;
    active_id = (uint16_t)(1U);
    goto L_0099;
L_008F:
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xEU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xEU) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x16U))));
    active_id = (uint16_t)(acc);
L_0099:
    if ((uint16_t)(active_id) != (uint16_t)(0U)) goto L_0115;
    if ((uint16_t)(cur_val) != (uint16_t)(4U)) goto L_00B0;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U)));
    retry_cnt = (uint16_t)(acc);
    goto L_00B5;
L_00B0:
    retry_cnt = (uint16_t)(5U);
L_00B5:
    acc = dyn_panel_dispatch_ipc_event(cur_val);
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD2D7U, 0x5EAU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD2D7U, 0x5E6U)));
    data_seg = (uint16_t)(mem_rd16(0xD2D7U, 0x5E8U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)));
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(hi_word));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0066;
L_00E4:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x6U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x6U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U))));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_00F1;
    goto L_0066;
L_00F1:
    acc = panel_ui_dispatch_ipc_event(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)), retry_cnt);
    acc = (uint16_t)(tmp_word);
    hi_word = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(6U));
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    goto L_00E4;
L_0115:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0159;
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(4U)) goto L_012F;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U)));
    retry_cnt = (uint16_t)(acc);
    goto L_0134;
L_012F:
    retry_cnt = (uint16_t)(5U);
L_0134:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xEU) + 2U));
    acc = dyn_panel_dispatch_ipc_event(mem_rd16(data_seg, dst_off));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xAU) + 2U));
    acc = panel_ui_dispatch_ipc_event(dst_off, loop_idx, mem_rd16(data_seg, (uint16_t)(dst_off + 0x1U)), retry_cnt);
    goto L_0066;
L_0159:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x22U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x24U)));
L_0162:
    match_flag = (uint16_t)(acc);
    work_word = (uint16_t)(hi_word);
L_0168:
    acc = (uint16_t)(match_flag);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(work_word));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0173;
    goto L_0066;
L_0173:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x12U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    if ((uint16_t)(acc) != (uint16_t)(3U)) goto L_0181;
    goto L_0066;
L_0181:
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    if ((uint16_t)(acc) > (uint16_t)(4U)) goto L_01F1;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 1U: goto L_01B8;
        case 2U: goto L_01F1;
        case 3U: goto L_01CB;
        case 4U: goto L_01DE;
        default: break;
    }
    acc = rom_far_call(0xF101U, 0xB801U);
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(count));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(base));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(dst_off));
    if ((uint16_t)(dst_off) == 0U) return acc;
    acc = softkey_ui_send_ipc_msg(match_flag, work_word, saved_val, 0U);
L_01AB:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x12U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    goto L_0162;
L_01B8:
    acc = softkey_ui_update_touch_field(match_flag, work_word, saved_val, entry_seg);
    goto L_01AB;
L_01CB:
    acc = softkey_ui_update_touch_field_reset(match_flag, work_word, saved_val, entry_seg);
    goto L_01AB;
L_01DE:
    acc = softkey_ui_send_ipc_msg_init(match_flag, work_word, saved_val, entry_seg);
    goto L_01AB;
L_01F1:
    acc = fatal_panic_vector();
    goto L_0168;
L_01F9:
    res_code = (uint16_t)(6U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&field_seg);
    acc = (uint16_t)(0xF00CU);
    acc = ipc_send_msg(acc, acc, stack_seg, acc, acc);
    (void)entry_off;
    (void)res_code;
    (void)field_off;
    return acc;
}

/**
 * @brief Softkey bar controller: Send IPC/VRTX notification message
 * @address D2D7:021D (phys 0xD2F8D, 308 bytes)
 */
uint16_t softkey_ui_send_ipc_msg(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xD2D7U;
    uint16_t extra_seg = 0xD2D7U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x12U)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U))));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0237;
    cur_val = (uint16_t)(1U);
    goto L_024A;
L_0237:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x12U))), mem_rd16(data_seg, (uint16_t)(dst_off + 0x44U)));
    cur_val = (uint16_t)(acc);
L_024A:
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_029F;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U)));
    if ((uint16_t)(acc) == (uint16_t)(1U)) goto L_025E;
    goto L_034B;
L_025E:
    acc = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(0xD2D7U, 0x5ECU));
    data_seg = mem_rd16(0xD2D7U, (uint16_t)(0x5ECU + 2U));
    acc = vrtx_qaccept_or_pend(mem_rd16(data_seg, dst_off), acc);
    acc = dyn_panel_send_ipc_msg(mode_arg, flags_arg, idx_arg);
    dst_off = (uint16_t)(mem_rd16(0xD2D7U, 0x5ECU));
    data_seg = mem_rd16(0xD2D7U, (uint16_t)(0x5ECU + 2U));
    acc = vrtx_qsignal(mem_rd16(data_seg, dst_off));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)(0U));
    goto L_034B;
L_029F:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x18U)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1AU))));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_02B1;
    state_val = (uint16_t)(1U);
    goto L_02C4;
L_02B1:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x18U))), mem_rd16(data_seg, (uint16_t)(dst_off + 0x44U)));
    state_val = (uint16_t)(acc);
L_02C4:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1EU)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x20U))));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_02D6;
    tmp_word = (uint16_t)(1U);
    goto L_02E9;
L_02D6:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x1EU))), mem_rd16(data_seg, (uint16_t)(dst_off + 0x44U)));
    tmp_word = (uint16_t)(acc);
L_02E9:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U))) == (uint16_t)(0U)) goto L_030F;
    acc = (uint16_t)(state_val);
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1CU)))) goto L_030F;
    acc = (uint16_t)(tmp_word);
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x22U)))) goto L_030F;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x46U)));
    if ((uint16_t)(acc) == (uint16_t)(3U)) goto L_030F;
    if ((uint16_t)(acc) != (uint16_t)(4U)) goto L_034B;
L_030F:
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x48U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(cur_val);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)(acc));
    acc = (uint16_t)(state_val);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1CU), (uint16_t)(acc));
    acc = (uint16_t)(tmp_word);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x22U), (uint16_t)(acc));
    acc = panel_ui_dispatch_ipc_event_init(idx_arg, val_arg, src_off);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)(1U));
L_034B:
    return acc;
}

/**
 * @brief Softkey bar controller: Update touchscreen/softkey menu field
 * @address D2D7:0351 (phys 0xD30C1, 131 bytes)
 */
uint16_t softkey_ui_update_touch_field(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xD2D7U;
    uint16_t extra_seg = 0xD2D7U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    (void)mode_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x12U)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U))));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0369;
    cur_val = (uint16_t)(1U);
    goto L_037C;
L_0369:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x12U))), mem_rd16(data_seg, (uint16_t)(dst_off + 0x48U)));
    cur_val = (uint16_t)(acc);
L_037C:
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_03A9;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U)));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_03CE;
    acc = dyn_panel_send_ipc_msg_init(dst_off, flags_arg, idx_arg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)(0U));
    goto L_03CE;
L_03A9:
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x32U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(acc));
    acc = panel_ui_copy_text_field(dst_off, val_arg, src_off);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)(1U));
L_03CE:
    return acc;
}

/**
 * @brief Softkey bar controller: Update touchscreen/softkey menu field (init)
 * @address D2D7:03D4 (phys 0xD3144, 209 bytes)
 */
uint16_t softkey_ui_update_touch_field_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xD2D7U;
    uint16_t extra_seg = 0xD2D7U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    (void)idx_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU))));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_03EE;
    cur_val = (uint16_t)(1U);
    goto L_0401;
L_03EE:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x8U))), mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU)));
    cur_val = (uint16_t)(acc);
L_0401:
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_0431;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    if ((uint16_t)(acc) == (uint16_t)(1U)) goto L_0415;
    goto L_049F;
L_0415:
    acc = dyn_panel_send_ipc_msg_reset(dst_off, flags_arg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(0U));
    goto L_049F;
L_0431:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU))) == (uint16_t)(0U)) goto L_047A;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1EU)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x20U))));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_049F;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x22U)));
    tmp_word = (uint16_t)(acc);
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x1EU))), mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU)));
    state_val = (uint16_t)(acc);
    if ((uint16_t)(acc) == (uint16_t)(tmp_word)) goto L_049F;
    acc = dyn_panel_send_ipc_msg_reset(mode_arg, flags_arg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(state_val);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x22U), (uint16_t)(acc));
L_047A:
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x1AU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(acc));
    acc = panel_ui_send_ipc_msg(dst_off, val_arg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(1U));
L_049F:
    return acc;
}

/**
 * @brief Softkey bar controller: Update touchscreen/softkey menu field (reset)
 * @address D2D7:04A5 (phys 0xD3215, 153 bytes)
 */
uint16_t softkey_ui_update_touch_field_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xD2D7U;
    uint16_t extra_seg = 0xD2D7U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    (void)mode_arg;
    (void)idx_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU))));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_04BD;
    cur_val = (uint16_t)(1U);
    goto L_04D0;
L_04BD:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x8U))), mem_rd16(data_seg, (uint16_t)(dst_off + 0x18U)));
    cur_val = (uint16_t)(acc);
L_04D0:
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_04FD;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0538;
    acc = dyn_panel_send_ipc_msg_setup(dst_off, flags_arg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(0U));
    goto L_0538;
L_04FD:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU))) == (uint16_t)(0U)) goto L_0513;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1AU)));
    if ((uint16_t)(acc) == (uint16_t)(3U)) goto L_0513;
    if ((uint16_t)(acc) != (uint16_t)(4U)) goto L_0538;
L_0513:
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x1CU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(acc));
    acc = panel_ui_dispatch_ipc_event_reset(dst_off, val_arg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(1U));
L_0538:
    return acc;
}

/**
 * @brief Softkey bar controller: Send IPC/VRTX notification message (init)
 * @address D2D7:053E (phys 0xD32AE, 163 bytes)
 */
uint16_t softkey_ui_send_ipc_msg_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xD2D7U;
    uint16_t extra_seg = 0xD2D7U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U))));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0556;
    cur_val = (uint16_t)(1U);
    goto L_0569;
L_0556:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x6U))), mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    cur_val = (uint16_t)(acc);
L_0569:
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_05B8;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU))) == (uint16_t)(0U)) goto L_05DB;
    acc = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(0xD2D7U, 0x5ECU));
    data_seg = mem_rd16(0xD2D7U, (uint16_t)(0x5ECU + 2U));
    acc = vrtx_qaccept_or_pend(mem_rd16(data_seg, dst_off), acc);
    acc = dyn_panel_handle_operation(mode_arg, flags_arg);
    dst_off = (uint16_t)(mem_rd16(0xD2D7U, 0x5ECU));
    data_seg = mem_rd16(0xD2D7U, (uint16_t)(0x5ECU + 2U));
    acc = vrtx_qsignal(mem_rd16(data_seg, dst_off));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xAU), (uint16_t)(0U));
    goto L_05DB;
L_05B8:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU))) != (uint16_t)(0U)) goto L_05DB;
    acc = panel_ui_send_ipc_msg_init(idx_arg, val_arg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xAU), (uint16_t)(1U));
L_05DB:
    return acc;
}

/**
 * @brief Touchscreen grid manager: Execute extended subsystem routine
 * @address D336:0182 (phys 0xD34E2, 531 bytes)
 */
uint16_t touch_grid_exec_routine(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg, uint16_t slot_arg, uint16_t len_arg, uint16_t status_arg, uint16_t mask_arg, uint16_t off_arg, uint16_t seg_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xD336U;
    uint16_t extra_seg = 0xD336U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    (void)idx_arg;
    (void)val_arg;
    (void)cmd_arg;
    (void)chan_arg;
    (void)slot_arg;
    (void)len_arg;
    (void)status_arg;
    (void)mask_arg;
    (void)off_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0U));
    cur_val = (uint16_t)(5U);
L_019B:
    if ((int16_t)(cur_val) >= (int16_t)(0U)) goto L_01A4;
    goto L_0345;
L_01A4:
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD336U, 0x41EU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD336U, 0x41AU)));
    data_seg = (uint16_t)(mem_rd16(0xD336U, 0x41CU));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD336U, 0x41EU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD336U, 0x41AU)));
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mem_rd16(data_seg, dst_off)));
    state_val = (uint16_t)(acc);
    if ((int16_t)(state_val) < (int16_t)(0U)) goto L_01F8;
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD336U, 0x41EU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD336U, 0x41AU)));
    acc = (uint16_t)(state_val);
    if ((int16_t)(acc) < (int16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)))) goto L_01FD;
L_01F8:
    cur_val = (uint16_t)((uint16_t)(cur_val) - 1U);
    goto L_019B;
L_01FD:
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD336U, 0x41EU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD336U, 0x41AU)));
    data_seg = (uint16_t)(mem_rd16(0xD336U, 0x41CU));
    acc = (uint16_t)(flags_arg);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U))));
    tmp_word = (uint16_t)(acc);
    if ((int16_t)(tmp_word) < (int16_t)(0U)) goto L_01F8;
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD336U, 0x41EU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD336U, 0x41AU)));
    acc = (uint16_t)(tmp_word);
    if ((int16_t)(acc) >= (int16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)))) goto L_01F8;
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD336U, 0x41EU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD336U, 0x41AU)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(tmp_word); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(state_val));
    loop_idx = (uint16_t)(acc);
    dst_off = (uint16_t)(loop_idx);
    SET_LO(count, 4U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(entry_seg));
    data_seg = (uint16_t)(entry_off);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U))));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_026A;
    goto L_030C;
L_026A:
    dst_off = (uint16_t)(loop_idx);
    SET_LO(count, 4U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(entry_seg));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    src_off = (uint16_t)(loop_idx);
    SET_LO(count, 4U);
    src_off = (uint16_t)((uint16_t)(src_off) << ((LO_BYTE(count)) & 0x1FU));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(entry_seg));
    extra_seg = (uint16_t)(entry_off);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x12U) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x6U)));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    src_off = (uint16_t)(loop_idx);
    SET_LO(count, 4U);
    src_off = (uint16_t)((uint16_t)(src_off) << ((LO_BYTE(count)) & 0x1FU));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(entry_seg));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x16U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x16U) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x8U)));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    src_off = (uint16_t)(entry_seg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1AU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x1AU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    src_off = (uint16_t)(loop_idx);
    SET_LO(count, 4U);
    src_off = (uint16_t)((uint16_t)(src_off) << ((LO_BYTE(count)) & 0x1FU));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(entry_seg));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x22U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x22U) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0xAU)));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    src_off = (uint16_t)(loop_idx);
    SET_LO(count, 4U);
    src_off = (uint16_t)((uint16_t)(src_off) << ((LO_BYTE(count)) & 0x1FU));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(entry_seg));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x26U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x26U) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0xCU)));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    src_off = (uint16_t)(loop_idx);
    SET_LO(count, 4U);
    src_off = (uint16_t)((uint16_t)(src_off) << ((LO_BYTE(count)) & 0x1FU));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(entry_seg));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x2AU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x2AU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0xEU)));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    src_off = (uint16_t)(loop_idx);
    SET_LO(count, 4U);
    src_off = (uint16_t)((uint16_t)(src_off) << ((LO_BYTE(count)) & 0x1FU));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(entry_seg));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x2EU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x2EU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x10U)));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1EU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x1EU) + 2U));
    acc = (uint16_t)(cur_val);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    goto L_0345;
L_030C:
    dst_off = (uint16_t)(loop_idx);
    SET_LO(count, 4U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(entry_seg));
    data_seg = (uint16_t)(entry_off);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    if ((uint16_t)(hi_word) == (uint16_t)(mem_rd16(0xD336U, 0x422U))) goto L_0329;
    goto L_01F8;
L_0329:
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(0xD336U, 0x420U))) goto L_0333;
    goto L_01F8;
L_0333:
    acc = (uint16_t)(mem_rd16(0xD336U, 0x420U));
    hi_word = (uint16_t)(mem_rd16(0xD336U, 0x422U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
L_0345:
    if ((uint16_t)(seg_arg) == (uint16_t)(2U)) goto L_038F;
    dst_off = (uint16_t)(mem_rd16(0xD336U, 0x424U));
    data_seg = mem_rd16(0xD336U, (uint16_t)(0x424U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_038F;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_038F;
    if ((uint16_t)(cur_val) != (uint16_t)(3U)) goto L_037D;
    if ((uint16_t)(mode_arg) != (uint16_t)(0U)) goto L_037D;
    if ((uint16_t)(flags_arg) != (uint16_t)(0U)) goto L_037D;
    dst_off = (uint16_t)(mem_rd16(0xD336U, 0x428U));
    data_seg = mem_rd16(0xD336U, (uint16_t)(0x428U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(3U)) goto L_038F;
L_037D:
    acc = (uint16_t)(mem_rd16(0xD336U, 0x420U));
    hi_word = (uint16_t)(mem_rd16(0xD336U, 0x422U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
L_038F:
    return acc;
}

/**
 * @brief Touchscreen grid manager: Execute subsystem operation
 * @address D336:0395 (phys 0xD36F5, 133 bytes)
 */
uint16_t touch_grid_handle_operation(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xD336U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD336U, 0x41EU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD336U, 0x41AU)));
    data_seg = (uint16_t)(mem_rd16(0xD336U, 0x41CU));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD336U, 0x41EU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD336U, 0x41AU)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    entry_off = (uint16_t)(acc);
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD336U, 0x41EU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD336U, 0x41AU)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(entry_off); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(0U);
L_03F0:
    acc = (uint16_t)(cur_val);
    if ((int16_t)(acc) > (int16_t)(state_val)) goto L_0414;
    dst_off = (uint16_t)(cur_val);
    SET_LO(count, 4U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(loop_idx));
    data_seg = (uint16_t)(tmp_word);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(0U));
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_03F0;
L_0414:
    return acc;
}

/**
 * @brief Touchscreen event dispatcher: Dispatch operation via switch jump table
 * @address D379:0000 (phys 0xD3790, 1117 bytes)
 */
uint16_t touch_ui_dispatch_state(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xD379U;
    uint16_t extra_seg = 0xD379U;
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
    uint16_t field_off = 0U;
    uint16_t field_seg = 0U;
    uint16_t byte_val = 0U;
    uint16_t next_idx = 0U;
    uint16_t delta_val = 0U;
    uint16_t bound_val = 0U;
    uint16_t chk_word = 0U;
    uint16_t slot_val = 0U;
    uint16_t item_val = 0U;
    uint16_t mode_val = 0U;
    uint16_t flag_bits = 0U;
    uint16_t mask_val = 0U;
    uint16_t row_val = 0U;
    uint16_t col_val = 0U;
    uint16_t len_val = 0U;

    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x12U)));
    data_seg = mem_rd16(extra_seg, (uint16_t)((uint16_t)(src_off + 0x12U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U))));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0019;
    goto L_0457;
L_0019:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x12U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U)));
    len_val = (uint16_t)(acc);
    col_val = (uint16_t)(hi_word);
    acc = (uint16_t)(0x26U);
    dst_off = (uint16_t)(mem_rd16(0xD379U, 0x2008U));
    data_seg = mem_rd16(0xD379U, (uint16_t)(0x2008U + 2U));
    acc = common_rom_fbd8_0891_fn(mem_rd16(data_seg, dst_off), acc);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x36U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x36U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x1U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x4U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x6U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x3U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x5U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x8U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1AU), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1CU), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1EU), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x20U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2010U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD379U, 0x200CU)));
    data_seg = (uint16_t)(mem_rd16(0xD379U, 0x200EU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xAU), (uint16_t)(acc));
    saved_val = (uint16_t)(acc);
    tmp_word = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2010U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD379U, 0x200CU)));
    data_seg = (uint16_t)(mem_rd16(0xD379U, 0x200EU));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(acc));
    work_word = (uint16_t)(acc);
    loop_idx = (uint16_t)(acc);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x22U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x24U), (uint16_t)(0U));
    acc = (uint16_t)(mode_arg);
    hi_word = (uint16_t)(flags_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x16U));
    next_idx = (uint16_t)(acc);
    byte_val = (uint16_t)(hi_word);
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x22U));
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    retry_cnt = (uint16_t)(0U);
    match_flag = (uint16_t)(0U);
    res_code = (uint16_t)(0U);
    active_id = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&res_code);
    hi_word = (uint16_t)(stack_seg);
    field_seg = (uint16_t)(acc);
    field_off = (uint16_t)(hi_word);
L_014D:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x20U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x20U) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0U)) goto L_0158;
    goto L_03FB;
L_0158:
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    if ((uint16_t)(acc) > (uint16_t)(4U)) goto L_014D;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_0174;
        case 1U: goto L_01EA;
        case 2U: goto L_0277;
        case 3U: goto L_02FA;
        case 4U: goto L_037D;
        default: break;
    }
    if ((uint16_t)(acc) == (uint16_t)(0U)) return acc;
    (void)entry_off;
    (void)match_flag;
    (void)field_off;
    (void)col_val;
    (void)len_val;
    return rom_far_call(0xFA02U, 0x7701U);
    SET_HI(base, (uint8_t)(HI_BYTE(base)) + (uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x3U))));
L_0174:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2010U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD379U, 0x200CU)));
    data_seg = (uint16_t)(mem_rd16(0xD379U, 0x200EU));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2010U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD379U, 0x200CU)));
    data_seg = (uint16_t)(mem_rd16(0xD379U, 0x200EU));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = touch_ui_dispatch_state_init(next_idx, byte_val, acc, stack_seg, mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)), mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)), acc, stack_seg, acc, stack_seg);
    next_idx = (uint16_t)((uint16_t)(next_idx) + (uint16_t)(0x34U));
    goto L_014D;
L_01EA:
    acc = (uint16_t)(next_idx);
    hi_word = (uint16_t)(byte_val);
    bound_val = (uint16_t)(acc);
    delta_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2010U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD379U, 0x200CU)));
    data_seg = (uint16_t)(mem_rd16(0xD379U, 0x200EU));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2010U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD379U, 0x200CU)));
    data_seg = (uint16_t)(mem_rd16(0xD379U, 0x200EU));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = touch_ui_exec_routine(bound_val, delta_val, acc, stack_seg, mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)), mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)), acc, stack_seg, acc);
    acc = (uint16_t)(bound_val);
    hi_word = (uint16_t)(delta_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x2CU));
L_026E:
    next_idx = (uint16_t)(acc);
    byte_val = (uint16_t)(hi_word);
    goto L_014D;
L_0277:
    acc = (uint16_t)(next_idx);
    hi_word = (uint16_t)(byte_val);
    slot_val = (uint16_t)(acc);
    chk_word = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2010U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD379U, 0x200CU)));
    data_seg = (uint16_t)(mem_rd16(0xD379U, 0x200EU));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2010U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD379U, 0x200CU)));
    data_seg = (uint16_t)(mem_rd16(0xD379U, 0x200EU));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&field_seg);
    acc = touch_ui_dispatch_state_reset(slot_val, chk_word, acc, stack_seg, mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)), mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)), acc, stack_seg);
    acc = (uint16_t)(slot_val);
    hi_word = (uint16_t)(chk_word);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x16U));
    goto L_026E;
L_02FA:
    acc = (uint16_t)(next_idx);
    hi_word = (uint16_t)(byte_val);
    mode_val = (uint16_t)(acc);
    item_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2010U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD379U, 0x200CU)));
    data_seg = (uint16_t)(mem_rd16(0xD379U, 0x200EU));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2010U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD379U, 0x200CU)));
    data_seg = (uint16_t)(mem_rd16(0xD379U, 0x200EU));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = touch_ui_dispatch_state_setup(mode_val, item_val, acc, stack_seg, mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)), mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    acc = (uint16_t)(mode_val);
    hi_word = (uint16_t)(item_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x14U));
    goto L_026E;
L_037D:
    acc = (uint16_t)(next_idx);
    hi_word = (uint16_t)(byte_val);
    mask_val = (uint16_t)(acc);
    flag_bits = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2010U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD379U, 0x200CU)));
    data_seg = (uint16_t)(mem_rd16(0xD379U, 0x200EU));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2010U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xD379U, 0x200CU)));
    data_seg = (uint16_t)(mem_rd16(0xD379U, 0x200EU));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = touch_ui_dispatch_state_config(mask_val, flag_bits, acc, stack_seg, mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)), mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    acc = (uint16_t)(mask_val);
    hi_word = (uint16_t)(flag_bits);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xCU));
    goto L_026E;
L_03FB:
    acc = (uint16_t)(res_code);
    hi_word = (uint16_t)(active_id);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(4U)) goto L_0457;
    acc = (uint16_t)(saved_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2012U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    row_val = (uint16_t)(acc);
L_041E:
    acc = (uint16_t)(res_code);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(active_id));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0448;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x18U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x18U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U)));
    if ((int16_t)(acc) < (int16_t)(row_val)) goto L_0438;
    acc = (uint16_t)(row_val);
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)(acc));
L_0438:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x18U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x18U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    res_code = (uint16_t)(acc);
    active_id = (uint16_t)(hi_word);
    goto L_041E;
L_0448:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(saved_val);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x12U), (uint16_t)(acc));
    acc = (uint16_t)(work_word);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x10U), (uint16_t)(acc));
L_0457:
    (void)entry_off;
    (void)match_flag;
    (void)field_off;
    (void)col_val;
    (void)len_val;
    return acc;
}

/**
 * @brief Touchscreen event dispatcher: Dispatch operation via switch jump table (init)
 * @address D379:045D (phys 0xD3BED, 887 bytes)
 */
uint16_t touch_ui_dispatch_state_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg, uint16_t slot_arg, uint16_t len_arg, uint16_t status_arg, uint16_t mask_arg, uint16_t off_arg, uint16_t seg_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xD379U;
    uint16_t extra_seg = 0xD379U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    (void)idx_arg;
    (void)slot_arg;
    (void)len_arg;
    (void)status_arg;
    (void)mask_arg;
    (void)off_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U))));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_048D;
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x2U))), mem_rd16(data_seg, (uint16_t)(dst_off + 0x13U)));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_048D;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x1U))) != (uint8_t)(0U)) goto L_048D;
    goto L_07CE;
L_048D:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
    acc = (uint16_t)(0x54U);
    dst_off = (uint16_t)(mem_rd16(0xD379U, 0x2008U));
    data_seg = mem_rd16(0xD379U, (uint16_t)(0x2008U + 2U));
    acc = common_rom_fbd8_0891_fn(mem_rd16(data_seg, dst_off), acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(acc));
    acc = (uint16_t)(seg_arg);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x6U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x1U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x8U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x11U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x12U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x10U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x12U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x14U), (uint16_t)(hi_word));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(hi_word));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_051E;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)(1U));
    goto L_0534;
L_051E:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x12U))), mem_rd16(data_seg, (uint16_t)(dst_off + 0x13U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)(acc));
L_0534:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1AU), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1EU), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x20U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0xEU)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x26U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0xFU)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x28U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x10U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2AU), (uint16_t)(acc));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x13U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x44U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x19U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1BU)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2CU), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2EU), (uint16_t)(hi_word));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x34U), (uint16_t)(0xFFFFU));
    acc = (uint16_t)(0xEU);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x1EU));
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x36U));
    acc = memcpy_ds(acc, cur_val, acc, flags_arg, acc);
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x2CU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x46U), (uint16_t)(acc));
    acc = (uint16_t)(6U);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x2EU));
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x4EU));
    acc = memcpy_ds(acc, cur_val, acc, flags_arg, acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4CU), (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x18U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x24U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x15U)));
    /* cwde  */
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    if ((uint16_t)(acc) <= (uint16_t)(5U)) goto L_0612;
    goto L_0706;
L_0612:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 1U: goto L_063E;
        case 2U: goto L_065B;
        case 3U: goto L_068A;
        case 4U: goto L_06B6;
        case 5U: goto L_06C4;
        default: break;
    }
    /* daa  */
    base = (uint16_t)(extra_seg);
    SET_LO(acc, mem_rd8(data_seg, 0x6B6U));
    acc = (uint16_t)(mem_rd16(data_seg, 0x7EC5U));
    extra_seg = mem_rd16(data_seg, (uint16_t)(0x7EC5U + 2U));
    SET_LO(count, (uint8_t)(LO_BYTE(count)) | (uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off + 0x1645U))));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xAU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x17U)));
    /* cwde  */
    goto L_0700;
L_063E:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x16U)));
    /* cwde  */
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(val_arg));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xAU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x17U)));
    /* cwde  */
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(cmd_arg));
    goto L_0700;
L_065B:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x2AU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x2AU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U))));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_063E;
    src_off = (uint16_t)(mem_rd16(data_seg, dst_off));
    extra_seg = mem_rd16(data_seg, (uint16_t)(dst_off + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x16U)));
    /* cwde  */
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0xAU))));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xAU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x2AU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x2AU) + 2U));
    src_off = (uint16_t)(mem_rd16(data_seg, dst_off));
    extra_seg = mem_rd16(data_seg, (uint16_t)(dst_off + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x17U)));
    /* cwde  */
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0xCU))));
    goto L_0700;
L_068A:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x11U)));
    /* cwde  */
    src_off = (uint16_t)(acc);
    acc = (uint16_t)(chan_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(val_arg));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(src_off));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xAU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x2AU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x2AU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U))));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_06F2;
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1EU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x1EU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
L_06B1:
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    goto L_0703;
L_06B6:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(val_arg);
L_06BC:
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xAU), (uint16_t)(acc));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1EU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x1EU) + 2U));
    goto L_06B1;
L_06C4:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x2AU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x2AU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U))));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_06D9;
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1AU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x1AU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    goto L_06BC;
L_06D9:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1AU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x1AU) + 2U));
    acc = (uint16_t)(val_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(chan_arg));
    if ((int16_t)(acc) <= (int16_t)(mem_rd16(data_seg, dst_off))) goto L_06B6;
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1AU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x1AU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xAU), (uint16_t)(acc));
L_06F2:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x2AU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x2AU) + 2U));
    src_off = (uint16_t)(mem_rd16(data_seg, dst_off));
    extra_seg = mem_rd16(data_seg, (uint16_t)(dst_off + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1EU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x1EU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x10U))));
L_0700:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
L_0703:
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(acc));
L_0706:
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x11U)));
    /* cwde  */
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0xAU))));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1AU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x1AU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x12U)));
    /* cwde  */
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0xCU))));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1EU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x1EU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x22U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x22U) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1AU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x1AU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((int16_t)(acc) <= (int16_t)(mem_rd16(extra_seg, src_off))) goto L_0741;
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1AU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x1AU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x22U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x22U) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
L_0741:
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x26U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x26U) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1EU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x1EU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((int16_t)(acc) <= (int16_t)(mem_rd16(extra_seg, src_off))) goto L_0759;
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1EU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x1EU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x26U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x26U) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
L_0759:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x11U)));
    /* cwde  */
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2014U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    loop_idx = (uint16_t)(acc);
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x11U)));
    /* cwde  */
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2014U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    src_off = (uint16_t)(acc);
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x1DU)));
    /* cwde  */
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(src_off));
    /* cdq  */
    { int16_t d = (int16_t)(loop_idx); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    tmp_word = (uint16_t)(acc);
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x11U)));
    /* cwde  */
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(tmp_word); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2014U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    count = (uint16_t)(acc);
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x1DU)));
    /* cwde  */
    src_off = (uint16_t)(acc);
    src_off = (uint16_t)((uint16_t)(src_off) - (uint16_t)(count));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2014U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x30U), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(tmp_word));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x32U), (uint16_t)(acc));
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x2AU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x2AU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
L_07CE:
    (void)entry_off;
    return acc;
}

/**
 * @brief Touchscreen event dispatcher: Execute extended subsystem routine
 * @address D379:07D4 (phys 0xD3F64, 709 bytes)
 */
uint16_t touch_ui_exec_routine(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg, uint16_t slot_arg, uint16_t len_arg, uint16_t status_arg, uint16_t mask_arg, uint16_t off_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xD379U;
    uint16_t extra_seg = 0xD379U;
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
    (void)idx_arg;
    (void)chan_arg;
    (void)slot_arg;
    (void)len_arg;
    (void)status_arg;
    (void)mask_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U))));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0806;
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x13U)));
    /* cwde  */
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x2U))), acc);
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0806;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x1U))) != (uint8_t)(0U)) goto L_0806;
    goto L_0A93;
L_0806:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    match_flag = (uint16_t)(acc);
    work_word = (uint16_t)(hi_word);
    acc = (uint16_t)(0x4EU);
    dst_off = (uint16_t)(mem_rd16(0xD379U, 0x2008U));
    data_seg = mem_rd16(0xD379U, (uint16_t)(0x2008U + 2U));
    acc = common_rom_fbd8_0891_fn(mem_rd16(data_seg, dst_off), acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x12U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(acc));
    acc = (uint16_t)(off_arg);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x6U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x1U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x8U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0xEU)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xAU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0xFU)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x12U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x14U), (uint16_t)(hi_word));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(hi_word));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0897;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)(1U));
    goto L_08AF;
L_0897:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x13U)));
    /* cwde  */
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x12U))), acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)(acc));
L_08AF:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1AU), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1EU), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x20U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x13U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x48U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x14U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x26U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x15U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x28U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x18U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2AU), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2CU), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1AU)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1CU)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2EU), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x30U), (uint16_t)(hi_word));
    acc = (uint16_t)(0xEU);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x1EU));
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x3AU));
    acc = memcpy_ds(acc, cur_val, acc, flags_arg, acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4AU), (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x10U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x12U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x24U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x14U)));
    /* cwde  */
    work_word = (uint16_t)(acc);
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x10U)));
    /* cwde  */
    /* cdq  */
    { int16_t d = (int16_t)(work_word); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    tmp_word = (uint16_t)(acc);
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x1U))) != (uint8_t)(0U)) goto L_09B5;
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x15U)));
    /* cwde  */
    work_word = (uint16_t)(acc);
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x11U)));
    /* cwde  */
    /* cdq  */
    { int16_t d = (int16_t)(work_word); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    loop_idx = (uint16_t)(acc);
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x16U))));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(tmp_word));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    /* cdq  */
    { int16_t d = (int16_t)(tmp_word); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    entry_off = (uint16_t)(acc);
    if ((int16_t)(acc) <= (int16_t)(loop_idx)) goto L_09A9;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    goto L_09CA;
L_09A9:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x15U)));
    /* cwde  */
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(entry_off); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    goto L_09CE;
L_09B5:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x15U)));
    /* cwde  */
    work_word = (uint16_t)(acc);
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x11U)));
    /* cwde  */
    /* cdq  */
    { int16_t d = (int16_t)(work_word); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    loop_idx = (uint16_t)(acc);
L_09CA:
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x11U)));
    /* cwde  */
L_09CE:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x10U), (uint16_t)(acc));
    acc = (uint16_t)(loop_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(tmp_word); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    saved_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    dst_off = (uint16_t)(mem_rd16(0xD379U, 0x2008U));
    data_seg = mem_rd16(0xD379U, (uint16_t)(0x2008U + 2U));
    acc = common_rom_fbd8_0891_fn(mem_rd16(data_seg, dst_off), acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x36U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x38U), (uint16_t)(hi_word));
    entry_seg = (uint16_t)(0U);
L_09FD:
    acc = (uint16_t)(entry_seg);
    if ((int16_t)(acc) >= (int16_t)(saved_val)) goto L_0A1E;
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    dst_off = (uint16_t)(entry_seg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x36U))));
    data_seg = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x38U)));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    entry_seg = (uint16_t)((uint16_t)(entry_seg) + 1U);
    goto L_09FD;
L_0A1E:
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0xEU)));
    /* cwde  */
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0xEU))));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(val_arg));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1AU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x1AU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0xFU)));
    /* cwde  */
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x10U))));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(cmd_arg));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1EU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x1EU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x22U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x22U) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1AU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x1AU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((int16_t)(acc) <= (int16_t)(mem_rd16(extra_seg, src_off))) goto L_0A5F;
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1AU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x1AU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x22U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x22U) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
L_0A5F:
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x26U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x26U) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1EU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x1EU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((int16_t)(acc) <= (int16_t)(mem_rd16(extra_seg, src_off))) goto L_0A77;
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1EU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x1EU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x26U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x26U) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
L_0A77:
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x2AU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x2AU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
L_0A93:
    (void)match_flag;
    return acc;
}

/**
 * @brief Touchscreen event dispatcher: Dispatch operation via switch jump table (reset)
 * @address D379:0A99 (phys 0xD4229, 4616 bytes)
 */
uint16_t touch_ui_dispatch_state_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg, uint16_t slot_arg, uint16_t len_arg, uint16_t status_arg, uint16_t mask_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xD379U;
    uint16_t extra_seg = 0xD379U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t carry_bit = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    (void)flags_arg;
    (void)chan_arg;
    (void)slot_arg;
    (void)len_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U))));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0ACB;
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x6U)));
    /* cwde  */
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x2U))), acc);
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0ACB;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x1U))) != (uint8_t)(0U)) goto L_0ACB;
    goto L_1C9B;
L_0ACB:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x7U)));
    /* cwde  */
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    if ((uint16_t)(acc) <= (uint16_t)(5U)) goto L_0ADB;
    goto L_1C9B;
L_0ADB:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 1U: goto L_0C0E;
        case 2U: goto L_107F;
        case 3U: goto L_152B;
        case 4U: goto L_19D4;
        case 5U: goto L_1B0E;
        default: break;
    }
    /* lock or cl, byte ptr [0x7f0c] */
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off))) + (uint8_t)(HI_BYTE(count)) + carry_bit));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x19D4U) + carry_bit);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(frame_bp) - carry_bit);
    if ((int16_t)(acc) <= (int16_t)(0U)) goto L_0B01;
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    acc = (uint16_t)(0x24U);
L_0B01:
    dst_off = (uint16_t)(mem_rd16(0xD379U, 0x2008U));
    data_seg = mem_rd16(0xD379U, (uint16_t)(0x2008U + 2U));
    acc = common_rom_fbd8_0891_fn(mem_rd16(data_seg, dst_off), acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x10U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1CU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x15U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x22U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x11U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x13U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1EU), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x20U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x8U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xAU), (uint16_t)(hi_word));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(hi_word));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0B80;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(1U));
    goto L_0B98;
L_0B80:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x6U)));
    /* cwde  */
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x8U))), acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(acc));
L_0B98:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x1U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x6U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x6U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(acc));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x8U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x12U), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0xAU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x14U), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0xCU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0xEU)));
L_0BCE:
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(acc));
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
L_0BDF:
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
L_0BE2:
    acc = (uint16_t)(0x2C0U);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x18U))));
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(0xD379U, 0x2016U)); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1EU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x1EU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x22U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x22U) + 2U));
    if ((int16_t)(acc) > (int16_t)(mem_rd16(extra_seg, src_off))) goto L_0C00;
    goto L_1C9B;
L_0C00:
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1EU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x1EU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x22U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x22U) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    goto L_1C9B;
L_0C0E:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if (((mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U))) & (8U)) != 0U) goto L_0C1B;
    goto L_0D2F;
L_0C1B:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    acc = (uint16_t)(0x24U);
    dst_off = (uint16_t)(mem_rd16(0xD379U, 0x2008U));
    data_seg = mem_rd16(0xD379U, (uint16_t)(0x2008U + 2U));
    acc = common_rom_fbd8_0891_fn(mem_rd16(data_seg, dst_off), acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x10U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1CU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x15U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x22U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x11U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x13U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1EU), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x20U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x8U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xAU), (uint16_t)(hi_word));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(hi_word));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0CAB;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(1U));
    goto L_0CC3;
L_0CAB:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x6U)));
    /* cwde  */
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x8U))), acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(acc));
L_0CC3:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x1U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x6U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x6U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2012U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x12U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    src_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    SET_LO(count, 5U);
    src_off = (uint16_t)((uint16_t)(src_off) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)(0x2C0U);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(src_off));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x14U), (uint16_t)(acc));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x12U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U)));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0x20U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U)));
    if ((uint16_t)(acc) != (uint16_t)(0x2C0U)) goto L_0D21;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x14U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U))) - 1U));
L_0D21:
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
L_0D2F:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if (((mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U))) & (4U)) != 0U) goto L_0D3C;
    goto L_0E53;
L_0D3C:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    acc = (uint16_t)(0x24U);
    dst_off = (uint16_t)(mem_rd16(0xD379U, 0x2008U));
    data_seg = mem_rd16(0xD379U, (uint16_t)(0x2008U + 2U));
    acc = common_rom_fbd8_0891_fn(mem_rd16(data_seg, dst_off), acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x10U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1CU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x15U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x22U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x11U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x13U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1EU), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x20U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x8U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xAU), (uint16_t)(hi_word));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(hi_word));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0DCC;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(1U));
    goto L_0DE4;
L_0DCC:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x6U)));
    /* cwde  */
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x8U))), acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(acc));
L_0DE4:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x1U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x6U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x6U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2012U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x32U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x12U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    src_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    SET_LO(count, 5U);
    src_off = (uint16_t)((uint16_t)(src_off) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)(0x2C0U);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(src_off));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x14U), (uint16_t)(acc));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x12U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U)));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0x20U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U)));
    if ((uint16_t)(acc) != (uint16_t)(0x2C0U)) goto L_0E45;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x14U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U))) - 1U));
L_0E45:
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
L_0E53:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if (((mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U))) & (2U)) != 0U) goto L_0E60;
    goto L_0F74;
L_0E60:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    acc = (uint16_t)(0x24U);
    dst_off = (uint16_t)(mem_rd16(0xD379U, 0x2008U));
    data_seg = mem_rd16(0xD379U, (uint16_t)(0x2008U + 2U));
    acc = common_rom_fbd8_0891_fn(mem_rd16(data_seg, dst_off), acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x10U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1CU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x15U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x22U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x11U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x13U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1EU), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x20U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x8U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xAU), (uint16_t)(hi_word));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(hi_word));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0EF0;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(1U));
    goto L_0F08;
L_0EF0:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x6U)));
    /* cwde  */
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x8U))), acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(acc));
L_0F08:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x1U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x6U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x6U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2012U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x12U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    src_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    SET_LO(count, 5U);
    src_off = (uint16_t)((uint16_t)(src_off) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)(0x2C0U);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(src_off));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x14U), (uint16_t)(acc));
    if ((uint16_t)(acc) != (uint16_t)(0x2C0U)) goto L_0F50;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x14U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U))) - 1U));
L_0F50:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x12U)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x32U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)(acc));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x14U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(acc));
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
L_0F74:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if (((mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U))) & (1U)) != 0U) goto L_0F81;
    goto L_0BDF;
L_0F81:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    acc = (uint16_t)(0x24U);
    dst_off = (uint16_t)(mem_rd16(0xD379U, 0x2008U));
    data_seg = mem_rd16(0xD379U, (uint16_t)(0x2008U + 2U));
    acc = common_rom_fbd8_0891_fn(mem_rd16(data_seg, dst_off), acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x10U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1CU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x15U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x22U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x11U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x13U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1EU), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x20U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x8U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xAU), (uint16_t)(hi_word));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(hi_word));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_1011;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(1U));
    goto L_1029;
L_1011:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x6U)));
    /* cwde  */
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x8U))), acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(acc));
L_1029:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x1U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x6U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x6U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2012U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x12U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    src_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    SET_LO(count, 5U);
    src_off = (uint16_t)((uint16_t)(src_off) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)(0x2C0U);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(src_off));
L_1063:
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0x20U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x14U), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x12U)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x32U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)(acc));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
L_1078:
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x14U)));
    goto L_0BCE;
L_107F:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if (((mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U))) & (8U)) != 0U) goto L_108C;
    goto L_11B5;
L_108C:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    acc = (uint16_t)(0x24U);
    dst_off = (uint16_t)(mem_rd16(0xD379U, 0x2008U));
    data_seg = mem_rd16(0xD379U, (uint16_t)(0x2008U + 2U));
    acc = common_rom_fbd8_0891_fn(mem_rd16(data_seg, dst_off), acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x10U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1CU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x15U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x22U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x11U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x13U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1EU), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x20U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x8U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xAU), (uint16_t)(hi_word));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(hi_word));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_111C;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(1U));
    goto L_1134;
L_111C:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x6U)));
    /* cwde  */
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x8U))), acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(acc));
L_1134:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x1U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x6U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x6U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2012U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    src_off = (uint16_t)(acc);
    acc = (uint16_t)(idx_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2012U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(src_off));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x12U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    base = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    SET_LO(count, 5U);
    base = (uint16_t)((uint16_t)(base) << ((LO_BYTE(count)) & 0x1FU));
    src_off = (uint16_t)(val_arg);
    SET_LO(count, 5U);
    src_off = (uint16_t)((uint16_t)(src_off) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)(0x2C0U);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(src_off));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(base));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x14U), (uint16_t)(acc));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x12U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U)));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0x20U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U)));
    if ((uint16_t)(acc) != (uint16_t)(0x2C0U)) goto L_11A7;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x14U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U))) - 1U));
L_11A7:
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
L_11B5:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if (((mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U))) & (4U)) != 0U) goto L_11C2;
    goto L_12EE;
L_11C2:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    acc = (uint16_t)(0x24U);
    dst_off = (uint16_t)(mem_rd16(0xD379U, 0x2008U));
    data_seg = mem_rd16(0xD379U, (uint16_t)(0x2008U + 2U));
    acc = common_rom_fbd8_0891_fn(mem_rd16(data_seg, dst_off), acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x10U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1CU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x15U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x22U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x11U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x13U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1EU), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x20U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x8U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xAU), (uint16_t)(hi_word));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(hi_word));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_1252;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(1U));
    goto L_126A;
L_1252:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x6U)));
    /* cwde  */
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x8U))), acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(acc));
L_126A:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x1U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x6U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x6U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2012U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    src_off = (uint16_t)(acc);
    acc = (uint16_t)(idx_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2012U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(src_off));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x32U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x12U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    base = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    SET_LO(count, 5U);
    base = (uint16_t)((uint16_t)(base) << ((LO_BYTE(count)) & 0x1FU));
    src_off = (uint16_t)(val_arg);
    SET_LO(count, 5U);
    src_off = (uint16_t)((uint16_t)(src_off) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)(0x2C0U);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(src_off));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(base));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x14U), (uint16_t)(acc));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x12U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U)));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0x20U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U)));
    if ((uint16_t)(acc) != (uint16_t)(0x2C0U)) goto L_12E0;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x14U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U))) - 1U));
L_12E0:
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
L_12EE:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if (((mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U))) & (2U)) != 0U) goto L_12FB;
    goto L_1424;
L_12FB:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    acc = (uint16_t)(0x24U);
    dst_off = (uint16_t)(mem_rd16(0xD379U, 0x2008U));
    data_seg = mem_rd16(0xD379U, (uint16_t)(0x2008U + 2U));
    acc = common_rom_fbd8_0891_fn(mem_rd16(data_seg, dst_off), acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x10U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1CU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x15U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x22U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x11U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x13U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1EU), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x20U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x8U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xAU), (uint16_t)(hi_word));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(hi_word));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_138B;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(1U));
    goto L_13A3;
L_138B:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x6U)));
    /* cwde  */
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x8U))), acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(acc));
L_13A3:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x1U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x6U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x6U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2012U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    src_off = (uint16_t)(acc);
    acc = (uint16_t)(idx_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2012U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(src_off));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x12U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    base = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    SET_LO(count, 5U);
    base = (uint16_t)((uint16_t)(base) << ((LO_BYTE(count)) & 0x1FU));
    src_off = (uint16_t)(val_arg);
    SET_LO(count, 5U);
    src_off = (uint16_t)((uint16_t)(src_off) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)(0x2C0U);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(src_off));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(base));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x14U), (uint16_t)(acc));
    if ((uint16_t)(acc) != (uint16_t)(0x2C0U)) goto L_1400;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x14U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U))) - 1U));
L_1400:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x12U)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x32U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)(acc));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x14U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(acc));
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
L_1424:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if (((mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U))) & (1U)) != 0U) goto L_1431;
    goto L_0BDF;
L_1431:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    acc = (uint16_t)(0x24U);
    dst_off = (uint16_t)(mem_rd16(0xD379U, 0x2008U));
    data_seg = mem_rd16(0xD379U, (uint16_t)(0x2008U + 2U));
    acc = common_rom_fbd8_0891_fn(mem_rd16(data_seg, dst_off), acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x10U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1CU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x15U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x22U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x11U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x13U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1EU), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x20U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x8U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xAU), (uint16_t)(hi_word));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(hi_word));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_14C1;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(1U));
    goto L_14D9;
L_14C1:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x6U)));
    /* cwde  */
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x8U))), acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(acc));
L_14D9:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x1U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x6U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x6U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2012U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    src_off = (uint16_t)(acc);
    acc = (uint16_t)(idx_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2012U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(src_off));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x12U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    base = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    SET_LO(count, 5U);
    base = (uint16_t)((uint16_t)(base) << ((LO_BYTE(count)) & 0x1FU));
    src_off = (uint16_t)(val_arg);
    SET_LO(count, 5U);
    src_off = (uint16_t)((uint16_t)(src_off) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)(0x2C0U);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(src_off));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(base));
    goto L_1063;
L_152B:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if (((mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U))) & (8U)) != 0U) goto L_1538;
    goto L_1658;
L_1538:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    acc = (uint16_t)(0x24U);
    dst_off = (uint16_t)(mem_rd16(0xD379U, 0x2008U));
    data_seg = mem_rd16(0xD379U, (uint16_t)(0x2008U + 2U));
    acc = common_rom_fbd8_0891_fn(mem_rd16(data_seg, dst_off), acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x10U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1CU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x15U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x22U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x11U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x13U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1EU), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x20U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x8U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xAU), (uint16_t)(hi_word));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(hi_word));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_15C8;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(1U));
    goto L_15E0;
L_15C8:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x6U)));
    /* cwde  */
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x8U))), acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(acc));
L_15E0:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x1U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x6U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x6U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x26U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x26U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2012U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x12U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x26U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x26U) + 2U));
    src_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    SET_LO(count, 5U);
    src_off = (uint16_t)((uint16_t)(src_off) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)(0x2C0U);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(src_off));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x14U), (uint16_t)(acc));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x12U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x26U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x26U) + 2U));
    src_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U)));
    SET_LO(count, 5U);
    src_off = (uint16_t)((uint16_t)(src_off) << ((LO_BYTE(count)) & 0x1FU));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U)));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U)));
    if ((uint16_t)(acc) != (uint16_t)(0x2C0U)) goto L_164A;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x14U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U))) - 1U));
L_164A:
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
L_1658:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if (((mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U))) & (4U)) != 0U) goto L_1665;
    goto L_1791;
L_1665:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    acc = (uint16_t)(0x24U);
    dst_off = (uint16_t)(mem_rd16(0xD379U, 0x2008U));
    data_seg = mem_rd16(0xD379U, (uint16_t)(0x2008U + 2U));
    acc = common_rom_fbd8_0891_fn(mem_rd16(data_seg, dst_off), acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x10U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1CU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x15U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x22U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x11U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x13U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1EU), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x20U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x8U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xAU), (uint16_t)(hi_word));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(hi_word));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_16F5;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(1U));
    goto L_170D;
L_16F5:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x6U)));
    /* cwde  */
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x8U))), acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(acc));
L_170D:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x1U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x6U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x6U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x26U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x26U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2012U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    src_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2012U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(src_off));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x12U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x26U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x26U) + 2U));
    src_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    SET_LO(count, 5U);
    src_off = (uint16_t)((uint16_t)(src_off) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)(0x2C0U);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(src_off));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x14U), (uint16_t)(acc));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x12U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x26U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x26U) + 2U));
    src_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U)));
    SET_LO(count, 5U);
    src_off = (uint16_t)((uint16_t)(src_off) << ((LO_BYTE(count)) & 0x1FU));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U)));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U)));
    if ((uint16_t)(acc) != (uint16_t)(0x2C0U)) goto L_1783;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x14U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U))) - 1U));
L_1783:
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
L_1791:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if (((mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U))) & (2U)) != 0U) goto L_179E;
    goto L_18BB;
L_179E:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    acc = (uint16_t)(0x24U);
    dst_off = (uint16_t)(mem_rd16(0xD379U, 0x2008U));
    data_seg = mem_rd16(0xD379U, (uint16_t)(0x2008U + 2U));
    acc = common_rom_fbd8_0891_fn(mem_rd16(data_seg, dst_off), acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x10U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1CU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x15U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x22U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x11U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x13U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1EU), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x20U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x8U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xAU), (uint16_t)(hi_word));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(hi_word));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_182E;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(1U));
    goto L_1846;
L_182E:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x6U)));
    /* cwde  */
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x8U))), acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(acc));
L_1846:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x1U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x6U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x6U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x26U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x26U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2012U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x12U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x26U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x26U) + 2U));
    src_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    SET_LO(count, 5U);
    src_off = (uint16_t)((uint16_t)(src_off) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)(0x2C0U);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(src_off));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x14U), (uint16_t)(acc));
    if ((uint16_t)(acc) != (uint16_t)(0x2C0U)) goto L_188E;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x14U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U))) - 1U));
L_188E:
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x26U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x26U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2012U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x12U))));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x14U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(acc));
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
L_18BB:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if (((mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U))) & (1U)) != 0U) goto L_18C8;
    goto L_0BDF;
L_18C8:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    acc = (uint16_t)(0x24U);
    dst_off = (uint16_t)(mem_rd16(0xD379U, 0x2008U));
    data_seg = mem_rd16(0xD379U, (uint16_t)(0x2008U + 2U));
    acc = common_rom_fbd8_0891_fn(mem_rd16(data_seg, dst_off), acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x10U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1CU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x15U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x22U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x11U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x13U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1EU), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x20U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x8U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xAU), (uint16_t)(hi_word));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(hi_word));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_1958;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(1U));
    goto L_1970;
L_1958:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x6U)));
    /* cwde  */
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x8U))), acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(acc));
L_1970:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x1U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x6U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x6U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x26U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x26U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2012U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x12U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x26U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x26U) + 2U));
    base = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U)));
    SET_LO(count, 5U);
    base = (uint16_t)((uint16_t)(base) << ((LO_BYTE(count)) & 0x1FU));
    src_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    SET_LO(count, 5U);
    src_off = (uint16_t)((uint16_t)(src_off) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)(0x2C0U);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(src_off));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(base));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x14U), (uint16_t)(acc));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x26U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x26U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2012U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x12U))));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)(acc));
    goto L_1078;
L_19D4:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    acc = (uint16_t)(0x24U);
    dst_off = (uint16_t)(mem_rd16(0xD379U, 0x2008U));
    data_seg = mem_rd16(0xD379U, (uint16_t)(0x2008U + 2U));
    acc = common_rom_fbd8_0891_fn(mem_rd16(data_seg, dst_off), acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x10U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1CU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x15U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x22U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x11U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x13U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1EU), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x20U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x8U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xAU), (uint16_t)(hi_word));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(hi_word));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_1A64;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(1U));
    goto L_1A7C;
L_1A64:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x6U)));
    /* cwde  */
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x8U))), acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(acc));
L_1A7C:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x1U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x6U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x6U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(acc));
    acc = (uint16_t)(idx_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2012U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x12U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_1AC6;
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1EU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x1EU) + 2U));
    src_off = (uint16_t)(mem_rd16(data_seg, dst_off));
    SET_LO(count, 5U);
    src_off = (uint16_t)((uint16_t)(src_off) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)(0x2C0U);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(src_off));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0xAU))));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    goto L_1AD0;
L_1AC6:
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0xAU)));
L_1AD0:
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x14U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U)));
    if ((uint16_t)(acc) != (uint16_t)(0x2C0U)) goto L_1AE1;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x14U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U))) - 1U));
L_1AE1:
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(cmd_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2012U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x12U))));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x14U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(acc));
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    goto L_0BE2;
L_1B0E:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    acc = (uint16_t)(0x24U);
    dst_off = (uint16_t)(mem_rd16(0xD379U, 0x2008U));
    data_seg = mem_rd16(0xD379U, (uint16_t)(0x2008U + 2U));
    acc = common_rom_fbd8_0891_fn(mem_rd16(data_seg, dst_off), acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x10U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1CU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x11U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x13U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1EU), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x20U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x15U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x22U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x8U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xAU), (uint16_t)(hi_word));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(hi_word));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_1B9E;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(1U));
    goto L_1BB6;
L_1B9E:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x6U)));
    /* cwde  */
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x8U))), acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(acc));
L_1BB6:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x1U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x6U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x6U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(acc));
    acc = (uint16_t)(status_arg);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mask_arg));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_1C28;
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1AU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x1AU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2012U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x8U))));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x12U), (uint16_t)(acc));
    base = (uint16_t)(mode_arg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1EU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x1EU) + 2U));
    src_off = (uint16_t)(mem_rd16(data_seg, dst_off));
    SET_LO(count, 5U);
    src_off = (uint16_t)((uint16_t)(src_off) << ((LO_BYTE(count)) & 0x1FU));
    src_off = (uint16_t)((uint16_t)(src_off) - (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0xAU))));
    acc = (uint16_t)(0x2C0U);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(src_off));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x14U), (uint16_t)(acc));
    src_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1AU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x1AU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2012U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0xCU))));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1EU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x1EU) + 2U));
    src_off = (uint16_t)(mem_rd16(data_seg, dst_off));
    goto L_1C7A;
L_1C28:
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x26U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x26U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2012U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x8U))));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x12U), (uint16_t)(acc));
    base = (uint16_t)(mode_arg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x26U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x26U) + 2U));
    src_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    SET_LO(count, 5U);
    src_off = (uint16_t)((uint16_t)(src_off) << ((LO_BYTE(count)) & 0x1FU));
    src_off = (uint16_t)((uint16_t)(src_off) - (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0xAU))));
    acc = (uint16_t)(0x2C0U);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(src_off));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x14U), (uint16_t)(acc));
    src_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x26U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x26U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2012U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0xCU))));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x26U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x26U) + 2U));
    src_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
L_1C7A:
    SET_LO(count, 5U);
    src_off = (uint16_t)((uint16_t)(src_off) << ((LO_BYTE(count)) & 0x1FU));
    src_off = (uint16_t)((uint16_t)(src_off) - (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0xEU))));
    acc = (uint16_t)(0x2C0U);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(src_off));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(acc));
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
L_1C9B:
    (void)tmp_word;
    (void)loop_idx;
    return acc;
}

/**
 * @brief Touchscreen event dispatcher: Dispatch operation via switch jump table (setup)
 * @address D379:1CA1 (phys 0xD5431, 495 bytes)
 */
uint16_t touch_ui_dispatch_state_setup(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg, uint16_t slot_arg, uint16_t len_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xD379U;
    uint16_t extra_seg = 0xD379U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    (void)idx_arg;
    (void)chan_arg;
    (void)slot_arg;
    (void)len_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U))));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_1CD3;
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0xEU)));
    /* cwde  */
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x2U))), acc);
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_1CD3;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x1U))) != (uint8_t)(0U)) goto L_1CD3;
    goto L_1E8A;
L_1CD3:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    acc = (uint16_t)(0x24U);
    dst_off = (uint16_t)(mem_rd16(0xD379U, 0x2008U));
    data_seg = mem_rd16(0xD379U, (uint16_t)(0x2008U + 2U));
    acc = common_rom_fbd8_0891_fn(mem_rd16(data_seg, dst_off), acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0xCU)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x14U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0xDU)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0xFU)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1AU), (uint16_t)(acc));
    acc = (uint16_t)(4U);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x10U));
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x20U));
    acc = memcpy_ds(acc, hi_word, acc, flags_arg, acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x8U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xAU), (uint16_t)(hi_word));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(hi_word));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_1D7C;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(1U));
    goto L_1D94;
L_1D7C:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0xEU)));
    /* cwde  */
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x8U))), acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(acc));
L_1D94:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x1U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x6U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0xEU)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1EU), (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0xBU)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x12U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x6U)));
    /* cwde  */
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    if ((uint16_t)(acc) <= (uint16_t)(4U)) goto L_1DD0;
    goto L_1E57;
L_1DD0:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_1DE3;
        case 1U: goto L_1DF6;
        case 2U: goto L_1E16;
        case 3U: goto L_1E57;
        case 4U: goto L_1E3C;
        default: break;
    }
    if (count == 0U) return acc;
    mem_wr8(data_seg, dst_off, (uint8_t)(0U - (uint8_t)(mem_rd8(data_seg, dst_off))));
L_1DE3:
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x7U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x9U)));
    goto L_1E54;
L_1DF6:
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(val_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2014U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x7U))));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(acc));
    acc = (uint16_t)(cmd_arg);
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x9U))));
    goto L_1E54;
L_1E16:
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x26U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x26U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2014U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x7U))));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x26U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x26U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x9U))));
    goto L_1E51;
L_1E3C:
    acc = (uint16_t)(val_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2014U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1EU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x1EU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
L_1E51:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
L_1E54:
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x10U), (uint16_t)(acc));
L_1E57:
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U)));
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(0xD379U, 0x2018U)); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1EU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x1EU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x22U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x22U) + 2U));
    if ((int16_t)(acc) <= (int16_t)(mem_rd16(extra_seg, src_off))) goto L_1E8A;
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1EU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x1EU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x22U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x22U) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
L_1E8A:
    (void)tmp_word;
    (void)loop_idx;
    return acc;
}

/**
 * @brief Touchscreen event dispatcher: Dispatch operation via switch jump table (config)
 * @address D379:1E90 (phys 0xD5620, 376 bytes)
 */
uint16_t touch_ui_dispatch_state_config(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xD379U;
    uint16_t extra_seg = 0xD379U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    (void)mode_arg;
    (void)flags_arg;
    (void)cmd_arg;
    (void)chan_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    acc = (uint16_t)(0x18U);
    dst_off = (uint16_t)(mem_rd16(0xD379U, 0x2008U));
    data_seg = mem_rd16(0xD379U, (uint16_t)(0x2008U + 2U));
    acc = common_rom_fbd8_0891_fn(mem_rd16(data_seg, dst_off), acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x3U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x6U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x8U), (uint16_t)(hi_word));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(hi_word));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_1EFC;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xAU), (uint16_t)(1U));
    goto L_1F14;
L_1EFC:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x5U)));
    /* cwde  */
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x6U))), acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xAU), (uint16_t)(acc));
L_1F14:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x9U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x12U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0xAU)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x14U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0xBU)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x5U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x6U)));
    /* cwde  */
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    if ((uint16_t)(acc) <= (uint16_t)(4U)) goto L_1F58;
    goto L_1FF4;
L_1F58:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_1F6B;
        case 1U: goto L_1F81;
        case 2U: goto L_1FAC;
        case 3U: goto L_1FF4;
        case 4U: goto L_1FD9;
        default: break;
    }
    base = (uint16_t)((int16_t)(mem_rd16(data_seg, base)) * (int16_t)(0U));
    data_seg = (uint16_t)(0U);
    SET_LO(acc, mem_rd8(data_seg, src_off)); src_off = (uint16_t)(src_off + 1U);
    data_seg = (uint16_t)(0U);
    /* hlt  */
    data_seg = (uint16_t)(0U);
    fpu_wr_f32(data_seg, base, fpu_pop());
L_1F6B:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x7U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x8U)));
    /* cwde  */
    goto L_1FEE;
L_1F81:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x7U)));
    /* cwde  */
    src_off = (uint16_t)(acc);
    acc = (uint16_t)(idx_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2014U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(src_off));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x8U)));
    /* cwde  */
    src_off = (uint16_t)(acc);
    acc = (uint16_t)(val_arg);
L_1FA6:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(src_off));
    goto L_1FEE;
L_1FAC:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x7U)));
    /* cwde  */
    src_off = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x22U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x22U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2014U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(src_off));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x8U)));
    /* cwde  */
    src_off = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x22U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x22U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    goto L_1FA6;
L_1FD9:
    acc = (uint16_t)(idx_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xD379U, 0x2014U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1EU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x1EU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
L_1FEE:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x10U), (uint16_t)(acc));
L_1FF4:
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    (void)tmp_word;
    (void)loop_idx;
    return acc;
}
