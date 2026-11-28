/**
 * @file ext_diagnostics_dss_dtex.c
 * @brief Tektronix 11801 Executive Processor (EXP Bank 0) — Extended Diagnostics (DSS, DFW, DTEX & DMM).
 *
 * Idiomatic C99 reconstruction of all Extended Diagnostics routines (DSS, DFW, DTEX, DMM)
 * in ROM 0x80060..0x9B1FF (U240/U230). Complements ext_diagnostics.c.
 *
 * Functions reconstructed in this module: 177
 */

#include "bank0_internal.h"

/**
 * @brief Diagnostic subsystem supervisor: Execute subsystem operation
 * @address 800D:0000 (phys 0x800D0, 92 bytes)
 */
uint16_t dss_handle_operation(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x800DU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    acc = (uint16_t)(mem_rd16(0x800DU, 0x5CU));
    hi_word = (uint16_t)(mem_rd16(0x800DU, 0x5EU));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
L_0018:
    acc = (uint16_t)(mem_rd16(0x800DU, 0x5CU));
    hi_word = (uint16_t)(mem_rd16(0x800DU, 0x5EU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x7B0U));
    if ((uint16_t)(acc) <= (uint16_t)(state_val)) goto L_0056;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    acc = dfw_process_entry(acc);
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0048;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(1U));
    goto L_0050;
L_0048:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0U));
L_0050:
    state_val = (uint16_t)((uint16_t)(state_val) + (uint16_t)(0x10U));
    goto L_0018;
L_0056:
    (void)cur_val;
    return acc;
}

/**
 * @brief Diagnostic subsystem supervisor: Dispatch operation via switch jump table
 * @address 802A:0000 (phys 0x802A0, 836 bytes)
 */
uint16_t dss_dispatch_state(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x802AU;
    uint16_t extra_seg = 0x802AU;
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
    uint16_t saved_val = 0U;
    uint16_t work_word = 0U;
    uint16_t match_flag = 0U;
    uint16_t retry_cnt = 0U;
    uint16_t active_id = 0U;
    uint16_t res_code = 0U;
    (void)val_arg;
    (void)cmd_arg;
    (void)chan_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mode_arg = (uint16_t)((uint16_t)(mode_arg) + 1U);
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    SET_HI(acc, 0U);
    base = (uint16_t)(0x26U);
    count = (uint16_t)(7U);
L_0018:
    base = (uint16_t)((uint16_t)(base) + 1U);
    base = (uint16_t)((uint16_t)(base) + 1U);
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_0018;
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(0x802AU, base))) goto L_0024;
    goto L_033E;
L_0024:
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    (void)saved_val;
    (void)work_word;
    (void)match_flag;
    return indirect_call_near(0x802AU, mem_rd16(0x802AU, (uint16_t)(base + 0xEU)));
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) + (uint8_t)(LO_BYTE(acc))));
    count = (uint16_t)((uint16_t)(count) + 1U);
    mem_wr8(stack_seg, (uint16_t)(frame_bp + src_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off))) + (uint8_t)(LO_BYTE(acc))));
    stack_sp = (uint16_t)((uint16_t)(stack_sp) + 1U);
    mem_wr8(stack_seg, frame_bp, (uint8_t)((uint8_t)(mem_rd8(stack_seg, frame_bp)) + (uint8_t)(LO_BYTE(acc))));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    mem_wr8(stack_seg, (uint16_t)(frame_bp + src_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off))) + (uint8_t)(LO_BYTE(hi_word))));
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(count));
    mem_wr8(data_seg, src_off, (uint8_t)((uint8_t)(mem_rd8(data_seg, src_off)) + (uint8_t)(LO_BYTE(acc))));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off))) + (uint8_t)(LO_BYTE(acc)) + carry_bit));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + src_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off))) ^ (uint8_t)(LO_BYTE(acc))));
    outw(hi_word, (uint16_t)(acc));
    SET_LO(base, (uint8_t)(LO_BYTE(base)) + (uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off + 0x1U))));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x10U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x10U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
    dst_off = (uint16_t)(idx_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) - 1U);
    SET_LO(count, 4U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x802AU, 0x344U)));
    data_seg = (uint16_t)(mem_rd16(0x802AU, 0x346U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU))) + 1U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x10U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x10U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x802AU, 0x34CU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x802AU, 0x348U)));
    hi_word = (uint16_t)(mem_rd16(0x802AU, 0x34AU));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    res_code = (uint16_t)(acc);
    active_id = (uint16_t)(hi_word);
    acc = (uint16_t)(0xCU);
    acc = dss_unpack_name(res_code, hi_word, mode_arg, flags_arg, acc);
    mode_arg = (uint16_t)(acc);
    flags_arg = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x14U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x14U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xDU), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xFU), (uint16_t)(0U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x11U), (uint8_t)(0U));
    acc = (uint16_t)(0x16U);
    dst_off = (uint16_t)(mem_rd16(0x802AU, 0x34EU));
    data_seg = mem_rd16(0x802AU, (uint16_t)(0x34EU + 2U));
    acc = common_ui_clear_field(mem_rd16(data_seg, dst_off), acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x12U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x14U), (uint16_t)(hi_word));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x12U)));
    data_seg = mem_rd16(extra_seg, (uint16_t)((uint16_t)(src_off + 0x12U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    goto L_033E;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x14U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x14U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x10U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x10U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x802AU, 0x34CU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x802AU, 0x348U)));
    data_seg = (uint16_t)(mem_rd16(0x802AU, 0x34AU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xFU), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xFU))) + 1U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x14U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x14U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x802AU, 0x356U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x802AU, 0x352U)));
    hi_word = (uint16_t)(mem_rd16(0x802AU, 0x354U));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    res_code = (uint16_t)(acc);
    active_id = (uint16_t)(hi_word);
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    SET_LO(acc, mem_rd8(extra_seg, src_off));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0xDU), (uint8_t)(LO_BYTE(acc)));
    acc = (uint16_t)(0xCU);
    mode_arg = (uint16_t)((uint16_t)(mode_arg) + 1U);
    acc = (uint16_t)(mode_arg);
    hi_word = (uint16_t)(flags_arg);
    acc = dss_unpack_name(res_code, active_id, acc, hi_word, acc);
    mode_arg = (uint16_t)(acc);
    flags_arg = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x18U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x18U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x10U), (uint16_t)(0U));
    goto L_033E;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x18U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x18U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x14U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x14U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x802AU, 0x356U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x802AU, 0x352U)));
    data_seg = (uint16_t)(mem_rd16(0x802AU, 0x354U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x10U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U))) + 1U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x18U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x18U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x802AU, 0x35CU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x802AU, 0x358U)));
    hi_word = (uint16_t)(mem_rd16(0x802AU, 0x35AU));
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    SET_LO(count, 4U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x802AU, 0x35EU)));
    hi_word = (uint16_t)(mem_rd16(0x802AU, 0x360U));
    work_word = (uint16_t)(acc);
    saved_val = (uint16_t)(hi_word);
    acc = (uint16_t)(entry_seg);
    hi_word = (uint16_t)(entry_off);
    res_code = (uint16_t)(acc);
    active_id = (uint16_t)(hi_word);
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    SET_LO(acc, mem_rd8(extra_seg, src_off));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0xDU), (uint8_t)(LO_BYTE(acc)));
    acc = (uint16_t)(0xCU);
    mode_arg = (uint16_t)((uint16_t)(mode_arg) + 1U);
    acc = (uint16_t)(mode_arg);
    hi_word = (uint16_t)(flags_arg);
    acc = dss_unpack_name(res_code, active_id, acc, hi_word, acc);
    mode_arg = (uint16_t)(acc);
    flags_arg = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x10U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x10U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0xFU), (uint8_t)(1U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0xDU)));
    /* cwde  */
    base = (uint16_t)(0x207U);
    count = (uint16_t)(3U);
L_01FC:
    base = (uint16_t)((uint16_t)(base) + 1U);
    base = (uint16_t)((uint16_t)(base) + 1U);
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_01FC;
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(0x802AU, base))) goto L_0227;
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    (void)saved_val;
    (void)work_word;
    (void)match_flag;
    return indirect_call_near(0x802AU, mem_rd16(0x802AU, (uint16_t)(base + 0x6U)));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0U));
    acc = (uint16_t)((uint16_t)(acc) ^ (uint16_t)(0x1500U));
    SET_LO(base, (uint8_t)(LO_BYTE(base)) + (uint8_t)(mem_rd8(data_seg, 0x1E02U)));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(HI_BYTE(count)));
    if ((int8_t)(LO_BYTE(acc)) <= (int8_t)(0U)) return acc;
    mem_wr8(data_seg, dst_off, (uint8_t)(0x2DU));
    goto L_033E;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x10U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x10U) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x20U));
    goto L_033E;
L_0227:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x10U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x10U) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x2AU));
    goto L_033E;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x18U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x18U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    SET_LO(count, 4U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x802AU, 0x35EU)));
    hi_word = (uint16_t)(mem_rd16(0x802AU, 0x360U));
    work_word = (uint16_t)(acc);
    saved_val = (uint16_t)(hi_word);
    acc = (uint16_t)(mode_arg);
    hi_word = (uint16_t)(flags_arg);
    retry_cnt = (uint16_t)(acc);
    match_flag = (uint16_t)(hi_word);
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x14U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x14U) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x802AU, 0x356U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x802AU, 0x352U)));
    data_seg = (uint16_t)(mem_rd16(0x802AU, 0x354U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0xDU))) != (uint8_t)(3U)) goto L_0286;
    if ((uint16_t)(idx_arg) != (uint16_t)(3U)) goto L_0286;
    acc = dfw_calc_fpu_value(retry_cnt);
L_0286:
    dst_off = (uint16_t)(mem_rd16(0x802AU, 0x362U));
    data_seg = mem_rd16(0x802AU, (uint16_t)(0x362U + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) == (uint8_t)(0x30U)) goto L_0293;
    goto L_033E;
L_0293:
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x14U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x14U) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x10U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x10U) + 2U));
    SET_LO(acc, mem_rd8(extra_seg, src_off));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    acc = dfw_process_entry(acc);
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_02B7;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x10U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x10U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(1U));
L_02B7:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x14U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x14U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x3U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x10U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x10U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x14U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x14U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x5U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x7U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x10U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x10U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x7U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x14U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x14U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x9U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xBU)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x10U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x10U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xBU), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xDU), (uint16_t)(hi_word));
    goto L_033E;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x10U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x10U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x802AU, 0x34CU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x802AU, 0x348U)));
    data_seg = (uint16_t)(mem_rd16(0x802AU, 0x34AU));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(extra_seg, src_off));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x11U), (uint8_t)(LO_BYTE(acc)));
    goto L_033E;
    acc = (uint16_t)(0x16U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x10U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x10U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x802AU, 0x34CU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x802AU, 0x348U)));
    data_seg = (uint16_t)(mem_rd16(0x802AU, 0x34AU));
    acc = memcpy_ds(mem_rd16(data_seg, (uint16_t)(dst_off + 0x12U)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U)), mode_arg, flags_arg, acc);
L_033E:
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    (void)saved_val;
    (void)work_word;
    (void)match_flag;
    return acc;
}

/**
 * @brief VRTX Task 3 (prio 80, Bank 0, FPU): Extended Diagnostics executive
 * @address 8061:0000 (phys 0x80610, 758 bytes)
 * @strings "Extended Diagnostics Bypassed vi", "Self Test Bypassed via Internal "
 */
uint16_t task03_ext_diagnostics(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8061U;
    uint16_t stack_seg = 0U;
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

    dst_off = (uint16_t)(mem_rd16(0x8061U, 0x2F6U));
    data_seg = mem_rd16(0x8061U, (uint16_t)(0x2F6U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
    dst_off = (uint16_t)(mem_rd16(0x8061U, 0x2FAU));
    data_seg = mem_rd16(0x8061U, (uint16_t)(0x2FAU + 2U));
    acc = vrtx_qwait(mem_rd16(data_seg, dst_off));
    dst_off = (uint16_t)(mem_rd16(0x8061U, 0x2FEU));
    data_seg = mem_rd16(0x8061U, (uint16_t)(0x2FEU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_002D;
    acc = vrtx_tdelete_self();
L_002D:
    acc = diag_tmr_handle_operation();
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = (uint16_t)(0x3900U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    acc = (uint16_t)(work_word);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(4U));
    match_flag = (uint16_t)(acc);
    acc = (uint16_t)(work_word);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(8U));
    retry_cnt = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0x8061U, 0x302U));
    data_seg = mem_rd16(0x8061U, (uint16_t)(0x302U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    acc = dmm_process_entry_init();
    dst_off = (uint16_t)(mem_rd16(0x8061U, 0x306U));
    data_seg = mem_rd16(0x8061U, (uint16_t)(0x306U + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x30U)) goto L_00C2;
    acc = dss_build_diag_table();
    dst_off = (uint16_t)(mem_rd16(0x8061U, 0x30AU));
    data_seg = mem_rd16(0x8061U, (uint16_t)(0x30AU + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) == (uint8_t)(0x4EU)) goto L_00B8;
    dst_off = (uint16_t)(mem_rd16(0x8061U, 0x30EU));
    data_seg = mem_rd16(0x8061U, (uint16_t)(0x30EU + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) == (uint8_t)(0x4EU)) goto L_00B8;
    dst_off = (uint16_t)(mem_rd16(0x8061U, 0x312U));
    data_seg = mem_rd16(0x8061U, (uint16_t)(0x312U + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x4EU)) goto L_00C2;
    dst_off = (uint16_t)(mem_rd16(0x8061U, 0x316U));
    data_seg = mem_rd16(0x8061U, (uint16_t)(0x316U + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x4EU)) goto L_00C2;
    dst_off = (uint16_t)(mem_rd16(0x8061U, 0x31AU));
    data_seg = mem_rd16(0x8061U, (uint16_t)(0x31AU + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x4EU)) goto L_00C2;
    dst_off = (uint16_t)(mem_rd16(0x8061U, 0x31EU));
    data_seg = mem_rd16(0x8061U, (uint16_t)(0x31EU + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x4EU)) goto L_00C2;
    dst_off = (uint16_t)(mem_rd16(0x8061U, 0x322U));
    data_seg = mem_rd16(0x8061U, (uint16_t)(0x322U + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x4EU)) goto L_00C2;
L_00B8:
    match_flag = (uint16_t)(4U);
    retry_cnt = (uint16_t)(8U);
L_00C2:
    acc = dss_handle_operation_init();
    acc = dss_dispatch_state_init();
    dst_off = (uint16_t)(mem_rd16(0x8061U, 0x326U));
    data_seg = mem_rd16(0x8061U, (uint16_t)(0x326U + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) == (uint8_t)(0x30U)) goto L_00D9;
    goto L_0273;
L_00D9:
    if ((uint16_t)(match_flag) == (uint16_t)(4U)) goto L_00EC;
    dst_off = (uint16_t)(mem_rd16(0x8061U, 0x306U));
    data_seg = mem_rd16(0x8061U, (uint16_t)(0x306U + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x30U)) goto L_00EC;
    goto L_01F0;
L_00EC:
    acc = (uint16_t)(2U);
    acc = (uint16_t)(0x13U);
    acc = DSS_sendall(acc, acc);
    acc = (uint16_t)(0x9FU);
    acc = (uint16_t)(3U);
    acc = post_display_led(acc, acc);
    acc = dtex_exec_routine();
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x13U);
    acc = DSS_sendall(acc, acc);
    dst_off = (uint16_t)(mem_rd16(0x8061U, 0x32AU));
    data_seg = mem_rd16(0x8061U, (uint16_t)(0x32AU + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) == (uint8_t)(0x46U)) goto L_012E;
    goto L_02BE;
L_012E:
    acc = (uint16_t)(1U);
    acc = beeper_alert(acc);
    acc = (uint16_t)(0x2BCU);
    acc = vrtx_delay_ms(acc);
    acc = (uint16_t)(1U);
    acc = beeper_alert(acc);
    dst_off = (uint16_t)(mem_rd16(0x8061U, 0x306U));
    data_seg = mem_rd16(0x8061U, (uint16_t)(0x306U + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) == (uint8_t)(0x30U)) goto L_0164;
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) == (uint8_t)(0x31U)) goto L_0164;
    goto L_02BE;
L_0164:
    if ((uint16_t)(retry_cnt) != (uint16_t)(8U)) goto L_0192;
    acc = dss_handle_operation();
    acc = DSS_nonexpdb();
    acc = (uint16_t)(0x80U);
    acc = (uint16_t)(4U);
    acc = post_display_led(acc, acc);
    dst_off = (uint16_t)(mem_rd16(0x8061U, 0x326U));
    data_seg = mem_rd16(0x8061U, (uint16_t)(0x326U + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
L_018C:
    acc = (uint16_t)(0x4DU);
    goto L_02B5;
L_0192:
    dst_off = (uint16_t)(mem_rd16(0x8061U, 0x30AU));
    data_seg = mem_rd16(0x8061U, (uint16_t)(0x30AU + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) == (uint8_t)(0x59U)) goto L_019F;
    goto L_02BE;
L_019F:
    acc = diag_clear_screen();
    saved_val = (uint16_t)(3U);
    entry_seg = (uint16_t)(0x15U);
    acc = (uint16_t)(0x366U);
    acc = str_len(acc, 0x8061U);
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(1U);
    tmp_word = (uint16_t)(0U);
    state_val = (uint16_t)(0U);
    cur_val = (uint16_t)(1U);
    acc = (uint16_t)(0x366U);
L_01D6:
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = dtex_dispatch_state_sync(acc, stack_seg, acc, 0x8061U);
    acc = (uint16_t)(0x7D0U);
    acc = vrtx_delay_ms(acc);
    goto L_02BB;
L_01F0:
    dst_off = (uint16_t)(mem_rd16(0x8061U, 0x306U));
    data_seg = mem_rd16(0x8061U, (uint16_t)(0x306U + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) == (uint8_t)(0x30U)) goto L_020A;
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x16U);
    acc = DSS_sendall(acc, acc);
L_020A:
    dst_off = (uint16_t)(mem_rd16(0x8061U, 0x32AU));
    data_seg = mem_rd16(0x8061U, (uint16_t)(0x32AU + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x50U));
    acc = (uint16_t)(0x33EU);
    acc = str_copy(mem_rd16(0x8061U, 0x32EU), mem_rd16(0x8061U, 0x330U), acc, 0x8061U);
    dst_off = (uint16_t)(mem_rd16(0x8061U, 0x332U));
    data_seg = mem_rd16(0x8061U, (uint16_t)(0x332U + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x8061U, 0x30AU));
    data_seg = mem_rd16(0x8061U, (uint16_t)(0x30AU + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) == (uint8_t)(0x59U)) goto L_023E;
    goto L_02BE;
L_023E:
    saved_val = (uint16_t)(8U);
    entry_seg = (uint16_t)(0x15U);
    acc = (uint16_t)(0x33EU);
    acc = str_len(acc, 0x8061U);
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(1U);
    tmp_word = (uint16_t)(0U);
    state_val = (uint16_t)(0U);
    cur_val = (uint16_t)(1U);
    acc = (uint16_t)(0x33EU);
    goto L_01D6;
L_0273:
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x16U);
    acc = DSS_sendall(acc, acc);
    acc = DSS_nonexpdb(0x8061U);
    acc = (uint16_t)(0x80U);
    acc = (uint16_t)(4U);
    acc = post_display_led(acc, acc);
    dst_off = (uint16_t)(mem_rd16(0x8061U, 0x306U));
    data_seg = mem_rd16(0x8061U, (uint16_t)(0x306U + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x31U)) goto L_02A5;
    goto L_018C;
L_02A5:
    dst_off = (uint16_t)(mem_rd16(0x8061U, 0x326U));
    data_seg = mem_rd16(0x8061U, (uint16_t)(0x326U + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x32U)) goto L_02B2;
    goto L_018C;
L_02B2:
    acc = (uint16_t)(0x41U);
L_02B5:
    acc = dmm_draw_diag_view(acc);
L_02BB:
L_02BE:
    acc = (uint16_t)(2U);
    acc = (uint16_t)(0x16U);
    acc = DSS_sendall(acc, acc);
    dst_off = (uint16_t)(mem_rd16(0x8061U, 0x2FEU));
    data_seg = mem_rd16(0x8061U, (uint16_t)(0x2FEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x8061U, 0x33AU));
    data_seg = mem_rd16(0x8061U, (uint16_t)(0x33AU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    dst_off = (uint16_t)(mem_rd16(0x8061U, 0x336U));
    data_seg = mem_rd16(0x8061U, (uint16_t)(0x336U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    acc = kernel_start_vrtx();
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    (void)entry_off;
    (void)entry_seg;
    return acc;
}

/**
 * @brief Diagnostic subsystem supervisor: Dispatch operation via switch jump table (init)
 * @address 809B:0000 (phys 0x809B0, 334 bytes)
 */
uint16_t dss_dispatch_state_init(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x809BU;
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

    acc = (uint16_t)(mem_rd16(0x809BU, 0x14EU));
    hi_word = (uint16_t)(mem_rd16(0x809BU, 0x150U));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    loop_idx = (uint16_t)(0x1CCU);
    tmp_word = (uint16_t)(0x809BU);
L_0020:
    acc = (uint16_t)(mem_rd16(0x809BU, 0x14EU));
    hi_word = (uint16_t)(mem_rd16(0x809BU, 0x150U));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x6EU));
    if ((uint16_t)(acc) <= (uint16_t)(state_val)) goto L_0054;
    acc = (uint16_t)(0x16U);
    acc = memcpy_ds(state_val, cur_val, loop_idx, tmp_word, acc);
    state_val = (uint16_t)((uint16_t)(state_val) + (uint16_t)(0x16U));
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + (uint16_t)(0x16U));
    goto L_0020;
L_0054:
    acc = (uint16_t)(mem_rd16(0x809BU, 0x152U));
    hi_word = (uint16_t)(mem_rd16(0x809BU, 0x154U));
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    work_word = (uint16_t)(0x23AU);
    saved_val = (uint16_t)(0x809BU);
L_006C:
    acc = (uint16_t)(mem_rd16(0x809BU, 0x152U));
    hi_word = (uint16_t)(mem_rd16(0x809BU, 0x154U));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x252U));
    if ((uint16_t)(acc) <= (uint16_t)(entry_seg)) goto L_00A0;
    acc = (uint16_t)(0x12U);
    acc = memcpy_ds(entry_seg, entry_off, work_word, saved_val, acc);
    entry_seg = (uint16_t)((uint16_t)(entry_seg) + (uint16_t)(0x12U));
    work_word = (uint16_t)((uint16_t)(work_word) + (uint16_t)(0x12U));
    goto L_006C;
L_00A0:
    acc = (uint16_t)(mem_rd16(0x809BU, 0x156U));
    hi_word = (uint16_t)(mem_rd16(0x809BU, 0x158U));
    retry_cnt = (uint16_t)(acc);
    match_flag = (uint16_t)(hi_word);
    res_code = (uint16_t)(0x48CU);
    active_id = (uint16_t)(0x809BU);
    acc = (uint16_t)(mem_rd16(0x809BU, 0x15AU));
    hi_word = (uint16_t)(mem_rd16(0x809BU, 0x15CU));
    field_seg = (uint16_t)(acc);
    field_off = (uint16_t)(hi_word);
L_00C8:
    acc = (uint16_t)(mem_rd16(0x809BU, 0x156U));
    hi_word = (uint16_t)(mem_rd16(0x809BU, 0x158U));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x6BAU));
    if ((uint16_t)(acc) <= (uint16_t)(retry_cnt)) goto L_0148;
    acc = (uint16_t)(0xEU);
    acc = memcpy_ds(retry_cnt, match_flag, res_code, active_id, acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x1CU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x1CU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0xFU), (uint8_t)(1U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x14U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x14U) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0xDU)));
    /* cwde  */
    base = (uint16_t)(0x116U);
    count = (uint16_t)(3U);
L_010B:
    base = (uint16_t)((uint16_t)(base) + 1U);
    base = (uint16_t)((uint16_t)(base) + 1U);
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_010B;
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(0x809BU, base))) goto L_0134;
    (void)field_off;
    return indirect_call_near(0x809BU, mem_rd16(0x809BU, (uint16_t)(base + 0x6U)));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0U));
    acc = (uint16_t)((uint16_t)(acc) ^ (uint16_t)(0x2400U));
    mem_wr16(data_seg, src_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, src_off)) + (uint16_t)(frame_bp)));
    mem_wr16(data_seg, src_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, src_off)) + (uint16_t)(frame_bp)));
    frame_bp = (uint16_t)((uint16_t)(frame_bp) + (uint16_t)(acc));
    if ((int16_t)(frame_bp) <= (int16_t)(0U)) goto L_010B;
    mem_wr8(data_seg, dst_off, (uint8_t)(0x2DU));
    goto L_013A;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x1CU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x1CU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x20U));
    goto L_013A;
L_0134:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x1CU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x1CU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x2AU));
L_013A:
    retry_cnt = (uint16_t)((uint16_t)(retry_cnt) + (uint16_t)(0xEU));
    res_code = (uint16_t)((uint16_t)(res_code) + (uint16_t)(0xEU));
    field_seg = (uint16_t)((uint16_t)(field_seg) + (uint16_t)(0x10U));
    goto L_00C8;
L_0148:
    (void)field_off;
    return acc;
}

/**
 * @brief Diagnostic subsystem supervisor: Execute subsystem operation (init)
 * @address 8173:0000 (phys 0x81730, 172 bytes)
 */
uint16_t dss_handle_operation_init(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8173U;
    uint16_t extra_seg = 0x8173U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    acc = (uint16_t)(mem_rd16(0x8173U, 0xACU));
    hi_word = (uint16_t)(mem_rd16(0x8173U, 0xAEU));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    state_val = (uint16_t)(0xCCU);
    cur_val = (uint16_t)(0x8173U);
L_0020:
    acc = (uint16_t)(mem_rd16(0x8173U, 0xACU));
    hi_word = (uint16_t)(mem_rd16(0x8173U, 0xAEU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x80U));
    if ((uint16_t)(acc) <= (uint16_t)(loop_idx)) goto L_0054;
    acc = (uint16_t)(0x10U);
    acc = memcpy_ds(loop_idx, tmp_word, state_val, cur_val, acc);
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + (uint16_t)(0x10U));
    state_val = (uint16_t)((uint16_t)(state_val) + (uint16_t)(0x10U));
    goto L_0020;
L_0054:
    src_off = (uint16_t)(mem_rd16(0x8173U, 0xB0U));
    extra_seg = mem_rd16(0x8173U, (uint16_t)(0xB0U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x8173U, 0xACU));
    data_seg = mem_rd16(0x8173U, (uint16_t)(0xACU + 2U));
    SET_LO(acc, mem_rd8(extra_seg, src_off));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x1BU), (uint8_t)(LO_BYTE(acc)));
    src_off = (uint16_t)(mem_rd16(0x8173U, 0xB4U));
    extra_seg = mem_rd16(0x8173U, (uint16_t)(0xB4U + 2U));
    SET_LO(acc, mem_rd8(extra_seg, src_off));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x2BU), (uint8_t)(LO_BYTE(acc)));
    src_off = (uint16_t)(mem_rd16(0x8173U, 0xB8U));
    extra_seg = mem_rd16(0x8173U, (uint16_t)(0xB8U + 2U));
    SET_LO(acc, mem_rd8(extra_seg, src_off));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x3BU), (uint8_t)(LO_BYTE(acc)));
    src_off = (uint16_t)(mem_rd16(0x8173U, 0xBCU));
    extra_seg = mem_rd16(0x8173U, (uint16_t)(0xBCU + 2U));
    SET_LO(acc, mem_rd8(extra_seg, src_off));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x4BU), (uint8_t)(LO_BYTE(acc)));
    src_off = (uint16_t)(mem_rd16(0x8173U, 0xC0U));
    extra_seg = mem_rd16(0x8173U, (uint16_t)(0xC0U + 2U));
    SET_LO(acc, mem_rd8(extra_seg, src_off));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x5BU), (uint8_t)(LO_BYTE(acc)));
    src_off = (uint16_t)(mem_rd16(0x8173U, 0xC4U));
    extra_seg = mem_rd16(0x8173U, (uint16_t)(0xC4U + 2U));
    SET_LO(acc, mem_rd8(extra_seg, src_off));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x6BU), (uint8_t)(LO_BYTE(acc)));
    src_off = (uint16_t)(mem_rd16(0x8173U, 0xC8U));
    extra_seg = mem_rd16(0x8173U, (uint16_t)(0xC8U + 2U));
    SET_LO(acc, mem_rd8(extra_seg, src_off));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x7BU), (uint8_t)(LO_BYTE(acc)));
    return acc;
}

/**
 * @brief Build DSS diagnostic table from acquisition config message
 * @address 8188:0000 (phys 0x81880, 422 bytes)
 * @strings "DSS_bldtable : expected acq_conf"
 */
uint16_t dss_build_diag_table(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8188U;
    uint16_t extra_seg = 0x8188U;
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

    acc = (uint16_t)(0x3E8U);
    acc = vrtx_delay_ms(acc);
    dst_off = (uint16_t)(mem_rd16(0x8188U, 0x1A6U));
    data_seg = mem_rd16(0x8188U, (uint16_t)(0x1A6U + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x4EU));
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = dfw_format_board_label(mem_rd16(0x8188U, 0x1AAU), mem_rd16(0x8188U, 0x1ACU), acc);
    if ((uint8_t)(LO_BYTE(cur_val)) != (uint8_t)(0x30U)) goto L_0041;
    dst_off = (uint16_t)(mem_rd16(0x8188U, 0x1A6U));
    data_seg = mem_rd16(0x8188U, (uint16_t)(0x1A6U + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x59U));
L_0041:
    dst_off = (uint16_t)(mem_rd16(0x8188U, 0x1AEU));
    data_seg = mem_rd16(0x8188U, (uint16_t)(0x1AEU + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x4EU));
    dst_off = (uint16_t)(mem_rd16(0x8188U, 0x1B2U));
    data_seg = mem_rd16(0x8188U, (uint16_t)(0x1B2U + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x4EU));
    dst_off = (uint16_t)(mem_rd16(0x8188U, 0x1B6U));
    data_seg = mem_rd16(0x8188U, (uint16_t)(0x1B6U + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x4EU));
    dst_off = (uint16_t)(mem_rd16(0x8188U, 0x1BAU));
    data_seg = mem_rd16(0x8188U, (uint16_t)(0x1BAU + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x4EU));
    dst_off = (uint16_t)(mem_rd16(0x8188U, 0x1BEU));
    data_seg = mem_rd16(0x8188U, (uint16_t)(0x1BEU + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x4EU));
    dst_off = (uint16_t)(mem_rd16(0x8188U, 0x1C2U));
    data_seg = mem_rd16(0x8188U, (uint16_t)(0x1C2U + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x4EU));
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = dfw_format_board_label(mem_rd16(0x8188U, 0x1C6U), mem_rd16(0x8188U, 0x1C8U), acc);
    if ((uint8_t)(LO_BYTE(cur_val)) == (uint8_t)(0x30U)) goto L_0091;
    goto L_01A0;
L_0091:
    dst_off = (uint16_t)(mem_rd16(0x8188U, 0x1A6U));
    data_seg = mem_rd16(0x8188U, (uint16_t)(0x1A6U + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) == (uint8_t)(0x59U)) goto L_009E;
    goto L_01A0;
L_009E:
    dst_off = (uint16_t)(mem_rd16(0x8188U, 0x1C2U));
    data_seg = mem_rd16(0x8188U, (uint16_t)(0x1C2U + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x59U));
    SET_LO(saved_val, 0xFDU);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x19U), (uint8_t)(2U));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(6U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = (uint16_t)(3U);
    acc = common_rom_e082_0000_fn(acc, acc, stack_seg, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(3U);
    acc = common_diag_report_status(acc, acc, mem_rd16(0x8188U, 0x1CEU), mem_rd16(0x8188U, 0x1D0U));
    retry_cnt = (uint16_t)(acc);
    match_flag = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x22U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x22U) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x4U))) != (uint8_t)(0xFDU)) goto L_00F4;
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x5U))) == (uint8_t)(2U)) goto L_010E;
L_00F4:
    acc = (uint16_t)(2U);
    acc = (uint16_t)(3U);
    acc = common_diag_check_abort(acc, acc, mem_rd16(0x8188U, 0x1CEU), mem_rd16(0x8188U, 0x1D0U));
L_010E:
    acc = (uint16_t)(retry_cnt);
    hi_word = (uint16_t)(match_flag);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(6U));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    acc = (uint16_t)(mem_rd16(0x8188U, 0x1CAU));
    hi_word = (uint16_t)(mem_rd16(0x8188U, 0x1CCU));
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    state_val = (uint16_t)(0U);
L_0132:
    if ((int16_t)(state_val) >= (int16_t)(0x22U)) goto L_0192;
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x14U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x14U) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x18U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x18U) + 2U));
    SET_LO(acc, mem_rd8(extra_seg, src_off));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x14U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x14U) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x59U)) goto L_0187;
    if ((int16_t)(state_val) >= (int16_t)(2U)) goto L_0158;
    dst_off = (uint16_t)(mem_rd16(0x8188U, 0x1AEU));
    data_seg = mem_rd16(0x8188U, (uint16_t)(0x1AEU + 2U));
    goto L_0184;
L_0158:
    if ((int16_t)(state_val) >= (int16_t)(0xAU)) goto L_0165;
    dst_off = (uint16_t)(mem_rd16(0x8188U, 0x1B2U));
    data_seg = mem_rd16(0x8188U, (uint16_t)(0x1B2U + 2U));
    goto L_0184;
L_0165:
    if ((int16_t)(state_val) >= (int16_t)(0x12U)) goto L_0172;
    dst_off = (uint16_t)(mem_rd16(0x8188U, 0x1B6U));
    data_seg = mem_rd16(0x8188U, (uint16_t)(0x1B6U + 2U));
    goto L_0184;
L_0172:
    if ((int16_t)(state_val) >= (int16_t)(0x1AU)) goto L_017F;
    dst_off = (uint16_t)(mem_rd16(0x8188U, 0x1BAU));
    data_seg = mem_rd16(0x8188U, (uint16_t)(0x1BAU + 2U));
    goto L_0184;
L_017F:
    dst_off = (uint16_t)(mem_rd16(0x8188U, 0x1BEU));
    data_seg = mem_rd16(0x8188U, (uint16_t)(0x1BEU + 2U));
L_0184:
    mem_wr8(data_seg, dst_off, (uint8_t)(0x59U));
L_0187:
    entry_seg = (uint16_t)((uint16_t)(entry_seg) + 1U);
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + 1U);
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
    goto L_0132;
L_0192:
    acc = common_ui_draw_field(retry_cnt, match_flag);
L_01A0:
    (void)tmp_word;
    (void)entry_off;
    return acc;
}

/**
 * @brief Diagnostic framework: Process subsystem entry/record
 * @address 81A8:0000 (phys 0x81A80, 40 bytes)
 */
uint16_t dfw_process_entry(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    if ((int16_t)(mode_arg) < (int16_t)(0x31U)) goto L_0011;
    if ((int16_t)(mode_arg) <= (int16_t)(0x39U)) goto L_001D;
L_0011:
    if ((int16_t)(mode_arg) < (int16_t)(0x41U)) goto L_0022;
    if ((int16_t)(mode_arg) > (int16_t)(0x46U)) goto L_0022;
L_001D:
    acc = (uint16_t)(1U);
    goto L_0024;
L_0022:
    acc = (uint16_t)(0U);
L_0024:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Diagnostic framework: Execute subsystem operation
 * @address 81AB:0000 (phys 0x81AB0, 113 bytes)
 */
uint16_t dfw_handle_operation(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x81ABU;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    mode_arg = (uint16_t)((uint16_t)(mode_arg) - 1U);
    flags_arg = (uint16_t)((uint16_t)(flags_arg) - 1U);
    idx_arg = (uint16_t)((uint16_t)(idx_arg) - 1U);
    dst_off = (uint16_t)(mode_arg);
    SET_LO(count, 4U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x81ABU, 0x72U)));
    data_seg = (uint16_t)(mem_rd16(0x81ABU, 0x74U));
    acc = (uint16_t)(flags_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU))));
    cur_val = (uint16_t)(acc);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x81ABU, 0x7AU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x81ABU, 0x76U)));
    data_seg = (uint16_t)(mem_rd16(0x81ABU, 0x78U));
    acc = (uint16_t)(idx_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xDU))));
    state_val = (uint16_t)(acc);
    acc = (uint16_t)(0x12U);
    acc = (uint16_t)(state_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x81ABU, 0x80U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x81ABU, 0x7CU)));
    hi_word = (uint16_t)(mem_rd16(0x81ABU, 0x7EU));
    acc = memcpy_ds(val_arg, cmd_arg, acc, hi_word, acc);
    (void)cur_val;
    return acc;
}

/**
 * @brief Diagnostic framework: Execute subsystem operation (init)
 * @address 81B4:0000 (phys 0x81B40, 82 bytes)
 */
uint16_t dfw_handle_operation_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x81B4U;
    uint16_t cur_val = 0U;

    mode_arg = (uint16_t)((uint16_t)(mode_arg) - 1U);
    flags_arg = (uint16_t)((uint16_t)(flags_arg) - 1U);
    dst_off = (uint16_t)(mode_arg);
    SET_LO(count, 4U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x81B4U, 0x52U)));
    data_seg = (uint16_t)(mem_rd16(0x81B4U, 0x54U));
    acc = (uint16_t)(flags_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU))));
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(0x16U);
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x81B4U, 0x5AU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x81B4U, 0x56U)));
    hi_word = (uint16_t)(mem_rd16(0x81B4U, 0x58U));
    acc = memcpy_ds(idx_arg, val_arg, acc, hi_word, acc);
    return acc;
}

/**
 * @brief Diagnostic framework: Execute subsystem operation (reset)
 * @address 81BA:0000 (phys 0x81BA0, 142 bytes)
 */
uint16_t dfw_handle_operation_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x81BAU;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    mode_arg = (uint16_t)((uint16_t)(mode_arg) - 1U);
    flags_arg = (uint16_t)((uint16_t)(flags_arg) - 1U);
    idx_arg = (uint16_t)((uint16_t)(idx_arg) - 1U);
    val_arg = (uint16_t)((uint16_t)(val_arg) - 1U);
    dst_off = (uint16_t)(mode_arg);
    SET_LO(count, 4U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x81BAU, 0x8EU)));
    data_seg = (uint16_t)(mem_rd16(0x81BAU, 0x90U));
    acc = (uint16_t)(flags_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU))));
    cur_val = (uint16_t)(acc);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x81BAU, 0x96U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x81BAU, 0x92U)));
    data_seg = (uint16_t)(mem_rd16(0x81BAU, 0x94U));
    acc = (uint16_t)(idx_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xDU))));
    state_val = (uint16_t)(acc);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x81BAU, 0x9CU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x81BAU, 0x98U)));
    data_seg = (uint16_t)(mem_rd16(0x81BAU, 0x9AU));
    acc = (uint16_t)(val_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU))));
    tmp_word = (uint16_t)(acc);
    acc = (uint16_t)(6U);
    acc = (uint16_t)(tmp_word);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x81BAU, 0xA2U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x81BAU, 0x9EU)));
    hi_word = (uint16_t)(mem_rd16(0x81BAU, 0xA0U));
    acc = memcpy_ds(cmd_arg, chan_arg, acc, hi_word, acc);
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Diagnostic framework: Execute subsystem operation (setup)
 * @address 81C5:0000 (phys 0x81C50, 141 bytes)
 */
uint16_t dfw_handle_operation_setup(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x81C5U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    mode_arg = (uint16_t)((uint16_t)(mode_arg) - 1U);
    flags_arg = (uint16_t)((uint16_t)(flags_arg) - 1U);
    idx_arg = (uint16_t)((uint16_t)(idx_arg) - 1U);
    val_arg = (uint16_t)((uint16_t)(val_arg) - 1U);
    dst_off = (uint16_t)(mode_arg);
    SET_LO(count, 4U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x81C5U, 0x8EU)));
    data_seg = (uint16_t)(mem_rd16(0x81C5U, 0x90U));
    acc = (uint16_t)(flags_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU))));
    cur_val = (uint16_t)(acc);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x81C5U, 0x96U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x81C5U, 0x92U)));
    data_seg = (uint16_t)(mem_rd16(0x81C5U, 0x94U));
    acc = (uint16_t)(idx_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xDU))));
    state_val = (uint16_t)(acc);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x81C5U, 0x9CU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x81C5U, 0x98U)));
    data_seg = (uint16_t)(mem_rd16(0x81C5U, 0x9AU));
    acc = (uint16_t)(val_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU))));
    tmp_word = (uint16_t)(acc);
    acc = (uint16_t)(0x10U);
    acc = (uint16_t)(tmp_word);
    SET_LO(count, 4U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x81C5U, 0x9EU)));
    hi_word = (uint16_t)(mem_rd16(0x81C5U, 0xA0U));
    acc = memcpy_ds(cmd_arg, chan_arg, acc, hi_word, acc);
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Diagnostic framework: Execute subsystem operation (config)
 * @address 81D0:0000 (phys 0x81D00, 142 bytes)
 */
uint16_t dfw_handle_operation_config(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x81D0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    mode_arg = (uint16_t)((uint16_t)(mode_arg) - 1U);
    flags_arg = (uint16_t)((uint16_t)(flags_arg) - 1U);
    idx_arg = (uint16_t)((uint16_t)(idx_arg) - 1U);
    val_arg = (uint16_t)((uint16_t)(val_arg) - 1U);
    dst_off = (uint16_t)(mode_arg);
    SET_LO(count, 4U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x81D0U, 0x8EU)));
    data_seg = (uint16_t)(mem_rd16(0x81D0U, 0x90U));
    acc = (uint16_t)(flags_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU))));
    cur_val = (uint16_t)(acc);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x81D0U, 0x96U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x81D0U, 0x92U)));
    data_seg = (uint16_t)(mem_rd16(0x81D0U, 0x94U));
    acc = (uint16_t)(idx_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xDU))));
    state_val = (uint16_t)(acc);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x81D0U, 0x9CU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x81D0U, 0x98U)));
    data_seg = (uint16_t)(mem_rd16(0x81D0U, 0x9AU));
    acc = (uint16_t)(val_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU))));
    tmp_word = (uint16_t)(acc);
    acc = (uint16_t)(0xEU);
    acc = (uint16_t)(tmp_word);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x81D0U, 0xA2U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x81D0U, 0x9EU)));
    hi_word = (uint16_t)(mem_rd16(0x81D0U, 0xA0U));
    acc = memcpy_ds(cmd_arg, chan_arg, acc, hi_word, acc);
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Diagnostic framework: Process subsystem entry/record (init)
 * @address 81DB:0000 (phys 0x81DB0, 49 bytes)
 */
uint16_t dfw_process_entry_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    mode_arg = (uint16_t)((uint16_t)(mode_arg) - 1U);
    acc = (uint16_t)(0x10U);
    acc = (uint16_t)(mode_arg);
    SET_LO(count, 4U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x81DBU, 0x32U)));
    hi_word = (uint16_t)(mem_rd16(0x81DBU, 0x34U));
    acc = memcpy_ds(flags_arg, idx_arg, acc, hi_word, acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Diagnostic framework: Update compact parameter/status word
 * @address 81DF:0000 (phys 0x81DF0, 35 bytes)
 */
uint16_t dfw_set_param_word(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    if ((int16_t)(mode_arg) >= (int16_t)(0xAU)) goto L_0011;
    mode_arg = (uint16_t)((uint16_t)(mode_arg) + (uint16_t)(0x30U));
    goto L_001B;
L_0011:
    if ((int16_t)(mode_arg) > (int16_t)(0xFU)) goto L_001B;
    mode_arg = (uint16_t)((uint16_t)(mode_arg) + (uint16_t)(0x37U));
L_001B:
    SET_LO(acc, LO_BYTE(mode_arg));
    /* cwde  */
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Diagnostic framework: Execute subsystem operation (open)
 * @address 81E2:0000 (phys 0x81E20, 141 bytes)
 */
uint16_t dfw_handle_operation_open(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x81E2U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    mode_arg = (uint16_t)((uint16_t)(mode_arg) - 1U);
    flags_arg = (uint16_t)((uint16_t)(flags_arg) - 1U);
    idx_arg = (uint16_t)((uint16_t)(idx_arg) - 1U);
    val_arg = (uint16_t)((uint16_t)(val_arg) - 1U);
    dst_off = (uint16_t)(mode_arg);
    SET_LO(count, 4U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x81E2U, 0x8EU)));
    data_seg = (uint16_t)(mem_rd16(0x81E2U, 0x90U));
    acc = (uint16_t)(flags_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU))));
    cur_val = (uint16_t)(acc);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x81E2U, 0x96U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x81E2U, 0x92U)));
    data_seg = (uint16_t)(mem_rd16(0x81E2U, 0x94U));
    acc = (uint16_t)(idx_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xDU))));
    state_val = (uint16_t)(acc);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x81E2U, 0x9CU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x81E2U, 0x98U)));
    data_seg = (uint16_t)(mem_rd16(0x81E2U, 0x9AU));
    acc = (uint16_t)(val_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU))));
    tmp_word = (uint16_t)(acc);
    acc = (uint16_t)(0x10U);
    acc = (uint16_t)(tmp_word);
    SET_LO(count, 4U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x81E2U, 0x9EU)));
    hi_word = (uint16_t)(mem_rd16(0x81E2U, 0xA0U));
    acc = memcpy_ds(acc, hi_word, cmd_arg, chan_arg, acc);
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Process DFW diagnostic subsystem command
 * @address 81ED:0000 (phys 0x81ED0, 82 bytes)
 * @strings "DFW_dfwprocsub"
 */
uint16_t dfw_process_subsystem(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x81EDU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)flags_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x4U)));
    SET_HI(acc, 0U);
    if ((uint16_t)(acc) == (uint16_t)(0xFDU)) goto L_002D;
    acc = (uint16_t)(2U);
L_001F:
    acc = common_diag_check_abort(mode_arg, acc, mem_rd16(0x81EDU, 0x52U), mem_rd16(0x81EDU, 0x54U));
    goto L_004E;
L_002D:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x5U)));
    SET_HI(acc, 0U);
    if ((uint16_t)(acc) == (uint16_t)(4U)) goto L_0049;
    acc = (uint16_t)(3U);
    goto L_001F;
L_0049:
    acc = dfw_digital_loopback();
L_004E:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    return acc;
}

/**
 * @brief Diagnostic framework: Send IPC/VRTX notification message
 * @address 81F4:0000 (phys 0x81F40, 72 bytes)
 */
uint16_t dfw_send_ipc_msg(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    acc = dfw_set_param_word_init(mode_arg);
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x28U);
    acc = ipc_send_msg(cur_val, flags_arg, idx_arg, acc, acc);
    acc = (uint16_t)(0U);
    acc = common_rom_e091_0000_fn(mode_arg, acc);
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    (void)state_val;
    (void)tmp_word;
    return acc;
}

/**
 * @brief Run DFW digital loopback diagnostic test
 * @address 81F9:0000 (phys 0x81F90, 245 bytes)
 * @strings "DFW_dig_loopback", "DFW_dig_loopback : expected req_"
 */
uint16_t dfw_digital_loopback(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x81F9U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    entry_off = (uint16_t)(1U);
L_000D:
    SET_LO(cur_val, 0xFDU);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x1U), (uint8_t)(5U));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(6U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(3U);
    acc = common_rom_e082_0000_fn(acc, acc, stack_seg, acc, acc);
    acc = (uint16_t)(0x14U);
    acc = vrtx_delay_ms(acc);
    acc = (uint16_t)(0x1AU);
    acc = (uint16_t)(0x1980U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(4U);
    acc = (uint16_t)(0x1900U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0x60U);
    acc = vrtx_delay_ms(acc);
    acc = (uint16_t)(5U);
    acc = (uint16_t)(0x1900U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(3U);
    acc = common_diag_report_status(acc, acc, mem_rd16(0x81F9U, 0xF6U), mem_rd16(0x81F9U, 0xF8U));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xAU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x4U))) != (uint8_t)(0xFDU)) goto L_00BE;
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x5U))) != (uint8_t)(1U)) goto L_00AA;
    entry_off = (uint16_t)(0U);
    goto L_00D8;
L_00AA:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xAU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x5U))) == (uint8_t)(4U)) goto L_00D8;
    acc = (uint16_t)(0x10BU);
    acc = (uint16_t)(3U);
    goto L_00CF;
L_00BE:
    acc = (uint16_t)(2U);
    acc = (uint16_t)(3U);
L_00CF:
    acc = common_diag_check_abort(acc, acc, mem_rd16(0x81F9U, 0xF6U), mem_rd16(0x81F9U, 0xF8U));
L_00D8:
    acc = common_ui_draw_field(loop_idx, tmp_word);
    if ((uint16_t)(entry_off) == (uint16_t)(0U)) goto L_00EF;
    goto L_000D;
L_00EF:
    return acc;
}

/**
 * @brief Diagnostic framework: Update compact parameter/status word (init)
 * @address 820D:0000 (phys 0x820D0, 31 bytes)
 */
uint16_t dfw_set_param_word_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x820DU;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(mode_arg);
    if ((uint16_t)(acc) == (uint16_t)(2U)) goto L_0014;
    dst_off = (uint16_t)(mem_rd16(0x820DU, 0x24U));
    data_seg = mem_rd16(0x820DU, (uint16_t)(0x24U + 2U));
    goto L_0019;
L_0014:
    dst_off = (uint16_t)(mem_rd16(0x820DU, 0x20U));
    data_seg = mem_rd16(0x820DU, (uint16_t)(0x20U + 2U));
L_0019:
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Diagnostic framework: Compute 80287 floating-point parameter value
 * @address 8210:0000 (phys 0x82100, 54 bytes)
 */
uint16_t dfw_calc_fpu_value(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8210U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    fpu_wait();
    fpu_push((double)(int16_t)(mem_rd32(data_seg, (uint16_t)(dst_off + 0x1U))));
    fpu_wait();
    fpu_set_top(fpu_top() / fpu_rd_f64(0x8210U, 0x36U));
    fpu_wait();
    fpu_wr_f32(data_seg, (uint16_t)(dst_off + 0x1U), fpu_pop());
    fpu_wait();
    fpu_push((double)(int16_t)(mem_rd32(data_seg, (uint16_t)(dst_off + 0x5U))));
    fpu_wait();
    fpu_set_top(fpu_top() / fpu_rd_f64(0x8210U, 0x36U));
    fpu_wait();
    fpu_wr_f32(data_seg, (uint16_t)(dst_off + 0x5U), fpu_pop());
    fpu_wait();
    fpu_push((double)(int16_t)(mem_rd32(data_seg, (uint16_t)(dst_off + 0x9U))));
    fpu_wait();
    fpu_set_top(fpu_top() / fpu_rd_f64(0x8210U, 0x36U));
    fpu_wait();
    fpu_wr_f32(data_seg, (uint16_t)(dst_off + 0x9U), fpu_pop());
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    return acc;
}

/**
 * @brief Format diagnostic board identifier label
 * @address 8214:0000 (phys 0x82140, 221 bytes)
 * @strings "Board"
 */
uint16_t dfw_format_board_label(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    acc = post_mem_get_state_flag();
    acc = (uint16_t)((uint16_t)(frame_bp - 0x1U));
    acc = (uint16_t)(0x902U);
    acc = io_in8_ptr(acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x202U);
    acc = io_in8_ptr(acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0x402U);
    acc = io_in8_ptr(acc, acc, stack_seg);
    acc = (uint16_t)(0xFFU);
    acc = (uint16_t)(0x902U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xFFU);
    acc = (uint16_t)(0x202U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xFFU);
    acc = (uint16_t)(0x402U);
    acc = io_out8(acc, acc);
    acc = diag_tmr_get_state_flag();
    acc = (uint16_t)(0xE0U);
    acc = (uint16_t)(0x8002U);
    acc = io_out8(acc, acc);
    acc = indirect_call_far((uint32_t)(mode_arg), flags_arg, idx_arg);
    acc = (uint16_t)(0xC0U);
    acc = (uint16_t)(0x8002U);
    acc = io_out8(acc, acc);
    SET_LO(acc, LO_BYTE(cur_val));
    SET_HI(acc, 0U);
    acc = (uint16_t)(0x202U);
    acc = io_out8(acc, acc);
    SET_LO(acc, LO_BYTE(state_val));
    SET_HI(acc, 0U);
    acc = (uint16_t)(0x402U);
    acc = io_out8(acc, acc);
    SET_LO(acc, mem_rd8(stack_seg, (uint16_t)(frame_bp - 0x1U)));
    SET_HI(acc, 0U);
    acc = (uint16_t)(0x902U);
    acc = io_out8(acc, acc);
    return acc;
}

/**
 * @brief Diagnostic test executive: Execute extended subsystem routine
 * @address 8D24:0000 (phys 0x8D240, 617 bytes)
 */
uint16_t dtex_exec_routine(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8D24U;
    uint16_t extra_seg = 0x8D24U;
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

    work_word = (uint16_t)(0x276U);
    saved_val = (uint16_t)(0x8D24U);
    retry_cnt = (uint16_t)(0x28AU);
    match_flag = (uint16_t)(0x8D24U);
    field_off = (uint16_t)(0x13U);
    field_seg = (uint16_t)(0U);
    byte_val = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0x8D24U, 0x26AU));
    data_seg = mem_rd16(0x8D24U, (uint16_t)(0x26AU + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    active_id = (uint16_t)(0U);
L_0034:
    if ((int16_t)(active_id) >= (int16_t)(0x13U)) goto L_0052;
    dst_off = (uint16_t)(mem_rd16(0x8D24U, 0x26EU));
    data_seg = mem_rd16(0x8D24U, (uint16_t)(0x26EU + 2U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(active_id));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x1CU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x1CU) + 2U));
    work_word = (uint16_t)((uint16_t)(work_word) + 1U);
    SET_LO(acc, mem_rd8(extra_seg, src_off));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    active_id = (uint16_t)((uint16_t)(active_id) + 1U);
    goto L_0034;
L_0052:
    if ((int16_t)(active_id) >= (int16_t)(0x43U)) goto L_0068;
    dst_off = (uint16_t)(mem_rd16(0x8D24U, 0x26EU));
    data_seg = mem_rd16(0x8D24U, (uint16_t)(0x26EU + 2U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(active_id));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    active_id = (uint16_t)((uint16_t)(active_id) + 1U);
    goto L_0052;
L_0068:
    dst_off = (uint16_t)(mem_rd16(0x8D24U, 0x272U));
    data_seg = mem_rd16(0x8D24U, (uint16_t)(0x272U + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x50U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(1U);
    acc = dtex_exec_routine_init(acc, acc);
    if ((uint8_t)(LO_BYTE(tmp_word)) == (uint8_t)(0x30U)) goto L_00E5;
    if ((uint8_t)(LO_BYTE(tmp_word)) == (uint8_t)(0x3FU)) goto L_00E5;
    byte_val = (uint16_t)(1U);
    active_id = (uint16_t)(0U);
L_0097:
    if ((int16_t)(active_id) >= (int16_t)(0x13U)) goto L_00B5;
    dst_off = (uint16_t)(mem_rd16(0x8D24U, 0x26EU));
    data_seg = mem_rd16(0x8D24U, (uint16_t)(0x26EU + 2U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(active_id));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x20U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x20U) + 2U));
    retry_cnt = (uint16_t)((uint16_t)(retry_cnt) + 1U);
    SET_LO(acc, mem_rd8(extra_seg, src_off));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    active_id = (uint16_t)((uint16_t)(active_id) + 1U);
    goto L_0097;
L_00B5:
    dst_off = (uint16_t)(mem_rd16(0x8D24U, 0x272U));
    data_seg = mem_rd16(0x8D24U, (uint16_t)(0x272U + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x46U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(1U);
    acc = dfw_process_entry_init(acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    SET_LO(acc, LO_BYTE(cur_val));
    /* cwde  */
    acc = (uint16_t)((uint16_t)(uintptr_t)&field_off);
    acc = dtex_handle_operation(acc, stack_seg, acc);
L_00E5:
    res_code = (uint16_t)(2U);
L_00EA:
    if ((int16_t)(res_code) <= (int16_t)(8U)) goto L_00F3;
    goto L_01AC;
L_00F3:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = dfw_process_entry_init(res_code, acc, stack_seg);
    if ((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp - 0x5U))) != (uint8_t)(0x59U)) goto L_011B;
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = dtex_dstm_exesubsys(res_code, acc);
    goto L_012E;
L_011B:
    entry_seg = (uint16_t)(0x3FU);
    entry_off = (uint16_t)(0x3FU);
    loop_idx = (uint16_t)(0x3FU);
    SET_LO(tmp_word, 0x3FU);
L_012E:
    if ((uint8_t)(LO_BYTE(tmp_word)) == (uint8_t)(0x30U)) goto L_01A6;
    if ((uint8_t)(LO_BYTE(tmp_word)) == (uint8_t)(0x3FU)) goto L_0176;
    if ((uint16_t)(byte_val) != (uint16_t)(0U)) goto L_0176;
    if ((uint16_t)(field_seg) != (uint16_t)(0U)) goto L_0176;
    field_seg = (uint16_t)(1U);
    active_id = (uint16_t)(0U);
L_0150:
    if ((int16_t)(active_id) >= (int16_t)(0x13U)) goto L_016E;
    dst_off = (uint16_t)(mem_rd16(0x8D24U, 0x26EU));
    data_seg = mem_rd16(0x8D24U, (uint16_t)(0x26EU + 2U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(active_id));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x20U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x20U) + 2U));
    retry_cnt = (uint16_t)((uint16_t)(retry_cnt) + 1U);
    SET_LO(acc, mem_rd8(extra_seg, src_off));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    active_id = (uint16_t)((uint16_t)(active_id) + 1U);
    goto L_0150;
L_016E:
    dst_off = (uint16_t)(mem_rd16(0x8D24U, 0x272U));
    data_seg = mem_rd16(0x8D24U, (uint16_t)(0x272U + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x46U));
L_0176:
    if ((int16_t)(field_off) <= (int16_t)(0x17U)) goto L_018F;
    dst_off = (uint16_t)(field_off);
    field_off = (uint16_t)((uint16_t)(field_off) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x8D24U, 0x26EU)));
    data_seg = (uint16_t)(mem_rd16(0x8D24U, 0x270U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x2CU));
L_018F:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    SET_LO(acc, LO_BYTE(cur_val));
    /* cwde  */
    acc = (uint16_t)((uint16_t)(uintptr_t)&field_off);
    acc = dtex_handle_operation(acc, stack_seg, acc);
L_01A6:
    res_code = (uint16_t)((uint16_t)(res_code) + 1U);
    goto L_00EA;
L_01AC:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(0x34U);
    acc = dtex_exec_routine_init(acc, acc);
    if ((uint8_t)(LO_BYTE(tmp_word)) != (uint8_t)(0x30U)) goto L_01C6;
    goto L_0263;
L_01C6:
    if ((uint16_t)(byte_val) == (uint16_t)(0U)) goto L_01CF;
    goto L_0263;
L_01CF:
    if ((uint8_t)(LO_BYTE(tmp_word)) != (uint8_t)(0x3FU)) goto L_01D8;
    goto L_0263;
L_01D8:
    if ((uint16_t)(field_seg) != (uint16_t)(0U)) goto L_020B;
    active_id = (uint16_t)(0U);
L_01E3:
    if ((int16_t)(active_id) >= (int16_t)(0x13U)) goto L_0201;
    dst_off = (uint16_t)(mem_rd16(0x8D24U, 0x26EU));
    data_seg = mem_rd16(0x8D24U, (uint16_t)(0x26EU + 2U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(active_id));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x20U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x20U) + 2U));
    retry_cnt = (uint16_t)((uint16_t)(retry_cnt) + 1U);
    SET_LO(acc, mem_rd8(extra_seg, src_off));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    active_id = (uint16_t)((uint16_t)(active_id) + 1U);
    goto L_01E3;
L_0201:
    dst_off = (uint16_t)(mem_rd16(0x8D24U, 0x272U));
    data_seg = mem_rd16(0x8D24U, (uint16_t)(0x272U + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x46U));
    goto L_023B;
L_020B:
    field_off = (uint16_t)(0x3BU);
L_0210:
    if ((int16_t)(field_off) < (int16_t)(0x13U)) goto L_0238;
    dst_off = (uint16_t)(field_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(6U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x8D24U, 0x26EU)));
    data_seg = (uint16_t)(mem_rd16(0x8D24U, 0x270U));
    src_off = (uint16_t)(mem_rd16(0x8D24U, 0x26EU));
    extra_seg = mem_rd16(0x8D24U, (uint16_t)(0x26EU + 2U));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(field_off));
    SET_LO(acc, mem_rd8(extra_seg, src_off));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    field_off = (uint16_t)((uint16_t)(field_off) - 1U);
    goto L_0210;
L_0238:
    field_off = (uint16_t)((uint16_t)(field_off) + 1U);
L_023B:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(1U);
    acc = dfw_process_entry_init(acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    SET_LO(acc, LO_BYTE(cur_val));
    /* cwde  */
    acc = (uint16_t)((uint16_t)(uintptr_t)&field_off);
    acc = dtex_handle_operation(acc, stack_seg, acc);
L_0263:
    (void)loop_idx;
    (void)entry_off;
    (void)saved_val;
    (void)match_flag;
    return acc;
}

/**
 * @brief Diagnostic test executive: Execute extended subsystem routine (init)
 * @address 8D4E:0000 (phys 0x8D4E0, 388 bytes)
 */
uint16_t dtex_exec_routine_init(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8D4EU;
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
    (void)flags_arg;

    row_val = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x6U), (uint8_t)(0x30U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(1U);
    acc = dfw_process_entry_init(acc, acc, stack_seg);
    col_val = (uint16_t)(1U);
L_002A:
    acc = (uint16_t)(col_val);
    if ((uint16_t)(acc) <= (uint16_t)(cur_val)) goto L_0035;
    goto L_017E;
L_0035:
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(1U);
    acc = dfw_handle_operation_init(acc, col_val, acc, stack_seg);
    len_val = (uint16_t)(1U);
L_004E:
    acc = (uint16_t)(len_val);
    if ((uint16_t)(acc) <= (uint16_t)(tmp_word)) goto L_0059;
    goto L_0178;
L_0059:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(1U);
    acc = dfw_handle_operation(acc, col_val, len_val, acc, stack_seg);
    pos_val = (uint16_t)(1U);
L_0075:
    acc = (uint16_t)(pos_val);
    if ((uint16_t)(acc) <= (uint16_t)(entry_off)) goto L_0080;
    goto L_0172;
L_0080:
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = (uint16_t)(1U);
    acc = dfw_handle_operation_config(acc, col_val, len_val, pos_val, acc, stack_seg);
    SET_LO(acc, LO_BYTE(saved_val));
    /* cwde  */
    if ((uint16_t)(acc) == (uint16_t)(mode_arg)) goto L_00A6;
    goto L_016C;
L_00A6:
    acc = (uint16_t)((uint16_t)(uintptr_t)&bound_val);
    acc = (uint16_t)(1U);
    acc = dfw_handle_operation_reset(acc, col_val, len_val, pos_val, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&mask_val);
    acc = dfw_format_board_label(delta_val, next_idx, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&byte_val);
    acc = (uint16_t)(1U);
    acc = dfw_handle_operation_setup(acc, col_val, len_val, pos_val, acc, stack_seg);
    mem_wr16(stack_seg, (uint16_t)(frame_bp - 0x55U), (uint16_t)(0U));
    SET_LO(acc, LO_BYTE(mask_val));
    SET_LO(byte_val, LO_BYTE(acc));
    acc = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x69U)));
    hi_word = (uint16_t)(flag_bits);
    field_seg = (uint16_t)(acc);
    field_off = (uint16_t)(hi_word);
    acc = (uint16_t)(mode_val);
    hi_word = (uint16_t)(item_val);
    res_code = (uint16_t)(acc);
    active_id = (uint16_t)(hi_word);
    acc = (uint16_t)(slot_val);
    hi_word = (uint16_t)(chk_word);
    retry_cnt = (uint16_t)(acc);
    match_flag = (uint16_t)(hi_word);
    if ((uint8_t)(LO_BYTE(mask_val)) == (uint8_t)(0x30U)) goto L_0152;
    if ((uint8_t)(LO_BYTE(mask_val)) == (uint8_t)(0x3FU)) goto L_0152;
    mem_wr16(stack_seg, (uint16_t)(frame_bp - 0x55U), (uint16_t)(1U));
    if ((uint16_t)(row_val) != (uint16_t)(0U)) goto L_0152;
    row_val = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    acc = (uint16_t)(col_val);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    acc = (uint16_t)(len_val);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(acc));
    acc = (uint16_t)(pos_val);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(acc));
    SET_LO(acc, LO_BYTE(mask_val));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x6U), (uint8_t)(LO_BYTE(acc)));
L_0152:
    acc = (uint16_t)((uint16_t)(uintptr_t)&byte_val);
    acc = (uint16_t)(1U);
    acc = dfw_handle_operation_open(acc, col_val, len_val, pos_val, acc, stack_seg);
L_016C:
    pos_val = (uint16_t)((uint16_t)(pos_val) + 1U);
    goto L_0075;
L_0172:
    len_val = (uint16_t)((uint16_t)(len_val) + 1U);
    goto L_004E;
L_0178:
    col_val = (uint16_t)((uint16_t)(col_val) + 1U);
    goto L_002A;
L_017E:
    (void)match_flag;
    (void)retry_cnt;
    (void)active_id;
    (void)res_code;
    (void)field_off;
    (void)field_seg;
    return acc;
}

/**
 * @brief Diagnostic test executive: handle 'DSTM_exesubsys'
 * @address 8D67:0000 (phys 0x8D670, 268 bytes)
 * @strings "DSTM_exesubsys"
 */
uint16_t dtex_dstm_exesubsys(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8D67U;
    uint16_t extra_seg = 0x8D67U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    (void)flags_arg;

    SET_LO(cur_val, 0x13U);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x1U), (uint8_t)(4U));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(6U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = common_rom_e082_0000_fn(mode_arg, acc, stack_seg, acc, acc);
    acc = (uint16_t)(0x10CU);
    acc = (uint16_t)(0U);
    acc = common_diag_report_status(mode_arg, acc, acc, 0x8D67U);
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    acc = dfw_set_param_word_init(mode_arg);
    entry_seg = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xAU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x4U))) != (uint8_t)(0x13U)) goto L_0091;
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x5U))) != (uint8_t)(3U)) goto L_0091;
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x6U))) != (uint8_t)(0x27U)) goto L_0091;
L_0063:
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x28U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = common_ipc_recv_msg(entry_seg, acc, stack_seg, acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = dfw_send_ipc_msg(mode_arg, acc, stack_seg);
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
L_0091:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xAU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x4U))) != (uint8_t)(0x13U)) goto L_00A6;
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x5U))) != (uint8_t)(3U)) goto L_00A6;
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x6U))) == (uint8_t)(1U)) goto L_00C7;
L_00A6:
    acc = dfw_process_subsystem(mode_arg, loop_idx);
    acc = common_ui_draw_field(loop_idx, tmp_word);
    goto L_0063;
L_00C7:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x7U)));
    SET_HI(acc, 0U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x8U)));
    SET_HI(acc, 0U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x9U)));
    SET_HI(acc, 0U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(acc));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xAU) + 2U));
    SET_LO(acc, mem_rd8(extra_seg, (uint16_t)(src_off + 0xAU)));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x6U), (uint8_t)(LO_BYTE(acc)));
    acc = common_ui_draw_field(src_off, tmp_word);
    return acc;
}

/**
 * @brief Diagnostic test executive: Execute subsystem operation
 * @address 8D79:0000 (phys 0x8D790, 195 bytes)
 */
uint16_t dtex_handle_operation(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8D79U;
    uint16_t extra_seg = 0x8D79U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    (void)mode_arg;
    (void)idx_arg;

    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(extra_seg, src_off, (uint16_t)((uint16_t)(mem_rd16(extra_seg, src_off)) + 1U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x8D79U, 0xC4U)));
    data_seg = (uint16_t)(mem_rd16(0x8D79U, 0xC6U));
    acc = (uint16_t)(flags_arg);
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x8D79U, 0xC4U)));
    hi_word = (uint16_t)(mem_rd16(0x8D79U, 0xC6U));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x10U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x10U) + 2U));
    acc = dfw_set_param_word(mem_rd16(data_seg, dst_off));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x8D79U, 0xC4U)));
    hi_word = (uint16_t)(mem_rd16(0x8D79U, 0xC6U));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x10U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x10U) + 2U));
    acc = dfw_set_param_word(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x8D79U, 0xC4U)));
    hi_word = (uint16_t)(mem_rd16(0x8D79U, 0xC6U));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x10U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x10U) + 2U));
    acc = dfw_set_param_word(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
    cur_val = (uint16_t)(acc);
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x8D79U, 0xC4U)));
    data_seg = (uint16_t)(mem_rd16(0x8D79U, 0xC6U));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x10U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x10U) + 2U));
    SET_LO(acc, mem_rd8(extra_seg, (uint16_t)(src_off + 0x6U)));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    (void)state_val;
    return acc;
}

/**
 * @brief Diagnostic test executive: handle 'DTEX_diaghalt : expected diag id'
 * @address 90F6:0000 (phys 0x90F60, 195 bytes)
 * @strings "DTEX_diaghalt : expected diag id"
 */
uint16_t dtex_dtex_diaghalt_expected(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x90F6U;
    uint16_t extra_seg = 0x90F6U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    SET_LO(cur_val, 0x16U);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x1U), (uint8_t)(6U));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(6U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = common_rom_e082_0000_fn(mode_arg, acc, stack_seg, acc, acc);
    acc = (uint16_t)(0xC8U);
    acc = (uint16_t)(0U);
    acc = common_diag_report_status(mode_arg, acc, acc, 0x90F6U);
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xAU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x4U))) == (uint8_t)(0x16U)) goto L_0089;
    acc = common_ui_draw_field(acc, hi_word);
    acc = (uint16_t)(0xE9U);
    acc = (uint16_t)(0U);
    acc = common_diag_report_status(mode_arg, acc, acc, 0x90F6U);
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xAU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x4U))) == (uint8_t)(0x16U)) goto L_0089;
    acc = (uint16_t)(0x10AU);
    acc = (uint16_t)(2U);
    acc = common_diag_check_abort(mode_arg, acc, acc, 0x90F6U);
L_0089:
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(0x90F6U, 0xC4U));
    data_seg = mem_rd16(0x90F6U, (uint16_t)(0xC4U + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x7U)));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    acc = dtex_exec_routine_open(mode_arg, flags_arg, idx_arg, val_arg, src_off, tmp_word);
    acc = common_ui_draw_field(loop_idx, tmp_word);
    return acc;
}

/**
 * @brief Diagnostic test executive: Execute subsystem operation (init)
 * @address 9109:0000 (phys 0x91090, 140 bytes)
 */
uint16_t dtex_handle_operation_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = dfw_handle_operation(mode_arg, flags_arg, idx_arg, acc, stack_seg);
    entry_off = (uint16_t)(1U);
L_0023:
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = dfw_handle_operation_config(mode_arg, flags_arg, idx_arg, entry_off, acc, stack_seg);
    if ((uint8_t)(LO_BYTE(tmp_word)) == (uint8_t)(2U)) goto L_0062;
    if ((uint8_t)(LO_BYTE(tmp_word)) == (uint8_t)(4U)) goto L_0062;
    if ((uint8_t)(LO_BYTE(tmp_word)) == (uint8_t)(0x35U)) goto L_0062;
    acc = dtex_dtex_execurou_expected(mode_arg, flags_arg, idx_arg, entry_off);
L_0062:
    entry_off = (uint16_t)((uint16_t)(entry_off) + 1U);
    acc = dbg_poll_continue();
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0077;
    acc = (uint16_t)(entry_off);
    if ((uint16_t)(acc) <= (uint16_t)(cur_val)) goto L_0023;
L_0077:
    acc = (uint16_t)(entry_off);
    if ((uint16_t)(acc) <= (uint16_t)(cur_val)) goto L_0084;
    acc = (uint16_t)(1U);
    goto L_0086;
L_0084:
    acc = (uint16_t)(0U);
L_0086:
    return acc;
}

/**
 * @brief Diagnostic test executive: Execute subsystem operation (reset)
 * @address 9112:0000 (phys 0x91120, 124 bytes)
 */
uint16_t dtex_handle_operation_reset(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = dfw_handle_operation_init(mode_arg, flags_arg, acc, stack_seg);
    entry_off = (uint16_t)(1U);
L_0020:
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = dfw_handle_operation(mode_arg, flags_arg, entry_off, acc, stack_seg);
    if ((uint16_t)(tmp_word) == (uint16_t)(0U)) goto L_0052;
    acc = dtex_handle_operation_init(mode_arg, flags_arg, entry_off);
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0055;
L_0052:
    entry_off = (uint16_t)((uint16_t)(entry_off) + 1U);
L_0055:
    acc = dbg_poll_continue();
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0067;
    acc = (uint16_t)(entry_off);
    if ((uint16_t)(acc) <= (uint16_t)(cur_val)) goto L_0020;
L_0067:
    acc = (uint16_t)(entry_off);
    if ((uint16_t)(acc) <= (uint16_t)(cur_val)) goto L_0074;
    acc = (uint16_t)(1U);
    goto L_0076;
L_0074:
    acc = (uint16_t)(0U);
L_0076:
    return acc;
}

/**
 * @brief Diagnostic test executive: handle 'DTEX_execurou : expected diag status'
 * @address 911A:0000 (phys 0x911A0, 399 bytes)
 * @strings "DTEX_execurou : expected diag st"
 */
uint16_t dtex_dtex_execurou_expected(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x911AU;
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

    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = dfw_handle_operation_setup(mode_arg, flags_arg, idx_arg, val_arg, acc, stack_seg);
    if ((uint8_t)(LO_BYTE(cur_val)) != (uint8_t)(0U)) goto L_002A;
    goto L_0184;
L_002A:
    if ((uint16_t)(mode_arg) != (uint16_t)(1U)) goto L_0085;
    acc = (uint16_t)((uint16_t)(uintptr_t)&match_flag);
    acc = dfw_handle_operation_reset(mode_arg, flags_arg, idx_arg, val_arg, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    acc = dtex_process_entry_init(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    acc = dfw_format_board_label(work_word, saved_val, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    acc = dtex_exec_routine_open(mode_arg, flags_arg, idx_arg, val_arg, acc, stack_seg);
    goto L_0184;
L_0085:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = dfw_handle_operation_config(mode_arg, flags_arg, idx_arg, val_arg, acc, stack_seg);
    acc = (uint16_t)(1U);
    acc = dbg_exec_process_entry(mode_arg, flags_arg, idx_arg, val_arg, acc);
    if ((uint8_t)(LO_BYTE(entry_off)) != (uint8_t)(0x35U)) goto L_00D3;
    acc = dtex_dtex_exehuman_expected(mode_arg, flags_arg, idx_arg, val_arg);
    goto L_0184;
L_00D3:
    acc = dfw_set_param_word_init(mode_arg);
    active_id = (uint16_t)(acc);
L_00E1:
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x28U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&res_code);
    acc = common_ipc_recv_msg(active_id, acc, stack_seg, acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&res_code);
    acc = dfw_send_ipc_msg(mode_arg, acc, stack_seg);
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x14U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x14U) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x4U))) == (uint8_t)(0x16U)) goto L_0133;
    acc = dfw_process_subsystem(mode_arg, acc);
    acc = common_ui_draw_field(loop_idx, tmp_word);
L_0133:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x14U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x14U) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x4U))) != (uint8_t)(0x16U)) goto L_00E1;
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x5U))) != (uint8_t)(3U)) goto L_0148;
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x6U))) == (uint8_t)(2U)) goto L_015C;
L_0148:
    acc = (uint16_t)(0x190U);
    acc = (uint16_t)(1U);
    acc = common_diag_check_abort(mode_arg, acc, acc, 0x911AU);
L_015C:
    acc = dtex_exec_routine_open(mode_arg, flags_arg, idx_arg, val_arg, loop_idx, tmp_word);
    acc = common_ui_draw_field(loop_idx, tmp_word);
L_0184:
    acc = dbg_poll_continue();
    return acc;
}

/**
 * @brief Diagnostic test executive: Execute subsystem operation (setup)
 * @address 9137:0000 (phys 0x91370, 115 bytes)
 */
uint16_t dtex_handle_operation_setup(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = dfw_process_entry_init(mode_arg, acc, stack_seg);
    entry_off = (uint16_t)(1U);
L_001D:
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = dfw_handle_operation_init(mode_arg, entry_off, acc, stack_seg);
    if ((uint16_t)(tmp_word) == (uint16_t)(0U)) goto L_0049;
    acc = dtex_handle_operation_reset(mode_arg, entry_off);
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_004C;
L_0049:
    entry_off = (uint16_t)((uint16_t)(entry_off) + 1U);
L_004C:
    acc = dbg_poll_continue();
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_005E;
    acc = (uint16_t)(entry_off);
    if ((uint16_t)(acc) <= (uint16_t)(cur_val)) goto L_001D;
L_005E:
    acc = (uint16_t)(entry_off);
    if ((uint16_t)(acc) <= (uint16_t)(cur_val)) goto L_006B;
    acc = (uint16_t)(1U);
    goto L_006D;
L_006B:
    acc = (uint16_t)(0U);
L_006D:
    return acc;
}

/**
 * @brief Diagnostic test executive: Execute extended subsystem routine (reset)
 * @address 913F:0000 (phys 0x913F0, 380 bytes)
 */
uint16_t dtex_exec_routine_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x913FU;
    uint16_t stack_seg = 0U;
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

    if ((uint16_t)(mode_arg) == (uint16_t)(1U)) goto L_0011;
    goto L_00BC;
L_0011:
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = dfw_handle_operation_reset(mode_arg, flags_arg, idx_arg, val_arg, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&active_id);
    acc = (uint16_t)(0x902U);
    acc = io_in8_ptr(acc, acc, stack_seg);
    SET_LO(acc, LO_BYTE(active_id));
    SET_HI(acc, 0U);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(4U));
    acc = (uint16_t)(0x902U);
    acc = io_out8(acc, acc);
L_0050:
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = dtex_process_entry_init(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = dfw_format_board_label(state_val, cur_val, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = dtex_exec_routine_open(mode_arg, flags_arg, idx_arg, val_arg, acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(0x913FU, 0x17CU));
    data_seg = mem_rd16(0x913FU, (uint16_t)(0x17CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) >= (uint16_t)(0xFFFFU)) goto L_0097;
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
L_0097:
    acc = dbg_poll_continue();
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_00A7;
    if ((uint8_t)(LO_BYTE(loop_idx)) == (uint8_t)(0x30U)) goto L_0050;
L_00A7:
    SET_LO(acc, LO_BYTE(active_id));
    SET_HI(acc, 0U);
    acc = (uint16_t)(0x902U);
    acc = io_out8(acc, acc);
    goto L_0176;
L_00BC:
    acc = (uint16_t)(3U);
    acc = dbg_exec_process_entry(mode_arg, flags_arg, idx_arg, val_arg, acc);
    acc = dfw_set_param_word_init(mode_arg);
    entry_off = (uint16_t)(acc);
L_00E2:
    acc = dbg_poll_continue();
    if ((uint16_t)(acc) == (uint16_t)(1U)) goto L_00EF;
    goto L_0176;
L_00EF:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x28U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = common_ipc_recv_msg(entry_off, acc, stack_seg, acc, acc);
    saved_val = (uint16_t)(acc);
    acc = dbg_poll_continue();
    entry_seg = (uint16_t)(acc);
    if ((uint16_t)(saved_val) != (uint16_t)(0U)) goto L_011D;
    if ((uint16_t)(entry_seg) == (uint16_t)(1U)) goto L_00EF;
L_011D:
    if ((uint16_t)(saved_val) != (uint16_t)(1U)) goto L_015F;
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = dfw_send_ipc_msg(mode_arg, acc, stack_seg);
    retry_cnt = (uint16_t)(acc);
    match_flag = (uint16_t)(hi_word);
    acc = dtex_handle_operation_apply(mode_arg, flags_arg, idx_arg, val_arg, acc, hi_word);
    acc = common_ui_draw_field(retry_cnt, match_flag);
    goto L_00E2;
L_015F:
    acc = dtex_dtex_diaghalt_expected(mode_arg, flags_arg, idx_arg, val_arg);
    goto L_00E2;
L_0176:
    return acc;
}

/**
 * @brief Diagnostic test executive: Execute extended subsystem routine (setup)
 * @address 9157:0000 (phys 0x91570, 346 bytes)
 */
uint16_t dtex_exec_routine_setup(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9157U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    uint16_t saved_val = 0U;
    uint16_t work_word = 0U;
    uint16_t match_flag = 0U;

    if ((uint16_t)(mode_arg) == (uint16_t)(1U)) goto L_0011;
    goto L_00B8;
L_0011:
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = dfw_handle_operation_reset(mode_arg, flags_arg, idx_arg, val_arg, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&match_flag);
    acc = (uint16_t)(0x902U);
    acc = io_in8_ptr(acc, acc, stack_seg);
    SET_LO(acc, LO_BYTE(match_flag));
    SET_HI(acc, 0U);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(4U));
    acc = (uint16_t)(0x902U);
    acc = io_out8(acc, acc);
L_0050:
    acc = dbg_poll_continue();
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_00A3;
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = dtex_process_entry_init(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = dfw_format_board_label(state_val, cur_val, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = dtex_exec_routine_open(mode_arg, flags_arg, idx_arg, val_arg, acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(0x9157U, 0x15AU));
    data_seg = mem_rd16(0x9157U, (uint16_t)(0x15AU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) >= (uint16_t)(0xFFFFU)) goto L_0050;
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
    goto L_0050;
L_00A3:
    SET_LO(acc, LO_BYTE(match_flag));
    SET_HI(acc, 0U);
    acc = (uint16_t)(0x902U);
    acc = io_out8(acc, acc);
    goto L_0154;
L_00B8:
    acc = (uint16_t)(2U);
    acc = dbg_exec_process_entry(mode_arg, flags_arg, idx_arg, val_arg, acc);
    acc = dfw_set_param_word_init(mode_arg);
    entry_off = (uint16_t)(acc);
L_00DE:
    acc = dbg_poll_continue();
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0140;
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x28U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = common_ipc_recv_msg(entry_off, acc, stack_seg, acc, acc);
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_00DE;
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = dfw_send_ipc_msg(mode_arg, acc, stack_seg);
    work_word = (uint16_t)(acc);
    saved_val = (uint16_t)(hi_word);
    acc = dtex_handle_operation_apply(mode_arg, flags_arg, idx_arg, val_arg, acc, hi_word);
    acc = common_ui_draw_field(work_word, saved_val);
    goto L_00DE;
L_0140:
    acc = dtex_dtex_diaghalt_expected(mode_arg, flags_arg, idx_arg, val_arg);
L_0154:
    return acc;
}

/**
 * @brief Diagnostic test executive: handle 'DTEX_exehuman : expected diag status'
 * @address 916D:0000 (phys 0x916D0, 631 bytes)
 * @strings "DTEX_exehuman : expected diag st", "DTEX_exehuman : expected diag id"
 */
uint16_t dtex_dtex_exehuman_expected(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x916DU;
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

    active_id = (uint16_t)(0U);
    acc = diag_prepare_screen();
    acc = diag_scr_process_entry_init(mode_arg, flags_arg, idx_arg, val_arg);
    acc = (uint16_t)(0x280U);
    acc = (uint16_t)(0U);
    acc = common_diag_report_status(mode_arg, acc, acc, 0x916DU);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x4U))) == (uint8_t)(0x16U)) goto L_005C;
    acc = (uint16_t)(0x2AFU);
    acc = (uint16_t)(2U);
    acc = common_diag_check_abort(mode_arg, acc, acc, 0x916DU);
L_005C:
    acc = common_ui_draw_field(state_val, cur_val);
    SET_LO(tmp_word, 0xFCU);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x5U), (uint8_t)(1U));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(6U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = common_rom_e082_0000_fn(mode_arg, acc, stack_seg, acc, acc);
    acc = dfw_set_param_word_init(mode_arg);
    retry_cnt = (uint16_t)(acc);
    acc = dtex_input_value_out();
    match_flag = (uint16_t)(0U);
L_00A1:
    dst_off = (uint16_t)(mem_rd16(0x916DU, 0x278U));
    data_seg = mem_rd16(0x916DU, (uint16_t)(0x278U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) goto L_00B6;
    acc = vrtx_qsignal(acc);
L_00B6:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    dst_off = (uint16_t)(mem_rd16(0x916DU, 0x27CU));
    data_seg = mem_rd16(0x916DU, (uint16_t)(0x27CU + 2U));
    acc = common_ipc_recv_msg(mem_rd16(data_seg, dst_off), acc, stack_seg, acc, acc);
    work_word = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(frame_bp - 0x1DU));
    acc = (uint16_t)(0x4202U);
    acc = io_in8_ptr(acc, acc, stack_seg);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x1DU), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp - 0x1DU))) & (uint8_t)(1U)));
    if ((uint16_t)(match_flag) != (uint16_t)(0U)) goto L_0109;
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x4CU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&field_off);
    acc = common_ipc_recv_msg(retry_cnt, acc, stack_seg, acc, acc);
    match_flag = (uint16_t)(acc);
L_0109:
    if ((uint16_t)(work_word) != (uint16_t)(0U)) goto L_011B;
    if ((uint16_t)(match_flag) != (uint16_t)(0U)) goto L_011B;
    if ((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp - 0x1DU))) != (uint8_t)(1U)) goto L_00B6;
L_011B:
    if ((uint16_t)(work_word) == (uint16_t)(1U)) goto L_012A;
    if ((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp - 0x1DU))) == (uint8_t)(1U)) goto L_012A;
    goto L_01AC;
L_012A:
    if ((uint16_t)(work_word) != (uint16_t)(1U)) goto L_014A;
    dst_off = (uint16_t)(mem_rd16(0x916DU, 0x278U));
    data_seg = mem_rd16(0x916DU, (uint16_t)(0x278U + 2U));
    acc = (uint16_t)(saved_val);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    acc = dtex_dispatch_state_close(entry_seg, entry_off, 0U);
    goto L_0169;
L_014A:
    acc = (uint16_t)((uint16_t)(uintptr_t)&res_code);
    acc = (uint16_t)(0x4206U);
    acc = io_in8_ptr(acc, acc, stack_seg);
    SET_LO(acc, LO_BYTE(res_code));
    SET_HI(acc, 0U);
    acc = dtex_dispatch_state_start(acc);
L_0169:
    SET_LO(field_seg, LO_BYTE(acc));
    SET_LO(acc, LO_BYTE(field_seg));
    /* cwde  */
    acc = dtex_dispatch_state_update(acc);
    if ((uint8_t)(LO_BYTE(field_seg)) != (uint8_t)(0x51U)) goto L_0193;
    if ((uint16_t)(active_id) == (uint16_t)(0U)) goto L_018C;
    active_id = (uint16_t)(0U);
    goto L_01AC;
L_018C:
    active_id = (uint16_t)(1U);
    goto L_01AC;
L_0193:
    if ((uint8_t)(LO_BYTE(field_seg)) != (uint8_t)(0x58U)) goto L_01AC;
    acc = (uint16_t)(4U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
L_01AC:
    if ((uint16_t)(match_flag) == (uint16_t)(1U)) goto L_01B5;
    goto L_023F;
L_01B5:
    if ((uint8_t)(LO_BYTE(field_seg)) != (uint8_t)(0x58U)) goto L_01BE;
    goto L_023F;
L_01BE:
    if ((uint16_t)(active_id) != (uint16_t)(0U)) goto L_023F;
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x4CU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&field_off);
    acc = ipc_send_msg(retry_cnt, acc, stack_seg, acc, acc);
    acc = (uint16_t)(0U);
    acc = common_rom_e091_0000_fn(mode_arg, acc);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x4U))) == (uint8_t)(0xFCU)) goto L_022C;
    acc = (uint16_t)(4U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = dtex_dtex_procinteract_expected(mode_arg, state_val, cur_val);
    acc = (uint16_t)(4U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
L_022C:
    match_flag = (uint16_t)(0U);
    acc = common_ui_draw_field(state_val, cur_val);
L_023F:
    if ((uint8_t)(LO_BYTE(field_seg)) == (uint8_t)(0x58U)) goto L_0248;
    goto L_00A1;
L_0248:
    acc = dtex_process_entry_open();
    acc = dtex_dtex_diaghalt_expected(mode_arg, flags_arg, idx_arg, val_arg);
    acc = (uint16_t)(4U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    return acc;
}

/**
 * @brief Diagnostic test executive: Send IPC/VRTX notification message
 * @address 919A:0000 (phys 0x919A0, 193 bytes)
 */
uint16_t dtex_send_ipc_msg(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x919AU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;

    dst_off = (uint16_t)(mem_rd16(0x919AU, 0x14EU));
    data_seg = mem_rd16(0x919AU, (uint16_t)(0x14EU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) goto L_0026;
    acc = vrtx_qsignal(acc);
    dst_off = (uint16_t)(mem_rd16(0x919AU, 0x14EU));
    data_seg = mem_rd16(0x919AU, (uint16_t)(0x14EU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xFFFFU));
L_0026:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    dst_off = (uint16_t)(mem_rd16(0x919AU, 0x152U));
    data_seg = mem_rd16(0x919AU, (uint16_t)(0x152U + 2U));
    acc = common_ipc_recv_msg(mem_rd16(data_seg, dst_off), acc, stack_seg, acc, acc);
    loop_idx = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(frame_bp - 0xDU));
    acc = (uint16_t)(0x4202U);
    acc = io_in8_ptr(acc, acc, stack_seg);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0xDU), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp - 0xDU))) & (uint8_t)(1U)));
    if ((uint16_t)(loop_idx) != (uint16_t)(1U)) goto L_007C;
    dst_off = (uint16_t)(mem_rd16(0x919AU, 0x14EU));
    data_seg = mem_rd16(0x919AU, (uint16_t)(0x14EU + 2U));
    acc = (uint16_t)(tmp_word);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    acc = dtex_dispatch_state_close(state_val, cur_val, 0U);
L_0077:
    SET_LO(entry_seg, LO_BYTE(acc));
    goto L_00A7;
L_007C:
    if ((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp - 0xDU))) != (uint8_t)(1U)) goto L_00A3;
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(0x4206U);
    acc = io_in8_ptr(acc, acc, stack_seg);
    SET_LO(acc, LO_BYTE(entry_off));
    SET_HI(acc, 0U);
    acc = dtex_dispatch_state_start(acc);
    goto L_0077;
L_00A3:
    SET_LO(entry_seg, 0xFFU);
L_00A7:
    if ((uint8_t)(LO_BYTE(entry_seg)) != (uint8_t)(0x58U)) goto L_00B6;
    dst_off = (uint16_t)(mem_rd16(0x919AU, 0x156U));
    data_seg = mem_rd16(0x919AU, (uint16_t)(0x156U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
L_00B6:
    SET_LO(acc, LO_BYTE(entry_seg));
    SET_HI(acc, 0U);
    return acc;
}

/**
 * @brief Diagnostic test executive: Process subsystem entry/record
 * @address 919A:00C1 (phys 0x91A61, 64 bytes)
 */
uint16_t dtex_process_entry(void)
{
    uint16_t acc = 0U;
    uint16_t cur_val = 0U;

L_00C7:
    acc = dtex_send_ipc_msg();
    SET_LO(cur_val, LO_BYTE(acc));
    if ((uint8_t)(LO_BYTE(cur_val)) == (uint8_t)(0xFFU)) goto L_00E3;
    SET_LO(acc, LO_BYTE(cur_val));
    SET_HI(acc, 0U);
    acc = dtex_dispatch_state_stop(acc);
L_00E3:
    if ((uint8_t)(LO_BYTE(cur_val)) == (uint8_t)(0x58U)) goto L_00FB;
    if ((uint8_t)(LO_BYTE(cur_val)) == (uint8_t)(0xDU)) goto L_00FB;
    if ((uint8_t)(LO_BYTE(cur_val)) == (uint8_t)(0x3CU)) goto L_00FB;
    if ((uint8_t)(LO_BYTE(cur_val)) != (uint8_t)(0x3EU)) goto L_00C7;
L_00FB:
    return acc;
}

/**
 * @brief Diagnostic test executive: handle 'Enter (y) yes to continue execution'
 * @address 919A:0101 (phys 0x91AA1, 77 bytes)
 * @strings "Enter (y) yes to continue execut"
 */
uint16_t dtex_enter_yes_continue(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x919AU;
    uint16_t cur_val = 0U;

    acc = dtex_send_ipc_msg();
    SET_LO(cur_val, LO_BYTE(acc));
    if ((uint8_t)(LO_BYTE(cur_val)) != (uint8_t)(0x51U)) goto L_013F;
    acc = (uint16_t)(0x15EU);
    acc = (uint16_t)(0x162U);
    acc = dtex_copy_text_field_reset(acc, 0x919AU, acc, 0x919AU);
    dst_off = (uint16_t)(mem_rd16(0x919AU, 0x156U));
    data_seg = mem_rd16(0x919AU, (uint16_t)(0x156U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_013B;
    dst_off = (uint16_t)(mem_rd16(0x919AU, 0x15AU));
    data_seg = mem_rd16(0x919AU, (uint16_t)(0x15AU + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) == (uint8_t)(0x79U)) goto L_0145;
L_013B:
    acc = (uint16_t)(0U);
    goto L_0148;
L_013F:
    if ((uint8_t)(LO_BYTE(cur_val)) == (uint8_t)(0x58U)) goto L_013B;
L_0145:
    acc = (uint16_t)(1U);
L_0148:
    return acc;
}

/**
 * @brief Diagnostic test executive: Process subsystem entry/record (init)
 * @address 91B3:0000 (phys 0x91B30, 45 bytes)
 */
uint16_t dtex_process_entry_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x91B3U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x7U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xBU), (uint16_t)(0U));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    return acc;
}

/**
 * @brief Diagnostic test executive: Execute subsystem operation (config)
 * @address 91B6:0000 (phys 0x91B60, 148 bytes)
 */
uint16_t dtex_handle_operation_config(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x91B6U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t carry_bit = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    state_val = (uint16_t)(0U);
    cur_val = (uint16_t)(0U);
L_0012:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    SET_LO(tmp_word, LO_BYTE(acc));
    /* cwde  */
    if ((uint16_t)(acc) == (uint16_t)(0x20U)) goto L_0026;
    if ((uint8_t)(LO_BYTE(tmp_word)) != (uint8_t)(9U)) goto L_002B;
L_0026:
    mode_arg = (uint16_t)((uint16_t)(mode_arg) + 1U);
    goto L_0012;
L_002B:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mode_arg = (uint16_t)((uint16_t)(mode_arg) + 1U);
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    SET_LO(tmp_word, LO_BYTE(acc));
    /* cwde  */
    if ((int16_t)(acc) < (int16_t)(0x30U)) goto L_0042;
    if ((int8_t)(LO_BYTE(tmp_word)) <= (int8_t)(0x39U)) goto L_004E;
L_0042:
    if ((int8_t)(LO_BYTE(tmp_word)) < (int8_t)(0x61U)) goto L_0088;
    if ((int8_t)(LO_BYTE(tmp_word)) > (int8_t)(0x66U)) goto L_0088;
L_004E:
    count = (uint16_t)(4U);
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
L_0057:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    hi_word = (uint16_t)(rotl16((uint16_t)(hi_word), (uint8_t)(1U)));
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_0057;
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    if ((int8_t)(LO_BYTE(tmp_word)) >= (int8_t)(0x61U)) goto L_007D;
    SET_LO(acc, LO_BYTE(tmp_word));
    /* cwde  */
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) - (uint16_t)(0x30U));
L_0072:
    acc = (uint16_t)(dst_off);
    /* cdq  */
    state_val = (uint16_t)((uint16_t)(state_val) + (uint16_t)(acc));
    cur_val = (uint16_t)((uint16_t)(cur_val) + (uint16_t)(hi_word) + carry_bit);
    goto L_002B;
L_007D:
    SET_LO(acc, LO_BYTE(tmp_word));
    /* cwde  */
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) - (uint16_t)(0x57U));
    goto L_0072;
L_0088:
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
    return acc;
}

/**
 * @brief Diagnostic test executive: Update compact parameter/status word
 * @address 91B6:0094 (phys 0x91BF4, 18 bytes)
 */
uint16_t dtex_set_param_word(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x91B6U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1422U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1422U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Diagnostic test executive: Update compact parameter/status word (init)
 * @address 91B6:00A6 (phys 0x91C06, 18 bytes)
 */
uint16_t dtex_set_param_word_init(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x91B6U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1422U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1422U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Diagnostic test executive: Execute subsystem operation (open)
 * @address 91B6:00B8 (phys 0x91C18, 84 bytes)
 */
uint16_t dtex_handle_operation_open(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x91B6U;
    uint16_t extra_seg = 0x91B6U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    src_off = (uint16_t)(mem_rd16(0x91B6U, 0x142AU));
    extra_seg = mem_rd16(0x91B6U, (uint16_t)(0x142AU + 2U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1426U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1426U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(4U));
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(0x91B6U, 0x142EU)); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x91B6U, 0x1430U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, src_off)));
    hi_word = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x2U)));
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    cur_val = (uint16_t)(0U);
L_00EC:
    if ((int16_t)(cur_val) >= (int16_t)(0x37U)) goto L_0100;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x6U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x6U) + 2U));
    tmp_word = (uint16_t)((uint16_t)(tmp_word) + 1U);
    mem_wr8(data_seg, dst_off, (uint8_t)(0x20U));
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_00EC;
L_0100:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x6U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x6U) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    (void)state_val;
    return acc;
}

/**
 * @brief Diagnostic test executive: Process subsystem entry/record (reset)
 * @address 91B6:010C (phys 0x91C6C, 63 bytes)
 */
uint16_t dtex_process_entry_reset(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x91B6U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1426U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1426U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(4U));
L_011A:
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1426U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1426U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((int16_t)(acc) > (int16_t)(0x1AU)) goto L_0135;
    acc = dtex_handle_operation_open();
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1426U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1426U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + (uint16_t)(2U)));
    goto L_011A;
L_0135:
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1426U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1426U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(4U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1432U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1432U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Diagnostic test executive: Process subsystem entry/record (setup)
 * @address 91B6:014B (phys 0x91CAB, 62 bytes)
 */
uint16_t dtex_process_entry_setup(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x91B6U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    acc = dtex_process_entry_reset();
    entry_off = (uint16_t)(1U);
    loop_idx = (uint16_t)(0x102U);
    tmp_word = (uint16_t)(0x225U);
    state_val = (uint16_t)(0x28EU);
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1436U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1436U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = dtex_dispatch_state_apply(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    return acc;
}

/**
 * @brief Diagnostic test executive: Execute subsystem operation (close)
 * @address 91B6:0189 (phys 0x91CE9, 84 bytes)
 */
uint16_t dtex_handle_operation_close(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x91B6U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x143AU));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x143AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x143EU));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x143EU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(2U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1442U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1442U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    entry_off = (uint16_t)(1U);
    loop_idx = (uint16_t)(0x290U);
    tmp_word = (uint16_t)(0x225U);
    state_val = (uint16_t)(0x29FU);
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1436U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1436U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = dtex_dispatch_state_apply(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    return acc;
}

/**
 * @brief Diagnostic test executive: Execute subsystem operation (start)
 * @address 91B6:01DD (phys 0x91D3D, 158 bytes)
 */
uint16_t dtex_handle_operation_start(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x91B6U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1446U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1446U + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x8U)));
    SET_LO(entry_off, LO_BYTE(acc));
    acc = (uint16_t)(idx_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x91B6U, 0x144AU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(dst_off));
    hi_word = (uint16_t)(mem_rd16(0x91B6U, 0x1448U));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
L_0205:
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
    state_val = (uint16_t)((uint16_t)(state_val) + (uint16_t)(0xAU));
    acc = memcpy_ds(acc, hi_word, mode_arg, flags_arg, acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mode_arg = (uint16_t)((uint16_t)(mode_arg) + (uint16_t)(0xAU));
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U))) >= (int16_t)(0U)) goto L_0205;
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1446U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1446U + 2U));
    SET_LO(acc, LO_BYTE(entry_off));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x8U), (uint8_t)(LO_BYTE(acc)));
    tmp_word = (uint16_t)(0U);
L_0240:
    if ((int16_t)(tmp_word) >= (int16_t)(0xBU)) goto L_0275;
    loop_idx = (uint16_t)(0U);
L_024B:
    if ((int16_t)(loop_idx) >= (int16_t)(5U)) goto L_0270;
    acc = (uint16_t)(tmp_word);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x91B6U, 0x1450U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x91B6U, 0x144CU)));
    data_seg = (uint16_t)(mem_rd16(0x91B6U, 0x144EU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(loop_idx));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x20U));
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + 1U);
    goto L_024B;
L_0270:
    tmp_word = (uint16_t)((uint16_t)(tmp_word) + 1U);
    goto L_0240;
L_0275:
    return acc;
}

/**
 * @brief Diagnostic test executive: Process subsystem entry/record (config)
 * @address 91B6:027B (phys 0x91DDB, 37 bytes)
 */
uint16_t dtex_process_entry_config(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x91B6U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x14F0U);
    acc = dtex_handle_operation_start(acc, 0x91B6U, acc);
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1452U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1452U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x168AU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0x91B6U));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Diagnostic test executive: handle 'Input value out of range - limit set'
 * @address 91B6:02A0 (phys 0x91E00, 206 bytes)
 * @strings "Input value out of range - limit"
 */
uint16_t dtex_input_value_out(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x91B6U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(4U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = str_copy(mem_rd16(0x91B6U, 0x1456U), mem_rd16(0x91B6U, 0x1458U), mem_rd16(0x91B6U, 0x14D0U), mem_rd16(0x91B6U, 0x14D2U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x145AU));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x145AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x145EU));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x145EU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1462U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1462U + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(3U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x143AU));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x143AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x143EU));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x143EU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(2U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1442U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1442U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    acc = (uint16_t)(0x2A0U);
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1466U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1466U + 2U));
    acc = common_ui_clear_field(mem_rd16(data_seg, dst_off), acc);
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x142AU));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x142AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    acc = dtex_process_entry_reset();
    acc = dtex_process_entry_config();
    acc = (uint16_t)(mem_rd16(0x91B6U, 0x1446U));
    hi_word = (uint16_t)(mem_rd16(0x91B6U, 0x1448U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x146AU));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x146AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    acc = (uint16_t)(0xBU);
    acc = dtex_exec_routine_config(acc);
    acc = dtex_set_param_word_init();
    acc = dtex_sched_process_entry_apply();
    acc = (uint16_t)(4U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Diagnostic test executive: Process subsystem entry/record (open)
 * @address 91B6:036E (phys 0x91ECE, 80 bytes)
 */
uint16_t dtex_process_entry_open(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x91B6U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x142AU));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x142AU + 2U));
    acc = common_ui_draw_field(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    acc = (uint16_t)(4U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(mem_rd16(0x91B6U, 0x146EU));
    hi_word = (uint16_t)(mem_rd16(0x91B6U, 0x1470U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x146AU));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x146AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    acc = dtex_sched_process_entry_refresh();
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x145EU));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x145EU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Diagnostic test executive: Execute subsystem operation (stop)
 * @address 91B6:03BE (phys 0x91F1E, 85 bytes)
 */
uint16_t dtex_handle_operation_stop(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x91B6U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    entry_off = (uint16_t)(1U);
    loop_idx = (uint16_t)(1U);
    tmp_word = (uint16_t)(0x1C1U);
    state_val = (uint16_t)(0x3FU);
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1436U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1436U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = dtex_dispatch_state_apply(acc, stack_seg);
    loop_idx = (uint16_t)(0x41U);
    tmp_word = (uint16_t)(0x225U);
    state_val = (uint16_t)(0x100U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = dtex_dispatch_state_apply(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    return acc;
}

/**
 * @brief Diagnostic test executive: Dispatch operation via switch jump table
 * @address 91B6:0413 (phys 0x91F73, 208 bytes)
 */
uint16_t dtex_dispatch_state(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x91B6U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    if ((uint16_t)(acc) <= (uint16_t)(3U)) goto L_0427;
    goto L_04DD;
L_0427:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 3U: goto L_0445;
        default: break;
    }
    frame_bp = (uint16_t)((uint16_t)(frame_bp) + 1U);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x8BU));
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    SET_HI(count, (uint8_t)(HI_BYTE(count)) | (uint8_t)(mem_rd8(data_seg, 0x3EC5U)));
    /* bound dx, dword ptr [si] */
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    goto L_04DD;
L_0445:
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1436U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1436U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_049A;
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1472U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1472U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_049A;
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x145EU));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x145EU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_049A;
    acc = dtex_process_entry_open();
    acc = diag_clear_screen();
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1482U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1482U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x147EU));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x147EU + 2U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x147AU));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x147AU + 2U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1476U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1476U + 2U));
    acc = diag_scr_process_entry_init(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off));
    acc = dtex_input_value_out();
    goto L_04CF;
L_049A:
    acc = dtex_process_entry_reset();
    acc = dtex_handle_operation_stop();
    entry_off = (uint16_t)(1U);
    loop_idx = (uint16_t)(0x101U);
    tmp_word = (uint16_t)(0x225U);
    state_val = (uint16_t)(0x29FU);
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1436U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1436U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = dtex_dispatch_state_apply(acc, stack_seg);
L_04CF:
    acc = dtex_sched_process_entry_refresh();
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x145AU));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x145AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
L_04DD:
    (void)base;
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    return acc;
}

/**
 * @brief Diagnostic test executive: Copy/measure string field
 * @address 91B6:04E3 (phys 0x92043, 178 bytes)
 */
uint16_t dtex_copy_text_field(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x91B6U;
    uint16_t extra_seg = 0x91B6U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    uint16_t saved_val = 0U;
    uint16_t work_word = 0U;
    uint16_t match_flag = 0U;

    src_off = (uint16_t)(mem_rd16(0x91B6U, 0x142AU));
    extra_seg = mem_rd16(0x91B6U, (uint16_t)(0x142AU + 2U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1426U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1426U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(4U));
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(0x91B6U, 0x142EU)); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x91B6U, 0x1430U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, src_off)));
    hi_word = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x2U)));
    match_flag = (uint16_t)(acc);
    work_word = (uint16_t)(hi_word);
    acc = dtex_handle_operation_open();
    saved_val = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1426U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1426U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(0x37U);
    loop_idx = (uint16_t)(1U);
    tmp_word = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1436U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1436U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(2U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = dtex_dispatch_state_sync(acc, stack_seg, match_flag, work_word);
    acc = str_copy(match_flag, work_word, mode_arg, flags_arg);
    acc = str_len(match_flag, work_word);
    entry_off = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = dtex_dispatch_state_sync(acc, stack_seg, match_flag, work_word);
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    (void)entry_off;
    (void)entry_seg;
    return acc;
}

/**
 * @brief Diagnostic test executive: Process subsystem entry/record (close)
 * @address 91B6:0595 (phys 0x920F5, 74 bytes)
 */
uint16_t dtex_process_entry_close(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x91B6U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    uint16_t saved_val = 0U;

    acc = (uint16_t)(mode_arg);
    saved_val = (uint16_t)(acc);
    acc = (uint16_t)(flags_arg);
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(1U);
    loop_idx = (uint16_t)(1U);
    tmp_word = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1436U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1436U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(2U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&idx_arg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = dtex_dispatch_state_sync(acc, stack_seg, acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    (void)entry_off;
    (void)entry_seg;
    return acc;
}

/**
 * @brief Diagnostic test executive: Dispatch operation via switch jump table (init)
 * @address 91B6:05DF (phys 0x9213F, 184 bytes)
 */
uint16_t dtex_dispatch_state_init(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x91B6U;
    uint16_t extra_seg = 0x91B6U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1462U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1462U + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    SET_HI(acc, 0U);
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    if ((uint16_t)(acc) <= (uint16_t)(2U)) goto L_05F9;
    goto L_067B;
L_05F9:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_0608;
        case 1U: goto L_061B;
        case 2U: goto L_062C;
        default: break;
    }
    mem_wr8(data_seg, 0x61BU, (uint8_t)((uint8_t)(mem_rd8(data_seg, 0x61BU)) | (uint8_t)(LO_BYTE(acc))));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) - (uint8_t)(6U));
L_0608:
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1426U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1426U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((int16_t)(acc) <= (int16_t)(0x1AU)) goto L_067B;
    acc = dtex_process_entry_setup();
    goto L_067B;
L_061B:
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1426U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1426U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((int16_t)(acc) <= (int16_t)(4U)) goto L_067B;
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) - (uint16_t)(2U)));
    goto L_067B;
L_062C:
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1426U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1426U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((int16_t)(acc) <= (int16_t)(0x1AU)) goto L_067B;
    mem_wr16(data_seg, dst_off, (uint16_t)(4U));
L_063C:
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1426U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1426U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0x1AU)) goto L_067B;
    src_off = (uint16_t)(mem_rd16(0x91B6U, 0x142AU));
    extra_seg = mem_rd16(0x91B6U, (uint16_t)(0x142AU + 2U));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(0x91B6U, 0x142EU)); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x91B6U, 0x1430U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, src_off)));
    hi_word = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x2U)));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = dtex_copy_text_field(acc, hi_word);
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1426U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1426U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + (uint16_t)(2U)));
    goto L_063C;
L_067B:
    acc = dtex_copy_text_field(mode_arg, flags_arg);
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1426U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1426U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + (uint16_t)(2U)));
    (void)base;
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Diagnostic test executive: Process subsystem entry/record (start)
 * @address 91B6:0697 (phys 0x921F7, 48 bytes)
 */
uint16_t dtex_process_entry_start(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x91B6U;
    uint16_t frame_bp = 0U;

    if ((int16_t)(mode_arg) >= (int16_t)(0U)) goto L_06A9;
    mode_arg = (uint16_t)(0U);
    goto L_06B4;
L_06A9:
    if ((int16_t)(mode_arg) <= (int16_t)(0xBU)) goto L_06B4;
    mode_arg = (uint16_t)(0xBU);
L_06B4:
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(4U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1426U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1426U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Diagnostic test executive: Copy/measure string field (init)
 * @address 91B6:06C7 (phys 0x92227, 190 bytes)
 */
uint16_t dtex_copy_text_field_init(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x91B6U;
    uint16_t extra_seg = 0x91B6U;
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

    src_off = (uint16_t)(mem_rd16(0x91B6U, 0x142AU));
    extra_seg = mem_rd16(0x91B6U, (uint16_t)(0x142AU + 2U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1426U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1426U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(6U));
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(0x91B6U, 0x142EU)); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x91B6U, 0x1430U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, src_off)));
    hi_word = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x2U)));
    retry_cnt = (uint16_t)(acc);
    match_flag = (uint16_t)(hi_word);
    acc = str_len(acc, hi_word);
    work_word = (uint16_t)(acc);
    retry_cnt = (uint16_t)((uint16_t)(retry_cnt) + (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x14U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x14U) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x20U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x1U), (uint8_t)(0x3AU));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x2U), (uint8_t)(0x20U));
    acc = (uint16_t)(retry_cnt);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(3U));
    acc = str_copy(acc, match_flag, mem_rd16(0x91B6U, 0x1486U), mem_rd16(0x91B6U, 0x1488U));
    acc = (uint16_t)(work_word);
    saved_val = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1426U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1426U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    entry_seg = (uint16_t)(acc);
    acc = str_len(retry_cnt, match_flag);
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(1U);
    tmp_word = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1436U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1436U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(2U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = dtex_dispatch_state_sync(acc, stack_seg, retry_cnt, match_flag);
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    (void)entry_off;
    (void)entry_seg;
    return acc;
}

/**
 * @brief Diagnostic test executive: Execute subsystem operation (update)
 * @address 91B6:0785 (phys 0x922E5, 138 bytes)
 */
uint16_t dtex_handle_operation_update(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x91B6U;
    uint16_t extra_seg = 0x91B6U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    cur_val = (uint16_t)(1U);
    state_val = (uint16_t)(0U);
L_0797:
    if ((int16_t)(state_val) >= (int16_t)(0xBU)) goto L_07FE;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((int8_t)(mem_rd8(data_seg, dst_off)) < (int8_t)(0x20U)) goto L_07FE;
    if ((int8_t)(mem_rd8(data_seg, dst_off)) > (int8_t)(0x7EU)) goto L_07FE;
    acc = (uint16_t)(cur_val);
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x91B6U, 0x144AU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x91B6U, 0x1446U)));
    data_seg = (uint16_t)(mem_rd16(0x91B6U, 0x1448U));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(extra_seg, src_off));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x9U), (uint8_t)(LO_BYTE(acc)));
    acc = (uint16_t)(state_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x91B6U, 0x1450U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x91B6U, 0x144CU)));
    data_seg = (uint16_t)(mem_rd16(0x91B6U, 0x144EU));
    SET_LO(acc, mem_rd8(extra_seg, src_off));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x2U), (uint8_t)(LO_BYTE(acc)));
    dst_off = (uint16_t)(state_val);
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x91B6U, 0x148AU)));
    data_seg = (uint16_t)(mem_rd16(0x91B6U, 0x148CU));
    mode_arg = (uint16_t)((uint16_t)(mode_arg) + 1U);
    SET_LO(acc, mem_rd8(extra_seg, src_off));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    goto L_0797;
L_07FE:
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x148AU));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x148AU + 2U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(state_val));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    (void)hi_word;
    return acc;
}

/**
 * @brief Diagnostic test executive: Process subsystem entry/record (stop)
 * @address 91B6:080F (phys 0x9236F, 51 bytes)
 */
uint16_t dtex_process_entry_stop(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x91B6U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;

L_0814:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) == (uint8_t)(0U)) goto L_083E;
    if ((int8_t)(mem_rd8(data_seg, dst_off)) < (int8_t)(0x41U)) goto L_0833;
    if ((int8_t)(mem_rd8(data_seg, dst_off)) > (int8_t)(0x46U)) goto L_0833;
    mem_wr8(data_seg, dst_off, (uint8_t)((uint8_t)(mem_rd8(data_seg, dst_off)) + (uint8_t)(0x20U)));
L_0829:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mode_arg = (uint16_t)((uint16_t)(mode_arg) + 1U);
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    goto L_0814;
L_0833:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x20U)) goto L_0829;
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
L_083E:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    return acc;
}

/**
 * @brief Diagnostic test executive: Execute extended subsystem routine (config)
 * @address 91B6:0842 (phys 0x923A2, 358 bytes)
 */
uint16_t dtex_exec_routine_config(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x91B6U;
    uint16_t extra_seg = 0x91B6U;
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

    src_off = (uint16_t)(mem_rd16(0x91B6U, 0x1442U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1442U + 2U));
    dst_off = (uint16_t)(mem_rd16(data_seg, src_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x91B6U, 0x148EU)));
    data_seg = (uint16_t)(mem_rd16(0x91B6U, 0x1490U));
    acc = (uint16_t)(mode_arg);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(0x91B6U, 0x1446U));
    hi_word = (uint16_t)(mem_rd16(0x91B6U, 0x1448U));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1452U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1452U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
L_0882:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    if ((int16_t)(mem_rd16(data_seg, dst_off)) >= (int16_t)(0U)) goto L_088D;
    goto L_09A2;
L_088D:
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0x91B6U, (uint16_t)(dst_off + 0x17A2U)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x91B6U, 0x1492U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x17BCU));
    hi_word = (uint16_t)(0x91B6U);
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    match_flag = (uint16_t)(acc);
    work_word = (uint16_t)(hi_word);
    saved_val = (uint16_t)(1U);
L_08BA:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x12U) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0U)) goto L_08C5;
    goto L_0968;
L_08C5:
    if ((uint16_t)(saved_val) != (uint16_t)(0U)) goto L_08CE;
    goto L_0968;
L_08CE:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x12U) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) == (uint8_t)(0U)) goto L_0953;
    if ((uint16_t)(saved_val) == (uint16_t)(0U)) goto L_0953;
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    SET_LO(acc, mem_rd8(extra_seg, (uint16_t)(src_off + 0x9U)));
    if ((uint8_t)(LO_BYTE(acc)) != (uint8_t)(mem_rd8(data_seg, dst_off))) goto L_094D;
    saved_val = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x8U))) == (uint8_t)(0x32U)) goto L_08CE;
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x8U), (uint8_t)(0x32U));
    acc = (uint16_t)(2U);
    acc = dmm_handle_operation_stop(src_off, cur_val, loop_idx);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x12U) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    if ((uint16_t)(acc) == (uint16_t)(0x3CU)) goto L_0921;
    if ((uint16_t)(acc) == (uint16_t)(0x3EU)) goto L_0941;
    goto L_08CE;
L_0921:
L_092B:
    acc = dmm_copy_text_field_reset(state_val, cur_val, loop_idx, tmp_word);
    goto L_08CE;
L_0941:
    goto L_092B;
L_094D:
    match_flag = (uint16_t)((uint16_t)(match_flag) + 1U);
    goto L_08CE;
L_0953:
    entry_seg = (uint16_t)((uint16_t)(entry_seg) + (uint16_t)(6U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    match_flag = (uint16_t)(acc);
    work_word = (uint16_t)(hi_word);
    goto L_08BA;
L_0968:
    if ((uint16_t)(saved_val) == (uint16_t)(0U)) goto L_0997;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x8U))) != (uint8_t)(0x32U)) goto L_0997;
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x9U))) == (uint8_t)(0x20U)) goto L_0997;
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x8U), (uint8_t)(0x31U));
    acc = (uint16_t)(1U);
    acc = dmm_handle_operation_stop(dst_off, cur_val, loop_idx);
L_0997:
    state_val = (uint16_t)((uint16_t)(state_val) + (uint16_t)(0xAU));
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + (uint16_t)(6U));
    goto L_0882;
L_09A2:
    (void)entry_off;
    (void)work_word;
    return acc;
}

/**
 * @brief Diagnostic test executive: Dispatch operation via switch jump table (reset)
 * @address 91B6:09A8 (phys 0x92508, 1149 bytes)
 * @strings "%0.3f", "%-2x", "%-4x"
 */
uint16_t dtex_dispatch_state_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x91B6U;
    uint16_t extra_seg = 0x91B6U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    (void)idx_arg;

    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x149CU));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x149CU + 2U));
    acc = (uint16_t)(mode_arg);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    cur_val = (uint16_t)(0U);
L_09BF:
    if ((int16_t)(cur_val) >= (int16_t)(0xAU)) goto L_09E0;
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1494U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1494U + 2U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(cur_val));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1498U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1498U + 2U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(cur_val));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_09BF;
L_09E0:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x5U)));
    SET_HI(acc, 0U);
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    if ((uint16_t)(acc) <= (uint16_t)(7U)) goto L_09F1;
    goto L_0D5B;
L_09F1:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_0A0A;
        case 1U: goto L_0A93;
        case 2U: goto L_0B30;
        case 3U: goto L_0BC6;
        case 4U: goto L_0C5E;
        case 5U: goto L_0CD3;
        case 6U: goto L_0D46;
        case 7U: goto L_0D56;
        default: break;
    }
    SET_LO(count, (uint8_t)(LO_BYTE(count)) | (uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off))));
    { uint16_t swap_tmp = (uint16_t)(base); base = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    SET_HI(hi_word, (uint8_t)(HI_BYTE(hi_word)) | (uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(src_off));
    base = (uint16_t)((uint16_t)(base) | (uint16_t)(flags_arg));
    mem_wr16(data_seg, src_off, (uint16_t)(rotr16((uint16_t)(mem_rd16(data_seg, src_off)), (uint8_t)(LO_BYTE(count)))));
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(0xD56U));
L_0A0A:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    fpu_wait();
    fpu_push(fpu_rd_f32(data_seg, (uint16_t)(dst_off + 0x6U)));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14A0U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14A0U + 2U));
    fpu_wait();
    fpu_wr_f32(data_seg, dst_off, fpu_pop());
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    fpu_wait();
    fpu_push(fpu_rd_f32(data_seg, (uint16_t)(dst_off + 0xAU)));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14A4U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14A4U + 2U));
    fpu_wait();
    fpu_wr_f32(data_seg, dst_off, fpu_pop());
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14A0U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14A0U + 2U));
    fpu_wait();
    fpu_push(fpu_rd_f32(data_seg, dst_off));
    acc = fpu_push_double();
    acc = (uint16_t)(0x1A4EU);
    acc = sprintf_a(mem_rd16(0x91B6U, 0x1494U), mem_rd16(0x91B6U, 0x1496U), acc, 0x91B6U);
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14A4U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14A4U + 2U));
    fpu_wait();
    fpu_push(fpu_rd_f32(data_seg, dst_off));
    acc = fpu_push_double();
    acc = (uint16_t)(0x1A54U);
    acc = sprintf_a(mem_rd16(0x91B6U, 0x1498U), mem_rd16(0x91B6U, 0x149AU), acc, 0x91B6U);
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1494U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1494U + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x9U), (uint8_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1498U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1498U + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x9U), (uint8_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14A8U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14A8U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(9U));
    state_val = (uint16_t)(0U);
    goto L_0D5B;
L_0A93:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x6U)));
    SET_HI(acc, 0U);
    /* cdq  */
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14ACU));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14ACU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x7U)));
    SET_HI(acc, 0U);
    /* cdq  */
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14B0U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14B0U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14ACU));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14ACU + 2U));
    acc = (uint16_t)(0x1A5AU);
    acc = sprintf_a(mem_rd16(0x91B6U, 0x1494U), mem_rd16(0x91B6U, 0x1496U), acc, 0x91B6U, mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    acc = dtex_process_entry_stop(mem_rd16(0x91B6U, 0x1494U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14B0U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14B0U + 2U));
    acc = (uint16_t)(0x1A5FU);
    acc = sprintf_a(mem_rd16(0x91B6U, 0x1498U), mem_rd16(0x91B6U, 0x149AU), acc, 0x91B6U, mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    acc = dtex_process_entry_stop(mem_rd16(0x91B6U, 0x1498U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14A8U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14A8U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(2U));
L_0B28:
    state_val = (uint16_t)(5U);
    goto L_0D5B;
L_0B30:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    hi_word = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14ACU));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14ACU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)));
    hi_word = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14B0U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14B0U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14ACU));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14ACU + 2U));
    acc = (uint16_t)(0x1A64U);
    acc = sprintf_a(mem_rd16(0x91B6U, 0x1494U), mem_rd16(0x91B6U, 0x1496U), acc, 0x91B6U, mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    acc = dtex_process_entry_stop(mem_rd16(0x91B6U, 0x1494U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14B0U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14B0U + 2U));
    acc = (uint16_t)(0x1A69U);
    acc = sprintf_a(mem_rd16(0x91B6U, 0x1498U), mem_rd16(0x91B6U, 0x149AU), acc, 0x91B6U, mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    acc = dtex_process_entry_stop(mem_rd16(0x91B6U, 0x1498U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14A8U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14A8U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(4U));
    goto L_0B28;
L_0BC6:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14ACU));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14ACU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14B0U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14B0U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14ACU));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14ACU + 2U));
    acc = (uint16_t)(0x1A6EU);
    acc = sprintf_a(mem_rd16(0x91B6U, 0x1494U), mem_rd16(0x91B6U, 0x1496U), acc, 0x91B6U, mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    acc = dtex_process_entry_stop(mem_rd16(0x91B6U, 0x1494U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14B0U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14B0U + 2U));
    acc = (uint16_t)(0x1A73U);
    acc = sprintf_a(mem_rd16(0x91B6U, 0x1498U), mem_rd16(0x91B6U, 0x149AU), acc, 0x91B6U, mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    acc = dtex_process_entry_stop(mem_rd16(0x91B6U, 0x1498U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14A8U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14A8U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(8U));
    goto L_0B28;
L_0C5E:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    /* cdq  */
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14B4U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14B4U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)));
    /* cdq  */
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14B8U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14B8U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14B4U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14B4U + 2U));
    acc = (uint16_t)(0x1A78U);
    acc = sprintf_a(mem_rd16(0x91B6U, 0x1494U), mem_rd16(0x91B6U, 0x1496U), acc, 0x91B6U, mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14B8U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14B8U + 2U));
    acc = (uint16_t)(0x1A7BU);
    acc = sprintf_a(mem_rd16(0x91B6U, 0x1498U), mem_rd16(0x91B6U, 0x149AU), acc, 0x91B6U, mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14A8U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14A8U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(5U));
L_0CCB:
    state_val = (uint16_t)(7U);
    goto L_0D5B;
L_0CD3:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14B4U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14B4U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14B8U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14B8U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14B4U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14B4U + 2U));
    acc = (uint16_t)(0x1A7EU);
    acc = sprintf_a(mem_rd16(0x91B6U, 0x1494U), mem_rd16(0x91B6U, 0x1496U), acc, 0x91B6U, mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14B8U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14B8U + 2U));
    acc = (uint16_t)(0x1A81U);
    acc = sprintf_a(mem_rd16(0x91B6U, 0x1498U), mem_rd16(0x91B6U, 0x149AU), acc, 0x91B6U, mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14A8U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14A8U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(8U));
    goto L_0CCB;
L_0D46:
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14A8U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14A8U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    state_val = (uint16_t)(8U);
    goto L_0D5B;
L_0D56:
    state_val = (uint16_t)(0xAU);
L_0D5B:
    src_off = (uint16_t)(mem_rd16(0x91B6U, 0x14BCU));
    extra_seg = mem_rd16(0x91B6U, (uint16_t)(0x14BCU + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    SET_LO(acc, mem_rd8(extra_seg, src_off));
    if ((uint8_t)(LO_BYTE(acc)) == (uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x5U)))) goto L_0D71;
    if ((uint16_t)(state_val) != (uint16_t)(0xAU)) goto L_0D77;
L_0D71:
    if ((uint16_t)(state_val) != (uint16_t)(8U)) goto L_0DE7;
L_0D77:
    acc = dtex_handle_operation_stop();
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x145AU));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x145AU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_0DAA;
    acc = dtex_sched_handle_operation_close();
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x14D4U);
    acc = diag_draw_polygons(acc, 0x91B6U, acc, acc);
    acc = dtex_sched_handle_operation_start();
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x145AU));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x145AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
L_0DAA:
    if ((uint16_t)(state_val) != (uint16_t)(8U)) goto L_0DE0;
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x15EAU);
    acc = dtex_handle_operation_start(acc, 0x91B6U, acc);
    acc = (uint16_t)(flags_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(6U));
    acc = dtex_handle_operation_update(acc);
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1452U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1452U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x171AU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0x91B6U));
    goto L_0E06;
L_0DE0:
    acc = dtex_process_entry_config();
    goto L_0E06;
L_0DE7:
    src_off = (uint16_t)(mem_rd16(0x91B6U, 0x14BCU));
    extra_seg = mem_rd16(0x91B6U, (uint16_t)(0x14BCU + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    SET_LO(acc, mem_rd8(extra_seg, src_off));
    if ((uint8_t)(LO_BYTE(acc)) != (uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x5U)))) goto L_0E06;
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1446U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1446U + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0xD0U), (uint8_t)(0x31U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0xDAU), (uint8_t)(0x31U));
L_0E06:
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14BCU));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14BCU + 2U));
    SET_LO(acc, mem_rd8(extra_seg, (uint16_t)(src_off + 0x5U)));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    acc = dtex_exec_routine_config(state_val);
    return acc;
}

/**
 * @brief Diagnostic test executive: Copy/measure string field (reset)
 * @address 91B6:0E25 (phys 0x92985, 103 bytes)
 */
uint16_t dtex_copy_text_field_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x91B6U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    src_off = (uint16_t)(mem_rd16(0x91B6U, 0x1442U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1442U + 2U));
    dst_off = (uint16_t)(mem_rd16(data_seg, src_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x91B6U, 0x148EU)));
    data_seg = (uint16_t)(mem_rd16(0x91B6U, 0x1490U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(0xBU)) goto L_0E86;
    acc = dtex_dispatch_state_init(mode_arg, flags_arg);
    SET_LO(state_val, 0xFBU);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0xDU), (uint8_t)(7U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = str_copy(acc, stack_seg, idx_arg, val_arg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(1U);
    acc = dtex_dispatch_state_reset(acc, acc, stack_seg);
    acc = dtex_process_entry();
L_0E86:
    return acc;
}

/**
 * @brief Diagnostic test executive: Execute subsystem operation (refresh)
 * @address 91B6:0E8C (phys 0x929EC, 100 bytes)
 */
uint16_t dtex_handle_operation_refresh(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x91B6U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    dst_off = (uint16_t)(flags_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0x91B6U, (uint16_t)(dst_off + 0x17A2U)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x91B6U, 0x1492U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x17BCU));
    hi_word = (uint16_t)(0x91B6U);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
L_0EAE:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) == (uint8_t)(0U)) goto L_0EE7;
L_0EC4:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) == (uint8_t)(0U)) goto L_0EE1;
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    if ((uint16_t)(acc) != (uint16_t)(mode_arg)) goto L_0EDC;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    goto L_0EEA;
L_0EDC:
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + 1U);
    goto L_0EC4;
L_0EE1:
    state_val = (uint16_t)((uint16_t)(state_val) + (uint16_t)(6U));
    goto L_0EAE;
L_0EE7:
    acc = (uint16_t)(0xFFFFU);
L_0EEA:
    (void)cur_val;
    (void)tmp_word;
    return acc;
}

/**
 * @brief Diagnostic test executive: Dispatch operation via switch jump table (setup)
 * @address 91B6:0EF0 (phys 0x92A50, 469 bytes)
 */
uint16_t dtex_dispatch_state_setup(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x91B6U;
    uint16_t extra_seg = 0x91B6U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    cur_val = (uint16_t)(0U);
    state_val = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14BCU));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14BCU + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    SET_HI(acc, 0U);
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    if ((uint16_t)(acc) <= (uint16_t)(5U)) goto L_0F14;
    goto L_1060;
L_0F14:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_0F29;
        case 1U: goto L_0F87;
        case 2U: goto L_0F87;
        case 3U: goto L_0F87;
        case 4U: goto L_0FEC;
        case 5U: goto L_0FEC;
        default: break;
    }
    mem_wr16(data_seg, base, (uint16_t)((uint16_t)(mem_rd16(data_seg, base)) - (uint16_t)(count)));
    { uint16_t swap_tmp = (uint16_t)(mem_rd16(data_seg, base)); mem_wr16(data_seg, base, (uint16_t)(count)); count = (uint16_t)(swap_tmp); }
    { uint16_t swap_tmp = (uint16_t)(mem_rd16(data_seg, base)); mem_wr16(data_seg, base, (uint16_t)(count)); count = (uint16_t)(swap_tmp); }
    { uint16_t swap_tmp = (uint16_t)(mem_rd16(data_seg, base)); mem_wr16(data_seg, base, (uint16_t)(count)); count = (uint16_t)(swap_tmp); }
    SET_LO(acc, inb(hi_word));
    /* paddsb mm1, qword ptr [bx] */
L_0F29:
    src_off = (uint16_t)(mem_rd16(0x91B6U, 0x14A0U));
    extra_seg = mem_rd16(0x91B6U, (uint16_t)(0x14A0U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14C0U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14C0U + 2U));
    fpu_wait();
    fpu_push(fpu_rd_f32(data_seg, dst_off));
    fpu_wait();
    acc = fpu_cmp(fpu_top(), fpu_rd_f32(extra_seg, src_off));
    (void)fpu_pop();
    acc = fpu_status_to_flags();
    if (acc != 0U) goto L_0F59;
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14A0U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14A0U + 2U));
    fpu_wait();
    fpu_push(fpu_rd_f32(data_seg, dst_off));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14C0U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14C0U + 2U));
    fpu_wait();
    fpu_wr_f32(data_seg, dst_off, fpu_pop());
L_0F51:
    cur_val = (uint16_t)(1U);
    goto L_1060;
L_0F59:
    src_off = (uint16_t)(mem_rd16(0x91B6U, 0x14A4U));
    extra_seg = mem_rd16(0x91B6U, (uint16_t)(0x14A4U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14C0U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14C0U + 2U));
    fpu_wait();
    fpu_push(fpu_rd_f32(data_seg, dst_off));
    fpu_wait();
    acc = fpu_cmp(fpu_top(), fpu_rd_f32(extra_seg, src_off));
    (void)fpu_pop();
    acc = fpu_status_to_flags();
    if (acc != 0U) goto L_0F74;
    goto L_1060;
L_0F74:
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14A4U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14A4U + 2U));
    fpu_wait();
    fpu_push(fpu_rd_f32(data_seg, dst_off));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14C0U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14C0U + 2U));
    fpu_wait();
    fpu_wr_f32(data_seg, dst_off, fpu_pop());
    goto L_105B;
L_0F87:
    src_off = (uint16_t)(mem_rd16(0x91B6U, 0x14ACU));
    extra_seg = mem_rd16(0x91B6U, (uint16_t)(0x14ACU + 2U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14C4U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14C4U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    if ((uint16_t)(hi_word) < (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x2U)))) goto L_0FA3;
    if ((uint16_t)(hi_word) > (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x2U)))) goto L_0FB9;
    if ((uint16_t)(acc) >= (uint16_t)(mem_rd16(extra_seg, src_off))) goto L_0FB9;
L_0FA3:
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14ACU));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14ACU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14C4U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14C4U + 2U));
L_0FB2:
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    goto L_0F51;
L_0FB9:
    src_off = (uint16_t)(mem_rd16(0x91B6U, 0x14B0U));
    extra_seg = mem_rd16(0x91B6U, (uint16_t)(0x14B0U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14C4U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14C4U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    if ((uint16_t)(hi_word) > (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x2U)))) goto L_0FDB;
    if ((uint16_t)(hi_word) >= (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x2U)))) goto L_0FD3;
    goto L_1060;
L_0FD3:
    if ((uint16_t)(acc) > (uint16_t)(mem_rd16(extra_seg, src_off))) goto L_0FDB;
    goto L_1060;
L_0FDB:
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14B0U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14B0U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14C4U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14C4U + 2U));
    goto L_1056;
L_0FEC:
    acc = common_rom_f820_0000_fn(mem_rd16(0x91B6U, 0x1486U), mem_rd16(0x91B6U, 0x1488U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14C8U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14C8U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    src_off = (uint16_t)(mem_rd16(0x91B6U, 0x14B4U));
    extra_seg = mem_rd16(0x91B6U, (uint16_t)(0x14B4U + 2U));
    if ((int16_t)(hi_word) < (int16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x2U)))) goto L_101A;
    if ((int16_t)(hi_word) > (int16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x2U)))) goto L_102B;
    if ((uint16_t)(acc) >= (uint16_t)(mem_rd16(extra_seg, src_off))) goto L_102B;
L_101A:
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14B4U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14B4U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14C8U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14C8U + 2U));
    goto L_0FB2;
L_102B:
    src_off = (uint16_t)(mem_rd16(0x91B6U, 0x14B8U));
    extra_seg = mem_rd16(0x91B6U, (uint16_t)(0x14B8U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14C8U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14C8U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    if ((int16_t)(hi_word) > (int16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x2U)))) goto L_1047;
    if ((int16_t)(hi_word) < (int16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x2U)))) goto L_1060;
    if ((uint16_t)(acc) <= (uint16_t)(mem_rd16(extra_seg, src_off))) goto L_1060;
L_1047:
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14B8U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14B8U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14C8U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14C8U + 2U));
L_1056:
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
L_105B:
    state_val = (uint16_t)(1U);
L_1060:
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_106C;
    if ((uint16_t)(state_val) == (uint16_t)(0U)) goto L_10BF;
L_106C:
    acc = (uint16_t)(5U);
    acc = dmm_copy_text_field_init(acc);
    if ((uint16_t)(cur_val) == (uint16_t)(0U)) goto L_108A;
    goto L_1094;
L_108A:
L_1094:
    acc = str_copy(mem_rd16(0x91B6U, 0x1486U), mem_rd16(0x91B6U, 0x1488U), mem_rd16(0x91B6U, 0x1498U), mem_rd16(0x91B6U, 0x149AU));
    acc = str_len(mem_rd16(0x91B6U, 0x1486U), mem_rd16(0x91B6U, 0x1488U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1442U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1442U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
L_10BF:
    return acc;
}

/**
 * @brief Diagnostic test executive: Dispatch operation via switch jump table (config)
 * @address 91B6:10C5 (phys 0x92C25, 445 bytes)
 */
uint16_t dtex_dispatch_state_config(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x91B6U;
    uint16_t extra_seg = 0x91B6U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t carry_bit = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    src_off = (uint16_t)(mem_rd16(0x91B6U, 0x1442U));
    extra_seg = mem_rd16(0x91B6U, (uint16_t)(0x1442U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1486U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1486U + 2U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(extra_seg, src_off)));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    hi_word = (uint16_t)(stack_seg);
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14BCU));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14BCU + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    SET_HI(acc, 0U);
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    if ((uint16_t)(acc) <= (uint16_t)(6U)) goto L_10FA;
    goto L_1247;
L_10FA:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 1U: goto L_113A;
        case 2U: goto L_116E;
        case 3U: goto L_119F;
        case 4U: goto L_11D5;
        case 5U: goto L_1202;
        case 6U: goto L_122A;
        default: break;
    }
    mem_wr16(data_seg, (uint16_t)(base + dst_off), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + dst_off))) + (uint16_t)(hi_word) + carry_bit));
    /* outsb dx, byte ptr [si] */
    mem_wr16(data_seg, (uint16_t)(base - 0x2AEFU), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base - 0x2AEFU))) + (uint16_t)(base) + carry_bit));
    mem_wr16(stack_seg, (uint16_t)(frame_bp + src_off), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + src_off))) + (uint16_t)(acc) + carry_bit));
    SET_HI(count, (uint8_t)(HI_BYTE(count)) + (uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off))) + carry_bit);
    SET_HI(count, (uint8_t)(HI_BYTE(count)) + (uint8_t)(mem_rd8(data_seg, 0x36FFU)) + carry_bit);
    mem_wr8(data_seg, src_off, (uint8_t)(LO_BYTE(hi_word)));
    acc = common_rom_f800_0000_fn(mem_rd16(0x91B6U, 0x1486U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14C0U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14C0U + 2U));
    fpu_wait();
    fpu_wr_f32(data_seg, dst_off, fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f32(data_seg, dst_off));
    fpu_wait();
    fpu_wr_f32(stack_seg, (uint16_t)(frame_bp - 0x4U), fpu_pop());
    acc = dtex_dispatch_state_setup();
    goto L_1247;
L_113A:
    acc = dtex_handle_operation_config(mem_rd16(0x91B6U, 0x1486U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14C4U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14C4U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    acc = dtex_dispatch_state_setup();
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14C4U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14C4U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    SET_HI(acc, 0U);
    count = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xEU) + 2U));
    SET_LO(acc, LO_BYTE(count));
    goto L_1244;
L_116E:
    acc = dtex_handle_operation_config(mem_rd16(0x91B6U, 0x1486U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14C4U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14C4U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    acc = dtex_dispatch_state_setup();
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14C4U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14C4U + 2U));
L_1194:
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xEU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x6U), (uint16_t)(acc));
    goto L_1247;
L_119F:
    acc = dtex_handle_operation_config(mem_rd16(0x91B6U, 0x1486U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14C4U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14C4U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    acc = dtex_dispatch_state_setup();
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14C4U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14C4U + 2U));
L_11C5:
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xEU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x6U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x8U), (uint16_t)(hi_word));
    goto L_1247;
L_11D5:
    acc = common_rom_f818_0000_fn(mem_rd16(0x91B6U, 0x1486U), mem_rd16(0x91B6U, 0x1488U));
    src_off = (uint16_t)(acc);
    acc = (uint16_t)(src_off);
    /* cdq  */
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14C8U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14C8U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    acc = dtex_dispatch_state_setup();
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14C8U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14C8U + 2U));
    goto L_1194;
L_1202:
    acc = common_rom_f820_0000_fn(mem_rd16(0x91B6U, 0x1486U), mem_rd16(0x91B6U, 0x1488U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14C8U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14C8U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    acc = dtex_dispatch_state_setup();
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14C8U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14C8U + 2U));
    goto L_11C5;
L_122A:
    src_off = (uint16_t)(mem_rd16(0x91B6U, 0x1486U));
    extra_seg = mem_rd16(0x91B6U, (uint16_t)(0x1486U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14CCU));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14CCU + 2U));
    SET_LO(acc, mem_rd8(extra_seg, src_off));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    src_off = (uint16_t)(mem_rd16(0x91B6U, 0x14CCU));
    extra_seg = mem_rd16(0x91B6U, (uint16_t)(0x14CCU + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xEU) + 2U));
    SET_LO(acc, mem_rd8(extra_seg, src_off));
L_1244:
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x6U), (uint8_t)(LO_BYTE(acc)));
L_1247:
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x149CU));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x149CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(1U)) goto L_127C;
    SET_LO(state_val, 0xFBU);
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x14BCU));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x14BCU + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x5U), (uint8_t)(LO_BYTE(acc)));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x149CU));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x149CU + 2U));
    acc = common_rom_e082_0000_fn(mem_rd16(data_seg, dst_off), acc, stack_seg, acc, acc);
L_127C:
    (void)loop_idx;
    (void)entry_off;
    return acc;
}

/**
 * @brief Diagnostic test executive: Invoke subsystem helper action
 * @address 91B6:1282 (phys 0x92DE2, 26 bytes)
 */
uint16_t dtex_call_sub_action(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = dtex_handle_operation_close();
    acc = (uint16_t)(0xBU);
    acc = dtex_exec_routine_config(acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Diagnostic test executive: Dispatch operation via switch jump table (open)
 * @address 91B6:129C (phys 0x92DFC, 389 bytes)
 */
uint16_t dtex_dispatch_state_open(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x91B6U;
    uint16_t extra_seg = 0x91B6U;
    uint16_t carry_bit = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)(mode_arg);
    base = (uint16_t)(0x12B9U);
    count = (uint16_t)(4U);
L_12AB:
    base = (uint16_t)((uint16_t)(base) + 1U);
    base = (uint16_t)((uint16_t)(base) + 1U);
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_12AB;
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(0x91B6U, base))) goto L_12B7;
    goto L_138E;
L_12B7:
    return indirect_call_near(0x91B6U, mem_rd16(0x91B6U, (uint16_t)(base + 0x8U)));
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) | (uint8_t)(LO_BYTE(acc))));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(0x3C00U));
    mem_wr8(data_seg, 0xCB00U, (uint8_t)((uint8_t)(mem_rd8(data_seg, 0xCB00U)) + (uint8_t)(HI_BYTE(base))));
    SET_LO(hi_word, (uint8_t)(LO_BYTE(hi_word)) + (uint8_t)(mem_rd8(data_seg, (uint16_t)(src_off + 0x13U))) + carry_bit);
    extra_seg = (uint16_t)(acc);
    count = (uint16_t)((uint16_t)(count) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off + 0x13U))) + carry_bit);
    acc = (uint16_t)(0x20U);
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x143EU));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x143EU + 2U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x143AU));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x143AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) - 1U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = dtex_process_entry_close(acc, mem_rd16(data_seg, dst_off), acc);
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1442U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1442U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) - 1U));
    src_off = (uint16_t)(mem_rd16(0x91B6U, 0x1442U));
    dst_off = (uint16_t)(mem_rd16(data_seg, src_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x91B6U, 0x148EU)));
    data_seg = (uint16_t)(mem_rd16(0x91B6U, 0x1490U));
    goto L_1413;
L_1311:
    acc = str_copy(mem_rd16(0x91B6U, 0x1486U), mem_rd16(0x91B6U, 0x1488U), mem_rd16(0x91B6U, 0x1494U), mem_rd16(0x91B6U, 0x1496U));
    acc = str_len(mem_rd16(0x91B6U, 0x1486U), mem_rd16(0x91B6U, 0x1488U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1442U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1442U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    acc = (uint16_t)(0xDU);
    acc = dtex_dispatch_state_open(acc);
    goto L_1418;
    goto L_1311;
    acc = dtex_dispatch_state_config();
    src_off = (uint16_t)(mem_rd16(0x91B6U, 0x1442U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1442U + 2U));
    dst_off = (uint16_t)(mem_rd16(data_seg, src_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x91B6U, 0x148EU)));
    data_seg = (uint16_t)(mem_rd16(0x91B6U, 0x1490U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0xAU)) goto L_1387;
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1422U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1422U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_1382;
    acc = dtex_copy_text_field_init();
L_1382:
    acc = dtex_handle_operation_close();
L_1387:
    acc = (uint16_t)(0xBU);
    goto L_1413;
L_138E:
    src_off = (uint16_t)(mem_rd16(0x91B6U, 0x1442U));
    extra_seg = mem_rd16(0x91B6U, (uint16_t)(0x1442U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1486U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1486U + 2U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(extra_seg, src_off)));
    acc = (uint16_t)(mode_arg);
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x143EU));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x143EU + 2U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x143AU));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x143AU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
    acc = dtex_process_entry_close(acc, mem_rd16(data_seg, dst_off), acc);
    src_off = (uint16_t)(mem_rd16(0x91B6U, 0x1442U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1442U + 2U));
    dst_off = (uint16_t)(mem_rd16(data_seg, src_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x91B6U, 0x148EU)));
    data_seg = (uint16_t)(mem_rd16(0x91B6U, 0x1490U));
    acc = dtex_handle_operation_refresh(mode_arg, mem_rd16(data_seg, dst_off));
    cur_val = (uint16_t)(acc);
    src_off = (uint16_t)(mem_rd16(0x91B6U, 0x14A8U));
    extra_seg = mem_rd16(0x91B6U, (uint16_t)(0x14A8U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x91B6U, 0x1442U));
    data_seg = mem_rd16(0x91B6U, (uint16_t)(0x1442U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((int16_t)(acc) < (int16_t)(mem_rd16(extra_seg, src_off))) goto L_1410;
    acc = (uint16_t)(0xDU);
    acc = dtex_handle_operation_refresh(acc, cur_val);
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) goto L_140B;
    cur_val = (uint16_t)(9U);
    goto L_1410;
L_140B:
    cur_val = (uint16_t)(0xCU);
L_1410:
L_1413:
    acc = dtex_exec_routine_config(cur_val);
L_1418:
    return acc;
}

/**
 * @brief Diagnostic test executive: Dispatch operation via switch jump table (close)
 * @address 935F:0000 (phys 0x935F0, 142 bytes)
 */
uint16_t dtex_dispatch_state_close(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x935FU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    if ((uint16_t)(mode_arg) != (uint16_t)(0xBU)) goto L_0039;
    acc = (uint16_t)(flags_arg);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(6U));
    if ((uint16_t)(acc) > (uint16_t)(3U)) goto L_0086;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 1U: goto L_002F;
        case 2U: goto L_0086;
        case 3U: goto L_0034;
        default: break;
    }
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) - (uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))));
    /* das  */
    SET_LO(idx_arg, (uint8_t)(LO_BYTE(idx_arg)) + (uint8_t)(LO_BYTE(acc)));
    mem_wr8(data_seg, (uint16_t)(base + src_off + 0x4FU), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off + 0x4FU))) + (uint8_t)(HI_BYTE(base))));
    goto L_0088;
L_002F:
    acc = (uint16_t)(0x51U);
    goto L_0088;
L_0034:
    acc = (uint16_t)(0x48U);
    goto L_0088;
L_0039:
    acc = (uint16_t)(mem_rd16(0x935FU, 0x8EU));
    hi_word = (uint16_t)(mem_rd16(0x935FU, 0x90U));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
L_0049:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U))) < (int16_t)(0U)) goto L_0086;
    acc = (uint16_t)(mode_arg);
    if ((int16_t)(acc) < (int16_t)(mem_rd16(data_seg, dst_off))) goto L_0080;
    if ((int16_t)(acc) > (int16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)))) goto L_0080;
    acc = (uint16_t)(flags_arg);
    if ((int16_t)(acc) > (int16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)))) goto L_0080;
    if ((int16_t)(acc) < (int16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)))) goto L_0080;
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x8U))) == (uint8_t)(0x32U)) goto L_0077;
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x8U))) != (uint8_t)(0x33U)) goto L_0086;
L_0077:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x9U)));
    /* cwde  */
    goto L_0088;
L_0080:
    state_val = (uint16_t)((uint16_t)(state_val) + (uint16_t)(0xAU));
    goto L_0049;
L_0086:
    acc = (uint16_t)(0U);
L_0088:
    (void)cur_val;
    return acc;
}

/**
 * @brief Diagnostic test executive: Dispatch operation via switch jump table (start)
 * @address 9369:0000 (phys 0x93690, 113 bytes)
 */
uint16_t dtex_dispatch_state_start(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9369U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0x48U));
    if ((uint16_t)(acc) > (uint16_t)(9U)) return acc;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_005E;
        case 7U: goto L_005E;
        case 9U: goto L_005E;
        default: break;
    }
    src_off = (uint16_t)(0U);
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) + (uint8_t)(HI_BYTE(hi_word))));
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) + (uint8_t)(HI_BYTE(hi_word))));
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) + (uint8_t)(HI_BYTE(hi_word))));
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) + (uint8_t)(HI_BYTE(hi_word))));
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) + (uint8_t)(HI_BYTE(hi_word))));
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) + (uint8_t)(HI_BYTE(hi_word))));
    mem_wr8(stack_seg, frame_bp, (uint8_t)((uint8_t)(mem_rd8(stack_seg, frame_bp)) + (uint8_t)(LO_BYTE(base))));
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) ^ (uint8_t)(LO_BYTE(acc))));
    src_off = (uint16_t)(0U);
    mem_wr8(data_seg, 0x68BU, (uint8_t)((uint8_t)(mem_rd8(data_seg, 0x68BU)) + (uint8_t)(HI_BYTE(count))));
    if (0) goto L_0035;
L_0035:
    hi_word = (uint16_t)(mem_rd16(0x9369U, 0x74U));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
L_0040:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U))) < (int16_t)(0U)) goto L_0069;
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x9U)));
    /* cwde  */
    if ((uint16_t)(acc) != (uint16_t)(mode_arg)) goto L_0063;
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x8U))) == (uint8_t)(0x32U)) goto L_005E;
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x8U))) != (uint8_t)(0x33U)) goto L_0069;
L_005E:
    acc = (uint16_t)(mode_arg);
    goto L_006B;
L_0063:
    state_val = (uint16_t)((uint16_t)(state_val) + (uint16_t)(0xAU));
    goto L_0040;
L_0069:
    acc = (uint16_t)(0U);
L_006B:
    (void)cur_val;
    return acc;
}

/**
 * @brief Diagnostic test executive: Execute subsystem operation (apply)
 * @address 9371:0000 (phys 0x93710, 98 bytes)
 */
uint16_t dtex_handle_operation_apply(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9371U;
    uint16_t extra_seg = 0x9371U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x12U) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x4U)));
    SET_LO(cur_val, LO_BYTE(acc));
    if ((uint8_t)(LO_BYTE(cur_val)) != (uint8_t)(0x16U)) goto L_004B;
    dst_off = (uint16_t)(mem_rd16(0x9371U, 0x62U));
    data_seg = mem_rd16(0x9371U, (uint16_t)(0x62U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_004B;
    mem_wr16(data_seg, dst_off, (uint16_t)(3U));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x12U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x12U) + 2U));
    dst_off = (uint16_t)(mem_rd16(0x9371U, 0x66U));
    data_seg = mem_rd16(0x9371U, (uint16_t)(0x66U + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x7U)));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    acc = dtex_exec_routine_open(mode_arg, flags_arg, idx_arg, val_arg, src_off, chan_arg);
    goto L_005C;
L_004B:
    acc = dfw_process_subsystem(mode_arg, cmd_arg);
L_005C:
    return acc;
}

/**
 * @brief Diagnostic test executive: Dispatch operation via switch jump table (stop)
 * @address 9378:0000 (phys 0x93780, 209 bytes)
 */
uint16_t dtex_dispatch_state_stop(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9378U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t stack_sp = 0U;

    dst_off = (uint16_t)(mem_rd16(0x9378U, 0xD2U));
    data_seg = mem_rd16(0x9378U, (uint16_t)(0xD2U + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x116U))) != (uint8_t)(0x33U)) goto L_001D;
    acc = (uint16_t)(0x1BU);
    acc = dtex_sched_exec_routine_reset(acc);
L_001D:
    acc = (uint16_t)(mode_arg);
    base = (uint16_t)(0x34U);
L_0023:
    count = (uint16_t)(0x1DU);
L_0026:
    base = (uint16_t)((uint16_t)(base) + 1U);
    base = (uint16_t)((uint16_t)(base) + 1U);
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_0026;
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(0x9378U, base))) goto L_0032;
    goto L_00C2;
L_0032:
    switch (acc >> 1U) {
        case 0U: goto L_0023;
        case 1U: goto L_0041;
        case 3U: goto L_0044;
        case 4U: goto L_0048;
        case 5U: goto L_0049;
        case 6U: goto L_004C;
        case 7U: goto L_004D;
        case 10U: goto L_0050;
        case 11U: goto L_0051;
        case 14U: goto L_0054;
        case 15U: goto L_0055;
        case 16U: goto L_0058;
        case 18U: goto L_006C;
        case 21U: goto L_0072;
        case 23U: goto L_0074;
        case 25U: goto L_0077;
        case 27U: goto L_00CD;
        case 28U: goto L_00CD;
        case 29U: goto L_00B8;
        case 30U: goto L_00B8;
        case 31U: goto L_00B8;
        case 32U: goto L_00B8;
        case 34U: goto L_00B8;
        case 35U: goto L_00B8;
        case 36U: goto L_00B8;
        case 37U: goto L_00B8;
        case 38U: goto L_00B1;
        case 39U: goto L_00B8;
        case 40U: goto L_00CD;
        case 41U: goto L_00B8;
        case 42U: goto L_00B8;
        case 43U: goto L_00B8;
        case 44U: goto L_00B8;
        case 45U: goto L_00CD;
        case 46U: goto L_00B8;
        case 47U: goto L_00B8;
        case 48U: goto L_00B8;
        case 49U: goto L_00B8;
        case 50U: goto L_00B8;
        case 51U: goto L_00B8;
        default: break;
    }
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) + (uint8_t)(LO_BYTE(acc))));
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) & (uint8_t)(LO_BYTE(acc))));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off))));
    count = (uint16_t)((uint16_t)(count) + 1U);
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off))) + (uint8_t)(LO_BYTE(acc))));
    stack_sp = (uint16_t)((uint16_t)(stack_sp) + 1U);
L_0041:
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) + (uint8_t)(LO_BYTE(count))));
L_0044:
    count = (uint16_t)((uint16_t)(count) - 1U);
    mem_wr8(data_seg, src_off, (uint8_t)((uint8_t)(mem_rd8(data_seg, src_off)) + (uint8_t)(LO_BYTE(count))));
L_0048:
    frame_bp = (uint16_t)((uint16_t)(frame_bp) - 1U);
L_0049:
    mem_wr8(stack_seg, frame_bp, (uint8_t)((uint8_t)(mem_rd8(stack_seg, frame_bp)) + (uint8_t)(LO_BYTE(count))));
L_004C:
    dst_off = (uint16_t)((uint16_t)(dst_off) - 1U);
L_004D:
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) + (uint8_t)(LO_BYTE(hi_word))));
L_0050:
L_0051:
    mem_wr8(stack_seg, (uint16_t)(frame_bp + src_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off))) + (uint8_t)(LO_BYTE(hi_word))));
L_0054:
L_0055:
    mem_wr8(data_seg, src_off, (uint8_t)((uint8_t)(mem_rd8(data_seg, src_off)) + (uint8_t)(LO_BYTE(hi_word))));
L_0058:
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) + (uint8_t)(LO_BYTE(base))));
    acc = (uint16_t)((int16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off))) * (int16_t)(0x6CU));
    mem_wr8(data_seg, dst_off, (uint8_t)((uint8_t)(mem_rd8(data_seg, dst_off)) + (uint8_t)(HI_BYTE(count))));
    /* outsw dx, word ptr [si] */
    mem_wr8(stack_seg, (uint16_t)(frame_bp + src_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off))) + (uint8_t)(HI_BYTE(hi_word))));
    if (1) goto L_0068;
L_0068:
    if ((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off))) == (uint8_t)(0U)) goto L_006A;
L_006A:
    if ((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off))) == 0U) goto L_006C;
L_006C:
    if ((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off))) != 0U) goto L_006E;
L_006E:
    if ((int8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off))) < 0) goto L_0070;
L_0070:
    sw_interrupt(0x00U);
L_0072:
    sw_interrupt(0x00U);
L_0074:
    acc = (uint16_t)(0xB800U);
L_0077:
    mem_wr8(data_seg, (uint16_t)(base + src_off - 0x4800U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off - 0x4800U))) + (uint8_t)(HI_BYTE(base))));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + src_off - 0x4800U), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off - 0x4800U))) + (uint8_t)(HI_BYTE(count))));
    mem_wr8(data_seg, (uint16_t)(base + src_off - 0x4800U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off - 0x4800U))) + (uint8_t)(HI_BYTE(base))));
    mem_wr8(data_seg, (uint16_t)(base + src_off - 0x4F00U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off - 0x4F00U))) + (uint8_t)(HI_BYTE(base))));
    mem_wr8(data_seg, (uint16_t)(base + src_off - 0x3300U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off - 0x3300U))) + (uint8_t)(HI_BYTE(base))));
    mem_wr8(data_seg, (uint16_t)(base + src_off - 0x4800U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off - 0x4800U))) + (uint8_t)(HI_BYTE(base))));
    mem_wr8(data_seg, (uint16_t)(base + src_off - 0x4800U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off - 0x4800U))) + (uint8_t)(HI_BYTE(base))));
    SET_HI(count, (uint8_t)(HI_BYTE(count)) + (uint8_t)(LO_BYTE(count)));
    mem_wr8(data_seg, (uint16_t)(base + src_off - 0x4800U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off - 0x4800U))) + (uint8_t)(HI_BYTE(base))));
    mem_wr8(data_seg, (uint16_t)(base + src_off - 0x4800U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off - 0x4800U))) + (uint8_t)(HI_BYTE(base))));
    mem_wr8(data_seg, (uint16_t)(base + src_off - 0x4800U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off - 0x4800U))) + (uint8_t)(HI_BYTE(base))));
    mem_wr8(data_seg, (uint16_t)(base + src_off - 0x4800U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off - 0x4800U))) + (uint8_t)(HI_BYTE(base))));
    mem_wr8(data_seg, (uint16_t)(base + src_off - 0x4800U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off - 0x4800U))) + (uint8_t)(HI_BYTE(base))));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + src_off + 0x208U), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off + 0x208U))) + (uint8_t)(LO_BYTE(base))));
    /* aaa  */
    { uint16_t swap_tmp = (uint16_t)(dst_off); dst_off = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    goto L_00CD;
L_00B1:
    acc = diag_scr_process_entry_reset();
    goto L_00CD;
L_00B8:
    acc = dbg_ed_dispatch_state_setup(mode_arg);
    goto L_00CA;
L_00C2:
    acc = dtex_dispatch_state_open(mode_arg);
L_00CA:
L_00CD:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    return acc;
}

/**
 * @brief Diagnostic test executive: Dispatch operation via switch jump table (update)
 * @address 9386:0000 (phys 0x93860, 104 bytes)
 */
uint16_t dtex_dispatch_state_update(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9386U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;

L_0005:
    dst_off = (uint16_t)(mem_rd16(0x9386U, 0x68U));
    data_seg = mem_rd16(0x9386U, (uint16_t)(0x68U + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x116U))) != (uint8_t)(0x33U)) goto L_001D;
    acc = (uint16_t)(0x1BU);
    acc = dtex_sched_exec_routine_reset(acc);
L_001D:
    acc = (uint16_t)(mode_arg);
    base = (uint16_t)(0x31U);
    count = (uint16_t)(6U);
L_0026:
    base = (uint16_t)((uint16_t)(base) + 1U);
    base = (uint16_t)((uint16_t)(base) + 1U);
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_0026;
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(0x9386U, base))) goto L_0059;
    switch (acc >> 1U) {
        case 5U: goto L_0005;
        default: break;
    }
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) + (uint8_t)(LO_BYTE(acc))));
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) & (uint8_t)(LO_BYTE(acc))));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    mem_wr8(data_seg, base, (uint8_t)((uint8_t)(mem_rd8(data_seg, base)) + (uint8_t)(LO_BYTE(count))));
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) + (uint8_t)(LO_BYTE(base))));
    (void)((uint8_t)(0U) + (uint8_t)(HI_BYTE(acc)));
    base = (uint16_t)((uint16_t)(base) - 1U);
    mem_wr8(stack_seg, (uint16_t)(frame_bp + src_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off))) + (uint8_t)(LO_BYTE(hi_word))));
    (void)((uint8_t)(0U) + (uint8_t)(HI_BYTE(acc)));
    acc = dmm_date_etime();
    goto L_0064;
    acc = diag_scr_process_entry_reset();
    goto L_0064;
L_0059:
    acc = dtex_dispatch_state_open(mode_arg);
L_0064:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    return acc;
}

/**
 * @brief Diagnostic test executive: handle 'DTEX_procinteract : expected dsy or '
 * @address 938D:0000 (phys 0x938D0, 572 bytes)
 * @strings "DTEX_procinteract : expected dsy", "DTEX_procinteract : bad dsy grou", "DTEX_procinteract : bad keypad m"
 */
uint16_t dtex_dtex_procinteract_expected(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x938DU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t stack_sp = 0U;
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

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x4U)));
    SET_HI(acc, 0U);
    if ((uint16_t)(acc) != (uint16_t)(0xFBU)) goto L_0018;
    goto L_0156;
L_0018:
    if ((uint16_t)(acc) == (uint16_t)(0xFEU)) goto L_0028;
    acc = (uint16_t)(0x2B5U);
    acc = (uint16_t)(2U);
    goto L_022A;
L_0028:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x5U)));
    SET_HI(acc, 0U);
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    if ((uint16_t)(acc) <= (uint16_t)(2U)) goto L_0039;
    goto L_0117;
L_0039:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_00A0;
        case 2U: goto L_00D4;
        default: break;
    }
    SET_LO(acc, mem_rd8(data_seg, 0x4800U));
    SET_HI(acc, (uint8_t)(HI_BYTE(acc)) + (uint8_t)(LO_BYTE(hi_word)));
    SET_HI(count, (uint8_t)(HI_BYTE(count)) + (uint8_t)(LO_BYTE(acc)));
    if ((int8_t)(HI_BYTE(count)) <= (int8_t)(0U)) goto L_0057;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    saved_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)));
    entry_seg = (uint16_t)(acc);
L_0057:
    acc = (uint16_t)(flags_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x14U));
    acc = str_len(acc, idx_arg);
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU)));
    tmp_word = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0x938DU, 0x23CU));
    data_seg = mem_rd16(0x938DU, (uint16_t)(0x23CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(2U);
    acc = (uint16_t)(flags_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x14U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = dtex_dispatch_state_sync(acc, stack_seg, acc, idx_arg);
    goto L_0128;
L_00A0:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    res_code = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)));
    active_id = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    retry_cnt = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    match_flag = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0x938DU, 0x23CU));
    data_seg = mem_rd16(0x938DU, (uint16_t)(0x23CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    work_word = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&res_code);
    acc = dtex_dispatch_state_apply(acc, stack_seg);
    goto L_012B;
L_00D4:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    bound_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)));
    delta_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    next_idx = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    byte_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU)));
    field_seg = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0x938DU, 0x23CU));
    data_seg = mem_rd16(0x938DU, (uint16_t)(0x23CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    field_off = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&bound_val);
    acc = dtex_dispatch_state_commit(acc);
    dst_off = (uint16_t)(mem_rd16(0x938DU, 0x240U));
    data_seg = mem_rd16(0x938DU, (uint16_t)(0x240U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    goto L_012B;
L_0117:
    acc = (uint16_t)(0x244U);
    acc = (uint16_t)(3U);
    acc = common_diag_check_abort(mode_arg, acc, acc, 0x938DU);
L_0128:
L_012B:
    SET_LO(slot_val, 0xFEU);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x5U)));
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x27U), (uint8_t)(LO_BYTE(acc)));
    SET_LO(chk_word, 3U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(8U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&item_val);
L_0147:
    acc = common_rom_e082_0000_fn(mode_arg, acc, stack_seg, acc, acc);
    goto L_0236;
L_0156:
    SET_LO(mode_val, 0xFBU);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x5U)));
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x2DU), (uint8_t)(LO_BYTE(acc)));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x5U)));
    SET_HI(acc, 0U);
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    if ((uint16_t)(acc) <= (uint16_t)(0xBU)) goto L_0171;
    goto L_0222;
L_0171:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 8U: goto L_01A6;
        case 9U: goto L_01DD;
        case 10U: goto L_0222;
        case 11U: goto L_01CD;
        default: break;
    }
    { uint16_t swap_tmp = (uint16_t)(hi_word); hi_word = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    mem_wr16(stack_seg, (uint16_t)(frame_bp + src_off - 0x6DFFU), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + src_off - 0x6DFFU))) + (uint16_t)(hi_word)));
    mem_wr16(stack_seg, (uint16_t)(frame_bp + src_off - 0x6DFFU), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + src_off - 0x6DFFU))) + (uint16_t)(hi_word)));
    mem_wr16(stack_seg, (uint16_t)(frame_bp + src_off - 0x6DFFU), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + src_off - 0x6DFFU))) + (uint16_t)(hi_word)));
    mem_wr16(stack_seg, (uint16_t)(frame_bp + src_off - 0x59FFU), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + src_off - 0x59FFU))) + (uint16_t)(hi_word)));
    frame_bp = (uint16_t)((uint16_t)(frame_bp) + (uint16_t)(base));
    mem_wr16(stack_seg, (uint16_t)(frame_bp + src_off), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + src_off))) + (uint16_t)(stack_sp)));
    SET_LO(count, (uint8_t)(LO_BYTE(count)) + (uint8_t)(HI_BYTE(count)));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(dst_off));
    if ((uint16_t)(dst_off) == 0U) goto L_01A3;
    acc = dtex_dispatch_state_reset(mode_arg, flags_arg, 0U);
L_01A3:
    goto L_0236;
L_01A6:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x3DU), (uint8_t)(0U));
    acc = (uint16_t)(flags_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(6U));
    acc = dtex_dispatch_state_init(acc, idx_arg);
L_01BF:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(6U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&flag_bits);
    goto L_0147;
L_01CD:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    acc = dtex_process_entry_start(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
L_01D8:
    goto L_01BF;
L_01DD:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x6U)));
    SET_HI(acc, 0U);
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    if ((uint16_t)(acc) > (uint16_t)(3U)) goto L_020C;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        default: break;
    }
    frame_bp = (uint16_t)((uint16_t)(frame_bp) + (uint16_t)(acc));
    if ((int16_t)(frame_bp) <= (int16_t)(0U)) return acc;
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x6U)));
    SET_HI(acc, 0U);
    acc = dtex_dispatch_state(acc);
    goto L_01D8;
L_020C:
    acc = (uint16_t)(0x269U);
    acc = (uint16_t)(1U);
    acc = common_diag_check_abort(mode_arg, acc, acc, 0x938DU);
    goto L_01BF;
L_0222:
    acc = (uint16_t)(0x28DU);
    acc = (uint16_t)(3U);
L_022A:
    acc = common_diag_check_abort(mode_arg, acc, acc, 0x938DU);
L_0236:
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    (void)entry_off;
    (void)entry_seg;
    (void)work_word;
    (void)match_flag;
    (void)retry_cnt;
    (void)active_id;
    (void)field_off;
    (void)field_seg;
    (void)byte_val;
    (void)next_idx;
    (void)delta_val;
    return acc;
}

/**
 * @brief Diagnostic test executive: Execute extended subsystem routine (open)
 * @address 93BC:0000 (phys 0x93BC0, 421 bytes)
 */
uint16_t dtex_exec_routine_open(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x93BCU;
    uint16_t extra_seg = 0x93BCU;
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

    acc = (uint16_t)((uint16_t)(uintptr_t)&match_flag);
    acc = dfw_handle_operation_setup(mode_arg, flags_arg, idx_arg, val_arg, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = dfw_handle_operation(mode_arg, flags_arg, idx_arg, acc, stack_seg);
    if ((uint16_t)(mode_arg) == (uint16_t)(1U)) goto L_0052;
    acc = (uint16_t)(cmd_arg);
    hi_word = (uint16_t)(chan_arg);
    active_id = (uint16_t)(acc);
    retry_cnt = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xBU));
    cmd_arg = (uint16_t)(acc);
    chan_arg = (uint16_t)(hi_word);
L_0052:
    if ((uint16_t)(mode_arg) != (uint16_t)(3U)) goto L_006C;
    if ((uint8_t)(LO_BYTE(cur_val)) != (uint8_t)(3U)) goto L_006C;
    acc = dfw_calc_fpu_value(cmd_arg);
L_006C:
    acc = (uint16_t)(cmd_arg);
    hi_word = (uint16_t)(chan_arg);
    field_off = (uint16_t)(acc);
    res_code = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x2AU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x2AU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    SET_LO(match_flag, LO_BYTE(acc));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x3U)));
    work_word = (uint16_t)(acc);
    saved_val = (uint16_t)(hi_word);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x5U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x7U)));
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x9U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xBU)));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    SET_LO(acc, LO_BYTE(match_flag));
    /* cwde  */
    acc = dfw_process_entry(acc);
    SET_LO(field_seg, LO_BYTE(acc));
    dst_off = (uint16_t)(mem_rd16(0x93BCU, 0x1A6U));
    data_seg = mem_rd16(0x93BCU, (uint16_t)(0x1A6U + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0xB2U)));
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x2BU), (uint8_t)(LO_BYTE(acc)));
    if ((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp - 0x2BU))) == (uint8_t)(0x33U)) goto L_00C9;
    goto L_0160;
L_00C9:
    if ((uint16_t)(mode_arg) == (uint16_t)(1U)) goto L_011C;
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0xBCU))) != (uint8_t)(0x33U)) goto L_011C;
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0xC6U))) != (uint8_t)(0x32U)) goto L_011C;
    src_off = (uint16_t)(mem_rd16(0x93BCU, 0x1AAU));
    extra_seg = mem_rd16(0x93BCU, (uint16_t)(0x1AAU + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x93BCU, 0x1B2U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x93BCU, 0x1AEU)));
    data_seg = (uint16_t)(mem_rd16(0x93BCU, 0x1B0U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x17U))) == (uint8_t)(0x34U)) goto L_011C;
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x93BCU, 0x1B2U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x93BCU, 0x1AEU)));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x8U))) != (uint8_t)(0x20U)) goto L_011C;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x26U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x26U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x9U)));
    mem_wr16(stack_seg, (uint16_t)(frame_bp - 0x21U), (uint16_t)(acc));
    goto L_016B;
L_011C:
    if ((uint8_t)(LO_BYTE(field_seg)) != (uint8_t)(1U)) goto L_0133;
    dst_off = (uint16_t)(mem_rd16(0x93BCU, 0x1B4U));
    data_seg = mem_rd16(0x93BCU, (uint16_t)(0x1B4U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0133;
L_012C:
    mem_wr16(stack_seg, (uint16_t)(frame_bp - 0x21U), (uint16_t)(1U));
    goto L_016B;
L_0133:
    if ((uint8_t)(LO_BYTE(field_seg)) != (uint8_t)(1U)) goto L_014E;
    dst_off = (uint16_t)(mem_rd16(0x93BCU, 0x1B4U));
    data_seg = mem_rd16(0x93BCU, (uint16_t)(0x1B4U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_014E;
    if (1) goto L_014E;
    mem_wr16(stack_seg, (uint16_t)(frame_bp - 0x21U), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x21U))) + 1U));
    goto L_016B;
L_014E:
    if ((uint8_t)(LO_BYTE(field_seg)) == (uint8_t)(1U)) goto L_016B;
    dst_off = (uint16_t)(mem_rd16(0x93BCU, 0x1B4U));
    data_seg = mem_rd16(0x93BCU, (uint16_t)(0x1B4U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_016B;
    goto L_0166;
L_0160:
    if ((uint8_t)(LO_BYTE(field_seg)) == (uint8_t)(1U)) goto L_012C;
L_0166:
    mem_wr16(stack_seg, (uint16_t)(frame_bp - 0x21U), (uint16_t)(0U));
L_016B:
    acc = (uint16_t)((uint16_t)(uintptr_t)&match_flag);
    acc = dfw_handle_operation_open(mode_arg, flags_arg, idx_arg, val_arg, acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(0x93BCU, 0x1A6U));
    data_seg = mem_rd16(0x93BCU, (uint16_t)(0x1A6U + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0xD0U))) != (uint8_t)(0x33U)) goto L_019F;
    if ((uint8_t)(LO_BYTE(field_seg)) != (uint8_t)(1U)) goto L_019F;
    dst_off = (uint16_t)(mem_rd16(0x93BCU, 0x1B8U));
    data_seg = mem_rd16(0x93BCU, (uint16_t)(0x1B8U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(3U));
L_019F:
    (void)tmp_word;
    (void)loop_idx;
    (void)entry_off;
    (void)entry_seg;
    (void)saved_val;
    (void)work_word;
    (void)retry_cnt;
    (void)active_id;
    (void)res_code;
    (void)field_off;
    return acc;
}

/**
 * @brief Diagnostic test executive: Dispatch operation via switch jump table (refresh)
 * @address 93D8:0000 (phys 0x93D80, 88 bytes)
 */
uint16_t dtex_dispatch_state_refresh(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x93D8U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t carry_bit = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    dst_off = (uint16_t)(mem_rd16(0x93D8U, 0x58U));
    data_seg = mem_rd16(0x93D8U, (uint16_t)(0x58U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) > (uint16_t)(3U)) goto L_0052;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 1U: goto L_0052;
        case 2U: goto L_0052;
        case 3U: goto L_0052;
        default: break;
    }
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x5200U));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + src_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off))) + (uint8_t)(LO_BYTE(hi_word))));
    SET_HI(hi_word, (uint8_t)(HI_BYTE(hi_word)) + (uint8_t)(LO_BYTE(acc)));
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    carry_bit = 0U;
    SET_HI(hi_word, (uint8_t)(HI_BYTE(hi_word)) + 1U);
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    carry_bit = 1U;
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(frame_bp));
    if ((int16_t)(acc) <= (int16_t)(0U)) return acc;
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xCU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(2U);
    acc = common_rom_e082_0000_fn(acc, acc, stack_seg, acc, acc);
    acc = common_rom_e14a_0000_fn(hi_word);
L_0052:
    (void)base;
    (void)carry_bit;
    (void)cur_val;
    return acc;
}

/**
 * @brief Diagnostic test executive: Dispatch operation via switch jump table (apply)
 * @address 93DE:0000 (phys 0x93DE0, 204 bytes)
 */
uint16_t dtex_dispatch_state_apply(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x93DEU;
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
    (void)flags_arg;

    acc = dmm_handle_operation_setup(mode_arg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)));
    if ((uint16_t)(acc) <= (uint16_t)(2U)) goto L_0024;
    goto L_00C6;
L_0024:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 1U: goto L_0086;
        case 2U: goto L_00C6;
        default: break;
    }
    acc = (uint16_t)((uint16_t)(acc) ^ (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off))));
    { uint16_t swap_tmp = (uint16_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))); mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)(LO_BYTE(acc))); SET_LO(acc, swap_tmp); }
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)(0x2EU));
    SET_LO(acc, mem_rd8(data_seg, 0x1BAU));
    SET_LO(saved_val, LO_BYTE(acc));
    SET_LO(acc, mem_rd8(0x93DEU, 0x1BBU));
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0xDU), (uint8_t)(LO_BYTE(acc)));
    entry_seg = (uint16_t)(0xFFFFU);
    entry_off = (uint16_t)(0xFFFFU);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    loop_idx = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    tmp_word = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    state_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x12U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = (uint16_t)(2U);
    acc = common_rom_e082_0000_fn(acc, acc, stack_seg, acc, acc);
    acc = common_rom_e14a_0000_fn();
    goto L_00C6;
L_0086:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_00AB;
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U))) != (uint16_t)(0U)) goto L_00AB;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    if ((int16_t)(acc) < (int16_t)(0x227U)) goto L_00AB;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    if ((int16_t)(acc) < (int16_t)(0x2BFU)) goto L_00AB;
    acc = dtex_process_entry_update();
    goto L_00C1;
L_00AB:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = dtex_handle_operation_commit(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
L_00C1:
    acc = dtex_sched_process_entry_reset();
L_00C6:
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    (void)entry_off;
    (void)entry_seg;
    return acc;
}

/**
 * @brief Diagnostic test executive: Process subsystem entry/record (update)
 * @address 93DE:00CC (phys 0x93EAC, 48 bytes)
 * @strings "[2J"
 */
uint16_t dtex_process_entry_update(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(3U);
    acc = (uint16_t)(0x1C4U);
    acc = dtex_sched_process_entry(acc, 0x93DEU);
    acc = (uint16_t)(4U);
    acc = (uint16_t)(0x1C8U);
    acc = dtex_sched_process_entry(acc, 0x93DEU);
    acc = dtex_sched_process_entry_update();
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Diagnostic test executive: Execute subsystem operation (commit)
 * @address 93DE:00FC (phys 0x93EDC, 189 bytes)
 */
uint16_t dtex_handle_operation_commit(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x93DEU;
    uint16_t stack_seg = 0U;
    uint16_t stack_sp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    acc = (uint16_t)(mode_arg);
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(0x93DEU, 0x1BCU)); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(flags_arg);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(0x93DEU, 0x1C2U)); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    src_off = (uint16_t)(acc);
    dst_off = (uint16_t)(0x2BU);
    dst_off = (uint16_t)((uint16_t)(dst_off) - (uint16_t)(src_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x93DEU, 0x1BEU)));
    data_seg = (uint16_t)(mem_rd16(0x93DEU, 0x1C0U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    state_val = (uint16_t)(acc);
    acc = (uint16_t)(val_arg);
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(0x93DEU, 0x1C2U)); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    src_off = (uint16_t)(acc);
    dst_off = (uint16_t)(0x2BU);
    dst_off = (uint16_t)((uint16_t)(dst_off) - (uint16_t)(src_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x93DEU, 0x1BEU)));
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mem_rd16(data_seg, dst_off)));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    tmp_word = (uint16_t)(acc);
    acc = (uint16_t)(idx_arg);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mode_arg));
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(0x93DEU, 0x1BCU)); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    loop_idx = (uint16_t)(acc);
L_0164:
    acc = (uint16_t)(tmp_word);
    tmp_word = (uint16_t)((uint16_t)(tmp_word) - 1U);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_01B3;
    acc = (uint16_t)(4U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(stack_sp);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(8U));
    acc = memcpy_ds(acc, stack_seg, acc, stack_seg, acc);
    acc = dtex_sched_handle_operation(0U, 0U);
    acc = (uint16_t)(loop_idx);
    entry_off = (uint16_t)(acc);
L_0196:
    acc = (uint16_t)(entry_off);
    entry_off = (uint16_t)((uint16_t)(entry_off) - 1U);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_01AE;
    acc = (uint16_t)(0x20U);
    acc = dtex_sched_process_entry_init(acc);
    goto L_0196;
L_01AE:
    state_val = (uint16_t)((uint16_t)(state_val) - 1U);
    goto L_0164;
L_01B3:
    (void)cur_val;
    return acc;
}

/**
 * @brief Diagnostic test executive: Dispatch operation via switch jump table (commit)
 * @address 93FB:0000 (phys 0x93FB0, 511 bytes)
 */
uint16_t dtex_dispatch_state_commit(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x93FBU;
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
    (void)mode_arg;

    dst_off = (uint16_t)(mem_rd16(0x93FBU, 0x200U));
    data_seg = mem_rd16(0x93FBU, (uint16_t)(0x200U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) <= (uint16_t)(3U)) goto L_0017;
    goto L_01F9;
L_0017:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 1U: goto L_0087;
        case 2U: goto L_01F9;
        case 3U: goto L_01F9;
        default: break;
    }
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) - (uint8_t)(LO_BYTE(acc))));
    { uint16_t swap_tmp = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off))); mem_wr16(data_seg, (uint16_t)(base + src_off), (uint16_t)(acc)); acc = (uint16_t)(swap_tmp); }
    carry_bit = 1U;
    count = (uint16_t)((uint16_t)(count) + (uint16_t)(dst_off));
    mem_wr16(data_seg, 0x68AU, (uint16_t)((uint16_t)(mem_rd16(data_seg, 0x68AU)) + (uint16_t)(frame_bp)));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(2U));
    SET_LO(match_flag, LO_BYTE(acc));
    SET_LO(acc, mem_rd8(0x93FBU, 0x205U));
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x11U), (uint8_t)(LO_BYTE(acc)));
    work_word = (uint16_t)(0xFFFFU);
    saved_val = (uint16_t)(0xFFFFU);
    cur_val = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    state_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    entry_seg = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    entry_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    loop_idx = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)));
    tmp_word = (uint16_t)(acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x16U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    acc = (uint16_t)(2U);
    acc = common_rom_e082_0000_fn(acc, acc, stack_seg, acc, acc);
    acc = common_rom_e14a_0000_fn();
    goto L_01F9;
L_0087:
    dst_off = (uint16_t)(mem_rd16(0x93FBU, 0x206U));
    data_seg = mem_rd16(0x93FBU, (uint16_t)(0x206U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0094;
    goto L_01F9;
L_0094:
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(2U)) goto L_00C9;
    fpu_wait();
    fpu_push(fpu_rd_f64(0x93FBU, 0x20AU));
    fpu_wait();
    fpu_set_top(fpu_top() / fpu_rd_f64(0x93FBU, 0x212U));
    fpu_wait();
    fpu_wr_f32(stack_seg, (uint16_t)(frame_bp - 0x1AU), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(0x93FBU, 0x20AU));
    fpu_wait();
    fpu_set_top(fpu_top() / fpu_rd_f64(0x93FBU, 0x21AU));
    fpu_wait();
    fpu_wr_f32(stack_seg, (uint16_t)(frame_bp - 0x1EU), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(0x93FBU, 0x20AU));
    fpu_wait();
    fpu_set_top(fpu_top() / fpu_rd_f64(0x93FBU, 0x212U));
    goto L_00F5;
L_00C9:
    fpu_wait();
    fpu_push(fpu_rd_f64(0x93FBU, 0x20AU));
    fpu_wait();
    fpu_set_top(fpu_top() / fpu_rd_f64(0x93FBU, 0x224U));
    fpu_wait();
    fpu_wr_f32(stack_seg, (uint16_t)(frame_bp - 0x1AU), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(0x93FBU, 0x20AU));
    fpu_wait();
    fpu_set_top(fpu_top() / fpu_rd_f64(0x93FBU, 0x22CU));
    fpu_wait();
    fpu_wr_f32(stack_seg, (uint16_t)(frame_bp - 0x1EU), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(0x93FBU, 0x20AU));
    fpu_wait();
    fpu_set_top(fpu_top() / fpu_rd_f64(0x93FBU, 0x224U));
L_00F5:
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x2AU), fpu_pop());
    fpu_wait();
    fpu_push((double)(int16_t)(mem_rd16(0x93FBU, 0x222U)));
    fpu_wait();
    fpu_set_top(fpu_top() * fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x2AU)));
    fpu_wait();
    fpu_wr_f32(stack_seg, (uint16_t)(frame_bp - 0x22U), fpu_pop());
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    if ((int16_t)(acc) >= (int16_t)(0x280U)) goto L_011C;
    fpu_wait();
    fpu_push(fpu_rd_f32(stack_seg, (uint16_t)(frame_bp - 0x1AU)));
    fpu_wait();
    fpu_wait(); /* fimul word ptr [di + 4] */
    goto L_0149;
L_011C:
    fpu_wait();
    fpu_push((double)(int16_t)(mem_rd16(0x93FBU, 0x222U)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x3AU), fpu_pop());
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    fpu_wait();
    fpu_push((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U))));
    fpu_wait();
    fpu_set_top(fpu_top() - fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x3AU)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x32U), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f32(stack_seg, (uint16_t)(frame_bp - 0x1EU)));
    fpu_wait();
    fpu_set_top(fpu_top() * fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x32U)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x2AU), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f32(stack_seg, (uint16_t)(frame_bp - 0x22U)));
    fpu_wait();
    fpu_set_top(fpu_top() + fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x2AU)));
L_0149:
    acc = fpu_push_double();
    acc = fpu_trunc_to_int();
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    fpu_wait();
    fpu_push(fpu_rd_f64(0x93FBU, 0x234U));
    fpu_wait();
    fpu_set_top(fpu_top() / fpu_rd_f64(0x93FBU, 0x23CU));
    fpu_wait();
    fpu_wait(); /* fimul word ptr [di + 2] */
    acc = fpu_push_double(acc);
    acc = fpu_trunc_to_int();
    acc = dtex_sched_process_entry_config(acc, 0U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)));
    if ((int16_t)(acc) >= (int16_t)(0x280U)) goto L_0195;
    fpu_wait();
    fpu_push(fpu_rd_f32(stack_seg, (uint16_t)(frame_bp - 0x1AU)));
    fpu_wait();
    fpu_wait(); /* fimul word ptr [di + 8] */
    goto L_01C2;
L_0195:
    fpu_wait();
    fpu_push((double)(int16_t)(mem_rd16(0x93FBU, 0x222U)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x3AU), fpu_pop());
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    fpu_wait();
    fpu_push((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U))));
    fpu_wait();
    fpu_set_top(fpu_top() - fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x3AU)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x32U), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f32(stack_seg, (uint16_t)(frame_bp - 0x1EU)));
    fpu_wait();
    fpu_set_top(fpu_top() * fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x32U)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x2AU), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f32(stack_seg, (uint16_t)(frame_bp - 0x22U)));
    fpu_wait();
    fpu_set_top(fpu_top() + fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x2AU)));
L_01C2:
    acc = fpu_push_double();
    acc = fpu_trunc_to_int();
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    fpu_wait();
    fpu_push(fpu_rd_f64(0x93FBU, 0x234U));
    fpu_wait();
    fpu_set_top(fpu_top() / fpu_rd_f64(0x93FBU, 0x23CU));
    fpu_wait();
    fpu_wait(); /* fimul word ptr [di + 6] */
    acc = fpu_push_double(acc);
    acc = fpu_trunc_to_int();
    acc = dtex_sched_process_entry_setup(acc, 0U);
L_01F9:
    (void)carry_bit;
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    (void)entry_off;
    (void)entry_seg;
    (void)saved_val;
    (void)work_word;
    return acc;
}

/**
 * @brief Diagnostic test executive: Dispatch operation via switch jump table (sync)
 * @address 9420:0000 (phys 0x94200, 447 bytes)
 */
uint16_t dtex_dispatch_state_sync(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9420U;
    uint16_t extra_seg = 0x9420U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t stack_sp = 0U;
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

    acc = dmm_exec_routine_init(mode_arg, flags_arg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    if ((uint16_t)(acc) <= (uint16_t)(2U)) goto L_002A;
    goto L_01B9;
L_002A:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 1U: goto L_0121;
        case 2U: goto L_01B9;
        default: break;
    }
    mem_wr16(data_seg, (uint16_t)(base + dst_off), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + dst_off))) & (uint16_t)(acc)));
    count = (uint16_t)(0x2E01U);
    SET_LO(acc, mem_rd8(data_seg, 0x2A6U));
    SET_LO(field_off, LO_BYTE(acc));
    SET_LO(acc, mem_rd8(0x9420U, 0x2A7U));
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x4FU), (uint8_t)(LO_BYTE(acc)));
    res_code = (uint16_t)(0xFFFFU);
    active_id = (uint16_t)(0xFFFFU);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0065;
    retry_cnt = (uint16_t)(0xFFU);
    goto L_006A;
L_0065:
    retry_cnt = (uint16_t)(0xFEU);
L_006A:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    match_flag = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    loop_idx = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    work_word = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    saved_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    if ((uint16_t)(acc) > (uint16_t)(5U)) goto L_00CA;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 1U: goto L_00AD;
        case 2U: goto L_00B4;
        case 3U: goto L_00C0;
        case 4U: goto L_00CA;
        case 5U: goto L_00B4;
        default: break;
    }
    acc = (uint16_t)(mem_rd16(data_seg, 0xAD00U));
    mem_wr8(data_seg, (uint16_t)(src_off - 0x4000U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(src_off - 0x4000U))) + (uint8_t)(HI_BYTE(hi_word))));
    SET_LO(hi_word, (uint8_t)(LO_BYTE(hi_word)) + (uint8_t)(LO_BYTE(count)));
    mem_wr8(data_seg, (uint16_t)(src_off - 0x3900U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(src_off - 0x3900U))) + (uint8_t)(HI_BYTE(hi_word))));
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    src_off = (uint16_t)(0U);
L_00A6:
    entry_off = (uint16_t)(0U);
    goto L_00CA;
L_00AD:
    entry_seg = (uint16_t)(8U);
    goto L_00A6;
L_00B4:
    entry_seg = (uint16_t)(0xAU);
    entry_off = (uint16_t)(6U);
    goto L_00CA;
L_00C0:
    entry_seg = (uint16_t)(0xEU);
    entry_off = (uint16_t)(0xAU);
L_00CA:
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    hi_word = (uint16_t)(stack_seg);
    bound_val = (uint16_t)(acc);
    delta_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    next_idx = (uint16_t)(acc);
    byte_val = (uint16_t)(0U);
L_00E3:
    acc = (uint16_t)(byte_val);
    if ((int16_t)(acc) >= (int16_t)(next_idx)) goto L_0101;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x5CU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x5CU) + 2U));
    bound_val = (uint16_t)((uint16_t)(bound_val) + 1U);
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    idx_arg = (uint16_t)((uint16_t)(idx_arg) + 1U);
    SET_LO(acc, mem_rd8(extra_seg, src_off));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    byte_val = (uint16_t)((uint16_t)(byte_val) + 1U);
    goto L_00E3;
L_0101:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x50U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&field_seg);
    acc = (uint16_t)(2U);
    acc = common_rom_e082_0000_fn(acc, acc, stack_seg, acc, acc);
    acc = common_rom_e14a_0000_fn();
    goto L_01B9;
L_0121:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = dtex_dispatch_state_flush(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    cur_val = (uint16_t)(acc);
    src_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_off + 0x2U)));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0x9420U, (uint16_t)(dst_off + 0x2A8U)));
    state_val = (uint16_t)(acc);
    dst_off = (uint16_t)(mode_arg);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0159;
    if ((uint16_t)(acc) == (uint16_t)(1U)) goto L_0186;
    goto L_01B4;
L_0159:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(4U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(stack_sp);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(8U));
    acc = memcpy_ds(acc, stack_seg, acc, stack_seg, acc);
    acc = dtex_process_entry_refresh(idx_arg, val_arg, mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)), 0U);
    goto L_01B1;
L_0186:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(4U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(stack_sp);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(8U));
    acc = memcpy_ds(acc, stack_seg, acc, stack_seg, acc);
    acc = dtex_handle_operation_sync(idx_arg, val_arg, mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
L_01B1:
L_01B4:
    acc = dtex_sched_process_entry_reset();
L_01B9:
    (void)cur_val;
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
 * @brief Diagnostic test executive: Execute subsystem operation (sync)
 * @address 9420:01BF (phys 0x943BF, 85 bytes)
 */
uint16_t dtex_handle_operation_sync(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9420U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t stack_sp = 0U;
    uint16_t cur_val = 0U;

    cur_val = (uint16_t)(0U);
L_01CA:
    acc = (uint16_t)(cur_val);
    if ((int16_t)(acc) >= (int16_t)(idx_arg)) goto L_020E;
    acc = (uint16_t)(4U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&mode_arg);
    acc = (uint16_t)(stack_sp);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(8U));
    acc = memcpy_ds(acc, stack_seg, acc, stack_seg, acc);
    acc = dtex_sched_handle_operation(acc, 0U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    acc = dtex_sched_process_entry_init(acc);
    flags_arg = (uint16_t)((uint16_t)(flags_arg) + 1U);
    mode_arg = (uint16_t)((uint16_t)(mode_arg) + 1U);
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_01CA;
L_020E:
    return acc;
}

/**
 * @brief Diagnostic test executive: Process subsystem entry/record (refresh)
 * @address 9420:0214 (phys 0x94414, 60 bytes)
 */
uint16_t dtex_process_entry_refresh(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t stack_sp = 0U;
    (void)val_arg;

    acc = (uint16_t)(4U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&mode_arg);
    acc = (uint16_t)(stack_sp);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(8U));
    acc = memcpy_ds(acc, stack_seg, acc, stack_seg, acc);
    acc = dtex_sched_handle_operation(0U, 0U);
    acc = dtex_sched_process_entry(flags_arg, idx_arg);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Diagnostic test executive: Dispatch operation via switch jump table (flush)
 * @address 9420:0250 (phys 0x94450, 85 bytes)
 * @strings "[0m", "[0;1m", "[0;4;7m"
 */
uint16_t dtex_dispatch_state_flush(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9420U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)(mode_arg);
    if ((uint16_t)(acc) > (uint16_t)(5U)) goto L_02A1;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_02A1;
        case 1U: goto L_027C;
        case 2U: goto L_0286;
        case 3U: goto L_0290;
        case 4U: goto L_0272;
        case 5U: goto L_0286;
        default: break;
    }
    acc = (uint16_t)(mem_rd16(data_seg, 0x7C02U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(LO_BYTE(cur_val)));
    SET_HI(hi_word, (uint8_t)(HI_BYTE(hi_word)) + (uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off + 0x2U))));
    { uint16_t swap_tmp = (uint16_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off))); mem_wr8(stack_seg, (uint16_t)(frame_bp + src_off), (uint8_t)(LO_BYTE(acc))); SET_LO(acc, swap_tmp); }
L_0272:
    acc = (uint16_t)(4U);
    acc = (uint16_t)(0x300U);
    goto L_0298;
L_027C:
    acc = (uint16_t)(6U);
    acc = (uint16_t)(0x305U);
    goto L_0298;
L_0286:
    acc = (uint16_t)(8U);
    acc = (uint16_t)(0x30CU);
    goto L_0298;
L_0290:
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)(0x315U);
L_0298:
    acc = dtex_sched_process_entry(acc, 0x9420U);
L_02A1:
    frame_bp = (uint16_t)(0x9420U);
    dst_off = (uint16_t)(acc);
    src_off = (uint16_t)(0x9420U);
    (void)base;
    (void)dst_off;
    return acc;
}

/**
 * @brief Dtex test scheduler: Execute subsystem operation
 * @address 9452:0000 (phys 0x94520, 128 bytes)
 */
uint16_t dtex_sched_handle_operation(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = dtex_sched_handle_operation_init(mode_arg, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = dtex_sched_handle_operation_init(flags_arg, acc);
    acc = (uint16_t)(0x1BU);
    acc = dtex_sched_process_entry_init(acc);
    acc = (uint16_t)(0x5BU);
    acc = dtex_sched_process_entry_init(acc);
    acc = (uint16_t)(2U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = dtex_sched_process_entry(acc, stack_seg);
    acc = (uint16_t)(0x3BU);
    acc = dtex_sched_process_entry_init(acc);
    acc = (uint16_t)(2U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = dtex_sched_process_entry(acc, stack_seg);
    acc = (uint16_t)(0x66U);
    acc = dtex_sched_process_entry_init(acc);
    return acc;
}

/**
 * @brief Dtex test scheduler: Execute subsystem operation (init)
 * @address 9452:0080 (phys 0x945A0, 104 bytes)
 */
uint16_t dtex_sched_handle_operation_init(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9452U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    acc = (uint16_t)(mode_arg);
    tmp_word = (uint16_t)(acc);
    cur_val = (uint16_t)(0U);
L_0093:
    if ((int16_t)(cur_val) >= (int16_t)(2U)) goto L_00A7;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    flags_arg = (uint16_t)((uint16_t)(flags_arg) + 1U);
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_0093;
L_00A7:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
L_00AD:
    if ((uint16_t)(tmp_word) == (uint16_t)(0U)) goto L_00E2;
    acc = (uint16_t)(tmp_word);
    hi_word = (uint16_t)(0U);
    { uint16_t d = (uint16_t)(mem_rd16(0x9452U, 0x972U)); if (d != 0U) { uint32_t num = ((uint32_t)hi_word << 16) | acc; acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    state_val = (uint16_t)(hi_word);
    flags_arg = (uint16_t)((uint16_t)(flags_arg) - 1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x30U));
    /* cwde  */
    count = (uint16_t)(acc);
    SET_LO(acc, LO_BYTE(count));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    acc = (uint16_t)(tmp_word);
    hi_word = (uint16_t)(0U);
    { uint16_t d = (uint16_t)(mem_rd16(0x9452U, 0x972U)); if (d != 0U) { uint32_t num = ((uint32_t)hi_word << 16) | acc; acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    tmp_word = (uint16_t)(acc);
    goto L_00AD;
L_00E2:
    return acc;
}

/**
 * @brief Dtex test scheduler: Process subsystem entry/record
 * @address 9452:00E8 (phys 0x94608, 48 bytes)
 */
uint16_t dtex_sched_process_entry(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9452U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;

    cur_val = (uint16_t)(0U);
L_00F3:
    acc = (uint16_t)(cur_val);
    if ((int16_t)(acc) >= (int16_t)(flags_arg)) goto L_0112;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    acc = dtex_sched_process_entry_init(acc);
    mode_arg = (uint16_t)((uint16_t)(mode_arg) + 1U);
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_00F3;
L_0112:
    return acc;
}

/**
 * @brief Dtex test scheduler: Process subsystem entry/record (init)
 * @address 9452:0118 (phys 0x94638, 51 bytes)
 */
uint16_t dtex_sched_process_entry_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

L_011E:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x4202U);
    acc = io_in8_ptr(acc, acc, stack_seg);
    if (((cur_val) & (0xCU)) == 0U) goto L_011E;
    acc = (uint16_t)(0x4206U);
    acc = io_out8(acc, mode_arg);
    return acc;
}

/**
 * @brief Dtex test scheduler: Invoke subsystem helper action
 * @address 9452:014B (phys 0x9466B, 26 bytes)
 * @strings "[2K"
 */
uint16_t dtex_sched_call_sub_action(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(4U);
    acc = (uint16_t)(0x984U);
    acc = dtex_sched_process_entry(acc, 0x9452U);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex test scheduler: Process subsystem entry/record (reset)
 * @address 9452:0165 (phys 0x94685, 75 bytes)
 */
uint16_t dtex_sched_process_entry_reset(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t stack_sp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    acc = (uint16_t)(4U);
    acc = dtex_dispatch_state_flush(acc);
    state_val = (uint16_t)(2U);
    cur_val = (uint16_t)(0U);
    acc = (uint16_t)(4U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(stack_sp);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(8U));
    acc = memcpy_ds(acc, stack_seg, acc, stack_seg, acc);
    acc = dtex_sched_handle_operation(0U, 0U);
    acc = dtex_sched_call_sub_action();
    (void)cur_val;
    return acc;
}

/**
 * @brief Dtex test scheduler: Invoke subsystem helper action (init)
 * @address 9452:01B0 (phys 0x946D0, 33 bytes)
 */
uint16_t dtex_sched_call_sub_action_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x989U);
    acc = dtex_sched_copy_text_field(acc, 0x9452U);
    acc = dtex_sched_handle_operation_stop(mode_arg);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex test scheduler: Process subsystem entry/record (setup)
 * @address 9452:01D1 (phys 0x946F1, 69 bytes)
 * @strings "LG"
 */
uint16_t dtex_sched_process_entry_setup(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9452U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0x9452U, 0x974U));
    data_seg = mem_rd16(0x9452U, (uint16_t)(0x974U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_0212;
    acc = (uint16_t)(0U);
    acc = dtex_sched_call_sub_action_init(acc);
    acc = (uint16_t)(0x98DU);
    acc = dtex_sched_copy_text_field(acc, 0x9452U);
    acc = dtex_sched_exec_routine(mode_arg, flags_arg);
    acc = (uint16_t)(1U);
    acc = dtex_sched_call_sub_action_init(acc);
L_0212:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex test scheduler: Process subsystem entry/record (config)
 * @address 9452:0216 (phys 0x94736, 69 bytes)
 * @strings "LF"
 */
uint16_t dtex_sched_process_entry_config(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9452U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0x9452U, 0x974U));
    data_seg = mem_rd16(0x9452U, (uint16_t)(0x974U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_0257;
    acc = (uint16_t)(0U);
    acc = dtex_sched_call_sub_action_init(acc);
    acc = (uint16_t)(0x991U);
    acc = dtex_sched_copy_text_field(acc, 0x9452U);
    acc = dtex_sched_exec_routine(mode_arg, flags_arg);
    acc = (uint16_t)(1U);
    acc = dtex_sched_call_sub_action_init(acc);
L_0257:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex test scheduler: Process subsystem entry/record (open)
 * @address 9452:025B (phys 0x9477B, 56 bytes)
 * @strings "LB"
 */
uint16_t dtex_sched_process_entry_open(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0U);
    acc = dtex_sched_call_sub_action_init(acc);
    acc = (uint16_t)(0x995U);
    acc = dtex_sched_copy_text_field(acc, 0x9452U);
    acc = dtex_sched_handle_operation_stop(mode_arg);
    acc = (uint16_t)(1U);
    acc = dtex_sched_call_sub_action_init(acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex test scheduler: Process subsystem entry/record (close)
 * @address 9452:0293 (phys 0x947B3, 56 bytes)
 * @strings "LL"
 */
uint16_t dtex_sched_process_entry_close(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0U);
    acc = dtex_sched_call_sub_action_init(acc);
    acc = (uint16_t)(0x999U);
    acc = dtex_sched_copy_text_field(acc, 0x9452U);
    acc = dtex_sched_handle_operation_stop(mode_arg);
    acc = (uint16_t)(1U);
    acc = dtex_sched_call_sub_action_init(acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex test scheduler: Process subsystem entry/record (start)
 * @address 9452:02CB (phys 0x947EB, 56 bytes)
 * @strings "NQ"
 */
uint16_t dtex_sched_process_entry_start(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0U);
    acc = dtex_sched_call_sub_action_init(acc);
    acc = (uint16_t)(0x99DU);
    acc = dtex_sched_copy_text_field(acc, 0x9452U);
    acc = dtex_sched_handle_operation_stop(mode_arg);
    acc = (uint16_t)(1U);
    acc = dtex_sched_call_sub_action_init(acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex test scheduler: Process subsystem entry/record (stop)
 * @address 9452:0303 (phys 0x94823, 78 bytes)
 * @strings "LI"
 */
uint16_t dtex_sched_process_entry_stop(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0U);
    acc = dtex_sched_call_sub_action_init(acc);
    acc = (uint16_t)(0x9A1U);
    acc = dtex_sched_copy_text_field(acc, 0x9452U);
    acc = dtex_sched_handle_operation_stop(mode_arg);
    acc = dtex_sched_handle_operation_stop(flags_arg);
    acc = dtex_sched_handle_operation_stop(idx_arg);
    acc = (uint16_t)(1U);
    acc = dtex_sched_call_sub_action_init(acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex test scheduler: Execute subsystem operation (reset)
 * @address 9452:0351 (phys 0x94871, 101 bytes)
 * @strings "TF"
 */
uint16_t dtex_sched_handle_operation_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0U);
    acc = dtex_sched_call_sub_action_init(acc);
    acc = (uint16_t)(0x9A5U);
    acc = dtex_sched_copy_text_field(acc, 0x9452U);
    acc = (uint16_t)(4U);
    acc = dtex_sched_handle_operation_stop(acc);
    acc = dtex_sched_handle_operation_stop(mode_arg);
    acc = dtex_sched_handle_operation_stop(flags_arg);
    acc = dtex_sched_handle_operation_stop(idx_arg);
    acc = dtex_sched_handle_operation_stop(val_arg);
    acc = (uint16_t)(1U);
    acc = dtex_sched_call_sub_action_init(acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex test scheduler: Execute subsystem operation (setup)
 * @address 9452:03B6 (phys 0x948D6, 113 bytes)
 * @strings "TG"
 */
uint16_t dtex_sched_handle_operation_setup(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0U);
    acc = dtex_sched_call_sub_action_init(acc);
    acc = (uint16_t)(0x9A9U);
    acc = dtex_sched_copy_text_field(acc, 0x9452U);
    acc = (uint16_t)(1U);
    acc = dtex_sched_handle_operation_stop(acc);
    acc = (uint16_t)(4U);
    acc = dtex_sched_handle_operation_stop(acc);
    acc = dtex_sched_handle_operation_stop(mode_arg);
    acc = dtex_sched_handle_operation_stop(flags_arg);
    acc = dtex_sched_handle_operation_stop(idx_arg);
    acc = dtex_sched_handle_operation_stop(val_arg);
    acc = (uint16_t)(1U);
    acc = dtex_sched_call_sub_action_init(acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex test scheduler: Process subsystem entry/record (update)
 * @address 9452:0427 (phys 0x94947, 55 bytes)
 */
uint16_t dtex_sched_process_entry_update(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9452U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0x9452U, 0x974U));
    data_seg = mem_rd16(0x9452U, (uint16_t)(0x974U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_045A;
    acc = (uint16_t)(0U);
    acc = dtex_sched_call_sub_action_init(acc);
    acc = (uint16_t)(0x9ADU);
    acc = dtex_sched_copy_text_field(acc, 0x9452U);
    acc = (uint16_t)(1U);
    acc = dtex_sched_call_sub_action_init(acc);
L_045A:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex test scheduler: Execute subsystem operation (config)
 * @address 9452:045E (phys 0x9497E, 106 bytes)
 * @strings "SO"
 */
uint16_t dtex_sched_handle_operation_config(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9452U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0x9452U, 0x978U));
    data_seg = mem_rd16(0x9452U, (uint16_t)(0x978U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_04C4;
    dst_off = (uint16_t)(mem_rd16(0x9452U, 0x974U));
    data_seg = mem_rd16(0x9452U, (uint16_t)(0x974U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_04C4;
    dst_off = (uint16_t)(mem_rd16(0x9452U, 0x97CU));
    data_seg = mem_rd16(0x9452U, (uint16_t)(0x97CU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_04C4;
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    acc = (uint16_t)(0U);
    acc = dtex_sched_call_sub_action_init(acc);
    acc = (uint16_t)(0x9B0U);
    acc = dtex_sched_copy_text_field(acc, 0x9452U);
    acc = dtex_sched_handle_operation_stop(mode_arg);
    acc = (uint16_t)(1U);
    acc = dtex_sched_call_sub_action_init(acc);
    dst_off = (uint16_t)(mem_rd16(0x9452U, 0x980U));
    data_seg = mem_rd16(0x9452U, (uint16_t)(0x980U + 2U));
    acc = (uint16_t)(mode_arg);
    if ((int16_t)(acc) <= (int16_t)(mem_rd16(data_seg, dst_off))) goto L_04C4;
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
L_04C4:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex test scheduler: Execute subsystem operation (open)
 * @address 9452:04C8 (phys 0x949E8, 83 bytes)
 * @strings "SK"
 */
uint16_t dtex_sched_handle_operation_open(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9452U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0x9452U, 0x978U));
    data_seg = mem_rd16(0x9452U, (uint16_t)(0x978U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0517;
    dst_off = (uint16_t)(mem_rd16(0x9452U, 0x974U));
    data_seg = mem_rd16(0x9452U, (uint16_t)(0x974U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_0517;
    acc = dtex_sched_handle_operation_start();
    acc = (uint16_t)(0U);
    acc = dtex_sched_call_sub_action_init(acc);
    acc = (uint16_t)(0x9B4U);
    acc = dtex_sched_copy_text_field(acc, 0x9452U);
    acc = dtex_sched_handle_operation_stop(mode_arg);
    acc = (uint16_t)(1U);
    acc = dtex_sched_call_sub_action_init(acc);
L_0517:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex test scheduler: Process subsystem entry/record (refresh)
 * @address 9452:051B (phys 0x94A3B, 57 bytes)
 */
uint16_t dtex_sched_process_entry_refresh(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9452U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0x9452U, 0x978U));
    data_seg = mem_rd16(0x9452U, (uint16_t)(0x978U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0550;
    dst_off = (uint16_t)(mem_rd16(0x9452U, 0x974U));
    data_seg = mem_rd16(0x9452U, (uint16_t)(0x974U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_0550;
    acc = dtex_sched_handle_operation_start();
    acc = (uint16_t)(0xFFFFU);
    acc = dtex_sched_handle_operation_open(acc);
    dst_off = (uint16_t)(mem_rd16(0x9452U, 0x980U));
    data_seg = mem_rd16(0x9452U, (uint16_t)(0x980U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
L_0550:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex test scheduler: Execute subsystem operation (close)
 * @address 9452:0554 (phys 0x94A74, 99 bytes)
 * @strings "SO"
 */
uint16_t dtex_sched_handle_operation_close(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9452U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0x9452U, 0x978U));
    data_seg = mem_rd16(0x9452U, (uint16_t)(0x978U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_05B3;
    dst_off = (uint16_t)(mem_rd16(0x9452U, 0x974U));
    data_seg = mem_rd16(0x9452U, (uint16_t)(0x974U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_05B3;
    dst_off = (uint16_t)(mem_rd16(0x9452U, 0x97CU));
    data_seg = mem_rd16(0x9452U, (uint16_t)(0x97CU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_05B3;
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    acc = (uint16_t)(0U);
    acc = dtex_sched_call_sub_action_init(acc);
    acc = (uint16_t)(0x9B8U);
    acc = dtex_sched_copy_text_field(acc, 0x9452U);
    dst_off = (uint16_t)(mem_rd16(0x9452U, 0x980U));
    data_seg = mem_rd16(0x9452U, (uint16_t)(0x980U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = dtex_sched_handle_operation_stop(acc);
    acc = (uint16_t)(1U);
    acc = dtex_sched_call_sub_action_init(acc);
L_05B3:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex test scheduler: Execute subsystem operation (start)
 * @address 9452:05B7 (phys 0x94AD7, 86 bytes)
 * @strings "SC"
 */
uint16_t dtex_sched_handle_operation_start(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9452U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0x9452U, 0x978U));
    data_seg = mem_rd16(0x9452U, (uint16_t)(0x978U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0609;
    dst_off = (uint16_t)(mem_rd16(0x9452U, 0x974U));
    data_seg = mem_rd16(0x9452U, (uint16_t)(0x974U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_0609;
    dst_off = (uint16_t)(mem_rd16(0x9452U, 0x97CU));
    data_seg = mem_rd16(0x9452U, (uint16_t)(0x97CU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_0609;
    acc = (uint16_t)(0U);
    acc = dtex_sched_call_sub_action_init(acc);
    acc = (uint16_t)(0x9BCU);
    acc = dtex_sched_copy_text_field(acc, 0x9452U);
    acc = (uint16_t)(1U);
    acc = dtex_sched_call_sub_action_init(acc);
    dst_off = (uint16_t)(mem_rd16(0x9452U, 0x97CU));
    data_seg = mem_rd16(0x9452U, (uint16_t)(0x97CU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
L_0609:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex test scheduler: Process subsystem entry/record (apply)
 * @address 9452:060D (phys 0x94B2D, 39 bytes)
 */
uint16_t dtex_sched_process_entry_apply(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9452U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0x9452U, 0x980U));
    data_seg = mem_rd16(0x9452U, (uint16_t)(0x980U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x9452U, 0x97CU));
    data_seg = mem_rd16(0x9452U, (uint16_t)(0x97CU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    acc = (uint16_t)(0xFFFFU);
    acc = dtex_sched_handle_operation_open(acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex test scheduler: Execute extended subsystem routine
 * @address 9452:0634 (phys 0x94B54, 212 bytes)
 */
uint16_t dtex_sched_exec_routine(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t dst_off = 0U;
    uint16_t cur_val = 0U;

    if ((int16_t)(mode_arg) <= (int16_t)(0xFFFU)) goto L_0646;
    mode_arg = (uint16_t)(0xFFFU);
L_0646:
    if ((int16_t)(mode_arg) >= (int16_t)(0U)) goto L_0651;
    mode_arg = (uint16_t)(0U);
L_0651:
    if ((int16_t)(flags_arg) <= (int16_t)(0xC3CU)) goto L_065D;
    flags_arg = (uint16_t)(0xC3CU);
L_065D:
    if ((int16_t)(flags_arg) >= (int16_t)(0U)) goto L_0668;
    flags_arg = (uint16_t)(0U);
L_0668:
    acc = (uint16_t)(flags_arg);
    SET_LO(count, 7U);
    acc = (uint16_t)((int16_t)(acc) >> ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x1FU));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(0x20U));
    SET_LO(cur_val, LO_BYTE(acc));
    SET_LO(acc, LO_BYTE(cur_val));
    /* cwde  */
    acc = dtex_sched_call_sub_action_reset(acc);
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) & (uint16_t)(3U));
    acc = (uint16_t)(flags_arg);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(3U));
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(dst_off));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(0x60U));
    SET_LO(cur_val, LO_BYTE(acc));
    SET_LO(acc, LO_BYTE(cur_val));
    /* cwde  */
    acc = dtex_sched_call_sub_action_reset(acc);
    acc = (uint16_t)(flags_arg);
    acc = (uint16_t)((int16_t)(acc) >> ((1U) & 0x1FU));
    acc = (uint16_t)((int16_t)(acc) >> ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x1FU));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(0x60U));
    SET_LO(cur_val, LO_BYTE(acc));
    SET_LO(acc, LO_BYTE(cur_val));
    /* cwde  */
    acc = dtex_sched_call_sub_action_reset(acc);
    acc = (uint16_t)(mode_arg);
    SET_LO(count, 7U);
    acc = (uint16_t)((int16_t)(acc) >> ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x1FU));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(0x20U));
    SET_LO(cur_val, LO_BYTE(acc));
    SET_LO(acc, LO_BYTE(cur_val));
    /* cwde  */
    acc = dtex_sched_call_sub_action_reset(acc);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((int16_t)(acc) >> ((1U) & 0x1FU));
    acc = (uint16_t)((int16_t)(acc) >> ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x1FU));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(0x40U));
    SET_LO(cur_val, LO_BYTE(acc));
    SET_LO(acc, LO_BYTE(cur_val));
    /* cwde  */
    acc = dtex_sched_call_sub_action_reset(acc);
    return acc;
}

/**
 * @brief Dtex test scheduler: Execute subsystem operation (stop)
 * @address 9452:0708 (phys 0x94C28, 135 bytes)
 */
uint16_t dtex_sched_handle_operation_stop(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    cur_val = (uint16_t)(0x10U);
    if ((int16_t)(mode_arg) >= (int16_t)(0U)) goto L_0728;
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)(0U - (uint16_t)(acc));
    mode_arg = (uint16_t)(acc);
    cur_val = (uint16_t)(0U);
L_0728:
    if ((int16_t)(mode_arg) <= (int16_t)(0xFU)) goto L_076D;
    acc = (uint16_t)(mode_arg);
    SET_LO(count, 0xAU);
    acc = (uint16_t)((int16_t)(acc) >> ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x3FU));
    SET_LO(state_val, LO_BYTE(acc));
    /* cwde  */
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0750;
    SET_LO(acc, LO_BYTE(state_val));
    /* cwde  */
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(0x40U));
    acc = dtex_sched_call_sub_action_reset(acc);
L_0750:
    acc = (uint16_t)(mode_arg);
    SET_LO(count, 4U);
    acc = (uint16_t)((int16_t)(acc) >> ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x3FU));
    SET_LO(state_val, LO_BYTE(acc));
    SET_LO(acc, LO_BYTE(state_val));
    /* cwde  */
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(0x40U));
    acc = dtex_sched_call_sub_action_reset(acc);
L_076D:
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFU));
    SET_LO(state_val, LO_BYTE(acc));
    SET_LO(acc, LO_BYTE(state_val));
    /* cwde  */
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(cur_val));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(0x20U));
    acc = dtex_sched_call_sub_action_reset(acc);
    return acc;
}

/**
 * @brief Dtex test scheduler: Copy/measure string field
 * @address 9452:078F (phys 0x94CAF, 38 bytes)
 */
uint16_t dtex_sched_copy_text_field(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = str_len(mode_arg, flags_arg);
    acc = dtex_sched_process_entry(mode_arg, flags_arg);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex test scheduler: Invoke subsystem helper action (reset)
 * @address 9452:07B5 (phys 0x94CD5, 20 bytes)
 */
uint16_t dtex_sched_call_sub_action_reset(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = dtex_sched_process_entry_init(mode_arg);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex test scheduler: Execute extended subsystem routine (init)
 * @address 9452:07C9 (phys 0x94CE9, 324 bytes)
 */
uint16_t dtex_sched_exec_routine_init(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9452U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0x9452U, 0x978U));
    data_seg = mem_rd16(0x9452U, (uint16_t)(0x978U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(1U)) goto L_07DD;
    goto L_0909;
L_07DD:
    dst_off = (uint16_t)(mem_rd16(0x9452U, 0x974U));
    data_seg = mem_rd16(0x9452U, (uint16_t)(0x974U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_07EA;
    goto L_0909;
L_07EA:
    acc = (uint16_t)(0x800U);
    acc = dtex_sched_process_entry_start(acc);
    acc = (uint16_t)(0x18U);
    acc = dtex_sched_process_entry_open(acc);
    acc = (uint16_t)(0x18U);
    acc = dtex_sched_process_entry_close(acc);
    acc = (uint16_t)(0U);
    acc = dtex_sched_handle_operation_setup(acc, acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x64U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = dtex_sched_handle_operation_setup(acc, acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x64U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(2U);
    acc = dtex_sched_handle_operation_setup(acc, acc, acc, acc);
    acc = (uint16_t)(0x64U);
    acc = (uint16_t)(0x32U);
    acc = (uint16_t)(0x96U);
    acc = (uint16_t)(0U);
    acc = dtex_sched_handle_operation_reset(acc, acc, acc, acc);
    acc = (uint16_t)(0x64U);
    acc = (uint16_t)(0x32U);
    acc = (uint16_t)(0x96U);
    acc = (uint16_t)(1U);
    acc = dtex_sched_handle_operation_reset(acc, acc, acc, acc);
    acc = (uint16_t)(0x64U);
    acc = (uint16_t)(0x32U);
    acc = (uint16_t)(0x12CU);
    acc = (uint16_t)(2U);
    acc = dtex_sched_handle_operation_reset(acc, acc, acc, acc);
    acc = (uint16_t)(0x64U);
    acc = (uint16_t)(0x46U);
    acc = (uint16_t)(0xB4U);
    acc = (uint16_t)(3U);
    acc = dtex_sched_handle_operation_reset(acc, acc, acc, acc);
    acc = (uint16_t)(0x64U);
    acc = (uint16_t)(0x32U);
    acc = (uint16_t)(0x96U);
    acc = (uint16_t)(4U);
    acc = dtex_sched_handle_operation_reset(acc, acc, acc, acc);
    acc = (uint16_t)(0x64U);
    acc = (uint16_t)(0x32U);
    acc = (uint16_t)(0x96U);
    acc = (uint16_t)(5U);
    acc = dtex_sched_handle_operation_reset(acc, acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1EU);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(7U);
    acc = dtex_sched_handle_operation_reset(acc, acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(3U);
    acc = dtex_sched_process_entry_stop(acc, acc, acc);
    acc = (uint16_t)(0xFFFFU);
    acc = dtex_sched_handle_operation_open(acc);
L_0909:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex test scheduler: Execute subsystem operation (update)
 * @address 9452:090D (phys 0x94E2D, 101 bytes)
 */
uint16_t dtex_sched_handle_operation_update(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9452U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0x9452U, 0x978U));
    data_seg = mem_rd16(0x9452U, (uint16_t)(0x978U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_096E;
    dst_off = (uint16_t)(mem_rd16(0x9452U, 0x974U));
    data_seg = mem_rd16(0x9452U, (uint16_t)(0x974U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_096E;
    acc = (uint16_t)(0x400U);
    acc = dtex_sched_process_entry_open(acc);
    dst_off = (uint16_t)(mem_rd16(0x9452U, 0x974U));
    data_seg = mem_rd16(0x9452U, (uint16_t)(0x974U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(2U)) goto L_0945;
    acc = (uint16_t)(0x20U);
    goto L_0948;
L_0945:
    acc = (uint16_t)(0x1EU);
L_0948:
    acc = dtex_sched_process_entry_close(acc);
    acc = (uint16_t)(7U);
    acc = (uint16_t)(3U);
    acc = dtex_sched_process_entry_stop(acc, acc, acc);
    acc = (uint16_t)(0xFFFFU);
    acc = dtex_sched_handle_operation_open(acc);
L_096E:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex test scheduler: Process subsystem entry/record (commit)
 * @address 94EE:0000 (phys 0x94EE0, 57 bytes)
 */
uint16_t dtex_sched_process_entry_commit(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0xE1U);
    acc = (uint16_t)(0x902U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xE8U);
    acc = (uint16_t)(0x202U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xDFU);
    acc = (uint16_t)(0x402U);
    acc = io_out8(acc, acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex test scheduler: Execute extended subsystem routine (reset)
 * @address 94F2:0000 (phys 0x94F20, 584 bytes)
 */
uint16_t dtex_sched_exec_routine_reset(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x94F2U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    if ((int16_t)(mode_arg) < (int16_t)(0U)) goto L_0022;
    if ((int16_t)(mode_arg) >= (int16_t)(0xDU)) goto L_0022;
    acc = dtex_sched_dispatch_state_setup(mode_arg);
L_001C:
    goto L_0242;
L_0022:
    if ((int16_t)(mode_arg) < (int16_t)(0xDU)) goto L_003C;
    if ((int16_t)(mode_arg) >= (int16_t)(0x11U)) goto L_003C;
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0xDU));
    acc = dtex_sched_off(acc);
    goto L_001C;
L_003C:
    if ((int16_t)(mode_arg) >= (int16_t)(0x11U)) goto L_0045;
    goto L_0237;
L_0045:
    if ((int16_t)(mode_arg) < (int16_t)(0x16U)) goto L_004E;
    goto L_0237;
L_004E:
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0x11U));
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x94F2U, 0x24CU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x94F2U, 0x248U)));
    data_seg = (uint16_t)(mem_rd16(0x94F2U, 0x24AU));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x8U))) != (uint8_t)(0x33U)) goto L_0076;
    acc = (uint16_t)(0x32U);
    goto L_0079;
L_0076:
    acc = (uint16_t)(0x33U);
L_0079:
    acc = dmm_running(cur_val, acc);
    dst_off = (uint16_t)(mem_rd16(0x94F2U, 0x24EU));
    data_seg = mem_rd16(0x94F2U, (uint16_t)(0x24EU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(3U)) goto L_0094;
    goto L_0242;
L_0094:
    if ((uint16_t)(mode_arg) == (uint16_t)(0x13U)) goto L_009D;
    goto L_0189;
L_009D:
    state_val = (uint16_t)(0U);
L_00A2:
    if ((int16_t)(state_val) < (int16_t)(0xDU)) goto L_00AB;
    goto L_0242;
L_00AB:
    acc = (uint16_t)(state_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x94F2U, 0x256U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x94F2U, 0x252U)));
    data_seg = (uint16_t)(mem_rd16(0x94F2U, 0x254U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x17U))) == (uint8_t)(2U)) goto L_00F2;
    acc = (uint16_t)(state_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x94F2U, 0x256U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x94F2U, 0x252U)));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x17U))) == (uint8_t)(4U)) goto L_00F2;
    acc = (uint16_t)(state_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x94F2U, 0x256U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x94F2U, 0x252U)));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x17U))) == (uint8_t)(0x35U)) goto L_00F2;
    goto L_0183;
L_00F2:
    dst_off = (uint16_t)(mem_rd16(0x94F2U, 0x248U));
    data_seg = mem_rd16(0x94F2U, (uint16_t)(0x248U + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0xC6U))) != (uint8_t)(0x33U)) goto L_0113;
    acc = (uint16_t)(state_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x94F2U, 0x24CU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x94F2U, 0x248U)));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x8U), (uint8_t)(0x31U));
    goto L_0178;
L_0113:
    dst_off = (uint16_t)(mem_rd16(0x94F2U, 0x248U));
    data_seg = mem_rd16(0x94F2U, (uint16_t)(0x248U + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0xB2U))) != (uint8_t)(0x33U)) goto L_0139;
    acc = (uint16_t)(state_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x94F2U, 0x256U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x94F2U, 0x252U)));
    data_seg = (uint16_t)(mem_rd16(0x94F2U, 0x254U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x17U))) == (uint8_t)(0x35U)) goto L_0178;
L_0139:
    dst_off = (uint16_t)(mem_rd16(0x94F2U, 0x258U));
    data_seg = mem_rd16(0x94F2U, (uint16_t)(0x258U + 2U));
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(data_seg, dst_off))) goto L_0160;
    acc = (uint16_t)(state_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x94F2U, 0x24CU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x94F2U, 0x248U)));
    data_seg = (uint16_t)(mem_rd16(0x94F2U, 0x24AU));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x8U), (uint8_t)(0x33U));
    goto L_0178;
L_0160:
    acc = (uint16_t)(state_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x94F2U, 0x24CU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x94F2U, 0x248U)));
    data_seg = (uint16_t)(mem_rd16(0x94F2U, 0x24AU));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x8U), (uint8_t)(0x32U));
L_0178:
    acc = dmm_exec_routine_reset(state_val);
L_0183:
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
    goto L_00A2;
L_0189:
    if ((uint16_t)(mode_arg) == (uint16_t)(0x11U)) goto L_0192;
    goto L_0242;
L_0192:
    state_val = (uint16_t)(0U);
L_0197:
    if ((int16_t)(state_val) < (int16_t)(0xDU)) goto L_01A0;
    goto L_0242;
L_01A0:
    acc = (uint16_t)(state_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x94F2U, 0x256U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x94F2U, 0x252U)));
    data_seg = (uint16_t)(mem_rd16(0x94F2U, 0x254U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x17U))) != (uint8_t)(0x35U)) goto L_0231;
    dst_off = (uint16_t)(mem_rd16(0x94F2U, 0x248U));
    data_seg = mem_rd16(0x94F2U, (uint16_t)(0x248U + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0xB2U))) != (uint8_t)(0x33U)) goto L_01DB;
    acc = (uint16_t)(state_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x94F2U, 0x24CU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x94F2U, 0x248U)));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x8U), (uint8_t)(0x31U));
    goto L_0226;
L_01DB:
    dst_off = (uint16_t)(mem_rd16(0x94F2U, 0x248U));
    data_seg = mem_rd16(0x94F2U, (uint16_t)(0x248U + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0xC6U))) != (uint8_t)(0x32U)) goto L_0226;
    dst_off = (uint16_t)(mem_rd16(0x94F2U, 0x258U));
    data_seg = mem_rd16(0x94F2U, (uint16_t)(0x258U + 2U));
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(data_seg, dst_off))) goto L_020E;
    acc = (uint16_t)(state_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x94F2U, 0x24CU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x94F2U, 0x248U)));
    data_seg = (uint16_t)(mem_rd16(0x94F2U, 0x24AU));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x8U), (uint8_t)(0x33U));
    goto L_0226;
L_020E:
    acc = (uint16_t)(state_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x94F2U, 0x24CU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x94F2U, 0x248U)));
    data_seg = (uint16_t)(mem_rd16(0x94F2U, 0x24AU));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x8U), (uint8_t)(0x32U));
L_0226:
    acc = dmm_exec_routine_reset(state_val);
L_0231:
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
    goto L_0197;
L_0237:
    if ((uint16_t)(mode_arg) != (uint16_t)(0x1BU)) goto L_0242;
    acc = dmm_process_entry();
L_0242:
    (void)hi_word;
    return acc;
}

/**
 * @brief Dtex test scheduler: Process subsystem entry/record (sync)
 * @address 9518:0000 (phys 0x95180, 52 bytes)
 */
uint16_t dtex_sched_process_entry_sync(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = dfw_handle_operation_setup(mode_arg, flags_arg, idx_arg, val_arg, acc, stack_seg);
    if ((uint8_t)(LO_BYTE(cur_val)) != (uint8_t)(0U)) goto L_002C;
    acc = (uint16_t)(1U);
    goto L_002E;
L_002C:
    acc = (uint16_t)(0U);
L_002E:
    return acc;
}

/**
 * @brief Dtex test scheduler: Process subsystem entry/record (flush)
 * @address 9518:0034 (phys 0x951B4, 40 bytes)
 */
uint16_t dtex_sched_process_entry_flush(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    if ((uint16_t)(mode_arg) == (uint16_t)(0U)) goto L_0045;
    if ((uint16_t)(flags_arg) == (uint16_t)(0U)) goto L_0051;
L_0045:
    if ((uint16_t)(mode_arg) != (uint16_t)(0U)) goto L_0056;
    if ((uint16_t)(flags_arg) == (uint16_t)(0U)) goto L_0056;
L_0051:
    acc = (uint16_t)(1U);
    goto L_0058;
L_0056:
    acc = (uint16_t)(0U);
L_0058:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex test scheduler: Dispatch operation via switch jump table
 * @address 9518:005C (phys 0x951DC, 581 bytes)
 */
uint16_t dtex_sched_dispatch_state(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9518U;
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

    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    saved_val = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0x9518U, 0x2A2U));
    data_seg = mem_rd16(0x9518U, (uint16_t)(0x2A2U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) <= (uint16_t)(3U)) goto L_007A;
    goto L_028D;
L_007A:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_008B;
        case 1U: goto L_0140;
        case 2U: goto L_01F4;
        case 3U: goto L_026A;
        default: break;
    }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off)));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    mem_wr16(stack_seg, (uint16_t)(frame_bp + src_off + 0x2U), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + src_off + 0x2U))) + (uint16_t)(frame_bp)));
L_008B:
    acc = (uint16_t)(1U);
    acc = dtex_sched_process_entry_sync(saved_val, acc, acc, acc);
    entry_off = (uint16_t)(acc);
    work_word = (uint16_t)(1U);
L_00A4:
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9518U, 0x2AAU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9518U, 0x2A6U)));
    data_seg = (uint16_t)(mem_rd16(0x9518U, 0x2A8U));
    acc = (uint16_t)(work_word);
    if ((int16_t)(acc) <= (int16_t)(mem_rd16(data_seg, dst_off))) goto L_00C2;
    goto L_028D;
L_00C2:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = dfw_handle_operation_init(saved_val, work_word, acc, stack_seg);
    match_flag = (uint16_t)(1U);
L_00DA:
    acc = (uint16_t)(match_flag);
    if ((uint16_t)(acc) > (uint16_t)(cur_val)) goto L_013A;
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = dfw_handle_operation(saved_val, work_word, match_flag, acc, stack_seg);
    retry_cnt = (uint16_t)(1U);
L_00FD:
    acc = (uint16_t)(retry_cnt);
    if ((uint16_t)(acc) > (uint16_t)(tmp_word)) goto L_0135;
    acc = dtex_sched_process_entry_sync(saved_val, work_word, match_flag, acc);
    entry_seg = (uint16_t)(acc);
    acc = dtex_sched_process_entry_flush(entry_off, acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0130;
L_012A:
    acc = (uint16_t)(0x2DU);
    goto L_029B;
L_0130:
    retry_cnt = (uint16_t)((uint16_t)(retry_cnt) + 1U);
    goto L_00FD;
L_0135:
    match_flag = (uint16_t)((uint16_t)(match_flag) + 1U);
    goto L_00DA;
L_013A:
    work_word = (uint16_t)((uint16_t)(work_word) + 1U);
    goto L_00A4;
L_0140:
    acc = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(0x9518U, 0x2ACU));
    data_seg = mem_rd16(0x9518U, (uint16_t)(0x2ACU + 2U));
    acc = dtex_sched_process_entry_sync(mem_rd16(data_seg, dst_off), saved_val, acc, acc);
    entry_off = (uint16_t)(acc);
    work_word = (uint16_t)(1U);
L_015F:
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9518U, 0x2AAU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9518U, 0x2A6U)));
    data_seg = (uint16_t)(mem_rd16(0x9518U, 0x2A8U));
    acc = (uint16_t)(work_word);
    if ((int16_t)(acc) <= (int16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)))) goto L_017E;
    goto L_028D;
L_017E:
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    dst_off = (uint16_t)(mem_rd16(0x9518U, 0x2ACU));
    data_seg = mem_rd16(0x9518U, (uint16_t)(0x2ACU + 2U));
    acc = dfw_handle_operation(mem_rd16(data_seg, dst_off), saved_val, work_word, acc, stack_seg);
    match_flag = (uint16_t)(1U);
L_019D:
    acc = (uint16_t)(match_flag);
    if ((uint16_t)(acc) > (uint16_t)(tmp_word)) goto L_01EE;
    dst_off = (uint16_t)(mem_rd16(0x9518U, 0x2ACU));
    data_seg = mem_rd16(0x9518U, (uint16_t)(0x2ACU + 2U));
    acc = dtex_sched_process_entry_sync(mem_rd16(data_seg, dst_off), saved_val, work_word, acc);
    dst_off = (uint16_t)(mem_rd16(0x9518U, 0x2ACU));
    data_seg = mem_rd16(0x9518U, (uint16_t)(0x2ACU + 2U));
    acc = dtex_sched_process_entry_sync(mem_rd16(data_seg, dst_off), saved_val, work_word, match_flag);
    entry_seg = (uint16_t)(acc);
    acc = dtex_sched_process_entry_flush(entry_off, acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_01E9;
    goto L_012A;
L_01E9:
    match_flag = (uint16_t)((uint16_t)(match_flag) + 1U);
    goto L_019D;
L_01EE:
    work_word = (uint16_t)((uint16_t)(work_word) + 1U);
    goto L_015F;
L_01F4:
    acc = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(0x9518U, 0x2B0U));
    data_seg = mem_rd16(0x9518U, (uint16_t)(0x2B0U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x9518U, 0x2ACU));
    data_seg = mem_rd16(0x9518U, (uint16_t)(0x2ACU + 2U));
    acc = dtex_sched_process_entry_sync(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), saved_val, acc);
    entry_off = (uint16_t)(acc);
    work_word = (uint16_t)(1U);
L_0219:
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9518U, 0x2AAU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9518U, 0x2A6U)));
    data_seg = (uint16_t)(mem_rd16(0x9518U, 0x2A8U));
    acc = (uint16_t)(work_word);
    if ((int16_t)(acc) > (int16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)))) goto L_028D;
    dst_off = (uint16_t)(mem_rd16(0x9518U, 0x2B0U));
    data_seg = mem_rd16(0x9518U, (uint16_t)(0x2B0U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x9518U, 0x2ACU));
    data_seg = mem_rd16(0x9518U, (uint16_t)(0x2ACU + 2U));
    acc = dtex_sched_process_entry_sync(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), saved_val, acc);
    entry_seg = (uint16_t)(acc);
    acc = dtex_sched_process_entry_flush(entry_off, acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0265;
    goto L_012A;
L_0265:
    work_word = (uint16_t)((uint16_t)(work_word) + 1U);
    goto L_0219;
L_026A:
    dst_off = (uint16_t)(mem_rd16(0x9518U, 0x2B4U));
    data_seg = mem_rd16(0x9518U, (uint16_t)(0x2B4U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x9518U, 0x2B0U));
    data_seg = mem_rd16(0x9518U, (uint16_t)(0x2B0U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x9518U, 0x2ACU));
    data_seg = mem_rd16(0x9518U, (uint16_t)(0x2ACU + 2U));
    acc = dtex_sched_process_entry_sync(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), saved_val);
    entry_off = (uint16_t)(acc);
L_028D:
    if ((uint16_t)(entry_off) == (uint16_t)(0U)) goto L_0298;
    acc = (uint16_t)(0x2AU);
    goto L_029B;
L_0298:
    acc = (uint16_t)(0x20U);
L_029B:
    (void)hi_word;
    (void)entry_seg;
    return acc;
}

/**
 * @brief Dtex test scheduler: Execute extended subsystem routine (setup)
 * @address 9544:0000 (phys 0x95440, 270 bytes)
 */
uint16_t dtex_sched_exec_routine_setup(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9544U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    SET_LO(entry_off, 0U);
    cur_val = (uint16_t)(0U);
L_0011:
    if ((int16_t)(cur_val) >= (int16_t)(5U)) goto L_0027;
    dst_off = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(stack_seg);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(cur_val));
    mem_wr8(data_seg, (uint16_t)(dst_off - 0xAU), (uint8_t)(0x30U));
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_0011;
L_0027:
    SET_LO(tmp_word, 0U);
    cur_val = (uint16_t)(0U);
L_0030:
    acc = (uint16_t)((uint16_t)(frame_bp - 0xBU));
    acc = (uint16_t)(0x4202U);
    acc = io_in8_ptr(acc, acc, stack_seg);
    SET_LO(acc, mem_rd8(stack_seg, (uint16_t)(frame_bp - 0xBU)));
    SET_HI(acc, 0U);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(1U));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0071;
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(0x4206U);
    acc = io_in8_ptr(acc, acc, stack_seg);
    dst_off = (uint16_t)(cur_val);
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(frame_bp));
    data_seg = (uint16_t)(stack_seg);
    SET_LO(acc, LO_BYTE(entry_off));
    mem_wr8(data_seg, (uint16_t)(dst_off - 0xAU), (uint8_t)(LO_BYTE(acc)));
    goto L_0030;
L_0071:
    if ((uint8_t)(LO_BYTE(entry_off)) == (uint8_t)(0xDU)) goto L_007D;
    if ((int16_t)(cur_val) < (int16_t)(6U)) goto L_0030;
L_007D:
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) - 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(frame_bp));
    data_seg = (uint16_t)(stack_seg);
    mem_wr8(data_seg, (uint16_t)(dst_off - 0xAU), (uint8_t)(0U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = common_rom_f818_0000_fn(acc, stack_seg);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(0U);
L_009E:
    if ((int16_t)(cur_val) >= (int16_t)(0xAU)) goto L_0108;
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(state_val);
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(0x9544U, (uint16_t)(dst_off + 0x288U)))) goto L_0103;
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)(0x4204U);
    acc = io_out8(acc, acc);
    dst_off = (uint16_t)(cur_val);
    SET_LO(acc, mem_rd8(0x9544U, (uint16_t)(dst_off + 0x274U)));
    SET_HI(acc, 0U);
    acc = (uint16_t)(0x4202U);
    acc = io_out8(acc, acc);
    dst_off = (uint16_t)(cur_val);
    SET_LO(acc, mem_rd8(0x9544U, (uint16_t)(dst_off + 0x27EU)));
    SET_HI(acc, 0U);
    acc = (uint16_t)(0x4208U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(5U);
    acc = (uint16_t)(0x4204U);
    acc = io_out8(acc, acc);
    goto L_0108;
L_0103:
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_009E;
L_0108:
    return acc;
}

/**
 * @brief Dtex test scheduler: Dispatch operation via switch jump table (init)
 * @address 9544:010E (phys 0x9554E, 358 bytes)
 */
uint16_t dtex_sched_dispatch_state_init(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9544U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t stack_sp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    acc = (uint16_t)((uint16_t)(frame_bp - 0x1U));
    acc = (uint16_t)(0x3900U);
    acc = io_in8_ptr(acc, acc, stack_seg);
    SET_LO(acc, mem_rd8(stack_seg, (uint16_t)(frame_bp - 0x1U)));
    SET_HI(acc, 0U);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x30U));
    base = (uint16_t)(0x140U);
    count = (uint16_t)(4U);
L_0135:
    base = (uint16_t)((uint16_t)(base) + 1U);
    base = (uint16_t)((uint16_t)(base) + 1U);
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_0135;
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(0x9544U, base))) goto L_0168;
    return indirect_call_near(0x9544U, mem_rd16(0x9544U, (uint16_t)(base + 0x8U)));
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) + (uint8_t)(LO_BYTE(acc))));
    mem_wr16(data_seg, (uint16_t)(base + src_off), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off))) + (uint16_t)(acc)));
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) & (uint8_t)(LO_BYTE(acc))));
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) ^ (uint8_t)(LO_BYTE(acc))));
    mem_wr16(data_seg, (uint16_t)(base + src_off + 0x1U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off + 0x1U))) + (uint16_t)(base)));
    src_off = (uint16_t)(hi_word);
    mem_wr16(data_seg, (uint16_t)(src_off + 0x1U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(src_off + 0x1U))) + (uint16_t)(stack_sp)));
    SET_LO(cur_val, 2U);
    goto L_0168;
    SET_LO(cur_val, 4U);
    goto L_0168;
    SET_LO(cur_val, 7U);
    goto L_0168;
    SET_LO(cur_val, 8U);
L_0168:
    acc = (uint16_t)(0x1AU);
    acc = (uint16_t)(0x4204U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0x13U);
    acc = (uint16_t)(0x4200U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(7U);
    acc = (uint16_t)(0x4200U);
    acc = io_out8(acc, acc);
    SET_LO(acc, LO_BYTE(cur_val));
    SET_HI(acc, 0U);
    dst_off = (uint16_t)(acc);
    SET_LO(acc, mem_rd8(0x9544U, (uint16_t)(dst_off + 0x274U)));
    SET_HI(acc, 0U);
    acc = (uint16_t)(0x4202U);
    acc = io_out8(acc, acc);
    SET_LO(acc, LO_BYTE(cur_val));
    SET_HI(acc, 0U);
    dst_off = (uint16_t)(acc);
    SET_LO(acc, mem_rd8(0x9544U, (uint16_t)(dst_off + 0x27EU)));
    SET_HI(acc, 0U);
    acc = (uint16_t)(0x4208U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)((uint16_t)(frame_bp - 0x3U));
    acc = (uint16_t)(0x4208U);
    acc = io_in8_ptr(acc, acc, stack_seg);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x420AU);
    acc = io_out8(acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0x420AU);
    acc = io_in8_ptr(acc, acc, stack_seg);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x421CU);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(4U);
    acc = (uint16_t)(0x421AU);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x420CU);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(6U);
    acc = (uint16_t)(0x420EU);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0x30U);
    acc = (uint16_t)(0x4204U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0x20U);
    acc = (uint16_t)(0x4204U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(5U);
    acc = (uint16_t)(0x4204U);
    acc = io_out8(acc, acc);
    return acc;
}

/**
 * @brief Dtex test scheduler: Update compact parameter/status word
 * @address 956E:0000 (phys 0x956E0, 26 bytes)
 */
uint16_t dtex_sched_set_param_word(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x956EU;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(mode_arg);
    dst_off = (uint16_t)(mem_rd16(0x956EU, 0x1AU));
    data_seg = mem_rd16(0x956EU, (uint16_t)(0x1AU + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x102U), (uint8_t)(LO_BYTE(acc)));
    acc = dmm_low_level();
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex test scheduler: Update compact parameter/status word (init)
 * @address 9570:0000 (phys 0x95700, 26 bytes)
 */
uint16_t dtex_sched_set_param_word_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9570U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(mode_arg);
    dst_off = (uint16_t)(mem_rd16(0x9570U, 0x1AU));
    data_seg = mem_rd16(0x9570U, (uint16_t)(0x1AU + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0xE4U), (uint8_t)(LO_BYTE(acc)));
    acc = dmm_fru();
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Dtex test scheduler: Dispatch operation via switch jump table (reset)
 * @address 9572:0000 (phys 0x95720, 670 bytes)
 */
uint16_t dtex_sched_dispatch_state_reset(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9572U;
    uint16_t extra_seg = 0x9572U;
    uint16_t stack_seg = 0U;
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

    dst_off = (uint16_t)(mem_rd16(0x9572U, 0x29EU));
    data_seg = mem_rd16(0x9572U, (uint16_t)(0x29EU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9572U, 0x2A6U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9572U, 0x2A2U)));
    data_seg = (uint16_t)(mem_rd16(0x9572U, 0x2A4U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x8U)));
    /* cwde  */
    if ((uint16_t)(acc) != (uint16_t)(mode_arg)) goto L_002C;
    goto L_0298;
L_002C:
    dst_off = (uint16_t)(mem_rd16(0x9572U, 0x29EU));
    data_seg = mem_rd16(0x9572U, (uint16_t)(0x29EU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9572U, 0x2A6U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9572U, 0x2A2U)));
    data_seg = (uint16_t)(mem_rd16(0x9572U, 0x2A4U));
    acc = (uint16_t)(mode_arg);
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x8U), (uint8_t)(LO_BYTE(acc)));
    dst_off = (uint16_t)(mem_rd16(0x9572U, 0x29EU));
    data_seg = mem_rd16(0x9572U, (uint16_t)(0x29EU + 2U));
    acc = dmm_exec_routine_reset(mem_rd16(data_seg, dst_off));
    dst_off = (uint16_t)(mem_rd16(0x9572U, 0x29EU));
    data_seg = mem_rd16(0x9572U, (uint16_t)(0x29EU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    saved_val = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0x9572U, 0x2A8U));
    data_seg = mem_rd16(0x9572U, (uint16_t)(0x2A8U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) <= (uint16_t)(3U)) goto L_0073;
    goto L_0298;
L_0073:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_0084;
        case 1U: goto L_0137;
        case 2U: goto L_01D2;
        case 3U: goto L_0248;
        default: break;
    }
    /* aaa  */
    hi_word = (uint16_t)((uint16_t)(hi_word) + (uint16_t)(hi_word));
    mem_wr16(data_seg, (uint16_t)(base + src_off + 0x2U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off + 0x2U))) + (uint16_t)(count)));
L_0084:
    work_word = (uint16_t)(1U);
L_0089:
    src_off = (uint16_t)(mem_rd16(0x9572U, 0x29EU));
    extra_seg = mem_rd16(0x9572U, (uint16_t)(0x29EU + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9572U, 0x2A6U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9572U, 0x2A2U)));
    data_seg = (uint16_t)(mem_rd16(0x9572U, 0x2A4U));
    acc = (uint16_t)(work_word);
    if ((int16_t)(acc) <= (int16_t)(mem_rd16(data_seg, dst_off))) goto L_00AC;
    goto L_0298;
L_00AC:
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = dfw_handle_operation_init(saved_val, work_word, acc, stack_seg);
    match_flag = (uint16_t)(1U);
L_00C4:
    acc = (uint16_t)(match_flag);
    if ((uint16_t)(acc) > (uint16_t)(tmp_word)) goto L_0131;
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = dfw_handle_operation(saved_val, work_word, match_flag, acc, stack_seg);
    retry_cnt = (uint16_t)(1U);
L_00E7:
    acc = (uint16_t)(retry_cnt);
    if ((uint16_t)(acc) > (uint16_t)(entry_off)) goto L_012C;
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = dfw_handle_operation_setup(saved_val, work_word, match_flag, retry_cnt, acc, stack_seg);
    acc = (uint16_t)(flags_arg);
    SET_LO(cur_val, LO_BYTE(acc));
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = dfw_handle_operation_open(saved_val, work_word, match_flag, retry_cnt, acc, stack_seg);
    retry_cnt = (uint16_t)((uint16_t)(retry_cnt) + 1U);
    goto L_00E7;
L_012C:
    match_flag = (uint16_t)((uint16_t)(match_flag) + 1U);
    goto L_00C4;
L_0131:
    work_word = (uint16_t)((uint16_t)(work_word) + 1U);
    goto L_0089;
L_0137:
    work_word = (uint16_t)(1U);
L_013C:
    src_off = (uint16_t)(mem_rd16(0x9572U, 0x29EU));
    extra_seg = mem_rd16(0x9572U, (uint16_t)(0x29EU + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9572U, 0x2A6U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9572U, 0x2A2U)));
    data_seg = (uint16_t)(mem_rd16(0x9572U, 0x2A4U));
    acc = (uint16_t)(work_word);
    if ((int16_t)(acc) <= (int16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)))) goto L_0160;
    goto L_0298;
L_0160:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    dst_off = (uint16_t)(mem_rd16(0x9572U, 0x2ACU));
    data_seg = mem_rd16(0x9572U, (uint16_t)(0x2ACU + 2U));
    acc = dfw_handle_operation(mem_rd16(data_seg, dst_off), saved_val, work_word, acc, stack_seg);
    match_flag = (uint16_t)(1U);
L_017F:
    acc = (uint16_t)(match_flag);
    if ((uint16_t)(acc) > (uint16_t)(entry_off)) goto L_01CC;
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    dst_off = (uint16_t)(mem_rd16(0x9572U, 0x2ACU));
    data_seg = mem_rd16(0x9572U, (uint16_t)(0x2ACU + 2U));
    acc = dfw_handle_operation_setup(mem_rd16(data_seg, dst_off), saved_val, work_word, match_flag, acc, stack_seg);
    acc = (uint16_t)(flags_arg);
    SET_LO(cur_val, LO_BYTE(acc));
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    dst_off = (uint16_t)(mem_rd16(0x9572U, 0x2ACU));
    data_seg = mem_rd16(0x9572U, (uint16_t)(0x2ACU + 2U));
    acc = dfw_handle_operation_open(mem_rd16(data_seg, dst_off), saved_val, work_word, match_flag, acc, stack_seg);
    match_flag = (uint16_t)((uint16_t)(match_flag) + 1U);
    goto L_017F;
L_01CC:
    work_word = (uint16_t)((uint16_t)(work_word) + 1U);
    goto L_013C;
L_01D2:
    work_word = (uint16_t)(1U);
L_01D7:
    src_off = (uint16_t)(mem_rd16(0x9572U, 0x29EU));
    extra_seg = mem_rd16(0x9572U, (uint16_t)(0x29EU + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9572U, 0x2A6U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9572U, 0x2A2U)));
    data_seg = (uint16_t)(mem_rd16(0x9572U, 0x2A4U));
    acc = (uint16_t)(work_word);
    if ((int16_t)(acc) <= (int16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)))) goto L_01FB;
    goto L_0298;
L_01FB:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    dst_off = (uint16_t)(mem_rd16(0x9572U, 0x2B0U));
    data_seg = mem_rd16(0x9572U, (uint16_t)(0x2B0U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x9572U, 0x2ACU));
    data_seg = mem_rd16(0x9572U, (uint16_t)(0x2ACU + 2U));
    acc = dfw_handle_operation_setup(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), saved_val, work_word, acc, stack_seg);
    acc = (uint16_t)(flags_arg);
    SET_LO(cur_val, LO_BYTE(acc));
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    dst_off = (uint16_t)(mem_rd16(0x9572U, 0x2B0U));
    data_seg = mem_rd16(0x9572U, (uint16_t)(0x2B0U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x9572U, 0x2ACU));
    data_seg = mem_rd16(0x9572U, (uint16_t)(0x2ACU + 2U));
    acc = dfw_handle_operation_open(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), saved_val, work_word, acc, stack_seg);
    work_word = (uint16_t)((uint16_t)(work_word) + 1U);
    goto L_01D7;
L_0248:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    dst_off = (uint16_t)(mem_rd16(0x9572U, 0x2B4U));
    data_seg = mem_rd16(0x9572U, (uint16_t)(0x2B4U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x9572U, 0x2B0U));
    data_seg = mem_rd16(0x9572U, (uint16_t)(0x2B0U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x9572U, 0x2ACU));
    data_seg = mem_rd16(0x9572U, (uint16_t)(0x2ACU + 2U));
    acc = dfw_handle_operation_setup(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), saved_val, acc, stack_seg);
    acc = (uint16_t)(flags_arg);
    SET_LO(cur_val, LO_BYTE(acc));
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    dst_off = (uint16_t)(mem_rd16(0x9572U, 0x2B4U));
    data_seg = mem_rd16(0x9572U, (uint16_t)(0x2B4U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x9572U, 0x2B0U));
    data_seg = mem_rd16(0x9572U, (uint16_t)(0x2B0U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x9572U, 0x2ACU));
    data_seg = mem_rd16(0x9572U, (uint16_t)(0x2ACU + 2U));
    acc = dfw_handle_operation_open(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), saved_val, acc, stack_seg);
L_0298:
    return acc;
}

/**
 * @brief Dtex test scheduler: Dispatch operation via switch jump table (setup)
 * @address 959E:0000 (phys 0x959E0, 445 bytes)
 */
uint16_t dtex_sched_dispatch_state_setup(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x959EU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;

    dst_off = (uint16_t)(mem_rd16(0x959EU, 0x1BEU));
    data_seg = mem_rd16(0x959EU, (uint16_t)(0x1BEU + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0xC6U)));
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x1U), (uint8_t)(LO_BYTE(acc)));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0xB2U)));
    SET_LO(cur_val, LO_BYTE(acc));
    dst_off = (uint16_t)(mem_rd16(0x959EU, 0x1C2U));
    data_seg = mem_rd16(0x959EU, (uint16_t)(0x1C2U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x959EU, 0x1C6U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x959EU, 0x1BEU)));
    data_seg = (uint16_t)(mem_rd16(0x959EU, 0x1C0U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x8U), (uint8_t)(0x32U));
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x959EU, 0x1C6U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x959EU, 0x1BEU)));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x8U), (uint8_t)(0x33U));
    dst_off = (uint16_t)(mem_rd16(0x959EU, 0x1C8U));
    data_seg = mem_rd16(0x959EU, (uint16_t)(0x1C8U + 2U));
    acc = (uint16_t)(mode_arg);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(0x959EU, 0x1CCU));
    data_seg = mem_rd16(0x959EU, (uint16_t)(0x1CCU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) > (uint16_t)(3U)) goto L_009B;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 1U: goto L_007A;
        case 2U: goto L_0085;
        case 3U: goto L_0090;
        default: break;
    }
    /* outsw dx, word ptr [si] */
    mem_wr8(stack_seg, (uint16_t)(frame_bp + src_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off))) + (uint8_t)(HI_BYTE(base))));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off + 0xA46U), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off + 0xA46U))) + (uint8_t)(LO_BYTE(count))));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    dst_off = (uint16_t)(mem_rd16(0x959EU, 0x1D0U));
    data_seg = mem_rd16(0x959EU, (uint16_t)(0x1D0U + 2U));
    goto L_0099;
L_007A:
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    dst_off = (uint16_t)(mem_rd16(0x959EU, 0x1D4U));
    data_seg = mem_rd16(0x959EU, (uint16_t)(0x1D4U + 2U));
    goto L_0099;
L_0085:
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    dst_off = (uint16_t)(mem_rd16(0x959EU, 0x1D8U));
    data_seg = mem_rd16(0x959EU, (uint16_t)(0x1D8U + 2U));
    goto L_0099;
L_0090:
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    dst_off = (uint16_t)(mem_rd16(0x959EU, 0x1DCU));
    data_seg = mem_rd16(0x959EU, (uint16_t)(0x1DCU + 2U));
L_0099:
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
L_009B:
    acc = dmm_dispatch_state_setup();
    dst_off = (uint16_t)(mem_rd16(0x959EU, 0x1C2U));
    data_seg = mem_rd16(0x959EU, (uint16_t)(0x1C2U + 2U));
    acc = dmm_exec_routine_reset(mem_rd16(data_seg, dst_off));
    dst_off = (uint16_t)(mem_rd16(0x959EU, 0x1C8U));
    data_seg = mem_rd16(0x959EU, (uint16_t)(0x1C8U + 2U));
    acc = dmm_exec_routine_reset(mem_rd16(data_seg, dst_off));
    acc = dmm_handle_operation();
    dst_off = (uint16_t)(mem_rd16(0x959EU, 0x1CCU));
    data_seg = mem_rd16(0x959EU, (uint16_t)(0x1CCU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(3U)) goto L_00DF;
    dst_off = (uint16_t)(mem_rd16(0x959EU, 0x1E0U));
    data_seg = mem_rd16(0x959EU, (uint16_t)(0x1E0U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_00DC;
    goto L_01B7;
L_00DC:
    goto L_01A2;
L_00DF:
    dst_off = (uint16_t)(mem_rd16(0x959EU, 0x1C8U));
    data_seg = mem_rd16(0x959EU, (uint16_t)(0x1C8U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x959EU, 0x1ECU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x959EU, 0x1E8U)));
    data_seg = (uint16_t)(mem_rd16(0x959EU, 0x1EAU));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x17U)));
    /* cwde  */
    base = (uint16_t)(0x10CU);
    count = (uint16_t)(3U);
L_0101:
    base = (uint16_t)((uint16_t)(base) + 1U);
    base = (uint16_t)((uint16_t)(base) + 1U);
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_0101;
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(0x959EU, base))) goto L_0177;
    return indirect_call_near(0x959EU, mem_rd16(0x959EU, (uint16_t)(base + 0x6U)));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0U));
    acc = (uint16_t)((uint16_t)(acc) ^ (uint16_t)(0x1A00U));
    mem_wr16(stack_seg, (uint16_t)(frame_bp + src_off), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + src_off))) + (uint16_t)(base)));
    mem_wr16(stack_seg, (uint16_t)(frame_bp + 0x1U), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1U))) + (uint16_t)(hi_word)));
    if ((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp - 0x1U))) == (uint8_t)(0x31U)) goto L_0130;
    acc = (uint16_t)(0x31U);
    acc = (uint16_t)(2U);
    acc = dmm_running(acc, acc);
L_0130:
    if ((uint8_t)(LO_BYTE(cur_val)) != (uint8_t)(0x31U)) goto L_0145;
    acc = (uint16_t)(0x32U);
L_0139:
    acc = (uint16_t)(0U);
    acc = dmm_running(acc, acc);
L_0145:
    dst_off = (uint16_t)(mem_rd16(0x959EU, 0x1E4U));
    data_seg = mem_rd16(0x959EU, (uint16_t)(0x1E4U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(1U)) goto L_01B7;
    acc = (uint16_t)(1U);
    goto L_01AE;
    if ((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp - 0x1U))) == (uint8_t)(0x31U)) goto L_016C;
    acc = (uint16_t)(0x31U);
    acc = (uint16_t)(2U);
    acc = dmm_running(acc, acc);
L_016C:
    if ((uint8_t)(LO_BYTE(cur_val)) == (uint8_t)(0x31U)) goto L_0145;
    acc = (uint16_t)(0x31U);
    goto L_0139;
L_0177:
    if ((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp - 0x1U))) != (uint8_t)(0x31U)) goto L_01A2;
    acc = (uint16_t)(0x32U);
    acc = (uint16_t)(2U);
    acc = dmm_running(acc, acc);
    if ((uint8_t)(LO_BYTE(cur_val)) != (uint8_t)(0x31U)) goto L_01A2;
    acc = (uint16_t)(0x32U);
    acc = (uint16_t)(0U);
    acc = dmm_running(acc, acc);
L_01A2:
    dst_off = (uint16_t)(mem_rd16(0x959EU, 0x1E4U));
    data_seg = mem_rd16(0x959EU, (uint16_t)(0x1E4U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_01B7;
    acc = (uint16_t)(0U);
L_01AE:
    acc = dmm_copy_text_field_init(acc);
L_01B7:
    return acc;
}

/**
 * @brief Dtex test scheduler: handle 'Off'
 * @address 95BD:0000 (phys 0x95BD0, 1694 bytes)
 * @strings "Off"
 */
uint16_t dtex_sched_off(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x95BDU;
    uint16_t extra_seg = 0x95BDU;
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

    dst_off = (uint16_t)(mem_rd16(0x95BDU, 0x69EU));
    data_seg = mem_rd16(0x95BDU, (uint16_t)(0x69EU + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0xC6U)));
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x4DU), (uint8_t)(LO_BYTE(acc)));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0xB2U)));
    SET_LO(field_off, LO_BYTE(acc));
    active_id = (uint16_t)(0U);
L_0020:
    if ((int16_t)(active_id) >= (int16_t)(0xDU)) goto L_0077;
    acc = (uint16_t)(active_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BDU, 0x6A2U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x95BDU, 0x69EU)));
    data_seg = (uint16_t)(mem_rd16(0x95BDU, 0x6A0U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x8U), (uint8_t)(0x30U));
    acc = (uint16_t)(0x18U);
    acc = (uint16_t)(active_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BDU, 0x6ACU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x95BDU, 0x6A8U)));
    hi_word = (uint16_t)(mem_rd16(0x95BDU, 0x6AAU));
    acc = (uint16_t)(active_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BDU, 0x6ACU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x95BDU, 0x6A4U)));
    hi_word = (uint16_t)(mem_rd16(0x95BDU, 0x6A6U));
    acc = memcpy_ds(acc, hi_word, acc, hi_word, acc);
    active_id = (uint16_t)((uint16_t)(active_id) + 1U);
    goto L_0020;
L_0077:
    retry_cnt = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0x95BDU, 0x6AEU));
    data_seg = mem_rd16(0x95BDU, (uint16_t)(0x6AEU + 2U));
    acc = (uint16_t)(mode_arg);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    acc = (uint16_t)(mode_arg);
    if ((uint16_t)(acc) <= (uint16_t)(3U)) goto L_0091;
    goto L_059F;
L_0091:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 1U: goto L_0183;
        case 2U: goto L_0282;
        case 3U: goto L_03A4;
        default: break;
    }
    mem_wr8(data_seg, 0x8300U, (uint8_t)(LO_BYTE(acc)));
    mem_wr16(stack_seg, (uint16_t)(frame_bp + src_off - 0x5BFEU), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + src_off - 0x5BFEU))) + (uint16_t)(acc)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(dst_off));
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    SET_HI(hi_word, 1U);
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off - 0x4982U), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off - 0x4982U))) + (uint8_t)(LO_BYTE(acc))));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + 0x3U), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + 0x3U))) | (uint8_t)(HI_BYTE(base))));
    goto L_017B;
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = dfw_process_entry_init(active_id, acc, stack_seg);
    res_code = (uint16_t)(3U);
L_00C5:
    acc = (uint16_t)(retry_cnt);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BDU, 0x6ACU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    count = (uint16_t)(acc);
    dst_off = (uint16_t)(res_code);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x95BDU, 0x6A4U)));
    data_seg = (uint16_t)(mem_rd16(0x95BDU, 0x6A6U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(count));
    src_off = (uint16_t)(res_code);
    src_off = (uint16_t)((uint16_t)(src_off) - (uint16_t)(3U));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(frame_bp));
    extra_seg = (uint16_t)(stack_seg);
    SET_LO(acc, mem_rd8(extra_seg, (uint16_t)(src_off - 0x10U)));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x6U), (uint8_t)(LO_BYTE(acc)));
    if ((uint8_t)(LO_BYTE(acc)) == (uint8_t)(0U)) goto L_00F8;
    res_code = (uint16_t)((uint16_t)(res_code) + 1U);
    goto L_00C5;
L_00F8:
    acc = (uint16_t)(retry_cnt);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BDU, 0x6ACU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x95BDU, 0x6A4U)));
    data_seg = (uint16_t)(mem_rd16(0x95BDU, 0x6A6U));
    acc = (uint16_t)(cur_val);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    if ((uint16_t)(cur_val) == (uint16_t)(0U)) goto L_015A;
    acc = (uint16_t)(retry_cnt);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BDU, 0x6A2U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x95BDU, 0x69EU)));
    data_seg = (uint16_t)(mem_rd16(0x95BDU, 0x6A0U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x8U), (uint8_t)(0x32U));
    acc = (uint16_t)(retry_cnt);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BDU, 0x6ACU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x95BDU, 0x6A4U)));
    hi_word = (uint16_t)(mem_rd16(0x95BDU, 0x6A6U));
    byte_val = (uint16_t)(acc);
    field_seg = (uint16_t)(hi_word);
    acc = dtex_sched_dispatch_state(retry_cnt);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x52U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x52U) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x8U), (uint8_t)(LO_BYTE(acc)));
    goto L_0172;
L_015A:
    acc = (uint16_t)(retry_cnt);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BDU, 0x6A2U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x95BDU, 0x69EU)));
    data_seg = (uint16_t)(mem_rd16(0x95BDU, 0x6A0U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x8U), (uint8_t)(0x31U));
L_0172:
    active_id = (uint16_t)((uint16_t)(active_id) + 1U);
    retry_cnt = (uint16_t)((uint16_t)(retry_cnt) + 1U);
    (void)field_seg;
    (void)byte_val;
    return rom_far_call(0x95BDU, 0x00A7U);
L_017B:
    dst_off = (uint16_t)(mem_rd16(0x95BDU, 0x6B6U));
    data_seg = mem_rd16(0x95BDU, (uint16_t)(0x6B6U + 2U));
    goto L_0595;
L_0183:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    dst_off = (uint16_t)(mem_rd16(0x95BDU, 0x6B6U));
    data_seg = mem_rd16(0x95BDU, (uint16_t)(0x6B6U + 2U));
    acc = dfw_process_entry_init(mem_rd16(data_seg, dst_off), acc, stack_seg);
    active_id = (uint16_t)(1U);
L_019C:
    acc = (uint16_t)(active_id);
    if ((uint16_t)(acc) <= (uint16_t)(cur_val)) goto L_01A7;
    goto L_027A;
L_01A7:
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    dst_off = (uint16_t)(mem_rd16(0x95BDU, 0x6B6U));
    data_seg = mem_rd16(0x95BDU, (uint16_t)(0x6B6U + 2U));
    acc = dfw_handle_operation_init(mem_rd16(data_seg, dst_off), active_id, acc, stack_seg);
    res_code = (uint16_t)(3U);
L_01C3:
    acc = (uint16_t)(retry_cnt);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BDU, 0x6ACU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    count = (uint16_t)(acc);
    dst_off = (uint16_t)(res_code);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x95BDU, 0x6A4U)));
    data_seg = (uint16_t)(mem_rd16(0x95BDU, 0x6A6U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(count));
    src_off = (uint16_t)(res_code);
    src_off = (uint16_t)((uint16_t)(src_off) - (uint16_t)(3U));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(frame_bp));
    extra_seg = (uint16_t)(stack_seg);
    SET_LO(acc, mem_rd8(extra_seg, (uint16_t)(src_off - 0x26U)));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x6U), (uint8_t)(LO_BYTE(acc)));
    if ((uint8_t)(LO_BYTE(acc)) == (uint8_t)(0U)) goto L_01F6;
    res_code = (uint16_t)((uint16_t)(res_code) + 1U);
    goto L_01C3;
L_01F6:
    acc = (uint16_t)(retry_cnt);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BDU, 0x6ACU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x95BDU, 0x6A4U)));
    data_seg = (uint16_t)(mem_rd16(0x95BDU, 0x6A6U));
    acc = (uint16_t)(tmp_word);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(acc));
    if ((uint16_t)(tmp_word) == (uint16_t)(0U)) goto L_0259;
    acc = (uint16_t)(retry_cnt);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BDU, 0x6A2U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x95BDU, 0x69EU)));
    data_seg = (uint16_t)(mem_rd16(0x95BDU, 0x6A0U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x8U), (uint8_t)(0x32U));
    acc = (uint16_t)(retry_cnt);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BDU, 0x6ACU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x95BDU, 0x6A4U)));
    hi_word = (uint16_t)(mem_rd16(0x95BDU, 0x6A6U));
    byte_val = (uint16_t)(acc);
    field_seg = (uint16_t)(hi_word);
    acc = dtex_sched_dispatch_state(retry_cnt);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x52U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x52U) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x8U), (uint8_t)(LO_BYTE(acc)));
    goto L_0271;
L_0259:
    acc = (uint16_t)(retry_cnt);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BDU, 0x6A2U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x95BDU, 0x69EU)));
    data_seg = (uint16_t)(mem_rd16(0x95BDU, 0x6A0U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x8U), (uint8_t)(0x31U));
L_0271:
    active_id = (uint16_t)((uint16_t)(active_id) + 1U);
    retry_cnt = (uint16_t)((uint16_t)(retry_cnt) + 1U);
    goto L_019C;
L_027A:
    dst_off = (uint16_t)(mem_rd16(0x95BDU, 0x6BAU));
    data_seg = mem_rd16(0x95BDU, (uint16_t)(0x6BAU + 2U));
    goto L_0595;
L_0282:
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    dst_off = (uint16_t)(mem_rd16(0x95BDU, 0x6BAU));
    data_seg = mem_rd16(0x95BDU, (uint16_t)(0x6BAU + 2U));
    dst_off = (uint16_t)(mem_rd16(0x95BDU, 0x6B6U));
    data_seg = mem_rd16(0x95BDU, (uint16_t)(0x6B6U + 2U));
    acc = dfw_handle_operation_init(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), acc, stack_seg);
    active_id = (uint16_t)(1U);
L_02A2:
    acc = (uint16_t)(active_id);
    if ((uint16_t)(acc) <= (uint16_t)(tmp_word)) goto L_02AD;
    goto L_039C;
L_02AD:
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    dst_off = (uint16_t)(mem_rd16(0x95BDU, 0x6BAU));
    data_seg = mem_rd16(0x95BDU, (uint16_t)(0x6BAU + 2U));
    dst_off = (uint16_t)(mem_rd16(0x95BDU, 0x6B6U));
    data_seg = mem_rd16(0x95BDU, (uint16_t)(0x6B6U + 2U));
    acc = dfw_handle_operation(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), active_id, acc, stack_seg);
    res_code = (uint16_t)(3U);
L_02D0:
    acc = (uint16_t)(retry_cnt);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BDU, 0x6ACU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    count = (uint16_t)(acc);
    dst_off = (uint16_t)(res_code);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x95BDU, 0x6A4U)));
    data_seg = (uint16_t)(mem_rd16(0x95BDU, 0x6A6U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(count));
    src_off = (uint16_t)(res_code);
    src_off = (uint16_t)((uint16_t)(src_off) - (uint16_t)(3U));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(frame_bp));
    extra_seg = (uint16_t)(stack_seg);
    SET_LO(acc, mem_rd8(extra_seg, (uint16_t)(src_off - 0x38U)));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x6U), (uint8_t)(LO_BYTE(acc)));
    if ((uint8_t)(LO_BYTE(acc)) == (uint8_t)(0U)) goto L_0303;
    res_code = (uint16_t)((uint16_t)(res_code) + 1U);
    goto L_02D0;
L_0303:
    acc = (uint16_t)(retry_cnt);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BDU, 0x6ACU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x95BDU, 0x6A4U)));
    data_seg = (uint16_t)(mem_rd16(0x95BDU, 0x6A6U));
    acc = (uint16_t)(entry_off);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(acc));
    acc = (uint16_t)(retry_cnt);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BDU, 0x6ACU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x95BDU, 0x6A4U)));
    SET_LO(acc, LO_BYTE(entry_seg));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x16U), (uint8_t)(LO_BYTE(acc)));
    if ((uint16_t)(entry_off) == (uint16_t)(0U)) goto L_037B;
    acc = (uint16_t)(retry_cnt);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BDU, 0x6A2U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x95BDU, 0x69EU)));
    data_seg = (uint16_t)(mem_rd16(0x95BDU, 0x6A0U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x8U), (uint8_t)(0x32U));
    acc = (uint16_t)(retry_cnt);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BDU, 0x6ACU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x95BDU, 0x6A4U)));
    hi_word = (uint16_t)(mem_rd16(0x95BDU, 0x6A6U));
    byte_val = (uint16_t)(acc);
    field_seg = (uint16_t)(hi_word);
    acc = dtex_sched_dispatch_state(retry_cnt);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x52U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x52U) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x8U), (uint8_t)(LO_BYTE(acc)));
    goto L_0393;
L_037B:
    acc = (uint16_t)(retry_cnt);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BDU, 0x6A2U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x95BDU, 0x69EU)));
    data_seg = (uint16_t)(mem_rd16(0x95BDU, 0x6A0U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x8U), (uint8_t)(0x31U));
L_0393:
    active_id = (uint16_t)((uint16_t)(active_id) + 1U);
    retry_cnt = (uint16_t)((uint16_t)(retry_cnt) + 1U);
    goto L_02A2;
L_039C:
    dst_off = (uint16_t)(mem_rd16(0x95BDU, 0x6BEU));
    data_seg = mem_rd16(0x95BDU, (uint16_t)(0x6BEU + 2U));
    goto L_0595;
L_03A4:
    acc = (uint16_t)((uint16_t)(uintptr_t)&match_flag);
    dst_off = (uint16_t)(mem_rd16(0x95BDU, 0x6C2U));
    data_seg = mem_rd16(0x95BDU, (uint16_t)(0x6C2U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x95BDU, 0x6BEU));
    data_seg = mem_rd16(0x95BDU, (uint16_t)(0x6BEU + 2U));
    dst_off = (uint16_t)(mem_rd16(0x95BDU, 0x6BAU));
    data_seg = mem_rd16(0x95BDU, (uint16_t)(0x6BAU + 2U));
    dst_off = (uint16_t)(mem_rd16(0x95BDU, 0x6B6U));
    data_seg = mem_rd16(0x95BDU, (uint16_t)(0x6B6U + 2U));
    acc = dfw_handle_operation_config(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((uint8_t)(LO_BYTE(work_word)) == (uint8_t)(2U)) goto L_03D9;
    if ((uint8_t)(LO_BYTE(work_word)) != (uint8_t)(4U)) goto L_03FF;
L_03D9:
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x4DU), (uint8_t)(0x31U));
    acc = (uint16_t)(mem_rd16(0x95BDU, 0x6C6U));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x20U));
    acc = str_copy(acc, mem_rd16(0x95BDU, 0x6C8U), mem_rd16(0x95BDU, 0x6CAU), mem_rd16(0x95BDU, 0x6CCU));
    goto L_0455;
L_03FF:
    if ((uint8_t)(LO_BYTE(work_word)) != (uint8_t)(0x35U)) goto L_044B;
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x4DU), (uint8_t)(0x31U));
    acc = (uint16_t)(mem_rd16(0x95BDU, 0x6C6U));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x20U));
    acc = str_copy(acc, mem_rd16(0x95BDU, 0x6C8U), mem_rd16(0x95BDU, 0x6CAU), mem_rd16(0x95BDU, 0x6CCU));
    SET_LO(field_off, 0x31U);
    acc = str_copy(mem_rd16(0x95BDU, 0x6C6U), mem_rd16(0x95BDU, 0x6C8U), mem_rd16(0x95BDU, 0x6CAU), mem_rd16(0x95BDU, 0x6CCU));
    goto L_045F;
L_044B:
    if ((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp - 0x4DU))) != (uint8_t)(0x31U)) goto L_0455;
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x4DU), (uint8_t)(0x32U));
L_0455:
    if ((uint8_t)(LO_BYTE(field_off)) != (uint8_t)(0x31U)) goto L_045F;
    SET_LO(field_off, 0x32U);
L_045F:
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    dst_off = (uint16_t)(mem_rd16(0x95BDU, 0x6BEU));
    data_seg = mem_rd16(0x95BDU, (uint16_t)(0x6BEU + 2U));
    dst_off = (uint16_t)(mem_rd16(0x95BDU, 0x6BAU));
    data_seg = mem_rd16(0x95BDU, (uint16_t)(0x6BAU + 2U));
    dst_off = (uint16_t)(mem_rd16(0x95BDU, 0x6B6U));
    data_seg = mem_rd16(0x95BDU, (uint16_t)(0x6B6U + 2U));
    acc = dfw_handle_operation(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), acc, stack_seg);
    active_id = (uint16_t)(1U);
L_0486:
    acc = (uint16_t)(active_id);
    if ((uint16_t)(acc) <= (uint16_t)(entry_off)) goto L_0491;
    goto L_0590;
L_0491:
    acc = (uint16_t)((uint16_t)(uintptr_t)&match_flag);
    dst_off = (uint16_t)(mem_rd16(0x95BDU, 0x6BEU));
    data_seg = mem_rd16(0x95BDU, (uint16_t)(0x6BEU + 2U));
    dst_off = (uint16_t)(mem_rd16(0x95BDU, 0x6BAU));
    data_seg = mem_rd16(0x95BDU, (uint16_t)(0x6BAU + 2U));
    dst_off = (uint16_t)(mem_rd16(0x95BDU, 0x6B6U));
    data_seg = mem_rd16(0x95BDU, (uint16_t)(0x6B6U + 2U));
    acc = dfw_handle_operation_config(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), active_id, acc, stack_seg);
    res_code = (uint16_t)(3U);
L_04BB:
    acc = (uint16_t)(retry_cnt);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BDU, 0x6ACU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    count = (uint16_t)(acc);
    dst_off = (uint16_t)(res_code);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x95BDU, 0x6A4U)));
    data_seg = (uint16_t)(mem_rd16(0x95BDU, 0x6A6U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(count));
    src_off = (uint16_t)(res_code);
    src_off = (uint16_t)((uint16_t)(src_off) - (uint16_t)(3U));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(frame_bp));
    extra_seg = (uint16_t)(stack_seg);
    SET_LO(acc, mem_rd8(extra_seg, (uint16_t)(src_off - 0x46U)));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x6U), (uint8_t)(LO_BYTE(acc)));
    if ((uint8_t)(LO_BYTE(acc)) == (uint8_t)(0U)) goto L_04EE;
    res_code = (uint16_t)((uint16_t)(res_code) + 1U);
    goto L_04BB;
L_04EE:
    acc = (uint16_t)(retry_cnt);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BDU, 0x6ACU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x95BDU, 0x6A4U)));
    data_seg = (uint16_t)(mem_rd16(0x95BDU, 0x6A6U));
    SET_LO(acc, LO_BYTE(work_word));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x17U), (uint8_t)(LO_BYTE(acc)));
    if ((uint8_t)(LO_BYTE(work_word)) == (uint8_t)(2U)) goto L_0514;
    if ((uint8_t)(LO_BYTE(work_word)) != (uint8_t)(4U)) goto L_0534;
L_0514:
    if ((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp - 0x4DU))) != (uint8_t)(0x33U)) goto L_0534;
L_051A:
    acc = (uint16_t)(retry_cnt);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BDU, 0x6A2U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x95BDU, 0x69EU)));
    data_seg = (uint16_t)(mem_rd16(0x95BDU, 0x6A0U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x8U), (uint8_t)(0x31U));
    goto L_055E;
L_0534:
    if ((uint8_t)(LO_BYTE(work_word)) != (uint8_t)(0x35U)) goto L_0546;
    if ((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp - 0x4DU))) == (uint8_t)(0x33U)) goto L_051A;
    if ((uint8_t)(LO_BYTE(field_off)) == (uint8_t)(0x33U)) goto L_051A;
L_0546:
    acc = (uint16_t)(retry_cnt);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BDU, 0x6A2U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x95BDU, 0x69EU)));
    data_seg = (uint16_t)(mem_rd16(0x95BDU, 0x6A0U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x8U), (uint8_t)(0x32U));
L_055E:
    acc = (uint16_t)(retry_cnt);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BDU, 0x6ACU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x95BDU, 0x6A4U)));
    hi_word = (uint16_t)(mem_rd16(0x95BDU, 0x6A6U));
    byte_val = (uint16_t)(acc);
    field_seg = (uint16_t)(hi_word);
    acc = dtex_sched_dispatch_state(retry_cnt);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x52U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x52U) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x8U), (uint8_t)(LO_BYTE(acc)));
    active_id = (uint16_t)((uint16_t)(active_id) + 1U);
    retry_cnt = (uint16_t)((uint16_t)(retry_cnt) + 1U);
    goto L_0486;
L_0590:
    dst_off = (uint16_t)(mem_rd16(0x95BDU, 0x6C2U));
    data_seg = mem_rd16(0x95BDU, (uint16_t)(0x6C2U + 2U));
L_0595:
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    dst_off = (uint16_t)(mem_rd16(0x95BDU, 0x6B2U));
    data_seg = mem_rd16(0x95BDU, (uint16_t)(0x6B2U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
L_059F:
    dst_off = (uint16_t)(mem_rd16(0x95BDU, 0x6AEU));
    data_seg = mem_rd16(0x95BDU, (uint16_t)(0x6AEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(3U)) goto L_05BF;
    if ((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp - 0x4DU))) != (uint8_t)(0x31U)) goto L_05B5;
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x4DU), (uint8_t)(0x32U));
L_05B5:
    if ((uint8_t)(LO_BYTE(field_off)) != (uint8_t)(0x31U)) goto L_05BF;
    SET_LO(field_off, 0x32U);
L_05BF:
    dst_off = (uint16_t)(mem_rd16(0x95BDU, 0x69EU));
    data_seg = mem_rd16(0x95BDU, (uint16_t)(0x69EU + 2U));
    SET_LO(acc, mem_rd8(stack_seg, (uint16_t)(frame_bp - 0x4DU)));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0xC6U), (uint8_t)(LO_BYTE(acc)));
    SET_LO(acc, LO_BYTE(field_off));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0xB2U), (uint8_t)(LO_BYTE(acc)));
    dst_off = (uint16_t)(mem_rd16(0x95BDU, 0x6B2U));
    data_seg = mem_rd16(0x95BDU, (uint16_t)(0x6B2U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BDU, 0x6A2U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x95BDU, 0x69EU)));
    data_seg = (uint16_t)(mem_rd16(0x95BDU, 0x6A0U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x8U), (uint8_t)(0x33U));
    dst_off = (uint16_t)(mem_rd16(0x95BDU, 0x6CEU));
    data_seg = mem_rd16(0x95BDU, (uint16_t)(0x6CEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xDU));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BDU, 0x6A2U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x95BDU, 0x69EU)));
    data_seg = (uint16_t)(mem_rd16(0x95BDU, 0x6A0U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x8U), (uint8_t)(0x32U));
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xDU));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BDU, 0x6A2U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x95BDU, 0x69EU)));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x8U), (uint8_t)(0x33U));
    src_off = (uint16_t)(mem_rd16(0x95BDU, 0x6AEU));
    extra_seg = mem_rd16(0x95BDU, (uint16_t)(0x6AEU + 2U));
    dst_off = (uint16_t)(mem_rd16(0x95BDU, 0x6CEU));
    data_seg = mem_rd16(0x95BDU, (uint16_t)(0x6CEU + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    acc = dmm_handle_operation_open();
    acc = dmm_handle_operation_start();
    acc = (uint16_t)((uint16_t)(uintptr_t)&match_flag);
    dst_off = (uint16_t)(mem_rd16(0x95BDU, 0x6C2U));
    data_seg = mem_rd16(0x95BDU, (uint16_t)(0x6C2U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x95BDU, 0x6BEU));
    data_seg = mem_rd16(0x95BDU, (uint16_t)(0x6BEU + 2U));
    dst_off = (uint16_t)(mem_rd16(0x95BDU, 0x6BAU));
    data_seg = mem_rd16(0x95BDU, (uint16_t)(0x6BAU + 2U));
    dst_off = (uint16_t)(mem_rd16(0x95BDU, 0x6B6U));
    data_seg = mem_rd16(0x95BDU, (uint16_t)(0x6B6U + 2U));
    acc = dfw_handle_operation_config(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((uint8_t)(LO_BYTE(work_word)) == (uint8_t)(4U)) goto L_0677;
    if ((uint8_t)(LO_BYTE(work_word)) == (uint8_t)(2U)) goto L_0677;
    if ((uint8_t)(LO_BYTE(work_word)) != (uint8_t)(0x35U)) goto L_0688;
L_0677:
    dst_off = (uint16_t)(mem_rd16(0x95BDU, 0x6AEU));
    data_seg = mem_rd16(0x95BDU, (uint16_t)(0x6AEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(3U)) goto L_0688;
    acc = (uint16_t)(1U);
    goto L_068A;
L_0688:
    acc = (uint16_t)(0U);
L_068A:
    acc = dmm_copy_text_field_init(acc);
    acc = dmm_process_entry_reset();
    (void)field_seg;
    (void)byte_val;
    return acc;
}

/**
 * @brief Diagnostic menu manager: Dispatch operation via switch jump table
 * @address 962B:0000 (phys 0x962B0, 47 bytes)
 */
uint16_t dmm_dispatch_state(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x962BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0x1FU));
    if ((uint16_t)(acc) > (uint16_t)(2U)) return acc;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 1U: goto L_0023;
        case 2U: goto L_0028;
        default: break;
    }
    data_seg = (uint16_t)(0U);
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off))) + (uint8_t)(HI_BYTE(acc))));
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) + (uint8_t)(HI_BYTE(count))));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off))) + (uint8_t)(HI_BYTE(count))));
    SET_LO(base, (uint8_t)(LO_BYTE(base)) >> ((8U) & 0x1FU));
L_0023:
    acc = (uint16_t)(2U);
    goto L_002B;
L_0028:
    acc = (uint16_t)(1U);
L_002B:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    return acc;
}

/**
 * @brief Diagnostic menu manager: Dispatch operation via switch jump table (init)
 * @address 962B:002F (phys 0x962DF, 303 bytes)
 */
uint16_t dmm_dispatch_state_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x962BU;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;

    dst_off = (uint16_t)(mem_rd16(0x962BU, 0x15EU));
    data_seg = mem_rd16(0x962BU, (uint16_t)(0x15EU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    tmp_word = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0x962BU, 0x162U));
    data_seg = mem_rd16(0x962BU, (uint16_t)(0x162U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    entry_off = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0x962BU, 0x15EU));
    data_seg = mem_rd16(0x962BU, (uint16_t)(0x15EU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) <= (uint16_t)(2U)) goto L_005A;
    goto L_00F4;
L_005A:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 1U: goto L_0086;
        default: break;
    }
    acc = (uint16_t)((int16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off))) * (int16_t)(0x86U));
    acc = (uint16_t)((int16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off))) * (int16_t)(0xC52EU));
    src_off = (uint16_t)(0U);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(acc));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(1U));
L_0072:
    acc = dmm_dispatch_state(mode_arg);
    dst_off = (uint16_t)(mem_rd16(0x962BU, 0x162U));
    data_seg = mem_rd16(0x962BU, (uint16_t)(0x162U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    goto L_00F4;
L_0086:
    if ((uint16_t)(mode_arg) != (uint16_t)(0x1FU)) goto L_0096;
    dst_off = (uint16_t)(mem_rd16(0x962BU, 0x162U));
    data_seg = mem_rd16(0x962BU, (uint16_t)(0x162U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_00BA;
L_0096:
    if ((uint16_t)(mode_arg) != (uint16_t)(0x20U)) goto L_00A8;
    dst_off = (uint16_t)(mem_rd16(0x962BU, 0x162U));
    data_seg = mem_rd16(0x962BU, (uint16_t)(0x162U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(2U)) goto L_00BA;
L_00A8:
    if ((uint16_t)(mode_arg) != (uint16_t)(0x21U)) goto L_0072;
    dst_off = (uint16_t)(mem_rd16(0x962BU, 0x162U));
    data_seg = mem_rd16(0x962BU, (uint16_t)(0x162U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0072;
L_00BA:
    dst_off = (uint16_t)(mem_rd16(0x962BU, 0x162U));
    data_seg = mem_rd16(0x962BU, (uint16_t)(0x162U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_00C9;
    acc = dtex_sched_handle_operation_update();
L_00C9:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(2U);
    acc = dfw_process_entry_init(acc, acc, stack_seg);
    if ((uint8_t)(LO_BYTE(cur_val)) != (uint8_t)(0x59U)) goto L_00EB;
    dst_off = (uint16_t)(mem_rd16(0x962BU, 0x15EU));
    data_seg = mem_rd16(0x962BU, (uint16_t)(0x15EU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    goto L_00F4;
L_00EB:
    dst_off = (uint16_t)(mem_rd16(0x962BU, 0x15EU));
    data_seg = mem_rd16(0x962BU, (uint16_t)(0x15EU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(2U));
L_00F4:
    acc = dtex_sched_exec_routine_init();
    dst_off = (uint16_t)(mem_rd16(0x962BU, 0x15EU));
    data_seg = mem_rd16(0x962BU, (uint16_t)(0x15EU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    loop_idx = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0x962BU, 0x162U));
    data_seg = mem_rd16(0x962BU, (uint16_t)(0x162U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    entry_seg = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0x962BU, 0x15EU));
    data_seg = mem_rd16(0x962BU, (uint16_t)(0x15EU + 2U));
    acc = (uint16_t)(tmp_word);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(0x962BU, 0x162U));
    data_seg = mem_rd16(0x962BU, (uint16_t)(0x162U + 2U));
    acc = (uint16_t)(entry_off);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    acc = diag_clear_screen();
    dst_off = (uint16_t)(mem_rd16(0x962BU, 0x15EU));
    data_seg = mem_rd16(0x962BU, (uint16_t)(0x15EU + 2U));
    acc = (uint16_t)(loop_idx);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(0x962BU, 0x162U));
    data_seg = mem_rd16(0x962BU, (uint16_t)(0x162U + 2U));
    acc = (uint16_t)(entry_seg);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    acc = dmm_handle_operation_open();
    acc = dmm_handle_operation_start();
    dst_off = (uint16_t)(mem_rd16(0x962BU, 0x166U));
    data_seg = mem_rd16(0x962BU, (uint16_t)(0x166U + 2U));
    acc = dmm_copy_text_field_init(mem_rd16(data_seg, dst_off));
    acc = dmm_process_entry_reset();
    return acc;
}

/**
 * @brief Diagnostic menu manager: Process subsystem entry/record
 * @address 9642:0000 (phys 0x96420, 50 bytes)
 */
uint16_t dmm_process_entry(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9642U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0x9642U, 0x32U));
    data_seg = mem_rd16(0x9642U, (uint16_t)(0x32U + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x116U))) != (uint8_t)(0x33U)) goto L_002E;
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x116U), (uint8_t)(0x31U));
    dst_off = (uint16_t)(mem_rd16(0x9642U, 0x36U));
    data_seg = mem_rd16(0x9642U, (uint16_t)(0x36U + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x8U), (uint8_t)(0x31U));
    dst_off = (uint16_t)(mem_rd16(0x9642U, 0x3AU));
    data_seg = mem_rd16(0x9642U, (uint16_t)(0x3AU + 2U));
    acc = dmm_copy_text_field_init(mem_rd16(data_seg, dst_off));
L_002E:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Diagnostic menu manager: handle 'Running'
 * @address 9646:0000 (phys 0x96460, 249 bytes)
 * @strings "Running", "Off"
 */
uint16_t dmm_running(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9646U;
    uint16_t extra_seg = 0x9646U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x11U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9646U, 0xFEU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9646U, 0xFAU)));
    data_seg = (uint16_t)(mem_rd16(0x9646U, 0xFCU));
    acc = (uint16_t)(flags_arg);
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x8U), (uint8_t)(LO_BYTE(acc)));
    if ((uint16_t)(mode_arg) != (uint16_t)(4U)) goto L_009A;
    if ((uint16_t)(flags_arg) != (uint16_t)(0x33U)) goto L_0061;
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)(mem_rd16(0x9646U, 0xFAU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xD2U));
    acc = memcpy_ds(acc, mem_rd16(0x9646U, 0xFCU), mem_rd16(0x9646U, 0x100U), mem_rd16(0x9646U, 0x102U), acc);
    acc = (uint16_t)(mem_rd16(0x9646U, 0x104U));
    hi_word = (uint16_t)(mem_rd16(0x9646U, 0x106U));
    goto L_00B6;
L_0061:
    if ((uint16_t)(flags_arg) != (uint16_t)(0x32U)) goto L_00BC;
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)(mem_rd16(0x9646U, 0xFAU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xD2U));
    acc = memcpy_ds(acc, mem_rd16(0x9646U, 0xFCU), mem_rd16(0x9646U, 0x108U), mem_rd16(0x9646U, 0x10AU), acc);
    acc = (uint16_t)(mem_rd16(0x9646U, 0x10CU));
    hi_word = (uint16_t)(mem_rd16(0x9646U, 0x10EU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x40U));
    goto L_00B6;
L_009A:
    if ((uint16_t)(flags_arg) != (uint16_t)(0x33U)) goto L_00AC;
    acc = (uint16_t)(mem_rd16(0x9646U, 0x110U));
    hi_word = (uint16_t)(mem_rd16(0x9646U, 0x112U));
    goto L_00B6;
L_00AC:
    acc = (uint16_t)(mem_rd16(0x9646U, 0x114U));
    hi_word = (uint16_t)(mem_rd16(0x9646U, 0x116U));
L_00B6:
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
L_00BC:
    acc = (uint16_t)(mode_arg);
    SET_LO(count, 4U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x9646U, 0x118U)));
    hi_word = (uint16_t)(mem_rd16(0x9646U, 0x11AU));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
L_00D3:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + 1U);
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
    SET_LO(acc, mem_rd8(extra_seg, src_off));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    if ((uint8_t)(LO_BYTE(acc)) != (uint8_t)(0U)) goto L_00D3;
    acc = dmm_exec_routine_setup(mode_arg);
    (void)cur_val;
    (void)tmp_word;
    return acc;
}

/**
 * @brief Diagnostic menu manager: handle '+infty'
 * @address 9658:0000 (phys 0x96580, 473 bytes)
 * @strings "+infty", "-infty", "<-99.9"
 */
uint16_t dmm_infty(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9658U;
    uint16_t extra_seg = 0x9658U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    (void)flags_arg;

    acc = dmm_log_calc_fpu_value(mode_arg);
    state_val = (uint16_t)(acc);
    if ((uint16_t)(state_val) != (uint16_t)(0U)) goto L_0022;
    goto L_01D3;
L_0022:
    if ((uint16_t)(state_val) != (uint16_t)(1U)) goto L_005C;
    acc = (uint16_t)(mem_rd16(0x9658U, 0x212U));
    hi_word = (uint16_t)(mem_rd16(0x9658U, 0x214U));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    cur_val = (uint16_t)(0U);
L_003D:
    if ((int16_t)(cur_val) < (int16_t)(8U)) goto L_0046;
    goto L_01D3;
L_0046:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    idx_arg = (uint16_t)((uint16_t)(idx_arg) + 1U);
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + 1U);
    SET_LO(acc, mem_rd8(extra_seg, src_off));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_003D;
L_005C:
    if ((uint16_t)(state_val) != (uint16_t)(2U)) goto L_0096;
    acc = (uint16_t)(mem_rd16(0x9658U, 0x216U));
    hi_word = (uint16_t)(mem_rd16(0x9658U, 0x218U));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    cur_val = (uint16_t)(0U);
L_0077:
    if ((int16_t)(cur_val) < (int16_t)(8U)) goto L_0080;
    goto L_01D3;
L_0080:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    idx_arg = (uint16_t)((uint16_t)(idx_arg) + 1U);
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + 1U);
    SET_LO(acc, mem_rd8(extra_seg, src_off));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_0077;
L_0096:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    fpu_wait();
    fpu_push(fpu_rd_f32(data_seg, dst_off));
    fpu_wait();
    acc = fpu_cmp(fpu_top(), fpu_rd_f64(0x9658U, 0x1DAU));
    (void)fpu_pop();
    acc = fpu_status_to_flags();
    if (acc != 0U) goto L_00DD;
    acc = (uint16_t)(mem_rd16(0x9658U, 0x20AU));
    hi_word = (uint16_t)(mem_rd16(0x9658U, 0x20CU));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    cur_val = (uint16_t)(0U);
L_00BE:
    if ((int16_t)(cur_val) < (int16_t)(8U)) goto L_00C7;
    goto L_01D3;
L_00C7:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    idx_arg = (uint16_t)((uint16_t)(idx_arg) + 1U);
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + 1U);
    SET_LO(acc, mem_rd8(extra_seg, src_off));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_00BE;
L_00DD:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    fpu_wait();
    fpu_push(fpu_rd_f32(data_seg, dst_off));
    fpu_wait();
    acc = fpu_cmp(fpu_top(), fpu_rd_f64(0x9658U, 0x1E2U));
    (void)fpu_pop();
    acc = fpu_status_to_flags();
    if (acc != 0U) goto L_0111;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    fpu_wait();
    fpu_push(fpu_rd_f32(data_seg, dst_off));
    acc = fpu_push_double();
    acc = (uint16_t)(0x23EU);
L_00FF:
    acc = sprintf_a(idx_arg, val_arg, acc, 0x9658U);
    goto L_01D3;
L_0111:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    fpu_wait();
    fpu_push(fpu_rd_f32(data_seg, dst_off));
    fpu_wait();
    acc = fpu_cmp(fpu_top(), fpu_rd_f64(0x9658U, 0x1EAU));
    (void)fpu_pop();
    acc = fpu_status_to_flags();
    if (acc != 0U) goto L_0135;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    fpu_wait();
    fpu_push(fpu_rd_f32(data_seg, dst_off));
    acc = fpu_push_double();
    acc = (uint16_t)(0x244U);
    goto L_00FF;
L_0135:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    fpu_wait();
    fpu_push(fpu_rd_f32(data_seg, dst_off));
    fpu_wait();
    acc = fpu_cmp(fpu_top(), fpu_rd_f64(0x9658U, 0x1F2U));
    (void)fpu_pop();
    acc = fpu_status_to_flags(0x9658U);
    if (acc != 0U) goto L_0159;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    fpu_wait();
    fpu_push(fpu_rd_f32(data_seg, dst_off));
    acc = fpu_push_double();
    acc = (uint16_t)(0x24AU);
    goto L_00FF;
L_0159:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    fpu_wait();
    fpu_push(fpu_rd_f32(data_seg, dst_off));
    fpu_wait();
    acc = fpu_cmp(fpu_top(), fpu_rd_f64(0x9658U, 0x1FAU));
    (void)fpu_pop();
    acc = fpu_status_to_flags(0x9658U);
    if (acc != 0U) goto L_017D;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    fpu_wait();
    fpu_push(fpu_rd_f32(data_seg, dst_off));
    acc = fpu_push_double();
    acc = (uint16_t)(0x250U);
    goto L_00FF;
L_017D:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    fpu_wait();
    fpu_push(fpu_rd_f32(data_seg, dst_off));
    fpu_wait();
    acc = fpu_cmp(fpu_top(), fpu_rd_f64(0x9658U, 0x202U));
    (void)fpu_pop();
    acc = fpu_status_to_flags(0x9658U);
    if (acc != 0U) goto L_01A2;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    fpu_wait();
    fpu_push(fpu_rd_f32(data_seg, dst_off));
    acc = fpu_push_double();
    acc = (uint16_t)(0x256U);
    goto L_00FF;
L_01A2:
    acc = (uint16_t)(mem_rd16(0x9658U, 0x20EU));
    hi_word = (uint16_t)(mem_rd16(0x9658U, 0x210U));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    cur_val = (uint16_t)(0U);
L_01B7:
    if ((int16_t)(cur_val) >= (int16_t)(8U)) goto L_01D3;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    idx_arg = (uint16_t)((uint16_t)(idx_arg) + 1U);
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + 1U);
    SET_LO(acc, mem_rd8(extra_seg, src_off));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_01B7;
L_01D3:
    (void)tmp_word;
    return acc;
}

/**
 * @brief Diagnostic menu manager: Execute subsystem operation
 * @address 967E:0000 (phys 0x967E0, 142 bytes)
 */
uint16_t dmm_handle_operation(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x967EU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    dst_off = (uint16_t)(mem_rd16(0x967EU, 0x8EU));
    data_seg = mem_rd16(0x967EU, (uint16_t)(0x8EU + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x102U)));
    SET_LO(loop_idx, LO_BYTE(acc));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0xE4U)));
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x17U), (uint8_t)(LO_BYTE(acc)));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    dst_off = (uint16_t)(mem_rd16(0x967EU, 0x96U));
    data_seg = mem_rd16(0x967EU, (uint16_t)(0x96U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x967EU, 0x92U));
    data_seg = mem_rd16(0x967EU, (uint16_t)(0x92U + 2U));
    acc = dfw_handle_operation_init(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(0x967EU, 0x9AU));
    data_seg = mem_rd16(0x967EU, (uint16_t)(0x9AU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_0065;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_0053;
    if ((uint8_t)(LO_BYTE(loop_idx)) != (uint8_t)(0x31U)) goto L_0065;
    acc = (uint16_t)(0x32U);
    goto L_005C;
L_0053:
    if ((uint8_t)(LO_BYTE(loop_idx)) == (uint8_t)(0x31U)) goto L_0065;
    acc = (uint16_t)(0x31U);
L_005C:
    acc = dtex_sched_set_param_word(acc);
L_0065:
    if ((uint8_t)(LO_BYTE(state_val)) != (uint8_t)(0U)) goto L_0076;
    if ((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp - 0x17U))) != (uint8_t)(0x32U)) goto L_0088;
    acc = (uint16_t)(0x31U);
    goto L_007F;
L_0076:
    if ((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp - 0x17U))) != (uint8_t)(0x31U)) goto L_0088;
    acc = (uint16_t)(0x32U);
L_007F:
    acc = dtex_sched_set_param_word_init(acc);
L_0088:
    return acc;
}

/**
 * @brief Diagnostic menu manager: Dispatch operation via switch jump table (reset)
 * @address 9688:0000 (phys 0x96880, 489 bytes)
 */
uint16_t dmm_dispatch_state_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9688U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    uint16_t saved_val = 0U;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x6U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x8U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xAU), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x10U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x12U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x14U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)(0U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x18U), (uint8_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x9688U, 0x1EAU));
    data_seg = mem_rd16(0x9688U, (uint16_t)(0x1EAU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) <= (uint16_t)(3U)) goto L_0059;
    goto L_01E3;
L_0059:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 1U: goto L_00FE;
        case 2U: goto L_0173;
        case 3U: goto L_01BB;
        default: break;
    }
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) + 1U));
    if (1) return acc;
    base = (uint16_t)(0xC701U);
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    /* salc  */
    mem_wr16(data_seg, (uint16_t)(base + src_off), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off))) + (uint16_t)(acc)));
L_006F:
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9688U, 0x1F2U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9688U, 0x1EEU)));
    data_seg = (uint16_t)(mem_rd16(0x9688U, 0x1F0U));
    acc = (uint16_t)(entry_off);
    if ((int16_t)(acc) <= (int16_t)(mem_rd16(data_seg, dst_off))) goto L_008D;
    goto L_01E3;
L_008D:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = dfw_handle_operation_init(acc, entry_off, acc, stack_seg);
    entry_seg = (uint16_t)(1U);
L_00A7:
    acc = (uint16_t)(entry_seg);
    if ((uint16_t)(acc) > (uint16_t)(cur_val)) goto L_00F8;
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = dfw_handle_operation(acc, entry_off, entry_seg, acc, stack_seg);
    saved_val = (uint16_t)(1U);
L_00CC:
    acc = (uint16_t)(saved_val);
    if ((uint16_t)(acc) > (uint16_t)(tmp_word)) goto L_00F3;
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = dmm_log_dispatch_state_open(acc, entry_off, entry_seg, acc, flags_arg, idx_arg);
    saved_val = (uint16_t)((uint16_t)(saved_val) + 1U);
    goto L_00CC;
L_00F3:
    entry_seg = (uint16_t)((uint16_t)(entry_seg) + 1U);
    goto L_00A7;
L_00F8:
    entry_off = (uint16_t)((uint16_t)(entry_off) + 1U);
    goto L_006F;
L_00FE:
    entry_off = (uint16_t)(1U);
L_0103:
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9688U, 0x1F2U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9688U, 0x1EEU)));
    data_seg = (uint16_t)(mem_rd16(0x9688U, 0x1F0U));
    acc = (uint16_t)(entry_off);
    if ((int16_t)(acc) <= (int16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)))) goto L_0122;
    goto L_01E3;
L_0122:
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    dst_off = (uint16_t)(mem_rd16(0x9688U, 0x1F4U));
    data_seg = mem_rd16(0x9688U, (uint16_t)(0x1F4U + 2U));
    acc = dfw_handle_operation(mem_rd16(data_seg, dst_off), acc, entry_off, acc, stack_seg);
    entry_seg = (uint16_t)(1U);
L_0143:
    acc = (uint16_t)(entry_seg);
    if ((uint16_t)(acc) > (uint16_t)(tmp_word)) goto L_016E;
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    dst_off = (uint16_t)(mem_rd16(0x9688U, 0x1F4U));
    data_seg = mem_rd16(0x9688U, (uint16_t)(0x1F4U + 2U));
    acc = dmm_log_dispatch_state_open(mem_rd16(data_seg, dst_off), acc, entry_off, acc, flags_arg, idx_arg);
    entry_seg = (uint16_t)((uint16_t)(entry_seg) + 1U);
    goto L_0143;
L_016E:
    entry_off = (uint16_t)((uint16_t)(entry_off) + 1U);
    goto L_0103;
L_0173:
    entry_off = (uint16_t)(1U);
L_0178:
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9688U, 0x1F2U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9688U, 0x1EEU)));
    data_seg = (uint16_t)(mem_rd16(0x9688U, 0x1F0U));
    acc = (uint16_t)(entry_off);
    if ((int16_t)(acc) > (int16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)))) goto L_01E3;
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    dst_off = (uint16_t)(mem_rd16(0x9688U, 0x1F8U));
    data_seg = mem_rd16(0x9688U, (uint16_t)(0x1F8U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x9688U, 0x1F4U));
    data_seg = mem_rd16(0x9688U, (uint16_t)(0x1F4U + 2U));
    acc = dmm_log_dispatch_state_open(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), acc, acc, flags_arg, idx_arg);
    entry_off = (uint16_t)((uint16_t)(entry_off) + 1U);
    goto L_0178;
L_01BB:
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    dst_off = (uint16_t)(mem_rd16(0x9688U, 0x1FCU));
    data_seg = mem_rd16(0x9688U, (uint16_t)(0x1FCU + 2U));
    dst_off = (uint16_t)(mem_rd16(0x9688U, 0x1F8U));
    data_seg = mem_rd16(0x9688U, (uint16_t)(0x1F8U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x9688U, 0x1F4U));
    data_seg = mem_rd16(0x9688U, (uint16_t)(0x1F4U + 2U));
    acc = dmm_log_dispatch_state_open(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), acc, flags_arg, idx_arg);
L_01E3:
    (void)hi_word;
    return acc;
}

/**
 * @brief Diagnostic menu manager: Dispatch operation via switch jump table (setup)
 * @address 96A8:0000 (phys 0x96A80, 169 bytes)
 */
uint16_t dmm_dispatch_state_setup(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x96A8U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    dst_off = (uint16_t)(mem_rd16(0x96A8U, 0xAAU));
    data_seg = mem_rd16(0x96A8U, (uint16_t)(0xAAU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(3U)) goto L_0046;
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    dst_off = (uint16_t)(mem_rd16(0x96A8U, 0xAEU));
    data_seg = mem_rd16(0x96A8U, (uint16_t)(0xAEU + 2U));
    acc = dmm_dispatch_state_reset(mem_rd16(data_seg, dst_off), acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(0x96A8U, 0xB2U));
    data_seg = mem_rd16(0x96A8U, (uint16_t)(0xB2U + 2U));
    acc = (uint16_t)(tmp_word);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(0x96A8U, 0xB6U));
    data_seg = mem_rd16(0x96A8U, (uint16_t)(0xB6U + 2U));
    acc = (uint16_t)(state_val);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(0x96A8U, 0xBAU));
    data_seg = mem_rd16(0x96A8U, (uint16_t)(0xBAU + 2U));
    acc = (uint16_t)(cur_val);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
L_0046:
    dst_off = (uint16_t)(mem_rd16(0x96A8U, 0xAAU));
    data_seg = mem_rd16(0x96A8U, (uint16_t)(0xAAU + 2U));
    acc = dmm_dispatch_state_config(mem_rd16(data_seg, dst_off));
    dst_off = (uint16_t)(mem_rd16(0x96A8U, 0xAAU));
    data_seg = mem_rd16(0x96A8U, (uint16_t)(0xAAU + 2U));
    acc = dmm_process_entry_config(mem_rd16(data_seg, dst_off));
    dst_off = (uint16_t)(mem_rd16(0x96A8U, 0xAAU));
    data_seg = mem_rd16(0x96A8U, (uint16_t)(0xAAU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) > (uint16_t)(2U)) goto L_00A3;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 1U: goto L_008B;
        case 2U: goto L_0097;
        default: break;
    }
    if ((int16_t)(acc) > (int16_t)(0U)) goto L_007B;
L_007B:
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off)));
    { uint16_t swap_tmp = (uint16_t)(dst_off); dst_off = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    mem_wr8(data_seg, (uint16_t)(base + src_off + 0x1U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off + 0x1U))) + (uint8_t)(HI_BYTE(base))));
    acc = dmm_process_entry_config(acc);
L_008B:
    acc = (uint16_t)(2U);
    acc = dmm_process_entry_config(acc);
L_0097:
    acc = (uint16_t)(3U);
    acc = dmm_process_entry_config(acc);
L_00A3:
    return acc;
}

/**
 * @brief Diagnostic menu manager: Dispatch operation via switch jump table (config)
 * @address 96B4:0000 (phys 0x96B40, 331 bytes)
 */
uint16_t dmm_dispatch_state_config(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t data_seg = 0x96B4U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)(mode_arg);
    if ((uint16_t)(acc) <= (uint16_t)(3U)) goto L_0013;
    (void)base;
    return rom_far_call(0x96B4U, 0x0145U);
L_0013:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        default: break;
    }
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) & (uint8_t)(0U));
    /* popaw  */
    SET_LO(cur_val, (uint8_t)(LO_BYTE(cur_val)) + (uint8_t)(HI_BYTE(acc)));
    mem_wr8(data_seg, 0x468DU, (uint8_t)((uint8_t)(mem_rd8(data_seg, 0x468DU)) + (uint8_t)(LO_BYTE(hi_word))));
    (void)base;
    return acc;
}

/**
 * @brief Diagnostic menu manager: Draw diagnostic screen layout/status
 * @address 96CA:0000 (phys 0x96CA0, 194 bytes)
 */
uint16_t dmm_draw_diag_view(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x96CAU;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(2U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x17U);
    acc = common_rom_f2eb_0549_fn(acc, acc, acc);
    dst_off = (uint16_t)(mem_rd16(0x96CAU, 0xC2U));
    data_seg = mem_rd16(0x96CAU, (uint16_t)(0xC2U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    acc = common_rom_e153_012f_fn();
    dst_off = (uint16_t)(mem_rd16(0x96CAU, 0xC6U));
    data_seg = mem_rd16(0x96CAU, (uint16_t)(0xC6U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    acc = dmm_log_off();
    acc = (uint16_t)(6U);
    acc = common_rom_f5f3_0a17_fn(acc);
    acc = (uint16_t)(5U);
    acc = common_rom_f5f3_0a17_fn(acc);
    if ((uint16_t)(mode_arg) != (uint16_t)(0x4DU)) goto L_005D;
    acc = dtex_sched_process_entry_commit();
    acc = dmm_log_send_ipc_msg();
    goto L_00B4;
L_005D:
    if ((uint16_t)(mode_arg) != (uint16_t)(0x41U)) goto L_00B4;
    acc = (uint16_t)(4U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(6U);
    acc = common_rom_f5f3_0ab2_fn(acc);
    acc = (uint16_t)(2U);
    acc = dmm_copy_text_field_init(acc);
    dst_off = (uint16_t)(mem_rd16(0x96CAU, 0xC6U));
    data_seg = mem_rd16(0x96CAU, (uint16_t)(0xC6U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    acc = (uint16_t)(0x13U);
    acc = dmm_log_dispatch_state_config(acc);
    acc = (uint16_t)(0x15U);
    acc = dmm_log_dispatch_state_config(acc);
    acc = dmm_log_exec_routine_reset();
L_00B4:
    acc = dtex_sched_handle_operation_update();
    acc = diag_clear_screen();
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Diagnostic menu manager: Execute extended subsystem routine
 * @address 9737:0000 (phys 0x97370, 204 bytes)
 */
uint16_t dmm_exec_routine(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9737U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    acc = (uint16_t)(0U);
    acc = common_rom_f74c_0086_fn(acc);
    state_val = (uint16_t)(acc);
    acc = (uint16_t)(1U);
    acc = common_rom_f74c_0086_fn(acc);
    tmp_word = (uint16_t)(acc);
    acc = (uint16_t)(2U);
    acc = common_rom_f74c_0086_fn(acc);
    loop_idx = (uint16_t)(acc);
    if ((uint16_t)(state_val) >= (uint16_t)(0xAU)) goto L_0041;
    cur_val = (uint16_t)(1U);
    goto L_0046;
L_0041:
    cur_val = (uint16_t)(0U);
L_0046:
    acc = (uint16_t)(0x7FBU);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mode_arg));
    hi_word = (uint16_t)(flags_arg);
    acc = sprintf_a(acc, hi_word, acc, 0x9737U, state_val);
    if ((uint16_t)(tmp_word) >= (uint16_t)(0xAU)) goto L_006E;
    cur_val = (uint16_t)(4U);
    goto L_0073;
L_006E:
    cur_val = (uint16_t)(3U);
L_0073:
    acc = (uint16_t)(0x7FEU);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mode_arg));
    hi_word = (uint16_t)(flags_arg);
    acc = sprintf_a(acc, hi_word, acc, 0x9737U, tmp_word);
    if ((uint16_t)(loop_idx) >= (uint16_t)(0xAU)) goto L_009B;
    cur_val = (uint16_t)(7U);
    goto L_00A0;
L_009B:
    cur_val = (uint16_t)(6U);
L_00A0:
    acc = (uint16_t)(0x801U);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mode_arg));
    hi_word = (uint16_t)(flags_arg);
    acc = sprintf_a(acc, hi_word, acc, 0x9737U, loop_idx);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x2U), (uint8_t)(0x3AU));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x5U), (uint8_t)(0x3AU));
    return acc;
}

/**
 * @brief Diagnostic menu manager: Copy/measure string field
 * @address 9737:00CC (phys 0x9743C, 206 bytes)
 */
uint16_t dmm_copy_text_field(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9737U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    acc = (uint16_t)(4U);
    acc = common_rom_f74c_0086_fn(acc);
    state_val = (uint16_t)(acc);
    acc = (uint16_t)(3U);
    acc = common_rom_f74c_0086_fn(acc);
    tmp_word = (uint16_t)(acc);
    acc = (uint16_t)(5U);
    acc = common_rom_f74c_0086_fn(acc);
L_00FE:
    loop_idx = (uint16_t)(acc);
    if ((uint16_t)(loop_idx) < (uint16_t)(0x64U)) goto L_010C;
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xFF9CU));
    goto L_00FE;
L_010C:
    if ((uint16_t)(state_val) >= (uint16_t)(0xAU)) goto L_0119;
    cur_val = (uint16_t)(1U);
    goto L_011E;
L_0119:
    cur_val = (uint16_t)(0U);
L_011E:
    acc = (uint16_t)(0x804U);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mode_arg));
    hi_word = (uint16_t)(flags_arg);
    acc = sprintf_a(acc, hi_word, acc, 0x9737U, state_val);
    acc = (uint16_t)(tmp_word);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xFFFFU));
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x798U));
    hi_word = (uint16_t)(0x9737U);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(3U));
    acc = str_copy(acc, flags_arg, acc, hi_word);
    if ((uint16_t)(loop_idx) >= (uint16_t)(0xAU)) goto L_0169;
    cur_val = (uint16_t)(8U);
    goto L_016E;
L_0169:
    cur_val = (uint16_t)(7U);
L_016E:
    acc = (uint16_t)(0x807U);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mode_arg));
    hi_word = (uint16_t)(flags_arg);
    acc = sprintf_a(acc, hi_word, acc, 0x9737U, loop_idx);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x2U), (uint8_t)(0x2DU));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x6U), (uint8_t)(0x2DU));
    return acc;
}

/**
 * @brief Diagnostic menu manager: Execute subsystem operation (init)
 * @address 9737:019A (phys 0x9750A, 110 bytes)
 */
uint16_t dmm_handle_operation_init(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9737U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    dst_off = (uint16_t)(mem_rd16(0x9737U, 0x768U));
    data_seg = mem_rd16(0x9737U, (uint16_t)(0x768U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    entry_off = (uint16_t)(0x39U);
L_01B7:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0x63U)) goto L_01EE;
    if ((uint16_t)(acc) != (uint16_t)(mode_arg)) goto L_01E8;
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U))) == (uint16_t)(0U)) goto L_01E8;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    if ((int16_t)(acc) < (int16_t)(flags_arg)) goto L_01E8;
    if ((int16_t)(acc) >= (int16_t)(entry_off)) goto L_01E8;
    entry_off = (uint16_t)(acc);
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
L_01E8:
    state_val = (uint16_t)((uint16_t)(state_val) + (uint16_t)(8U));
    goto L_01B7;
L_01EE:
    if ((uint16_t)(entry_off) != (uint16_t)(0x39U)) goto L_01FC;
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
    goto L_0202;
L_01FC:
    acc = (uint16_t)(loop_idx);
    hi_word = (uint16_t)(tmp_word);
L_0202:
    return acc;
}

/**
 * @brief Diagnostic menu manager: handle 'date:F %s Etime:F %s'
 * @address 9737:0208 (phys 0x97578, 727 bytes)
 * @strings "00-000-00", "00:00:00", "date:F %s Etime:F %s"
 */
uint16_t dmm_date_etime(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9737U;
    uint16_t extra_seg = 0x9737U;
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

    acc = common_hc_set_spool_state();
    acc = common_rom_f5d8_00ca_fn();
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_022D;
    acc = (uint16_t)(4U);
    acc = dmm_copy_text_field_init(acc);
    goto L_04D9;
L_022D:
    dst_off = (uint16_t)(mem_rd16(0x9737U, 0x76CU));
    data_seg = mem_rd16(0x9737U, (uint16_t)(0x76CU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_022D;
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    acc = str_copy(acc, stack_seg, mem_rd16(0x9737U, 0x7C8U), mem_rd16(0x9737U, 0x7CAU));
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    acc = str_len(acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    acc = common_rom_f5d8_004f_fn(acc, stack_seg, acc);
L_0269:
    dst_off = (uint16_t)(mem_rd16(0x9737U, 0x76CU));
    data_seg = mem_rd16(0x9737U, (uint16_t)(0x76CU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0269;
    acc = (uint16_t)(0x782U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&match_flag);
    acc = str_copy(acc, stack_seg, acc, 0x9737U);
    acc = (uint16_t)(0x78EU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = str_copy(acc, stack_seg, acc, 0x9737U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&match_flag);
    acc = dmm_copy_text_field(acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = dmm_exec_routine(acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&match_flag);
    acc = (uint16_t)(0x80AU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    acc = sprintf_a(acc, stack_seg, acc, 0x9737U, acc, stack_seg, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    acc = str_len(acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    acc = common_rom_f5d8_004f_fn(acc, stack_seg, acc);
L_02E8:
    dst_off = (uint16_t)(mem_rd16(0x9737U, 0x76CU));
    data_seg = mem_rd16(0x9737U, (uint16_t)(0x76CU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_02E8;
    acc = (uint16_t)(0x824U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    acc = sprintf_a(acc, stack_seg, acc, 0x9737U, mem_rd16(0x9737U, 0x770U), mem_rd16(0x9737U, 0x772U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    acc = str_len(acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    acc = common_rom_f5d8_004f_fn(acc, stack_seg, acc);
L_0329:
    dst_off = (uint16_t)(mem_rd16(0x9737U, 0x76CU));
    data_seg = mem_rd16(0x9737U, (uint16_t)(0x76CU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0329;
    tmp_word = (uint16_t)(0U);
L_0338:
    if ((int16_t)(tmp_word) < (int16_t)(0x2CU)) goto L_0341;
    goto L_04B6;
L_0341:
    dst_off = (uint16_t)(mem_rd16(0x9737U, 0x774U));
    data_seg = mem_rd16(0x9737U, (uint16_t)(0x774U + 2U));
    acc = (uint16_t)(tmp_word);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9737U, 0x778U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(data_seg, dst_off)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    saved_val = (uint16_t)(acc);
    entry_seg = (uint16_t)(hi_word);
    loop_idx = (uint16_t)(0U);
    acc = dmm_handle_operation_init(tmp_word, loop_idx);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(0x63U)) goto L_039D;
    acc = (uint16_t)(0x39U);
    acc = common_rom_f5d8_004f_fn(saved_val, entry_seg, acc);
L_038E:
    dst_off = (uint16_t)(mem_rd16(0x9737U, 0x76CU));
    data_seg = mem_rd16(0x9737U, (uint16_t)(0x76CU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_039B;
    goto L_04B0;
L_039B:
    goto L_038E;
L_039D:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(loop_idx));
    entry_off = (uint16_t)(acc);
    if ((uint16_t)(entry_off) == (uint16_t)(0U)) goto L_03C8;
    acc = common_rom_f5d8_004f_fn(saved_val, entry_seg, acc);
L_03BE:
    dst_off = (uint16_t)(mem_rd16(0x9737U, 0x76CU));
    data_seg = mem_rd16(0x9737U, (uint16_t)(0x76CU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_03BE;
L_03C8:
    acc = (uint16_t)(0x83DU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    acc = str_copy(acc, stack_seg, acc, 0x9737U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    acc = str_len(acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    acc = common_rom_f5d8_004f_fn(acc, stack_seg, acc);
L_03F5:
    dst_off = (uint16_t)(mem_rd16(0x9737U, 0x76CU));
    data_seg = mem_rd16(0x9737U, (uint16_t)(0x76CU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_03F5;
    acc = (uint16_t)(entry_off);
    saved_val = (uint16_t)((uint16_t)(saved_val) + (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = common_rom_f5d8_004f_fn(saved_val, entry_seg, mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
L_0419:
    dst_off = (uint16_t)(mem_rd16(0x9737U, 0x76CU));
    data_seg = mem_rd16(0x9737U, (uint16_t)(0x76CU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0419;
    acc = (uint16_t)(0x840U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    acc = str_copy(acc, stack_seg, acc, 0x9737U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    acc = str_len(acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    acc = common_rom_f5d8_004f_fn(acc, stack_seg, acc);
L_0450:
    dst_off = (uint16_t)(mem_rd16(0x9737U, 0x76CU));
    data_seg = mem_rd16(0x9737U, (uint16_t)(0x76CU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0450;
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x4U))));
    loop_idx = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    saved_val = (uint16_t)((uint16_t)(saved_val) + (uint16_t)(acc));
    acc = dmm_handle_operation_init(tmp_word, loop_idx);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0x63U)) goto L_0491;
    goto L_039D;
L_0491:
    acc = (uint16_t)(0x39U);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(loop_idx));
    acc = common_rom_f5d8_004f_fn(saved_val, entry_seg, acc);
L_04A6:
    dst_off = (uint16_t)(mem_rd16(0x9737U, 0x76CU));
    data_seg = mem_rd16(0x9737U, (uint16_t)(0x76CU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_04A6;
L_04B0:
    tmp_word = (uint16_t)((uint16_t)(tmp_word) + 1U);
    goto L_0338;
L_04B6:
    SET_LO(retry_cnt, 0xCU);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x67U), (uint8_t)(0xDU));
    acc = (uint16_t)(2U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    acc = common_rom_f5d8_004f_fn(acc, stack_seg, acc);
L_04CF:
    dst_off = (uint16_t)(mem_rd16(0x9737U, 0x76CU));
    data_seg = mem_rd16(0x9737U, (uint16_t)(0x76CU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_04CF;
L_04D9:
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Diagnostic menu manager: Execute subsystem operation (reset)
 * @address 9737:04DF (phys 0x9784F, 132 bytes)
 */
uint16_t dmm_handle_operation_reset(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9737U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;

    dst_off = (uint16_t)(mem_rd16(0x9737U, 0x774U));
    data_seg = mem_rd16(0x9737U, (uint16_t)(0x774U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    tmp_word = (uint16_t)(0U);
L_04FC:
    if ((int16_t)(tmp_word) >= (int16_t)(0x2CU)) goto L_0532;
    loop_idx = (uint16_t)(0U);
L_0507:
    if ((int16_t)(loop_idx) >= (int16_t)(0x37U)) goto L_051B;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    entry_seg = (uint16_t)((uint16_t)(entry_seg) + 1U);
    mem_wr8(data_seg, dst_off, (uint8_t)(0x20U));
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + 1U);
    goto L_0507;
L_051B:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    entry_seg = (uint16_t)((uint16_t)(entry_seg) + 1U);
    mem_wr8(data_seg, dst_off, (uint8_t)(0xAU));
    dst_off = (uint16_t)(entry_seg);
    entry_seg = (uint16_t)((uint16_t)(entry_seg) + 1U);
    mem_wr8(data_seg, dst_off, (uint8_t)(0xDU));
    tmp_word = (uint16_t)((uint16_t)(tmp_word) + 1U);
    goto L_04FC;
L_0532:
    dst_off = (uint16_t)(mem_rd16(0x9737U, 0x768U));
    data_seg = mem_rd16(0x9737U, (uint16_t)(0x768U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    tmp_word = (uint16_t)(0U);
L_0547:
    if ((int16_t)(tmp_word) >= (int16_t)(0x1EU)) goto L_055D;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x63U));
    state_val = (uint16_t)((uint16_t)(state_val) + (uint16_t)(8U));
    tmp_word = (uint16_t)((uint16_t)(tmp_word) + 1U);
    goto L_0547;
L_055D:
    (void)cur_val;
    (void)entry_off;
    return acc;
}

/**
 * @brief Diagnostic menu manager: Process subsystem entry/record (init)
 * @address 9737:0563 (phys 0x978D3, 72 bytes)
 */
uint16_t dmm_process_entry_init(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9737U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x9CCU);
    dst_off = (uint16_t)(mem_rd16(0x9737U, 0x77AU));
    data_seg = mem_rd16(0x9737U, (uint16_t)(0x77AU + 2U));
    acc = common_ui_clear_field(mem_rd16(data_seg, dst_off), acc);
    dst_off = (uint16_t)(mem_rd16(0x9737U, 0x774U));
    data_seg = mem_rd16(0x9737U, (uint16_t)(0x774U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    acc = (uint16_t)(0xF0U);
    dst_off = (uint16_t)(mem_rd16(0x9737U, 0x77AU));
    data_seg = mem_rd16(0x9737U, (uint16_t)(0x77AU + 2U));
    acc = common_ui_clear_field(mem_rd16(data_seg, dst_off), acc);
    dst_off = (uint16_t)(mem_rd16(0x9737U, 0x768U));
    data_seg = mem_rd16(0x9737U, (uint16_t)(0x768U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    acc = dmm_handle_operation_reset();
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Diagnostic menu manager: Execute extended subsystem routine (init)
 * @address 9737:05AB (phys 0x9791B, 257 bytes)
 */
uint16_t dmm_exec_routine_init(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9737U;
    uint16_t extra_seg = 0x9737U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    (void)mode_arg;

    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9737U, 0x778U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, src_off)));
    tmp_word = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0x9737U, 0x774U));
    data_seg = mem_rd16(0x9737U, (uint16_t)(0x774U + 2U));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(data_seg, dst_off)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    loop_idx = (uint16_t)(0U);
L_05DC:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(loop_idx);
    if ((int16_t)(acc) >= (int16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)))) goto L_05FD;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    entry_seg = (uint16_t)((uint16_t)(entry_seg) + 1U);
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    flags_arg = (uint16_t)((uint16_t)(flags_arg) + 1U);
    SET_LO(acc, mem_rd8(extra_seg, src_off));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + 1U);
    goto L_05DC;
L_05FD:
    dst_off = (uint16_t)(mem_rd16(0x9737U, 0x768U));
    data_seg = mem_rd16(0x9737U, (uint16_t)(0x768U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
L_060D:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0x63U)) goto L_0633;
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x2U)))) goto L_062D;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(extra_seg, src_off))) goto L_0633;
L_062D:
    state_val = (uint16_t)((uint16_t)(state_val) + (uint16_t)(8U));
    goto L_060D;
L_0633:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(0x63U)) goto L_068E;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    if ((uint16_t)(acc) != (uint16_t)(3U)) goto L_06A6;
    dst_off = (uint16_t)(mem_rd16(0x9737U, 0x768U));
    data_seg = mem_rd16(0x9737U, (uint16_t)(0x768U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
L_0658:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0x63U)) goto L_066E;
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U))) == (uint16_t)(0U)) goto L_066E;
    state_val = (uint16_t)((uint16_t)(state_val) + (uint16_t)(8U));
    goto L_0658;
L_066E:
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x2U)));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x4U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(acc));
L_0687:
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x6U), (uint16_t)(1U));
    goto L_06A6;
L_068E:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    if ((uint16_t)(acc) != (uint16_t)(3U)) goto L_069E;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    goto L_0687;
L_069E:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x6U), (uint16_t)(0U));
L_06A6:
    (void)cur_val;
    (void)tmp_word;
    (void)entry_off;
    return acc;
}

/**
 * @brief Diagnostic menu manager: Execute subsystem operation (setup)
 * @address 9737:06AC (phys 0x97A1C, 187 bytes)
 */
uint16_t dmm_handle_operation_setup(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9737U;
    uint16_t extra_seg = 0x9737U;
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
    (void)mode_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_06DA;
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U))) != (uint16_t)(0U)) goto L_06DA;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    if ((int16_t)(acc) < (int16_t)(0x227U)) goto L_06DA;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    if ((int16_t)(acc) < (int16_t)(0x2BFU)) goto L_06DA;
    acc = dmm_handle_operation_reset();
    goto L_0761;
L_06DA:
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mem_rd16(extra_seg, src_off)));
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(0x9737U, 0x77EU)); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    state_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x2U))));
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(0x9737U, 0x780U)); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    tmp_word = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_off + 0x2U)));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(0x9737U, 0x780U)); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(0x2BU);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(dst_off));
    loop_idx = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0x9737U, 0x774U));
    data_seg = mem_rd16(0x9737U, (uint16_t)(0x774U + 2U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9737U, 0x778U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(data_seg, dst_off)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
L_072A:
    acc = (uint16_t)(tmp_word);
    tmp_word = (uint16_t)((uint16_t)(tmp_word) - 1U);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0761;
    acc = (uint16_t)(state_val);
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(entry_seg);
    hi_word = (uint16_t)(entry_off);
    work_word = (uint16_t)(acc);
    saved_val = (uint16_t)(hi_word);
L_0746:
    acc = (uint16_t)(cur_val);
    cur_val = (uint16_t)((uint16_t)(cur_val) - 1U);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_075B;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x10U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x10U) + 2U));
    work_word = (uint16_t)((uint16_t)(work_word) + 1U);
    mem_wr8(data_seg, dst_off, (uint8_t)(0x20U));
    goto L_0746;
L_075B:
    entry_seg = (uint16_t)((uint16_t)(entry_seg) - (uint16_t)(0x39U));
    goto L_072A;
L_0761:
    (void)loop_idx;
    (void)saved_val;
    return acc;
}

/**
 * @brief Diagnostic menu manager: Process subsystem entry/record (reset)
 * @address 97BC:0000 (phys 0x97BC0, 56 bytes)
 */
uint16_t dmm_process_entry_reset(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t cur_val = 0U;

    cur_val = (uint16_t)(0U);
L_000B:
    if ((uint16_t)(cur_val) >= (uint16_t)(0xDU)) goto L_0032;
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x97BCU, 0x3CU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x97BCU, 0x38U)));
    hi_word = (uint16_t)(mem_rd16(0x97BCU, 0x3AU));
    acc = dtex_dispatch_state_commit(acc);
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_000B;
L_0032:
    (void)hi_word;
    return acc;
}

/**
 * @brief Diagnostic menu manager: handle 'Test(s)'
 * @address 97C0:0000 (phys 0x97C00, 51 bytes)
 * @strings "Test(s)"
 */
uint16_t dmm_test(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(mem_rd16(0x97C0U, 0x34U));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xF0U));
    acc = dmm_handle_operation_close(acc, mem_rd16(0x97C0U, 0x36U), mem_rd16(0x97C0U, 0x38U), mem_rd16(0x97C0U, 0x3AU), mem_rd16(0x97C0U, 0x3CU), mem_rd16(0x97C0U, 0x3EU));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Diagnostic menu manager: handle 'Low-Level'
 * @address 97C4:0000 (phys 0x97C40, 51 bytes)
 * @strings "Low-Level"
 */
uint16_t dmm_low_level(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(mem_rd16(0x97C4U, 0x34U));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xFAU));
    acc = dmm_handle_operation_close(acc, mem_rd16(0x97C4U, 0x36U), mem_rd16(0x97C4U, 0x38U), mem_rd16(0x97C4U, 0x3AU), mem_rd16(0x97C4U, 0x3CU), mem_rd16(0x97C4U, 0x3EU));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Diagnostic menu manager: Process subsystem entry/record (setup)
 * @address 97C8:0000 (phys 0x97C80, 51 bytes)
 * @strings "Test(s)"
 */
uint16_t dmm_process_entry_setup(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(mem_rd16(0x97C8U, 0x34U));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xE6U));
    acc = dmm_handle_operation_close(acc, mem_rd16(0x97C8U, 0x36U), mem_rd16(0x97C8U, 0x38U), mem_rd16(0x97C8U, 0x3AU), mem_rd16(0x97C8U, 0x3CU), mem_rd16(0x97C8U, 0x3EU));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Diagnostic menu manager: handle 'FRU'
 * @address 97CC:0000 (phys 0x97CC0, 51 bytes)
 * @strings "FRU"
 */
uint16_t dmm_fru(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(mem_rd16(0x97CCU, 0x34U));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xDCU));
    acc = dmm_handle_operation_close(acc, mem_rd16(0x97CCU, 0x36U), mem_rd16(0x97CCU, 0x38U), mem_rd16(0x97CCU, 0x3AU), mem_rd16(0x97CCU, 0x3CU), mem_rd16(0x97CCU, 0x3EU));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Diagnostic menu manager: Execute subsystem operation (config)
 * @address 97D0:0000 (phys 0x97D00, 178 bytes)
 * @strings "%-5u"
 */
uint16_t dmm_handle_operation_config(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x97D0U;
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

    SET_LO(entry_seg, 0x4FU);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0xBU), (uint8_t)(0x6EU));
    SET_LO(entry_off, 0x3AU);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x9U), (uint8_t)(0x36U));
    SET_LO(loop_idx, 0x35U);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x7U), (uint8_t)(0x35U));
    SET_LO(tmp_word, 0x33U);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x5U), (uint8_t)(0x35U));
    SET_LO(state_val, 0x2BU);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x3U), (uint8_t)(0x20U));
    SET_LO(cur_val, 0U);
    dst_off = (uint16_t)(mem_rd16(0x97D0U, 0xB2U));
    data_seg = mem_rd16(0x97D0U, (uint16_t)(0xB2U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAAU)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x97D0U, 0xB6U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    field_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xACU)));
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    res_code = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0x97D0U, 0xB8U));
    data_seg = mem_rd16(0x97D0U, (uint16_t)(0xB8U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    active_id = (uint16_t)(acc);
    retry_cnt = (uint16_t)(1U);
    match_flag = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0x97D0U, 0xBCU));
    data_seg = mem_rd16(0x97D0U, (uint16_t)(0xBCU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    work_word = (uint16_t)(acc);
    saved_val = (uint16_t)(2U);
    dst_off = (uint16_t)(mem_rd16(0x97D0U, 0xC0U));
    data_seg = mem_rd16(0x97D0U, (uint16_t)(0xC0U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) >= (uint16_t)(0xFFFFU)) goto L_009A;
    acc = (uint16_t)(0xC4U);
    acc = (uint16_t)((uint16_t)(frame_bp - 0x9U));
    acc = sprintf_a(acc, stack_seg, acc, 0x97D0U, acc);
    acc = (uint16_t)(0x20U);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x3U), (uint8_t)(LO_BYTE(acc)));
    /* cwde  */
    SET_LO(state_val, LO_BYTE(acc));
L_009A:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&field_off);
    acc = dtex_dispatch_state_sync(acc, stack_seg, acc, stack_seg);
    (void)hi_word;
    (void)saved_val;
    (void)work_word;
    (void)match_flag;
    (void)retry_cnt;
    (void)active_id;
    (void)res_code;
    return acc;
}

/**
 * @brief Diagnostic menu manager: Execute subsystem operation (open)
 * @address 97DD:0000 (phys 0x97DD0, 81 bytes)
 */
uint16_t dmm_handle_operation_open(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x97DDU;
    uint16_t cur_val = 0U;

    acc = DMM_draw_table_header(acc);
    cur_val = (uint16_t)(0U);
L_0010:
    if ((int16_t)(cur_val) >= (int16_t)(0xDU)) goto L_004B;
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x97DDU, 0x56U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x97DDU, 0x52U)));
    data_seg = (uint16_t)(mem_rd16(0x97DDU, 0x54U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x8U))) == (uint8_t)(0x30U)) goto L_0046;
    acc = dmm_exec_routine_reset(cur_val);
    acc = dmm_pass(cur_val);
L_0046:
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_0010;
L_004B:
    (void)hi_word;
    return acc;
}

/**
 * @brief Diagnostic menu manager: Execute extended subsystem routine (reset)
 * @address 97E3:0000 (phys 0x97E30, 299 bytes)
 */
uint16_t dmm_exec_routine_reset(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x97E3U;
    uint16_t extra_seg = 0x97E3U;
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

    work_word = (uint16_t)(0U);
L_000D:
    if ((int16_t)(work_word) >= (int16_t)(0xFU)) goto L_0023;
    dst_off = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(stack_seg);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(work_word));
    mem_wr8(data_seg, (uint16_t)(dst_off - 0x20U), (uint8_t)(0x20U));
    work_word = (uint16_t)((uint16_t)(work_word) + 1U);
    goto L_000D;
L_0023:
    dst_off = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(stack_seg);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(work_word));
    mem_wr8(data_seg, (uint16_t)(dst_off - 0x20U), (uint8_t)(0U));
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x97E3U, 0x130U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x97E3U, 0x12CU)));
    data_seg = (uint16_t)(mem_rd16(0x97E3U, 0x12EU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x97E3U, 0x132U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    saved_val = (uint16_t)(acc);
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x97E3U, 0x130U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x97E3U, 0x12CU)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(0xFU);
    tmp_word = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0x97E3U, 0x134U));
    data_seg = mem_rd16(0x97E3U, (uint16_t)(0x134U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(2U);
    work_word = (uint16_t)(0U);
L_0081:
    dst_off = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(stack_seg);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(work_word));
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x97E3U, 0x13CU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    count = (uint16_t)(acc);
    src_off = (uint16_t)(work_word);
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(mem_rd16(0x97E3U, 0x138U)));
    extra_seg = (uint16_t)(mem_rd16(0x97E3U, 0x13AU));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(count));
    SET_LO(acc, mem_rd8(extra_seg, (uint16_t)(src_off + 0x6U)));
    mem_wr8(data_seg, (uint16_t)(dst_off - 0x20U), (uint8_t)(LO_BYTE(acc)));
    if ((uint8_t)(LO_BYTE(acc)) == (uint8_t)(0U)) goto L_00B1;
    work_word = (uint16_t)((uint16_t)(work_word) + 1U);
    goto L_0081;
L_00B1:
    if ((int16_t)(work_word) >= (int16_t)(0xFU)) goto L_00C2;
    dst_off = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(stack_seg);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(work_word));
    mem_wr8(data_seg, (uint16_t)(dst_off - 0x20U), (uint8_t)(0x20U));
L_00C2:
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x97E3U, 0x130U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x97E3U, 0x12CU)));
    data_seg = (uint16_t)(mem_rd16(0x97E3U, 0x12EU));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x8U))) != (uint8_t)(0x32U)) goto L_00E3;
    loop_idx = (uint16_t)(2U);
    goto L_0113;
L_00E3:
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x97E3U, 0x130U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x97E3U, 0x12CU)));
    data_seg = (uint16_t)(mem_rd16(0x97E3U, 0x12EU));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x8U))) != (uint8_t)(0x33U)) goto L_010E;
    loop_idx = (uint16_t)(3U);
    dst_off = (uint16_t)(mem_rd16(0x97E3U, 0x13EU));
    data_seg = mem_rd16(0x97E3U, (uint16_t)(0x13EU + 2U));
    acc = (uint16_t)(mode_arg);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    goto L_0113;
L_010E:
    loop_idx = (uint16_t)(1U);
L_0113:
    acc = (uint16_t)((uint16_t)(uintptr_t)&match_flag);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = dtex_dispatch_state_sync(acc, stack_seg, acc, stack_seg);
    (void)hi_word;
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    (void)entry_off;
    (void)entry_seg;
    return acc;
}

/**
 * @brief Diagnostic menu manager: Process subsystem entry/record (config)
 * @address 981F:0000 (phys 0x981F0, 79 bytes)
 */
uint16_t dmm_process_entry_config(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(mode_arg);
    SET_LO(count, 4U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x981FU, 0x58U)));
    hi_word = (uint16_t)(mem_rd16(0x981FU, 0x5AU));
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x981FU, 0x5EU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x981FU, 0x54U)));
    hi_word = (uint16_t)(mem_rd16(0x981FU, 0x56U));
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xDU));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x981FU, 0x5CU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x981FU, 0x50U)));
    hi_word = (uint16_t)(mem_rd16(0x981FU, 0x52U));
    acc = dmm_handle_operation_close(acc, hi_word, acc, hi_word, acc, hi_word);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Diagnostic menu manager: handle 'Diagnostic'
 * @address 9825:0000 (phys 0x98250, 51 bytes)
 * @strings "Diagnostic"
 */
uint16_t dmm_diagnostic(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(mem_rd16(0x9825U, 0x34U));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x104U));
    acc = dmm_handle_operation_close(acc, mem_rd16(0x9825U, 0x36U), mem_rd16(0x9825U, 0x38U), mem_rd16(0x9825U, 0x3AU), mem_rd16(0x9825U, 0x3CU), mem_rd16(0x9825U, 0x3EU));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Diagnostic menu manager: Copy/measure string field (init)
 * @address 9829:0000 (phys 0x98290, 452 bytes)
 */
uint16_t dmm_copy_text_field_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9829U;
    uint16_t extra_seg = 0x9829U;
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

    active_id = (uint16_t)(0U);
L_000D:
    if ((int16_t)(active_id) >= (int16_t)(0x37U)) goto L_0023;
    dst_off = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(stack_seg);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(active_id));
    mem_wr8(data_seg, (uint16_t)(dst_off - 0x46U), (uint8_t)(0x20U));
    active_id = (uint16_t)((uint16_t)(active_id) + 1U);
    goto L_000D;
L_0023:
    dst_off = (uint16_t)(mem_rd16(0x9829U, 0x1C4U));
    data_seg = mem_rd16(0x9829U, (uint16_t)(0x1C4U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10EU)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9829U, 0x1C8U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    saved_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x114U)));
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(0x37U);
    loop_idx = (uint16_t)(1U);
    tmp_word = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0x9829U, 0x1CAU));
    data_seg = mem_rd16(0x9829U, (uint16_t)(0x1CAU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(2U);
    active_id = (uint16_t)(0U);
L_0060:
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9829U, 0x1CEU)));
    data_seg = (uint16_t)(mem_rd16(0x9829U, 0x1D0U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    field_off = (uint16_t)(acc);
    res_code = (uint16_t)(hi_word);
    dst_off = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(stack_seg);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(active_id));
    src_off = (uint16_t)(active_id);
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(acc));
    extra_seg = (uint16_t)(res_code);
    SET_LO(acc, mem_rd8(extra_seg, src_off));
    mem_wr8(data_seg, (uint16_t)(dst_off - 0x46U), (uint8_t)(LO_BYTE(acc)));
    if ((uint8_t)(LO_BYTE(acc)) == (uint8_t)(0U)) goto L_00A0;
    if ((int16_t)(active_id) >= (int16_t)(0x37U)) goto L_00A0;
    active_id = (uint16_t)((uint16_t)(active_id) + 1U);
    goto L_0060;
L_00A0:
    if ((int16_t)(active_id) >= (int16_t)(0x37U)) goto L_00B1;
    dst_off = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(stack_seg);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(active_id));
    mem_wr8(data_seg, (uint16_t)(dst_off - 0x46U), (uint8_t)(0x20U));
L_00B1:
    if ((int16_t)(mode_arg) < (int16_t)(4U)) goto L_00D1;
    dst_off = (uint16_t)(mem_rd16(0x9829U, 0x1C4U));
    data_seg = mem_rd16(0x9829U, (uint16_t)(0x1C4U + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x116U), (uint8_t)(0x33U));
    dst_off = (uint16_t)(mem_rd16(0x9829U, 0x1D2U));
    data_seg = mem_rd16(0x9829U, (uint16_t)(0x1D2U + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x8U), (uint8_t)(0x33U));
    loop_idx = (uint16_t)(5U);
    goto L_00DB;
L_00D1:
    dst_off = (uint16_t)(mem_rd16(0x9829U, 0x1D6U));
    data_seg = mem_rd16(0x9829U, (uint16_t)(0x1D6U + 2U));
    acc = (uint16_t)(mode_arg);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
L_00DB:
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = dtex_dispatch_state_sync(acc, stack_seg, acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(0x9829U, 0x1CAU));
    data_seg = mem_rd16(0x9829U, (uint16_t)(0x1CAU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_00FA;
    goto L_01BE;
L_00FA:
    entry_seg = (uint16_t)((uint16_t)(entry_seg) + 1U);
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9829U, 0x1CEU)));
    data_seg = (uint16_t)(mem_rd16(0x9829U, 0x1D0U));
    acc = str_len(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    if ((int16_t)(acc) <= (int16_t)(0x37U)) goto L_017F;
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9829U, 0x1CEU)));
    data_seg = (uint16_t)(mem_rd16(0x9829U, 0x1D0U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x37U));
    retry_cnt = (uint16_t)(acc);
    match_flag = (uint16_t)(hi_word);
    active_id = (uint16_t)(0U);
L_0144:
    dst_off = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(stack_seg);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(active_id));
    src_off = (uint16_t)(active_id);
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(retry_cnt));
    extra_seg = (uint16_t)(match_flag);
    SET_LO(acc, mem_rd8(extra_seg, src_off));
    mem_wr8(data_seg, (uint16_t)(dst_off - 0x46U), (uint8_t)(LO_BYTE(acc)));
    if ((uint8_t)(LO_BYTE(acc)) == (uint8_t)(0U)) goto L_0169;
    if ((int16_t)(active_id) >= (int16_t)(0x37U)) goto L_0169;
    active_id = (uint16_t)((uint16_t)(active_id) + 1U);
    goto L_0144;
L_0169:
    if ((int16_t)(active_id) >= (int16_t)(0x37U)) goto L_019A;
    dst_off = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(stack_seg);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(active_id));
    mem_wr8(data_seg, (uint16_t)(dst_off - 0x46U), (uint8_t)(0x20U));
    active_id = (uint16_t)((uint16_t)(active_id) + 1U);
    goto L_0169;
L_017F:
    active_id = (uint16_t)(0U);
L_0184:
    if ((int16_t)(active_id) >= (int16_t)(0x37U)) goto L_019A;
    dst_off = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(stack_seg);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(active_id));
    mem_wr8(data_seg, (uint16_t)(dst_off - 0x46U), (uint8_t)(0x20U));
    active_id = (uint16_t)((uint16_t)(active_id) + 1U);
    goto L_0184;
L_019A:
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = dtex_dispatch_state_sync(acc, stack_seg, acc, stack_seg);
    acc = dtex_dispatch_state_commit(mem_rd16(0x9829U, 0x1DAU));
L_01BE:
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    (void)entry_off;
    (void)field_off;
    return acc;
}

/**
 * @brief Diagnostic menu manager: handle 'pass'
 * @address 9847:0000 (phys 0x98470, 597 bytes)
 * @strings "pass", "%6u", "65535+"
 */
uint16_t dmm_pass(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9847U;
    uint16_t extra_seg = 0x9847U;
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

    retry_cnt = (uint16_t)(0U);
L_000D:
    if ((int16_t)(retry_cnt) >= (int16_t)(0x27U)) goto L_0023;
    dst_off = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(stack_seg);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(retry_cnt));
    mem_wr8(data_seg, (uint16_t)(dst_off - 0x54U), (uint8_t)(0x20U));
    retry_cnt = (uint16_t)((uint16_t)(retry_cnt) + 1U);
    goto L_000D;
L_0023:
    SET_LO(res_code, 0U);
    retry_cnt = (uint16_t)(0U);
L_002C:
    if ((int16_t)(retry_cnt) >= (int16_t)(0xEU)) goto L_0042;
    dst_off = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(stack_seg);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(retry_cnt));
    mem_wr8(data_seg, (uint16_t)(dst_off - 0x64U), (uint8_t)(0x20U));
    retry_cnt = (uint16_t)((uint16_t)(retry_cnt) + 1U);
    goto L_002C;
L_0042:
    SET_LO(byte_val, 0U);
    saved_val = (uint16_t)(0xFU);
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9847U, 0x25AU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9847U, 0x256U)));
    data_seg = (uint16_t)(mem_rd16(0x9847U, 0x258U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(7U);
    loop_idx = (uint16_t)(1U);
    tmp_word = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0x9847U, 0x25CU));
    data_seg = mem_rd16(0x9847U, (uint16_t)(0x25CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(1U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&match_flag);
    acc = dmm_dispatch_state_reset(mode_arg, acc, stack_seg);
    acc = (uint16_t)(work_word);
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    if ((uint16_t)(acc) <= (uint16_t)(5U)) goto L_00A1;
    goto L_0175;
L_00A1:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_0199;
        case 1U: goto L_018D;
        case 2U: goto L_0181;
        case 3U: goto L_0175;
        case 4U: goto L_00D5;
        case 5U: goto L_00B6;
        default: break;
    }
    /* cdq  */
    mem_wr16(data_seg, (uint16_t)(dst_off - 0x7EFFU), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off - 0x7EFFU))) + (uint16_t)(count)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1U))) + (uint16_t)(src_off)));
    /* aad 0 */
    SET_HI(hi_word, 0U);
L_00B6:
    entry_off = (uint16_t)(0xFU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&next_idx);
    acc = (uint16_t)((uint16_t)(uintptr_t)&match_flag);
    acc = dmm_log_exec_routine_init(acc, stack_seg, acc);
L_00CD:
    acc = (uint16_t)((uint16_t)(uintptr_t)&next_idx);
    hi_word = (uint16_t)(stack_seg);
    goto L_01A3;
L_00D5:
    retry_cnt = (uint16_t)(0U);
L_00DA:
    dst_off = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(stack_seg);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(retry_cnt));
    src_off = (uint16_t)(mem_rd16(0x9847U, 0x26AU)); /* " pass" */
    extra_seg = mem_rd16(0x9847U, (uint16_t)(0x26AU + 2U));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(retry_cnt));
    SET_LO(acc, mem_rd8(extra_seg, src_off));
    mem_wr8(data_seg, (uint16_t)(dst_off - 0x64U), (uint8_t)(LO_BYTE(acc)));
    if ((uint8_t)(LO_BYTE(acc)) == (uint8_t)(0U)) goto L_00F8;
    retry_cnt = (uint16_t)((uint16_t)(retry_cnt) + 1U);
    goto L_00DA;
L_00F8:
    dst_off = (uint16_t)(retry_cnt);
    retry_cnt = (uint16_t)((uint16_t)(retry_cnt) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(frame_bp));
    data_seg = (uint16_t)(stack_seg);
    mem_wr8(data_seg, (uint16_t)(dst_off - 0x64U), (uint8_t)(0x20U));
    dst_off = (uint16_t)(retry_cnt);
    retry_cnt = (uint16_t)((uint16_t)(retry_cnt) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(frame_bp));
    data_seg = (uint16_t)(stack_seg);
    mem_wr8(data_seg, (uint16_t)(dst_off - 0x64U), (uint8_t)(0x20U));
    if (1) goto L_013E;
    if ((uint16_t)(match_flag) == (uint16_t)(0U)) goto L_013E;
    acc = (uint16_t)(0x2A7U);
    acc = (uint16_t)(frame_bp);
    hi_word = (uint16_t)(stack_seg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(retry_cnt));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0x64U));
    acc = sprintf_a(acc, hi_word, acc, 0x9847U, match_flag);
    goto L_016D;
L_013E:
    if (0) goto L_016D;
    active_id = (uint16_t)(0U);
L_0149:
    dst_off = (uint16_t)(retry_cnt);
    retry_cnt = (uint16_t)((uint16_t)(retry_cnt) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(frame_bp));
    data_seg = (uint16_t)(stack_seg);
    src_off = (uint16_t)(active_id);
    active_id = (uint16_t)((uint16_t)(active_id) + 1U);
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(mem_rd16(0x9847U, 0x27EU)));
    extra_seg = (uint16_t)(mem_rd16(0x9847U, 0x280U));
    SET_LO(acc, mem_rd8(extra_seg, src_off));
    mem_wr8(data_seg, (uint16_t)(dst_off - 0x64U), (uint8_t)(LO_BYTE(acc)));
    if ((uint8_t)(LO_BYTE(acc)) != (uint8_t)(0U)) goto L_0149;
L_016D:
    entry_off = (uint16_t)(0xFU);
    goto L_00CD;
L_0175:
    acc = (uint16_t)(mem_rd16(0x9847U, 0x26EU));
    hi_word = (uint16_t)(mem_rd16(0x9847U, 0x270U));
    goto L_01A3;
L_0181:
    acc = (uint16_t)(mem_rd16(0x9847U, 0x272U));
    hi_word = (uint16_t)(mem_rd16(0x9847U, 0x274U));
    goto L_01A3;
L_018D:
    acc = (uint16_t)(mem_rd16(0x9847U, 0x276U));
    hi_word = (uint16_t)(mem_rd16(0x9847U, 0x278U));
    goto L_01A3;
L_0199:
    acc = (uint16_t)(mem_rd16(0x9847U, 0x27AU));
    hi_word = (uint16_t)(mem_rd16(0x9847U, 0x27CU));
L_01A3:
    bound_val = (uint16_t)(acc);
    delta_val = (uint16_t)(hi_word);
    retry_cnt = (uint16_t)(2U);
L_01AE:
    dst_off = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(stack_seg);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(retry_cnt));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x68U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x68U) + 2U));
    bound_val = (uint16_t)((uint16_t)(bound_val) + 1U);
    SET_LO(acc, mem_rd8(extra_seg, src_off));
    mem_wr8(data_seg, (uint16_t)(dst_off - 0x54U), (uint8_t)(LO_BYTE(acc)));
    if ((uint8_t)(LO_BYTE(acc)) == (uint8_t)(0U)) goto L_01CA;
    retry_cnt = (uint16_t)((uint16_t)(retry_cnt) + 1U);
    goto L_01AE;
L_01CA:
    dst_off = (uint16_t)(mem_rd16(0x9847U, 0x260U));
    data_seg = mem_rd16(0x9847U, (uint16_t)(0x260U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(3U)) goto L_023D;
    if ((uint16_t)(work_word) <= (uint16_t)(3U)) goto L_023D;
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9847U, 0x268U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9847U, 0x264U)));
    data_seg = (uint16_t)(mem_rd16(0x9847U, 0x266U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x17U))) == (uint8_t)(4U)) goto L_023D;
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9847U, 0x268U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9847U, 0x264U)));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x17U))) == (uint8_t)(0x35U)) goto L_023D;
    entry_off = (uint16_t)(0x27U);
    cur_val = (uint16_t)(2U);
L_0215:
    if ((int16_t)(retry_cnt) >= (int16_t)(0x11U)) goto L_022B;
    dst_off = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(stack_seg);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(retry_cnt));
    mem_wr8(data_seg, (uint16_t)(dst_off - 0x54U), (uint8_t)(0x20U));
    retry_cnt = (uint16_t)((uint16_t)(retry_cnt) + 1U);
    goto L_0215;
L_022B:
    acc = (uint16_t)((uint16_t)(uintptr_t)&field_off);
    acc = (uint16_t)((uint16_t)(uintptr_t)&match_flag);
    acc = dmm_log_dispatch_state_init(acc, stack_seg, acc, stack_seg);
L_023D:
    acc = (uint16_t)((uint16_t)(uintptr_t)&field_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = dtex_dispatch_state_sync(acc, stack_seg, acc, stack_seg);
    (void)base;
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    (void)entry_off;
    (void)entry_seg;
    (void)delta_val;
    return acc;
}

/**
 * @brief Diagnostic menu manager: Execute subsystem operation (close)
 * @address 9872:0000 (phys 0x98720, 96 bytes)
 */
uint16_t dmm_handle_operation_close(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9872U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    (void)cmd_arg;
    (void)chan_arg;

    cur_val = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x8U))) != (uint8_t)(0x32U)) goto L_001B;
    cur_val = (uint16_t)(2U);
    goto L_0029;
L_001B:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x8U))) != (uint8_t)(0x33U)) goto L_0029;
    cur_val = (uint16_t)(3U);
L_0029:
    acc = dmm_handle_operation_stop(mode_arg, flags_arg, idx_arg);
    acc = dmm_copy_text_field_reset(mode_arg, flags_arg, idx_arg, val_arg);
    (void)cur_val;
    return acc;
}

/**
 * @brief Diagnostic menu manager: Execute subsystem operation (start)
 * @address 9878:0000 (phys 0x98780, 91 bytes)
 */
uint16_t dmm_handle_operation_start(void)
{
    uint16_t acc = 0U;
    uint16_t cur_val = 0U;

    cur_val = (uint16_t)(0U);
L_000B:
    if ((int16_t)(cur_val) >= (int16_t)(5U)) goto L_0021;
    acc = dmm_exec_routine_setup(cur_val);
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_000B;
L_0021:
    acc = dmm_fru();
    acc = dmm_process_entry_setup();
    acc = dmm_test();
    acc = dmm_low_level();
    acc = dmm_diagnostic();
    cur_val = (uint16_t)(0U);
L_003F:
    if ((int16_t)(cur_val) >= (int16_t)(4U)) goto L_0055;
    acc = dmm_process_entry_config(cur_val);
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_003F;
L_0055:
    return acc;
}

/**
 * @brief Diagnostic menu manager: Copy/measure string field (reset)
 * @address 987E:0000 (phys 0x987E0, 214 bytes)
 */
uint16_t dmm_copy_text_field_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x987EU;
    uint16_t extra_seg = 0x987EU;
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

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x987EU, 0xD6U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    saved_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    entry_seg = (uint16_t)(acc);
    entry_seg = (uint16_t)((uint16_t)(entry_seg) + (uint16_t)(2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(1U);
    tmp_word = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0x987EU, 0xD8U));
    data_seg = mem_rd16(0x987EU, (uint16_t)(0xD8U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(2U);
    work_word = (uint16_t)(0U);
L_0047:
    dst_off = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(stack_seg);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(work_word));
    src_off = (uint16_t)(mem_rd16(0x987EU, 0xDCU));
    extra_seg = mem_rd16(0x987EU, (uint16_t)(0xDCU + 2U));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(work_word));
    SET_LO(acc, mem_rd8(extra_seg, src_off));
    mem_wr8(data_seg, (uint16_t)(dst_off - 0x22U), (uint8_t)(LO_BYTE(acc)));
    if ((uint8_t)(LO_BYTE(acc)) == (uint8_t)(0U)) goto L_0065;
    work_word = (uint16_t)((uint16_t)(work_word) + 1U);
    goto L_0047;
L_0065:
    acc = str_len(idx_arg, val_arg);
    src_off = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(src_off));
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(0x987EU, 0xE0U)); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    match_flag = (uint16_t)(acc);
    work_word = (uint16_t)(acc);
L_0088:
    dst_off = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(stack_seg);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(work_word));
    src_off = (uint16_t)(work_word);
    src_off = (uint16_t)((uint16_t)(src_off) - (uint16_t)(match_flag));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(idx_arg));
    extra_seg = (uint16_t)(val_arg);
    SET_LO(acc, mem_rd8(extra_seg, src_off));
    mem_wr8(data_seg, (uint16_t)(dst_off - 0x22U), (uint8_t)(LO_BYTE(acc)));
    if ((uint8_t)(LO_BYTE(acc)) == (uint8_t)(0U)) goto L_00AA;
    work_word = (uint16_t)((uint16_t)(work_word) + 1U);
    goto L_0088;
L_00AA:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(work_word);
    if ((int16_t)(acc) >= (int16_t)(mem_rd16(data_seg, dst_off))) goto L_00BE;
    dst_off = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(stack_seg);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(acc));
    mem_wr8(data_seg, (uint16_t)(dst_off - 0x22U), (uint8_t)(0x20U));
L_00BE:
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = dtex_dispatch_state_sync(acc, stack_seg, acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    (void)entry_off;
    return acc;
}

/**
 * @brief Diagnostic menu manager: Execute subsystem operation (stop)
 * @address 988D:0000 (phys 0x988D0, 127 bytes)
 */
uint16_t dmm_handle_operation_stop(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x988DU;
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

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x988DU, 0x80U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    saved_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    entry_seg = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    entry_off = (uint16_t)(acc);
    acc = (uint16_t)(idx_arg);
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0x988DU, 0x82U));
    data_seg = mem_rd16(0x988DU, (uint16_t)(0x82U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(2U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = dtex_dispatch_state_sync(acc, stack_seg, mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    dst_off = (uint16_t)(mem_rd16(0x988DU, 0x82U));
    data_seg = mem_rd16(0x988DU, (uint16_t)(0x82U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0079;
    entry_seg = (uint16_t)((uint16_t)(entry_seg) + 1U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = dtex_dispatch_state_sync(acc, stack_seg, mem_rd16(0x988DU, 0x86U), mem_rd16(0x988DU, 0x88U));
L_0079:
    (void)hi_word;
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    (void)entry_off;
    return acc;
}

/**
 * @brief Diagnostic menu manager: Execute extended subsystem routine (setup)
 * @address 9896:0000 (phys 0x98960, 218 bytes)
 */
uint16_t dmm_exec_routine_setup(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9896U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    uint16_t saved_val = 0U;

    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x11U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9896U, 0xDEU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x9896U, 0xDAU)));
    hi_word = (uint16_t)(mem_rd16(0x9896U, 0xDCU));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9896U, 0xE4U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x9896U, 0xE0U)));
    hi_word = (uint16_t)(mem_rd16(0x9896U, 0xE2U));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    acc = (uint16_t)(mode_arg);
    SET_LO(count, 4U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x9896U, 0xE6U)));
    hi_word = (uint16_t)(mem_rd16(0x9896U, 0xE8U));
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    if ((uint16_t)(mode_arg) != (uint16_t)(4U)) goto L_0074;
    dst_off = (uint16_t)(mem_rd16(0x9896U, 0xDAU));
    data_seg = mem_rd16(0x9896U, (uint16_t)(0xDAU + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0xDAU))) != (uint8_t)(0x33U)) goto L_0074;
    acc = (uint16_t)(mem_rd16(0x9896U, 0xEAU));
    hi_word = (uint16_t)(mem_rd16(0x9896U, 0xECU));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
L_0074:
    saved_val = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x8U))) == (uint8_t)(0x33U)) goto L_0088;
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x8U))) != (uint8_t)(0x32U)) goto L_008D;
L_0088:
    saved_val = (uint16_t)(2U);
L_008D:
    acc = dmm_handle_operation_stop(state_val, cur_val, loop_idx);
    if ((uint16_t)(mode_arg) != (uint16_t)(0U)) goto L_00BA;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x8U))) != (uint8_t)(0x33U)) goto L_00BA;
    acc = dmm_handle_operation_config();
    goto L_00D4;
L_00BA:
    acc = dmm_copy_text_field_reset(state_val, cur_val, loop_idx, tmp_word);
L_00D4:
    (void)entry_off;
    (void)entry_seg;
    (void)saved_val;
    return acc;
}

/**
 * @brief Diagnostic menu manager: Execute subsystem operation (update)
 * @address 98A5:0000 (phys 0x98A50, 89 bytes)
 */
uint16_t dmm_handle_operation_update(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x98A5U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t state_val = 0U;

    dst_off = (uint16_t)(mem_rd16(0x98A5U, 0x5AU));
    data_seg = mem_rd16(0x98A5U, (uint16_t)(0x5AU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_003E;
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    dst_off = (uint16_t)(mem_rd16(0x98A5U, 0x62U));
    data_seg = mem_rd16(0x98A5U, (uint16_t)(0x62U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x98A5U, 0x5EU));
    data_seg = mem_rd16(0x98A5U, (uint16_t)(0x5EU + 2U));
    acc = dfw_handle_operation_init(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_0053;
    acc = (uint16_t)(0x32U);
    goto L_004A;
L_003E:
    dst_off = (uint16_t)(mem_rd16(0x98A5U, 0x5AU));
    data_seg = mem_rd16(0x98A5U, (uint16_t)(0x5AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    acc = (uint16_t)(0x31U);
L_004A:
    acc = dtex_sched_set_param_word(acc);
L_0053:
    return acc;
}

/**
 * @brief Diagnostic menu manager: Execute extended subsystem routine (config)
 * @address 98AC:0000 (phys 0x98AC0, 493 bytes)
 */
uint16_t dmm_exec_routine_config(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x98ACU;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    uint16_t saved_val = 0U;
    uint16_t work_word = 0U;

    entry_off = (uint16_t)(1U);
    entry_seg = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0x98ACU, 0x1EEU));
    data_seg = mem_rd16(0x98ACU, (uint16_t)(0x1EEU + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0xBCU))) != (uint8_t)(0x32U)) goto L_0023;
    entry_seg = (uint16_t)(1U);
L_0023:
    saved_val = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0x98ACU, 0x1EEU));
    data_seg = mem_rd16(0x98ACU, (uint16_t)(0x1EEU + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0xB2U))) == (uint8_t)(0x33U)) goto L_0039;
    saved_val = (uint16_t)(1U);
L_0039:
    work_word = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0x98ACU, 0x1EEU));
    data_seg = mem_rd16(0x98ACU, (uint16_t)(0x1EEU + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0xC6U))) != (uint8_t)(0x33U)) goto L_004F;
    work_word = (uint16_t)(1U);
L_004F:
    dst_off = (uint16_t)(mem_rd16(0x98ACU, 0x1F2U));
    data_seg = mem_rd16(0x98ACU, (uint16_t)(0x1F2U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_005C;
    goto L_01E7;
L_005C:
    if ((uint16_t)(work_word) != (uint16_t)(0U)) goto L_0065;
    goto L_0173;
L_0065:
    dst_off = (uint16_t)(mem_rd16(0x98ACU, 0x1F6U));
    data_seg = mem_rd16(0x98ACU, (uint16_t)(0x1F6U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    loop_idx = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0x98ACU, 0x1FAU));
    data_seg = mem_rd16(0x98ACU, (uint16_t)(0x1FAU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    tmp_word = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0x98ACU, 0x1F6U));
    data_seg = mem_rd16(0x98ACU, (uint16_t)(0x1F6U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x98ACU, 0x1FAU));
    data_seg = mem_rd16(0x98ACU, (uint16_t)(0x1FAU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xFFFFU));
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    dst_off = (uint16_t)(mem_rd16(0x98ACU, 0x202U));
    data_seg = mem_rd16(0x98ACU, (uint16_t)(0x202U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x98ACU, 0x1FEU));
    data_seg = mem_rd16(0x98ACU, (uint16_t)(0x1FEU + 2U));
    acc = dfw_handle_operation_init(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), acc, stack_seg);
L_00A6:
    dst_off = (uint16_t)(mem_rd16(0x98ACU, 0x1F6U));
    data_seg = mem_rd16(0x98ACU, (uint16_t)(0x1F6U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) >= (uint16_t)(cur_val)) goto L_0130;
    dst_off = (uint16_t)(mem_rd16(0x98ACU, 0x1F2U));
    data_seg = mem_rd16(0x98ACU, (uint16_t)(0x1F2U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0130;
    dst_off = (uint16_t)(mem_rd16(0x98ACU, 0x1F6U));
    data_seg = mem_rd16(0x98ACU, (uint16_t)(0x1F6U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
    dst_off = (uint16_t)(mem_rd16(0x98ACU, 0x1FAU));
    data_seg = mem_rd16(0x98ACU, (uint16_t)(0x1FAU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x98ACU, 0x20AU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x98ACU, 0x206U)));
    data_seg = (uint16_t)(mem_rd16(0x98ACU, 0x208U));
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U))) <= (int16_t)(0U)) goto L_00A6;
    if ((uint16_t)(entry_seg) == (uint16_t)(0U)) goto L_00F8;
    dst_off = (uint16_t)(mem_rd16(0x98ACU, 0x1FAU));
    data_seg = mem_rd16(0x98ACU, (uint16_t)(0x1FAU + 2U));
    acc = dtex_sched_dispatch_state_setup(mem_rd16(data_seg, dst_off));
L_00F8:
    dst_off = (uint16_t)(mem_rd16(0x98ACU, 0x1F6U));
    data_seg = mem_rd16(0x98ACU, (uint16_t)(0x1F6U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x98ACU, 0x202U));
    data_seg = mem_rd16(0x98ACU, (uint16_t)(0x202U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x98ACU, 0x1FEU));
    data_seg = mem_rd16(0x98ACU, (uint16_t)(0x1FEU + 2U));
    acc = dtex_handle_operation_init(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off));
    entry_off = (uint16_t)(acc);
    if ((uint16_t)(entry_seg) == (uint16_t)(0U)) goto L_00A6;
    dst_off = (uint16_t)(mem_rd16(0x98ACU, 0x1FAU));
    data_seg = mem_rd16(0x98ACU, (uint16_t)(0x1FAU + 2U));
    acc = dmm_pass(mem_rd16(data_seg, dst_off));
    goto L_00A6;
L_0130:
    dst_off = (uint16_t)(mem_rd16(0x98ACU, 0x1F6U));
    data_seg = mem_rd16(0x98ACU, (uint16_t)(0x1F6U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(cur_val)) goto L_0141;
    entry_off = (uint16_t)(0U);
L_0141:
    dst_off = (uint16_t)(mem_rd16(0x98ACU, 0x1F2U));
    data_seg = mem_rd16(0x98ACU, (uint16_t)(0x1F2U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_01A8;
    if ((uint16_t)(saved_val) == (uint16_t)(0U)) goto L_01A8;
    dst_off = (uint16_t)(mem_rd16(0x98ACU, 0x1F6U));
    data_seg = mem_rd16(0x98ACU, (uint16_t)(0x1F6U + 2U));
    acc = (uint16_t)(loop_idx);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(0x98ACU, 0x1FAU));
    data_seg = mem_rd16(0x98ACU, (uint16_t)(0x1FAU + 2U));
    acc = (uint16_t)(tmp_word);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    if ((uint16_t)(entry_seg) == (uint16_t)(0U)) goto L_01A8;
    acc = dtex_sched_dispatch_state_setup(acc);
    goto L_01A5;
L_0173:
    dst_off = (uint16_t)(mem_rd16(0x98ACU, 0x1F6U));
    data_seg = mem_rd16(0x98ACU, (uint16_t)(0x1F6U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x98ACU, 0x202U));
    data_seg = mem_rd16(0x98ACU, (uint16_t)(0x202U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x98ACU, 0x1FEU));
    data_seg = mem_rd16(0x98ACU, (uint16_t)(0x1FEU + 2U));
    acc = dtex_handle_operation_init(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off));
    entry_off = (uint16_t)(acc);
    if ((uint16_t)(entry_seg) == (uint16_t)(0U)) goto L_01A8;
    dst_off = (uint16_t)(mem_rd16(0x98ACU, 0x1FAU));
    data_seg = mem_rd16(0x98ACU, (uint16_t)(0x1FAU + 2U));
    acc = dmm_pass(mem_rd16(data_seg, dst_off));
L_01A5:
L_01A8:
    dst_off = (uint16_t)(mem_rd16(0x98ACU, 0x20CU));
    data_seg = mem_rd16(0x98ACU, (uint16_t)(0x20CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) >= (uint16_t)(0xFFFFU)) goto L_01BC;
    if ((uint16_t)(entry_off) == (uint16_t)(0U)) goto L_01BC;
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
L_01BC:
    if ((uint16_t)(saved_val) == (uint16_t)(0U)) goto L_01D6;
    dst_off = (uint16_t)(mem_rd16(0x98ACU, 0x1F2U));
    data_seg = mem_rd16(0x98ACU, (uint16_t)(0x1F2U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_01CF;
    goto L_004F;
L_01CF:
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    goto L_004F;
L_01D6:
    if ((uint16_t)(entry_seg) != (uint16_t)(0U)) goto L_01DF;
    goto L_004F;
L_01DF:
    acc = dmm_handle_operation_config();
    goto L_004F;
L_01E7:
    (void)hi_word;
    return acc;
}

/**
 * @brief Diagnostic menu manager: Execute extended subsystem routine (open)
 * @address 98CD:0000 (phys 0x98CD0, 472 bytes)
 */
uint16_t dmm_exec_routine_open(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x98CDU;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    uint16_t saved_val = 0U;
    uint16_t work_word = 0U;

    entry_off = (uint16_t)(1U);
    entry_seg = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0x98CDU, 0x1D8U));
    data_seg = mem_rd16(0x98CDU, (uint16_t)(0x1D8U + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0xBCU))) != (uint8_t)(0x32U)) goto L_0023;
    entry_seg = (uint16_t)(1U);
L_0023:
    saved_val = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0x98CDU, 0x1D8U));
    data_seg = mem_rd16(0x98CDU, (uint16_t)(0x1D8U + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0xB2U))) == (uint8_t)(0x33U)) goto L_0039;
    saved_val = (uint16_t)(1U);
L_0039:
    work_word = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0x98CDU, 0x1D8U));
    data_seg = mem_rd16(0x98CDU, (uint16_t)(0x1D8U + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0xC6U))) != (uint8_t)(0x33U)) goto L_004F;
    work_word = (uint16_t)(1U);
L_004F:
    dst_off = (uint16_t)(mem_rd16(0x98CDU, 0x1DCU));
    data_seg = mem_rd16(0x98CDU, (uint16_t)(0x1DCU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_005C;
    goto L_01D2;
L_005C:
    if ((uint16_t)(work_word) != (uint16_t)(0U)) goto L_0065;
    goto L_0165;
L_0065:
    dst_off = (uint16_t)(mem_rd16(0x98CDU, 0x1E0U));
    data_seg = mem_rd16(0x98CDU, (uint16_t)(0x1E0U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    tmp_word = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0x98CDU, 0x1E4U));
    data_seg = mem_rd16(0x98CDU, (uint16_t)(0x1E4U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    loop_idx = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0x98CDU, 0x1E0U));
    data_seg = mem_rd16(0x98CDU, (uint16_t)(0x1E0U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x98CDU, 0x1E4U));
    data_seg = mem_rd16(0x98CDU, (uint16_t)(0x1E4U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xFFFFU));
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    dst_off = (uint16_t)(mem_rd16(0x98CDU, 0x1E8U));
    data_seg = mem_rd16(0x98CDU, (uint16_t)(0x1E8U + 2U));
    acc = dfw_process_entry_init(mem_rd16(data_seg, dst_off), acc, stack_seg);
L_009F:
    dst_off = (uint16_t)(mem_rd16(0x98CDU, 0x1E0U));
    data_seg = mem_rd16(0x98CDU, (uint16_t)(0x1E0U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) >= (uint16_t)(cur_val)) goto L_0122;
    dst_off = (uint16_t)(mem_rd16(0x98CDU, 0x1DCU));
    data_seg = mem_rd16(0x98CDU, (uint16_t)(0x1DCU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0122;
    dst_off = (uint16_t)(mem_rd16(0x98CDU, 0x1E0U));
    data_seg = mem_rd16(0x98CDU, (uint16_t)(0x1E0U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
    dst_off = (uint16_t)(mem_rd16(0x98CDU, 0x1E4U));
    data_seg = mem_rd16(0x98CDU, (uint16_t)(0x1E4U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x98CDU, 0x1F0U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x98CDU, 0x1ECU)));
    data_seg = (uint16_t)(mem_rd16(0x98CDU, 0x1EEU));
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U))) <= (int16_t)(0U)) goto L_009F;
    if ((uint16_t)(entry_seg) == (uint16_t)(0U)) goto L_00F1;
    dst_off = (uint16_t)(mem_rd16(0x98CDU, 0x1E4U));
    data_seg = mem_rd16(0x98CDU, (uint16_t)(0x1E4U + 2U));
    acc = dtex_sched_dispatch_state_setup(mem_rd16(data_seg, dst_off));
L_00F1:
    dst_off = (uint16_t)(mem_rd16(0x98CDU, 0x1E0U));
    data_seg = mem_rd16(0x98CDU, (uint16_t)(0x1E0U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x98CDU, 0x1E8U));
    data_seg = mem_rd16(0x98CDU, (uint16_t)(0x1E8U + 2U));
    acc = dtex_handle_operation_reset(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off));
    entry_off = (uint16_t)(acc);
    if ((uint16_t)(entry_seg) == (uint16_t)(0U)) goto L_009F;
    dst_off = (uint16_t)(mem_rd16(0x98CDU, 0x1E4U));
    data_seg = mem_rd16(0x98CDU, (uint16_t)(0x1E4U + 2U));
    acc = dmm_pass(mem_rd16(data_seg, dst_off));
    goto L_009F;
L_0122:
    dst_off = (uint16_t)(mem_rd16(0x98CDU, 0x1E0U));
    data_seg = mem_rd16(0x98CDU, (uint16_t)(0x1E0U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(cur_val)) goto L_0133;
    entry_off = (uint16_t)(0U);
L_0133:
    dst_off = (uint16_t)(mem_rd16(0x98CDU, 0x1DCU));
    data_seg = mem_rd16(0x98CDU, (uint16_t)(0x1DCU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0193;
    if ((uint16_t)(saved_val) == (uint16_t)(0U)) goto L_0193;
    dst_off = (uint16_t)(mem_rd16(0x98CDU, 0x1E0U));
    data_seg = mem_rd16(0x98CDU, (uint16_t)(0x1E0U + 2U));
    acc = (uint16_t)(tmp_word);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(0x98CDU, 0x1E4U));
    data_seg = mem_rd16(0x98CDU, (uint16_t)(0x1E4U + 2U));
    acc = (uint16_t)(loop_idx);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    if ((uint16_t)(entry_seg) == (uint16_t)(0U)) goto L_0193;
    acc = dtex_sched_dispatch_state_setup(acc);
    goto L_0190;
L_0165:
    dst_off = (uint16_t)(mem_rd16(0x98CDU, 0x1E0U));
    data_seg = mem_rd16(0x98CDU, (uint16_t)(0x1E0U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x98CDU, 0x1E8U));
    data_seg = mem_rd16(0x98CDU, (uint16_t)(0x1E8U + 2U));
    acc = dtex_handle_operation_reset(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off));
    entry_off = (uint16_t)(acc);
    if ((uint16_t)(entry_seg) == (uint16_t)(0U)) goto L_0193;
    dst_off = (uint16_t)(mem_rd16(0x98CDU, 0x1E4U));
    data_seg = mem_rd16(0x98CDU, (uint16_t)(0x1E4U + 2U));
    acc = dmm_pass(mem_rd16(data_seg, dst_off));
L_0190:
L_0193:
    dst_off = (uint16_t)(mem_rd16(0x98CDU, 0x1F2U));
    data_seg = mem_rd16(0x98CDU, (uint16_t)(0x1F2U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) >= (uint16_t)(0xFFFFU)) goto L_01A7;
    if ((uint16_t)(entry_off) == (uint16_t)(0U)) goto L_01A7;
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
L_01A7:
    if ((uint16_t)(saved_val) == (uint16_t)(0U)) goto L_01C1;
    dst_off = (uint16_t)(mem_rd16(0x98CDU, 0x1DCU));
    data_seg = mem_rd16(0x98CDU, (uint16_t)(0x1DCU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_01BA;
    goto L_004F;
L_01BA:
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    goto L_004F;
L_01C1:
    if ((uint16_t)(entry_seg) != (uint16_t)(0U)) goto L_01CA;
    goto L_004F;
L_01CA:
    acc = dmm_handle_operation_config();
    goto L_004F;
L_01D2:
    (void)hi_word;
    return acc;
}

/**
 * @brief Diagnostic menu manager: Execute extended subsystem routine (close)
 * @address 98ED:0000 (phys 0x98ED0, 778 bytes)
 */
uint16_t dmm_exec_routine_close(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x98EDU;
    uint16_t extra_seg = 0x98EDU;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    uint16_t saved_val = 0U;
    uint16_t work_word = 0U;

    entry_seg = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0x98EDU, 0x30AU));
    data_seg = mem_rd16(0x98EDU, (uint16_t)(0x30AU + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0xBCU))) != (uint8_t)(0x32U)) goto L_001E;
    entry_seg = (uint16_t)(1U);
L_001E:
    saved_val = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0x98EDU, 0x30AU));
    data_seg = mem_rd16(0x98EDU, (uint16_t)(0x30AU + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0xB2U))) == (uint8_t)(0x33U)) goto L_0034;
    saved_val = (uint16_t)(1U);
L_0034:
    work_word = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0x98EDU, 0x30AU));
    data_seg = mem_rd16(0x98EDU, (uint16_t)(0x30AU + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0xC6U))) != (uint8_t)(0x33U)) goto L_004A;
    work_word = (uint16_t)(1U);
L_004A:
    if ((uint16_t)(saved_val) == (uint16_t)(0U)) goto L_0053;
    goto L_00EF;
L_0053:
    if ((uint16_t)(entry_seg) == (uint16_t)(0U)) goto L_005C;
    goto L_00EF;
L_005C:
    if ((uint16_t)(work_word) == (uint16_t)(0U)) goto L_0065;
    goto L_00EF;
L_0065:
    src_off = (uint16_t)(mem_rd16(0x98EDU, 0x30EU));
    extra_seg = mem_rd16(0x98EDU, (uint16_t)(0x30EU + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x98EDU, 0x316U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x98EDU, 0x312U)));
    data_seg = (uint16_t)(mem_rd16(0x98EDU, 0x314U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x17U))) == (uint8_t)(0x34U)) goto L_00EF;
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x98EDU, 0x316U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x98EDU, 0x312U)));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x8U))) != (uint8_t)(0x20U)) goto L_00EF;
    dst_off = (uint16_t)(mem_rd16(0x98EDU, 0x30AU));
    data_seg = mem_rd16(0x98EDU, (uint16_t)(0x30AU + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0xD0U))) != (uint8_t)(0x33U)) goto L_00CC;
    dst_off = (uint16_t)(mem_rd16(0x98EDU, 0x324U));
    data_seg = mem_rd16(0x98EDU, (uint16_t)(0x324U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x98EDU, 0x320U));
    data_seg = mem_rd16(0x98EDU, (uint16_t)(0x320U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x98EDU, 0x31CU));
    data_seg = mem_rd16(0x98EDU, (uint16_t)(0x31CU + 2U));
    dst_off = (uint16_t)(mem_rd16(0x98EDU, 0x318U));
    data_seg = mem_rd16(0x98EDU, (uint16_t)(0x318U + 2U));
    acc = dtex_exec_routine_reset(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off));
L_00C6:
    goto L_0304;
L_00CC:
    dst_off = (uint16_t)(mem_rd16(0x98EDU, 0x324U));
    data_seg = mem_rd16(0x98EDU, (uint16_t)(0x324U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x98EDU, 0x320U));
    data_seg = mem_rd16(0x98EDU, (uint16_t)(0x320U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x98EDU, 0x31CU));
    data_seg = mem_rd16(0x98EDU, (uint16_t)(0x31CU + 2U));
    dst_off = (uint16_t)(mem_rd16(0x98EDU, 0x318U));
    data_seg = mem_rd16(0x98EDU, (uint16_t)(0x318U + 2U));
    acc = dtex_exec_routine_setup(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off));
    goto L_00C6;
L_00EF:
    entry_off = (uint16_t)(1U);
L_00F4:
    dst_off = (uint16_t)(mem_rd16(0x98EDU, 0x328U));
    data_seg = mem_rd16(0x98EDU, (uint16_t)(0x328U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_0101;
    goto L_0304;
L_0101:
    if ((uint16_t)(work_word) != (uint16_t)(0U)) goto L_010A;
    goto L_0262;
L_010A:
    dst_off = (uint16_t)(mem_rd16(0x98EDU, 0x324U));
    data_seg = mem_rd16(0x98EDU, (uint16_t)(0x324U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    tmp_word = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0x98EDU, 0x30EU));
    data_seg = mem_rd16(0x98EDU, (uint16_t)(0x30EU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    loop_idx = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0x98EDU, 0x324U));
    data_seg = mem_rd16(0x98EDU, (uint16_t)(0x324U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x98EDU, 0x30EU));
    data_seg = mem_rd16(0x98EDU, (uint16_t)(0x30EU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xFFFFU));
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    dst_off = (uint16_t)(mem_rd16(0x98EDU, 0x320U));
    data_seg = mem_rd16(0x98EDU, (uint16_t)(0x320U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x98EDU, 0x31CU));
    data_seg = mem_rd16(0x98EDU, (uint16_t)(0x31CU + 2U));
    dst_off = (uint16_t)(mem_rd16(0x98EDU, 0x318U));
    data_seg = mem_rd16(0x98EDU, (uint16_t)(0x318U + 2U));
    acc = dfw_handle_operation(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), acc, stack_seg);
L_0152:
    dst_off = (uint16_t)(mem_rd16(0x98EDU, 0x324U));
    data_seg = mem_rd16(0x98EDU, (uint16_t)(0x324U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) < (uint16_t)(cur_val)) goto L_0161;
    goto L_0219;
L_0161:
    dst_off = (uint16_t)(mem_rd16(0x98EDU, 0x328U));
    data_seg = mem_rd16(0x98EDU, (uint16_t)(0x328U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_016E;
    goto L_0219;
L_016E:
    dst_off = (uint16_t)(mem_rd16(0x98EDU, 0x324U));
    data_seg = mem_rd16(0x98EDU, (uint16_t)(0x324U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
    dst_off = (uint16_t)(mem_rd16(0x98EDU, 0x30EU));
    data_seg = mem_rd16(0x98EDU, (uint16_t)(0x30EU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
    src_off = (uint16_t)(mem_rd16(0x98EDU, 0x30EU));
    extra_seg = mem_rd16(0x98EDU, (uint16_t)(0x30EU + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x98EDU, 0x316U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x98EDU, 0x312U)));
    data_seg = (uint16_t)(mem_rd16(0x98EDU, 0x314U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x17U))) == (uint8_t)(4U)) goto L_0152;
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x98EDU, 0x316U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x98EDU, 0x312U)));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x17U))) == (uint8_t)(2U)) goto L_0152;
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x98EDU, 0x316U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x98EDU, 0x312U)));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x17U))) == (uint8_t)(0x35U)) goto L_0152;
    if ((uint16_t)(entry_seg) == (uint16_t)(0U)) goto L_01DA;
    dst_off = (uint16_t)(mem_rd16(0x98EDU, 0x30EU));
    data_seg = mem_rd16(0x98EDU, (uint16_t)(0x30EU + 2U));
    acc = dtex_sched_dispatch_state_setup(mem_rd16(data_seg, dst_off));
L_01DA:
    dst_off = (uint16_t)(mem_rd16(0x98EDU, 0x324U));
    data_seg = mem_rd16(0x98EDU, (uint16_t)(0x324U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x98EDU, 0x320U));
    data_seg = mem_rd16(0x98EDU, (uint16_t)(0x320U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x98EDU, 0x31CU));
    data_seg = mem_rd16(0x98EDU, (uint16_t)(0x31CU + 2U));
    dst_off = (uint16_t)(mem_rd16(0x98EDU, 0x318U));
    data_seg = mem_rd16(0x98EDU, (uint16_t)(0x318U + 2U));
    acc = dtex_dtex_execurou_expected(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off));
    if ((uint16_t)(entry_seg) != (uint16_t)(0U)) goto L_0207;
    goto L_0152;
L_0207:
    dst_off = (uint16_t)(mem_rd16(0x98EDU, 0x30EU));
    data_seg = mem_rd16(0x98EDU, (uint16_t)(0x30EU + 2U));
    acc = dmm_pass(mem_rd16(data_seg, dst_off));
    goto L_0152;
L_0219:
    dst_off = (uint16_t)(mem_rd16(0x98EDU, 0x324U));
    data_seg = mem_rd16(0x98EDU, (uint16_t)(0x324U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(cur_val)) goto L_022A;
    entry_off = (uint16_t)(0U);
L_022A:
    dst_off = (uint16_t)(mem_rd16(0x98EDU, 0x328U));
    data_seg = mem_rd16(0x98EDU, (uint16_t)(0x328U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_0237;
    goto L_02C5;
L_0237:
    if ((uint16_t)(saved_val) != (uint16_t)(0U)) goto L_0240;
    goto L_02C5;
L_0240:
    dst_off = (uint16_t)(mem_rd16(0x98EDU, 0x324U));
    data_seg = mem_rd16(0x98EDU, (uint16_t)(0x324U + 2U));
    acc = (uint16_t)(tmp_word);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(0x98EDU, 0x30EU));
    data_seg = mem_rd16(0x98EDU, (uint16_t)(0x30EU + 2U));
    acc = (uint16_t)(loop_idx);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    if ((uint16_t)(entry_seg) == (uint16_t)(0U)) goto L_02C5;
    acc = dtex_sched_dispatch_state_setup(acc);
    goto L_02C2;
L_0262:
    dst_off = (uint16_t)(mem_rd16(0x98EDU, 0x324U));
    data_seg = mem_rd16(0x98EDU, (uint16_t)(0x324U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x98EDU, 0x320U));
    data_seg = mem_rd16(0x98EDU, (uint16_t)(0x320U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x98EDU, 0x31CU));
    data_seg = mem_rd16(0x98EDU, (uint16_t)(0x31CU + 2U));
    dst_off = (uint16_t)(mem_rd16(0x98EDU, 0x318U));
    data_seg = mem_rd16(0x98EDU, (uint16_t)(0x318U + 2U));
    acc = dtex_dtex_execurou_expected(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off));
    src_off = (uint16_t)(mem_rd16(0x98EDU, 0x30EU));
    extra_seg = mem_rd16(0x98EDU, (uint16_t)(0x30EU + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x98EDU, 0x316U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x98EDU, 0x312U)));
    data_seg = (uint16_t)(mem_rd16(0x98EDU, 0x314U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x17U))) != (uint8_t)(0x35U)) goto L_02B0;
    acc = (uint16_t)(3U);
    acc = dtex_sched_off(acc);
    goto L_02C2;
L_02B0:
    if ((uint16_t)(entry_seg) == (uint16_t)(0U)) goto L_02C5;
    dst_off = (uint16_t)(mem_rd16(0x98EDU, 0x30EU));
    data_seg = mem_rd16(0x98EDU, (uint16_t)(0x30EU + 2U));
    acc = dmm_pass(mem_rd16(data_seg, dst_off));
L_02C2:
L_02C5:
    dst_off = (uint16_t)(mem_rd16(0x98EDU, 0x32CU));
    data_seg = mem_rd16(0x98EDU, (uint16_t)(0x32CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) >= (uint16_t)(0xFFFFU)) goto L_02D9;
    if ((uint16_t)(entry_off) == (uint16_t)(0U)) goto L_02D9;
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
L_02D9:
    if ((uint16_t)(saved_val) == (uint16_t)(0U)) goto L_02F3;
    dst_off = (uint16_t)(mem_rd16(0x98EDU, 0x328U));
    data_seg = mem_rd16(0x98EDU, (uint16_t)(0x328U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_02EC;
    goto L_00F4;
L_02EC:
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    goto L_00F4;
L_02F3:
    if ((uint16_t)(entry_seg) != (uint16_t)(0U)) goto L_02FC;
    goto L_00F4;
L_02FC:
    acc = dmm_handle_operation_config();
    goto L_00F4;
L_0304:
    (void)hi_word;
    return acc;
}

/**
 * @brief Diagnostic error log: Execute extended subsystem routine
 * @address 9920:0000 (phys 0x99200, 436 bytes)
 */
uint16_t dmm_log_exec_routine(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9920U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;

    tmp_word = (uint16_t)(1U);
    loop_idx = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0x9920U, 0x1B4U));
    data_seg = mem_rd16(0x9920U, (uint16_t)(0x1B4U + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0xBCU))) != (uint8_t)(0x32U)) goto L_0023;
    loop_idx = (uint16_t)(1U);
L_0023:
    entry_off = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0x9920U, 0x1B4U));
    data_seg = mem_rd16(0x9920U, (uint16_t)(0x1B4U + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0xB2U))) == (uint8_t)(0x33U)) goto L_0039;
    entry_off = (uint16_t)(1U);
L_0039:
    entry_seg = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0x9920U, 0x1B4U));
    data_seg = mem_rd16(0x9920U, (uint16_t)(0x1B4U + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0xC6U))) != (uint8_t)(0x33U)) goto L_004F;
    entry_seg = (uint16_t)(1U);
L_004F:
    dst_off = (uint16_t)(mem_rd16(0x9920U, 0x1B8U));
    data_seg = mem_rd16(0x9920U, (uint16_t)(0x1B8U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_005C;
    goto L_01AE;
L_005C:
    if ((uint16_t)(entry_seg) != (uint16_t)(0U)) goto L_0065;
    goto L_0148;
L_0065:
    dst_off = (uint16_t)(mem_rd16(0x9920U, 0x1BCU));
    data_seg = mem_rd16(0x9920U, (uint16_t)(0x1BCU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    cur_val = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0x9920U, 0x1C0U));
    data_seg = mem_rd16(0x9920U, (uint16_t)(0x1C0U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    state_val = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0x9920U, 0x1BCU));
    data_seg = mem_rd16(0x9920U, (uint16_t)(0x1BCU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x9920U, 0x1C0U));
    data_seg = mem_rd16(0x9920U, (uint16_t)(0x1C0U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xFFFFU));
L_008B:
    dst_off = (uint16_t)(mem_rd16(0x9920U, 0x1BCU));
    data_seg = mem_rd16(0x9920U, (uint16_t)(0x1BCU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((int16_t)(acc) >= (int16_t)(8U)) goto L_0105;
    dst_off = (uint16_t)(mem_rd16(0x9920U, 0x1B8U));
    data_seg = mem_rd16(0x9920U, (uint16_t)(0x1B8U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0105;
    dst_off = (uint16_t)(mem_rd16(0x9920U, 0x1BCU));
    data_seg = mem_rd16(0x9920U, (uint16_t)(0x1BCU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
    dst_off = (uint16_t)(mem_rd16(0x9920U, 0x1C0U));
    data_seg = mem_rd16(0x9920U, (uint16_t)(0x1C0U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9920U, 0x1C8U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9920U, 0x1C4U)));
    data_seg = (uint16_t)(mem_rd16(0x9920U, 0x1C6U));
    if ((int16_t)(mem_rd16(data_seg, dst_off)) <= (int16_t)(0U)) goto L_008B;
    if ((uint16_t)(loop_idx) == (uint16_t)(0U)) goto L_00DC;
    dst_off = (uint16_t)(mem_rd16(0x9920U, 0x1C0U));
    data_seg = mem_rd16(0x9920U, (uint16_t)(0x1C0U + 2U));
    acc = dtex_sched_dispatch_state_setup(mem_rd16(data_seg, dst_off));
L_00DC:
    dst_off = (uint16_t)(mem_rd16(0x9920U, 0x1BCU));
    data_seg = mem_rd16(0x9920U, (uint16_t)(0x1BCU + 2U));
    acc = dtex_handle_operation_setup(mem_rd16(data_seg, dst_off));
    tmp_word = (uint16_t)(acc);
    if ((uint16_t)(loop_idx) == (uint16_t)(0U)) goto L_008B;
    dst_off = (uint16_t)(mem_rd16(0x9920U, 0x1C0U));
    data_seg = mem_rd16(0x9920U, (uint16_t)(0x1C0U + 2U));
    acc = dmm_pass(mem_rd16(data_seg, dst_off));
    goto L_008B;
L_0105:
    dst_off = (uint16_t)(mem_rd16(0x9920U, 0x1BCU));
    data_seg = mem_rd16(0x9920U, (uint16_t)(0x1BCU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(8U)) goto L_0116;
    tmp_word = (uint16_t)(0U);
L_0116:
    dst_off = (uint16_t)(mem_rd16(0x9920U, 0x1B8U));
    data_seg = mem_rd16(0x9920U, (uint16_t)(0x1B8U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_016F;
    if ((uint16_t)(entry_off) == (uint16_t)(0U)) goto L_016F;
    dst_off = (uint16_t)(mem_rd16(0x9920U, 0x1BCU));
    data_seg = mem_rd16(0x9920U, (uint16_t)(0x1BCU + 2U));
    acc = (uint16_t)(cur_val);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(0x9920U, 0x1C0U));
    data_seg = mem_rd16(0x9920U, (uint16_t)(0x1C0U + 2U));
    acc = (uint16_t)(state_val);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    if ((uint16_t)(loop_idx) == (uint16_t)(0U)) goto L_016F;
    acc = dtex_sched_dispatch_state_setup(acc);
    goto L_016C;
L_0148:
    dst_off = (uint16_t)(mem_rd16(0x9920U, 0x1BCU));
    data_seg = mem_rd16(0x9920U, (uint16_t)(0x1BCU + 2U));
    acc = dtex_handle_operation_setup(mem_rd16(data_seg, dst_off));
    tmp_word = (uint16_t)(acc);
    if ((uint16_t)(loop_idx) == (uint16_t)(0U)) goto L_016F;
    dst_off = (uint16_t)(mem_rd16(0x9920U, 0x1C0U));
    data_seg = mem_rd16(0x9920U, (uint16_t)(0x1C0U + 2U));
    acc = dmm_pass(mem_rd16(data_seg, dst_off));
L_016C:
L_016F:
    dst_off = (uint16_t)(mem_rd16(0x9920U, 0x1CAU));
    data_seg = mem_rd16(0x9920U, (uint16_t)(0x1CAU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) >= (uint16_t)(0xFFFFU)) goto L_0183;
    if ((uint16_t)(tmp_word) == (uint16_t)(0U)) goto L_0183;
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
L_0183:
    if ((uint16_t)(entry_off) == (uint16_t)(0U)) goto L_019D;
    dst_off = (uint16_t)(mem_rd16(0x9920U, 0x1B8U));
    data_seg = mem_rd16(0x9920U, (uint16_t)(0x1B8U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_0196;
    goto L_004F;
L_0196:
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    goto L_004F;
L_019D:
    if ((uint16_t)(loop_idx) != (uint16_t)(0U)) goto L_01A6;
    goto L_004F;
L_01A6:
    acc = dmm_handle_operation_config();
    goto L_004F;
L_01AE:
    (void)hi_word;
    return acc;
}

/**
 * @brief Diagnostic error log: Dispatch operation via switch jump table
 * @address 993D:0000 (phys 0x993D0, 243 bytes)
 */
uint16_t dmm_log_dispatch_state(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x993DU;
    uint16_t extra_seg = 0x993DU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    (void)cmd_arg;
    (void)chan_arg;

    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = dfw_handle_operation(mode_arg, flags_arg, idx_arg, acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x12U) + 2U));
    acc = (uint16_t)(mode_arg);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(acc));
    acc = (uint16_t)(flags_arg);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x6U), (uint16_t)(acc));
    acc = (uint16_t)(idx_arg);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x8U), (uint16_t)(acc));
    acc = (uint16_t)(val_arg);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xAU), (uint16_t)(acc));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x16U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x16U) + 2U));
    SET_LO(acc, mem_rd8(extra_seg, src_off));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x18U), (uint8_t)(LO_BYTE(acc)));
    SET_LO(acc, LO_BYTE(cur_val));
    /* cwde  */
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    if ((uint16_t)(acc) <= (uint16_t)(6U)) goto L_004F;
    goto L_00ED;
L_004F:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 1U: goto L_0083;
        case 2U: goto L_0083;
        case 4U: goto L_0083;
        case 5U: goto L_00BB;
        case 6U: goto L_00D2;
        default: break;
    }
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off - 0x7D00U), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off - 0x7D00U))) + (uint8_t)(LO_BYTE(acc))));
    mem_wr8(stack_seg, frame_bp, (uint8_t)((uint8_t)(mem_rd8(stack_seg, frame_bp)) + (uint8_t)(HI_BYTE(acc))));
    mem_wr16(data_seg, (uint16_t)(base + src_off), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off))) + (uint16_t)(0U)));
    SET_LO(hi_word, (uint8_t)(LO_BYTE(hi_word)) + (uint8_t)(LO_BYTE(hi_word)));
    SET_HI(acc, (uint8_t)(HI_BYTE(acc)) + (uint8_t)(LO_BYTE(acc)));
    if ((uint8_t)(HI_BYTE(acc)) == 0U) return acc;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x12U) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x3U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(acc));
L_0073:
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x7U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x10U), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0xBU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x14U), (uint16_t)(acc));
    goto L_00ED;
L_0083:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x16U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x16U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x3U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x5U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x12U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x16U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x16U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x7U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x9U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x12U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x10U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x12U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x16U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x16U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xBU)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xDU)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x12U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x14U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)(hi_word));
    goto L_00ED;
L_00BB:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x16U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x16U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x3U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x5U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x12U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(hi_word));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x16U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x16U) + 2U));
    goto L_0073;
L_00D2:
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x16U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x16U) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x12U) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x3U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(acc));
    SET_LO(acc, mem_rd8(extra_seg, (uint16_t)(src_off + 0x7U)));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x10U), (uint8_t)(LO_BYTE(acc)));
    SET_LO(acc, mem_rd8(extra_seg, (uint16_t)(src_off + 0xBU)));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x14U), (uint8_t)(LO_BYTE(acc)));
L_00ED:
    return acc;
}

/**
 * @brief Diagnostic error log: Dispatch operation via switch jump table (init)
 * @address 994D:0000 (phys 0x994D0, 543 bytes)
 * @strings "%04x", "%02x", "%08X"
 */
uint16_t dmm_log_dispatch_state_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x994DU;
    uint16_t extra_seg = 0x994DU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = dfw_handle_operation(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)), acc, stack_seg);
    SET_LO(acc, LO_BYTE(cur_val));
    /* cwde  */
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    if ((uint16_t)(acc) <= (uint16_t)(6U)) goto L_002E;
    goto L_020E;
L_002E:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_00A5;
        case 1U: goto L_00F5;
        case 2U: goto L_01BE;
        case 3U: goto L_00A5;
        case 4U: goto L_00F5;
        case 5U: goto L_016E;
        default: break;
    }
    mem_copy16(extra_seg, dst_off, data_seg, src_off, 1U);
    SET_HI(count, (uint8_t)(HI_BYTE(count)) + (uint8_t)(HI_BYTE(hi_word)));
    SET_LO(tmp_word, (uint8_t)(LO_BYTE(tmp_word)) + (uint8_t)(HI_BYTE(base)));
    SET_HI(count, (uint8_t)(HI_BYTE(count)) + (uint8_t)(HI_BYTE(hi_word)));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + 0x1U), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + 0x1U))) + (uint8_t)(HI_BYTE(count))));
    frame_bp = (uint16_t)((uint16_t)(frame_bp) + 1U);
    SET_HI(count, (uint8_t)(HI_BYTE(count)) + (uint8_t)(LO_BYTE(acc)));
    if ((int8_t)(HI_BYTE(count)) <= (int8_t)(0U)) return acc;
    acc = (uint16_t)(0x220U);
    acc = (uint16_t)(idx_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(4U));
    acc = sprintf_a(acc, val_arg, acc, 0x994DU, mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x10U)));
    SET_HI(acc, 0U);
    acc = (uint16_t)(0x225U);
    acc = (uint16_t)(idx_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xEU));
    acc = sprintf_a(acc, val_arg, acc, 0x994DU, acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x14U)));
    SET_HI(acc, 0U);
    acc = (uint16_t)(0x22AU);
    acc = (uint16_t)(idx_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x16U));
L_0099:
    acc = sprintf_a(acc, val_arg, acc, 0x994DU, acc);
    goto L_020E;
L_00A5:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(0x22FU);
    acc = (uint16_t)(idx_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(4U));
    acc = sprintf_a(acc, val_arg, acc, 0x994DU, mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(0x234U);
    acc = (uint16_t)(idx_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xCU));
    acc = sprintf_a(acc, val_arg, acc, 0x994DU, mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(0x239U);
L_00E9:
    acc = (uint16_t)(idx_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x14U));
    goto L_0099;
L_00F5:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(0x23EU);
    acc = sprintf_a(idx_arg, val_arg, acc, 0x994DU, mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)), mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(0x243U);
    acc = (uint16_t)(idx_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(8U));
    acc = sprintf_a(acc, val_arg, acc, 0x994DU, mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x12U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(0x248U);
    acc = (uint16_t)(idx_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x10U));
    acc = sprintf_a(acc, val_arg, acc, 0x994DU, mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x20U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x1U), (uint8_t)(0x20U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x8U), (uint8_t)(0x20U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x9U), (uint8_t)(0x20U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x10U), (uint8_t)(0x20U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x11U), (uint8_t)(0x20U));
    goto L_020E;
L_016E:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(0x24DU);
    acc = sprintf_a(idx_arg, val_arg, acc, 0x994DU, mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)), mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x20U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x1U), (uint8_t)(0x20U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(0x252U);
    acc = (uint16_t)(idx_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xCU));
    acc = sprintf_a(acc, val_arg, acc, 0x994DU, mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(0x257U);
    goto L_00E9;
L_01BE:
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xCU));
    acc = dmm_infty(acc, flags_arg, idx_arg, val_arg);
    acc = (uint16_t)(idx_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(8U));
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x10U));
    acc = dmm_infty(acc, flags_arg, acc, val_arg);
    acc = (uint16_t)(idx_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x10U));
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x14U));
    acc = dmm_infty(acc, flags_arg, acc, val_arg);
L_020E:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x8U), (uint8_t)(0x20U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x10U), (uint8_t)(0x20U));
    return acc;
}

/**
 * @brief Diagnostic error log: Execute extended subsystem routine (init)
 * @address 9973:0000 (phys 0x99730, 246 bytes)
 * @strings "%6u"
 */
uint16_t dmm_log_exec_routine_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9973U;
    uint16_t extra_seg = 0x9973U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    (void)mode_arg;

    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = dfw_process_entry_init(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)), acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    flags_arg = (uint16_t)((uint16_t)(flags_arg) + 1U);
    SET_LO(acc, LO_BYTE(cur_val));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    acc = (uint16_t)(flags_arg);
    hi_word = (uint16_t)(idx_arg);
    flags_arg = (uint16_t)((uint16_t)(flags_arg) + 1U);
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = dfw_set_param_word(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x16U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x16U) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    acc = (uint16_t)(flags_arg);
    hi_word = (uint16_t)(idx_arg);
    flags_arg = (uint16_t)((uint16_t)(flags_arg) + 1U);
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = dfw_set_param_word(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x16U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x16U) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    acc = (uint16_t)(flags_arg);
    hi_word = (uint16_t)(idx_arg);
    flags_arg = (uint16_t)((uint16_t)(flags_arg) + 1U);
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = dfw_set_param_word(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x16U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x16U) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    flags_arg = (uint16_t)((uint16_t)(flags_arg) + 1U);
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(extra_seg, (uint16_t)(src_off + 0x18U)));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    flags_arg = (uint16_t)((uint16_t)(flags_arg) + (uint16_t)(2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) >= (uint16_t)(0xFFFFU)) goto L_00BF;
    acc = (uint16_t)(0xFAU);
    acc = sprintf_a(flags_arg, idx_arg, acc, 0x9973U, acc);
    goto L_00F0;
L_00BF:
    tmp_word = (uint16_t)(0U);
L_00C4:
    dst_off = (uint16_t)(mem_rd16(0x9973U, 0xF6U));
    data_seg = mem_rd16(0x9973U, (uint16_t)(0xF6U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    flags_arg = (uint16_t)((uint16_t)(flags_arg) + 1U);
    src_off = (uint16_t)(tmp_word);
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(acc));
    extra_seg = (uint16_t)(loop_idx);
    SET_LO(acc, mem_rd8(extra_seg, src_off));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    if ((uint8_t)(LO_BYTE(acc)) == (uint8_t)(0U)) goto L_00F0;
    tmp_word = (uint16_t)((uint16_t)(tmp_word) + 1U);
    goto L_00C4;
L_00F0:
    (void)entry_off;
    return acc;
}

/**
 * @brief Diagnostic error log: Send IPC/VRTX notification message
 * @address 9983:0000 (phys 0x99830, 604 bytes)
 */
uint16_t dmm_log_send_ipc_msg(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9983U;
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

    dst_off = (uint16_t)(mem_rd16(0x9983U, 0x25CU));
    data_seg = mem_rd16(0x9983U, (uint16_t)(0x25CU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x9983U, 0x260U));
    data_seg = mem_rd16(0x9983U, (uint16_t)(0x260U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xFFFFU));
    acc = dtex_sched_dispatch_state_init();
    field_off = (uint16_t)(0x46U);
    acc = (uint16_t)(0x46U);
    acc = dmm_log_set_param_word(acc);
    acc = fp_ctrl_pulse_reset();
    acc = (uint16_t)((uint16_t)(uintptr_t)&match_flag);
    acc = (uint16_t)(0x202CU);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&active_id);
    acc = (uint16_t)(0x202EU);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    match_flag = (uint16_t)((uint16_t)(match_flag) & (uint16_t)(0x3FU));
    active_id = (uint16_t)((uint16_t)(active_id) & (uint16_t)(0x3FU));
    acc = bank0_nvram_init();
    dst_off = (uint16_t)(mem_rd16(0x9983U, 0x264U));
    data_seg = mem_rd16(0x9983U, (uint16_t)(0x264U + 2U));
    acc = vrtx_qsignal(mem_rd16(data_seg, dst_off));
    entry_off = (uint16_t)(0U);
L_007A:
    if ((uint16_t)(entry_off) == (uint16_t)(0U)) goto L_0083;
    goto L_0256;
L_0083:
    dst_off = (uint16_t)(mem_rd16(0x9983U, 0x260U));
    data_seg = mem_rd16(0x9983U, (uint16_t)(0x260U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) goto L_00A1;
    acc = vrtx_qsignal(acc);
    dst_off = (uint16_t)(mem_rd16(0x9983U, 0x260U));
    data_seg = mem_rd16(0x9983U, (uint16_t)(0x260U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xFFFFU));
L_00A1:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(2U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    dst_off = (uint16_t)(mem_rd16(0x9983U, 0x268U));
    data_seg = mem_rd16(0x9983U, (uint16_t)(0x268U + 2U));
    acc = common_ipc_recv_msg(mem_rd16(data_seg, dst_off), acc, stack_seg, acc, acc);
    entry_seg = (uint16_t)(acc);
    if ((uint16_t)(entry_seg) != (uint16_t)(1U)) goto L_00D1;
    acc = (uint16_t)(0x12CU);
    acc = vrtx_delay_ms(acc);
L_00D1:
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    acc = (uint16_t)(0x202CU);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&res_code);
    acc = (uint16_t)(0x202EU);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    retry_cnt = (uint16_t)((uint16_t)(retry_cnt) & (uint16_t)(0x3FU));
    res_code = (uint16_t)((uint16_t)(res_code) & (uint16_t)(0x3FU));
    acc = (uint16_t)(match_flag);
    if ((uint16_t)(acc) == (uint16_t)(retry_cnt)) goto L_011C;
    acc = (uint16_t)((uint16_t)(uintptr_t)&field_off);
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    acc = (uint16_t)((uint16_t)(uintptr_t)&match_flag);
    acc = dmm_log_handle_operation(acc, stack_seg, acc);
L_011C:
    acc = (uint16_t)(active_id);
    if ((uint16_t)(acc) == (uint16_t)(res_code)) goto L_013B;
    acc = (uint16_t)((uint16_t)(uintptr_t)&field_off);
    acc = (uint16_t)((uint16_t)(uintptr_t)&res_code);
    acc = (uint16_t)((uint16_t)(uintptr_t)&active_id);
    acc = dmm_log_handle_operation(acc, stack_seg, acc);
L_013B:
    acc = (uint16_t)((uint16_t)(frame_bp - 0x1FU));
    acc = (uint16_t)(0x4202U);
    acc = io_in8_ptr(acc, acc, stack_seg);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x1FU), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp - 0x1FU))) & (uint8_t)(1U)));
    dst_off = (uint16_t)(mem_rd16(0x9983U, 0x25CU));
    data_seg = mem_rd16(0x9983U, (uint16_t)(0x25CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0161;
    acc = (uint16_t)(1U);
    goto L_0163;
L_0161:
    acc = (uint16_t)(0U);
L_0163:
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    dst_off = (uint16_t)(mem_rd16(0x9983U, 0x26CU));
    data_seg = mem_rd16(0x9983U, (uint16_t)(0x26CU + 2U));
    acc = common_ipc_recv_msg(mem_rd16(data_seg, dst_off), acc, stack_seg, acc, acc);
    saved_val = (uint16_t)(acc);
    if ((uint16_t)(saved_val) != (uint16_t)(0U)) goto L_01A9;
    if ((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp - 0x1FU))) == (uint8_t)(1U)) goto L_01A9;
    if ((uint16_t)(entry_seg) != (uint16_t)(0U)) goto L_0194;
    goto L_00D1;
L_0194:
    if ((uint16_t)(entry_seg) != (uint16_t)(1U)) goto L_01A9;
    dst_off = (uint16_t)(mem_rd16(0x9983U, 0x25CU));
    data_seg = mem_rd16(0x9983U, (uint16_t)(0x25CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_01A9;
    goto L_00D1;
L_01A9:
    if ((uint16_t)(saved_val) != (uint16_t)(1U)) goto L_01CC;
    dst_off = (uint16_t)(mem_rd16(0x9983U, 0x260U));
    data_seg = mem_rd16(0x9983U, (uint16_t)(0x260U + 2U));
    acc = (uint16_t)(tmp_word);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    acc = dmm_log_dispatch_state_reset(state_val, cur_val);
L_01C7:
    work_word = (uint16_t)(acc);
    goto L_0205;
L_01CC:
    if ((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp - 0x1FU))) != (uint8_t)(1U)) goto L_01F3;
    acc = (uint16_t)((uint16_t)(uintptr_t)&field_seg);
    acc = (uint16_t)(0x4206U);
    acc = io_in8_ptr(acc, acc, stack_seg);
    SET_LO(acc, LO_BYTE(field_seg));
    SET_HI(acc, 0U);
    acc = dmm_log_dispatch_state_setup(acc);
    goto L_01C7;
L_01F3:
    if ((uint16_t)(entry_seg) != (uint16_t)(1U)) goto L_0200;
    work_word = (uint16_t)(0x15U);
    goto L_0205;
L_0200:
    work_word = (uint16_t)(0xFFFFU);
L_0205:
    acc = dmm_log_dispatch_state_config(work_word);
    if ((uint16_t)(work_word) != (uint16_t)(0x1AU)) goto L_0227;
    dst_off = (uint16_t)(mem_rd16(0x9983U, 0x270U));
    data_seg = mem_rd16(0x9983U, (uint16_t)(0x270U + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x10CU))) != (uint8_t)(0x33U)) goto L_0227;
    entry_off = (uint16_t)(1U);
L_0227:
    acc = (uint16_t)((uint16_t)(uintptr_t)&match_flag);
    acc = (uint16_t)(0x202CU);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&active_id);
    acc = (uint16_t)(0x202EU);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    match_flag = (uint16_t)((uint16_t)(match_flag) & (uint16_t)(0x3FU));
    active_id = (uint16_t)((uint16_t)(active_id) & (uint16_t)(0x3FU));
    goto L_007A;
L_0256:
    return acc;
}

/**
 * @brief Diagnostic error log: handle 'Off'
 * @address 99AB:0000 (phys 0x99AB0, 1341 bytes)
 * @strings "Off"
 */
uint16_t dmm_log_off(void)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x99ABU;
    uint16_t extra_seg = 0x99ABU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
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

    dst_off = (uint16_t)(mem_rd16(0x99ABU, 0x53EU));
    data_seg = mem_rd16(0x99ABU, (uint16_t)(0x53EU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x99ABU, 0x542U));
    data_seg = mem_rd16(0x99ABU, (uint16_t)(0x542U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x99ABU, 0x546U));
    data_seg = mem_rd16(0x99ABU, (uint16_t)(0x546U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    acc = (uint16_t)(mem_rd16(0x99ABU, 0x54EU));
    hi_word = (uint16_t)(mem_rd16(0x99ABU, 0x550U));
    dst_off = (uint16_t)(mem_rd16(0x99ABU, 0x54AU));
    data_seg = mem_rd16(0x99ABU, (uint16_t)(0x54AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(0x99ABU, 0x552U));
    data_seg = mem_rd16(0x99ABU, (uint16_t)(0x552U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    byte_val = (uint16_t)(0U);
L_0045:
    if ((int16_t)(byte_val) >= (int16_t)(0x1DU)) goto L_0084;
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)(byte_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x99ABU, 0x55AU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x99ABU, 0x556U)));
    hi_word = (uint16_t)(mem_rd16(0x99ABU, 0x558U));
    acc = (uint16_t)(byte_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x99ABU, 0x55AU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x99ABU, 0x54EU)));
    hi_word = (uint16_t)(mem_rd16(0x99ABU, 0x550U));
    acc = memcpy_ds(acc, hi_word, acc, hi_word, acc);
    byte_val = (uint16_t)((uint16_t)(byte_val) + 1U);
    goto L_0045;
L_0084:
    byte_val = (uint16_t)(0U);
L_0089:
    if ((int16_t)(byte_val) >= (int16_t)(0xDU)) goto L_00C8;
    acc = (uint16_t)(0x18U);
    acc = (uint16_t)(byte_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x99ABU, 0x564U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x99ABU, 0x560U)));
    hi_word = (uint16_t)(mem_rd16(0x99ABU, 0x562U));
    acc = (uint16_t)(byte_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x99ABU, 0x564U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x99ABU, 0x55CU)));
    hi_word = (uint16_t)(mem_rd16(0x99ABU, 0x55EU));
    acc = memcpy_ds(acc, hi_word, acc, hi_word, acc);
    byte_val = (uint16_t)((uint16_t)(byte_val) + 1U);
    goto L_0089;
L_00C8:
    byte_val = (uint16_t)(0U);
L_00CD:
    if ((int16_t)(byte_val) >= (int16_t)(4U)) goto L_010A;
    acc = (uint16_t)(0x10U);
    acc = (uint16_t)(byte_val);
    SET_LO(count, 4U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x99ABU, 0x56AU)));
    hi_word = (uint16_t)(mem_rd16(0x99ABU, 0x56CU));
    acc = (uint16_t)(byte_val);
    SET_LO(count, 4U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x99ABU, 0x566U)));
    hi_word = (uint16_t)(mem_rd16(0x99ABU, 0x568U));
    acc = memcpy_ds(acc, hi_word, acc, hi_word, acc);
    byte_val = (uint16_t)((uint16_t)(byte_val) + 1U);
    goto L_00CD;
L_010A:
    byte_val = (uint16_t)(0U);
L_010F:
    if ((int16_t)(byte_val) >= (int16_t)(5U)) goto L_014C;
    acc = (uint16_t)(0x10U);
    acc = (uint16_t)(byte_val);
    SET_LO(count, 4U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x99ABU, 0x572U)));
    hi_word = (uint16_t)(mem_rd16(0x99ABU, 0x574U));
    acc = (uint16_t)(byte_val);
    SET_LO(count, 4U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x99ABU, 0x56EU)));
    hi_word = (uint16_t)(mem_rd16(0x99ABU, 0x570U));
    acc = memcpy_ds(acc, hi_word, acc, hi_word, acc);
    byte_val = (uint16_t)((uint16_t)(byte_val) + 1U);
    goto L_010F;
L_014C:
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(2U);
    acc = dfw_process_entry_init(acc, acc, stack_seg);
    SET_LO(acc, LO_BYTE(state_val));
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x67U), (uint8_t)(LO_BYTE(acc)));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(3U);
    acc = dfw_process_entry_init(acc, acc, stack_seg);
    SET_LO(acc, LO_BYTE(state_val));
    SET_LO(delta_val, LO_BYTE(acc));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(4U);
    acc = dfw_process_entry_init(acc, acc, stack_seg);
    SET_LO(acc, LO_BYTE(state_val));
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x69U), (uint8_t)(LO_BYTE(acc)));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(5U);
    acc = dfw_process_entry_init(acc, acc, stack_seg);
    SET_LO(acc, LO_BYTE(state_val));
    SET_LO(bound_val, LO_BYTE(acc));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(6U);
    acc = dfw_process_entry_init(acc, acc, stack_seg);
    SET_LO(acc, LO_BYTE(state_val));
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x6BU), (uint8_t)(LO_BYTE(acc)));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(7U);
    acc = dfw_process_entry_init(acc, acc, stack_seg);
    SET_LO(acc, LO_BYTE(state_val));
    SET_LO(chk_word, LO_BYTE(acc));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(8U);
    acc = dfw_process_entry_init(acc, acc, stack_seg);
    SET_LO(acc, LO_BYTE(state_val));
    SET_LO(slot_val, LO_BYTE(acc));
    if ((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp - 0x67U))) != (uint8_t)(0x59U)) goto L_0217;
    if ((uint8_t)(LO_BYTE(delta_val)) != (uint8_t)(0x59U)) goto L_0217;
    if ((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp - 0x69U))) == (uint8_t)(0x59U)) goto L_0221;
    if ((uint8_t)(LO_BYTE(bound_val)) == (uint8_t)(0x59U)) goto L_0221;
    if ((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp - 0x6BU))) == (uint8_t)(0x59U)) goto L_0221;
    if ((uint8_t)(LO_BYTE(chk_word)) == (uint8_t)(0x59U)) goto L_0221;
    if ((uint8_t)(LO_BYTE(slot_val)) == (uint8_t)(0x59U)) goto L_0221;
L_0217:
    dst_off = (uint16_t)(mem_rd16(0x99ABU, 0x54EU));
    data_seg = mem_rd16(0x99ABU, (uint16_t)(0x54EU + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x10CU), (uint8_t)(0x31U));
L_0221:
    byte_val = (uint16_t)(1U);
    field_seg = (uint16_t)(0U);
L_022B:
    if ((int16_t)(byte_val) <= (int16_t)(8U)) goto L_0234;
    goto L_02DC;
L_0234:
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = dfw_process_entry_init(byte_val, acc, stack_seg);
    if ((uint16_t)(cur_val) == (uint16_t)(0U)) goto L_0264;
    acc = (uint16_t)(field_seg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x99ABU, 0x55AU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x99ABU, 0x54EU)));
    data_seg = (uint16_t)(mem_rd16(0x99ABU, 0x550U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x8U), (uint8_t)(0x32U));
    goto L_027C;
L_0264:
    acc = (uint16_t)(field_seg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x99ABU, 0x55AU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x99ABU, 0x54EU)));
    data_seg = (uint16_t)(mem_rd16(0x99ABU, 0x550U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x8U), (uint8_t)(0x31U));
L_027C:
    acc = (uint16_t)(field_seg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x99ABU, 0x564U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x99ABU, 0x55CU)));
    data_seg = (uint16_t)(mem_rd16(0x99ABU, 0x55EU));
    acc = (uint16_t)(cur_val);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    next_idx = (uint16_t)(3U);
L_029A:
    acc = (uint16_t)(field_seg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x99ABU, 0x564U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    count = (uint16_t)(acc);
    dst_off = (uint16_t)(next_idx);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x99ABU, 0x55CU)));
    data_seg = (uint16_t)(mem_rd16(0x99ABU, 0x55EU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(count));
    src_off = (uint16_t)(next_idx);
    src_off = (uint16_t)((uint16_t)(src_off) - (uint16_t)(3U));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(frame_bp));
    extra_seg = (uint16_t)(stack_seg);
    SET_LO(acc, mem_rd8(extra_seg, (uint16_t)(src_off - 0x10U)));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x6U), (uint8_t)(LO_BYTE(acc)));
    if ((uint8_t)(LO_BYTE(acc)) == (uint8_t)(0U)) goto L_02D3;
    if ((int16_t)(next_idx) >= (int16_t)(0xFU)) goto L_02D3;
    next_idx = (uint16_t)((uint16_t)(next_idx) + 1U);
    goto L_029A;
L_02D3:
    field_seg = (uint16_t)((uint16_t)(field_seg) + 1U);
    byte_val = (uint16_t)((uint16_t)(byte_val) + 1U);
    goto L_022B;
L_02DC:
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(2U);
    acc = dfw_process_entry_init(acc, acc, stack_seg);
    if ((uint8_t)(LO_BYTE(state_val)) != (uint8_t)(0x59U)) goto L_02FE;
    dst_off = (uint16_t)(mem_rd16(0x99ABU, 0x576U));
    data_seg = mem_rd16(0x99ABU, (uint16_t)(0x576U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    goto L_0307;
L_02FE:
    dst_off = (uint16_t)(mem_rd16(0x99ABU, 0x576U));
    data_seg = mem_rd16(0x99ABU, (uint16_t)(0x576U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(2U));
L_0307:
    dst_off = (uint16_t)(mem_rd16(0x99ABU, 0x57AU));
    data_seg = mem_rd16(0x99ABU, (uint16_t)(0x57AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x99ABU, 0x57EU));
    data_seg = mem_rd16(0x99ABU, (uint16_t)(0x57EU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x99ABU, 0x582U));
    data_seg = mem_rd16(0x99ABU, (uint16_t)(0x582U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x99ABU, 0x586U));
    data_seg = mem_rd16(0x99ABU, (uint16_t)(0x586U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x99ABU, 0x58AU));
    data_seg = mem_rd16(0x99ABU, (uint16_t)(0x58AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    dst_off = (uint16_t)(mem_rd16(0x99ABU, 0x58EU));
    data_seg = mem_rd16(0x99ABU, (uint16_t)(0x58EU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    dst_off = (uint16_t)(mem_rd16(0x99ABU, 0x592U));
    data_seg = mem_rd16(0x99ABU, (uint16_t)(0x592U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    dst_off = (uint16_t)(mem_rd16(0x99ABU, 0x596U));
    data_seg = mem_rd16(0x99ABU, (uint16_t)(0x596U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    next_idx = (uint16_t)(0U);
L_0354:
    if ((int16_t)(next_idx) >= (int16_t)(0xDU)) goto L_03C3;
    acc = (uint16_t)(next_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x99ABU, 0x55AU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x99ABU, 0x54EU)));
    data_seg = (uint16_t)(mem_rd16(0x99ABU, 0x550U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x8U))) != (uint8_t)(0x32U)) goto L_03BE;
    acc = (uint16_t)((uint16_t)(uintptr_t)&field_off);
    acc = dmm_dispatch_state_reset(next_idx, acc, stack_seg);
    if ((uint16_t)(field_off) == (uint16_t)(0U)) goto L_03BE;
    dst_off = (uint16_t)(mem_rd16(0x99ABU, 0x582U));
    data_seg = mem_rd16(0x99ABU, (uint16_t)(0x582U + 2U));
    acc = (uint16_t)(next_idx);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(0x99ABU, 0x58AU));
    data_seg = mem_rd16(0x99ABU, (uint16_t)(0x58AU + 2U));
    acc = (uint16_t)(res_code);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(0x99ABU, 0x58EU));
    data_seg = mem_rd16(0x99ABU, (uint16_t)(0x58EU + 2U));
    acc = (uint16_t)(active_id);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(0x99ABU, 0x592U));
    data_seg = mem_rd16(0x99ABU, (uint16_t)(0x592U + 2U));
    acc = (uint16_t)(retry_cnt);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(0x99ABU, 0x596U));
    data_seg = mem_rd16(0x99ABU, (uint16_t)(0x596U + 2U));
    acc = (uint16_t)(match_flag);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    goto L_03C3;
L_03BE:
    next_idx = (uint16_t)((uint16_t)(next_idx) + 1U);
    goto L_0354;
L_03C3:
    dst_off = (uint16_t)(mem_rd16(0x99ABU, 0x582U));
    data_seg = mem_rd16(0x99ABU, (uint16_t)(0x582U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x99ABU, 0x55AU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x99ABU, 0x54EU)));
    data_seg = (uint16_t)(mem_rd16(0x99ABU, 0x550U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x8U), (uint8_t)(0x33U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    dst_off = (uint16_t)(mem_rd16(0x99ABU, 0x58AU));
    data_seg = mem_rd16(0x99ABU, (uint16_t)(0x58AU + 2U));
    acc = dfw_process_entry_init(mem_rd16(data_seg, dst_off), acc, stack_seg);
    byte_val = (uint16_t)(0U);
L_03F8:
    dst_off = (uint16_t)(mem_rd16(0x99ABU, 0x566U));
    data_seg = mem_rd16(0x99ABU, (uint16_t)(0x566U + 2U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(byte_val));
    src_off = (uint16_t)(frame_bp);
    extra_seg = (uint16_t)(stack_seg);
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(byte_val));
    SET_LO(acc, mem_rd8(extra_seg, (uint16_t)(src_off - 0x10U)));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    if ((uint8_t)(LO_BYTE(acc)) == (uint8_t)(0U)) goto L_0416;
    byte_val = (uint16_t)((uint16_t)(byte_val) + 1U);
    goto L_03F8;
L_0416:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    dst_off = (uint16_t)(mem_rd16(0x99ABU, 0x58EU));
    data_seg = mem_rd16(0x99ABU, (uint16_t)(0x58EU + 2U));
    dst_off = (uint16_t)(mem_rd16(0x99ABU, 0x58AU));
    data_seg = mem_rd16(0x99ABU, (uint16_t)(0x58AU + 2U));
    acc = dfw_handle_operation_init(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), acc, stack_seg);
    byte_val = (uint16_t)(0U);
L_0436:
    dst_off = (uint16_t)(mem_rd16(0x99ABU, 0x566U));
    data_seg = mem_rd16(0x99ABU, (uint16_t)(0x566U + 2U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(byte_val));
    src_off = (uint16_t)(frame_bp);
    extra_seg = (uint16_t)(stack_seg);
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(byte_val));
    SET_LO(acc, mem_rd8(extra_seg, (uint16_t)(src_off - 0x26U)));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x10U), (uint8_t)(LO_BYTE(acc)));
    if ((uint8_t)(LO_BYTE(acc)) == (uint8_t)(0U)) goto L_0455;
    byte_val = (uint16_t)((uint16_t)(byte_val) + 1U);
    goto L_0436;
L_0455:
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    dst_off = (uint16_t)(mem_rd16(0x99ABU, 0x592U));
    data_seg = mem_rd16(0x99ABU, (uint16_t)(0x592U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x99ABU, 0x58EU));
    data_seg = mem_rd16(0x99ABU, (uint16_t)(0x58EU + 2U));
    dst_off = (uint16_t)(mem_rd16(0x99ABU, 0x58AU));
    data_seg = mem_rd16(0x99ABU, (uint16_t)(0x58AU + 2U));
    acc = dfw_handle_operation(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), acc, stack_seg);
    byte_val = (uint16_t)(0U);
L_047C:
    dst_off = (uint16_t)(mem_rd16(0x99ABU, 0x566U));
    data_seg = mem_rd16(0x99ABU, (uint16_t)(0x566U + 2U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(byte_val));
    src_off = (uint16_t)(frame_bp);
    extra_seg = (uint16_t)(stack_seg);
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(byte_val));
    SET_LO(acc, mem_rd8(extra_seg, (uint16_t)(src_off - 0x38U)));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x20U), (uint8_t)(LO_BYTE(acc)));
    if ((uint8_t)(LO_BYTE(acc)) == (uint8_t)(0U)) goto L_049B;
    byte_val = (uint16_t)((uint16_t)(byte_val) + 1U);
    goto L_047C;
L_049B:
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    dst_off = (uint16_t)(mem_rd16(0x99ABU, 0x596U));
    data_seg = mem_rd16(0x99ABU, (uint16_t)(0x596U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x99ABU, 0x592U));
    data_seg = mem_rd16(0x99ABU, (uint16_t)(0x592U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x99ABU, 0x58EU));
    data_seg = mem_rd16(0x99ABU, (uint16_t)(0x58EU + 2U));
    dst_off = (uint16_t)(mem_rd16(0x99ABU, 0x58AU));
    data_seg = mem_rd16(0x99ABU, (uint16_t)(0x58AU + 2U));
    acc = dfw_handle_operation_config(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), acc, stack_seg);
    byte_val = (uint16_t)(0U);
L_04C9:
    dst_off = (uint16_t)(mem_rd16(0x99ABU, 0x566U));
    data_seg = mem_rd16(0x99ABU, (uint16_t)(0x566U + 2U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(byte_val));
    src_off = (uint16_t)(frame_bp);
    extra_seg = (uint16_t)(stack_seg);
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(byte_val));
    SET_LO(acc, mem_rd8(extra_seg, (uint16_t)(src_off - 0x46U)));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x30U), (uint8_t)(LO_BYTE(acc)));
    if ((uint8_t)(LO_BYTE(acc)) == (uint8_t)(0U)) goto L_04E8;
    byte_val = (uint16_t)((uint16_t)(byte_val) + 1U);
    goto L_04C9;
L_04E8:
    if ((uint8_t)(LO_BYTE(entry_off)) != (uint8_t)(0U)) goto L_04F8;
    dst_off = (uint16_t)(mem_rd16(0x99ABU, 0x54EU));
    data_seg = mem_rd16(0x99ABU, (uint16_t)(0x54EU + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0xE4U), (uint8_t)(0x31U));
L_04F8:
    dst_off = (uint16_t)(mem_rd16(0x99ABU, 0x59AU));
    data_seg = mem_rd16(0x99ABU, (uint16_t)(0x59AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_0518;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x14U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x14U) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_0518;
    dst_off = (uint16_t)(mem_rd16(0x99ABU, 0x54EU));
    data_seg = mem_rd16(0x99ABU, (uint16_t)(0x54EU + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x102U), (uint8_t)(0x32U));
L_0518:
    acc = dbg_ed_process_entry_write();
    acc = dmm_handle_operation_open();
    acc = dmm_handle_operation_start();
    acc = (uint16_t)(0U);
    acc = dmm_copy_text_field_init(acc);
    acc = dmm_process_entry_reset();
    return acc;
}

/**
 * @brief Diagnostic error log: Process subsystem entry/record
 * @address 9A05:0000 (phys 0x9A050, 46 bytes)
 */
uint16_t dmm_log_process_entry(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9A05U;
    uint16_t cur_val = 0U;

    dst_off = (uint16_t)(mem_rd16(0x9A05U, 0xB2U));
    data_seg = mem_rd16(0x9A05U, (uint16_t)(0xB2U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9A05U, 0xB6U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(0x9A05U, 0xB8U)); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = dtex_dispatch_state_refresh();
    return acc;
}

/**
 * @brief Diagnostic error log: Update compact parameter/status word
 * @address 9A05:002E (phys 0x9A07E, 24 bytes)
 */
uint16_t dmm_log_set_param_word(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9A05U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0x9A05U, 0xB2U));
    data_seg = mem_rd16(0x9A05U, (uint16_t)(0xB2U + 2U));
    acc = (uint16_t)(mode_arg);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    acc = dmm_log_process_entry();
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Diagnostic error log: Execute subsystem operation
 * @address 9A05:0046 (phys 0x9A096, 107 bytes)
 */
uint16_t dmm_log_handle_operation(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9A05U;
    uint16_t extra_seg = 0x9A05U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    (void)mode_arg;
    (void)flags_arg;
    (void)idx_arg;

    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mem_rd16(extra_seg, src_off)));
    cur_val = (uint16_t)(acc);
    if ((int16_t)(cur_val) <= (int16_t)(0x20U)) goto L_0066;
    cur_val = (uint16_t)((uint16_t)(cur_val) - (uint16_t)(0x40U));
    goto L_0070;
L_0066:
    if ((int16_t)(cur_val) >= (int16_t)(0U)) goto L_0070;
    cur_val = (uint16_t)((uint16_t)(cur_val) + (uint16_t)(0x40U));
L_0070:
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x12U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + (uint16_t)(acc)));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((int16_t)(acc) <= (int16_t)(0x64U)) goto L_0092;
    mem_wr16(data_seg, dst_off, (uint16_t)(0x64U));
    goto L_009E;
L_0092:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x12U) + 2U));
    if ((int16_t)(mem_rd16(data_seg, dst_off)) >= (int16_t)(0U)) goto L_009E;
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
L_009E:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x12U) + 2U));
    acc = dmm_log_set_param_word(mem_rd16(data_seg, dst_off));
    return acc;
}

/**
 * @brief Diagnostic error log: Dispatch operation via switch jump table (reset)
 * @address 9A11:0000 (phys 0x9A110, 173 bytes)
 */
uint16_t dmm_log_dispatch_state_reset(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9A11U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    if ((uint16_t)(mode_arg) != (uint16_t)(0xBU)) goto L_0045;
    acc = (uint16_t)(flags_arg);
    if ((uint16_t)(acc) <= (uint16_t)(9U)) goto L_0019;
    goto L_00A4;
L_0019:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_0036;
        case 1U: goto L_00A4;
        case 2U: goto L_00A4;
        case 3U: goto L_00A4;
        case 4U: goto L_00A4;
        case 5U: goto L_00A4;
        case 6U: goto L_003B;
        case 7U: goto L_00A4;
        case 8U: goto L_00A4;
        case 9U: goto L_0040;
        default: break;
    }
    mem_wr8(stack_seg, (uint16_t)(src_off - 0x5C00U), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(src_off - 0x5C00U))) + (uint8_t)(HI_BYTE(acc))));
    mem_wr8(data_seg, (uint16_t)(src_off - 0x5C00U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(src_off - 0x5C00U))) + (uint8_t)(HI_BYTE(acc))));
    mem_wr8(data_seg, (uint16_t)(src_off + 0x3B00U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(src_off + 0x3B00U))) + (uint8_t)(HI_BYTE(acc))));
    mem_wr8(data_seg, (uint16_t)(src_off - 0x5C00U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(src_off - 0x5C00U))) + (uint8_t)(HI_BYTE(acc))));
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) + (uint8_t)(LO_BYTE(acc))));
L_0036:
    acc = (uint16_t)(0x1CU);
    goto L_00A7;
L_003B:
    acc = (uint16_t)(0x1DU);
    goto L_00A7;
L_0040:
    acc = (uint16_t)(0x1EU);
    goto L_00A7;
L_0045:
    acc = (uint16_t)(mem_rd16(0x9A11U, 0xAEU));
    hi_word = (uint16_t)(mem_rd16(0x9A11U, 0xB0U));
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    cur_val = (uint16_t)(0U);
L_005A:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x6U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x6U) + 2U));
    if ((int16_t)(mem_rd16(data_seg, dst_off)) < (int16_t)(0U)) goto L_00A4;
    acc = (uint16_t)(mode_arg);
    if ((int16_t)(acc) < (int16_t)(mem_rd16(data_seg, dst_off))) goto L_0086;
    if ((int16_t)(acc) > (int16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)))) goto L_0086;
    acc = (uint16_t)(flags_arg);
    if ((int16_t)(acc) > (int16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)))) goto L_0086;
    if ((int16_t)(acc) < (int16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)))) goto L_0086;
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x8U))) != (uint8_t)(0x32U)) goto L_008F;
L_0081:
    acc = (uint16_t)(cur_val);
    goto L_00A7;
L_0086:
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    tmp_word = (uint16_t)((uint16_t)(tmp_word) + (uint16_t)(0xAU));
    goto L_005A;
L_008F:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x6U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x6U) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x8U))) != (uint8_t)(0x33U)) goto L_00A4;
    if ((int16_t)(cur_val) < (int16_t)(0x11U)) goto L_00A4;
    if ((int16_t)(cur_val) <= (int16_t)(0x15U)) goto L_0081;
L_00A4:
    acc = (uint16_t)(0xFFFFU);
L_00A7:
    (void)state_val;
    return acc;
}

/**
 * @brief Diagnostic error log: Dispatch operation via switch jump table (setup)
 * @address 9A1D:0000 (phys 0x9A1D0, 195 bytes)
 */
uint16_t dmm_log_dispatch_state_setup(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9A1DU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0x42U));
    if ((uint16_t)(acc) > (uint16_t)(0x15U)) return acc;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_00A0;
        case 6U: goto L_0082;
        case 9U: goto L_0096;
        case 10U: goto L_009B;
        case 13U: goto L_0087;
        case 18U: goto L_0091;
        case 21U: goto L_008C;
        default: break;
    }
    SET_LO(acc, mem_rd8(data_seg, 0x4800U));
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) + (uint8_t)(LO_BYTE(count))));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) + (uint8_t)(LO_BYTE(count))));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    mem_wr8(stack_seg, (uint16_t)(frame_bp + src_off + 0x4800U), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off + 0x4800U))) + (uint8_t)(LO_BYTE(acc))));
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) + (uint8_t)(LO_BYTE(count))));
    { uint16_t swap_tmp = (uint16_t)(src_off); src_off = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off + 0x4800U), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off + 0x4800U))) + (uint8_t)(LO_BYTE(base))));
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) + (uint8_t)(LO_BYTE(count))));
    { uint16_t swap_tmp = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off))); mem_wr16(data_seg, (uint16_t)(base + src_off), (uint16_t)(acc)); acc = (uint16_t)(swap_tmp); }
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) + (uint8_t)(LO_BYTE(count))));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) + (uint8_t)(LO_BYTE(count))));
    { uint16_t swap_tmp = (uint16_t)(count); count = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) + (uint8_t)(LO_BYTE(count))));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    mem_wr8(data_seg, (uint16_t)(src_off + 0x2E00U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(src_off + 0x2E00U))) + (uint8_t)(LO_BYTE(count))));
    acc = (uint16_t)(mem_rd16(data_seg, 0xC4U));
    hi_word = (uint16_t)(mem_rd16(0x9A1DU, 0xC6U));
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    cur_val = (uint16_t)(0U);
L_005D:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x6U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x6U) + 2U));
    if ((int16_t)(mem_rd16(data_seg, dst_off)) < (int16_t)(0U)) goto L_00BA;
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x9U)));
    /* cwde  */
    if ((uint16_t)(acc) != (uint16_t)(mode_arg)) goto L_0079;
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x8U))) != (uint8_t)(0x32U)) goto L_00A5;
L_0074:
    acc = (uint16_t)(cur_val);
    goto L_00BD;
L_0079:
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    tmp_word = (uint16_t)((uint16_t)(tmp_word) + (uint16_t)(0xAU));
    goto L_005D;
L_0082:
    acc = (uint16_t)(0x1EU);
    goto L_00BD;
L_0087:
    acc = (uint16_t)(0x1DU);
    goto L_00BD;
L_008C:
    acc = (uint16_t)(0x1CU);
    goto L_00BD;
L_0091:
    acc = (uint16_t)(0x1FU);
    goto L_00BD;
L_0096:
    acc = (uint16_t)(0x20U);
    goto L_00BD;
L_009B:
    acc = (uint16_t)(0x21U);
    goto L_00BD;
L_00A0:
    acc = (uint16_t)(0x22U);
    goto L_00BD;
L_00A5:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x6U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x6U) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x8U))) != (uint8_t)(0x33U)) goto L_00BA;
    if ((int16_t)(cur_val) < (int16_t)(0x11U)) goto L_00BA;
    if ((int16_t)(cur_val) <= (int16_t)(0x15U)) goto L_0074;
L_00BA:
    acc = (uint16_t)(0xFFFFU);
L_00BD:
    (void)state_val;
    return acc;
}

/**
 * @brief Diagnostic error log: Execute extended subsystem routine (reset)
 * @address 9A2A:0000 (phys 0x9A2A0, 701 bytes)
 */
uint16_t dmm_log_exec_routine_reset(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9A2AU;
    uint16_t extra_seg = 0x9A2AU;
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

    bound_val = (uint16_t)(0x2CAU);
    delta_val = (uint16_t)(0x9A2AU);
    slot_val = (uint16_t)(0x2DEU);
    chk_word = (uint16_t)(0x9A2AU);
    field_seg = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0x9A2AU, 0x2BEU));
    data_seg = mem_rd16(0x9A2AU, (uint16_t)(0x2BEU + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x50U));
    byte_val = (uint16_t)(0U);
L_002A:
    if ((int16_t)(byte_val) >= (int16_t)(0x13U)) goto L_0048;
    dst_off = (uint16_t)(mem_rd16(0x9A2AU, 0x2C2U));
    data_seg = mem_rd16(0x9A2AU, (uint16_t)(0x2C2U + 2U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(byte_val));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x5CU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x5CU) + 2U));
    bound_val = (uint16_t)((uint16_t)(bound_val) + 1U);
    SET_LO(acc, mem_rd8(extra_seg, src_off));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    byte_val = (uint16_t)((uint16_t)(byte_val) + 1U);
    goto L_002A;
L_0048:
    match_flag = (uint16_t)(1U);
L_004D:
    if ((int16_t)(match_flag) <= (int16_t)(8U)) goto L_0056;
    goto L_02A1;
L_0056:
    next_idx = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = dfw_process_entry_init(match_flag, acc, stack_seg);
    if ((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp - 0x5U))) == (uint8_t)(0x59U)) goto L_00C5;
    if ((int16_t)(byte_val) <= (int16_t)(0x17U)) goto L_008A;
    dst_off = (uint16_t)(byte_val);
    byte_val = (uint16_t)((uint16_t)(byte_val) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9A2AU, 0x2C2U)));
    data_seg = (uint16_t)(mem_rd16(0x9A2AU, 0x2C4U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x2CU));
L_008A:
    dst_off = (uint16_t)(byte_val);
    byte_val = (uint16_t)((uint16_t)(byte_val) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9A2AU, 0x2C2U)));
    data_seg = (uint16_t)(mem_rd16(0x9A2AU, 0x2C4U));
    SET_LO(acc, LO_BYTE(state_val));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    retry_cnt = (uint16_t)(0U);
L_00A4:
    if ((int16_t)(retry_cnt) < (int16_t)(4U)) goto L_00AD;
    goto L_029B;
L_00AD:
    dst_off = (uint16_t)(byte_val);
    byte_val = (uint16_t)((uint16_t)(byte_val) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9A2AU, 0x2C2U)));
    data_seg = (uint16_t)(mem_rd16(0x9A2AU, 0x2C4U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x3FU));
    retry_cnt = (uint16_t)((uint16_t)(retry_cnt) + 1U);
    goto L_00A4;
L_00C5:
    retry_cnt = (uint16_t)(1U);
L_00CA:
    acc = (uint16_t)(retry_cnt);
    if ((uint16_t)(acc) <= (uint16_t)(cur_val)) goto L_00D5;
    goto L_029B;
L_00D5:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = dfw_handle_operation_init(match_flag, retry_cnt, acc, stack_seg);
    active_id = (uint16_t)(1U);
L_00ED:
    acc = (uint16_t)(active_id);
    if ((uint16_t)(acc) <= (uint16_t)(loop_idx)) goto L_00F8;
    goto L_0295;
L_00F8:
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = dfw_handle_operation(match_flag, retry_cnt, active_id, acc, stack_seg);
    res_code = (uint16_t)(1U);
L_0113:
    acc = (uint16_t)(res_code);
    if ((uint16_t)(acc) <= (uint16_t)(entry_seg)) goto L_011E;
    goto L_028F;
L_011E:
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = dfw_handle_operation_setup(match_flag, retry_cnt, active_id, res_code, acc, stack_seg);
    SET_LO(acc, LO_BYTE(work_word));
    /* cwde  */
    acc = dfw_process_entry(acc);
    if ((uint16_t)(acc) == (uint16_t)(1U)) goto L_014C;
    goto L_0203;
L_014C:
    dst_off = (uint16_t)(mem_rd16(0x9A2AU, 0x2BEU));
    data_seg = mem_rd16(0x9A2AU, (uint16_t)(0x2BEU + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x50U)) goto L_017C;
    mem_wr8(data_seg, dst_off, (uint8_t)(0x46U));
    field_off = (uint16_t)(0U);
L_015E:
    if ((int16_t)(field_off) >= (int16_t)(0x13U)) goto L_017C;
    dst_off = (uint16_t)(mem_rd16(0x9A2AU, 0x2C2U));
    data_seg = mem_rd16(0x9A2AU, (uint16_t)(0x2C2U + 2U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(field_off));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x60U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x60U) + 2U));
    slot_val = (uint16_t)((uint16_t)(slot_val) + 1U);
    SET_LO(acc, mem_rd8(extra_seg, src_off));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    field_off = (uint16_t)((uint16_t)(field_off) + 1U);
    goto L_015E;
L_017C:
    SET_LO(acc, LO_BYTE(state_val));
    SET_LO(flag_bits, LO_BYTE(acc));
    acc = dfw_set_param_word(retry_cnt);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x65U), (uint8_t)(LO_BYTE(acc)));
    acc = dfw_set_param_word(active_id);
    SET_LO(mode_val, LO_BYTE(acc));
    acc = dfw_set_param_word(res_code);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x63U), (uint8_t)(LO_BYTE(acc)));
    SET_LO(acc, LO_BYTE(work_word));
    SET_LO(item_val, LO_BYTE(acc));
    if ((uint16_t)(next_idx) != (uint16_t)(0U)) goto L_0209;
    if ((int16_t)(byte_val) <= (int16_t)(0x17U)) goto L_01D1;
    dst_off = (uint16_t)(byte_val);
    byte_val = (uint16_t)((uint16_t)(byte_val) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9A2AU, 0x2C2U)));
    data_seg = (uint16_t)(mem_rd16(0x9A2AU, 0x2C4U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x2CU));
L_01D1:
    field_off = (uint16_t)(0U);
L_01D6:
    if ((int16_t)(field_off) >= (int16_t)(5U)) goto L_01FE;
    dst_off = (uint16_t)(byte_val);
    byte_val = (uint16_t)((uint16_t)(byte_val) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9A2AU, 0x2C2U)));
    data_seg = (uint16_t)(mem_rd16(0x9A2AU, 0x2C4U));
    src_off = (uint16_t)(frame_bp);
    extra_seg = (uint16_t)(stack_seg);
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(field_off));
    SET_LO(acc, mem_rd8(extra_seg, (uint16_t)(src_off - 0x66U)));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    field_off = (uint16_t)((uint16_t)(field_off) + 1U);
    goto L_01D6;
L_01FE:
    next_idx = (uint16_t)(1U);
L_0203:
    res_code = (uint16_t)((uint16_t)(res_code) + 1U);
    goto L_0113;
L_0209:
    if ((int16_t)(field_seg) > (int16_t)(0x401U)) goto L_023D;
    field_off = (uint16_t)(0U);
L_0215:
    if ((int16_t)(field_off) >= (int16_t)(5U)) goto L_0203;
    dst_off = (uint16_t)(field_seg);
    field_seg = (uint16_t)((uint16_t)(field_seg) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9A2AU, 0x2C6U)));
    data_seg = (uint16_t)(mem_rd16(0x9A2AU, 0x2C8U));
    src_off = (uint16_t)(frame_bp);
    extra_seg = (uint16_t)(stack_seg);
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(field_off));
    SET_LO(acc, mem_rd8(extra_seg, (uint16_t)(src_off - 0x66U)));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    field_off = (uint16_t)((uint16_t)(field_off) + 1U);
    goto L_0215;
L_023D:
    if ((int16_t)(field_seg) > (int16_t)(0x406U)) goto L_0203;
    dst_off = (uint16_t)(field_seg);
    field_seg = (uint16_t)((uint16_t)(field_seg) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9A2AU, 0x2C6U)));
    data_seg = (uint16_t)(mem_rd16(0x9A2AU, 0x2C8U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x2BU));
    dst_off = (uint16_t)(field_seg);
    field_seg = (uint16_t)((uint16_t)(field_seg) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9A2AU, 0x2C6U)));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x2EU));
    dst_off = (uint16_t)(field_seg);
    field_seg = (uint16_t)((uint16_t)(field_seg) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9A2AU, 0x2C6U)));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x2EU));
    dst_off = (uint16_t)(field_seg);
    field_seg = (uint16_t)((uint16_t)(field_seg) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9A2AU, 0x2C6U)));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x2EU));
    dst_off = (uint16_t)(field_seg);
    field_seg = (uint16_t)((uint16_t)(field_seg) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9A2AU, 0x2C6U)));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x20U));
L_028F:
    active_id = (uint16_t)((uint16_t)(active_id) + 1U);
    goto L_00ED;
L_0295:
    retry_cnt = (uint16_t)((uint16_t)(retry_cnt) + 1U);
    goto L_00CA;
L_029B:
    match_flag = (uint16_t)((uint16_t)(match_flag) + 1U);
    goto L_004D;
L_02A1:
    dst_off = (uint16_t)(mem_rd16(0x9A2AU, 0x2C2U));
    data_seg = mem_rd16(0x9A2AU, (uint16_t)(0x2C2U + 2U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(byte_val));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x9A2AU, 0x2C6U));
    data_seg = mem_rd16(0x9A2AU, (uint16_t)(0x2C6U + 2U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(field_seg));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    (void)delta_val;
    (void)chk_word;
    return acc;
}

/**
 * @brief Diagnostic error log: handle 'No failures found in subsystems with'
 * @address 9A5A:00FF (phys 0x9A69F, 1217 bytes)
 * @strings "No failures found in subsystems ", "DMM_prochelp : expected help msg", "ERROR INDEX ="
 */
uint16_t dmm_log_failures_found_subsystems(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9A5AU;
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

    item_val = (uint16_t)(0U);
L_010D:
    if ((int16_t)(item_val) >= (int16_t)(5U)) goto L_0124;
    dst_off = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(stack_seg);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(item_val));
    mem_wr8(data_seg, (uint16_t)(dst_off - 0x96U), (uint8_t)(0x20U));
    item_val = (uint16_t)((uint16_t)(item_val) + 1U);
    goto L_010D;
L_0124:
    SET_LO(field_seg, 0xFCU);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x47U), (uint8_t)(2U));
    SET_LO(field_off, 1U);
    SET_LO(delta_val, 0xFCU);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x4FU), (uint8_t)(2U));
    SET_LO(next_idx, 3U);
    acc = diag_prepare_screen();
    dst_off = (uint16_t)(mem_rd16(0x9A5AU, 0x5CCU));
    data_seg = mem_rd16(0x9A5AU, (uint16_t)(0x5CCU + 2U));
    dst_off = (uint16_t)(mem_rd16(0x9A5AU, 0x5C8U));
    data_seg = mem_rd16(0x9A5AU, (uint16_t)(0x5C8U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x9A5AU, 0x5C4U));
    data_seg = mem_rd16(0x9A5AU, (uint16_t)(0x5C4U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x9A5AU, 0x5C0U));
    data_seg = mem_rd16(0x9A5AU, (uint16_t)(0x5C0U + 2U));
    acc = diag_scr_process_entry_init(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off));
    acc = dtex_input_value_out();
    acc = str_copy(mem_rd16(0x9A5AU, 0x5D4U), mem_rd16(0x9A5AU, 0x5D6U), mem_rd16(0x9A5AU, 0x5ECU), mem_rd16(0x9A5AU, 0x5EEU));
    SET_LO(entry_seg, 0xFBU);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x2DU), (uint8_t)(7U));
    SET_LO(entry_off, 0x72U);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x2BU), (uint8_t)(0x66U));
    SET_LO(loop_idx, 0U);
    mode_val = (uint16_t)(0U);
L_019F:
    if ((uint16_t)(mode_val) == (uint16_t)(0U)) goto L_01C9;
    dst_off = (uint16_t)(mem_rd16(0x9A5AU, 0x5CCU));
    data_seg = mem_rd16(0x9A5AU, (uint16_t)(0x5CCU + 2U));
    dst_off = (uint16_t)(mem_rd16(0x9A5AU, 0x5C8U));
    data_seg = mem_rd16(0x9A5AU, (uint16_t)(0x5C8U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x9A5AU, 0x5C4U));
    data_seg = mem_rd16(0x9A5AU, (uint16_t)(0x5C4U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x9A5AU, 0x5C0U));
    data_seg = mem_rd16(0x9A5AU, (uint16_t)(0x5C0U + 2U));
    acc = diag_scr_exec_routine(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off));
L_01C9:
    item_val = (uint16_t)(0U);
L_01CE:
    if ((int16_t)(item_val) >= (int16_t)(3U)) goto L_01F2;
    dst_off = (uint16_t)(item_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = dtex_dispatch_state_init(mem_rd16(0x9A5AU, (uint16_t)(dst_off + 0x5F0U)), mem_rd16(0x9A5AU, (uint16_t)(dst_off + 0x5F2U)));
    item_val = (uint16_t)((uint16_t)(item_val) + 1U);
    goto L_01CE;
L_01F2:
    acc = (uint16_t)(4U);
    acc = dtex_process_entry_start(acc);
    dst_off = (uint16_t)(mem_rd16(0x9A5AU, 0x5C0U));
    data_seg = mem_rd16(0x9A5AU, (uint16_t)(0x5C0U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(1U)) goto L_020D;
    goto L_028F;
L_020D:
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    dst_off = (uint16_t)(mem_rd16(0x9A5AU, 0x5CCU));
    data_seg = mem_rd16(0x9A5AU, (uint16_t)(0x5CCU + 2U));
    dst_off = (uint16_t)(mem_rd16(0x9A5AU, 0x5C8U));
    data_seg = mem_rd16(0x9A5AU, (uint16_t)(0x5C8U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x9A5AU, 0x5C4U));
    data_seg = mem_rd16(0x9A5AU, (uint16_t)(0x5C4U + 2U));
    acc = (uint16_t)(1U);
    acc = dfw_handle_operation_reset(acc, mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), acc, stack_seg);
    acc = (uint16_t)(work_word);
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x9A5AU, 0x5D8U)));
    hi_word = (uint16_t)(mem_rd16(0x9A5AU, 0x5DAU));
    mask_val = (uint16_t)(acc);
    flag_bits = (uint16_t)(hi_word);
L_0248:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x60U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x60U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(0xFFFFU)) goto L_0255;
    goto L_0394;
L_0255:
    src_off = (uint16_t)(mask_val);
    dst_off = (uint16_t)(mem_rd16(data_seg, src_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9A5AU, 0x5DCU)));
    data_seg = (uint16_t)(mem_rd16(0x9A5AU, 0x5DEU));
    acc = (uint16_t)((uint16_t)(uintptr_t)&pos_val);
    acc = str_copy(acc, stack_seg, mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    acc = (uint16_t)((uint16_t)(uintptr_t)&span_val);
    acc = dtex_dispatch_state_init(acc, stack_seg);
    mask_val = (uint16_t)((uint16_t)(mask_val) + (uint16_t)(2U));
    goto L_0248;
L_028F:
    dst_off = (uint16_t)(mem_rd16(0x9A5AU, 0x5C4U));
    data_seg = mem_rd16(0x9A5AU, (uint16_t)(0x5C4U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x45U), (uint8_t)(LO_BYTE(acc)));
    dst_off = (uint16_t)(mem_rd16(0x9A5AU, 0x5C8U));
    data_seg = mem_rd16(0x9A5AU, (uint16_t)(0x5C8U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    SET_LO(res_code, LO_BYTE(acc));
    dst_off = (uint16_t)(mem_rd16(0x9A5AU, 0x5CCU));
    data_seg = mem_rd16(0x9A5AU, (uint16_t)(0x5CCU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x43U), (uint8_t)(LO_BYTE(acc)));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&byte_val);
    dst_off = (uint16_t)(mem_rd16(0x9A5AU, 0x5C0U));
    data_seg = mem_rd16(0x9A5AU, (uint16_t)(0x5C0U + 2U));
    acc = common_rom_e082_0000_fn(mem_rd16(data_seg, dst_off), acc, stack_seg, acc, acc);
L_02C8:
    acc = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0x9A5AU, 0x5C0U));
    data_seg = mem_rd16(0x9A5AU, (uint16_t)(0x5C0U + 2U));
    acc = common_diag_report_status(mem_rd16(data_seg, dst_off), acc, mem_rd16(0x9A5AU, 0x5FCU), mem_rd16(0x9A5AU, 0x5FEU));
    slot_val = (uint16_t)(acc);
    chk_word = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x58U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x58U) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x4U))) != (uint8_t)(0xFCU)) goto L_02F9;
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x5U))) == (uint8_t)(2U)) goto L_0316;
L_02F9:
    acc = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(0x9A5AU, 0x5C0U));
    data_seg = mem_rd16(0x9A5AU, (uint16_t)(0x5C0U + 2U));
    acc = common_diag_check_abort(mem_rd16(data_seg, dst_off), acc, mem_rd16(0x9A5AU, 0x5FCU), mem_rd16(0x9A5AU, 0x5FEU));
L_0316:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x58U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x58U) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x6U)));
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x65U), (uint8_t)(LO_BYTE(acc)));
    SET_HI(acc, 0U);
    if ((uint16_t)(acc) == (uint16_t)(4U)) goto L_0362;
    acc = (uint16_t)(slot_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(7U));
    acc = str_len(acc, chk_word);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0362;
    acc = (uint16_t)(slot_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(7U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&pos_val);
    acc = str_copy(acc, stack_seg, acc, chk_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&span_val);
    acc = dtex_dispatch_state_init(acc, stack_seg);
L_0362:
    acc = common_ui_draw_field(slot_val, chk_word);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(8U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&bound_val);
    dst_off = (uint16_t)(mem_rd16(0x9A5AU, 0x5C0U));
    data_seg = mem_rd16(0x9A5AU, (uint16_t)(0x5C0U + 2U));
    acc = common_rom_e082_0000_fn(mem_rd16(data_seg, dst_off), acc, stack_seg, acc, acc);
    if ((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp - 0x65U))) != (uint8_t)(1U)) goto L_0394;
    goto L_02C8;
L_0394:
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = (uint16_t)(1U);
    acc = dtex_dispatch_state_reset(acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    dst_off = (uint16_t)(mem_rd16(0x9A5AU, 0x5CCU));
    data_seg = mem_rd16(0x9A5AU, (uint16_t)(0x5CCU + 2U));
    dst_off = (uint16_t)(mem_rd16(0x9A5AU, 0x5C8U));
    data_seg = mem_rd16(0x9A5AU, (uint16_t)(0x5C8U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x9A5AU, 0x5C4U));
    data_seg = mem_rd16(0x9A5AU, (uint16_t)(0x5C4U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x9A5AU, 0x5C0U));
    data_seg = mem_rd16(0x9A5AU, (uint16_t)(0x5C0U + 2U));
    acc = dfw_handle_operation_setup(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), acc, stack_seg);
    SET_LO(acc, LO_BYTE(tmp_word));
    /* cwde  */
    acc = dfw_process_entry(acc);
    if ((uint16_t)(acc) == (uint16_t)(1U)) goto L_03E3;
    goto L_0475;
L_03E3:
    acc = (uint16_t)((uint16_t)(uintptr_t)&ptr_off);
    acc = str_copy(acc, stack_seg, mem_rd16(0x9A5AU, 0x600U), mem_rd16(0x9A5AU, 0x602U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    dst_off = (uint16_t)(mem_rd16(0x9A5AU, 0x5C0U));
    data_seg = mem_rd16(0x9A5AU, (uint16_t)(0x5C0U + 2U));
    acc = dfw_process_entry_init(mem_rd16(data_seg, dst_off), acc, stack_seg);
    SET_LO(acc, LO_BYTE(cur_val));
    SET_LO(buf_seg, LO_BYTE(acc));
    dst_off = (uint16_t)(mem_rd16(0x9A5AU, 0x5C4U));
    data_seg = mem_rd16(0x9A5AU, (uint16_t)(0x5C4U + 2U));
    acc = dfw_set_param_word(mem_rd16(data_seg, dst_off));
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x9BU), (uint8_t)(LO_BYTE(acc)));
    dst_off = (uint16_t)(mem_rd16(0x9A5AU, 0x5C8U));
    data_seg = mem_rd16(0x9A5AU, (uint16_t)(0x5C8U + 2U));
    acc = dfw_set_param_word(mem_rd16(data_seg, dst_off));
    SET_LO(buf_off, LO_BYTE(acc));
    dst_off = (uint16_t)(mem_rd16(0x9A5AU, 0x5CCU));
    data_seg = mem_rd16(0x9A5AU, (uint16_t)(0x5CCU + 2U));
    acc = dfw_set_param_word(mem_rd16(data_seg, dst_off));
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x99U), (uint8_t)(LO_BYTE(acc)));
    SET_LO(acc, LO_BYTE(tmp_word));
    SET_LO(step_val, LO_BYTE(acc));
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x97U), (uint8_t)(0U));
    acc = (uint16_t)(0xBU);
    acc = dtex_process_entry_start(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&ptr_off);
    acc = dtex_dispatch_state_init(acc, stack_seg);
L_0475:
    acc = (uint16_t)(3U);
    acc = dtex_process_entry_start(acc);
L_0481:
    dst_off = (uint16_t)(mem_rd16(0x9A5AU, 0x5E0U));
    data_seg = mem_rd16(0x9A5AU, (uint16_t)(0x5E0U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) goto L_049F;
    acc = vrtx_qsignal(acc);
    dst_off = (uint16_t)(mem_rd16(0x9A5AU, 0x5E0U));
    data_seg = mem_rd16(0x9A5AU, (uint16_t)(0x5E0U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xFFFFU));
L_049F:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&active_id);
    dst_off = (uint16_t)(mem_rd16(0x9A5AU, 0x5E4U));
    data_seg = mem_rd16(0x9A5AU, (uint16_t)(0x5E4U + 2U));
    acc = common_ipc_recv_msg(mem_rd16(data_seg, dst_off), acc, stack_seg, acc, acc);
    row_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(frame_bp - 0x63U));
    acc = (uint16_t)(0x4202U);
    acc = io_in8_ptr(acc, acc, stack_seg);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x63U), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp - 0x63U))) & (uint8_t)(1U)));
    if ((uint16_t)(row_val) != (uint16_t)(0U)) goto L_04DE;
    if ((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp - 0x63U))) != (uint8_t)(1U)) goto L_049F;
L_04DE:
    if ((uint16_t)(row_val) != (uint16_t)(1U)) goto L_04FE;
    dst_off = (uint16_t)(mem_rd16(0x9A5AU, 0x5E0U));
    data_seg = mem_rd16(0x9A5AU, (uint16_t)(0x5E0U + 2U));
    acc = (uint16_t)(active_id);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    acc = dtex_dispatch_state_close(retry_cnt, match_flag, 0U);
    goto L_051D;
L_04FE:
    acc = (uint16_t)((uint16_t)(uintptr_t)&col_val);
    acc = (uint16_t)(0x4206U);
    acc = io_in8_ptr(acc, acc, stack_seg);
    SET_LO(acc, LO_BYTE(col_val));
    SET_HI(acc, 0U);
    acc = dtex_dispatch_state_start(acc);
L_051D:
    SET_LO(len_val, LO_BYTE(acc));
    SET_LO(acc, LO_BYTE(len_val));
    SET_HI(acc, 0U);
    acc = dtex_dispatch_state_update(acc);
    if ((uint8_t)(LO_BYTE(len_val)) != (uint8_t)(0xDU)) goto L_058D;
    dst_off = (uint16_t)(mem_rd16(0x9A5AU, 0x5E8U));
    data_seg = mem_rd16(0x9A5AU, (uint16_t)(0x5E8U + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x72U)) goto L_0579;
    acc = (uint16_t)(1U);
    acc = diag_scr_exec_routine_init(mem_rd16(0x9A5AU, 0x5C0U), mem_rd16(0x9A5AU, 0x5C2U), mem_rd16(0x9A5AU, 0x5C4U), mem_rd16(0x9A5AU, 0x5C6U), mem_rd16(0x9A5AU, 0x5C8U));
    mode_val = (uint16_t)(1U);
    goto L_0581;
L_0579:
    acc = DMM_find_next_failure();
    mode_val = (uint16_t)(acc);
L_0581:
    acc = (uint16_t)(4U);
    acc = dtex_dispatch_state(acc);
L_058D:
    if ((uint8_t)(LO_BYTE(len_val)) == (uint8_t)(0x58U)) goto L_059C;
    if ((uint8_t)(LO_BYTE(len_val)) == (uint8_t)(0xDU)) goto L_059C;
    goto L_0481;
L_059C:
    if ((uint8_t)(LO_BYTE(len_val)) == (uint8_t)(0x58U)) goto L_05A5;
    goto L_019F;
L_05A5:
    acc = dtex_process_entry_open();
    acc = (uint16_t)(4U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    (void)flag_bits;
    return acc;
}

/**
 * @brief Diagnostic error log: Dispatch operation via switch jump table (config)
 * @address 9ACA:0000 (phys 0x9ACA0, 404 bytes)
 */
uint16_t dmm_log_dispatch_state_config(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9ACAU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t stack_sp = 0U;

    if ((uint16_t)(mode_arg) == (uint16_t)(0x15U)) goto L_0023;
    dst_off = (uint16_t)(mem_rd16(0x9ACAU, 0x194U));
    data_seg = mem_rd16(0x9ACAU, (uint16_t)(0x194U + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0xDAU))) != (uint8_t)(0x33U)) goto L_0023;
    acc = (uint16_t)(0x15U);
    acc = dtex_sched_exec_routine_reset(acc);
L_0023:
    dst_off = (uint16_t)(mem_rd16(0x9ACAU, 0x194U));
    data_seg = mem_rd16(0x9ACAU, (uint16_t)(0x194U + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x116U))) != (uint8_t)(0x33U)) goto L_003B;
    acc = (uint16_t)(0x1BU);
    acc = dtex_sched_exec_routine_reset(acc);
L_003B:
    if ((uint16_t)(mode_arg) != (uint16_t)(0x1AU)) goto L_0078;
    dst_off = (uint16_t)(mem_rd16(0x9ACAU, 0x198U));
    data_seg = mem_rd16(0x9ACAU, (uint16_t)(0x198U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_0061;
    dst_off = (uint16_t)(mem_rd16(0x9ACAU, 0x194U));
    data_seg = mem_rd16(0x9ACAU, (uint16_t)(0x194U + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x10CU), (uint8_t)(0x33U));
    acc = dmm_diagnostic();
    acc = dmm_log_exec_routine_reset();
    goto L_0081;
L_0061:
    dst_off = (uint16_t)(mem_rd16(0x9ACAU, 0x198U));
    data_seg = mem_rd16(0x9ACAU, (uint16_t)(0x198U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    acc = (uint16_t)(6U);
    acc = dmm_copy_text_field_init(acc);
    goto L_0081;
L_0078:
    dst_off = (uint16_t)(mem_rd16(0x9ACAU, 0x198U));
    data_seg = mem_rd16(0x9ACAU, (uint16_t)(0x198U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
L_0081:
    if ((uint16_t)(mode_arg) != (uint16_t)(0x1CU)) goto L_0090;
    dst_off = (uint16_t)(mem_rd16(0x9ACAU, 0x19CU));
    data_seg = mem_rd16(0x9ACAU, (uint16_t)(0x19CU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
    goto L_00B0;
L_0090:
    dst_off = (uint16_t)(mem_rd16(0x9ACAU, 0x19CU));
    data_seg = mem_rd16(0x9ACAU, (uint16_t)(0x19CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(5U)) goto L_00A7;
    if ((uint16_t)(mode_arg) != (uint16_t)(0x1DU)) goto L_00A7;
    acc = dmm_handle_operation_update();
L_00A7:
    dst_off = (uint16_t)(mem_rd16(0x9ACAU, 0x19CU));
    data_seg = mem_rd16(0x9ACAU, (uint16_t)(0x19CU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
L_00B0:
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    if ((uint16_t)(acc) <= (uint16_t)(0x23U)) goto L_00BC;
    goto L_016E;
L_00BC:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_0190;
        case 1U: goto L_016E;
        case 2U: goto L_016E;
        case 3U: goto L_016E;
        case 4U: goto L_016E;
        case 5U: goto L_016E;
        case 6U: goto L_016E;
        case 7U: goto L_016E;
        case 8U: goto L_016E;
        case 9U: goto L_016E;
        case 10U: goto L_016E;
        case 11U: goto L_016E;
        case 12U: goto L_016E;
        case 13U: goto L_016E;
        case 14U: goto L_016E;
        case 15U: goto L_016E;
        case 16U: goto L_016E;
        case 17U: goto L_016E;
        case 18U: goto L_016E;
        case 19U: goto L_016E;
        case 20U: goto L_016E;
        case 21U: goto L_016E;
        case 22U: goto L_016E;
        case 23U: goto L_0128;
        case 24U: goto L_0146;
        case 25U: goto L_0157;
        case 26U: goto L_0160;
        case 27U: goto L_0190;
        case 28U: goto L_016E;
        case 29U: goto L_0190;
        case 30U: goto L_0167;
        case 31U: goto L_0121;
        case 35U: goto L_011A;
        default: break;
    }
    mem_wr16(stack_seg, (uint16_t)(frame_bp + 0x1U), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1U))) + (uint16_t)(frame_bp)));
    /* outsb dx, byte ptr [si] */
    mem_wr16(stack_seg, (uint16_t)(frame_bp + 0x1U), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1U))) + (uint16_t)(frame_bp)));
    /* outsb dx, byte ptr [si] */
    mem_wr16(stack_seg, (uint16_t)(frame_bp + 0x1U), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1U))) + (uint16_t)(frame_bp)));
    /* outsb dx, byte ptr [si] */
    mem_wr16(stack_seg, (uint16_t)(frame_bp + 0x1U), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1U))) + (uint16_t)(frame_bp)));
    /* outsb dx, byte ptr [si] */
    mem_wr16(stack_seg, (uint16_t)(frame_bp + 0x1U), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1U))) + (uint16_t)(frame_bp)));
    /* outsb dx, byte ptr [si] */
    mem_wr16(stack_seg, (uint16_t)(frame_bp + 0x1U), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1U))) + (uint16_t)(frame_bp)));
    /* outsb dx, byte ptr [si] */
    mem_wr16(stack_seg, (uint16_t)(frame_bp + 0x1U), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1U))) + (uint16_t)(frame_bp)));
    /* outsb dx, byte ptr [si] */
    mem_wr16(stack_seg, (uint16_t)(frame_bp + 0x1U), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1U))) + (uint16_t)(frame_bp)));
    /* outsb dx, byte ptr [si] */
    mem_wr16(stack_seg, (uint16_t)(frame_bp + 0x1U), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1U))) + (uint16_t)(frame_bp)));
    /* outsb dx, byte ptr [si] */
    mem_wr16(stack_seg, (uint16_t)(frame_bp + 0x1U), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1U))) + (uint16_t)(frame_bp)));
    /* outsb dx, byte ptr [si] */
    mem_wr16(stack_seg, (uint16_t)(frame_bp + 0x1U), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1U))) + (uint16_t)(frame_bp)));
    /* outsb dx, byte ptr [si] */
    mem_wr16(data_seg, (uint16_t)(base + src_off), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off))) + (uint16_t)(frame_bp)));
    mem_wr16(stack_seg, (uint16_t)(frame_bp + 0x1U), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1U))) + (uint16_t)(acc)));
    mem_wr16(data_seg, (uint16_t)(base + src_off + 0x1U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off + 0x1U))) + (uint16_t)(stack_sp)));
    mem_wr16(stack_seg, (uint16_t)(frame_bp + 0x1U), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1U))) + (uint16_t)(frame_bp)));
    mem_wr16(data_seg, (uint16_t)(base + 0x1U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + 0x1U))) + (uint16_t)(stack_sp)));
    mem_wr16(data_seg, (uint16_t)(base + dst_off), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + dst_off))) & (uint16_t)(acc)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(0xD01U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + (uint16_t)(count)));
    mem_wr16(stack_seg, (uint16_t)(frame_bp + src_off), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + src_off))) + (uint16_t)(base)));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(dst_off));
    if ((uint16_t)(dst_off) == 0U) goto L_011A;
    acc = dmm_dispatch_state_init(dst_off);
L_0115:
    goto L_0190;
L_011A:
    acc = dtex_sched_exec_routine_setup();
    goto L_0190;
L_0121:
    acc = dmm_date_etime();
    goto L_0190;
L_0128:
    acc = dmm_log_failures_found_subsystems();
L_012D:
    acc = (uint16_t)(0U);
    acc = dmm_dispatch_state_config(acc);
    dst_off = (uint16_t)(mem_rd16(0x9ACAU, 0x1A0U));
    data_seg = mem_rd16(0x9ACAU, (uint16_t)(0x1A0U + 2U));
    acc = dtex_sched_off(mem_rd16(data_seg, dst_off));
    goto L_0115;
L_0146:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2AU);
L_014C:
    acc = dtex_sched_dispatch_state_reset(acc, acc);
    goto L_0190;
L_0157:
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x20U);
    goto L_014C;
L_0160:
    acc = acq_menu_format_hw_mode();
    goto L_012D;
L_0167:
    acc = diag_scr_process_entry_reset();
    goto L_0190;
L_016E:
    acc = dtex_sched_exec_routine_reset(mode_arg);
    if ((uint16_t)(mode_arg) != (uint16_t)(0x15U)) goto L_0190;
    dst_off = (uint16_t)(mem_rd16(0x9ACAU, 0x194U));
    data_seg = mem_rd16(0x9ACAU, (uint16_t)(0x194U + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0xDAU))) != (uint8_t)(0x33U)) goto L_0190;
    acc = dmm_log_dispatch_state_close();
L_0190:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    return acc;
}

/**
 * @brief Diagnostic error log: Dispatch operation via switch jump table (open)
 * @address 9AE5:0000 (phys 0x9AE50, 351 bytes)
 */
uint16_t dmm_log_dispatch_state_open(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9AE5U;
    uint16_t extra_seg = 0x9AE5U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    state_val = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = dfw_handle_operation_setup(mode_arg, flags_arg, idx_arg, val_arg, acc, stack_seg);
    SET_LO(acc, LO_BYTE(cur_val));
    /* cwde  */
    base = (uint16_t)(0x3EU);
    count = (uint16_t)(5U);
L_0030:
    base = (uint16_t)((uint16_t)(base) + 1U);
    base = (uint16_t)((uint16_t)(base) + 1U);
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_0030;
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(0x9AE5U, base))) goto L_003C;
    goto L_00F2;
L_003C:
    return indirect_call_near(0x9AE5U, mem_rd16(0x9AE5U, (uint16_t)(base + 0xAU)));
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) & (uint8_t)(LO_BYTE(acc))));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) - (uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0x3000U));
    mem_wr8(data_seg, base, (uint8_t)((uint8_t)(mem_rd8(data_seg, base)) + (uint8_t)(HI_BYTE(base))));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(HI_BYTE(acc)));
    mem_wr8(data_seg, (uint16_t)(src_off - 0x3200U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(src_off - 0x3200U))) + (uint8_t)(HI_BYTE(base))));
    mem_wr8(data_seg, src_off, (uint8_t)((uint8_t)(mem_rd8(data_seg, src_off)) + (uint8_t)(LO_BYTE(hi_word))));
    mem_fill8(extra_seg, dst_off, LO_BYTE(acc), 1U);
    mem_wr8(data_seg, 0x3EC5U, (uint8_t)((uint8_t)(mem_rd8(data_seg, 0x3EC5U)) + (uint8_t)(HI_BYTE(count))));
    /* pushaw  */
    mem_wr16(stack_seg, (uint16_t)(frame_bp + dst_off + 0x3D05U), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off + 0x3D05U))) + (uint16_t)(count)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off))));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0086;
    if ((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xFU))) == (uint16_t)(0U)) goto L_0086;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x12U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    if ((uint16_t)(acc) > (uint16_t)(5U)) goto L_0094;
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0094;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(5U));
    state_val = (uint16_t)(1U);
    goto L_0094;
L_0086:
    if ((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xFU))) == (uint16_t)(0U)) goto L_0094;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x12U) + 2U));
    acc = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xFU)));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
L_0094:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x12U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    if ((uint16_t)(acc) < (uint16_t)(5U)) goto L_00A2;
    goto L_0134;
L_00A2:
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(5U));
    goto L_012F;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x12U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    if ((uint16_t)(acc) >= (uint16_t)(4U)) goto L_0134;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(4U));
    goto L_012F;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x12U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    if ((uint16_t)(acc) >= (uint16_t)(3U)) goto L_0134;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(3U));
    goto L_012F;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x12U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    if ((uint16_t)(acc) >= (uint16_t)(2U)) goto L_0134;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(2U));
    goto L_012F;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x12U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    if ((uint16_t)(acc) >= (uint16_t)(1U)) goto L_0134;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(1U));
    goto L_012F;
L_00F2:
    SET_LO(acc, LO_BYTE(cur_val));
    /* cwde  */
    acc = dfw_process_entry(acc);
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0134;
    dst_off = (uint16_t)(mem_rd16(0x9AE5U, 0x160U));
    data_seg = mem_rd16(0x9AE5U, (uint16_t)(0x160U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(3U)) goto L_0117;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x12U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
    goto L_011F;
L_0117:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x12U) + 2U));
    acc = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xFU)));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
L_011F:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x12U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    if ((uint16_t)(acc) >= (uint16_t)(6U)) goto L_0134;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(6U));
L_012F:
    state_val = (uint16_t)(1U);
L_0134:
    if ((uint16_t)(state_val) == (uint16_t)(0U)) goto L_0159;
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = dmm_log_dispatch_state(mode_arg, flags_arg, idx_arg, val_arg, cmd_arg, chan_arg);
L_0159:
    return acc;
}

/**
 * @brief Diagnostic error log: Dispatch operation via switch jump table (close)
 * @address 9AFC:0000 (phys 0x9AFC0, 432 bytes)
 */
uint16_t dmm_log_dispatch_state_close(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9AFCU;
    uint16_t extra_seg = 0x9AFCU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;

    acc = bank0_nvram_init();
    acc = (uint16_t)(4U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    dst_off = (uint16_t)(mem_rd16(0x9AFCU, 0x1B0U));
    data_seg = mem_rd16(0x9AFCU, (uint16_t)(0x1B0U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x9AFCU, 0x1B4U));
    data_seg = mem_rd16(0x9AFCU, (uint16_t)(0x1B4U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x9AFCU, 0x1B8U));
    data_seg = mem_rd16(0x9AFCU, (uint16_t)(0x1B8U + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0xB2U))) != (uint8_t)(0x33U)) goto L_0041;
    acc = dmm_handle_operation_config();
L_0041:
    dst_off = (uint16_t)(mem_rd16(0x9AFCU, 0x1BCU));
    data_seg = mem_rd16(0x9AFCU, (uint16_t)(0x1BCU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) > (uint16_t)(3U)) goto L_00B9;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 1U: goto L_007E;
        case 2U: goto L_0099;
        case 3U: goto L_00A5;
        default: break;
    }
    src_off = (uint16_t)(0U);
    mem_wr8(stack_seg, frame_bp, (uint8_t)((uint8_t)(mem_rd8(stack_seg, frame_bp)) + (uint8_t)(HI_BYTE(base))));
    /* cdq  */
    mem_wr8(data_seg, (uint16_t)(dst_off - 0x6600U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off - 0x6600U))) + (uint8_t)(HI_BYTE(acc))));
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) + (uint8_t)(LO_BYTE(acc))));
    mem_wr8(data_seg, (uint16_t)(base + dst_off - 0x3AD2U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + dst_off - 0x3AD2U))) & (uint8_t)(LO_BYTE(base))));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + dst_off)));
    extra_seg = mem_rd16(data_seg, (uint16_t)((uint16_t)(base + dst_off) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    dst_off = (uint16_t)(mem_rd16(0x9AFCU, 0x1C0U));
    data_seg = mem_rd16(0x9AFCU, (uint16_t)(0x1C0U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    acc = dmm_dispatch_state_setup();
    acc = dmm_handle_operation();
    goto L_00B9;
L_007E:
    acc = dmm_exec_routine_open();
    dst_off = (uint16_t)(mem_rd16(0x9AFCU, 0x1C8U));
    data_seg = mem_rd16(0x9AFCU, (uint16_t)(0x1C8U + 2U));
L_0088:
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    dst_off = (uint16_t)(mem_rd16(0x9AFCU, 0x1C0U));
    data_seg = mem_rd16(0x9AFCU, (uint16_t)(0x1C0U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    acc = dmm_dispatch_state_setup();
    goto L_00B9;
L_0099:
    acc = dmm_exec_routine_config();
    dst_off = (uint16_t)(mem_rd16(0x9AFCU, 0x1CCU));
    data_seg = mem_rd16(0x9AFCU, (uint16_t)(0x1CCU + 2U));
    goto L_0088;
L_00A5:
    acc = dmm_exec_routine_close();
    dst_off = (uint16_t)(mem_rd16(0x9AFCU, 0x1D0U));
    data_seg = mem_rd16(0x9AFCU, (uint16_t)(0x1D0U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    dst_off = (uint16_t)(mem_rd16(0x9AFCU, 0x1C0U));
    data_seg = mem_rd16(0x9AFCU, (uint16_t)(0x1C0U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
L_00B9:
    acc = (uint16_t)(4U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    dst_off = (uint16_t)(mem_rd16(0x9AFCU, 0x1B4U));
    data_seg = mem_rd16(0x9AFCU, (uint16_t)(0x1B4U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(2U)) goto L_00E5;
    acc = (uint16_t)(0x32U);
    acc = (uint16_t)(4U);
    acc = dmm_running(acc, acc);
L_00E5:
    dst_off = (uint16_t)(mem_rd16(0x9AFCU, 0x1B4U));
    data_seg = mem_rd16(0x9AFCU, (uint16_t)(0x1B4U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(3U)) goto L_0121;
    dst_off = (uint16_t)(mem_rd16(0x9AFCU, 0x1B8U));
    data_seg = mem_rd16(0x9AFCU, (uint16_t)(0x1B8U + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0xB2U))) != (uint8_t)(0x33U)) goto L_0121;
    acc = (uint16_t)(1U);
    acc = beeper_alert(acc);
    acc = (uint16_t)(0x1F4U);
    acc = vrtx_delay_ms(acc);
    acc = (uint16_t)(1U);
    acc = beeper_alert(acc);
L_0121:
    dst_off = (uint16_t)(mem_rd16(0x9AFCU, 0x1B8U));
    data_seg = mem_rd16(0x9AFCU, (uint16_t)(0x1B8U + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0xBCU))) != (uint8_t)(0x33U)) goto L_01AA;
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0xC6U))) != (uint8_t)(0x33U)) goto L_018A;
    cur_val = (uint16_t)(0U);
L_0139:
    if ((int16_t)(cur_val) >= (int16_t)(0xDU)) goto L_0169;
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9AFCU, 0x1D4U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9AFCU, 0x1B8U)));
    data_seg = (uint16_t)(mem_rd16(0x9AFCU, 0x1BAU));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x8U))) == (uint8_t)(0x30U)) goto L_0164;
    acc = dmm_pass(cur_val);
L_0164:
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_0139;
L_0169:
    src_off = (uint16_t)(mem_rd16(0x9AFCU, 0x1D6U));
    extra_seg = mem_rd16(0x9AFCU, (uint16_t)(0x1D6U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x9AFCU, 0x1C0U));
    data_seg = mem_rd16(0x9AFCU, (uint16_t)(0x1C0U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(extra_seg, src_off))) goto L_0199;
    acc = dtex_sched_dispatch_state_setup(acc);
    acc = dmm_dispatch_state_setup();
    goto L_0199;
L_018A:
    dst_off = (uint16_t)(mem_rd16(0x9AFCU, 0x1C0U));
    data_seg = mem_rd16(0x9AFCU, (uint16_t)(0x1C0U + 2U));
    acc = dmm_pass(mem_rd16(data_seg, dst_off));
L_0199:
    dst_off = (uint16_t)(mem_rd16(0x9AFCU, 0x1B8U));
    data_seg = mem_rd16(0x9AFCU, (uint16_t)(0x1B8U + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0xB2U))) != (uint8_t)(0x33U)) goto L_01AA;
    acc = dmm_handle_operation_config();
L_01AA:
    (void)hi_word;
    return acc;
}

/**
 * @brief Diagnostic error log: Compute 80287 floating-point parameter value
 * @address 9B1A:0020 (phys 0x9B1C0, 49 bytes)
 */
uint16_t dmm_log_calc_fpu_value(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t data_seg = 0x9B1AU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    (void)mode_arg;

    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x6U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x6U) + 2U));
    fpu_wait();
    fpu_push(fpu_rd_f32(data_seg, base));
    fpu_wait();
    fpu_wait(); /* fxam  */
    fpu_wait();
    cur_val = (uint16_t)(fpu_status_word());
    fpu_wait();
    fpu_wait();
    (void)fpu_pop();
    acc = (uint16_t)(cur_val);
    SET_LO(base, HI_BYTE(acc));
    base = (uint16_t)((uint16_t)(base) & (uint16_t)(7U));
    SET_HI(acc, (uint8_t)(HI_BYTE(acc)) & (uint8_t)(0x40U));
    SET_HI(acc, (uint8_t)(HI_BYTE(acc)) >> ((3U) & 0x1FU));
    SET_LO(base, (uint8_t)(LO_BYTE(base)) | (uint8_t)(HI_BYTE(acc)));
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0x9B1AU, base));
    return acc;
}
