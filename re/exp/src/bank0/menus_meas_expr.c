/**
 * @file menus_meas_expr.c
 * @brief Tektronix 11801 Executive Processor (EXP Bank 0) — Measurement, Trigger, Timebase & Expression Menus.
 *
 * Idiomatic C99 reconstruction of all Softkey, Vertical, Trigger, Measurement, Probe, Timebase,
 * Expression, Math, and Reference menu handlers in ROM 0xB4010..0xC005F.
 *
 * Functions reconstructed in this module: 257
 */

#include "bank0_internal.h"

/**
 * @brief Softkey menu framework: Dispatch operation via switch jump table
 * @address B401:0000 (phys 0xB4010, 411 bytes)
 */
uint16_t menu_sk_dispatch_state(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB401U;
    uint16_t extra_seg = 0xB401U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    dst_off = (uint16_t)(mem_rd16(0xB401U, 0x83CU));
    data_seg = mem_rd16(0xB401U, (uint16_t)(0x83CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    if ((uint16_t)(acc) <= (uint16_t)(0x14U)) goto L_001C;
    goto L_0195;
L_001C:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 1U: goto L_0058;
        case 2U: goto L_007D;
        case 3U: goto L_0089;
        case 4U: goto L_0091;
        case 5U: goto L_009D;
        case 6U: goto L_00A2;
        case 7U: goto L_00AE;
        case 8U: goto L_00DB;
        case 9U: goto L_00DB;
        case 10U: goto L_00DB;
        case 11U: goto L_00DB;
        case 12U: goto L_00DB;
        case 13U: goto L_00DB;
        case 14U: goto L_00DB;
        case 15U: goto L_00DB;
        case 16U: goto L_00DB;
        case 17U: goto L_00DB;
        case 18U: goto L_0106;
        case 19U: goto L_013A;
        case 20U: goto L_0188;
        default: break;
    }
    dst_off = (uint16_t)((uint16_t)(dst_off) - 1U);
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) + (uint8_t)(LO_BYTE(base))));
    if ((int8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) >= (int8_t)(0U)) goto L_002B;
L_002B:
    mem_wr16(data_seg, (uint16_t)(base + src_off), (uint16_t)(acc));
    { uint16_t swap_tmp = (uint16_t)(count); count = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    mem_wr8(data_seg, (uint16_t)(dst_off - 0x5E00U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off - 0x5E00U))) + (uint8_t)(LO_BYTE(base))));
    SET_LO(state_val, (uint8_t)(LO_BYTE(state_val)) + (uint8_t)(HI_BYTE(count)));
    SET_LO(base, (uint8_t)(LO_BYTE(base)) + (uint8_t)(LO_BYTE(base)));
    SET_LO(base, (uint8_t)(LO_BYTE(base)) + (uint8_t)(LO_BYTE(base)));
    SET_LO(base, (uint8_t)(LO_BYTE(base)) + (uint8_t)(LO_BYTE(base)));
    SET_LO(base, (uint8_t)(LO_BYTE(base)) + (uint8_t)(LO_BYTE(base)));
    SET_LO(base, (uint8_t)(LO_BYTE(base)) + (uint8_t)(LO_BYTE(base)));
    SET_LO(base, (uint8_t)(LO_BYTE(base)) + (uint8_t)(LO_BYTE(base)));
    SET_LO(base, (uint8_t)(LO_BYTE(base)) + (uint8_t)(LO_BYTE(base)));
    SET_LO(base, (uint8_t)(LO_BYTE(base)) + (uint8_t)(LO_BYTE(base)));
    SET_LO(base, (uint8_t)(LO_BYTE(base)) + (uint8_t)(LO_BYTE(base)));
    mem_wr8(data_seg, 0x3A01U, (uint8_t)((uint8_t)(mem_rd8(data_seg, 0x3A01U)) + (uint8_t)(LO_BYTE(acc))));
    mem_wr16(data_seg, (uint16_t)(base + src_off - 0x3AFFU), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off - 0x3AFFU))) + (uint16_t)(count)));
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off - 0x3AFFU))) <= (int16_t)(0U)) return acc;
    acc = (uint16_t)(cur_val);
    goto L_0193;
L_0058:
    if (((mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x1U))) & (0x10U)) != 0U) return acc;
    acc = (uint16_t)(8U);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFFFU));
    acc = (uint16_t)(0x852U);
    acc = common_rom_f7de_00cb_fn(acc, 0xB401U, acc, acc);
L_0077:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    goto L_0193;
L_007D:
    acc = (uint16_t)(cur_val);
    SET_LO(count, 4U);
    acc = (uint16_t)((uint16_t)(acc) >> ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(7U));
    goto L_0077;
L_0089:
    acc = (uint16_t)(cur_val);
L_008C:
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFU));
    goto L_0077;
L_0091:
    acc = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x1U)));
    SET_LO(count, 5U);
    acc = (uint16_t)((uint16_t)(acc) >> ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(3U));
    goto L_0077;
L_009D:
    acc = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x1U)));
    goto L_008C;
L_00A2:
    acc = (uint16_t)(cur_val);
    SET_LO(count, 7U);
    acc = (uint16_t)((uint16_t)(acc) >> ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(1U));
    goto L_0077;
L_00AE:
    dst_off = (uint16_t)(mem_rd16(0xB401U, 0x840U));
    data_seg = mem_rd16(0xB401U, (uint16_t)(0x840U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_00BD;
    base = (uint16_t)(2U);
    goto L_00BF;
L_00BD:
    base = (uint16_t)(0U);
L_00BF:
    acc = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x1U)));
    SET_LO(count, 7U);
    acc = (uint16_t)((uint16_t)(acc) >> ((LO_BYTE(count)) & 0x1FU));
    src_off = (uint16_t)(acc);
    src_off = (uint16_t)((uint16_t)(src_off) & (uint16_t)(1U));
    src_off = (uint16_t)((uint16_t)(src_off) | (uint16_t)(base));
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(0xB401U, (uint16_t)(src_off + 0x8FCU)));
    goto L_0193;
L_00DB:
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFU));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB401U, 0x848U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    count = (uint16_t)(acc);
    src_off = (uint16_t)(mode_arg);
    src_off = (uint16_t)((uint16_t)(src_off) - (uint16_t)(9U));
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(mem_rd16(0xB401U, 0x844U)));
    extra_seg = (uint16_t)(mem_rd16(0xB401U, 0x846U));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(count));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x2U)));
    goto L_0193;
L_0106:
    acc = (uint16_t)(8U);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFU));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB401U, 0x848U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0xB401U, 0x844U)));
    hi_word = (uint16_t)(mem_rd16(0xB401U, 0x846U));
    base = (uint16_t)(acc);
    count = (uint16_t)(hi_word);
    acc = (uint16_t)(base);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(2U));
    acc = memcpy_words(flags_arg, idx_arg, acc, count, acc);
    goto L_0195;
L_013A:
    acc = (uint16_t)(8U);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFU));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB401U, 0x848U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x864U));
    hi_word = (uint16_t)(0xB401U);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFU));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB401U, 0x848U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0xB401U, 0x844U)));
    hi_word = (uint16_t)(mem_rd16(0xB401U, 0x846U));
    base = (uint16_t)(acc);
    count = (uint16_t)(hi_word);
    acc = (uint16_t)(base);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(2U));
    acc = common_rom_f7de_0113_fn(acc, count, acc, hi_word, acc);
    if ((uint16_t)(acc) != (uint16_t)(0xFFFFU)) goto L_0183;
    acc = (uint16_t)(1U);
    goto L_0077;
L_0183:
    acc = (uint16_t)(0U);
    goto L_0077;
L_0188:
    src_off = (uint16_t)(mem_rd16(0xB401U, 0x84AU));
    extra_seg = mem_rd16(0xB401U, (uint16_t)(0x84AU + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
L_0193:
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
L_0195:
    return acc;
}

/**
 * @brief Softkey menu framework: Dispatch operation via switch jump table (init)
 * @address B401:019B (phys 0xB41AB, 1050 bytes)
 */
uint16_t menu_sk_dispatch_state_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB401U;
    uint16_t extra_seg = 0xB401U;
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

    tmp_word = (uint16_t)(0U);
    loop_idx = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(0xB401U, 0x83CU));
    data_seg = mem_rd16(0xB401U, (uint16_t)(0x83CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    cur_val = (uint16_t)(acc);
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) & (uint16_t)(0xFU));
    state_val = (uint16_t)(dst_off);
    acc = (uint16_t)(1U);
    count = (uint16_t)(dst_off);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    entry_off = (uint16_t)(acc);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    if ((uint16_t)(acc) <= (uint16_t)(0x14U)) goto L_01D7;
    goto L_0536;
L_01D7:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 1U: goto L_02B1;
        case 2U: goto L_030B;
        case 3U: goto L_0380;
        case 4U: goto L_03B4;
        case 5U: goto L_03D8;
        case 6U: goto L_03FB;
        case 7U: goto L_0536;
        case 8U: goto L_043F;
        case 9U: goto L_043F;
        case 10U: goto L_043F;
        case 11U: goto L_043F;
        case 12U: goto L_043F;
        case 13U: goto L_043F;
        case 14U: goto L_043F;
        case 15U: goto L_043F;
        case 16U: goto L_0536;
        case 17U: goto L_0536;
        case 18U: goto L_04F8;
        case 19U: goto L_04E5;
        case 20U: goto L_0529;
        default: break;
    }
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off))));
    SET_LO(count, 2U);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off))));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off))) + (uint8_t)(0xB4U)));
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(acc));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(base));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(mem_rd16(data_seg, 0x3F05U)));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x3FU));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x3FU));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x3FU));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x3FU));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x3FU));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x3FU));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x3FU));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x36U));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x536U));
    carry_bit = 0U;
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xE5U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x29U));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x7EC5U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    saved_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFU));
    state_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xDU)));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFU));
    retry_cnt = (uint16_t)(acc);
    acc = (uint16_t)(saved_val);
    SET_LO(count, 4U);
    acc = (uint16_t)((uint16_t)(acc) >> ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(7U));
    match_flag = (uint16_t)(acc);
    acc = (uint16_t)(saved_val);
    SET_LO(count, 7U);
    acc = (uint16_t)((uint16_t)(acc) >> ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(1U));
    work_word = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(4U);
    acc = (uint16_t)(0U);
    acc = menu_sk_dispatch_state_init(acc, acc, acc);
    tmp_word = (uint16_t)(acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0259;
    goto L_0536;
L_0259:
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    acc = (uint16_t)(6U);
    acc = (uint16_t)(0U);
    acc = menu_sk_dispatch_state_init(acc, acc, acc);
    tmp_word = (uint16_t)(acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0277;
    goto L_0536;
L_0277:
    acc = (uint16_t)((uint16_t)(uintptr_t)&match_flag);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0U);
    acc = menu_sk_dispatch_state_init(acc, acc, acc);
    tmp_word = (uint16_t)(acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0295;
    goto L_0536;
L_0295:
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = (uint16_t)(7U);
    acc = (uint16_t)(0U);
    acc = menu_sk_dispatch_state_init(acc, acc, acc);
    tmp_word = (uint16_t)(acc);
    goto L_0536;
L_02B1:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    entry_seg = (uint16_t)(acc);
    if ((uint16_t)(entry_seg) != (uint16_t)(0xFFFU)) goto L_02E1;
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(2U);
    acc = (uint16_t)(0U);
    acc = menu_sk_dispatch_state(acc, acc, acc);
    acc = (uint16_t)(entry_seg);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(0xB401U, 0x84EU)); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    entry_seg = (uint16_t)(hi_word);
L_02E1:
    if ((int16_t)(entry_seg) >= (int16_t)(8U)) goto L_0303;
    if ((int16_t)(entry_seg) < (int16_t)(0U)) goto L_0303;
    dst_off = (uint16_t)(entry_seg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xB401U, (uint16_t)(dst_off + 0x852U)));
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFU));
    state_val = (uint16_t)(acc);
    goto L_053B;
L_0303:
    tmp_word = (uint16_t)(0xFFFDU);
    goto L_053B;
L_030B:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((int16_t)(acc) >= (int16_t)(5U)) goto L_033D;
    base = (uint16_t)(flags_arg);
    dst_off = (uint16_t)(mem_rd16(data_seg, base));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xB401U, (uint16_t)(dst_off + 0x904U)));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(entry_off));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_033D;
    dst_off = (uint16_t)(flags_arg);
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
L_032B:
    SET_LO(count, 4U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x70U));
    cur_val = (uint16_t)((uint16_t)(cur_val) & (uint16_t)(0xFF8FU));
L_0337:
    cur_val = (uint16_t)((uint16_t)(cur_val) | (uint16_t)(acc));
    goto L_053B;
L_033D:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(0xFFFU)) goto L_0378;
    acc = (uint16_t)(cur_val);
    SET_LO(count, 4U);
    acc = (uint16_t)((uint16_t)(acc) >> ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(7U));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    hi_word = (uint16_t)(0U);
    { uint16_t d = (uint16_t)(mem_rd16(0xB401U, 0x850U)); if (d != 0U) { uint32_t num = ((uint32_t)hi_word << 16) | acc; acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
L_0359:
    src_off = (uint16_t)(hi_word);
    dst_off = (uint16_t)(src_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xB401U, (uint16_t)(dst_off + 0x904U)));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(entry_off));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0374;
    acc = (uint16_t)(src_off);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(0xB401U, 0x850U)); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    goto L_0359;
L_0374:
    acc = (uint16_t)(src_off);
    goto L_032B;
L_0378:
    tmp_word = (uint16_t)(0xFFF8U);
    goto L_053B;
L_0380:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((int16_t)(acc) >= (int16_t)(7U)) goto L_03AC;
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, base));
    state_val = (uint16_t)(acc);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB401U, 0x848U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB401U, 0x844U)));
    data_seg = (uint16_t)(mem_rd16(0xB401U, 0x846U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    cur_val = (uint16_t)(acc);
    goto L_053B;
L_03AC:
    tmp_word = (uint16_t)(0xFFF9U);
    goto L_053B;
L_03B4:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((int16_t)(acc) >= (int16_t)(3U)) goto L_03D0;
    SET_LO(count, 5U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x60U));
    mem_wr16(stack_seg, (uint16_t)(frame_bp - 0x1U), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x1U))) & (uint16_t)(0xFF9FU)));
L_03CA:
    mem_wr16(stack_seg, (uint16_t)(frame_bp - 0x1U), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x1U))) | (uint16_t)(acc)));
    goto L_053B;
L_03D0:
    tmp_word = (uint16_t)(0xFFFAU);
    goto L_053B;
L_03D8:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((int16_t)(acc) >= (int16_t)(4U)) goto L_03F3;
    if (((entry_off) & (0x10U)) == 0U) goto L_03F3;
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFU));
    mem_wr16(stack_seg, (uint16_t)(frame_bp - 0x1U), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x1U))) & (uint16_t)(0xFFF0U)));
    goto L_03CA;
L_03F3:
    tmp_word = (uint16_t)(0xFFFEU);
    goto L_053B;
L_03FB:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0414;
L_0403:
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    SET_LO(count, 7U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x80U));
    cur_val = (uint16_t)((uint16_t)(cur_val) & (uint16_t)(0xFF7FU));
    goto L_0337;
L_0414:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0437;
    if ((uint16_t)(state_val) == (uint16_t)(0U)) goto L_042A;
    if ((uint16_t)(state_val) != (uint16_t)(1U)) goto L_0432;
L_042A:
    tmp_word = (uint16_t)(0xFFFBU);
    goto L_053B;
L_0432:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    goto L_0403;
L_0437:
    tmp_word = (uint16_t)(0xFFFCU);
    goto L_053B;
L_043F:
    if (((entry_off) & (0x4CU)) != 0U) goto L_0449;
    goto L_053B;
L_0449:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    fpu_wait();
    fpu_push(fpu_rd_f64(data_seg, dst_off));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x14U), fpu_pop());
    acc = (uint16_t)(state_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB401U, 0x848U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB401U, 0x844U)));
    data_seg = (uint16_t)(mem_rd16(0xB401U, 0x846U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x12U)));
    active_id = (uint16_t)(acc);
    acc = (uint16_t)(state_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB401U, 0x848U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB401U, 0x844U)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U)));
    res_code = (uint16_t)(acc);
    fpu_wait();
    fpu_push((double)(int16_t)(active_id));
    fpu_wait();
    acc = fpu_cmp(fpu_top(), fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x14U)));
    (void)fpu_pop();
    acc = fpu_status_to_flags(0xB401U);
    if (acc != 0U) goto L_049B;
    src_off = (uint16_t)(active_id);
L_0494:
    tmp_word = (uint16_t)(0xFFFFU);
    goto L_04C2;
L_049B:
    fpu_wait();
    fpu_push((double)(int16_t)(res_code));
    fpu_wait();
    acc = fpu_cmp(fpu_top(), fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x14U)));
    (void)fpu_pop();
    acc = fpu_status_to_flags();
    if (acc != 0U) goto L_04AF;
    src_off = (uint16_t)(res_code);
    goto L_0494;
L_04AF:
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x14U)));
    acc = fpu_push_double();
    acc = fpu_trunc_to_int();
    src_off = (uint16_t)(acc);
L_04C2:
    acc = (uint16_t)(state_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB401U, 0x848U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    count = (uint16_t)(acc);
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) - (uint16_t)(9U));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB401U, 0x844U)));
    data_seg = (uint16_t)(mem_rd16(0xB401U, 0x846U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(count));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(src_off));
    goto L_0536;
L_04E5:
    acc = (uint16_t)(state_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB401U, 0x848U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x864U));
    hi_word = (uint16_t)(0xB401U);
    flags_arg = (uint16_t)(acc);
    idx_arg = (uint16_t)(hi_word);
L_04F8:
    acc = (uint16_t)(8U);
    acc = (uint16_t)(state_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB401U, 0x848U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0xB401U, 0x844U)));
    hi_word = (uint16_t)(mem_rd16(0xB401U, 0x846U));
    base = (uint16_t)(acc);
    count = (uint16_t)(hi_word);
    acc = (uint16_t)(base);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(2U));
    acc = memcpy_words(acc, count, flags_arg, idx_arg, acc);
    goto L_0536;
L_0529:
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    dst_off = (uint16_t)(mem_rd16(0xB401U, 0x84AU));
    data_seg = mem_rd16(0xB401U, (uint16_t)(0x84AU + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, base));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
L_0536:
    loop_idx = (uint16_t)(0U);
L_053B:
    if ((uint16_t)(loop_idx) == (uint16_t)(0U)) goto L_05AC;
    if ((uint16_t)(tmp_word) != (uint16_t)(0U)) goto L_0579;
    acc = (uint16_t)(8U);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFFFU));
    acc = (uint16_t)(0x852U);
    acc = common_rom_f7de_00cb_fn(acc, 0xB401U, acc, acc);
    if ((int16_t)(acc) >= (int16_t)(0U)) goto L_0568;
    acc = (uint16_t)(1U);
    goto L_056A;
L_0568:
    acc = (uint16_t)(0U);
L_056A:
    SET_LO(count, 4U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x10U));
    mem_wr16(stack_seg, (uint16_t)(frame_bp - 0x1U), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x1U))) & (uint16_t)(0xFFEFU)));
    mem_wr16(stack_seg, (uint16_t)(frame_bp - 0x1U), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x1U))) | (uint16_t)(acc)));
L_0579:
    acc = (uint16_t)(state_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB401U, 0x848U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB401U, 0x844U)));
    data_seg = (uint16_t)(mem_rd16(0xB401U, 0x846U));
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x7FFFU));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) & (uint16_t)(0x8000U)));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) | (uint16_t)(acc)));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x7FFFU));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x7FFFU));
    dst_off = (uint16_t)(mem_rd16(0xB401U, 0x83CU));
    data_seg = mem_rd16(0xB401U, (uint16_t)(0x83CU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) & (uint16_t)(0x8000U)));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) | (uint16_t)(acc)));
L_05AC:
    acc = (uint16_t)(tmp_word);
    (void)carry_bit;
    return acc;
}

/**
 * @brief Softkey menu framework: Execute extended subsystem routine
 * @address B401:05B5 (phys 0xB45C5, 237 bytes)
 */
uint16_t menu_sk_exec_routine(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB401U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    acc = (uint16_t)(mem_rd16(0xB401U, 0x83CU));
    hi_word = (uint16_t)(mem_rd16(0xB401U, 0x83EU));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    if ((uint16_t)(mode_arg) != (uint16_t)(0U)) goto L_060A;
    mode_arg = (uint16_t)(0U);
L_05D8:
    if ((int16_t)(mode_arg) >= (int16_t)(7U)) goto L_05F1;
    acc = menu_sk_exec_routine(mode_arg, flags_arg);
    mode_arg = (uint16_t)((uint16_t)(mode_arg) + 1U);
    goto L_05D8;
L_05F1:
    dst_off = (uint16_t)(mem_rd16(0xB401U, 0x84AU));
    data_seg = mem_rd16(0xB401U, (uint16_t)(0x84AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(9U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1U))) & (uint16_t)(0xFF7FU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1U))) | (uint16_t)(0U)));
    goto L_069C;
L_060A:
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB401U, 0x848U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x864U));
    hi_word = (uint16_t)(0xB401U);
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB401U, 0x848U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0xB401U, 0x844U)));
    hi_word = (uint16_t)(mem_rd16(0xB401U, 0x846U));
    base = (uint16_t)(acc);
    count = (uint16_t)(hi_word);
    acc = (uint16_t)(base);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(2U));
    acc = memcpy_words(acc, count, acc, hi_word, acc);
    if ((uint16_t)(flags_arg) == (uint16_t)(0U)) goto L_069C;
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB401U, 0x848U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB401U, 0x844U)));
    data_seg = (uint16_t)(mem_rd16(0xB401U, 0x846U));
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB401U, 0x848U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    src_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0xB401U, (uint16_t)(src_off + 0x862U)));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFU));
    if ((uint16_t)(acc) != (uint16_t)(mode_arg)) goto L_069C;
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB401U, 0x848U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB401U, 0x844U)));
    data_seg = (uint16_t)(mem_rd16(0xB401U, 0x846U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x7FFFU));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) & (uint16_t)(0x8000U)));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) | (uint16_t)(acc)));
L_069C:
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Softkey menu framework: Execute extended subsystem routine (init)
 * @address B401:06A2 (phys 0xB46B2, 212 bytes)
 */
uint16_t menu_sk_exec_routine_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB401U;
    uint16_t extra_seg = 0xB401U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    acc = (uint16_t)(mem_rd16(0xB401U, 0x844U));
    hi_word = (uint16_t)(mem_rd16(0xB401U, 0x846U));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = (uint16_t)(mode_arg);
    hi_word = (uint16_t)(flags_arg);
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(idx_arg));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + (uint16_t)(2U));
    base = (uint16_t)(mem_rd16(0xB401U, 0x83CU));
    extra_seg = mem_rd16(0xB401U, (uint16_t)(0x83CU + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, base));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    src_off = (uint16_t)(0U);
L_06E4:
    if ((int16_t)(src_off) >= (int16_t)(7U)) goto L_075F;
    acc = (uint16_t)(8U);
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(2U));
    acc = (uint16_t)(src_off);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB401U, 0x848U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x864U));
    hi_word = (uint16_t)(0xB401U);
    acc = common_rom_f7de_0113_fn(acc, hi_word, acc, cur_val, acc);
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) goto L_0746;
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + (uint16_t)(2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(0x8000U));
    mem_wr16(extra_seg, base, (uint16_t)(acc));
    acc = (uint16_t)(8U);
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(2U));
    acc = memcpy_words(loop_idx, tmp_word, acc, cur_val, acc);
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + (uint16_t)(0x10U));
    goto L_0758;
L_0746:
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + (uint16_t)(2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x7FFFU));
    mem_wr16(extra_seg, base, (uint16_t)(acc));
L_0758:
    state_val = (uint16_t)((uint16_t)(state_val) + (uint16_t)(0x16U));
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_06E4;
L_075F:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + (uint16_t)(2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xFFFFU));
    acc = (uint16_t)(loop_idx);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mode_arg));
    return acc;
}

/**
 * @brief Softkey menu framework: Execute subsystem operation
 * @address B401:0776 (phys 0xB4786, 198 bytes)
 */
uint16_t menu_sk_handle_operation(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB401U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    (void)mode_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(dst_off));
    hi_word = (uint16_t)(flags_arg);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0xFFFFU);
    acc = menu_sk_exec_routine(acc, acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    state_val = (uint16_t)((uint16_t)(state_val) + (uint16_t)(2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x7FFFU));
    dst_off = (uint16_t)(mem_rd16(0xB401U, 0x83CU));
    data_seg = mem_rd16(0xB401U, (uint16_t)(0x83CU + 2U));
L_07AF:
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
L_07B1:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    state_val = (uint16_t)((uint16_t)(state_val) + (uint16_t)(2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    tmp_word = (uint16_t)(acc);
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) goto L_0836;
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFU));
    loop_idx = (uint16_t)(acc);
    if ((int16_t)(tmp_word) >= (int16_t)(0U)) goto L_081C;
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB401U, 0x848U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB401U, 0x844U)));
    data_seg = (uint16_t)(mem_rd16(0xB401U, 0x846U));
    acc = (uint16_t)(tmp_word);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x7FFFU));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    acc = (uint16_t)(8U);
    acc = (uint16_t)(loop_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB401U, 0x848U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0xB401U, 0x844U)));
    hi_word = (uint16_t)(mem_rd16(0xB401U, 0x846U));
    base = (uint16_t)(acc);
    count = (uint16_t)(hi_word);
    acc = (uint16_t)(base);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(2U));
    acc = memcpy_words(acc, count, state_val, cur_val, acc);
    state_val = (uint16_t)((uint16_t)(state_val) + (uint16_t)(0x10U));
    goto L_07B1;
L_081C:
    acc = (uint16_t)(loop_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB401U, 0x848U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB401U, 0x844U)));
    data_seg = (uint16_t)(mem_rd16(0xB401U, 0x846U));
    acc = (uint16_t)(tmp_word);
    goto L_07AF;
L_0836:
    return acc;
}

/**
 * @brief Vertical/window trace menu: Dispatch operation via switch jump table
 * @address B492:0000 (phys 0xB4920, 170 bytes)
 */
uint16_t vert_menu_dispatch_state(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB492U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)(mode_arg);
    if ((uint16_t)(acc) <= (uint16_t)(7U)) goto L_0011;
    goto L_00A4;
L_0011:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_002A;
        case 1U: goto L_0043;
        case 2U: goto L_004D;
        case 3U: goto L_0057;
        case 4U: goto L_0061;
        case 5U: goto L_006B;
        case 6U: goto L_0075;
        case 7U: goto L_007E;
        default: break;
    }
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) - (uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))));
    base = (uint16_t)((uint16_t)(base) + 1U);
    mem_wr8(data_seg, dst_off, (uint8_t)((uint8_t)(mem_rd8(data_seg, dst_off)) + (uint8_t)(LO_BYTE(count))));
    mem_wr8(data_seg, (uint16_t)(base + dst_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + dst_off))) + (uint8_t)(HI_BYTE(acc))));
    acc = (uint16_t)((int16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off))) * (int16_t)(0x75U));
    mem_wr8(stack_seg, frame_bp, (uint8_t)((uint8_t)(mem_rd8(stack_seg, frame_bp)) + (uint8_t)(HI_BYTE(base))));
L_002A:
    acc = common_dsy_sync_frame(dst_off, acc);
    if ((uint16_t)(acc) == (uint16_t)(1U)) goto L_003E;
    acc = common_dsy_sync_frame();
L_003C:
    if ((uint16_t)(acc) != (uint16_t)(2U)) goto L_00A2;
L_003E:
    acc = (uint16_t)(1U);
    goto L_00A4;
L_0043:
    acc = common_dsy_sync_frame();
    goto L_003C;
L_004D:
    acc = common_dsy_sync_frame();
    goto L_003C;
L_0057:
    acc = common_dsy_sync_frame();
    goto L_003C;
L_0061:
    acc = common_dsy_sync_frame();
    goto L_003C;
L_006B:
    acc = common_dsy_sync_frame();
    goto L_003C;
L_0075:
    acc = common_rom_f5f3_0b73_fn();
    goto L_003C;
L_007E:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xDU);
    acc = (uint16_t)(0x16U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(cur_val) == (uint16_t)(0U)) goto L_003E;
    if ((uint16_t)(cur_val) == (uint16_t)(2U)) goto L_003E;
L_00A2:
    acc = (uint16_t)(0U);
L_00A4:
    return acc;
}

/**
 * @brief Vertical/window trace menu: Dispatch operation via switch jump table (init)
 * @address B492:00AA (phys 0xB49CA, 298 bytes)
 */
uint16_t vert_menu_dispatch_state_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB492U;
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

    acc = (uint16_t)(mode_arg);
    if ((uint16_t)(acc) <= (uint16_t)(0xAU)) goto L_00BD;
    goto L_01CE;
L_00BD:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 1U: goto L_00E9;
        case 2U: goto L_00F1;
        case 3U: goto L_00F9;
        case 4U: goto L_0101;
        case 5U: goto L_0109;
        case 6U: goto L_0111;
        case 7U: goto L_012B;
        case 8U: goto L_0161;
        case 9U: goto L_0168;
        case 10U: goto L_01BC;
        default: break;
    }
    fpu_set_top(fpu_top() + fpu_rd_f64(data_seg, (uint16_t)(base + src_off)));
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    (void)entry_off;
    return rom_far_call(0xB492U, 0xF1CBU);
    SET_LO(count, (uint8_t)(LO_BYTE(count)) + (uint8_t)(HI_BYTE(base)));
    mem_wr8(data_seg, (uint16_t)(base + dst_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + dst_off))) + (uint8_t)(LO_BYTE(acc))));
    mem_wr16(data_seg, (uint16_t)(base + dst_off), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + dst_off))) + (uint16_t)(count)));
    mem_wr16(data_seg, (uint16_t)(base + dst_off), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + dst_off))) + (uint16_t)(hi_word)));
    mem_wr16(stack_seg, (uint16_t)(frame_bp + dst_off), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off))) + (uint16_t)(frame_bp)));
    mem_wr16(data_seg, (uint16_t)(base + dst_off + 0x1U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + dst_off + 0x1U))) + (uint16_t)(stack_sp)));
    mem_wr16(data_seg, (uint16_t)(base + src_off + 0x1U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off + 0x1U))) + (uint16_t)(dst_off)));
L_00E0:
    acc = ui_fmt_update_touch_field_init(acc, acc);
    goto L_01CB;
L_00E9:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(3U);
    goto L_00E0;
L_00F1:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(4U);
    goto L_00E0;
L_00F9:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(5U);
    goto L_00E0;
L_0101:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(6U);
    goto L_00E0;
L_0109:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(8U);
    goto L_00E0;
L_0111:
    acc = common_rom_f5f3_0b73_fn(acc, acc, acc, acc, acc);
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0123;
    acc = common_rom_f5f3_0b61_fn();
    goto L_01CE;
L_0123:
    acc = common_rom_f5f3_0b4f_fn();
    goto L_01CE;
L_012B:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xDU);
    acc = (uint16_t)(0x16U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(cur_val) == (uint16_t)(0U)) goto L_014F;
    if ((uint16_t)(cur_val) != (uint16_t)(2U)) goto L_0156;
L_014F:
    entry_off = (uint16_t)(0x35U);
    goto L_015B;
L_0156:
    entry_off = (uint16_t)(0x36U);
L_015B:
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    goto L_01C5;
L_0161:
    loop_idx = (uint16_t)(0x54U);
    goto L_01C1;
L_0168:
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = (uint16_t)(5U);
    acc = (uint16_t)(0U);
    acc = menu_sk_dispatch_state(acc, acc, acc);
    if ((uint16_t)(work_word) != (uint16_t)(2U)) goto L_01AB;
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x24U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(saved_val) == (uint16_t)(1U)) goto L_01AB;
    acc = (uint16_t)(0x3AU);
    acc = ui_fmt_process_entry(acc);
    goto L_01CE;
L_01AB:
    loop_idx = (uint16_t)(0x63U);
    tmp_word = (uint16_t)(0U);
    state_val = (uint16_t)(0U);
    goto L_01C1;
L_01BC:
    loop_idx = (uint16_t)(0xABU);
L_01C1:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
L_01C5:
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
L_01CB:
L_01CE:
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    (void)entry_off;
    return acc;
}

/**
 * @brief Vertical/window trace menu: Process subsystem entry/record
 * @address B492:01D4 (phys 0xB4AF4, 47 bytes)
 */
uint16_t vert_menu_process_entry(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB492U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(mode_arg);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_01E9;
    if ((uint16_t)(acc) == (uint16_t)(2U)) goto L_01F8;
L_01E5:
    acc = (uint16_t)(0U);
    goto L_01FF;
L_01E9:
    dst_off = (uint16_t)(mem_rd16(0xB492U, 0x204U));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0x204U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_01E5;
    acc = (uint16_t)(1U);
    goto L_01FF;
L_01F8:
    dst_off = (uint16_t)(mem_rd16(0xB492U, 0x204U));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0x204U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
L_01FF:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Vertical/window trace menu: Update compact parameter/status word
 * @address B492:0510 (phys 0xB4E30, 28 bytes)
 */
uint16_t vert_menu_set_param_word(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB492U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xB492U, 0x48CU));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0x48CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0526;
    acc = (uint16_t)(1U);
    goto L_0528;
L_0526:
    acc = (uint16_t)(0U);
L_0528:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Vertical/window trace menu: Update compact parameter/status word (init)
 * @address B492:052C (phys 0xB4E4C, 28 bytes)
 */
uint16_t vert_menu_set_param_word_init(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB492U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xB492U, 0x490U));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0x490U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(3U)) goto L_0542;
    acc = (uint16_t)(1U);
    goto L_0544;
L_0542:
    acc = (uint16_t)(0U);
L_0544:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Vertical/window trace menu: Process subsystem entry/record (init)
 * @address B492:0548 (phys 0xB4E68, 40 bytes)
 */
uint16_t vert_menu_process_entry_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB492U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xB492U, 0x48CU));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0x48CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_055E;
L_0559:
    acc = (uint16_t)(1U);
    goto L_056C;
L_055E:
    dst_off = (uint16_t)(mem_rd16(0xB492U, 0x494U));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0x494U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(mode_arg)) goto L_0559;
    acc = (uint16_t)(0U);
L_056C:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Vertical/window trace menu: Update touchscreen/softkey menu field
 * @address B492:0570 (phys 0xB4E90, 182 bytes)
 */
uint16_t vert_menu_update_touch_field(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB492U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    acc = (uint16_t)(0U);
    acc = ui_fmt_process_entry_init(acc);
    cur_val = (uint16_t)(acc);
    if ((int16_t)(cur_val) > (int16_t)(0U)) goto L_058F;
    goto L_061E;
L_058F:
    dst_off = (uint16_t)(mem_rd16(0xB492U, 0x498U));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0x498U + 2U));
    if ((int16_t)(acc) < (int16_t)(mem_rd16(data_seg, dst_off))) goto L_059B;
    goto L_061E;
L_059B:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    dst_off = (uint16_t)(mem_rd16(0xB492U, 0x49CU));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0x49CU + 2U));
    acc = (uint16_t)(1U);
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((uint16_t)(state_val) != (uint16_t)(0U)) goto L_061E;
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    dst_off = (uint16_t)(mem_rd16(0xB492U, 0x49CU));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0x49CU + 2U));
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0xAU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((uint16_t)(tmp_word) == (uint16_t)(1U)) goto L_061E;
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    dst_off = (uint16_t)(mem_rd16(0xB492U, 0x49CU));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0x49CU + 2U));
    acc = (uint16_t)(8U);
    acc = (uint16_t)(1U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((uint16_t)(loop_idx) == (uint16_t)(2U)) goto L_061E;
    dst_off = (uint16_t)(mem_rd16(0xB492U, 0x48CU));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0x48CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0612;
L_060D:
    acc = (uint16_t)(1U);
    goto L_0620;
L_0612:
    dst_off = (uint16_t)(mem_rd16(0xB492U, 0x494U));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0x494U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(mode_arg)) goto L_060D;
L_061E:
    acc = (uint16_t)(0U);
L_0620:
    return acc;
}

/**
 * @brief Vertical/window trace menu: Update compact parameter/status word (reset)
 * @address B492:0626 (phys 0xB4F46, 26 bytes)
 */
uint16_t vert_menu_set_param_word_reset(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB492U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xB492U, 0x49CU));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0x49CU + 2U));
    if ((int16_t)(mem_rd16(data_seg, dst_off)) < (int16_t)(0U)) goto L_063A;
    acc = (uint16_t)(1U);
    goto L_063C;
L_063A:
    acc = (uint16_t)(0U);
L_063C:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Vertical/window trace menu: Update touchscreen/softkey menu field (init)
 * @address B492:0640 (phys 0xB4F60, 32 bytes)
 */
uint16_t vert_menu_update_touch_field_init(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(1U);
    acc = ui_fmt_process_entry_init(acc);
    if ((int16_t)(acc) <= (int16_t)(0U)) goto L_065A;
    acc = (uint16_t)(1U);
    goto L_065C;
L_065A:
    acc = (uint16_t)(0U);
L_065C:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Vertical/window trace menu: Update compact parameter/status word (setup)
 * @address B492:0660 (phys 0xB4F80, 28 bytes)
 */
uint16_t vert_menu_set_param_word_setup(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB492U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xB492U, 0x490U));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0x490U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(2U)) goto L_0676;
    acc = (uint16_t)(1U);
    goto L_0678;
L_0676:
    acc = (uint16_t)(0U);
L_0678:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Vertical/window trace menu: Execute subsystem operation
 * @address B492:067C (phys 0xB4F9C, 90 bytes)
 */
uint16_t vert_menu_handle_operation(void)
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
    if ((uint16_t)(cur_val) != (uint16_t)(2U)) goto L_06BD;
    if ((uint16_t)(state_val) == (uint16_t)(3U)) goto L_06C9;
L_06BD:
    if ((uint16_t)(cur_val) != (uint16_t)(2U)) goto L_06CE;
    if ((uint16_t)(state_val) != (uint16_t)(0x3AU)) goto L_06CE;
L_06C9:
    acc = (uint16_t)(1U);
    goto L_06D0;
L_06CE:
    acc = (uint16_t)(0U);
L_06D0:
    return acc;
}

/**
 * @brief Vertical/window trace menu: Process subsystem entry/record (reset)
 * @address B492:06D6 (phys 0xB4FF6, 78 bytes)
 */
uint16_t vert_menu_process_entry_reset(void)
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
    if ((uint16_t)(cur_val) != (uint16_t)(5U)) goto L_071C;
    if ((uint16_t)(state_val) != (uint16_t)(6U)) goto L_071C;
    acc = (uint16_t)(1U);
    goto L_071E;
L_071C:
    acc = (uint16_t)(0U);
L_071E:
    return acc;
}

/**
 * @brief Vertical/window trace menu: Process subsystem entry/record (setup)
 * @address B492:0724 (phys 0xB5044, 51 bytes)
 */
uint16_t vert_menu_process_entry_setup(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB492U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xB492U, 0x4A0U));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0x4A0U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_0751;
    dst_off = (uint16_t)(mem_rd16(0xB492U, 0x4A4U));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0x4A4U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2AU)));
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(0xB492U, 0x4AAU))) goto L_0751;
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(0xB492U, 0x4A8U))) goto L_0751;
    acc = (uint16_t)(1U);
    goto L_0753;
L_0751:
    acc = (uint16_t)(0U);
L_0753:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Vertical/window trace menu: Process subsystem entry/record (config)
 * @address B492:0757 (phys 0xB5077, 78 bytes)
 */
uint16_t vert_menu_process_entry_config(void)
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
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_079D;
    if ((uint16_t)(state_val) != (uint16_t)(1U)) goto L_079D;
    acc = (uint16_t)(1U);
    goto L_079F;
L_079D:
    acc = (uint16_t)(0U);
L_079F:
    return acc;
}

/**
 * @brief Vertical/window trace menu: Process subsystem entry/record (open)
 * @address B492:07A5 (phys 0xB50C5, 46 bytes)
 */
uint16_t vert_menu_process_entry_open(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1AU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(cur_val) != (uint16_t)(4U)) goto L_07CB;
    acc = (uint16_t)(1U);
    goto L_07CD;
L_07CB:
    acc = (uint16_t)(0U);
L_07CD:
    return acc;
}

/**
 * @brief Vertical/window trace menu: Read/return compact state flag or constant
 * @address B492:07D3 (phys 0xB50F3, 14 bytes)
 */
uint16_t vert_menu_get_state_flag(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = common_rom_e519_0000_fn();
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Vertical/window trace menu: Update touchscreen/softkey menu field (reset)
 * @address B492:07E1 (phys 0xB5101, 37 bytes)
 */
uint16_t vert_menu_update_touch_field_reset(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    state_val = (uint16_t)(0x34U);
    cur_val = (uint16_t)(2U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Vertical/window trace menu: Update touchscreen/softkey menu field (setup)
 * @address B492:0806 (phys 0xB5126, 83 bytes)
 */
uint16_t vert_menu_update_touch_field_setup(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB492U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    loop_idx = (uint16_t)(0U);
L_0813:
    if ((int16_t)(loop_idx) > (int16_t)(5U)) goto L_083C;
    acc = vert_menu_dispatch_state(loop_idx);
    entry_off = (uint16_t)(acc);
    if ((uint16_t)(entry_off) != (uint16_t)(1U)) goto L_0837;
    dst_off = (uint16_t)(mem_rd16(0xB492U, 0x4ACU));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0x4ACU + 2U));
    acc = (uint16_t)(loop_idx);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
L_0837:
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + 1U);
    goto L_0813;
L_083C:
    cur_val = (uint16_t)(0U);
    state_val = (uint16_t)(0x59U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Vertical/window trace menu: Format display/output text string
 * @address B492:0859 (phys 0xB5179, 180 bytes)
 */
uint16_t vert_menu_format_label_text(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB492U;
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

    cur_val = (uint16_t)(1U);
    state_val = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    dst_off = (uint16_t)(mem_rd16(0xB492U, 0x49CU));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0x49CU + 2U));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xAU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    acc = ui_fmt_process_entry_setup();
    state_val = (uint16_t)(acc);
    if ((int16_t)(acc) < (int16_t)(0U)) goto L_0907;
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0x95CU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = sprintf_b(acc, stack_seg, acc, 0xB492U, acc, stack_seg);
    retry_cnt = (uint16_t)(0xBU);
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    work_word = (uint16_t)(acc);
    match_flag = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    hi_word = (uint16_t)(stack_seg);
    saved_val = (uint16_t)(acc);
    entry_seg = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = str_len(acc, stack_seg);
    entry_off = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&active_id);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    retry_cnt = (uint16_t)(0x34U);
    match_flag = (uint16_t)(2U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&active_id);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
L_0907:
    (void)cur_val;
    (void)entry_off;
    (void)entry_seg;
    (void)saved_val;
    (void)work_word;
    (void)match_flag;
    (void)retry_cnt;
    return acc;
}

/**
 * @brief Vertical/window trace menu: Update touchscreen/softkey menu field (config)
 * @address B492:090D (phys 0xB522D, 41 bytes)
 */
uint16_t vert_menu_update_touch_field_config(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB492U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(1U);
    acc = ui_fmt_update_touch_field_init(acc, acc);
    dst_off = (uint16_t)(mem_rd16(0xB492U, 0x4A0U));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0x4A0U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    dst_off = (uint16_t)(mem_rd16(0xB492U, 0x4B0U));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0x4B0U + 2U));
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
 * @brief Vertical/window trace menu: Update touchscreen/softkey menu field (open)
 * @address B492:0936 (phys 0xB5256, 37 bytes)
 */
uint16_t vert_menu_update_touch_field_open(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    state_val = (uint16_t)(0x34U);
    cur_val = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Vertical/window trace menu: Update touchscreen/softkey menu field (close)
 * @address B492:095B (phys 0xB527B, 37 bytes)
 */
uint16_t vert_menu_update_touch_field_close(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    state_val = (uint16_t)(0x34U);
    cur_val = (uint16_t)(4U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Vertical/window trace menu: Update compact parameter/status word (config)
 * @address B492:0980 (phys 0xB52A0, 28 bytes)
 */
uint16_t vert_menu_set_param_word_config(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB492U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xB492U, 0x48CU));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0x48CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(2U)) goto L_0996;
    acc = (uint16_t)(1U);
    goto L_0998;
L_0996:
    acc = (uint16_t)(0U);
L_0998:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Vertical/window trace menu: Invoke subsystem helper action
 * @address B492:0E80 (phys 0xB57A0, 26 bytes)
 */
uint16_t vert_menu_call_sub_action(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = common_dsy_sync_frame();
    if ((uint16_t)(acc) != (uint16_t)(2U)) goto L_0E94;
    acc = (uint16_t)(1U);
    goto L_0E96;
L_0E94:
    acc = (uint16_t)(0U);
L_0E96:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Vertical/window trace menu: Process subsystem entry/record (close)
 * @address B492:0E9A (phys 0xB57BA, 62 bytes)
 */
uint16_t vert_menu_process_entry_close(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB492U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0xEU);
    acc = (uint16_t)(1U);
    acc = trampoline_b1_aae8_0009(acc, acc, mode_arg, acc, stack_seg);
    if ((int16_t)(cur_val) < (int16_t)(0U)) goto L_0EC3;
L_0EBE:
    acc = (uint16_t)(1U);
    goto L_0ED2;
L_0EC3:
    dst_off = (uint16_t)(mem_rd16(0xB492U, 0xCEAU));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0xCEAU + 2U));
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(data_seg, dst_off))) goto L_0EBE;
    acc = (uint16_t)(0U);
L_0ED2:
    return acc;
}

/**
 * @brief Vertical/window trace menu: Process subsystem entry/record (start)
 * @address B492:0ED8 (phys 0xB57F8, 61 bytes)
 */
uint16_t vert_menu_process_entry_start(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB492U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0xEU);
    acc = (uint16_t)(1U);
    acc = trampoline_b1_aae8_0009(acc, acc, mode_arg, acc, stack_seg);
    if ((int16_t)(cur_val) < (int16_t)(0U)) goto L_0F0D;
    dst_off = (uint16_t)(mem_rd16(0xB492U, 0xCEEU));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0xCEEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(cur_val)) goto L_0F0D;
    acc = (uint16_t)(1U);
    goto L_0F0F;
L_0F0D:
    acc = (uint16_t)(0U);
L_0F0F:
    return acc;
}

/**
 * @brief Vertical/window trace menu: Read/return compact state flag or constant (init)
 * @address B492:0F15 (phys 0xB5835, 16 bytes)
 */
uint16_t vert_menu_get_state_flag_init(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB492U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xB492U, 0xCEAU));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0xCEAU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Vertical/window trace menu: Update touchscreen/softkey menu field (start)
 * @address B492:0F25 (phys 0xB5845, 117 bytes)
 */
uint16_t vert_menu_update_touch_field_start(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB492U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    acc = (uint16_t)(mem_rd16(0xB492U, 0xCF2U));
    hi_word = (uint16_t)(mem_rd16(0xB492U, 0xCF4U));
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0xEU);
    acc = (uint16_t)(1U);
    acc = trampoline_b1_aae8_0009(acc, acc, mode_arg, acc, stack_seg);
    if ((int16_t)(cur_val) < (int16_t)(0U)) goto L_0F72;
    acc = ui_fmt_format_float_val_setup(mem_rd16(0xB492U, 0xCF2U), mem_rd16(0xB492U, 0xCF4U), cur_val);
    goto L_0F8E;
L_0F72:
    dst_off = (uint16_t)(mem_rd16(0xB492U, 0xCEAU));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0xCEAU + 2U));
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(data_seg, dst_off))) goto L_0F86;
    tmp_word = (uint16_t)(0x1450U);
    goto L_0F8B;
L_0F86:
    tmp_word = (uint16_t)(0x1476U);
L_0F8B:
    state_val = (uint16_t)(0xB492U);
L_0F8E:
    acc = (uint16_t)(tmp_word);
    hi_word = (uint16_t)(state_val);
    return acc;
}

/**
 * @brief Vertical/window trace menu: Update touchscreen/softkey menu field (stop)
 * @address B492:0F9A (phys 0xB58BA, 94 bytes)
 */
uint16_t vert_menu_update_touch_field_stop(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB492U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0xEU);
    acc = (uint16_t)(1U);
    acc = trampoline_b1_aae8_0009(acc, acc, mode_arg, acc, stack_seg);
    if ((int16_t)(cur_val) < (int16_t)(0U)) goto L_0FD8;
    tmp_word = (uint16_t)(0x38U);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    state_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    goto L_0FEF;
L_0FD8:
    dst_off = (uint16_t)(mem_rd16(0xB492U, 0xCEAU));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0xCEAU + 2U));
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(data_seg, dst_off))) goto L_0FF2;
    acc = (uint16_t)(1U);
    acc = ui_fmt_update_touch_field_init(acc, acc);
L_0FEF:
L_0FF2:
    (void)state_val;
    (void)tmp_word;
    return acc;
}

/**
 * @brief Vertical/window trace menu: Invoke subsystem helper action (init)
 * @address B492:0FF8 (phys 0xB5918, 26 bytes)
 */
uint16_t vert_menu_call_sub_action_init(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = common_dsy_sync_frame();
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_100C;
    acc = (uint16_t)(1U);
    goto L_100E;
L_100C:
    acc = (uint16_t)(0U);
L_100E:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Vertical/window trace menu: Update compact parameter/status word (open)
 * @address B492:1012 (phys 0xB5932, 26 bytes)
 */
uint16_t vert_menu_set_param_word_open(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB492U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xB492U, 0xCEEU));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0xCEEU + 2U));
    if ((int16_t)(mem_rd16(data_seg, dst_off)) < (int16_t)(0U)) goto L_1026;
    acc = (uint16_t)(1U);
    goto L_1028;
L_1026:
    acc = (uint16_t)(0U);
L_1028:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Vertical/window trace menu: Process subsystem entry/record (stop)
 * @address B492:102C (phys 0xB594C, 44 bytes)
 */
uint16_t vert_menu_process_entry_stop(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    cur_val = (uint16_t)(1U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x13U);
    acc = (uint16_t)(0x16U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)(cur_val);
    return acc;
}

/**
 * @brief Vertical/window trace menu: Process subsystem entry/record (update)
 * @address B492:1058 (phys 0xB5978, 79 bytes)
 */
uint16_t vert_menu_process_entry_update(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB492U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    dst_off = (uint16_t)(mem_rd16(0xB492U, 0xCEEU));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0xCEEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) goto L_109F;
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0xAU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((uint16_t)(cur_val) != (uint16_t)(1U)) goto L_109F;
    dst_off = (uint16_t)(mem_rd16(0xB492U, 0xCEEU));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0xCEEU + 2U));
    acc = common_rom_fad2_0149_fn(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_109F;
    acc = (uint16_t)(1U);
    goto L_10A1;
L_109F:
    acc = (uint16_t)(0U);
L_10A1:
    return acc;
}

/**
 * @brief Vertical/window trace menu: Process subsystem entry/record (refresh)
 * @address B492:10A7 (phys 0xB59C7, 51 bytes)
 */
uint16_t vert_menu_process_entry_refresh(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB492U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xB492U, 0xCF6U));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0xCF6U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_10D4;
    dst_off = (uint16_t)(mem_rd16(0xB492U, 0xCFAU));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0xCFAU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2AU)));
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(0xB492U, 0xD00U))) goto L_10D4;
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(0xB492U, 0xCFEU))) goto L_10D4;
    acc = (uint16_t)(1U);
    goto L_10D6;
L_10D4:
    acc = (uint16_t)(0U);
L_10D6:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Vertical/window trace menu: Process subsystem entry/record (apply)
 * @address B492:10DA (phys 0xB59FA, 41 bytes)
 */
uint16_t vert_menu_process_entry_apply(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB492U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xB492U, 0xCFAU));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0xCFAU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2AU)));
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(0xB492U, 0xD04U))) goto L_10FD;
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(0xB492U, 0xD02U))) goto L_10FD;
    acc = (uint16_t)(1U);
    goto L_10FF;
L_10FD:
    acc = (uint16_t)(0U);
L_10FF:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Vertical/window trace menu: Process subsystem entry/record (commit)
 * @address B492:1103 (phys 0xB5A23, 41 bytes)
 */
uint16_t vert_menu_process_entry_commit(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB492U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xB492U, 0xCFAU));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0xCFAU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2AU)));
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(0xB492U, 0xD08U))) goto L_1126;
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(0xB492U, 0xD06U))) goto L_1126;
    acc = (uint16_t)(1U);
    goto L_1128;
L_1126:
    acc = (uint16_t)(0U);
L_1128:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Vertical/window trace menu: Process subsystem entry/record (sync)
 * @address B492:112C (phys 0xB5A4C, 41 bytes)
 */
uint16_t vert_menu_process_entry_sync(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB492U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xB492U, 0xCFAU));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0xCFAU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2AU)));
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(0xB492U, 0xD0CU))) goto L_114F;
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(0xB492U, 0xD0AU))) goto L_114F;
    acc = (uint16_t)(1U);
    goto L_1151;
L_114F:
    acc = (uint16_t)(0U);
L_1151:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Vertical/window trace menu: Process subsystem entry/record (flush)
 * @address B492:1155 (phys 0xB5A75, 41 bytes)
 */
uint16_t vert_menu_process_entry_flush(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB492U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xB492U, 0xCFAU));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0xCFAU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2AU)));
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(0xB492U, 0xD10U))) goto L_1178;
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(0xB492U, 0xD0EU))) goto L_1178;
    acc = (uint16_t)(1U);
    goto L_117A;
L_1178:
    acc = (uint16_t)(0U);
L_117A:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Vertical/window trace menu: Process subsystem entry/record (clear)
 * @address B492:117E (phys 0xB5A9E, 41 bytes)
 */
uint16_t vert_menu_process_entry_clear(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB492U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xB492U, 0xCFAU));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0xCFAU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2AU)));
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(0xB492U, 0xD14U))) goto L_11A1;
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(0xB492U, 0xD12U))) goto L_11A1;
    acc = (uint16_t)(1U);
    goto L_11A3;
L_11A1:
    acc = (uint16_t)(0U);
L_11A3:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Vertical/window trace menu: Process subsystem entry/record (drain)
 * @address B492:11A7 (phys 0xB5AC7, 41 bytes)
 */
uint16_t vert_menu_process_entry_drain(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB492U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xB492U, 0xCFAU));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0xCFAU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2AU)));
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(0xB492U, 0xD18U))) goto L_11CA;
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(0xB492U, 0xD16U))) goto L_11CA;
    acc = (uint16_t)(1U);
    goto L_11CC;
L_11CA:
    acc = (uint16_t)(0U);
L_11CC:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Vertical/window trace menu: Read/return compact state flag or constant (reset)
 * @address B492:11D0 (phys 0xB5AF0, 12 bytes)
 */
uint16_t vert_menu_get_state_flag_reset(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x23U);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Vertical/window trace menu: Format display/output text string (init)
 * @address B492:11DC (phys 0xB5AFC, 187 bytes)
 */
uint16_t vert_menu_format_label_text_init(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB492U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    dst_off = (uint16_t)(mem_rd16(0xB492U, 0xCEEU));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0xCEEU + 2U));
    if ((int16_t)(mem_rd16(data_seg, dst_off)) < (int16_t)(0U)) goto L_124A;
    acc = (uint16_t)(0x6DU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    src_off = (uint16_t)(mem_rd16(0xB492U, 0xCEEU));
    dst_off = (uint16_t)(mem_rd16(data_seg, src_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB492U, 0xD1AU)));
    data_seg = (uint16_t)(mem_rd16(0xB492U, 0xD1CU));
    acc = common_rom_fad2_010c_fn(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), acc, stack_seg, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    dst_off = (uint16_t)(mem_rd16(0xB492U, 0xCEEU));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0xCEEU + 2U));
    acc = (uint16_t)(0x20U);
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((uint16_t)(tmp_word) == (uint16_t)(0U)) goto L_1244;
    acc = (uint16_t)(0x1484U);
    goto L_1260;
L_1244:
    acc = (uint16_t)(0x148EU);
    goto L_1260;
L_124A:
    acc = (uint16_t)(0x1493U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = str_copy(acc, stack_seg, acc, 0xB492U);
    acc = (uint16_t)(0x1494U);
L_1260:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = str_copy(acc, stack_seg, acc, 0xB492U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x1495U);
    acc = sprintf_b(mem_rd16(0xB492U, 0xCF2U), mem_rd16(0xB492U, 0xCF4U), acc, 0xB492U, acc, stack_seg, acc, stack_seg);
    return acc;
}

/**
 * @brief Vertical/window trace menu: Format mode/state string via switch table
 * @address B492:1297 (phys 0xB5BB7, 404 bytes)
 */
uint16_t vert_menu_format_mode_switch(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB492U;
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

    loop_idx = (uint16_t)(0U);
    acc = (uint16_t)(0U);
    SET_LO(entry_seg, LO_BYTE(acc));
    /* cwde  */
    SET_LO(entry_off, LO_BYTE(acc));
    dst_off = (uint16_t)(mem_rd16(0xB492U, 0xCEEU));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0xCEEU + 2U));
    if ((int16_t)(mem_rd16(data_seg, dst_off)) >= (int16_t)(0U)) goto L_12BC;
    goto L_13F9;
L_12BC:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    acc = (uint16_t)(cur_val);
    if ((uint16_t)(acc) <= (uint16_t)(3U)) goto L_12DE;
    goto L_13F9;
L_12DE:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        default: break;
    }
    /* outsw dx, word ptr [si] */
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x5DU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x579U));
    /* outsw dx, word ptr [si] */
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x16U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    dst_off = (uint16_t)(mem_rd16(0xB492U, 0xCEEU));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0xCEEU + 2U));
    acc = (uint16_t)(0x27U);
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    dst_off = (uint16_t)(mem_rd16(0xB492U, 0xCEEU));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0xCEEU + 2U));
    acc = (uint16_t)(0xFU);
    acc = (uint16_t)(1U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((uint16_t)(state_val) != (uint16_t)(2U)) goto L_138E;
    work_word = (uint16_t)(0U);
    match_flag = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = (uint16_t)(7U);
    acc = (uint16_t)(8U);
    acc = common_rom_eeb5_00ef_fn(acc, acc, mem_rd16(0xB492U, 0xCEEU), mem_rd16(0xB492U, 0xCF0U), acc, stack_seg);
    saved_val = (uint16_t)(acc);
    if ((int16_t)(acc) < (int16_t)(0U)) goto L_13C8;
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(8U);
    acc = trampoline_b1_aae8_0009(acc, acc, saved_val, acc, stack_seg);
    if ((uint16_t)(retry_cnt) != (uint16_t)(1U)) goto L_1388;
    acc = (uint16_t)(0x14B7U);
    goto L_13BA;
L_1388:
    acc = (uint16_t)(0x14BEU);
    goto L_13BA;
L_138E:
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    dst_off = (uint16_t)(mem_rd16(0xB492U, 0xCEEU));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0xCEEU + 2U));
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0xAU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((uint16_t)(tmp_word) != (uint16_t)(0U)) goto L_13B6;
    acc = (uint16_t)(0x14C5U);
    goto L_13BA;
L_13B6:
    acc = (uint16_t)(0x14CAU);
L_13BA:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = sprintf_b(acc, stack_seg, acc, 0xB492U);
L_13C8:
    acc = (uint16_t)(0x14D1U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = sprintf_b(acc, stack_seg, acc, 0xB492U, loop_idx, 0xB492U, 0xB492U, 0xB492U);
    goto L_13F6;
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    dst_off = (uint16_t)(mem_rd16(0xB492U, 0xCEEU));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0xCEEU + 2U));
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0xAU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
L_13F6:
L_13F9:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(0x14FAU);
    acc = (uint16_t)(0x14EFU);
    acc = (uint16_t)(0x14DAU);
    acc = sprintf_b(mem_rd16(0xB492U, 0xCF2U), mem_rd16(0xB492U, 0xCF4U), acc, 0xB492U, acc, 0xB492U, acc, 0xB492U, acc, stack_seg, acc, stack_seg);
    (void)base;
    (void)match_flag;
    return acc;
}

/**
 * @brief Vertical/window trace menu: Format display/output text string (reset)
 * @address B492:142B (phys 0xB5D4B, 273 bytes)
 */
uint16_t vert_menu_format_label_text_reset(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x28U);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x29U);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(cur_val) != (uint16_t)(1U)) goto L_14AF;
    dst_off = (uint16_t)(loop_idx);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)(tmp_word);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    goto L_1524;
L_14AF:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(state_val) != (uint16_t)(0U)) goto L_14F8;
    dst_off = (uint16_t)(loop_idx);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)(tmp_word);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    goto L_1524;
L_14F8:
    dst_off = (uint16_t)(loop_idx);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)(tmp_word);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
L_1524:
    acc = sprintf_b(mem_rd16(0xB492U, 0xCF2U), mem_rd16(0xB492U, 0xCF4U), mem_rd16(0xB492U, 0xD3AU), mem_rd16(0xB492U, 0xD3CU), mem_rd16(0xB492U, (uint16_t)(dst_off + 0xD3EU)), mem_rd16(0xB492U, (uint16_t)(dst_off + 0xD40U)), mem_rd16(0xB492U, (uint16_t)(dst_off + 0xD3EU)), mem_rd16(0xB492U, (uint16_t)(dst_off + 0xD40U)));
    return acc;
}

/**
 * @brief Vertical/window trace menu: Format display/output text string (setup)
 * @address B492:153C (phys 0xB5E5C, 174 bytes)
 */
uint16_t vert_menu_format_label_text_setup(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB492U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    dst_off = (uint16_t)(mem_rd16(0xB492U, 0xCEEU));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0xCEEU + 2U));
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0xAU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((uint16_t)(tmp_word) != (uint16_t)(1U)) goto L_15AC;
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    dst_off = (uint16_t)(mem_rd16(0xB492U, 0xCEEU));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0xCEEU + 2U));
    acc = (uint16_t)(0x10U);
    acc = (uint16_t)(0x23U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(2U);
    acc = (uint16_t)(0x21U);
    acc = trampoline_b1_aae8_0009(acc, acc, loop_idx, acc, stack_seg);
    if ((uint16_t)(state_val) != (uint16_t)(0U)) goto L_15A6;
    acc = (uint16_t)(0x158DU);
    goto L_15B0;
L_15A6:
    acc = (uint16_t)(0x1597U);
    goto L_15B0;
L_15AC:
    acc = (uint16_t)(0x159EU);
L_15B0:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_b(acc, stack_seg, acc, 0xB492U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x15B7U);
    acc = (uint16_t)(0x15B0U);
    acc = (uint16_t)(0x15A0U);
    acc = sprintf_b(mem_rd16(0xB492U, 0xCF2U), mem_rd16(0xB492U, 0xCF4U), acc, 0xB492U, acc, 0xB492U, acc, 0xB492U, acc, stack_seg);
    return acc;
}

/**
 * @brief Vertical/window trace menu: Process subsystem entry/record (read)
 * @address B492:15EA (phys 0xB5F0A, 55 bytes)
 */
uint16_t vert_menu_process_entry_read(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB492U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xB492U, 0xCF6U));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0xCF6U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0xB492U, 0xCEEU));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0xCEEU + 2U));
    if ((int16_t)(mem_rd16(data_seg, dst_off)) < (int16_t)(0U)) goto L_161D;
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x23U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), mem_rd16(0xB492U, 0xD1EU), mem_rd16(0xB492U, 0xD20U));
L_161D:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Vertical/window trace menu: Update touchscreen/softkey menu field (update)
 * @address B492:1621 (phys 0xB5F41, 25 bytes)
 */
uint16_t vert_menu_update_touch_field_update(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(1U);
    acc = (uint16_t)(2U);
    acc = ui_fmt_update_touch_field_init(acc, acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Vertical/window trace menu: Execute subsystem operation (init)
 * @address B492:163A (phys 0xB5F5A, 111 bytes)
 */
uint16_t vert_menu_handle_operation_init(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(cur_val) != (uint16_t)(1U)) goto L_166C;
    acc = (uint16_t)(mem_rd16(0xB492U, 0xD6AU));
    hi_word = (uint16_t)(mem_rd16(0xB492U, 0xD6CU));
    goto L_169D;
L_166C:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(state_val) != (uint16_t)(0U)) goto L_1693;
    acc = (uint16_t)(mem_rd16(0xB492U, 0xD6EU));
    hi_word = (uint16_t)(mem_rd16(0xB492U, 0xD70U));
    goto L_169D;
L_1693:
    acc = (uint16_t)(mem_rd16(0xB492U, 0xD72U));
    hi_word = (uint16_t)(mem_rd16(0xB492U, 0xD74U));
L_169D:
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    (void)tmp_word;
    (void)loop_idx;
    return acc;
}

/**
 * @brief Vertical/window trace menu: Process subsystem entry/record (write)
 * @address B492:16A9 (phys 0xB5FC9, 49 bytes)
 */
uint16_t vert_menu_process_entry_write(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(cur_val) != (uint16_t)(2U)) goto L_16D2;
    acc = (uint16_t)(1U);
    goto L_16D4;
L_16D2:
    acc = (uint16_t)(0U);
L_16D4:
    return acc;
}

/**
 * @brief Vertical/window trace menu: Process subsystem entry/record (load)
 * @address B492:16DA (phys 0xB5FFA, 65 bytes)
 */
uint16_t vert_menu_process_entry_load(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)(1U);
    acc = common_rom_fad2_0182_fn(acc);
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_1713;
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(cur_val) != (uint16_t)(1U)) goto L_1713;
    acc = (uint16_t)(1U);
    goto L_1715;
L_1713:
    acc = (uint16_t)(0U);
L_1715:
    return acc;
}

/**
 * @brief Vertical/window trace menu: Update touchscreen/softkey menu field (refresh)
 * @address B492:171B (phys 0xB603B, 64 bytes)
 */
uint16_t vert_menu_update_touch_field_refresh(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)(0U);
    acc = ui_fmt_process_entry_init(acc);
    if ((int16_t)(acc) <= (int16_t)(0U)) goto L_1753;
    if ((uint16_t)(cur_val) != (uint16_t)(2U)) goto L_1753;
    acc = (uint16_t)(1U);
    goto L_1755;
L_1753:
    acc = (uint16_t)(0U);
L_1755:
    return acc;
}

/**
 * @brief Vertical/window trace menu: Execute subsystem operation (reset)
 * @address B492:175B (phys 0xB607B, 84 bytes)
 */
uint16_t vert_menu_handle_operation_reset(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB492U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    dst_off = (uint16_t)(mem_rd16(0xB492U, 0xCEEU));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0xCEEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(0xFFFFU)) goto L_1771;
L_176D:
    acc = (uint16_t)(0U);
    goto L_17A9;
L_1771:
    if ((uint16_t)(mode_arg) != (uint16_t)(3U)) goto L_17A6;
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    dst_off = (uint16_t)(mem_rd16(0xB492U, 0xCEEU));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0xCEEU + 2U));
    acc = (uint16_t)(0x1CU);
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(0xB492U, 0xCEEU));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0xCEEU + 2U));
    acc = common_rom_fad2_00d3_fn(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_176D;
L_17A6:
    acc = (uint16_t)(1U);
L_17A9:
    return acc;
}

/**
 * @brief Vertical/window trace menu: Update compact parameter/status word (close)
 * @address B492:17AF (phys 0xB60CF, 28 bytes)
 */
uint16_t vert_menu_set_param_word_close(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB492U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xB492U, 0xCEEU));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0xCEEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(0xFFFFU)) goto L_17C4;
    acc = (uint16_t)(0U);
    goto L_17C7;
L_17C4:
    acc = (uint16_t)(1U);
L_17C7:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Vertical/window trace menu: Update compact parameter/status word (start)
 * @address B492:17CB (phys 0xB60EB, 28 bytes)
 */
uint16_t vert_menu_set_param_word_start(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB492U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xB492U, 0xCEEU));
    data_seg = mem_rd16(0xB492U, (uint16_t)(0xCEEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(0xFFFFU)) goto L_17E0;
    acc = (uint16_t)(0U);
    goto L_17E3;
L_17E0:
    acc = (uint16_t)(1U);
L_17E3:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Vertical/window trace menu: Process subsystem entry/record (store)
 * @address B492:17E7 (phys 0xB6107, 49 bytes)
 */
uint16_t vert_menu_process_entry_store(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x28U);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(cur_val) == (uint16_t)(7U)) goto L_1810;
    acc = (uint16_t)(1U);
    goto L_1812;
L_1810:
    acc = (uint16_t)(0U);
L_1812:
    return acc;
}

/**
 * @brief Vertical/window trace menu: Process subsystem entry/record (fetch)
 * @address B492:1818 (phys 0xB6138, 51 bytes)
 */
uint16_t vert_menu_process_entry_fetch(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x28U);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)(cur_val);
    if ((uint16_t)(acc) != (uint16_t)(mode_arg)) goto L_1843;
    acc = (uint16_t)(1U);
    goto L_1845;
L_1843:
    acc = (uint16_t)(0U);
L_1845:
    return acc;
}

/**
 * @brief Vertical/window trace menu: Process subsystem entry/record (emit)
 * @address B492:184B (phys 0xB616B, 51 bytes)
 */
uint16_t vert_menu_process_entry_emit(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x29U);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)(cur_val);
    if ((uint16_t)(acc) != (uint16_t)(mode_arg)) goto L_1876;
    acc = (uint16_t)(1U);
    goto L_1878;
L_1876:
    acc = (uint16_t)(0U);
L_1878:
    return acc;
}

/**
 * @brief Vertical/window trace menu: Process subsystem entry/record (send)
 * @address B492:187E (phys 0xB619E, 46 bytes)
 */
uint16_t vert_menu_process_entry_send(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1AU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(cur_val) != (uint16_t)(0x48U)) goto L_18A4;
    acc = (uint16_t)(1U);
    goto L_18A6;
L_18A4:
    acc = (uint16_t)(0U);
L_18A6:
    return acc;
}

/**
 * @brief Vertical/window trace menu: Process subsystem entry/record (recv)
 * @address B492:18AC (phys 0xB61CC, 46 bytes)
 */
uint16_t vert_menu_process_entry_recv(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1AU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(cur_val) != (uint16_t)(0x49U)) goto L_18D2;
    acc = (uint16_t)(1U);
    goto L_18D4;
L_18D2:
    acc = (uint16_t)(0U);
L_18D4:
    return acc;
}

/**
 * @brief Vertical/window trace menu: Update touchscreen/softkey menu field (apply)
 * @address B492:18DA (phys 0xB61FA, 32 bytes)
 */
uint16_t vert_menu_update_touch_field_apply(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    cur_val = (uint16_t)(8U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    return acc;
}

/**
 * @brief Vertical/window trace menu: Update touchscreen/softkey menu field (commit)
 * @address B492:18FA (phys 0xB621A, 32 bytes)
 */
uint16_t vert_menu_update_touch_field_commit(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    cur_val = (uint16_t)(9U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    return acc;
}

/**
 * @brief Vertical/window trace menu: Update touchscreen/softkey menu field (sync)
 * @address B492:191A (phys 0xB623A, 32 bytes)
 */
uint16_t vert_menu_update_touch_field_sync(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    cur_val = (uint16_t)(0x40U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    return acc;
}

/**
 * @brief Vertical/window trace menu: Update touchscreen/softkey menu field (flush)
 * @address B492:193A (phys 0xB625A, 38 bytes)
 */
uint16_t vert_menu_update_touch_field_flush(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    state_val = (uint16_t)(0x146U);
    acc = (uint16_t)(mode_arg);
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Vertical/window trace menu: Update touchscreen/softkey menu field (clear)
 * @address B492:1960 (phys 0xB6280, 37 bytes)
 */
uint16_t vert_menu_update_touch_field_clear(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    state_val = (uint16_t)(0x34U);
    cur_val = (uint16_t)(0x48U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Vertical/window trace menu: Update touchscreen/softkey menu field (drain)
 * @address B492:1985 (phys 0xB62A5, 38 bytes)
 */
uint16_t vert_menu_update_touch_field_drain(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    state_val = (uint16_t)(0x147U);
    acc = (uint16_t)(mode_arg);
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Vertical/window trace menu: Update touchscreen/softkey menu field (read)
 * @address B492:19AB (phys 0xB62CB, 72 bytes)
 */
uint16_t vert_menu_update_touch_field_read(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2DU);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    tmp_word = (uint16_t)(0x139U);
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_19DB;
    acc = (uint16_t)(1U);
    goto L_19DD;
L_19DB:
    acc = (uint16_t)(0U);
L_19DD:
    state_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)state_val;
    (void)tmp_word;
    return acc;
}

/**
 * @brief Vertical/window trace menu: Update touchscreen/softkey menu field (write)
 * @address B492:19F3 (phys 0xB6313, 37 bytes)
 */
uint16_t vert_menu_update_touch_field_write(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    state_val = (uint16_t)(0x34U);
    cur_val = (uint16_t)(0x49U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Vertical/window trace menu: Compute and format 80287 floating-point value
 * @address B492:1A18 (phys 0xB6338, 103 bytes)
 */
uint16_t vert_menu_format_float_val(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2BU);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    fpu_wait();
    fpu_push(fpu_rd_f32(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    acc = fpu_push_double();
    acc = (uint16_t)(0x1610U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = sprintf_b(acc, stack_seg, acc, 0xB492U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0x162FU);
    acc = (uint16_t)(0x1625U);
    acc = (uint16_t)(0x1615U);
    acc = sprintf_b(mem_rd16(0xB492U, 0xCF2U), mem_rd16(0xB492U, 0xCF4U), acc, 0xB492U, acc, 0xB492U, acc, 0xB492U, acc, stack_seg);
    return acc;
}

/**
 * @brief Vertical/window trace menu: Format display/output text string (config)
 * @address B492:1A7F (phys 0xB639F, 106 bytes)
 */
uint16_t vert_menu_format_label_text_config(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2DU);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_1AAB;
    acc = (uint16_t)(0x1639U);
    goto L_1AAF;
L_1AAB:
    acc = (uint16_t)(0x163CU);
L_1AAF:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = sprintf_b(acc, stack_seg, acc, 0xB492U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0x1659U);
    acc = (uint16_t)(0x1650U);
    acc = (uint16_t)(0x1640U);
    acc = sprintf_b(mem_rd16(0xB492U, 0xCF2U), mem_rd16(0xB492U, 0xCF4U), acc, 0xB492U, acc, 0xB492U, acc, 0xB492U, acc, stack_seg);
    return acc;
}

/**
 * @brief Vertical/window trace menu: Compute and format 80287 floating-point value (init)
 * @address B492:1AE9 (phys 0xB6409, 103 bytes)
 */
uint16_t vert_menu_format_float_val_init(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2AU);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    fpu_wait();
    fpu_push(fpu_rd_f32(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    acc = fpu_push_double();
    acc = (uint16_t)(0x1664U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = sprintf_b(acc, stack_seg, acc, 0xB492U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0x1686U);
    acc = (uint16_t)(0x167AU);
    acc = (uint16_t)(0x166AU);
    acc = sprintf_b(mem_rd16(0xB492U, 0xCF2U), mem_rd16(0xB492U, 0xCF4U), acc, 0xB492U, acc, 0xB492U, acc, 0xB492U, acc, stack_seg);
    return acc;
}

/**
 * @brief Vertical/window trace menu: Invoke subsystem helper action (reset)
 * @address B492:1B50 (phys 0xB6470, 25 bytes)
 */
uint16_t vert_menu_call_sub_action_reset(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = common_dsy_sync_frame();
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_1B63;
    acc = (uint16_t)(1U);
    goto L_1B65;
L_1B63:
    acc = (uint16_t)(0U);
L_1B65:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Trigger coupling menu: Invoke subsystem helper action
 * @address B6F5:0000 (phys 0xB6F50, 26 bytes)
 */
uint16_t trig_menu_call_sub_action(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = common_dsy_sync_frame();
    if ((uint16_t)(acc) != (uint16_t)(3U)) goto L_0014;
    acc = (uint16_t)(1U);
    goto L_0016;
L_0014:
    acc = (uint16_t)(0U);
L_0016:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Trigger coupling menu: Execute subsystem operation
 * @address B6F5:001A (phys 0xB6F6A, 113 bytes)
 */
uint16_t trig_menu_handle_operation(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB6F5U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    state_val = (uint16_t)(0U);
    cur_val = (uint16_t)(0U);
L_002C:
    if ((int16_t)(cur_val) >= (int16_t)(0x88U)) goto L_0082;
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB6F5U, 0x84EU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB6F5U, 0x84AU)));
    data_seg = (uint16_t)(mem_rd16(0xB6F5U, 0x84CU));
    if (((mem_rd16(data_seg, dst_off)) & (0x100U)) == 0U) goto L_0052;
    acc = (uint16_t)(1U);
    goto L_0054;
L_0052:
    acc = (uint16_t)(0U);
L_0054:
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0078;
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB6F5U, 0x84EU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB6F5U, 0x84AU)));
    data_seg = (uint16_t)(mem_rd16(0xB6F5U, 0x84CU));
    if (((mem_rd16(data_seg, dst_off)) & (0x20U)) == 0U) goto L_0078;
    acc = (uint16_t)(1U);
    goto L_007A;
L_0078:
    acc = (uint16_t)(0U);
L_007A:
    state_val = (uint16_t)((uint16_t)(state_val) | (uint16_t)(acc));
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_002C;
L_0082:
    acc = (uint16_t)(state_val);
    (void)hi_word;
    return acc;
}

/**
 * @brief Trigger coupling menu: Update touchscreen/softkey menu field
 * @address B6F5:008B (phys 0xB6FDB, 63 bytes)
 */
uint16_t trig_menu_update_touch_field(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x22U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(cur_val) != (uint16_t)(2U)) goto L_00B5;
    acc = trig_menu_handle_operation_init();
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_00B9;
L_00B5:
    acc = (uint16_t)(0U);
    goto L_00C4;
L_00B9:
    acc = chan_ui_dispatch_state_config(mode_arg);
L_00C4:
    return acc;
}

/**
 * @brief Trigger coupling menu: Process subsystem entry/record
 * @address B6F5:00CA (phys 0xB701A, 46 bytes)
 */
uint16_t trig_menu_process_entry(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x22U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(cur_val) != (uint16_t)(2U)) goto L_00F0;
    acc = (uint16_t)(1U);
    goto L_00F2;
L_00F0:
    acc = (uint16_t)(0U);
L_00F2:
    return acc;
}

/**
 * @brief Trigger coupling menu: Process subsystem entry/record (init)
 * @address B6F5:00F8 (phys 0xB7048, 41 bytes)
 */
uint16_t trig_menu_process_entry_init(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB6F5U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xB6F5U, 0x850U));
    data_seg = mem_rd16(0xB6F5U, (uint16_t)(0x850U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2AU)));
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(0xB6F5U, 0x856U))) goto L_011B;
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(0xB6F5U, 0x854U))) goto L_011B;
    acc = (uint16_t)(1U);
    goto L_011D;
L_011B:
    acc = (uint16_t)(0U);
L_011D:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Trigger coupling menu: Process subsystem entry/record (reset)
 * @address B6F5:0121 (phys 0xB7071, 48 bytes)
 */
uint16_t trig_menu_process_entry_reset(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x22U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)(cur_val);
    if ((uint16_t)(acc) != (uint16_t)(mode_arg)) goto L_0149;
    acc = (uint16_t)(1U);
    goto L_014B;
L_0149:
    acc = (uint16_t)(0U);
L_014B:
    return acc;
}

/**
 * @brief Trigger coupling menu: Process subsystem entry/record (setup)
 * @address B6F5:0151 (phys 0xB70A1, 49 bytes)
 */
uint16_t trig_menu_process_entry_setup(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(9U);
    acc = (uint16_t)(0x22U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_017A;
    acc = (uint16_t)(1U);
    goto L_017C;
L_017A:
    acc = (uint16_t)(0U);
L_017C:
    return acc;
}

/**
 * @brief Trigger coupling menu: Execute subsystem operation (init)
 * @address B6F5:0182 (phys 0xB70D2, 113 bytes)
 */
uint16_t trig_menu_handle_operation_init(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB6F5U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    state_val = (uint16_t)(0U);
    cur_val = (uint16_t)(0U);
L_0194:
    if ((int16_t)(cur_val) >= (int16_t)(0x88U)) goto L_01EA;
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB6F5U, 0x84EU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB6F5U, 0x84AU)));
    data_seg = (uint16_t)(mem_rd16(0xB6F5U, 0x84CU));
    if (((mem_rd16(data_seg, dst_off)) & (0x100U)) == 0U) goto L_01BA;
    acc = (uint16_t)(1U);
    goto L_01BC;
L_01BA:
    acc = (uint16_t)(0U);
L_01BC:
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_01E0;
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB6F5U, 0x84EU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB6F5U, 0x84AU)));
    data_seg = (uint16_t)(mem_rd16(0xB6F5U, 0x84CU));
    if (((mem_rd16(data_seg, dst_off)) & (8U)) == 0U) goto L_01E0;
    acc = (uint16_t)(1U);
    goto L_01E2;
L_01E0:
    acc = (uint16_t)(0U);
L_01E2:
    state_val = (uint16_t)((uint16_t)(state_val) | (uint16_t)(acc));
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_0194;
L_01EA:
    acc = (uint16_t)(state_val);
    (void)hi_word;
    return acc;
}

/**
 * @brief Trigger coupling menu: Handle menu softkey/panel action
 * @address B6F5:01F3 (phys 0xB7143, 136 bytes)
 */
uint16_t trig_menu_handle_menu_item(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB6F5U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x22U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(tmp_word) != (uint16_t)(2U)) goto L_0273;
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = delay_menu_set_param(acc, stack_seg, acc, stack_seg);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(state_val));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB6F5U, 0x84EU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB6F5U, 0x84AU)));
    data_seg = (uint16_t)(mem_rd16(0xB6F5U, 0x84CU));
    if (((mem_rd16(data_seg, dst_off)) & (0x100U)) == 0U) goto L_024A;
    acc = (uint16_t)(1U);
    goto L_024C;
L_024A:
    acc = (uint16_t)(0U);
L_024C:
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0273;
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(state_val));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB6F5U, 0x84EU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB6F5U, 0x84AU)));
    data_seg = (uint16_t)(mem_rd16(0xB6F5U, 0x84CU));
    if (((mem_rd16(data_seg, dst_off)) & (0x20U)) == 0U) goto L_0273;
    acc = (uint16_t)(1U);
    goto L_0275;
L_0273:
    acc = (uint16_t)(0U);
L_0275:
    (void)hi_word;
    return acc;
}

/**
 * @brief Trigger coupling menu: Process subsystem entry/record (config)
 * @address B6F5:027B (phys 0xB71CB, 46 bytes)
 */
uint16_t trig_menu_process_entry_config(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x22U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_02A0;
    acc = (uint16_t)(0U);
    goto L_02A3;
L_02A0:
    acc = (uint16_t)(1U);
L_02A3:
    return acc;
}

/**
 * @brief Trigger coupling menu: Update touchscreen/softkey menu field (init)
 * @address B6F5:02A9 (phys 0xB71F9, 118 bytes)
 */
uint16_t trig_menu_update_touch_field_init(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    tmp_word = (uint16_t)(0x105U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x22U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(entry_off) == (uint16_t)(3U)) goto L_02D7;
    if ((uint16_t)(entry_off) != (uint16_t)(4U)) goto L_02DE;
L_02D7:
    state_val = (uint16_t)(9U);
    goto L_02E3;
L_02DE:
    state_val = (uint16_t)(7U);
L_02E3:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x22U);
    acc = trampoline_b1_aae8_0009(acc, state_val, acc, acc, stack_seg);
    if ((uint16_t)(entry_off) != (uint16_t)(1U)) goto L_0307;
    cur_val = (uint16_t)(0U);
    goto L_030C;
L_0307:
    cur_val = (uint16_t)(1U);
L_030C:
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)tmp_word;
    return acc;
}

/**
 * @brief Trigger coupling menu: Update touchscreen/softkey menu field (reset)
 * @address B6F5:031F (phys 0xB726F, 37 bytes)
 */
uint16_t trig_menu_update_touch_field_reset(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    state_val = (uint16_t)(0x34U);
    cur_val = (uint16_t)(4U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Trigger coupling menu: Update touchscreen/softkey menu field (setup)
 * @address B6F5:0344 (phys 0xB7294, 32 bytes)
 */
uint16_t trig_menu_update_touch_field_setup(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    cur_val = (uint16_t)(0x18U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    return acc;
}

/**
 * @brief Trigger coupling menu: Read/return compact state flag or constant
 * @address B6F5:0364 (phys 0xB72B4, 9 bytes)
 */
uint16_t trig_menu_get_state_flag(void)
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
 * @brief Trigger coupling menu: Update touchscreen/softkey menu field (config)
 * @address B6F5:036D (phys 0xB72BD, 74 bytes)
 */
uint16_t trig_menu_update_touch_field_config(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(5U);
    acc = (uint16_t)(0x22U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    tmp_word = (uint16_t)(0x16U);
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_039F;
    state_val = (uint16_t)(1U);
    goto L_03A4;
L_039F:
    state_val = (uint16_t)(0U);
L_03A4:
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)state_val;
    (void)tmp_word;
    return acc;
}

/**
 * @brief Trigger coupling menu: Update touchscreen/softkey menu field (open)
 * @address B6F5:03B7 (phys 0xB7307, 79 bytes)
 */
uint16_t trig_menu_update_touch_field_open(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x22U);
    acc = trampoline_b1_aae8_0009(acc, mode_arg, acc, acc, stack_seg);
    tmp_word = (uint16_t)(0xFU);
    acc = (uint16_t)(mode_arg);
    state_val = (uint16_t)(acc);
    if ((uint16_t)(entry_off) != (uint16_t)(1U)) goto L_03EE;
    cur_val = (uint16_t)(0U);
    goto L_03F3;
L_03EE:
    cur_val = (uint16_t)(1U);
L_03F3:
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    return acc;
}

/**
 * @brief Trigger coupling menu: Update touchscreen/softkey menu field (close)
 * @address B6F5:0406 (phys 0xB7356, 111 bytes)
 */
uint16_t trig_menu_update_touch_field_close(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;

    if ((uint16_t)(mode_arg) != (uint16_t)(0U)) goto L_042B;
    entry_off = (uint16_t)(0x34U);
    loop_idx = (uint16_t)(2U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
L_042B:
    entry_off = (uint16_t)(0x4EU);
    acc = (uint16_t)(mode_arg);
    tmp_word = (uint16_t)(acc);
    if ((uint16_t)(mode_arg) != (uint16_t)(3U)) goto L_0443;
    state_val = (uint16_t)(1U);
    goto L_0462;
L_0443:
    if ((uint16_t)(mode_arg) != (uint16_t)(4U)) goto L_0450;
    state_val = (uint16_t)(2U);
    goto L_0462;
L_0450:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = delay_menu_set_param(acc, stack_seg, acc, stack_seg);
L_0462:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)tmp_word;
    (void)loop_idx;
    (void)entry_off;
    return acc;
}

/**
 * @brief Format trigger coupling mode label
 * @address B6F5:0475 (phys 0xB73C5, 86 bytes)
 * @strings "Coupling", "External", "%^10s%^10s%^10s"
 */
uint16_t trig_menu_format_coupling(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0x22U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_049F;
    acc = (uint16_t)(0xDC6U);
    goto L_04A3;
L_049F:
    acc = (uint16_t)(0xDC9U);
L_04A3:
    acc = (uint16_t)(0xDBDU);
    acc = (uint16_t)(0xDB4U);
    acc = (uint16_t)(0xDA4U);
    acc = sprintf_b(mem_rd16(0xB6F5U, 0x858U), mem_rd16(0xB6F5U, 0x85AU), acc, 0xB6F5U, acc, 0xB6F5U, acc, 0xB6F5U, acc, 0xB6F5U);
    return acc;
}

/**
 * @brief Trigger coupling menu: handle 'Coupling'
 * @address B6F5:04CB (phys 0xB741B, 86 bytes)
 * @strings "Coupling", "Dly Line", "%^10s%^10s%^10s"
 */
uint16_t trig_menu_coupling(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(8U);
    acc = (uint16_t)(0x22U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_04F5;
    acc = (uint16_t)(0xDEEU);
    goto L_04F9;
L_04F5:
    acc = (uint16_t)(0xDF1U);
L_04F9:
    acc = (uint16_t)(0xDE5U);
    acc = (uint16_t)(0xDDCU);
    acc = (uint16_t)(0xDCCU);
    acc = sprintf_b(mem_rd16(0xB6F5U, 0x858U), mem_rd16(0xB6F5U, 0x85AU), acc, 0xB6F5U, acc, 0xB6F5U, acc, 0xB6F5U, acc, 0xB6F5U);
    return acc;
}

/**
 * @brief Format external trigger source label
 * @address B6F5:0521 (phys 0xB7471, 178 bytes)
 * @strings "X10", "Trg Gain", "Dly Line"
 */
uint16_t trig_menu_format_external_src(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x22U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(state_val) == (uint16_t)(3U)) goto L_054A;
    if ((uint16_t)(state_val) != (uint16_t)(4U)) goto L_0583;
L_054A:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(9U);
    acc = (uint16_t)(0x22U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_056E;
    acc = (uint16_t)(0xE1AU);
    goto L_0572;
L_056E:
    acc = (uint16_t)(0xE1DU);
L_0572:
    acc = (uint16_t)(0xE0FU);
    acc = (uint16_t)(0xE04U);
    acc = (uint16_t)(0xDF4U);
    goto L_05BA;
L_0583:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(7U);
    acc = (uint16_t)(0x22U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_05A7;
    acc = (uint16_t)(0xE44U);
    goto L_05AB;
L_05A7:
    acc = (uint16_t)(0xE47U);
L_05AB:
    acc = (uint16_t)(0xE3AU);
    acc = (uint16_t)(0xE31U);
    acc = (uint16_t)(0xE21U);
L_05BA:
    acc = sprintf_b(mem_rd16(0xB6F5U, 0x858U), mem_rd16(0xB6F5U, 0x85AU), acc, 0xB6F5U, acc, 0xB6F5U, acc, 0xB6F5U, acc, 0xB6F5U);
    return acc;
}

/**
 * @brief Trigger coupling menu: handle 'External'
 * @address B6F5:05D3 (phys 0xB7523, 291 bytes)
 * @strings "External", "Source", "%^10s%^10s%^10s"
 */
uint16_t trig_menu_external(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB6F5U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x22U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(loop_idx) != (uint16_t)(1U)) goto L_060C;
    acc = (uint16_t)(0xE68U);
    acc = (uint16_t)(0xE62U);
    acc = (uint16_t)(0xE5BU);
    acc = (uint16_t)(0xE4BU);
    goto L_06DD;
L_060C:
    if ((uint16_t)(loop_idx) != (uint16_t)(0U)) goto L_0628;
    acc = (uint16_t)(0xE8EU);
    acc = (uint16_t)(0xE88U);
    acc = (uint16_t)(0xE81U);
    acc = (uint16_t)(0xE71U);
    goto L_06DD;
L_0628:
    if ((uint16_t)(loop_idx) != (uint16_t)(2U)) goto L_06A9;
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = delay_menu_set_param(acc, stack_seg, acc, stack_seg);
    acc = (uint16_t)(tmp_word);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(state_val));
    acc = chan_id_to_group(acc);
    cur_val = (uint16_t)(acc);
    if ((int16_t)(tmp_word) <= (int16_t)(0xAU)) goto L_065F;
    entry_seg = (uint16_t)(0xE97U);
    goto L_0664;
L_065F:
    entry_seg = (uint16_t)(0xEB1U);
L_0664:
    entry_off = (uint16_t)(0xB6F5U);
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB6F5U, 0x85CU)));
    data_seg = (uint16_t)(mem_rd16(0xB6F5U, 0x85EU));
    acc = (uint16_t)(0xED8U);
    acc = (uint16_t)(0xED2U);
    acc = (uint16_t)(0xECBU);
    acc = sprintf_b(mem_rd16(0xB6F5U, 0x858U), mem_rd16(0xB6F5U, 0x85AU), entry_seg, entry_off, acc, 0xB6F5U, acc, 0xB6F5U, acc, 0xB6F5U, mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), tmp_word);
    goto L_06F0;
L_06A9:
    if ((uint16_t)(loop_idx) != (uint16_t)(3U)) goto L_06C4;
    acc = (uint16_t)(0xEFDU);
    acc = (uint16_t)(0xEF7U);
    acc = (uint16_t)(0xEF0U);
    acc = (uint16_t)(0xEE0U);
    goto L_06DD;
L_06C4:
    if ((uint16_t)(loop_idx) != (uint16_t)(4U)) goto L_06F0;
    acc = (uint16_t)(0xF25U);
    acc = (uint16_t)(0xF1FU);
    acc = (uint16_t)(0xF18U);
    acc = (uint16_t)(0xF08U);
L_06DD:
    acc = sprintf_b(mem_rd16(0xB6F5U, 0x858U), mem_rd16(0xB6F5U, 0x85AU), acc, 0xB6F5U, acc, 0xB6F5U, acc, 0xB6F5U, acc, 0xB6F5U);
L_06F0:
    return acc;
}

/**
 * @brief Trigger coupling menu: handle 'Level'
 * @address B6F5:06F6 (phys 0xB7646, 101 bytes)
 * @strings "Level", "%^10s", "%^10s%^10s%^10s"
 */
uint16_t trig_menu_level(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = chan_ui_handle_menu_item_init();
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0725;
    acc = (uint16_t)(0xF36U);
    acc = (uint16_t)(0xF30U);
    acc = sprintf_b(mem_rd16(0xB6F5U, 0x858U), mem_rd16(0xB6F5U, 0x85AU), acc, 0xB6F5U, acc, 0xB6F5U);
    goto L_0755;
L_0725:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = ui_fmt_format_float_val_init(acc, stack_seg);
    acc = (uint16_t)(0xF52U);
    acc = (uint16_t)(0xF4CU);
    acc = (uint16_t)(0xF3CU);
    acc = sprintf_b(mem_rd16(0xB6F5U, 0x858U), mem_rd16(0xB6F5U, 0x85AU), acc, 0xB6F5U, acc, 0xB6F5U, acc, 0xB6F5U, acc, hi_word);
L_0755:
    return acc;
}

/**
 * @brief Trigger coupling menu: handle 'Sync'
 * @address B6F5:075B (phys 0xB76AB, 42 bytes)
 * @strings "Sync", "Countdown", "%^10s%^10s"
 */
uint16_t trig_menu_sync(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0xF69U);
    acc = (uint16_t)(0xF5FU);
    acc = (uint16_t)(0xF54U);
    acc = sprintf_b(mem_rd16(0xB6F5U, 0x858U), mem_rd16(0xB6F5U, 0x85AU), acc, 0xB6F5U, acc, 0xB6F5U, acc, 0xB6F5U);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Trigger coupling menu: handle 'Slope'
 * @address B6F5:0785 (phys 0xB76D5, 89 bytes)
 * @strings "Slope"
 */
uint16_t trig_menu_slope(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x22U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(state_val) != (uint16_t)(0U)) goto L_07AF;
    acc = (uint16_t)(0xF6EU);
    hi_word = (uint16_t)(0xB6F5U);
    goto L_07D8;
L_07AF:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(6U);
    acc = (uint16_t)(0x22U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xB6F5U, (uint16_t)(dst_off + 0x860U)));
    hi_word = (uint16_t)(mem_rd16(0xB6F5U, (uint16_t)(dst_off + 0x862U)));
L_07D8:
    (void)hi_word;
    return acc;
}

/**
 * @brief Trigger coupling menu: handle 'Auto'
 * @address B6F5:07DE (phys 0xB772E, 86 bytes)
 * @strings "Auto", "Normal", "Mode"
 */
uint16_t trig_menu_auto(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(5U);
    acc = (uint16_t)(0x22U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_0808;
    acc = (uint16_t)(0xF8FU);
    goto L_080C;
L_0808:
    acc = (uint16_t)(0xF94U);
L_080C:
    acc = (uint16_t)(0xF8EU);
    acc = (uint16_t)(0xF89U);
    acc = (uint16_t)(0xF79U);
    acc = sprintf_b(mem_rd16(0xB6F5U, 0x858U), mem_rd16(0xB6F5U, 0x85AU), acc, 0xB6F5U, acc, 0xB6F5U, acc, 0xB6F5U, acc, 0xB6F5U);
    return acc;
}

/**
 * @brief Trigger coupling menu: Invoke subsystem helper action (init)
 * @address B6F5:0834 (phys 0xB7784, 21 bytes)
 */
uint16_t trig_menu_call_sub_action_init(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x6CU);
    acc = channel_selector_build_groups(acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Measurement selection menu: Invoke subsystem helper action
 * @address B7F7:0000 (phys 0xB7F70, 26 bytes)
 */
uint16_t meas_menu_call_sub_action(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = common_dsy_sync_frame();
    if ((uint16_t)(acc) != (uint16_t)(4U)) goto L_0014;
    acc = (uint16_t)(1U);
    goto L_0016;
L_0014:
    acc = (uint16_t)(0U);
L_0016:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Measurement selection menu: Update touchscreen/softkey menu field
 * @address B7F7:001A (phys 0xB7F8A, 37 bytes)
 */
uint16_t meas_menu_update_touch_field(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    state_val = (uint16_t)(0x73U);
    cur_val = (uint16_t)(1U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Measurement selection menu: Update touchscreen/softkey menu field (init)
 * @address B7F7:003F (phys 0xB7FAF, 37 bytes)
 */
uint16_t meas_menu_update_touch_field_init(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    state_val = (uint16_t)(0x73U);
    cur_val = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Measurement selection menu: Invoke subsystem helper action (init)
 * @address B7F7:0064 (phys 0xB7FD4, 32 bytes)
 */
uint16_t meas_menu_call_sub_action_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = meas_get_nth_active_id(mode_arg);
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) goto L_007E;
    acc = (uint16_t)(1U);
    goto L_0080;
L_007E:
    acc = (uint16_t)(0U);
L_0080:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Measurement selection menu: Update compact parameter/status word
 * @address B7F7:0084 (phys 0xB7FF4, 26 bytes)
 */
uint16_t meas_menu_set_param_word(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB7F7U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xB7F7U, 0xD2EU));
    data_seg = mem_rd16(0xB7F7U, (uint16_t)(0xD2EU + 2U));
    if ((int16_t)(mem_rd16(data_seg, dst_off)) < (int16_t)(0U)) goto L_0098;
    acc = (uint16_t)(1U);
    goto L_009A;
L_0098:
    acc = (uint16_t)(0U);
L_009A:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Measurement selection menu: Process subsystem entry/record
 * @address B7F7:009E (phys 0xB800E, 69 bytes)
 */
uint16_t meas_menu_process_entry(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB7F7U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    dst_off = (uint16_t)(mem_rd16(0xB7F7U, 0xD2EU));
    data_seg = mem_rd16(0xB7F7U, (uint16_t)(0xD2EU + 2U));
    acc = (uint16_t)(0x14U);
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((uint16_t)(cur_val) == (uint16_t)(0U)) goto L_00DB;
    acc = meas_get_nth_active_id(mode_arg);
    if ((uint16_t)(acc) != (uint16_t)(cur_val)) goto L_00DB;
    acc = (uint16_t)(1U);
    goto L_00DD;
L_00DB:
    acc = (uint16_t)(0U);
L_00DD:
    return acc;
}

/**
 * @brief Measurement selection menu: Process subsystem entry/record (init)
 * @address B7F7:00E3 (phys 0xB8053, 66 bytes)
 */
uint16_t meas_menu_process_entry_init(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB7F7U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xB7F7U, 0xD32U));
    data_seg = mem_rd16(0xB7F7U, (uint16_t)(0xD32U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2AU)));
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(0xB7F7U, 0xD38U))) goto L_0101;
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(0xB7F7U, 0xD36U))) goto L_011A;
L_0101:
    dst_off = (uint16_t)(mem_rd16(0xB7F7U, 0xD32U));
    data_seg = mem_rd16(0xB7F7U, (uint16_t)(0xD32U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2AU)));
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(0xB7F7U, 0xD3CU))) goto L_011F;
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(0xB7F7U, 0xD3AU))) goto L_011F;
L_011A:
    acc = (uint16_t)(1U);
    goto L_0121;
L_011F:
    acc = (uint16_t)(0U);
L_0121:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Measurement selection menu: Process subsystem entry/record (reset)
 * @address B7F7:0125 (phys 0xB8095, 41 bytes)
 */
uint16_t meas_menu_process_entry_reset(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB7F7U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xB7F7U, 0xD32U));
    data_seg = mem_rd16(0xB7F7U, (uint16_t)(0xD32U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2AU)));
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(0xB7F7U, 0xD40U))) goto L_0148;
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(0xB7F7U, 0xD3EU))) goto L_0148;
    acc = (uint16_t)(1U);
    goto L_014A;
L_0148:
    acc = (uint16_t)(0U);
L_014A:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Measurement selection menu: Process subsystem entry/record (setup)
 * @address B7F7:014E (phys 0xB80BE, 66 bytes)
 */
uint16_t meas_menu_process_entry_setup(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    acc = meas_get_nth_active_id(mode_arg);
    cur_val = (uint16_t)(acc);
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) goto L_0187;
    acc = meas_find_table_index(acc);
    state_val = (uint16_t)(acc);
    if ((int16_t)(acc) < (int16_t)(0U)) goto L_0187;
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB7F7U, 0xD42U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0xB7F7U, (uint16_t)(dst_off + 0xD72U)));
    goto L_018A;
L_0187:
    acc = (uint16_t)(0xFFFFU);
L_018A:
    (void)hi_word;
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Measurement selection menu: Update touchscreen/softkey menu field (reset)
 * @address B7F7:0190 (phys 0xB8100, 58 bytes)
 */
uint16_t meas_menu_update_touch_field_reset(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB7F7U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    acc = meas_get_nth_active_id(mode_arg);
    dst_off = (uint16_t)(mem_rd16(0xB7F7U, 0xD44U));
    data_seg = mem_rd16(0xB7F7U, (uint16_t)(0xD44U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) goto L_01C4;
    state_val = (uint16_t)(0x45U);
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
L_01C4:
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Measurement selection menu: Format display text (%^10s%^10s)
 * @address B7F7:01CA (phys 0xB813A, 242 bytes)
 * @strings "%^10s%^10s"
 */
uint16_t meas_menu_format_display_text(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    acc = meas_get_nth_active_id(mode_arg);
    cur_val = (uint16_t)(acc);
    if ((uint16_t)(acc) != (uint16_t)(0xFFFFU)) goto L_01E8;
    goto L_029F;
L_01E8:
    acc = meas_find_table_index(acc);
    state_val = (uint16_t)(acc);
    if ((int16_t)(acc) >= (int16_t)(0U)) goto L_01FB;
    goto L_029F;
L_01FB:
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xBU);
    acc = (uint16_t)(0x10U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(tmp_word) != (uint16_t)(1U)) goto L_0271;
    acc = (uint16_t)(state_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB7F7U, 0xD42U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(0x11E1U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = sprintf_b(acc, stack_seg, acc, 0xB7F7U, mem_rd16(0xB7F7U, (uint16_t)(dst_off + 0xD66U)), mem_rd16(0xB7F7U, (uint16_t)(dst_off + 0xD68U)));
    acc = (uint16_t)(state_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB7F7U, 0xD42U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0x11E5U);
L_025C:
    acc = sprintf_b(mem_rd16(0xB7F7U, 0xD48U), mem_rd16(0xB7F7U, 0xD4AU), acc, 0xB7F7U, acc, stack_seg, mem_rd16(0xB7F7U, (uint16_t)(dst_off + 0xD6AU)), mem_rd16(0xB7F7U, (uint16_t)(dst_off + 0xD6CU)));
    goto L_02B6;
L_0271:
    acc = (uint16_t)(state_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB7F7U, 0xD42U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(state_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB7F7U, 0xD42U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(0x11F0U);
    goto L_025C;
L_029F:
    acc = (uint16_t)(0x11FBU);
    acc = sprintf_b(mem_rd16(0xB7F7U, 0xD48U), mem_rd16(0xB7F7U, 0xD4AU), acc, 0xB7F7U);
L_02B6:
    (void)hi_word;
    (void)cur_val;
    return acc;
}

/**
 * @brief Measurement selection menu: handle 'one period'
 * @address B7F7:0375 (phys 0xB82E5, 1366 bytes)
 * @strings "%7E", "%7EV", "one period"
 */
uint16_t meas_menu_one_period(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB7F7U;
    uint16_t extra_seg = 0xB7F7U;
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

    fpu_wait();
    fpu_push(fpu_rd_f64(0xB7F7U, 0xD4CU));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x8U), fpu_pop());
    state_val = (uint16_t)(1U);
    tmp_word = (uint16_t)(0U);
    acc = (uint16_t)(val_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB7F7U, 0xD58U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB7F7U, 0xD54U)));
    data_seg = (uint16_t)(mem_rd16(0xB7F7U, 0xD56U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x12U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U)));
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(hi_word));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_03BA;
    acc = (uint16_t)(1U);
    goto L_03BC;
L_03BA:
    acc = (uint16_t)(0U);
L_03BC:
    entry_seg = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = (uint16_t)(0x16U);
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, acc, idx_arg, acc, stack_seg);
    acc = (uint16_t)(val_arg);
    if ((uint16_t)(acc) <= (uint16_t)(0x2DU)) goto L_03E2;
    goto L_088D;
L_03E2:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_0886;
        case 1U: goto L_088D;
        case 2U: goto L_088D;
        case 3U: goto L_088D;
        case 4U: goto L_088D;
        case 5U: goto L_088D;
        case 6U: goto L_088D;
        case 7U: goto L_088D;
        case 8U: goto L_088D;
        case 9U: goto L_04E7;
        case 10U: goto L_04E7;
        case 13U: goto L_06D3;
        case 14U: goto L_05A7;
        case 15U: goto L_05A7;
        case 16U: goto L_05A7;
        case 17U: goto L_05A7;
        case 18U: goto L_0763;
        case 19U: goto L_077A;
        case 20U: goto L_0720;
        case 21U: goto L_0740;
        case 22U: goto L_05A7;
        case 23U: goto L_05A7;
        case 24U: goto L_0522;
        case 25U: goto L_0522;
        case 26U: goto L_04E7;
        case 27U: goto L_0851;
        case 28U: goto L_0851;
        case 29U: goto L_0886;
        case 30U: goto L_0886;
        case 31U: goto L_0851;
        case 32U: goto L_0886;
        case 33U: goto L_069E;
        case 34U: goto L_07D3;
        case 35U: goto L_07D3;
        case 36U: goto L_049A;
        case 37U: goto L_07D3;
        case 38U: goto L_0794;
        case 39U: goto L_0812;
        case 40U: goto L_0812;
        case 41U: goto L_0794;
        case 42U: goto L_0812;
        case 43U: goto L_069E;
        case 44U: goto L_069E;
        case 45U: goto L_049A;
        default: break;
    }
    { uint16_t swap_tmp = (uint16_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))); mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)(LO_BYTE(count))); SET_LO(count, swap_tmp); }
    count = (uint16_t)((uint16_t)(base + src_off));
    count = (uint16_t)((uint16_t)(base + src_off));
    count = (uint16_t)((uint16_t)(base + src_off));
    count = (uint16_t)((uint16_t)(base + src_off));
    count = (uint16_t)((uint16_t)(base + src_off));
    count = (uint16_t)((uint16_t)(base + src_off));
    count = (uint16_t)((uint16_t)(base + src_off));
    count = (uint16_t)((uint16_t)(base + src_off));
    outw(0x0004U, (uint16_t)(acc));
    outw(0x0004U, (uint16_t)(acc));
    dst_off = (uint16_t)((uint16_t)(dst_off) + 1U);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x47U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xD3U));
    /* cmpsw word ptr [si], word ptr es:[di] */
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x5A7U));
    /* cmpsw word ptr [si], word ptr es:[di] */
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x5A7U));
    /* arpl word ptr [bx], ax */
    /* jp 0x41a */
    mem_wr8(data_seg, base, (uint8_t)((uint8_t)(mem_rd8(data_seg, base)) & (uint8_t)(LO_BYTE(acc))));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    extra_seg = (uint16_t)(extra_seg);
    /* cmpsw word ptr [si], word ptr es:[di] */
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x5A7U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) & (uint8_t)(mem_rd8(data_seg, dst_off)));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) & (uint8_t)(mem_rd8(data_seg, dst_off)));
    outw(0x0004U, (uint16_t)(acc));
    mem_wr8(data_seg, (uint16_t)(base + dst_off + 0x8U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + dst_off + 0x8U))) | (uint8_t)(LO_BYTE(hi_word))));
    { uint16_t swap_tmp = (uint16_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))); mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)(LO_BYTE(count))); SET_LO(count, swap_tmp); }
    { uint16_t swap_tmp = (uint16_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))); mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)(LO_BYTE(count))); SET_LO(count, swap_tmp); }
    SET_LO(active_id, (uint8_t)(LO_BYTE(active_id)) | (uint8_t)(LO_BYTE(acc)));
    mem_wr16(data_seg, base, (uint16_t)(rotl16((uint16_t)(mem_rd16(data_seg, base)), (uint8_t)(LO_BYTE(count)))));
    mem_wr16(data_seg, base, (uint16_t)(rotl16((uint16_t)(mem_rd16(data_seg, base)), (uint8_t)(LO_BYTE(count)))));
    acc = rom_far_call(0x9407U, 0xD304U, extra_seg, count, count);
    extra_seg = (uint16_t)(0U);
    SET_LO(count, (uint8_t)(LO_BYTE(count)) + (uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) + carry_bit);
    SET_LO(count, (uint8_t)(LO_BYTE(count)) + (uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) + carry_bit);
    { uint16_t swap_tmp = (uint16_t)(stack_sp); stack_sp = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    extra_seg = (uint16_t)(0U);
    SET_LO(count, (uint8_t)(LO_BYTE(count)) + (uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) + carry_bit);
    acc = rom_far_call(0xEA7EU, 0x8304U, extra_seg, extra_seg);
    goto L_08A5;
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(val_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB7F7U, 0xD58U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB7F7U, 0xD54U)));
    data_seg = (uint16_t)(mem_rd16(0xB7F7U, 0xD56U));
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U)), idx_arg, acc, stack_seg);
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    acc = fpu_push_double(mem_rd16(data_seg, (uint16_t)(dst_off + 0x3U)));
    acc = (uint16_t)(0x11FCU);
L_0488:
    acc = sprintf_len(mode_arg, flags_arg, acc, 0xB7F7U);
    goto L_08A5;
L_049A:
    if ((uint16_t)(work_word) != (uint16_t)(0U)) goto L_04A3;
    goto L_08A5;
L_04A3:
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    acc = (uint16_t)(val_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB7F7U, 0xD58U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB7F7U, 0xD54U)));
    data_seg = (uint16_t)(mem_rd16(0xB7F7U, 0xD56U));
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U)), idx_arg, acc, stack_seg);
    acc = (uint16_t)(0x1200U);
L_04D5:
    acc = sprintf_len(mode_arg, flags_arg, acc, 0xB7F7U, retry_cnt);
    goto L_08A5;
L_04E7:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(val_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB7F7U, 0xD58U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB7F7U, 0xD54U)));
    data_seg = (uint16_t)(mem_rd16(0xB7F7U, 0xD56U));
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U)), idx_arg, acc, stack_seg);
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    acc = fpu_push_double();
    acc = (uint16_t)(0x1203U);
    goto L_0488;
L_0522:
    acc = (uint16_t)((uint16_t)(uintptr_t)&match_flag);
    dst_off = (uint16_t)(mem_rd16(0xB7F7U, 0xD2EU));
    data_seg = mem_rd16(0xB7F7U, (uint16_t)(0xD2EU + 2U));
    acc = (uint16_t)(0x15U);
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((uint16_t)(match_flag) != (uint16_t)(1U)) goto L_0563;
    entry_seg = (uint16_t)(0U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1207U);
L_0551:
    acc = sprintf_len(mode_arg, flags_arg, acc, 0xB7F7U, acc, acc);
    goto L_08A5;
L_0563:
    if ((uint16_t)(work_word) != (uint16_t)(0U)) goto L_056C;
    goto L_08A5;
L_056C:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(val_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB7F7U, 0xD58U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB7F7U, 0xD54U)));
    data_seg = (uint16_t)(mem_rd16(0xB7F7U, 0xD56U));
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U)), idx_arg, acc, stack_seg);
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    acc = fpu_push_double(0xB7F7U);
    acc = (uint16_t)(0x120AU);
    goto L_0488;
L_05A7:
    acc = (uint16_t)((uint16_t)(uintptr_t)&match_flag);
    acc = (uint16_t)(0x15U);
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, acc, idx_arg, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(val_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB7F7U, 0xD58U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB7F7U, 0xD54U)));
    data_seg = (uint16_t)(mem_rd16(0xB7F7U, 0xD56U));
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U)), idx_arg, acc, stack_seg);
    if ((uint16_t)(match_flag) == (uint16_t)(1U)) goto L_05F3;
    goto L_068E;
L_05F3:
    entry_seg = (uint16_t)(0U);
    if ((uint16_t)(idx_arg) == (uint16_t)(0x3E7U)) goto L_0602;
    goto L_0683;
L_0602:
    acc = (uint16_t)(val_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB7F7U, 0xD58U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB7F7U, 0xD54U)));
    data_seg = (uint16_t)(mem_rd16(0xB7F7U, 0xD56U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1CU)));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0x131U));
    if ((uint16_t)(acc) > (uint16_t)(4U)) goto L_0673;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_0641;
        case 1U: goto L_064E;
        case 2U: goto L_065B;
        case 3U: goto L_0673;
        case 4U: goto L_0634;
        default: break;
    }
    count = (uint16_t)((uint16_t)(count) + 1U);
    src_off = (uint16_t)((uint16_t)(src_off) - 1U);
    base = (uint16_t)(extra_seg);
    if (1) goto L_0638;
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) ^ (uint8_t)(6U));
L_0634:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
L_0638:
    acc = (uint16_t)(0xBU);
    goto L_0666;
L_0641:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(8U);
    goto L_0666;
L_064E:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0xAU);
    goto L_0666;
L_065B:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(9U);
L_0666:
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, acc, idx_arg, acc, stack_seg);
L_0673:
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    acc = fpu_push_double(idx_arg, acc, stack_seg, idx_arg, acc, stack_seg, idx_arg, acc, stack_seg, extra_seg, extra_seg, 0xB7F7U);
    acc = (uint16_t)(0x120EU);
    goto L_0488;
L_0683:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1213U);
    goto L_0551;
L_068E:
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    acc = fpu_push_double(0xB7F7U, acc, acc, 0xB7F7U);
    acc = (uint16_t)(0x1216U);
    goto L_0488;
L_069E:
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    acc = (uint16_t)(val_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB7F7U, 0xD58U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB7F7U, 0xD54U)));
    data_seg = (uint16_t)(mem_rd16(0xB7F7U, 0xD56U));
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U)), idx_arg, acc, stack_seg);
    acc = (uint16_t)(0x121AU);
    goto L_04D5;
L_06D3:
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(val_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB7F7U, 0xD58U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB7F7U, 0xD54U)));
    data_seg = (uint16_t)(mem_rd16(0xB7F7U, 0xD56U));
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U)), idx_arg, acc, stack_seg);
    if ((uint16_t)(tmp_word) != (uint16_t)(0U)) goto L_070A;
    acc = (uint16_t)(0x121DU);
    goto L_070E;
L_070A:
    acc = (uint16_t)(0x1228U);
L_070E:
    acc = sprintf_b(mode_arg, flags_arg, acc, 0xB7F7U);
    goto L_08A5;
L_0720:
    if ((uint16_t)(work_word) != (uint16_t)(0U)) goto L_0729;
    goto L_08A5;
L_0729:
    fpu_wait();
    fpu_push(0.0);
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x8U), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    acc = fpu_push_double(0xB7F7U, 0xB7F7U, retry_cnt, 0xB7F7U);
    acc = (uint16_t)(0x1233U);
    goto L_0488;
L_0740:
    if ((uint16_t)(work_word) != (uint16_t)(0U)) goto L_0749;
    goto L_08A5;
L_0749:
    fpu_wait();
    fpu_push(fpu_rd_f64(0xB7F7U, 0xD5AU));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x8U), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    acc = fpu_push_double(0xB7F7U);
    acc = (uint16_t)(0x1237U);
    goto L_0488;
L_0763:
    fpu_wait();
    fpu_push(0.0);
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x8U), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    acc = fpu_push_double(0xB7F7U);
    acc = (uint16_t)(0x123BU);
    goto L_0488;
L_077A:
    fpu_wait();
    fpu_push(fpu_rd_f64(0xB7F7U, 0xD5AU));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x8U), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    acc = fpu_push_double(0xB7F7U);
    acc = (uint16_t)(0x123FU);
    goto L_0488;
L_0794:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(val_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB7F7U, 0xD58U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB7F7U, 0xD54U)));
    data_seg = (uint16_t)(mem_rd16(0xB7F7U, 0xD56U));
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U)), idx_arg, acc, stack_seg);
    if ((uint16_t)(state_val) != (uint16_t)(0U)) goto L_07CC;
    acc = (uint16_t)(0x1243U);
    goto L_070E;
L_07CC:
    acc = (uint16_t)(0x1246U);
    goto L_070E;
L_07D3:
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = (uint16_t)(val_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB7F7U, 0xD58U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB7F7U, 0xD54U)));
    data_seg = (uint16_t)(mem_rd16(0xB7F7U, 0xD56U));
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U)), idx_arg, acc, stack_seg);
    if ((uint16_t)(saved_val) != (uint16_t)(0U)) goto L_080B;
    acc = (uint16_t)(0x124AU);
    goto L_070E;
L_080B:
    acc = (uint16_t)(0x124CU);
    goto L_070E;
L_0812:
    acc = (uint16_t)((uint16_t)(uintptr_t)&match_flag);
    acc = (uint16_t)(val_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB7F7U, 0xD58U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB7F7U, 0xD54U)));
    data_seg = (uint16_t)(mem_rd16(0xB7F7U, 0xD56U));
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U)), idx_arg, acc, stack_seg);
    if ((uint16_t)(match_flag) != (uint16_t)(0U)) goto L_084A;
    acc = (uint16_t)(0x124EU);
    goto L_070E;
L_084A:
    acc = (uint16_t)(0x1257U);
    goto L_070E;
L_0851:
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(val_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB7F7U, 0xD58U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB7F7U, 0xD54U)));
    data_seg = (uint16_t)(mem_rd16(0xB7F7U, 0xD56U));
    acc = (uint16_t)(0x10U);
    acc = trampoline_b1_aae8_0009(acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U)), acc, acc, stack_seg);
    acc = (uint16_t)(0x1260U);
    goto L_04D5;
L_0886:
    acc = (uint16_t)(0x1263U);
    goto L_070E;
L_088D:
    acc = (uint16_t)(0x1264U);
    acc = sprintf_b(mode_arg, flags_arg, acc, 0xB7F7U);
    entry_seg = (uint16_t)(0U);
L_08A5:
    if ((uint16_t)(entry_seg) == (uint16_t)(0U)) goto L_08BF;
    acc = common_rom_f98b_0000_fn(mode_arg, flags_arg, entry_off, loop_idx);
L_08BF:
    acc = (uint16_t)(mode_arg);
    hi_word = (uint16_t)(flags_arg);
    return acc;
}

/**
 * @brief Measurement selection menu: handle 'VVs'
 * @address B7F7:08CB (phys 0xB883B, 347 bytes)
 * @strings "VVs"
 */
uint16_t meas_menu_vvs(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB7F7U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t stack_sp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    acc = (uint16_t)(0U);
    SET_LO(loop_idx, LO_BYTE(acc));
    /* cwde  */
    SET_LO(entry_off, LO_BYTE(acc));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    acc = meas_find_table_index(cmd_arg);
    cur_val = (uint16_t)(acc);
    if ((int16_t)(acc) >= (int16_t)(0U)) goto L_08FF;
    goto L_0A1A;
L_08FF:
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB7F7U, 0xD42U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(0x1266U);
    acc = sprintf_b(mode_arg, flags_arg, acc, 0xB7F7U, mem_rd16(0xB7F7U, (uint16_t)(dst_off + 0xD66U)), mem_rd16(0xB7F7U, (uint16_t)(dst_off + 0xD68U)));
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB7F7U, 0xD42U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0xB7F7U, (uint16_t)(dst_off + 0xD74U)));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0x13DU));
    if ((uint16_t)(acc) <= (uint16_t)(0xFU)) goto L_093D;
    goto L_0A07;
L_093D:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_0966;
        case 1U: goto L_0A01;
        case 2U: goto L_09B4;
        case 3U: goto L_09B4;
        case 4U: goto L_09B4;
        case 5U: goto L_09B4;
        case 6U: goto L_09B4;
        case 7U: goto L_09B4;
        case 8U: goto L_0966;
        case 9U: goto L_0966;
        case 10U: goto L_0966;
        case 11U: goto L_0966;
        case 12U: goto L_09F5;
        case 13U: goto L_09F5;
        case 14U: goto L_09FB;
        case 15U: goto L_0966;
        default: break;
    }
    mem_wr32(data_seg, (uint16_t)(base + dst_off), (uint32_t)((uint16_t)(mem_rd32(data_seg, (uint16_t)(base + dst_off))) | (uint16_t)(0U)));
    SET_HI(hi_word, (uint8_t)(HI_BYTE(hi_word)) | (uint8_t)(mem_rd8(data_seg, (uint16_t)(src_off - 0x4BF7U))));
    mem_wr16(data_seg, (uint16_t)(src_off - 0x4BF7U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(src_off - 0x4BF7U))) | (uint16_t)(src_off)));
    mem_wr16(data_seg, (uint16_t)(src_off - 0x4BF7U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(src_off - 0x4BF7U))) | (uint16_t)(src_off)));
    mem_wr16(stack_seg, (uint16_t)(frame_bp + 0x9U), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x9U))) | (uint16_t)(stack_sp)));
    mem_wr32(stack_seg, (uint16_t)(frame_bp + 0x9U), (uint32_t)((uint16_t)(mem_rd32(stack_seg, (uint16_t)(frame_bp + 0x9U))) | (uint16_t)(0U)));
    (void)((uint16_t)(0U) | (uint16_t)(0U));
    frame_bp = (uint16_t)((uint16_t)(frame_bp) | (uint16_t)(src_off));
    base = (uint16_t)((uint16_t)(base) | (uint16_t)(dst_off));
    mem_wr16(stack_seg, (uint16_t)(frame_bp + 0x9U), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x9U))) | (uint16_t)(stack_sp)));
L_0966:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    dst_off = (uint16_t)(mem_rd16(0xB7F7U, 0xD2EU));
    data_seg = mem_rd16(0xB7F7U, (uint16_t)(0xD2EU + 2U));
    acc = (uint16_t)(0x2DU);
    acc = (uint16_t)(0x23U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0x15U);
    acc = trampoline_b1_aae8_0009(acc, acc, state_val, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0x1269U);
L_09A3:
    acc = sprintf_b(idx_arg, val_arg, acc, 0xB7F7U, acc, stack_seg);
    goto L_0A1A;
L_09B4:
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    dst_off = (uint16_t)(mem_rd16(0xB7F7U, 0xD2EU));
    data_seg = mem_rd16(0xB7F7U, (uint16_t)(0xD2EU + 2U));
    acc = (uint16_t)(0x1CU);
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0x15U);
    acc = trampoline_b1_aae8_0009(acc, acc, tmp_word, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(0x126CU);
    goto L_09A3;
L_09F5:
    acc = (uint16_t)(0x126FU);
    goto L_0A0B;
L_09FB:
    acc = (uint16_t)(0x1272U);
    goto L_0A0B;
L_0A01:
    acc = (uint16_t)(0x1276U);
    goto L_0A0B;
L_0A07:
    acc = (uint16_t)(0x1279U);
L_0A0B:
    acc = sprintf_b(idx_arg, val_arg, acc, 0xB7F7U);
L_0A1A:
    acc = (uint16_t)(mode_arg);
    hi_word = (uint16_t)(flags_arg);
    return acc;
}

/**
 * @brief Measurement selection menu: Format display/output text string
 * @address B7F7:0A26 (phys 0xB8996, 389 bytes)
 */
uint16_t meas_menu_format_label_text(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB7F7U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    acc = (uint16_t)(0U);
    SET_LO(loop_idx, LO_BYTE(acc));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    acc = acq_menu_process_entry_open(cmd_arg);
    cur_val = (uint16_t)(acc);
    if ((int16_t)(acc) >= (int16_t)(0U)) goto L_0A54;
    goto L_0B9F;
L_0A54:
    if ((uint16_t)(chan_arg) != (uint16_t)(0U)) goto L_0A77;
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB7F7U, 0xD58U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB7F7U, 0xD54U)));
    data_seg = (uint16_t)(mem_rd16(0xB7F7U, 0xD56U));
    acc = (uint16_t)(0x127BU);
    goto L_0A95;
L_0A77:
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB7F7U, 0xD58U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB7F7U, 0xD54U)));
    data_seg = (uint16_t)(mem_rd16(0xB7F7U, 0xD56U));
    acc = (uint16_t)(0x127EU);
L_0A95:
    acc = sprintf_b(mode_arg, flags_arg, acc, 0xB7F7U, mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)), mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU)));
    if ((uint16_t)(chan_arg) != (uint16_t)(0U)) goto L_0AB8;
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    dst_off = (uint16_t)(mem_rd16(0xB7F7U, 0xD2EU));
    data_seg = mem_rd16(0xB7F7U, (uint16_t)(0xD2EU + 2U));
    goto L_0AC1;
L_0AB8:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0x3E7U);
L_0AC1:
    acc = (uint16_t)(0x15U);
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(chan_arg) != (uint16_t)(1U)) goto L_0ADD;
    if ((uint16_t)(state_val) == (uint16_t)(0U)) goto L_0AF1;
L_0ADD:
    if ((uint16_t)(cmd_arg) == (uint16_t)(0xCEU)) goto L_0AF1;
    if ((uint16_t)(cmd_arg) == (uint16_t)(0xCFU)) goto L_0AF1;
    if ((uint16_t)(state_val) != (uint16_t)(0U)) goto L_0B11;
L_0AF1:
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB7F7U, 0xD58U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB7F7U, 0xD54U)));
    data_seg = (uint16_t)(mem_rd16(0xB7F7U, 0xD56U));
    acc = (uint16_t)(0x1281U);
    goto L_0B90;
L_0B11:
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB7F7U, 0xD58U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB7F7U, 0xD54U)));
    data_seg = (uint16_t)(mem_rd16(0xB7F7U, 0xD56U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x12U)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U))));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0B42;
    acc = (uint16_t)(0x1284U);
    acc = sprintf_b(idx_arg, val_arg, acc, 0xB7F7U);
    goto L_0B9F;
L_0B42:
    if ((uint16_t)(chan_arg) != (uint16_t)(0U)) goto L_0B6E;
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    dst_off = (uint16_t)(mem_rd16(0xB7F7U, 0xD2EU));
    data_seg = mem_rd16(0xB7F7U, (uint16_t)(0xD2EU + 2U));
    acc = (uint16_t)(0x1CU);
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    goto L_0B77;
L_0B6E:
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(2U);
L_0B77:
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0x15U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0x1286U);
L_0B90:
    acc = sprintf_b(idx_arg, val_arg, acc, 0xB7F7U, acc, stack_seg);
L_0B9F:
    acc = (uint16_t)(mode_arg);
    hi_word = (uint16_t)(flags_arg);
    (void)hi_word;
    return acc;
}

/**
 * @brief Measurement selection menu: Execute subsystem operation
 * @address B7F7:0BAB (phys 0xB8B1B, 102 bytes)
 */
uint16_t meas_menu_handle_operation(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB7F7U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xB7F7U, 0xD32U));
    data_seg = mem_rd16(0xB7F7U, (uint16_t)(0xD32U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2AU)));
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(0xB7F7U, 0xD3CU))) goto L_0BD9;
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(0xB7F7U, 0xD3AU))) goto L_0BD9;
    acc = (uint16_t)(0x3E7U);
    goto L_0BEA;
L_0BD9:
    dst_off = (uint16_t)(mem_rd16(0xB7F7U, 0xD2EU));
    data_seg = mem_rd16(0xB7F7U, (uint16_t)(0xD2EU + 2U));
L_0BEA:
    acc = (uint16_t)(0x11U);
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), mem_rd16(0xB7F7U, 0xD62U), mem_rd16(0xB7F7U, 0xD64U));
    dst_off = (uint16_t)(mem_rd16(0xB7F7U, 0xD62U));
    data_seg = mem_rd16(0xB7F7U, (uint16_t)(0xD62U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(mode_arg)) goto L_0C0B;
    acc = (uint16_t)(1U);
    goto L_0C0D;
L_0C0B:
    acc = (uint16_t)(0U);
L_0C0D:
    frame_bp = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0xB7F7U, 0xD62U));
    src_off = (uint16_t)(mem_rd16(0xB7F7U, 0xD64U));
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Format Software measurement mode label
 * @address B7F7:0C11 (phys 0xB8B81, 129 bytes)
 * @strings "Software", "Hardware", "Default"
 */
uint16_t acq_menu_format_sw_mode(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB7F7U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    if ((uint16_t)(mode_arg) != (uint16_t)(0U)) goto L_0C26;
    acc = (uint16_t)(0x1289U);
    goto L_0C2A;
L_0C26:
    acc = (uint16_t)(0x1292U);
L_0C2A:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_b(acc, stack_seg, acc, 0xB7F7U);
    dst_off = (uint16_t)(mem_rd16(0xB7F7U, 0xD32U));
    data_seg = mem_rd16(0xB7F7U, (uint16_t)(0xD32U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2AU)));
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(0xB7F7U, 0xD3CU))) goto L_0C57;
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(0xB7F7U, 0xD3AU))) goto L_0C57;
    acc = (uint16_t)(0x129BU);
    goto L_0C5B;
L_0C57:
    acc = (uint16_t)(0x12A3U);
L_0C5B:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = sprintf_b(acc, stack_seg, acc, 0xB7F7U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x12B0U);
    acc = sprintf_b(mem_rd16(0xB7F7U, 0xD48U), mem_rd16(0xB7F7U, 0xD4AU), acc, 0xB7F7U, acc, stack_seg, acc, stack_seg);
    return acc;
}

/**
 * @brief Measurement selection menu: Dispatch operation via switch jump table
 * @address B7F7:0C92 (phys 0xB8C02, 156 bytes)
 */
uint16_t meas_menu_dispatch_state(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB7F7U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t carry_bit = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1AU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)(entry_off);
    base = (uint16_t)(0xCC6U);
    count = (uint16_t)(8U);
L_0CBB:
    base = (uint16_t)((uint16_t)(base) + 1U);
    base = (uint16_t)((uint16_t)(base) + 1U);
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_0CBB;
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(0xB7F7U, base))) goto L_0D0B;
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    return indirect_call_near(0xB7F7U, mem_rd16(0xB7F7U, (uint16_t)(base + 0x10U)));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off))) - carry_bit);
    data_seg = (uint16_t)(0U);
    mem_wr8(data_seg, src_off, (uint8_t)((uint8_t)(mem_rd8(data_seg, src_off)) + (uint8_t)(HI_BYTE(base))));
    mem_wr8(data_seg, dst_off, (uint8_t)((uint8_t)(mem_rd8(data_seg, dst_off)) + (uint8_t)(HI_BYTE(base))));
    mem_wr8(data_seg, (uint16_t)(base + dst_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + dst_off))) + (uint8_t)(LO_BYTE(acc))));
    frame_bp = (uint16_t)((uint16_t)(frame_bp) + 1U);
    mem_wr8(stack_seg, frame_bp, (uint8_t)((uint8_t)(mem_rd8(stack_seg, frame_bp)) + (uint8_t)(LO_BYTE(acc))));
    hi_word = (uint16_t)((uint16_t)(hi_word) - 1U);
    SET_HI(hi_word, (uint8_t)(HI_BYTE(hi_word)) + (uint8_t)(HI_BYTE(count)));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(0xEEU));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(0xE8U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(0xE8U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(0xEEU));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(0xE8U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(0xE8U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(0xE8U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(0x83U));
    if ((int8_t)(LO_BYTE(acc)) <= (int8_t)(0U)) return acc;
    SET_LO(base, (uint8_t)(LO_BYTE(base)) + (uint8_t)(HI_BYTE(count)));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x83U));
    if ((int8_t)(LO_BYTE(acc)) <= (int8_t)(0U)) return acc;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x17U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x17U))) + (uint16_t)(src_off)));
    tmp_word = (uint16_t)(0x34U);
    state_val = (uint16_t)(2U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
L_0D0B:
    tmp_word = (uint16_t)(0x47U);
    state_val = (uint16_t)(0xD7U);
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
 * @brief Measurement selection menu: Invoke subsystem helper action (reset)
 * @address B7F7:12F0 (phys 0xB9260, 26 bytes)
 */
uint16_t meas_menu_call_sub_action_reset(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = common_dsy_sync_frame();
    if ((uint16_t)(acc) != (uint16_t)(5U)) goto L_1304;
    acc = (uint16_t)(1U);
    goto L_1306;
L_1304:
    acc = (uint16_t)(0U);
L_1306:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Measurement selection menu: Dispatch operation via switch jump table (init)
 * @address B7F7:130A (phys 0xB927A, 314 bytes)
 */
uint16_t meas_menu_dispatch_state_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB7F7U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    acc = (uint16_t)(mode_arg);
    if ((uint16_t)(acc) <= (uint16_t)(7U)) goto L_131D;
    goto L_143E;
L_131D:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        default: break;
    }
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    mem_wr8(data_seg, dst_off, (uint8_t)((uint8_t)(mem_rd8(data_seg, dst_off)) + (uint8_t)(HI_BYTE(base))));
    SET_LO(base, 0U);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(1U));
    if ((uint8_t)(LO_BYTE(acc)) != 0U) goto L_1330;
L_1330:
    if ((uint8_t)(LO_BYTE(acc)) != 0U) goto L_1332;
L_1332:
    /* aas  */
    mem_wr16(data_seg, base, (uint16_t)((uint16_t)(mem_rd16(data_seg, base)) + (uint16_t)(dst_off)));
    mem_wr16(data_seg, 0x68BU, (uint16_t)((uint16_t)(mem_rd16(data_seg, 0x68BU)) + (uint16_t)(frame_bp)));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off))));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(0xB7F7U, 0x304U)));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_1345;
    goto L_143C;
L_1345:
    acc = (uint16_t)(0U);
    acc = common_rom_fad2_0182_fn(acc);
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_1367;
    acc = (uint16_t)(3U);
    acc = common_rom_fad2_0182_fn(acc);
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_1367;
    goto L_143C;
L_1367:
    acc = (uint16_t)(1U);
    goto L_143E;
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(6U);
    acc = (uint16_t)(9U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((int16_t)(cur_val) >= (int16_t)(1U)) goto L_138E;
    goto L_143C;
L_138E:
    acc = (uint16_t)(0U);
    acc = ui_fmt_process_entry_init(acc);
    if ((int16_t)(acc) < (int16_t)(8U)) goto L_13A1;
    goto L_143C;
L_13A1:
    goto L_1367;
    acc = (uint16_t)(0U);
    acc = ui_fmt_process_entry_init(acc);
    state_val = (uint16_t)(acc);
    tmp_word = (uint16_t)(0U);
L_13B6:
    acc = (uint16_t)(tmp_word);
    if ((int16_t)(acc) >= (int16_t)(state_val)) goto L_143C;
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(0xEU);
    acc = (uint16_t)(1U);
    acc = trampoline_b1_aae8_0009(acc, acc, tmp_word, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0xFU);
    acc = (uint16_t)(1U);
    acc = trampoline_b1_aae8_0009(acc, acc, entry_off, acc, stack_seg);
    if ((uint16_t)(loop_idx) == (uint16_t)(2U)) goto L_13F7;
    goto L_1367;
L_13F7:
    tmp_word = (uint16_t)((uint16_t)(tmp_word) + 1U);
    goto L_13B6;
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(6U);
    acc = (uint16_t)(9U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((int16_t)(cur_val) < (int16_t)(1U)) goto L_141D;
    goto L_1367;
L_141D:
    acc = (uint16_t)(0U);
    acc = ui_fmt_process_entry_init(acc);
    if ((int16_t)(acc) <= (int16_t)(0U)) goto L_143C;
    goto L_1367;
    dst_off = (uint16_t)(mem_rd16(0xB7F7U, 0x306U));
    data_seg = mem_rd16(0xB7F7U, (uint16_t)(0x306U + 2U));
    if ((int16_t)(mem_rd16(data_seg, dst_off)) <= (int16_t)(0U)) goto L_143C;
    goto L_1367;
L_143C:
    acc = (uint16_t)(0U);
L_143E:
    return acc;
}

/**
 * @brief Measurement selection menu: Dispatch operation via switch jump table (reset)
 * @address B7F7:1444 (phys 0xB93B4, 241 bytes)
 */
uint16_t meas_menu_dispatch_state_reset(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB7F7U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(mode_arg);
    if ((uint16_t)(acc) <= (uint16_t)(7U)) goto L_1454;
    goto L_1531;
L_1454:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        default: break;
    }
    if ((int16_t)(acc) >= (int16_t)(0U)) return acc;
    mem_wr8(data_seg, 0xBE01U, (uint8_t)(LO_BYTE(acc)));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(hi_word));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(src_off));
    mem_wr16(data_seg, (uint16_t)(base + dst_off), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + dst_off))) + (uint16_t)(count)));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(mem_rd8(data_seg, (uint16_t)(base + dst_off + 0x2U))));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + src_off))));
    dst_off = (uint16_t)(mem_rd16(0xB7F7U, 0x30AU));
    data_seg = mem_rd16(0xB7F7U, (uint16_t)(0x30AU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2AU)));
    if ((uint16_t)(hi_word) == (uint16_t)(mem_rd16(0xB7F7U, 0x310U))) goto L_1482;
    goto L_152F;
L_1482:
L_1487:
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(0xB7F7U, 0x30EU))) goto L_148C;
    goto L_152F;
L_148C:
    acc = (uint16_t)(1U);
    goto L_1531;
    dst_off = (uint16_t)(mem_rd16(0xB7F7U, 0x30AU));
    data_seg = mem_rd16(0xB7F7U, (uint16_t)(0x30AU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2AU)));
    if ((uint16_t)(hi_word) == (uint16_t)(mem_rd16(0xB7F7U, 0x314U))) goto L_14A7;
    goto L_152F;
L_14A7:
    goto L_1487;
    dst_off = (uint16_t)(mem_rd16(0xB7F7U, 0x30AU));
    data_seg = mem_rd16(0xB7F7U, (uint16_t)(0x30AU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2AU)));
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(0xB7F7U, 0x318U))) goto L_152F;
    goto L_1487;
    dst_off = (uint16_t)(mem_rd16(0xB7F7U, 0x30AU));
    data_seg = mem_rd16(0xB7F7U, (uint16_t)(0x30AU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2AU)));
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(0xB7F7U, 0x31CU))) goto L_152F;
    goto L_1487;
    dst_off = (uint16_t)(mem_rd16(0xB7F7U, 0x30AU));
    data_seg = mem_rd16(0xB7F7U, (uint16_t)(0x30AU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2AU)));
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(0xB7F7U, 0x320U))) goto L_152F;
    goto L_1487;
    dst_off = (uint16_t)(mem_rd16(0xB7F7U, 0x30AU));
    data_seg = mem_rd16(0xB7F7U, (uint16_t)(0x30AU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2AU)));
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(0xB7F7U, 0x324U))) goto L_152F;
    goto L_1487;
    dst_off = (uint16_t)(mem_rd16(0xB7F7U, 0x30AU));
    data_seg = mem_rd16(0xB7F7U, (uint16_t)(0x30AU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2AU)));
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(0xB7F7U, 0x328U))) goto L_152F;
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(0xB7F7U, 0x326U))) goto L_152F;
    goto L_148C;
L_152F:
    acc = (uint16_t)(0U);
L_1531:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    return acc;
}

/**
 * @brief Measurement selection menu: Format display/output text string (init)
 * @address B7F7:1535 (phys 0xB94A5, 189 bytes)
 */
uint16_t meas_menu_format_label_text_init(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB7F7U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x13U);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(tmp_word) != (uint16_t)(0U)) goto L_15A9;
    acc = (uint16_t)(0x580U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_b(acc, stack_seg, acc, 0xB7F7U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x14U);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(0xB7F7U, 0x306U));
    data_seg = mem_rd16(0xB7F7U, (uint16_t)(0x306U + 2U));
    acc = (uint16_t)(0x583U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = sprintf_a(acc, stack_seg, acc, 0xB7F7U, loop_idx, mem_rd16(data_seg, dst_off));
    goto L_15C0;
L_15A9:
    acc = (uint16_t)(0x58EU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_b(acc, stack_seg, acc, 0xB7F7U);
    SET_LO(state_val, 0U);
L_15C0:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x5B0U);
    acc = (uint16_t)(0x5A7U);
    acc = (uint16_t)(0x592U);
    acc = sprintf_b(mem_rd16(0xB7F7U, 0x32AU), mem_rd16(0xB7F7U, 0x32CU), acc, 0xB7F7U, acc, 0xB7F7U, acc, 0xB7F7U, acc, stack_seg, acc, stack_seg);
    return acc;
}

/**
 * @brief Channel/probe setup menu: Dispatch operation via switch jump table
 * @address B98B:0000 (phys 0xB98B0, 241 bytes)
 */
uint16_t probe_menu_dispatch_state(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB98BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t stack_sp = 0U;

    acc = (uint16_t)(mode_arg);
    if ((uint16_t)(acc) <= (uint16_t)(7U)) goto L_0010;
    goto L_00EB;
L_0010:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 1U: goto L_004E;
        case 2U: goto L_006A;
        case 3U: goto L_00B5;
        case 4U: goto L_00EB;
        case 5U: goto L_0083;
        case 6U: goto L_009C;
        case 7U: goto L_00CF;
        default: break;
    }
    mem_wr16(data_seg, (uint16_t)(base + src_off), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off))) - (uint16_t)(acc)));
    src_off = (uint16_t)((uint16_t)(src_off) - 1U);
    mem_wr8(stack_seg, (uint16_t)(frame_bp + src_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off))) + (uint8_t)(HI_BYTE(count))));
    SET_HI(count, 0U);
    goto L_0023;
L_0023:
    mem_wr16(data_seg, (uint16_t)(base + src_off), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off))) + (uint16_t)(0U)));
    SET_HI(base, (uint8_t)(HI_BYTE(base)) + (uint8_t)(LO_BYTE(count)));
    mem_wr8(data_seg, 0x3EC5U, (uint8_t)((uint8_t)(mem_rd8(data_seg, 0x3EC5U)) + (uint8_t)(HI_BYTE(count))));
    stack_sp = (uint16_t)(0U);
    SET_LO(count, (uint8_t)(LO_BYTE(count)) + (uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off + 0x2845U))));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2AU)));
    if ((uint16_t)(hi_word) == (uint16_t)(mem_rd16(0xB98BU, 0x262U))) goto L_003E;
    goto L_00EB;
L_003E:
L_0043:
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(0xB98BU, 0x260U))) goto L_0048;
    goto L_00EB;
L_0048:
    acc = (uint16_t)(1U);
    goto L_00ED;
L_004E:
    dst_off = (uint16_t)(mem_rd16(0xB98BU, 0x25CU));
    data_seg = mem_rd16(0xB98BU, (uint16_t)(0x25CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2AU)));
    if ((uint16_t)(hi_word) == (uint16_t)(mem_rd16(0xB98BU, 0x266U))) goto L_0063;
    goto L_00EB;
L_0063:
    goto L_0043;
L_006A:
    dst_off = (uint16_t)(mem_rd16(0xB98BU, 0x25CU));
    data_seg = mem_rd16(0xB98BU, (uint16_t)(0x25CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2AU)));
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(0xB98BU, 0x26AU))) goto L_00EB;
    goto L_0043;
L_0083:
    dst_off = (uint16_t)(mem_rd16(0xB98BU, 0x25CU));
    data_seg = mem_rd16(0xB98BU, (uint16_t)(0x25CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2AU)));
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(0xB98BU, 0x26EU))) goto L_00EB;
    goto L_0043;
L_009C:
    dst_off = (uint16_t)(mem_rd16(0xB98BU, 0x25CU));
    data_seg = mem_rd16(0xB98BU, (uint16_t)(0x25CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2AU)));
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(0xB98BU, 0x272U))) goto L_00EB;
    goto L_0043;
L_00B5:
    dst_off = (uint16_t)(mem_rd16(0xB98BU, 0x25CU));
    data_seg = mem_rd16(0xB98BU, (uint16_t)(0x25CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2AU)));
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(0xB98BU, 0x276U))) goto L_00EB;
    goto L_0043;
L_00CF:
    dst_off = (uint16_t)(mem_rd16(0xB98BU, 0x25CU));
    data_seg = mem_rd16(0xB98BU, (uint16_t)(0x25CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2AU)));
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(0xB98BU, 0x27AU))) goto L_00EB;
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(0xB98BU, 0x278U))) goto L_00EB;
    goto L_0048;
L_00EB:
    acc = (uint16_t)(0U);
L_00ED:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)stack_sp;
    return acc;
}

/**
 * @brief Channel/probe setup menu: Dispatch operation via switch jump table (init)
 * @address B98B:00F1 (phys 0xB99A1, 90 bytes)
 */
uint16_t probe_menu_dispatch_state_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB98BU;
    uint16_t extra_seg = 0xB98BU;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(4U));
    if ((uint16_t)(acc) > (uint16_t)(4U)) goto L_0145;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_0126;
        case 1U: goto L_0145;
        case 2U: goto L_0145;
        case 3U: goto L_0139;
        case 4U: goto L_012D;
        default: break;
    }
    mem_wr16(extra_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)((uint16_t)(mem_rd16(extra_seg, (uint16_t)(dst_off + 0x1U))) + (uint16_t)(acc)));
    frame_bp = (uint16_t)((uint16_t)(frame_bp) + 1U);
    mem_wr16(data_seg, (uint16_t)(base + dst_off), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + dst_off))) + (uint16_t)(dst_off)));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + (uint16_t)(frame_bp)));
    mem_wr16(data_seg, 0x468DU, (uint16_t)((uint16_t)(mem_rd16(data_seg, 0x468DU)) + (uint16_t)(hi_word)));
    fpu_wait(); /* ficom word ptr [bx + si - 0x66] */
    /* aaa  */
    sw_interrupt(0x83U);
    acc = (uint16_t)(mem_rd16(data_seg, src_off));
    extra_seg = mem_rd16(data_seg, (uint16_t)(src_off + 2U));
    goto L_0145;
L_0126:
    state_val = (uint16_t)(0x5AU);
    (void)cur_val;
    (void)state_val;
    return rom_far_call(0xB98BU, 0x0117U);
L_012D:
    state_val = (uint16_t)(0x86U);
    cur_val = (uint16_t)(0x30U);
    (void)cur_val;
    (void)state_val;
    return rom_far_call(0xB98BU, 0x0117U);
L_0139:
    state_val = (uint16_t)(0x86U);
    cur_val = (uint16_t)(0x31U);
    (void)cur_val;
    (void)state_val;
    return rom_far_call(0xB98BU, 0x0117U);
L_0145:
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Channel/probe setup menu: Invoke subsystem helper action
 * @address B98B:014B (phys 0xB99FB, 25 bytes)
 */
uint16_t probe_menu_call_sub_action(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0U);
    acc = (uint16_t)(4U);
    acc = probe_menu_dispatch_state_init(acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Channel/probe setup menu: Format mode/state string via switch table
 * @address B98B:0164 (phys 0xB9A14, 221 bytes)
 * @strings "%1d", "%1dBd", "%^10s%^10s%^10.10s%^10.10s"
 */
uint16_t probe_menu_format_mode_switch(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB98BU;
    uint16_t extra_seg = 0xB98BU;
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

    dst_off = (uint16_t)(mode_arg);
    SET_LO(count, 3U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xB98BU, (uint16_t)(dst_off + 0x294U)));
    hi_word = (uint16_t)(mem_rd16(0xB98BU, (uint16_t)(dst_off + 0x296U)));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mode_arg);
    SET_LO(count, 3U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xB98BU, (uint16_t)(dst_off + 0x298U)));
    hi_word = (uint16_t)(mem_rd16(0xB98BU, (uint16_t)(dst_off + 0x29AU)));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    src_off = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    extra_seg = (uint16_t)(stack_seg);
    work_word = (uint16_t)(src_off);
    saved_val = (uint16_t)(extra_seg);
    dst_off = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    data_seg = (uint16_t)(stack_seg);
    retry_cnt = (uint16_t)(dst_off);
    match_flag = (uint16_t)(data_seg);
    acc = (uint16_t)(0U);
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    /* cwde  */
    mem_wr8(extra_seg, src_off, (uint8_t)(LO_BYTE(acc)));
    acc = (uint16_t)(mode_arg);
    if ((uint16_t)(acc) > (uint16_t)(5U)) goto L_020C;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 1U: goto L_01F3;
        case 2U: goto L_020C;
        case 3U: goto L_020C;
        case 4U: goto L_020C;
        case 5U: goto L_020C;
        default: break;
    }
    /* aad 1 */
    mem_wr16(data_seg, src_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, src_off)) + (uint16_t)(count)));
    SET_LO(count, (uint8_t)(LO_BYTE(count)) + (uint8_t)(mem_rd8(data_seg, src_off)));
    SET_LO(count, (uint8_t)(LO_BYTE(count)) + (uint8_t)(mem_rd8(data_seg, src_off)));
    SET_LO(count, (uint8_t)(LO_BYTE(count)) + (uint8_t)(mem_rd8(data_seg, src_off)));
    SET_LO(base, (uint8_t)(LO_BYTE(base)) + (uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off + 0x4BU))));
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    /* int3  */
    saved_val = (uint16_t)(hi_word);
    acc = chan_ui_process_entry();
    acc = (uint16_t)(0x66EU);
    goto L_0204;
L_01F3:
    acc = chan_ui_set_param_word();
    acc = (uint16_t)(0x672U);
L_0204:
    acc = sprintf_b(work_word, saved_val, acc, 0xB98BU, acc);
L_020C:
    acc = (uint16_t)(0x678U);
    acc = sprintf_b(mem_rd16(0xB98BU, 0x27CU), mem_rd16(0xB98BU, 0x27EU), acc, 0xB98BU, state_val, cur_val, loop_idx, tmp_word, work_word, saved_val, retry_cnt, match_flag);
    return acc;
}

/**
 * @brief Channel/probe setup menu: Invoke subsystem helper action (init)
 * @address B98B:0241 (phys 0xB9AF1, 26 bytes)
 */
uint16_t probe_menu_call_sub_action_init(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = common_dsy_sync_frame();
    if ((uint16_t)(acc) != (uint16_t)(6U)) goto L_0255;
    acc = (uint16_t)(1U);
    goto L_0257;
L_0255:
    acc = (uint16_t)(0U);
L_0257:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Timebase/horizontal menu: handle 'on MAIN'
 * @address B9FD:0000 (phys 0xB9FD0, 707 bytes)
 * @strings "on MAIN"
 */
uint16_t tb_menu_main(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB9FDU;
    uint16_t extra_seg = 0xB9FDU;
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

    tmp_word = (uint16_t)(0U);
    loop_idx = (uint16_t)(0U);
    entry_seg = (uint16_t)(0U);
    saved_val = (uint16_t)(0U);
    work_word = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC38U));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC38U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    match_flag = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC3CU));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC3CU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    if ((int16_t)(match_flag) >= (int16_t)(0U)) goto L_003D;
    goto L_029D;
L_003D:
    acc = (uint16_t)(8U);
    acc = (uint16_t)(1U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, mem_rd16(0xB9FDU, 0xC40U), mem_rd16(0xB9FDU, 0xC42U));
    acc = (uint16_t)(1U);
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, match_flag, mem_rd16(0xB9FDU, 0xC44U), mem_rd16(0xB9FDU, 0xC46U));
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0xAU);
    acc = trampoline_b1_aae8_0009(acc, acc, match_flag, mem_rd16(0xB9FDU, 0xC48U), mem_rd16(0xB9FDU, 0xC4AU));
    src_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC48U));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC48U + 2U));
    dst_off = (uint16_t)(mem_rd16(data_seg, src_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xB9FDU, (uint16_t)(dst_off + 0xC72U)));
    hi_word = (uint16_t)(mem_rd16(0xB9FDU, (uint16_t)(dst_off + 0xC74U)));
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC4CU));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC4CU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC44U));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC44U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(1U)) goto L_00C0;
    goto L_028B;
L_00C0:
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0xAU);
    acc = trampoline_b1_aae8_0009(acc, acc, match_flag, mem_rd16(0xB9FDU, 0xC50U), mem_rd16(0xB9FDU, 0xC52U));
    acc = (uint16_t)(0xFU);
    acc = (uint16_t)(1U);
    acc = trampoline_b1_aae8_0009(acc, acc, match_flag, mem_rd16(0xB9FDU, 0xC54U), mem_rd16(0xB9FDU, 0xC56U));
L_00FA:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(0xEU);
    acc = (uint16_t)(1U);
    acc = trampoline_b1_aae8_0009(acc, acc, entry_seg, acc, stack_seg);
    if ((int16_t)(entry_off) >= (int16_t)(0U)) goto L_011B;
    goto L_0215;
L_011B:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(8U);
    acc = (uint16_t)(1U);
    acc = trampoline_b1_aae8_0009(acc, acc, entry_off, acc, stack_seg);
    if ((uint16_t)(cur_val) == (uint16_t)(0U)) goto L_00FA;
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, entry_off, acc, stack_seg);
    acc = (uint16_t)(state_val);
    if ((uint16_t)(acc) <= (uint16_t)(3U)) goto L_015C;
    goto L_020F;
L_015C:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_0194;
        case 2U: goto L_020F;
        case 3U: goto L_0194;
        default: break;
    }
    { uint16_t swap_tmp = (uint16_t)(stack_sp); stack_sp = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1U))) + (uint16_t)(frame_bp)));
    /* lar dx, word ptr [si - 0x7cff] */
L_016E:
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1U))) <= (int16_t)(0U)) goto L_016E;
    SET_HI(hi_word, (uint8_t)(HI_BYTE(hi_word)) + (uint8_t)(mem_rd8(data_seg, (uint16_t)(src_off + 0x19U))));
    acc = (uint16_t)(entry_off);
    if ((uint16_t)(acc) != (uint16_t)(match_flag)) goto L_0187;
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC54U));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC54U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(2U)) goto L_018C;
L_0187:
    acc = (uint16_t)(1U);
    goto L_018E;
L_018C:
    acc = (uint16_t)(0U);
L_018E:
    work_word = (uint16_t)((uint16_t)(work_word) | (uint16_t)(acc));
    saved_val = (uint16_t)((uint16_t)(saved_val) + 1U);
L_0194:
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC3CU));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC3CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB9FDU, 0xC5CU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB9FDU, 0xC58U)));
    data_seg = (uint16_t)(mem_rd16(0xB9FDU, 0xC5AU));
    acc = (uint16_t)(entry_off);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC3CU));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC3CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB9FDU, 0xC5CU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB9FDU, 0xC58U)));
    data_seg = (uint16_t)(mem_rd16(0xB9FDU, 0xC5AU));
    if ((uint16_t)(cur_val) == (uint16_t)(2U)) goto L_01D4;
    acc = (uint16_t)(1U);
    goto L_01D6;
L_01D4:
    acc = (uint16_t)(0U);
L_01D6:
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC3CU));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC3CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB9FDU, 0xC5CU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0xB9FDU, 0xC58U)));
    hi_word = (uint16_t)(mem_rd16(0xB9FDU, 0xC5AU));
    base = (uint16_t)(acc);
    count = (uint16_t)(hi_word);
    acc = (uint16_t)(base);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(4U));
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0xAU);
    acc = trampoline_b1_aae8_0009(acc, acc, entry_off, acc, count);
L_020F:
    entry_seg = (uint16_t)((uint16_t)(entry_seg) + 1U);
    goto L_00FA;
L_0215:
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC40U));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC40U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(2U)) goto L_0226;
    count = (uint16_t)(4U);
    goto L_0228;
L_0226:
    count = (uint16_t)(0U);
L_0228:
    if ((uint16_t)(work_word) == (uint16_t)(0U)) goto L_0233;
    src_off = (uint16_t)(0x10U);
    goto L_0235;
L_0233:
    src_off = (uint16_t)(0U);
L_0235:
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC44U));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC44U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0246;
    acc = (uint16_t)(8U);
    goto L_0248;
L_0246:
    acc = (uint16_t)(0U);
L_0248:
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(saved_val));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(src_off));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(count));
    retry_cnt = (uint16_t)(acc);
    dst_off = (uint16_t)(retry_cnt);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    if ((uint8_t)(mem_rd8(0xB9FDU, (uint16_t)(dst_off + 0xC87U))) == (uint8_t)(0U)) goto L_026E;
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC38U));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC38U + 2U));
    if ((int16_t)(mem_rd16(data_seg, dst_off)) < (int16_t)(0U)) goto L_026E;
    acc = (uint16_t)(1U);
    goto L_0270;
L_026E:
    acc = (uint16_t)(0U);
L_0270:
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC5EU));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC5EU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(retry_cnt);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    SET_LO(acc, mem_rd8(0xB9FDU, (uint16_t)(dst_off + 0xC86U)));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC62U));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC62U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    goto L_02BA;
L_028B:
    src_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC40U));
    extra_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC40U + 2U));
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC54U));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC54U + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    goto L_00FA;
L_029D:
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC40U));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC40U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    acc = (uint16_t)(mem_rd16(0xB9FDU, 0xC72U));
    hi_word = (uint16_t)(mem_rd16(0xB9FDU, 0xC74U));
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC4CU));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC4CU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
L_02BA:
    acc = (uint16_t)(1U);
    (void)tmp_word;
    (void)loop_idx;
    return acc;
}

/**
 * @brief Format acquiring timebase status readout
 * @address B9FD:02C3 (phys 0xBA293, 94 bytes)
 * @strings "Acquiring Timebase: %s", "No current vertical trace"
 */
uint16_t tb_menu_format_acq_status(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB9FDU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t carry_bit = 0U;

    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC40U));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC40U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) > (uint16_t)(3U)) goto L_0318;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_0318;
        case 1U: goto L_02EA;
        case 3U: goto L_02EA;
        default: break;
    }
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off))) - (uint8_t)(LO_BYTE(acc)) - carry_bit));
    (void)hi_word;
    return rom_far_call(0xEA02U, 0xE502U);
    SET_HI(base, (uint8_t)(HI_BYTE(base)) + (uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off + 0x103DU))));
    goto L_031B;
L_02EA:
    src_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC48U));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC48U + 2U));
    dst_off = (uint16_t)(mem_rd16(data_seg, src_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(0x1052U);
    acc = sprintf_a(mem_rd16(0xB9FDU, 0xC66U), mem_rd16(0xB9FDU, 0xC68U), acc, 0xB9FDU, mem_rd16(0xB9FDU, (uint16_t)(dst_off + 0xC7AU)), mem_rd16(0xB9FDU, (uint16_t)(dst_off + 0xC7CU)));
    goto L_031D;
L_0318:
    acc = (uint16_t)(0x1069U);
L_031B:
    hi_word = (uint16_t)(0xB9FDU);
L_031D:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)hi_word;
    return acc;
}

/**
 * @brief Timebase/horizontal menu: Process subsystem entry/record
 * @address B9FD:0321 (phys 0xBA2F1, 38 bytes)
 */
uint16_t tb_menu_process_entry(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB9FDU;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC38U));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC38U + 2U));
    if ((int16_t)(mem_rd16(data_seg, dst_off)) < (int16_t)(0U)) goto L_033C;
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC40U));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC40U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(2U)) goto L_0341;
L_033C:
    acc = (uint16_t)(1U);
    goto L_0343;
L_0341:
    acc = (uint16_t)(0U);
L_0343:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Timebase/horizontal menu: Process subsystem entry/record (init)
 * @address B9FD:0347 (phys 0xBA317, 38 bytes)
 */
uint16_t tb_menu_process_entry_init(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB9FDU;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC38U));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC38U + 2U));
    if ((int16_t)(mem_rd16(data_seg, dst_off)) < (int16_t)(0U)) goto L_0367;
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC40U));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC40U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(2U)) goto L_0367;
    acc = (uint16_t)(1U);
    goto L_0369;
L_0367:
    acc = (uint16_t)(0U);
L_0369:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Timebase/horizontal menu: handle '%s Sample Interval: %6Es/point'
 * @address B9FD:036D (phys 0xBA33D, 87 bytes)
 * @strings "%s Sample Interval: %6Es/point"
 */
uint16_t tb_menu_sample_interval_point(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0x1FU);
    acc = trampoline_b1_aae8_0009(acc, acc, mode_arg, acc, stack_seg);
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    acc = fpu_push_double();
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(0x1083U);
    acc = sprintf_a(mem_rd16(0xB9FDU, 0xC66U), mem_rd16(0xB9FDU, 0xC68U), acc, 0xB9FDU, mem_rd16(0xB9FDU, (uint16_t)(dst_off + 0xC7AU)), mem_rd16(0xB9FDU, (uint16_t)(dst_off + 0xC7CU)));
    return acc;
}

/**
 * @brief Timebase/horizontal menu: Update touchscreen/softkey menu field
 * @address B9FD:03C4 (phys 0xBA394, 32 bytes)
 */
uint16_t tb_menu_update_touch_field(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    if ((uint16_t)(mode_arg) != (uint16_t)(0U)) goto L_03D4;
    acc = (uint16_t)(0x26U);
    goto L_03D7;
L_03D4:
    acc = (uint16_t)(0x27U);
L_03D7:
    acc = ui_fmt_process_entry_reset(acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Timebase/horizontal menu: Update touchscreen/softkey menu field (init)
 * @address B9FD:03E4 (phys 0xBA3B4, 37 bytes)
 */
uint16_t tb_menu_update_touch_field_init(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    state_val = (uint16_t)(0x34U);
    cur_val = (uint16_t)(0x26U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Timebase/horizontal menu: handle '%5I points'
 * @address B9FD:0409 (phys 0xBA3D9, 115 bytes)
 * @strings "%5I points", "%^15s Record Length %^15s"
 */
uint16_t tb_menu_points(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    acc = (uint16_t)(mem_rd16(0xB9FDU, 0xC66U));
    hi_word = (uint16_t)(mem_rd16(0xB9FDU, 0xC68U));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1FU);
    acc = trampoline_b1_aae8_0009(acc, acc, mode_arg, acc, stack_seg);
    acc = (uint16_t)(loop_idx);
    /* cdq  */
    acc = (uint16_t)(0x10BCU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = sprintf_a(acc, stack_seg, acc, 0xB9FDU, acc, hi_word);
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(0x10A2U);
    acc = sprintf_a(state_val, cur_val, acc, 0xB9FDU, mem_rd16(0xB9FDU, (uint16_t)(dst_off + 0xC7AU)), mem_rd16(0xB9FDU, (uint16_t)(dst_off + 0xC7CU)), acc, hi_word);
    return acc;
}

/**
 * @brief Timebase/horizontal menu: Execute subsystem operation
 * @address B9FD:047C (phys 0xBA44C, 112 bytes)
 */
uint16_t tb_menu_handle_operation(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB9FDU;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    cur_val = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC38U));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC38U + 2U));
    if ((int16_t)(mem_rd16(data_seg, dst_off)) < (int16_t)(0U)) goto L_04E4;
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((uint16_t)(state_val) != (uint16_t)(0U)) goto L_04B5;
L_04B0:
    acc = (uint16_t)(1U);
    goto L_04E6;
L_04B5:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC38U));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC38U + 2U));
    acc = (uint16_t)(0x14U);
    acc = (uint16_t)(0x23U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((int16_t)(cur_val) > (int16_t)(0x800U)) goto L_04E4;
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC54U));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC54U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(2U)) goto L_04B0;
L_04E4:
    acc = (uint16_t)(0U);
L_04E6:
    return acc;
}

/**
 * @brief Timebase/horizontal menu: Process subsystem entry/record (reset)
 * @address B9FD:04EC (phys 0xBA4BC, 53 bytes)
 */
uint16_t tb_menu_process_entry_reset(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB9FDU;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC38U));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC38U + 2U));
    acc = (uint16_t)(1U);
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((uint16_t)(cur_val) != (uint16_t)(3U)) goto L_0519;
    acc = (uint16_t)(1U);
    goto L_051B;
L_0519:
    acc = (uint16_t)(0U);
L_051B:
    return acc;
}

/**
 * @brief Timebase/horizontal menu: Format display/output text string
 * @address B9FD:0521 (phys 0xBA4F1, 252 bytes)
 */
uint16_t tb_menu_format_label_text(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB9FDU;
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

    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC38U));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC38U + 2U));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xAU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC44U));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC44U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_05B5;
    match_flag = (uint16_t)(0xBU);
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC38U));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC38U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    entry_seg = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC6AU));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC6AU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    work_word = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0xB9FDU, 0xC66U));
    hi_word = (uint16_t)(mem_rd16(0xB9FDU, 0xC68U));
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC4CU));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC4CU + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0x10C7U);
    acc = sprintf_len(mem_rd16(0xB9FDU, 0xC66U), mem_rd16(0xB9FDU, 0xC68U), acc, 0xB9FDU, acc, stack_seg, mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    tmp_word = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
L_05B5:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC38U));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC38U + 2U));
    acc = (uint16_t)(1U);
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((uint16_t)(cur_val) != (uint16_t)(3U)) goto L_05F1;
    match_flag = (uint16_t)(0xA5U);
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC38U));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC38U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    entry_seg = (uint16_t)(acc);
    saved_val = (uint16_t)(0U);
    goto L_0609;
L_05F1:
    match_flag = (uint16_t)(0xA5U);
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC38U));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC38U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    entry_seg = (uint16_t)(acc);
    saved_val = (uint16_t)(3U);
L_0609:
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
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
 * @brief Timebase/horizontal menu: handle 'Off'
 * @address B9FD:061D (phys 0xBA5ED, 115 bytes)
 * @strings "Off", "Accumulate", "Point"
 */
uint16_t tb_menu_off(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB9FDU;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC38U));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC38U + 2U));
    acc = (uint16_t)(1U);
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((uint16_t)(state_val) != (uint16_t)(3U)) goto L_064D;
    acc = (uint16_t)(0x10D0U);
    goto L_0651;
L_064D:
    acc = (uint16_t)(0x10D3U);
L_0651:
    acc = (uint16_t)(0x10CDU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_b(acc, stack_seg, acc, 0xB9FDU, acc, 0xB9FDU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x10EDU);
    acc = (uint16_t)(0x10E7U);
    acc = (uint16_t)(0x10D7U);
    acc = sprintf_b(mem_rd16(0xB9FDU, 0xC6EU), mem_rd16(0xB9FDU, 0xC70U), acc, 0xB9FDU, acc, 0xB9FDU, acc, 0xB9FDU, acc, stack_seg);
    return acc;
}

/**
 * @brief Timebase/horizontal menu: Process subsystem entry/record (setup)
 * @address B9FD:0690 (phys 0xBA660, 51 bytes)
 */
uint16_t tb_menu_process_entry_setup(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xCU);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)(mode_arg);
    if ((uint16_t)(acc) != (uint16_t)(cur_val)) goto L_06BB;
    acc = (uint16_t)(1U);
    goto L_06BD;
L_06BB:
    acc = (uint16_t)(0U);
L_06BD:
    return acc;
}

/**
 * @brief Timebase/horizontal menu: Update touchscreen/softkey menu field (reset)
 * @address B9FD:06C3 (phys 0xBA693, 38 bytes)
 */
uint16_t tb_menu_update_touch_field_reset(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    state_val = (uint16_t)(0xC8U);
    acc = (uint16_t)(mode_arg);
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Timebase/horizontal menu: Process subsystem entry/record (config)
 * @address B9FD:06E9 (phys 0xBA6B9, 58 bytes)
 */
uint16_t tb_menu_process_entry_config(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB9FDU;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC38U));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC38U + 2U));
    if ((int16_t)(mem_rd16(data_seg, dst_off)) < (int16_t)(0U)) goto L_071B;
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((uint16_t)(cur_val) != (uint16_t)(1U)) goto L_071B;
    acc = (uint16_t)(1U);
    goto L_071D;
L_071B:
    acc = (uint16_t)(0U);
L_071D:
    return acc;
}

/**
 * @brief Timebase/horizontal menu: Format display/output text string (init)
 * @address B9FD:0723 (phys 0xBA6F3, 154 bytes)
 */
uint16_t tb_menu_format_label_text_init(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB9FDU;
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
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC38U));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC38U + 2U));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xAU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC44U));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC44U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_07B7;
    saved_val = (uint16_t)(0xBU);
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC38U));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC38U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    entry_off = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC6AU));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC6AU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    entry_seg = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0xB9FDU, 0xC66U));
    hi_word = (uint16_t)(mem_rd16(0xB9FDU, 0xC68U));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC4CU));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC4CU + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x10F8U);
    acc = sprintf_len(mem_rd16(0xB9FDU, 0xC66U), mem_rd16(0xB9FDU, 0xC68U), acc, 0xB9FDU, acc, stack_seg, mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    state_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
L_07B7:
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    (void)entry_off;
    (void)entry_seg;
    (void)saved_val;
    return acc;
}

/**
 * @brief Timebase/horizontal menu: Update touchscreen/softkey menu field (setup)
 * @address B9FD:07BD (phys 0xBA78D, 189 bytes)
 */
uint16_t tb_menu_update_touch_field_setup(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB9FDU;
    uint16_t extra_seg = 0xB9FDU;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB9FDU, 0xC5CU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB9FDU, 0xC58U)));
    data_seg = (uint16_t)(mem_rd16(0xB9FDU, 0xC5AU));
    acc = (uint16_t)(1U);
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((uint16_t)(cur_val) == (uint16_t)(1U)) goto L_0872;
    acc = ui_fmt_handle_operation_reset();
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0872;
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC5EU));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC5EU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_0821;
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB9FDU, 0xC5CU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB9FDU, 0xC58U)));
    data_seg = (uint16_t)(mem_rd16(0xB9FDU, 0xC5AU));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U))) == (uint16_t)(0U)) goto L_086D;
L_0821:
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC62U));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC62U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_0872;
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC54U));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC54U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(2U)) goto L_086D;
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB9FDU, 0xC5CU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB9FDU, 0xC58U)));
    data_seg = (uint16_t)(mem_rd16(0xB9FDU, 0xC5AU));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U))) == (uint16_t)(0U)) goto L_086D;
    src_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC48U));
    extra_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC48U + 2U));
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB9FDU, 0xC5CU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB9FDU, 0xC58U)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(extra_seg, src_off))) goto L_0872;
L_086D:
    acc = (uint16_t)(1U);
    goto L_0874;
L_0872:
    acc = (uint16_t)(0U);
L_0874:
    (void)hi_word;
    return acc;
}

/**
 * @brief Timebase/horizontal menu: Execute subsystem operation (init)
 * @address B9FD:087A (phys 0xBA84A, 159 bytes)
 */
uint16_t tb_menu_handle_operation_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB9FDU;
    uint16_t extra_seg = 0xB9FDU;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC44U));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC44U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(1U)) goto L_0891;
    goto L_0911;
L_0891:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB9FDU, 0xC5CU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB9FDU, 0xC58U)));
    data_seg = (uint16_t)(mem_rd16(0xB9FDU, 0xC5AU));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xAU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = common_rom_f98b_0050_fn(acc, stack_seg, mem_rd16(0xB9FDU, 0xC50U), mem_rd16(0xB9FDU, 0xC52U));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0911;
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB9FDU, 0xC5CU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB9FDU, 0xC58U)));
    data_seg = (uint16_t)(mem_rd16(0xB9FDU, 0xC5AU));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U))) == (uint16_t)(0U)) goto L_090C;
    src_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC48U));
    extra_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC48U + 2U));
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB9FDU, 0xC5CU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB9FDU, 0xC58U)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(extra_seg, src_off))) goto L_0911;
L_090C:
    acc = (uint16_t)(1U);
    goto L_0913;
L_0911:
    acc = (uint16_t)(0U);
L_0913:
    (void)hi_word;
    return acc;
}

/**
 * @brief Timebase/horizontal menu: handle 'STO%1d'
 * @address B9FD:0919 (phys 0xBA8E9, 87 bytes)
 * @strings "STO%1d"
 */
uint16_t tb_menu_sto(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB9FDU;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC44U));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC44U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0968;
    acc = tb_menu_process_entry_close(mode_arg);
    acc = (uint16_t)(0x10FEU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_a(acc, stack_seg, acc, 0xB9FDU, acc);
    acc = common_rom_f98b_0050_fn(acc, hi_word, mem_rd16(0xB9FDU, 0xC50U), mem_rd16(0xB9FDU, 0xC52U));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0968;
    acc = (uint16_t)(1U);
    goto L_096A;
L_0968:
    acc = (uint16_t)(0U);
L_096A:
    return acc;
}

/**
 * @brief Timebase/horizontal menu: Read/return compact state flag or constant
 * @address B9FD:0970 (phys 0xBA940, 16 bytes)
 */
uint16_t tb_menu_get_state_flag(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB9FDU;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC3CU));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC3CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Timebase/horizontal menu: Update touchscreen/softkey menu field (config)
 * @address B9FD:0980 (phys 0xBA950, 82 bytes)
 */
uint16_t tb_menu_update_touch_field_config(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB9FDU;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB9FDU, 0xC5CU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB9FDU, 0xC58U)));
    data_seg = (uint16_t)(mem_rd16(0xB9FDU, 0xC5AU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0xB9FDU, 0xC6EU));
    hi_word = (uint16_t)(mem_rd16(0xB9FDU, 0xC70U));
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    acc = ui_fmt_trace(mem_rd16(0xB9FDU, 0xC6EU));
    acc = (uint16_t)(tmp_word);
    hi_word = (uint16_t)(state_val);
    (void)cur_val;
    return acc;
}

/**
 * @brief Timebase/horizontal menu: Update touchscreen/softkey menu field (open)
 * @address B9FD:09D2 (phys 0xBA9A2, 91 bytes)
 */
uint16_t tb_menu_update_touch_field_open(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB9FDU;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB9FDU, 0xC5CU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB9FDU, 0xC58U)));
    data_seg = (uint16_t)(mem_rd16(0xB9FDU, 0xC5AU));
    acc = (uint16_t)(1U);
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    acc = ui_fmt_handle_operation_reset();
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0A25;
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC5EU));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC5EU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_0A25;
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC38U));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC38U + 2U));
    if ((int16_t)(mem_rd16(data_seg, dst_off)) < (int16_t)(0U)) goto L_0A25;
    acc = (uint16_t)(1U);
    goto L_0A27;
L_0A25:
    acc = (uint16_t)(0U);
L_0A27:
    (void)hi_word;
    return acc;
}

/**
 * @brief Timebase/horizontal menu: Process subsystem entry/record (open)
 * @address B9FD:0A2D (phys 0xBA9FD, 44 bytes)
 */
uint16_t tb_menu_process_entry_open(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    cur_val = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(6U);
    acc = (uint16_t)(9U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)(cur_val);
    return acc;
}

/**
 * @brief Timebase/horizontal menu: Process subsystem entry/record (close)
 * @address B9FD:0A59 (phys 0xBAA29, 46 bytes)
 */
uint16_t tb_menu_process_entry_close(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    cur_val = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)(0xEU);
    acc = (uint16_t)(4U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)(cur_val);
    return acc;
}

/**
 * @brief Timebase/horizontal menu: handle 'Stored %1d'
 * @address B9FD:0A87 (phys 0xBAA57, 84 bytes)
 * @strings "Stored %1d", "%^10.10s"
 */
uint16_t tb_menu_stored(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    acc = (uint16_t)(mem_rd16(0xB9FDU, 0xC66U));
    hi_word = (uint16_t)(mem_rd16(0xB9FDU, 0xC68U));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = tb_menu_process_entry_close(mode_arg);
    tmp_word = (uint16_t)(acc);
    acc = (uint16_t)(0x110EU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = sprintf_a(acc, stack_seg, acc, 0xB9FDU, acc);
    acc = (uint16_t)(0x1105U);
    acc = sprintf_a(state_val, cur_val, acc, 0xB9FDU, acc, hi_word);
    (void)tmp_word;
    return acc;
}

/**
 * @brief Timebase/horizontal menu: Format display text (STO%1d)
 * @address B9FD:0ADB (phys 0xBAAAB, 348 bytes)
 * @strings "STO%1d", "%s vs %s %s"
 */
uint16_t tb_menu_format_display_text(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB9FDU;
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

    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC4CU));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC4CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    retry_cnt = (uint16_t)(acc);
    match_flag = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC38U));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC38U + 2U));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xAU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((uint16_t)(flags_arg) == (uint16_t)(0U)) goto L_0B1B;
    goto L_0BA5;
L_0B1B:
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB9FDU, 0xC5CU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB9FDU, 0xC58U)));
    data_seg = (uint16_t)(mem_rd16(0xB9FDU, 0xC5AU));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xAU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), mem_rd16(0xB9FDU, 0xC50U), mem_rd16(0xB9FDU, 0xC52U));
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC54U));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC54U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(2U)) goto L_0BC8;
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB9FDU, 0xC5CU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB9FDU, 0xC58U)));
    data_seg = (uint16_t)(mem_rd16(0xB9FDU, 0xC5AU));
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0xAU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), mem_rd16(0xB9FDU, 0xC48U), mem_rd16(0xB9FDU, 0xC4AU));
    src_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC48U));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC48U + 2U));
    dst_off = (uint16_t)(mem_rd16(data_seg, src_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xB9FDU, (uint16_t)(dst_off + 0xC72U)));
    hi_word = (uint16_t)(mem_rd16(0xB9FDU, (uint16_t)(dst_off + 0xC74U)));
    retry_cnt = (uint16_t)(acc);
    match_flag = (uint16_t)(hi_word);
    goto L_0BC8;
L_0BA5:
    acc = tb_menu_process_entry_close(mode_arg);
    acc = (uint16_t)(0x1119U);
    acc = sprintf_b(mem_rd16(0xB9FDU, 0xC50U), mem_rd16(0xB9FDU, 0xC52U), acc, 0xB9FDU, acc);
L_0BC8:
    entry_seg = (uint16_t)(0xBU);
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC38U));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC38U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    loop_idx = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0xB9FDU, 0xC6AU));
    data_seg = mem_rd16(0xB9FDU, (uint16_t)(0xC6AU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    entry_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0xB9FDU, 0xC66U));
    hi_word = (uint16_t)(mem_rd16(0xB9FDU, 0xC68U));
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = (uint16_t)(0x1120U);
    acc = sprintf_len(mem_rd16(0xB9FDU, 0xC66U), mem_rd16(0xB9FDU, 0xC68U), acc, 0xB9FDU, acc, stack_seg, mem_rd16(0xB9FDU, 0xC50U), mem_rd16(0xB9FDU, 0xC52U), retry_cnt, match_flag);
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    (void)entry_off;
    (void)entry_seg;
    return acc;
}

/**
 * @brief Vertical expression menu: Process subsystem entry/record
 * @address BB1F:0000 (phys 0xBB1F0, 59 bytes)
 */
uint16_t expr_menu_process_entry(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBB1FU;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xBB1FU, 0x868U));
    data_seg = mem_rd16(0xBB1FU, (uint16_t)(0x868U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0xBB1FU, 0x86CU));
    data_seg = mem_rd16(0xBB1FU, (uint16_t)(0x86CU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0xBB1FU, 0x870U));
    data_seg = mem_rd16(0xBB1FU, (uint16_t)(0x870U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    dst_off = (uint16_t)(mem_rd16(0xBB1FU, 0x874U));
    data_seg = mem_rd16(0xBB1FU, (uint16_t)(0x874U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xFFFFU));
    dst_off = (uint16_t)(mem_rd16(0xBB1FU, 0x878U));
    data_seg = mem_rd16(0xBB1FU, (uint16_t)(0x878U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0U));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Vertical expression menu: Process subsystem entry/record (init)
 * @address BB1F:003B (phys 0xBB22B, 69 bytes)
 */
uint16_t expr_menu_process_entry_init(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBB1FU;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    dst_off = (uint16_t)(mem_rd16(0xBB1FU, 0x878U));
    data_seg = mem_rd16(0xBB1FU, (uint16_t)(0x878U + 2U));
    acc = common_rom_fad2_023f_fn(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), mode_arg, flags_arg, acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(0xBB1FU, 0x878U));
    data_seg = mem_rd16(0xBB1FU, (uint16_t)(0x878U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    if ((uint16_t)(cur_val) == (uint16_t)(0U)) goto L_0075;
    acc = expr_menu_draw_vertical_desc();
    goto L_007A;
L_0075:
    acc = expr_menu_process_entry_setup();
L_007A:
    return acc;
}

/**
 * @brief Vertical expression menu: Process subsystem entry/record (reset)
 * @address BB1F:0080 (phys 0xBB270, 75 bytes)
 */
uint16_t expr_menu_process_entry_reset(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBB1FU;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    dst_off = (uint16_t)(mem_rd16(0xBB1FU, 0x878U));
    data_seg = mem_rd16(0xBB1FU, (uint16_t)(0x878U + 2U));
    acc = common_rom_fad2_01fd_fn(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(hi_word));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_00C0;
    dst_off = (uint16_t)(mem_rd16(0xBB1FU, 0x878U));
    data_seg = mem_rd16(0xBB1FU, (uint16_t)(0x878U + 2U));
    acc = common_rom_fad2_028d_fn(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    dst_off = (uint16_t)(mem_rd16(0xBB1FU, 0x878U));
    data_seg = mem_rd16(0xBB1FU, (uint16_t)(0x878U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
L_00C0:
    acc = expr_menu_process_entry_setup();
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Vertical expression menu: Process subsystem entry/record (setup)
 * @address BB1F:00CB (phys 0xBB2BB, 43 bytes)
 */
uint16_t expr_menu_process_entry_setup(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBB1FU;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xBB1FU, 0x878U));
    data_seg = mem_rd16(0xBB1FU, (uint16_t)(0x878U + 2U));
    dst_off = (uint16_t)(mem_rd16(0xBB1FU, 0x874U));
    data_seg = mem_rd16(0xBB1FU, (uint16_t)(0x874U + 2U));
    acc = common_rom_fad2_06e9_fn(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_00F2;
    acc = expr_menu_draw_vertical_desc();
L_00F2:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Draw Vertical Description Expressions menu header
 * @address BB1F:00F6 (phys 0xBB2E6, 119 bytes)
 * @strings "Vertical Description Expressions"
 */
uint16_t expr_menu_draw_vertical_desc(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBB1FU;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    acc = common_rom_fad2_030b_fn(mem_rd16(0xBB1FU, 0x878U), mem_rd16(0xBB1FU, 0x87AU));
    tmp_word = (uint16_t)(0xF000U);
    state_val = (uint16_t)(4U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x7AU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    dst_off = (uint16_t)(mem_rd16(0xBB1FU, 0x87CU));
    data_seg = mem_rd16(0xBB1FU, (uint16_t)(0x87CU + 2U));
    acc = ipc_send_msg(mem_rd16(data_seg, dst_off), acc, stack_seg, acc, acc);
    state_val = (uint16_t)(1U);
    acc = (uint16_t)(0x9B0U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = str_copy(acc, stack_seg, acc, 0xBB1FU);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x7AU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    dst_off = (uint16_t)(mem_rd16(0xBB1FU, 0x87CU));
    data_seg = mem_rd16(0xBB1FU, (uint16_t)(0x87CU + 2U));
    acc = ipc_send_msg(mem_rd16(data_seg, dst_off), acc, stack_seg, acc, acc);
    (void)state_val;
    return acc;
}

/**
 * @brief Vertical expression menu: Format display/output text string
 * @address BB1F:016D (phys 0xBB35D, 162 bytes)
 */
uint16_t expr_menu_format_label_text(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBB1FU;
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

    acc = (uint16_t)(0x6DU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    dst_off = (uint16_t)(mem_rd16(0xBB1FU, 0x878U));
    data_seg = mem_rd16(0xBB1FU, (uint16_t)(0x878U + 2U));
    acc = common_rom_fad2_010c_fn(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), acc, stack_seg, acc);
    src_off = (uint16_t)(mem_rd16(0xBB1FU, 0x880U));
    data_seg = mem_rd16(0xBB1FU, (uint16_t)(0x880U + 2U));
    dst_off = (uint16_t)(mem_rd16(data_seg, src_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xBB1FU, 0x884U)));
    data_seg = (uint16_t)(mem_rd16(0xBB1FU, 0x886U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = (uint16_t)(0xE78U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&match_flag);
    acc = sprintf_b(acc, stack_seg, acc, 0xBB1FU, acc, stack_seg, mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    entry_seg = (uint16_t)(0xBU);
    dst_off = (uint16_t)(mem_rd16(0xBB1FU, 0x874U));
    data_seg = mem_rd16(0xBB1FU, (uint16_t)(0x874U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    loop_idx = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0xBB1FU, 0x870U));
    data_seg = mem_rd16(0xBB1FU, (uint16_t)(0x870U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    entry_off = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&match_flag);
    hi_word = (uint16_t)(stack_seg);
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&match_flag);
    acc = str_len(acc, stack_seg);
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    (void)entry_off;
    (void)entry_seg;
    return acc;
}

/**
 * @brief Vertical expression menu: Execute extended subsystem routine
 * @address BB1F:020F (phys 0xBB3FF, 202 bytes)
 */
uint16_t expr_menu_exec_routine(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBB1FU;
    uint16_t extra_seg = 0xBB1FU;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)(0x6DU);
    acc = channel_selector_build_groups(acc);
    dst_off = (uint16_t)(mem_rd16(0xBB1FU, 0x86CU));
    data_seg = mem_rd16(0xBB1FU, (uint16_t)(0x86CU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_026B;
    dst_off = (uint16_t)(mem_rd16(0xBB1FU, 0x880U));
    data_seg = mem_rd16(0xBB1FU, (uint16_t)(0x880U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0xBB1FU, 0x874U));
    data_seg = mem_rd16(0xBB1FU, (uint16_t)(0x874U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xFFFFU));
L_023D:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(6U);
    acc = (uint16_t)(9U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_0264;
    dst_off = (uint16_t)(mem_rd16(0xBB1FU, 0x868U));
    data_seg = mem_rd16(0xBB1FU, (uint16_t)(0x868U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
L_0264:
    acc = expr_menu_process_entry_setup();
    goto L_02D3;
L_026B:
    src_off = (uint16_t)(mem_rd16(0xBB1FU, 0x888U));
    extra_seg = mem_rd16(0xBB1FU, (uint16_t)(0x888U + 2U));
    dst_off = (uint16_t)(mem_rd16(0xBB1FU, 0x874U));
    data_seg = mem_rd16(0xBB1FU, (uint16_t)(0x874U + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(0xBB1FU, 0x888U));
    data_seg = mem_rd16(0xBB1FU, (uint16_t)(0x888U + 2U));
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0xAU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), mem_rd16(0xBB1FU, 0x880U), mem_rd16(0xBB1FU, 0x882U));
    src_off = (uint16_t)(mem_rd16(0xBB1FU, 0x874U));
    data_seg = mem_rd16(0xBB1FU, (uint16_t)(0x874U + 2U));
    dst_off = (uint16_t)(mem_rd16(data_seg, src_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xBB1FU, 0x88CU)));
    data_seg = (uint16_t)(mem_rd16(0xBB1FU, 0x88EU));
    acc = common_rom_fad2_01bb_fn(mem_rd16(0xBB1FU, 0x878U), mem_rd16(0xBB1FU, 0x87AU), mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_02CE;
    goto L_023D;
L_02CE:
    acc = expr_menu_draw_vertical_desc();
L_02D3:
    return acc;
}

/**
 * @brief Vertical expression menu: Invoke subsystem helper action
 * @address BB1F:02D9 (phys 0xBB4C9, 27 bytes)
 */
uint16_t expr_menu_call_sub_action(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = common_rom_fad2_030b_fn(mem_rd16(0xBB1FU, 0x878U), mem_rd16(0xBB1FU, 0x87AU));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Vertical expression menu: Process subsystem entry/record (config)
 * @address BB1F:02F4 (phys 0xBB4E4, 64 bytes)
 */
uint16_t expr_menu_process_entry_config(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBB1FU, 0x890U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    if ((uint16_t)(mem_rd16(0xBB1FU, (uint16_t)(dst_off + 0x8AAU))) == (uint16_t)(0U)) goto L_032E;
    acc = (uint16_t)(0U);
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBB1FU, 0x890U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = common_rom_fad2_02cf_fn(mem_rd16(0xBB1FU, (uint16_t)(dst_off + 0x8A8U)), acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_032E;
    acc = (uint16_t)(1U);
    goto L_0330;
L_032E:
    acc = (uint16_t)(0U);
L_0330:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)hi_word;
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Vertical expression menu: Process subsystem entry/record (open)
 * @address BB1F:0334 (phys 0xBB524, 47 bytes)
 */
uint16_t expr_menu_process_entry_open(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBB1FU, 0x892U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBB1FU, 0x892U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = common_rom_fad2_02cf_fn(mem_rd16(0xBB1FU, (uint16_t)(dst_off + 0x984U)), mem_rd16(0xBB1FU, (uint16_t)(dst_off + 0x98AU)));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)hi_word;
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Vertical expression menu: Execute subsystem operation
 * @address BB1F:0363 (phys 0xBB553, 81 bytes)
 */
uint16_t expr_menu_handle_operation(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBB1FU;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    dst_off = (uint16_t)(mem_rd16(0xBB1FU, 0x868U));
    data_seg = mem_rd16(0xBB1FU, (uint16_t)(0x868U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0384;
    acc = (uint16_t)(0xBU);
L_0379:
    acc = common_rom_fad2_02cf_fn(acc, mode_arg);
    goto L_03AE;
L_0384:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)(0xEU);
    acc = (uint16_t)(4U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((int16_t)(cur_val) < (int16_t)(1U)) goto L_03AC;
    acc = (uint16_t)(8U);
    goto L_0379;
L_03AC:
    acc = (uint16_t)(0U);
L_03AE:
    return acc;
}

/**
 * @brief Vertical expression menu: Invoke subsystem helper action (init)
 * @address BB1F:03B4 (phys 0xBB5A4, 24 bytes)
 */
uint16_t expr_menu_call_sub_action_init(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0U);
    acc = (uint16_t)(9U);
    acc = common_rom_fad2_02cf_fn(acc, acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Vertical expression menu: Invoke subsystem helper action (reset)
 * @address BB1F:03CC (phys 0xBB5BC, 24 bytes)
 */
uint16_t expr_menu_call_sub_action_reset(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xAU);
    acc = common_rom_fad2_02cf_fn(acc, acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Vertical expression menu: Invoke subsystem helper action (setup)
 * @address BB1F:03E4 (phys 0xBB5D4, 24 bytes)
 */
uint16_t expr_menu_call_sub_action_setup(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xCU);
    acc = common_rom_fad2_02cf_fn(acc, acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Vertical expression menu: Invoke subsystem helper action (config)
 * @address BB1F:03FC (phys 0xBB5EC, 24 bytes)
 */
uint16_t expr_menu_call_sub_action_config(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_rom_fad2_02cf_fn(acc, acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Vertical expression menu: Process subsystem entry/record (close)
 * @address BB1F:0414 (phys 0xBB604, 49 bytes)
 */
uint16_t expr_menu_process_entry_close(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(6U);
    acc = (uint16_t)(9U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((int16_t)(cur_val) < (int16_t)(1U)) goto L_043D;
    acc = (uint16_t)(1U);
    goto L_043F;
L_043D:
    acc = (uint16_t)(0U);
L_043F:
    return acc;
}

/**
 * @brief Vertical expression menu: Update compact parameter/status word
 * @address BB1F:0445 (phys 0xBB635, 28 bytes)
 */
uint16_t expr_menu_set_param_word(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBB1FU;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xBB1FU, 0x868U));
    data_seg = mem_rd16(0xBB1FU, (uint16_t)(0x868U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(mode_arg)) goto L_045B;
    acc = (uint16_t)(1U);
    goto L_045D;
L_045B:
    acc = (uint16_t)(0U);
L_045D:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Vertical expression menu: Read/return compact state flag or constant
 * @address BB1F:0461 (phys 0xBB651, 12 bytes)
 */
uint16_t expr_menu_get_state_flag(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x10U);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Vertical expression menu: Read/return compact state flag or constant (init)
 * @address BB1F:046D (phys 0xBB65D, 12 bytes)
 */
uint16_t expr_menu_get_state_flag_init(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(4U);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Vertical expression menu: Process subsystem entry/record (start)
 * @address BB1F:0479 (phys 0xBB669, 62 bytes)
 */
uint16_t expr_menu_process_entry_start(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBB1FU;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    dst_off = (uint16_t)(mem_rd16(0xBB1FU, 0x868U));
    data_seg = mem_rd16(0xBB1FU, (uint16_t)(0x868U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0496;
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(4U);
    goto L_04A1;
L_0496:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(6U);
L_04A1:
    acc = (uint16_t)(9U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)(cur_val);
    return acc;
}

/**
 * @brief Vertical expression menu: Copy/measure string field
 * @address BB1F:04B7 (phys 0xBB6A7, 101 bytes)
 */
uint16_t expr_menu_copy_text_field(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBB1FU;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xBB1FU, 0x894U));
    data_seg = mem_rd16(0xBB1FU, (uint16_t)(0x894U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2AU)));
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(0xBB1FU, 0x89AU))) goto L_04F7;
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(0xBB1FU, 0x898U))) goto L_04F7;
    acc = (uint16_t)(0x6DU);
    dst_off = (uint16_t)(mem_rd16(0xBB1FU, 0x878U));
    data_seg = mem_rd16(0xBB1FU, (uint16_t)(0x878U + 2U));
    acc = common_rom_fad2_010c_fn(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), mem_rd16(0xBB1FU, 0x89CU), mem_rd16(0xBB1FU, 0x89EU), acc);
    goto L_050E;
L_04F7:
    acc = (uint16_t)(0xE7EU);
    acc = str_copy(mem_rd16(0xBB1FU, 0x89CU), mem_rd16(0xBB1FU, 0x89EU), acc, 0xBB1FU);
L_050E:
    acc = (uint16_t)(mem_rd16(0xBB1FU, 0x89CU));
    hi_word = (uint16_t)(mem_rd16(0xBB1FU, 0x89EU));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Vertical expression menu: Format display text (%^5s)
 * @address BB1F:051C (phys 0xBB70C, 52 bytes)
 * @strings "%^5s"
 */
uint16_t expr_menu_format_display_text(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBB1FU, 0x890U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(0xE7FU);
    acc = sprintf_b(mem_rd16(0xBB1FU, 0x89CU), mem_rd16(0xBB1FU, 0x89EU), acc, 0xBB1FU, mem_rd16(0xBB1FU, (uint16_t)(dst_off + 0x8A0U)), mem_rd16(0xBB1FU, (uint16_t)(dst_off + 0x8A2U)));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)hi_word;
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Vertical expression menu: Update compact parameter/status word (init)
 * @address BB1F:0550 (phys 0xBB740, 29 bytes)
 */
uint16_t expr_menu_set_param_word_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBB1FU, 0x892U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0xBB1FU, (uint16_t)(dst_off + 0x980U)));
    hi_word = (uint16_t)(mem_rd16(0xBB1FU, (uint16_t)(dst_off + 0x982U)));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)hi_word;
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Format stored waveform reference token
 * @address BB1F:056D (phys 0xBB75D, 137 bytes)
 * @strings "Stored%d", "Stored?", "%^10s"
 */
uint16_t expr_menu_format_stored_ref(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBB1FU;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    dst_off = (uint16_t)(mem_rd16(0xBB1FU, 0x868U));
    data_seg = mem_rd16(0xBB1FU, (uint16_t)(0x868U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0596;
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(6U);
    acc = trampoline_b1_aae8_0009(acc, acc, mode_arg, acc, stack_seg);
    goto L_05D1;
L_0596:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)(0xEU);
    acc = (uint16_t)(4U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((int16_t)(cur_val) < (int16_t)(1U)) goto L_05BF;
    acc = (uint16_t)(0xE84U);
    goto L_05C6;
L_05BF:
    acc = (uint16_t)(0xE8DU);
L_05C6:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = sprintf_b(acc, stack_seg, acc, 0xBB1FU, cur_val, 0xBB1FU, cur_val);
L_05D1:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0xE95U);
    acc = sprintf_b(mem_rd16(0xBB1FU, 0x89CU), mem_rd16(0xBB1FU, 0x89EU), acc, 0xBB1FU, acc, stack_seg);
    return acc;
}

/**
 * @brief Vertical expression menu: Copy/measure string field (init)
 * @address BB1F:05F6 (phys 0xBB7E6, 96 bytes)
 */
uint16_t expr_menu_copy_text_field_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBB1FU, 0x890U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0xBB1FU, (uint16_t)(dst_off + 0x8A8U)));
    tmp_word = (uint16_t)(acc);
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBB1FU, 0x890U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0xBB1FU, (uint16_t)(dst_off + 0x8ACU)));
    state_val = (uint16_t)(acc);
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBB1FU, 0x890U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = str_copy(acc, stack_seg, mem_rd16(0xBB1FU, (uint16_t)(dst_off + 0x8A4U)), mem_rd16(0xBB1FU, (uint16_t)(dst_off + 0x8A6U)));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = expr_menu_process_entry_init(acc, stack_seg);
    (void)hi_word;
    (void)state_val;
    return acc;
}

/**
 * @brief Vertical expression menu: Execute subsystem operation (init)
 * @address BB1F:0656 (phys 0xBB846, 100 bytes)
 */
uint16_t expr_menu_handle_operation_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBB1FU, 0x892U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0xBB1FU, (uint16_t)(dst_off + 0x984U)));
    tmp_word = (uint16_t)(acc);
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBB1FU, 0x892U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0xBB1FU, (uint16_t)(dst_off + 0x98AU)));
    state_val = (uint16_t)(acc);
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBB1FU, 0x892U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = ui_strlcpy(acc, stack_seg, mem_rd16(0xBB1FU, (uint16_t)(dst_off + 0x986U)), mem_rd16(0xBB1FU, (uint16_t)(dst_off + 0x988U)), acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = expr_menu_process_entry_init(acc, stack_seg);
    (void)hi_word;
    (void)state_val;
    return acc;
}

/**
 * @brief Vertical expression menu: Process subsystem entry/record (stop)
 * @address BB1F:06BA (phys 0xBB8AA, 63 bytes)
 */
uint16_t expr_menu_process_entry_stop(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBB1FU;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(6U);
    acc = (uint16_t)(9U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_06E9;
    dst_off = (uint16_t)(mem_rd16(0xBB1FU, 0x868U));
    data_seg = mem_rd16(0xBB1FU, (uint16_t)(0x868U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    goto L_06F3;
L_06E9:
    dst_off = (uint16_t)(mem_rd16(0xBB1FU, 0x868U));
    data_seg = mem_rd16(0xBB1FU, (uint16_t)(0x868U + 2U));
    acc = (uint16_t)(mode_arg);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
L_06F3:
    return acc;
}

/**
 * @brief Vertical expression menu: handle 'STO%d'
 * @address BB1F:06F9 (phys 0xBB8E9, 123 bytes)
 * @strings "STO%d"
 */
uint16_t expr_menu_sto(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBB1FU;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    dst_off = (uint16_t)(mem_rd16(0xBB1FU, 0x868U));
    data_seg = mem_rd16(0xBB1FU, (uint16_t)(0x868U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_072D;
    tmp_word = (uint16_t)(0xBU);
    acc = (uint16_t)(mode_arg);
    state_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(6U);
    acc = trampoline_b1_aae8_0009(acc, acc, mode_arg, acc, stack_seg);
    goto L_075E;
L_072D:
    tmp_word = (uint16_t)(8U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)(0xEU);
    acc = (uint16_t)(4U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)(0xE9BU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_b(acc, stack_seg, acc, 0xBB1FU, state_val);
L_075E:
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = expr_menu_process_entry_init(acc, stack_seg);
    return acc;
}

/**
 * @brief Vertical expression menu: Update touchscreen/softkey menu field
 * @address BB1F:0774 (phys 0xBB964, 52 bytes)
 */
uint16_t expr_menu_update_touch_field(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBB1FU;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xBB1FU, 0x86CU));
    data_seg = mem_rd16(0xBB1FU, (uint16_t)(0x86CU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_079F;
    acc = ui_fmt_process_entry_setup();
    dst_off = (uint16_t)(mem_rd16(0xBB1FU, 0x874U));
    data_seg = mem_rd16(0xBB1FU, (uint16_t)(0x874U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    if ((int16_t)(acc) >= (int16_t)(0U)) goto L_079F;
    acc = (uint16_t)(0x39U);
    acc = ui_fmt_process_entry(acc);
L_079F:
    acc = expr_menu_format_label_text();
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Vertical expression menu: Process subsystem entry/record (update)
 * @address BB1F:07A8 (phys 0xBB998, 59 bytes)
 */
uint16_t expr_menu_process_entry_update(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    tmp_word = (uint16_t)(9U);
    state_val = (uint16_t)(0U);
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)(0xEA1U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = ui_strlcpy(acc, stack_seg, acc, 0xBB1FU, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = expr_menu_process_entry_init(acc, stack_seg);
    (void)state_val;
    return acc;
}

/**
 * @brief Vertical expression menu: Process subsystem entry/record (refresh)
 * @address BB1F:07E3 (phys 0xBB9D3, 59 bytes)
 */
uint16_t expr_menu_process_entry_refresh(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    tmp_word = (uint16_t)(0xAU);
    state_val = (uint16_t)(0U);
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)(0xEA3U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = ui_strlcpy(acc, stack_seg, acc, 0xBB1FU, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = expr_menu_process_entry_init(acc, stack_seg);
    (void)state_val;
    return acc;
}

/**
 * @brief Vertical expression menu: Process subsystem entry/record (apply)
 * @address BB1F:081E (phys 0xBBA0E, 59 bytes)
 */
uint16_t expr_menu_process_entry_apply(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    tmp_word = (uint16_t)(0xCU);
    state_val = (uint16_t)(0U);
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)(0xEA5U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = ui_strlcpy(acc, stack_seg, acc, 0xBB1FU, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = expr_menu_process_entry_init(acc, stack_seg);
    (void)state_val;
    return acc;
}

/**
 * @brief Vertical expression menu: Read/return compact state flag or constant (reset)
 * @address BB1F:0859 (phys 0xBBA49, 14 bytes)
 */
uint16_t expr_menu_get_state_flag_reset(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = expr_menu_process_entry_reset();
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform math/ieee menu: Process subsystem entry/record
 * @address BC14:0000 (phys 0xBC140, 37 bytes)
 */
uint16_t math_menu_process_entry(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    state_val = (uint16_t)(0x92U);
    cur_val = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = common_rom_fad2_033f_fn(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Waveform math/ieee menu: Update compact parameter/status word
 * @address BC14:0025 (phys 0xBC165, 22 bytes)
 */
uint16_t math_menu_set_param_word(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    if ((uint16_t)(mode_arg) != (uint16_t)(0U)) goto L_0035;
    acc = (uint16_t)(1U);
    goto L_0037;
L_0035:
    acc = (uint16_t)(0U);
L_0037:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform math/ieee menu: Process subsystem entry/record (init)
 * @address BC14:003B (phys 0xBC17B, 53 bytes)
 */
uint16_t math_menu_process_entry_init(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBC14U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    dst_off = (uint16_t)(mem_rd16(0xBC14U, 0x4D4U));
    data_seg = mem_rd16(0xBC14U, (uint16_t)(0x4D4U + 2U));
    acc = (uint16_t)(0x11U);
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((uint16_t)(cur_val) == (uint16_t)(1U)) goto L_0068;
    acc = (uint16_t)(1U);
    goto L_006A;
L_0068:
    acc = (uint16_t)(0U);
L_006A:
    return acc;
}

/**
 * @brief Waveform math/ieee menu: Process subsystem entry/record (reset)
 * @address BC14:0070 (phys 0xBC1B0, 65 bytes)
 */
uint16_t math_menu_process_entry_reset(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBC14U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    dst_off = (uint16_t)(mem_rd16(0xBC14U, 0x4D4U));
    data_seg = mem_rd16(0xBC14U, (uint16_t)(0x4D4U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(0xFFFFU)) goto L_0086;
L_0082:
    acc = (uint16_t)(0U);
    goto L_00AB;
L_0086:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    dst_off = (uint16_t)(mem_rd16(0xBC14U, 0x4D4U));
    data_seg = mem_rd16(0xBC14U, (uint16_t)(0x4D4U + 2U));
    acc = (uint16_t)(1U);
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_0082;
    acc = (uint16_t)(1U);
L_00AB:
    return acc;
}

/**
 * @brief Waveform math/ieee menu: Invoke subsystem helper action
 * @address BC14:00B1 (phys 0xBC1F1, 25 bytes)
 */
uint16_t math_menu_call_sub_action(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x4E2U);
    acc = meas_can_toggle_on_trace(mode_arg, acc, 0xBC14U);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform math/ieee menu: Invoke subsystem helper action (init)
 * @address BC14:00CA (phys 0xBC20A, 25 bytes)
 */
uint16_t math_menu_call_sub_action_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x4F0U);
    acc = meas_can_toggle_on_trace(mode_arg, acc, 0xBC14U);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform math/ieee menu: Invoke subsystem helper action (reset)
 * @address BC14:00E3 (phys 0xBC223, 25 bytes)
 */
uint16_t math_menu_call_sub_action_reset(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x4FEU);
    acc = meas_can_toggle_on_trace(mode_arg, acc, 0xBC14U);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform math/ieee menu: Invoke subsystem helper action (setup)
 * @address BC14:0193 (phys 0xBC2D3, 25 bytes)
 */
uint16_t math_menu_call_sub_action_setup(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x4E2U);
    acc = math_menu_process_entry_setup(mode_arg, acc, 0xBC14U);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform math/ieee menu: Invoke subsystem helper action (config)
 * @address BC14:01AC (phys 0xBC2EC, 25 bytes)
 */
uint16_t math_menu_call_sub_action_config(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x4F0U);
    acc = math_menu_process_entry_setup(mode_arg, acc, 0xBC14U);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform math/ieee menu: Invoke subsystem helper action (open)
 * @address BC14:01C5 (phys 0xBC305, 25 bytes)
 */
uint16_t math_menu_call_sub_action_open(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x4FEU);
    acc = math_menu_process_entry_setup(mode_arg, acc, 0xBC14U);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform math/ieee menu: Process subsystem entry/record (setup)
 * @address BC14:01DE (phys 0xBC31E, 71 bytes)
 */
uint16_t math_menu_process_entry_setup(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBC14U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(flags_arg));
    data_seg = (uint16_t)(idx_arg);
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(0xFFFFU)) goto L_01FA;
    acc = (uint16_t)(0U);
    goto L_021F;
L_01FA:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(flags_arg));
    data_seg = (uint16_t)(idx_arg);
    acc = (uint16_t)(4U);
    acc = (uint16_t)(0xCU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    acc = (uint16_t)(cur_val);
L_021F:
    return acc;
}

/**
 * @brief Waveform math/ieee menu: Read/return compact state flag or constant
 * @address BC14:0225 (phys 0xBC365, 12 bytes)
 */
uint16_t math_menu_get_state_flag(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(7U);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform math/ieee menu: Read/return compact state flag or constant (init)
 * @address BC14:0231 (phys 0xBC371, 12 bytes)
 */
uint16_t math_menu_get_state_flag_init(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(7U);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform math/ieee menu: Read/return compact state flag or constant (reset)
 * @address BC14:023D (phys 0xBC37D, 12 bytes)
 */
uint16_t math_menu_get_state_flag_reset(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(3U);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform math/ieee menu: Format display text (%^10s%^10s)
 * @address BC14:0249 (phys 0xBC389, 179 bytes)
 * @strings "%^10s%^10s", "%^10s"
 */
uint16_t math_menu_format_display_text(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBC14U;
    uint16_t cur_val = 0U;

    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(flags_arg));
    data_seg = (uint16_t)(idx_arg);
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(0xFFFFU)) goto L_027A;
    acc = (uint16_t)(0x814U);
    acc = sprintf_b(mem_rd16(0xBC14U, 0x4D8U), mem_rd16(0xBC14U, 0x4DAU), acc, 0xBC14U);
    goto L_02F6;
L_027A:
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(flags_arg));
    data_seg = (uint16_t)(idx_arg);
    acc = meas_find_table_index(mem_rd16(data_seg, dst_off));
    cur_val = (uint16_t)(acc);
    if ((int16_t)(acc) < (int16_t)(0U)) goto L_02DA;
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBC14U, 0x4E0U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xBC14U, 0x4DCU)));
    data_seg = (uint16_t)(mem_rd16(0xBC14U, 0x4DEU));
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBC14U, 0x4E0U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xBC14U, 0x4DCU)));
    acc = (uint16_t)(0x815U);
    acc = sprintf_b(mem_rd16(0xBC14U, 0x4D8U), mem_rd16(0xBC14U, 0x4DAU), acc, 0xBC14U, mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    goto L_02F6;
L_02DA:
    acc = (uint16_t)(0x826U);
    acc = (uint16_t)(0x820U);
    acc = sprintf_b(mem_rd16(0xBC14U, 0x4D8U), mem_rd16(0xBC14U, 0x4DAU), acc, 0xBC14U, acc, 0xBC14U);
L_02F6:
    (void)hi_word;
    return acc;
}

/**
 * @brief Waveform math/ieee menu: Invoke subsystem helper action (close)
 * @address BC14:02FC (phys 0xBC43C, 25 bytes)
 */
uint16_t math_menu_call_sub_action_close(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x4E2U);
    acc = math_menu_format_display_text(mode_arg, acc, 0xBC14U);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform math/ieee menu: Invoke subsystem helper action (start)
 * @address BC14:0315 (phys 0xBC455, 25 bytes)
 */
uint16_t math_menu_call_sub_action_start(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x4F0U);
    acc = math_menu_format_display_text(mode_arg, acc, 0xBC14U);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform math/ieee menu: Invoke subsystem helper action (stop)
 * @address BC14:032E (phys 0xBC46E, 25 bytes)
 */
uint16_t math_menu_call_sub_action_stop(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x4FEU);
    acc = math_menu_format_display_text(mode_arg, acc, 0xBC14U);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Format IEEE measurement mode label
 * @address BC14:0347 (phys 0xBC487, 101 bytes)
 * @strings "IEEE", "Method", "Top / Base"
 */
uint16_t math_menu_format_ieee_mode(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2CU);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_0380;
    acc = (uint16_t)(0x84AU);
    acc = (uint16_t)(0x843U);
    acc = (uint16_t)(0x838U);
    acc = (uint16_t)(0x828U);
    goto L_0393;
L_0380:
    acc = (uint16_t)(0x871U);
    acc = (uint16_t)(0x86AU);
    acc = (uint16_t)(0x85FU);
    acc = (uint16_t)(0x84FU);
L_0393:
    acc = sprintf_b(mem_rd16(0xBC14U, 0x4D8U), mem_rd16(0xBC14U, 0x4DAU), acc, 0xBC14U, acc, 0xBC14U, acc, 0xBC14U, acc, 0xBC14U);
    return acc;
}

/**
 * @brief Waveform math/ieee menu: Update touchscreen/softkey menu field
 * @address BC14:03AC (phys 0xBC4EC, 110 bytes)
 */
uint16_t math_menu_update_touch_field(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBC14U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(flags_arg));
    data_seg = (uint16_t)(idx_arg);
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) goto L_0414;
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(flags_arg));
    acc = (uint16_t)(4U);
    acc = (uint16_t)(0xCU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((uint16_t)(cur_val) == (uint16_t)(0U)) goto L_03F2;
    tmp_word = (uint16_t)(0x44U);
    goto L_03F7;
L_03F2:
    tmp_word = (uint16_t)(0x43U);
L_03F7:
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(flags_arg));
    data_seg = (uint16_t)(idx_arg);
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    state_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
L_0414:
    (void)state_val;
    (void)tmp_word;
    return acc;
}

/**
 * @brief Waveform math/ieee menu: Invoke subsystem helper action (update)
 * @address BC14:041A (phys 0xBC55A, 25 bytes)
 */
uint16_t math_menu_call_sub_action_update(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x4E2U);
    acc = math_menu_update_touch_field(mode_arg, acc, 0xBC14U);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform math/ieee menu: Invoke subsystem helper action (refresh)
 * @address BC14:0433 (phys 0xBC573, 25 bytes)
 */
uint16_t math_menu_call_sub_action_refresh(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x4F0U);
    acc = math_menu_update_touch_field(mode_arg, acc, 0xBC14U);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform math/ieee menu: Invoke subsystem helper action (apply)
 * @address BC14:044C (phys 0xBC58C, 25 bytes)
 */
uint16_t math_menu_call_sub_action_apply(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x4FEU);
    acc = math_menu_update_touch_field(mode_arg, acc, 0xBC14U);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform math/ieee menu: Update touchscreen/softkey menu field (init)
 * @address BC14:0465 (phys 0xBC5A5, 74 bytes)
 */
uint16_t math_menu_update_touch_field_init(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    state_val = (uint16_t)(0x15DU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2CU);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(loop_idx) != (uint16_t)(0U)) goto L_0497;
    cur_val = (uint16_t)(1U);
    goto L_049C;
L_0497:
    cur_val = (uint16_t)(0U);
L_049C:
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Waveform math/ieee menu: Update touchscreen/softkey menu field (reset)
 * @address BC14:04AF (phys 0xBC5EF, 37 bytes)
 */
uint16_t math_menu_update_touch_field_reset(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    state_val = (uint16_t)(0x44U);
    cur_val = (uint16_t)(0xFFFEU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Waveform math/ieee menu: Process subsystem entry/record (config)
 * @address BC14:0900 (phys 0xBCA40, 54 bytes)
 */
uint16_t math_menu_process_entry_config(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    cur_val = (uint16_t)(1U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xBU);
    acc = (uint16_t)(0x10U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(cur_val) != (uint16_t)(1U)) goto L_092D;
    acc = (uint16_t)(0U);
    goto L_0930;
L_092D:
    acc = (uint16_t)(1U);
L_0930:
    return acc;
}

/**
 * @brief Waveform math/ieee menu: Execute subsystem operation
 * @address BC14:0936 (phys 0xBCA76, 110 bytes)
 */
uint16_t math_menu_handle_operation(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    cur_val = (uint16_t)(0U);
    acc = meas_get_nth_active_id(mode_arg);
    tmp_word = (uint16_t)(acc);
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) goto L_099B;
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(4U);
    acc = (uint16_t)(0x10U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1AU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(state_val) != (uint16_t)(0x23U)) goto L_0996;
    acc = (uint16_t)(loop_idx);
    if ((uint16_t)(acc) != (uint16_t)(tmp_word)) goto L_0996;
    acc = (uint16_t)(1U);
    goto L_0998;
L_0996:
    acc = (uint16_t)(0U);
L_0998:
    cur_val = (uint16_t)(acc);
L_099B:
    acc = (uint16_t)(cur_val);
    return acc;
}

/**
 * @brief Waveform math/ieee menu: Format display/output text string
 * @address BC14:09A4 (phys 0xBCAE4, 81 bytes)
 */
uint16_t math_menu_format_label_text(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xBU);
    acc = (uint16_t)(0x10U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(cur_val) == (uint16_t)(0U)) goto L_09CE;
    acc = (uint16_t)(0x471U);
    goto L_09D2;
L_09CE:
    acc = (uint16_t)(0x474U);
L_09D2:
    acc = (uint16_t)(0x470U);
    acc = (uint16_t)(0x45CU);
    acc = sprintf_b(mem_rd16(0xBC14U, 0x2D6U), mem_rd16(0xBC14U, 0x2D8U), acc, 0xBC14U, acc, 0xBC14U, acc, 0xBC14U);
    return acc;
}

/**
 * @brief Waveform math/ieee menu: Compute and format 80287 floating-point value
 * @address BC14:09F5 (phys 0xBCB35, 212 bytes)
 */
uint16_t math_menu_format_float_val(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBC14U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    acc = (uint16_t)(0U);
    SET_LO(entry_off, LO_BYTE(acc));
    /* cwde  */
    SET_LO(loop_idx, LO_BYTE(acc));
    /* cwde  */
    SET_LO(tmp_word, LO_BYTE(acc));
    acc = meas_get_nth_active_id(mode_arg);
    cur_val = (uint16_t)(acc);
    if ((uint16_t)(acc) != (uint16_t)(0xFFFFU)) goto L_0A23;
    goto L_0AAC;
L_0A23:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(2U);
    dst_off = (uint16_t)(mem_rd16(0xBC14U, 0x2DAU));
    data_seg = mem_rd16(0xBC14U, (uint16_t)(0x2DAU + 2U));
    acc = common_rom_eeb5_0174_fn(mem_rd16(data_seg, dst_off), cur_val, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = meas_menu_vvs(acc, stack_seg, acc, stack_seg, cur_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    acc = fpu_push_double(acc, stack_seg);
    acc = (uint16_t)(0x478U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = sprintf_len(acc, stack_seg, acc, 0xBC14U);
    if ((uint8_t)(LO_BYTE(loop_idx)) == (uint8_t)(0U)) goto L_0AA6;
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0x48EU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0x47EU);
    acc = sprintf_b(mem_rd16(0xBC14U, 0x2D6U), mem_rd16(0xBC14U, 0x2D8U), acc, 0xBC14U, acc, stack_seg, acc, 0xBC14U, acc, stack_seg);
    goto L_0AC3;
L_0AA6:
    acc = (uint16_t)(0x492U);
    goto L_0AB0;
L_0AAC:
    acc = (uint16_t)(0x494U);
L_0AB0:
    acc = sprintf_b(mem_rd16(0xBC14U, 0x2D6U), mem_rd16(0xBC14U, 0x2D8U), acc, 0xBC14U);
L_0AC3:
    return acc;
}

/**
 * @brief Waveform math/ieee menu: Process subsystem entry/record (open)
 * @address BC14:0AC9 (phys 0xBCC09, 53 bytes)
 */
uint16_t math_menu_process_entry_open(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBC14U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    cur_val = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0xBC14U, 0x2DAU));
    data_seg = mem_rd16(0xBC14U, (uint16_t)(0x2DAU + 2U));
    if ((int16_t)(mem_rd16(data_seg, dst_off)) < (int16_t)(0U)) goto L_0AF5;
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x12U);
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
L_0AF5:
    acc = (uint16_t)(cur_val);
    return acc;
}

/**
 * @brief Waveform math/ieee menu: Update touchscreen/softkey menu field (setup)
 * @address BC14:0AFE (phys 0xBCC3E, 101 bytes)
 */
uint16_t math_menu_update_touch_field_setup(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xBU);
    acc = (uint16_t)(0x10U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    loop_idx = (uint16_t)(0x46U);
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_0B2E;
    acc = (uint16_t)(1U);
    goto L_0B30;
L_0B2E:
    acc = (uint16_t)(0U);
L_0B30:
    state_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    if ((uint16_t)(cur_val) == (uint16_t)(1U)) goto L_0B5D;
    loop_idx = (uint16_t)(0x34U);
    tmp_word = (uint16_t)(2U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
L_0B5D:
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    return acc;
}

/**
 * @brief Waveform math/ieee menu: Update touchscreen/softkey menu field (config)
 * @address BC14:0B63 (phys 0xBCCA3, 37 bytes)
 */
uint16_t math_menu_update_touch_field_config(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    state_val = (uint16_t)(0x4AU);
    cur_val = (uint16_t)(0xFFFEU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Waveform math/ieee menu: Update touchscreen/softkey menu field (open)
 * @address BC14:0B88 (phys 0xBCCC8, 77 bytes)
 */
uint16_t math_menu_update_touch_field_open(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    acc = meas_get_nth_active_id(mode_arg);
    cur_val = (uint16_t)(acc);
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) goto L_0BCF;
    tmp_word = (uint16_t)(0x4AU);
    state_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    tmp_word = (uint16_t)(0x34U);
    state_val = (uint16_t)(0x23U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
L_0BCF:
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    return acc;
}

/**
 * @brief Format plotter pen assignment label
 * @address BCF4:0000 (phys 0xBCF40, 1833 bytes)
 * @strings "%7I", "%s Ref", "No Pen"
 */
uint16_t hc_menu_format_pen_assign(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBCF4U;
    uint16_t extra_seg = 0xBCF4U;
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

    acc = (uint16_t)(0U);
    SET_LO(entry_seg, LO_BYTE(acc));
    /* cwde  */
    SET_LO(entry_off, LO_BYTE(acc));
    /* cwde  */
    SET_LO(loop_idx, LO_BYTE(acc));
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1AU);
    acc = trampoline_b1_aae8_0009(acc, acc, mode_arg, acc, stack_seg);
    acc = (uint16_t)(cur_val);
    if ((uint16_t)(acc) <= (uint16_t)(0x4DU)) goto L_003A;
    goto L_06AA;
L_003A:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    return indirect_call_near(0xBCF4U, mem_rd16(0xBCF4U, (uint16_t)(base + 0x43U)));
    mem_wr16(data_seg, (uint16_t)(base + dst_off), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + dst_off))) + (uint16_t)(0x181U)));
    mem_wr16(data_seg, (uint16_t)(base + dst_off), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + dst_off))) + (uint16_t)(0x181U)));
    frame_bp = (uint16_t)(0x7C01U);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x57CU));
    mem_fill8(extra_seg, dst_off, LO_BYTE(acc), 1U);
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    count = (uint16_t)((uint16_t)(count) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off + 0x3U))));
    mem_fill8(extra_seg, dst_off, LO_BYTE(acc), 1U);
    mem_fill8(extra_seg, dst_off, LO_BYTE(acc), 1U);
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    frame_bp = (uint16_t)((uint16_t)(frame_bp) + (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + src_off - 0x55FAU))));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    frame_bp = (uint16_t)((uint16_t)(frame_bp) + (uint16_t)(count));
    frame_bp = (uint16_t)((uint16_t)(frame_bp) + (uint16_t)(count));
    frame_bp = (uint16_t)((uint16_t)(frame_bp) + (uint16_t)(count));
    frame_bp = (uint16_t)((uint16_t)(frame_bp) + (uint16_t)(count));
    count = (uint16_t)((uint16_t)(count) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off + 0x3U))));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    count = (uint16_t)((uint16_t)(count) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off + 0x3U))));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    count = (uint16_t)((uint16_t)(count) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off + 0x3U))));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off + 0x2U))));
    base = (uint16_t)(extra_seg);
    SET_LO(base, (uint8_t)(LO_BYTE(base)) + (uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off + 0x2U))));
    base = (uint16_t)(extra_seg);
    SET_LO(base, (uint8_t)(LO_BYTE(base)) + (uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off + 0x2U))));
    base = (uint16_t)(extra_seg);
    SET_LO(base, (uint8_t)(LO_BYTE(base)) + (uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off + 0x2U))));
    { uint16_t swap_tmp = (uint16_t)(count); count = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    SET_LO(hi_word, (uint8_t)(LO_BYTE(hi_word)) + (uint8_t)(mem_rd8(data_seg, (uint16_t)(base + dst_off - 0xFEU))));
    SET_HI(count, (uint8_t)(HI_BYTE(count)) + (uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off - 0x55FAU))));
    /* hlt  */
    mem_wr16(data_seg, (uint16_t)(base + src_off + 0x3U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off + 0x3U))) + (uint16_t)(count)));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off - 0x52FBU))));
    count = (uint16_t)((uint16_t)(count) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off + 0x3U))));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    count = (uint16_t)((uint16_t)(count) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off + 0x3U))));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    count = (uint16_t)((uint16_t)(count) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off + 0x3U))));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    frame_bp = (uint16_t)((uint16_t)(frame_bp) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off - 0x52FDU))));
    frame_bp = (uint16_t)((uint16_t)(frame_bp) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off - 0x52FDU))));
    frame_bp = (uint16_t)((uint16_t)(frame_bp) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off - 0x52FDU))));
    count = (uint16_t)((uint16_t)(count) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off + 0x3U))));
    hi_word = (uint16_t)((uint16_t)(hi_word) - 1U);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x48U));
    count = (uint16_t)((uint16_t)(count) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off + 0x3U))));
    base = (uint16_t)(extra_seg);
    SET_LO(base, (uint8_t)(LO_BYTE(base)) + (uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off + 0x2U))));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    count = (uint16_t)((uint16_t)(count) + (uint16_t)(mem_rd16(data_seg, dst_off)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x3E9U));
    return rom_far_call(0xBCF4U, 0x0DCBU);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x291U));
    { uint16_t swap_tmp = (uint16_t)(count); count = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    SET_LO(count, (uint8_t)(LO_BYTE(count)) + (uint8_t)(mem_rd8(data_seg, dst_off)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x3E9U));
    mem_fill8(extra_seg, dst_off, LO_BYTE(acc), 1U);
    return rom_far_call(0xBCF4U, 0x79D9U);
    frame_bp = (uint16_t)((uint16_t)(frame_bp) + (uint16_t)(count));
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(dst_off));
    mem_wr8(data_seg, 0xAD01U, (uint8_t)((uint8_t)(mem_rd8(data_seg, 0xAD01U)) + (uint8_t)(LO_BYTE(base))));
    count = (uint16_t)((uint16_t)(count) + (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off - 0x1BAU))));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x16E2U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(0x2628U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = sprintf_b(acc, stack_seg, acc, 0xBCF4U, mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x190CU)), mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x190EU)));
    SET_LO(entry_off, 0x78U);
    acc = (uint16_t)((uint16_t)(frame_bp - 0xE1U));
L_0112:
    acc = ui_fmt_format_mode_switch_init(acc, stack_seg, mode_arg);
L_0118:
    goto L_06BC;
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x16E2U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(0x262BU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = sprintf_b(acc, stack_seg, acc, 0xBCF4U, mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x190CU)), mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x190EU)));
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = ui_fmt_format_mode_switch_init(acc, stack_seg, mode_arg);
    if ((uint8_t)(LO_BYTE(entry_off)) != (uint8_t)(0U)) goto L_015F;
    goto L_06BC;
L_015F:
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x16E2U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
L_0173:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = common_rom_f98b_0000_fn(acc, stack_seg, mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x1910U)), mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x1912U)));
    goto L_06B9;
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = ui_fmt_format_mode_switch(acc, stack_seg, acc, stack_seg, cur_val);
L_0197:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = ui_fmt_format_mode_switch_init(acc, stack_seg, mode_arg);
L_01AB:
    if ((uint8_t)(LO_BYTE(entry_off)) != (uint8_t)(0U)) goto L_01B5;
    goto L_06BC;
L_01B5:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
L_01BA:
    goto L_0173;
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x16E2U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(0x262EU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = sprintf_b(acc, stack_seg, acc, 0xBCF4U, mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x190CU)), mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x190EU)));
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = ui_fmt_format_float_val_init(acc, stack_seg);
L_01EE:
    goto L_06BC;
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x16E2U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1FU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x1914U)), acc, stack_seg);
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x16E2U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(0x2631U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = sprintf_b(acc, stack_seg, acc, 0xBCF4U, mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x190CU)), mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x190EU)));
    acc = (uint16_t)(work_word);
    /* cdq  */
    acc = (uint16_t)(0x2634U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = sprintf_len(acc, stack_seg, acc, 0xBCF4U, acc, hi_word);
    goto L_06BC;
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x16E4U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x16E4U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(0x3E7U)) goto L_026C;
    acc = (uint16_t)(1U);
    goto L_026E;
L_026C:
    acc = (uint16_t)(0U);
L_026E:
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x16E2U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = meas_menu_format_label_text(acc, stack_seg, acc, stack_seg, mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x1914U)), acc);
    goto L_0197;
    acc = (uint16_t)(0U);
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x16E2U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = meas_menu_format_label_text(acc, stack_seg, acc, stack_seg, mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x1914U)), acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = ui_fmt_format_mode_switch_init(acc, stack_seg, mode_arg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x16E8U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x16E8U + 2U));
    acc = (uint16_t)(0x1CU);
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0x15U);
    acc = trampoline_b1_aae8_0009(acc, acc, tmp_word, acc, stack_seg);
    goto L_01AB;
    acc = (uint16_t)((uint16_t)(uintptr_t)&match_flag);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(4U);
    acc = (uint16_t)(0x10U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = meas_menu_vvs(acc, stack_seg, acc, stack_seg, match_flag);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(0x2638U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = sprintf_b(acc, stack_seg, acc, 0xBCF4U, acc, stack_seg);
    goto L_0197;
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x16E2U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(0x263FU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = sprintf_b(acc, stack_seg, acc, 0xBCF4U, mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x190CU)), mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x190EU)));
L_036E:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    goto L_0112;
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x16E2U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(0x2642U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = sprintf_b(acc, stack_seg, acc, 0xBCF4U, mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x190CU)), mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x190EU)));
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = ui_fmt_format_float_val(acc, stack_seg);
    goto L_01EE;
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = ui_fmt_format_label_text_reset(acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x16E2U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(0x2645U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = sprintf_b(acc, stack_seg, acc, 0xBCF4U, mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x190CU)), mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x190EU)), acc, stack_seg);
    goto L_036E;
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x16E2U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(0x264BU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = sprintf_b(acc, stack_seg, acc, 0xBCF4U, mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x190CU)), mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x190EU)));
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = ui_fmt_format_mode_switch_init(acc, stack_seg, mode_arg);
    if ((uint8_t)(LO_BYTE(entry_off)) != (uint8_t)(0U)) goto L_042A;
    goto L_06BC;
L_042A:
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x16E2U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x1910U)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x1912U))));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0443;
    goto L_015F;
L_0443:
    acc = (uint16_t)(0x264EU);
    goto L_01BA;
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x16E2U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(0x2650U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = sprintf_b(acc, stack_seg, acc, 0xBCF4U, mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x190CU)), mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x190EU)));
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = ui_fmt_format_mode_switch_init(acc, stack_seg, mode_arg);
    if ((uint8_t)(LO_BYTE(entry_off)) != (uint8_t)(0U)) goto L_048B;
    goto L_06BC;
L_048B:
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x16E8U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x16E8U + 2U));
    acc = (uint16_t)(0x10U);
    acc = (uint16_t)(0x23U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(6U);
    acc = (uint16_t)(0x21U);
    acc = trampoline_b1_aae8_0009(acc, acc, retry_cnt, acc, stack_seg);
    if ((uint16_t)(state_val) != (uint16_t)(0U)) goto L_04CE;
    acc = (uint16_t)(0x2653U);
    goto L_01BA;
L_04CE:
    acc = (uint16_t)((uint16_t)(uintptr_t)&field_off);
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x16E8U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x16E8U + 2U));
    acc = (uint16_t)(0x1CU);
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&field_seg);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0x15U);
    acc = trampoline_b1_aae8_0009(acc, acc, field_off, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&field_seg);
    goto L_01BA;
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x16E2U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(0x2655U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = sprintf_b(acc, stack_seg, acc, 0xBCF4U, mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x190CU)), mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x190EU)));
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = ui_fmt_format_mode_switch_init(acc, stack_seg, mode_arg);
    if ((uint8_t)(LO_BYTE(entry_off)) != (uint8_t)(0U)) goto L_054E;
    goto L_06BC;
L_054E:
    acc = (uint16_t)((uint16_t)(uintptr_t)&active_id);
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x16E8U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x16E8U + 2U));
    acc = (uint16_t)(0x15U);
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((uint16_t)(active_id) != (uint16_t)(1U)) goto L_0575;
    goto L_04CE;
L_0575:
    acc = (uint16_t)(0x2658U);
    goto L_01BA;
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x16E2U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(0x265AU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = sprintf_b(acc, stack_seg, acc, 0xBCF4U, mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x190CU)), mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x190EU)));
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = common_rom_fad2_05cb_fn(acc, stack_seg, cur_val, 0xBCF4U, stack_seg, 0xBCF4U, 0xBCF4U);
    goto L_0118;
    acc = (uint16_t)((uint16_t)(uintptr_t)&byte_val);
    acc = (uint16_t)(4U);
    acc = (uint16_t)(0U);
    acc = menu_sk_dispatch_state(acc, acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&res_code);
    acc = (uint16_t)(4U);
    acc = (uint16_t)(0x1AU);
    acc = trampoline_b1_aae8_0009(acc, acc, mode_arg, acc, stack_seg);
    if ((uint16_t)(byte_val) != (uint16_t)(6U)) goto L_05ED;
    src_off = (uint16_t)(1U);
    goto L_05EF;
L_05ED:
    src_off = (uint16_t)(0U);
L_05EF:
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)(res_code);
    dst_off = (uint16_t)((uint16_t)(dst_off) - (uint16_t)(9U));
    SET_LO(count, 3U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(src_off));
    acc = (uint16_t)(0x265DU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = sprintf_a(acc, stack_seg, acc, 0xBCF4U, mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x1766U)), mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x1768U)));
    acc = (uint16_t)((uint16_t)(uintptr_t)&res_code);
    acc = (uint16_t)(0U);
    acc = menu_sk_dispatch_state(acc, res_code, acc);
    acc = (uint16_t)(byte_val);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(2U));
    if ((uint16_t)(acc) > (uint16_t)(4U)) goto L_06A0;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_0696;
        case 1U: goto L_0682;
        case 2U: goto L_06A0;
        case 3U: goto L_06A0;
        case 4U: goto L_0650;
        default: break;
    }
    { uint16_t swap_tmp = (uint16_t)(src_off); src_off = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    mem_wr8(data_seg, 0x6A0U, (uint8_t)((uint8_t)(mem_rd8(data_seg, 0x6A0U)) + (uint8_t)(0xA0U)));
L_0650:
    if ((uint16_t)(res_code) != (uint16_t)(0U)) goto L_0669;
    acc = (uint16_t)(0x2660U);
L_065C:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = str_copy(acc, stack_seg, acc, 0xBCF4U, extra_seg, acc, extra_seg, extra_seg);
    goto L_06B9;
L_0669:
    acc = (uint16_t)(0x2668U);
L_0671:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = sprintf_a(acc, stack_seg, acc, 0xBCF4U, res_code);
    goto L_06BC;
L_0682:
    dst_off = (uint16_t)(res_code);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    goto L_065C;
L_0696:
    acc = (uint16_t)(0x266FU);
    goto L_0671;
L_06A0:
    acc = (uint16_t)(0x267AU);
    goto L_0671;
L_06AA:
    acc = (uint16_t)(0x267DU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = sprintf_b(acc, stack_seg, acc, 0xBCF4U, 0xBCF4U, res_code, 0xBCF4U, res_code, mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x17A6U)), mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x17A8U)));
L_06B9:
L_06BC:
    if ((uint16_t)(flags_arg) != (uint16_t)(0U)) goto L_06E6;
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0x267FU);
    acc = sprintf_b(mem_rd16(0xBCF4U, 0x16ECU), mem_rd16(0xBCF4U, 0x16EEU), acc, 0xBCF4U, acc, stack_seg, acc, stack_seg);
    goto L_0723;
L_06E6:
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x16F0U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x16F0U + 2U));
    acc = (uint16_t)(mode_arg);
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(data_seg, dst_off))) goto L_06FE;
    goto L_0702;
L_06FE:
    acc = (uint16_t)(0U);
L_0702:
    acc = (uint16_t)(0x269DU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0x268AU);
    acc = sprintf_b(mem_rd16(0xBCF4U, 0x16ECU), mem_rd16(0xBCF4U, 0x16EEU), acc, 0xBCF4U, acc, stack_seg, acc, 0xBCF4U, acc, acc);
L_0723:
    return acc;
}

/**
 * @brief Reference/graticule menu: Update touchscreen/softkey menu field
 * @address BCF4:0729 (phys 0xBD669, 54 bytes)
 */
uint16_t ref_menu_update_touch_field(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = common_dsy_sync_frame();
    if ((uint16_t)(acc) == (uint16_t)(2U)) goto L_0743;
L_0738:
    if ((uint16_t)(mode_arg) != (uint16_t)(1U)) goto L_0759;
L_073E:
    acc = (uint16_t)(1U);
    goto L_075B;
L_0743:
    acc = (uint16_t)(1U);
    acc = ui_fmt_process_entry_init(acc);
    if ((int16_t)(acc) > (int16_t)(0U)) goto L_0738;
    if ((uint16_t)(mode_arg) == (uint16_t)(0U)) goto L_073E;
L_0759:
    acc = (uint16_t)(0U);
L_075B:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Reference/graticule menu: Update touchscreen/softkey menu field (init)
 * @address BCF4:075F (phys 0xBD69F, 42 bytes)
 */
uint16_t ref_menu_update_touch_field_init(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(1U);
    acc = ui_fmt_process_entry_init(acc);
    if ((int16_t)(acc) > (int16_t)(0U)) goto L_0783;
    acc = common_dsy_sync_frame();
    if ((uint16_t)(acc) != (uint16_t)(2U)) goto L_0783;
    acc = (uint16_t)(1U);
    goto L_0785;
L_0783:
    acc = (uint16_t)(0U);
L_0785:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Reference/graticule menu: Execute subsystem operation
 * @address BCF4:0789 (phys 0xBD6C9, 106 bytes)
 */
uint16_t ref_menu_handle_operation(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBCF4U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    tmp_word = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x16E8U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x16E8U + 2U));
    if ((int16_t)(mem_rd16(data_seg, dst_off)) < (int16_t)(0U)) goto L_07EA;
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1AU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1AU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_07D9;
    if ((uint16_t)(state_val) == (uint16_t)(1U)) goto L_07E5;
L_07D9:
    if ((uint16_t)(cur_val) != (uint16_t)(2U)) goto L_07EA;
    if ((uint16_t)(state_val) != (uint16_t)(3U)) goto L_07EA;
L_07E5:
    tmp_word = (uint16_t)(1U);
L_07EA:
    acc = (uint16_t)(tmp_word);
    return acc;
}

/**
 * @brief Reference/graticule menu: Update compact parameter/status word
 * @address BCF4:07F3 (phys 0xBD733, 26 bytes)
 */
uint16_t ref_menu_set_param_word(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBCF4U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x16E8U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x16E8U + 2U));
    if ((int16_t)(mem_rd16(data_seg, dst_off)) < (int16_t)(0U)) goto L_0807;
    acc = (uint16_t)(1U);
    goto L_0809;
L_0807:
    acc = (uint16_t)(0U);
L_0809:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Reference/graticule menu: Process subsystem entry/record
 * @address BCF4:080D (phys 0xBD74D, 53 bytes)
 */
uint16_t ref_menu_process_entry(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBCF4U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x16F8U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x16F8U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2AU)));
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(0xBCF4U, 0x16FEU))) goto L_083C;
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(0xBCF4U, 0x16FCU))) goto L_083C;
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x1700U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x1700U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(mode_arg)) goto L_083C;
    acc = (uint16_t)(1U);
    goto L_083E;
L_083C:
    acc = (uint16_t)(0U);
L_083E:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Reference/graticule menu: Process subsystem entry/record (init)
 * @address BCF4:0842 (phys 0xBD782, 41 bytes)
 */
uint16_t ref_menu_process_entry_init(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBCF4U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x16F8U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x16F8U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2AU)));
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(0xBCF4U, 0x1706U))) goto L_0865;
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(0xBCF4U, 0x1704U))) goto L_0865;
    acc = (uint16_t)(1U);
    goto L_0867;
L_0865:
    acc = (uint16_t)(0U);
L_0867:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Reference/graticule menu: Update compact parameter/status word (init)
 * @address BCF4:086B (phys 0xBD7AB, 19 bytes)
 */
uint16_t ref_menu_set_param_word_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBCF4U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x1700U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x1700U + 2U));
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
 * @brief Reference/graticule menu: Dispatch operation via switch jump table
 * @address BCF4:087E (phys 0xBD7BE, 220 bytes)
 */
uint16_t ref_menu_dispatch_state(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBCF4U;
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

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1AU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1AU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_08D4;
    if ((uint16_t)(state_val) != (uint16_t)(1U)) goto L_08D4;
L_08BF:
    entry_off = (uint16_t)(4U);
L_08C4:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    goto L_0954;
L_08D4:
    if ((uint16_t)(cur_val) != (uint16_t)(2U)) goto L_0954;
    if ((uint16_t)(state_val) != (uint16_t)(3U)) goto L_0954;
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x16E8U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x16E8U + 2U));
    acc = (uint16_t)(1U);
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    acc = (uint16_t)(saved_val);
    if ((uint16_t)(acc) > (uint16_t)(3U)) goto L_0954;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 1U: goto L_08BF;
        case 2U: goto L_0954;
        default: break;
    }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xBF09U) + carry_bit);
    mem_wr8(data_seg, (uint16_t)(src_off + 0x9U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(src_off + 0x9U))) | (uint8_t)(LO_BYTE(hi_word))));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x1609U) + carry_bit);
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x16E8U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x16E8U + 2U));
    acc = (uint16_t)(0x15U);
    acc = (uint16_t)(0x23U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc);
    entry_off = (uint16_t)(0x83U);
    if ((uint16_t)(work_word) != (uint16_t)(0U)) goto L_0941;
    acc = (uint16_t)(1U);
    goto L_0943;
L_0941:
    acc = (uint16_t)(0U);
L_0943:
    loop_idx = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x16E8U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x16E8U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    tmp_word = (uint16_t)(acc);
    goto L_08C4;
L_0954:
    (void)base;
    (void)tmp_word;
    (void)loop_idx;
    (void)entry_off;
    return acc;
}

/**
 * @brief Reference/graticule menu: Update touchscreen/softkey menu field (reset)
 * @address BCF4:095A (phys 0xBD89A, 43 bytes)
 */
uint16_t ref_menu_update_touch_field_reset(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBCF4U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    state_val = (uint16_t)(0x42U);
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x16E8U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x16E8U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Reference/graticule menu: Update touchscreen/softkey menu field (setup)
 * @address BCF4:0985 (phys 0xBD8C5, 22 bytes)
 */
uint16_t ref_menu_update_touch_field_setup(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(1U);
    acc = ui_fmt_update_touch_field_init(acc, acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Reference/graticule menu: Update compact parameter/status word (reset)
 * @address BCF4:099B (phys 0xBD8DB, 23 bytes)
 */
uint16_t ref_menu_set_param_word_reset(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0U);
    acc = hc_menu_format_pen_assign(mode_arg, acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Reference/graticule menu: handle 'Chan  Sel %^5s'
 * @address BCF4:09B2 (phys 0xBD8F2, 165 bytes)
 * @strings "Chan  Sel %^5s"
 */
uint16_t ref_menu_chan_sel(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    uint16_t saved_val = 0U;

    acc = (uint16_t)(mem_rd16(0xBCF4U, 0x16ECU));
    hi_word = (uint16_t)(mem_rd16(0xBCF4U, 0x16EEU));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = ui_fmt_handle_operation(acc, stack_seg, acc, stack_seg, acc);
    tmp_word = (uint16_t)(acc);
    if ((int16_t)(acc) < (int16_t)(0U)) goto L_0A15;
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = ui_fmt_format_label_text(entry_off, entry_seg, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = (uint16_t)(0x269FU);
    acc = sprintf_b(state_val, cur_val, acc, 0xBCF4U, acc, stack_seg);
    return rom_far_call(0xBCF4U, 0x0A51U);
L_0A15:
    acc = (uint16_t)(tmp_word);
    base = (uint16_t)(0xA29U);
    count = (uint16_t)(3U);
L_0A1E:
    base = (uint16_t)((uint16_t)(base) + 1U);
    base = (uint16_t)((uint16_t)(base) + 1U);
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_0A1E;
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(0xBCF4U, base))) return acc;
    return indirect_call_near(0xBCF4U, mem_rd16(0xBCF4U, (uint16_t)(base + 0x6U)));
}

/**
 * @brief Reference/graticule menu: handle 'off'
 * @address BCF4:0A57 (phys 0xBD997, 284 bytes)
 * @strings "off", "Zoom", "Pan/"
 */
uint16_t ref_menu_off(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBCF4U;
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

    acc = (uint16_t)(mem_rd16(0xBCF4U, 0x16ECU));
    hi_word = (uint16_t)(mem_rd16(0xBCF4U, 0x16EEU));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    acc = (uint16_t)(0x26F0U);
    acc = sprintf_b(loop_idx, hi_word, acc, 0xBCF4U);
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x16E8U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x16E8U + 2U));
    if ((int16_t)(mem_rd16(data_seg, dst_off)) >= (int16_t)(0U)) goto L_0A8D;
    goto L_0B67;
L_0A8D:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1AU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1AU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_0AC9;
    if ((uint16_t)(state_val) != (uint16_t)(1U)) goto L_0AC9;
    goto L_0B5C;
L_0AC9:
    if ((uint16_t)(cur_val) == (uint16_t)(2U)) goto L_0AD2;
    goto L_0B67;
L_0AD2:
    if ((uint16_t)(state_val) == (uint16_t)(3U)) goto L_0ADB;
    goto L_0B67;
L_0ADB:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x16E8U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x16E8U + 2U));
    acc = (uint16_t)(1U);
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    acc = (uint16_t)(entry_off);
    if ((uint16_t)(acc) > (uint16_t)(3U)) goto L_0B67;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_0B10;
        case 1U: goto L_0B5C;
        case 2U: goto L_0B67;
        case 3U: goto L_0B10;
        default: break;
    }
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off))) + (uint8_t)(LO_BYTE(count)) + carry_bit));
    stack_sp = (uint16_t)(0U);
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off))) + (uint8_t)(LO_BYTE(count)) + carry_bit));
L_0B10:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x16E8U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x16E8U + 2U));
    acc = (uint16_t)(0x15U);
    acc = (uint16_t)(0x23U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((uint16_t)(entry_seg) == (uint16_t)(0U)) goto L_0B38;
    acc = (uint16_t)(0x2708U);
    goto L_0B3C;
L_0B38:
    acc = (uint16_t)(0x270BU);
L_0B3C:
    acc = (uint16_t)(0x2703U);
    acc = (uint16_t)(0x26FEU);
    acc = (uint16_t)(0x26F1U);
    acc = sprintf_b(loop_idx, tmp_word, acc, 0xBCF4U, acc, 0xBCF4U, acc, 0xBCF4U, acc, 0xBCF4U);
    goto L_0B67;
L_0B5C:
    acc = ref_menu_chan_sel();
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
L_0B67:
    acc = (uint16_t)(loop_idx);
    hi_word = (uint16_t)(tmp_word);
    (void)base;
    (void)stack_sp;
    return acc;
}

/**
 * @brief Reference/graticule menu: handle 'Remove   Trace %d'
 * @address BCF4:0B73 (phys 0xBDAB3, 105 bytes)
 * @strings "Remove   Trace %d", "%s%s"
 */
uint16_t ref_menu_remove_trace(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBCF4U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x16E8U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x16E8U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)(0x2751U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_b(acc, stack_seg, acc, 0xBCF4U, acc);
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)(2U);
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x16E8U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x16E8U + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = ui_fmt_format_label_text_init(acc, stack_seg, mem_rd16(data_seg, dst_off), acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x2767U);
    acc = sprintf_b(mem_rd16(0xBCF4U, 0x16ECU), mem_rd16(0xBCF4U, 0x16EEU), acc, 0xBCF4U, acc, stack_seg, acc, stack_seg);
    return acc;
}

/**
 * @brief Reference/graticule menu: Format display text (%s%s)
 * @address BCF4:0BDC (phys 0xBDB1C, 181 bytes)
 * @strings "%s%s"
 */
uint16_t ref_menu_format_display_text(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBCF4U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    acc = (uint16_t)(0U);
    SET_LO(state_val, LO_BYTE(acc));
    /* cwde  */
    SET_LO(cur_val, LO_BYTE(acc));
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x16E8U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x16E8U + 2U));
    if ((int16_t)(mem_rd16(data_seg, dst_off)) < (int16_t)(0U)) goto L_0C48;
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x16E2U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_b(acc, stack_seg, mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x1C18U)), mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x1C1AU)), acc);
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x16E2U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x16E8U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x16E8U + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = ui_fmt_format_label_text_init(acc, stack_seg, mem_rd16(data_seg, dst_off), mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x1C20U)), acc);
    goto L_0C69;
L_0C48:
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x16E2U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_b(acc, stack_seg, mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x1C1CU)), mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x1C1EU)));
L_0C69:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x276CU);
    acc = sprintf_b(mem_rd16(0xBCF4U, 0x16ECU), mem_rd16(0xBCF4U, 0x16EEU), acc, 0xBCF4U, acc, stack_seg, acc, stack_seg);
    (void)hi_word;
    return acc;
}

/**
 * @brief Reference/graticule menu: handle 'Clear    Trace %d'
 * @address BCF4:0C91 (phys 0xBDBD1, 115 bytes)
 * @strings "Clear    Trace %d", "%s%s"
 */
uint16_t ref_menu_clear_trace(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBCF4U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    acc = (uint16_t)(0U);
    SET_LO(state_val, LO_BYTE(acc));
    /* cwde  */
    SET_LO(cur_val, LO_BYTE(acc));
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x16E8U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x16E8U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)(0x2771U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_b(acc, stack_seg, acc, 0xBCF4U, acc);
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)(2U);
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x16E8U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x16E8U + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = ui_fmt_format_label_text_init(acc, stack_seg, mem_rd16(data_seg, dst_off), acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x2787U);
    acc = sprintf_b(mem_rd16(0xBCF4U, 0x16ECU), mem_rd16(0xBCF4U, 0x16EEU), acc, 0xBCF4U, acc, stack_seg, acc, stack_seg);
    return acc;
}

/**
 * @brief Reference/graticule menu: Update touchscreen/softkey menu field (config)
 * @address BCF4:0D04 (phys 0xBDC44, 43 bytes)
 */
uint16_t ref_menu_update_touch_field_config(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBCF4U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    state_val = (uint16_t)(0x66U);
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x16E8U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x16E8U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Reference/graticule menu: Update touchscreen/softkey menu field (open)
 * @address BCF4:0D2F (phys 0xBDC6F, 98 bytes)
 */
uint16_t ref_menu_update_touch_field_open(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBCF4U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    (void)mode_arg;

    entry_off = (uint16_t)(0x85U);
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x16F0U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x16F0U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    loop_idx = (uint16_t)(acc);
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x12U), fpu_pop());
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x18U);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x17U);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)loop_idx;
    (void)entry_off;
    return acc;
}

/**
 * @brief Reference/graticule menu: Dispatch operation via switch jump table (init)
 * @address BCF4:0D91 (phys 0xBDCD1, 714 bytes)
 */
uint16_t ref_menu_dispatch_state_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBCF4U;
    uint16_t extra_seg = 0xBCF4U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t carry_bit = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;

    if ((uint16_t)(mode_arg) != (uint16_t)(0x12U)) goto L_0DF5;
    acc = (uint16_t)(mem_rd16(0xBCF4U, 0x16F4U));
    hi_word = (uint16_t)(mem_rd16(0xBCF4U, 0x16F6U));
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x1708U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x1708U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    src_off = (uint16_t)(mem_rd16(0xBCF4U, 0x1708U));
    extra_seg = mem_rd16(0xBCF4U, (uint16_t)(0x1708U + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    mem_wr16(extra_seg, src_off, (uint16_t)((uint16_t)(mem_rd16(extra_seg, src_off)) + 1U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x20U));
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x170CU));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x170CU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x1710U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x1710U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    fpu_wait();
    fpu_push(0.0);
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x1714U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x1714U + 2U));
    fpu_wait();
    fpu_wr_f64(data_seg, dst_off, fpu_pop());
    fpu_wait();
    fpu_push(0.0);
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x1718U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x1718U + 2U));
    fpu_wait();
    fpu_wr_f64(data_seg, dst_off, fpu_pop());
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x171CU));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x171CU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    goto L_104A;
L_0DF5:
    if ((uint16_t)(mode_arg) != (uint16_t)(0xEU)) goto L_0E1B;
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x171CU));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x171CU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) ^ (uint16_t)(1U)));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_0E0E;
    acc = (uint16_t)(0x20U);
    goto L_0E11;
L_0E0E:
    acc = (uint16_t)(0x2DU);
L_0E11:
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x16F4U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x16F4U + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    goto L_104A;
L_0E1B:
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x1722U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x17E0U)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x1724U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    src_off = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x170CU));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x170CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x1720U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(src_off));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x18B2U));
    hi_word = (uint16_t)(0xBCF4U);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    tmp_word = (uint16_t)(1U);
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x2U)));
    SET_HI(acc, 0U);
    if ((uint16_t)(acc) <= (uint16_t)(6U)) goto L_0E67;
    goto L_1010;
L_0E67:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 1U: goto L_1010;
        case 2U: goto L_0FBD;
        case 3U: goto L_1010;
        case 4U: goto L_0F58;
        case 5U: goto L_0F39;
        case 6U: goto L_0EFF;
        default: break;
    }
    if ((int16_t)(acc) <= (int16_t)(0U)) goto L_0E80;
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) + (uint8_t)(LO_BYTE(hi_word)) + carry_bit));
    frame_bp = (uint16_t)(0x100FU);
    mem_wr8(data_seg, (uint16_t)(base + src_off + 0xFU), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off + 0xFU))) + (uint8_t)(LO_BYTE(base)) + carry_bit));
    mem_wr16(data_seg, 0xC52EU, (uint16_t)((uint16_t)(mem_rd16(data_seg, 0xC52EU)) - 1U));
L_0E80:
    mem_wr8(data_seg, base, (uint8_t)((uint8_t)(mem_rd8(data_seg, base)) | (uint8_t)(LO_BYTE(hi_word))));
    acc = (uint16_t)(mem_rd16(0xBCF4U, 0x16F4U));
    hi_word = (uint16_t)(mem_rd16(0xBCF4U, 0x16F6U));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)))) goto L_0E9C;
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(data_seg, dst_off))) goto L_0E9C;
    acc = (uint16_t)(1U);
    goto L_0EA3;
L_0E9C:
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x171CU));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x171CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
L_0EA3:
    entry_off = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x1710U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x1710U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    entry_seg = (uint16_t)(acc);
    tmp_word = (uint16_t)(0U);
    acc = (uint16_t)(0x12U);
    acc = ref_menu_dispatch_state_init(acc);
    loop_idx = (uint16_t)(0U);
L_0EC7:
    acc = (uint16_t)(loop_idx);
    if ((int16_t)(acc) >= (int16_t)(entry_seg)) goto L_0EE7;
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x1726U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x1726U + 2U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(acc));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    acc = ref_menu_dispatch_state_init(acc);
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + 1U);
    goto L_0EC7;
L_0EE7:
    if ((uint16_t)(entry_off) != (uint16_t)(1U)) goto L_0EF0;
    goto L_1015;
L_0EF0:
    acc = (uint16_t)(0xEU);
    acc = ref_menu_dispatch_state_init(acc);
    goto L_1015;
L_0EFF:
    base = (uint16_t)(mem_rd16(0xBCF4U, 0x1708U));
    extra_seg = mem_rd16(0xBCF4U, (uint16_t)(0x1708U + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, base));
    data_seg = mem_rd16(extra_seg, (uint16_t)(base + 2U));
    mem_wr16(extra_seg, base, (uint16_t)((uint16_t)(mem_rd16(extra_seg, base)) + 1U));
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x1722U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    src_off = (uint16_t)(acc);
    SET_LO(acc, mem_rd8(0xBCF4U, (uint16_t)(src_off + 0x17DFU)));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x1722U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    fpu_wait();
    fpu_push(fpu_rd_f32(0xBCF4U, (uint16_t)(dst_off + 0x17E2U)));
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x1718U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x1718U + 2U));
    fpu_wait();
    fpu_set_top(fpu_top() + fpu_rd_f64(data_seg, dst_off));
L_0F33:
    fpu_wait();
    fpu_wr_f64(data_seg, dst_off, fpu_pop());
    goto L_1015;
L_0F39:
    base = (uint16_t)(mem_rd16(0xBCF4U, 0x1708U));
    extra_seg = mem_rd16(0xBCF4U, (uint16_t)(0x1708U + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, base));
    data_seg = mem_rd16(extra_seg, (uint16_t)(base + 2U));
    mem_wr16(extra_seg, base, (uint16_t)((uint16_t)(mem_rd16(extra_seg, base)) + 1U));
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x1722U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    src_off = (uint16_t)(acc);
    SET_LO(acc, mem_rd8(0xBCF4U, (uint16_t)(src_off + 0x17DFU)));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    goto L_1015;
L_0F58:
    base = (uint16_t)(mem_rd16(0xBCF4U, 0x1708U));
    extra_seg = mem_rd16(0xBCF4U, (uint16_t)(0x1708U + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, base));
    data_seg = mem_rd16(extra_seg, (uint16_t)(base + 2U));
    mem_wr16(extra_seg, base, (uint16_t)((uint16_t)(mem_rd16(extra_seg, base)) + 1U));
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x1722U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    src_off = (uint16_t)(acc);
    SET_LO(acc, mem_rd8(0xBCF4U, (uint16_t)(src_off + 0x17DFU)));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    fpu_wait();
    fpu_push((double)(int16_t)(mem_rd16(0xBCF4U, 0x16E2U)));
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x1714U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x1714U + 2U));
    fpu_wait();
    fpu_set_top(fpu_top() * fpu_rd_f64(data_seg, dst_off));
    fpu_wait();
    fpu_wr_f64(data_seg, dst_off, fpu_pop());
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x1722U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    fpu_wait();
    fpu_push(fpu_rd_f32(0xBCF4U, (uint16_t)(dst_off + 0x17E2U)));
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x1714U));
    fpu_wait();
    fpu_set_top(fpu_top() + fpu_rd_f64(data_seg, dst_off));
    fpu_wait();
    fpu_wr_f64(data_seg, dst_off, fpu_pop());
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x170CU));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x170CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((int16_t)(acc) <= (int16_t)(2U)) goto L_1015;
    fpu_wait();
    fpu_push(fpu_rd_f64(0xBCF4U, 0x172AU));
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x1718U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x1718U + 2U));
    fpu_wait();
    fpu_set_top(fpu_rd_f64(data_seg, dst_off) - fpu_top());
    goto L_0F33;
L_0FBD:
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x1718U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x1718U + 2U));
    fpu_wait();
    fpu_push(fpu_rd_f64(data_seg, dst_off));
    acc = fpu_push_double();
    fpu_wait();
    fpu_push(fpu_rd_f64(0xBCF4U, 0x1734U));
    acc = fpu_push_double();
    acc = common_rom_f9e6_00b4_fn();
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0xEU), fpu_pop());
    src_off = (uint16_t)(mem_rd16(0xBCF4U, 0x1714U));
    extra_seg = mem_rd16(0xBCF4U, (uint16_t)(0x1714U + 2U));
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x171CU));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x171CU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_0FF5;
    fpu_wait();
    fpu_push(1.0);
    goto L_0FFB;
L_0FF5:
    fpu_wait();
    fpu_push((double)(int16_t)(mem_rd16(0xBCF4U, 0x1732U)));
L_0FFB:
    fpu_wait();
    fpu_set_top(fpu_top() * fpu_rd_f64(extra_seg, src_off));
    fpu_wait();
    fpu_set_top(fpu_top() * fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0xEU)));
    acc = fpu_push_double();
    acc = ref_menu_update_touch_field_open(0U);
L_1010:
    tmp_word = (uint16_t)(0U);
L_1015:
    if ((uint16_t)(tmp_word) == (uint16_t)(0U)) goto L_1035;
    src_off = (uint16_t)(mem_rd16(0xBCF4U, 0x1710U));
    extra_seg = mem_rd16(0xBCF4U, (uint16_t)(0x1710U + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(extra_seg, src_off, (uint16_t)((uint16_t)(mem_rd16(extra_seg, src_off)) + 1U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xBCF4U, 0x1726U)));
    data_seg = (uint16_t)(mem_rd16(0xBCF4U, 0x1728U));
    acc = (uint16_t)(mode_arg);
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
L_1035:
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x1710U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x1710U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(0x28U)) goto L_104A;
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x170CU));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x170CU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(4U));
L_104A:
    src_off = (uint16_t)(mem_rd16(0xBCF4U, 0x1708U));
    extra_seg = mem_rd16(0xBCF4U, (uint16_t)(0x1708U + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Reference/graticule menu: Execute extended subsystem routine
 * @address BCF4:105B (phys 0xBDF9B, 359 bytes)
 */
uint16_t ref_menu_exec_routine(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    cur_val = (uint16_t)(0U);
L_1068:
    if ((int16_t)(cur_val) <= (int16_t)(1U)) goto L_1071;
    goto L_11B9;
L_1071:
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x1740U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0xBCF4U, 0x173CU)));
    hi_word = (uint16_t)(mem_rd16(0xBCF4U, 0x173EU));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1AU);
    acc = trampoline_b1_aae8_0009(acc, acc, cur_val, acc, hi_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(5U);
    acc = (uint16_t)(0x1AU);
    acc = trampoline_b1_aae8_0009(acc, acc, cur_val, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(6U);
    acc = (uint16_t)(0x1AU);
    acc = trampoline_b1_aae8_0009(acc, acc, cur_val, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(7U);
    acc = (uint16_t)(0x1AU);
    acc = trampoline_b1_aae8_0009(acc, acc, cur_val, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(8U);
    acc = (uint16_t)(0x1AU);
    acc = trampoline_b1_aae8_0009(acc, acc, cur_val, acc, stack_seg);
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x1740U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0xBCF4U, 0x173CU)));
    hi_word = (uint16_t)(mem_rd16(0xBCF4U, 0x173EU));
    base = (uint16_t)(acc);
    count = (uint16_t)(hi_word);
    acc = (uint16_t)(base);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(6U));
    acc = (uint16_t)(9U);
    acc = (uint16_t)(0x1AU);
    acc = trampoline_b1_aae8_0009(acc, acc, cur_val, acc, count);
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x1740U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0xBCF4U, 0x173CU)));
    hi_word = (uint16_t)(mem_rd16(0xBCF4U, 0x173EU));
    base = (uint16_t)(acc);
    count = (uint16_t)(hi_word);
    acc = (uint16_t)(base);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(2U));
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)(0x1AU);
    acc = trampoline_b1_aae8_0009(acc, acc, cur_val, acc, count);
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x1740U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0xBCF4U, 0x173CU)));
    hi_word = (uint16_t)(mem_rd16(0xBCF4U, 0x173EU));
    base = (uint16_t)(acc);
    count = (uint16_t)(hi_word);
    acc = (uint16_t)(base);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(8U));
    acc = trampoline_b1_aae8_0009(state_val, loop_idx, tmp_word, acc, count);
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x1740U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0xBCF4U, 0x173CU)));
    hi_word = (uint16_t)(mem_rd16(0xBCF4U, 0x173EU));
    base = (uint16_t)(acc);
    count = (uint16_t)(hi_word);
    acc = (uint16_t)(base);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x10U));
    acc = trampoline_b1_aae8_0009(state_val, entry_off, tmp_word, acc, count);
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_1068;
L_11B9:
    acc = (uint16_t)(1U);
    return acc;
}

/**
 * @brief Reference/graticule menu: Invoke subsystem helper action
 * @address BCF4:11C2 (phys 0xBE102, 21 bytes)
 */
uint16_t ref_menu_call_sub_action(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x12U);
    acc = ref_menu_dispatch_state_init(acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Reference/graticule menu: Process subsystem entry/record (reset)
 * @address BCF4:11D7 (phys 0xBE117, 43 bytes)
 */
uint16_t ref_menu_process_entry_reset(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBCF4U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x1740U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xBCF4U, 0x173CU)));
    data_seg = (uint16_t)(mem_rd16(0xBCF4U, 0x173EU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((int16_t)(acc) >= (int16_t)(0x4EU)) goto L_11FC;
    acc = (uint16_t)(1U);
    goto L_11FE;
L_11FC:
    acc = (uint16_t)(0U);
L_11FE:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)hi_word;
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Reference/graticule menu: Update compact parameter/status word (setup)
 * @address BCF4:1202 (phys 0xBE142, 28 bytes)
 */
uint16_t ref_menu_set_param_word_setup(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBCF4U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x16F0U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x16F0U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(mode_arg)) goto L_1218;
    acc = (uint16_t)(1U);
    goto L_121A;
L_1218:
    acc = (uint16_t)(0U);
L_121A:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Reference/graticule menu: Invoke subsystem helper action (init)
 * @address BCF4:121E (phys 0xBE15E, 31 bytes)
 */
uint16_t ref_menu_call_sub_action_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBCF4U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x12U);
    acc = ref_menu_dispatch_state_init(acc);
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x16F0U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x16F0U + 2U));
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
 * @brief Reference/graticule menu: Update compact parameter/status word (config)
 * @address BCF4:123D (phys 0xBE17D, 24 bytes)
 */
uint16_t ref_menu_set_param_word_config(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(1U);
    acc = hc_menu_format_pen_assign(mode_arg, acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Reference/graticule menu: Process subsystem entry/record (setup)
 * @address BCF4:1255 (phys 0xBE195, 64 bytes)
 */
uint16_t ref_menu_process_entry_setup(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBCF4U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x1722U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x17E0U)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x1724U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    src_off = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x170CU));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x170CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x1720U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(src_off));
    acc = (uint16_t)(mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x18B2U)));
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) goto L_128F;
    acc = (uint16_t)(1U);
    goto L_1291;
L_128F:
    acc = (uint16_t)(0U);
L_1291:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)hi_word;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Reference/graticule menu: Read/return compact state flag or constant
 * @address BCF4:1295 (phys 0xBE1D5, 12 bytes)
 */
uint16_t ref_menu_get_state_flag(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x10U);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Reference/graticule menu: Update compact parameter/status word (open)
 * @address BCF4:12A1 (phys 0xBE1E1, 29 bytes)
 */
uint16_t ref_menu_set_param_word_open(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x1722U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x17DAU)));
    hi_word = (uint16_t)(mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x17DCU)));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)hi_word;
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Reference/graticule menu: Invoke subsystem helper action (reset)
 * @address BCF4:12BE (phys 0xBE1FE, 35 bytes)
 */
uint16_t ref_menu_call_sub_action_reset(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x1722U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    SET_LO(acc, mem_rd8(0xBCF4U, (uint16_t)(dst_off + 0x17DEU)));
    SET_HI(acc, 0U);
    acc = ref_menu_dispatch_state_init(acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)hi_word;
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Reference/graticule menu: Execute subsystem operation (init)
 * @address BCF4:12E1 (phys 0xBE221, 86 bytes)
 */
uint16_t ref_menu_handle_operation_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBCF4U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x16F0U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x16F0U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x1740U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xBCF4U, 0x173CU)));
    data_seg = (uint16_t)(mem_rd16(0xBCF4U, 0x173EU));
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x1BU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x1742U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x1758U)));
    if ((uint16_t)(acc) != (uint16_t)(cur_val)) goto L_132F;
    acc = (uint16_t)(1U);
    goto L_1331;
L_132F:
    acc = (uint16_t)(0U);
L_1331:
    (void)hi_word;
    return acc;
}

/**
 * @brief Reference/graticule menu: Execute subsystem operation (reset)
 * @address BCF4:1337 (phys 0xBE277, 88 bytes)
 */
uint16_t ref_menu_handle_operation_reset(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBCF4U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x1742U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x1758U)));
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(mode_arg);
    SET_LO(count, 4U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0xBCF4U, 0x1744U)));
    hi_word = (uint16_t)(mem_rd16(0xBCF4U, 0x1746U));
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x16F0U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x16F0U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x1740U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xBCF4U, 0x173CU)));
    data_seg = (uint16_t)(mem_rd16(0xBCF4U, 0x173EU));
    acc = common_rom_fad2_0d2e_fn(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)), acc, hi_word, acc);
    (void)cur_val;
    return acc;
}

/**
 * @brief Reference/graticule menu: Read/return compact state flag or constant (init)
 * @address BCF4:138F (phys 0xBE2CF, 12 bytes)
 */
uint16_t ref_menu_get_state_flag_init(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(3U);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Reference/graticule menu: Format display text (%^10.10s%10s%^10.10s) (init)
 * @address BCF4:139B (phys 0xBE2DB, 75 bytes)
 * @strings "%^10.10s%10s%^10.10s"
 */
uint16_t ref_menu_format_display_text_init(uint16_t mode_arg)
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
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0xBCF4U, 0x1744U)));
    hi_word = (uint16_t)(mem_rd16(0xBCF4U, 0x1746U));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x1742U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(0x278CU);
    acc = sprintf_b(mem_rd16(0xBCF4U, 0x1748U), mem_rd16(0xBCF4U, 0x174AU), acc, 0xBCF4U, mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x1754U)), mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x1756U)), acc, acc, acc, hi_word);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Reference/graticule menu: Update touchscreen/softkey menu field (close)
 * @address BCF4:13E6 (phys 0xBE326, 60 bytes)
 */
uint16_t ref_menu_update_touch_field_close(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBCF4U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    tmp_word = (uint16_t)(0x64U);
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x1700U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x1700U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    state_val = (uint16_t)(acc);
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x1742U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x1758U)));
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)hi_word;
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    return acc;
}

/**
 * @brief Reference/graticule menu: Format mode/state string via switch table
 * @address BCF4:1422 (phys 0xBE362, 453 bytes)
 * @strings "%8E", "%7E", "%8I"
 */
uint16_t ref_menu_format_mode_switch(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBCF4U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t carry_bit = 0U;
    uint16_t cur_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;

    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x16F0U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x16F0U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x1740U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xBCF4U, 0x173CU)));
    data_seg = (uint16_t)(mem_rd16(0xBCF4U, 0x173EU));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    if ((uint16_t)(acc) <= (uint16_t)(4U)) goto L_144D;
    goto L_15B0;
L_144D:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_1460;
        case 1U: goto L_14CB;
        case 2U: goto L_153C;
        case 3U: goto L_156F;
        case 4U: goto L_1503;
        default: break;
    }
    /* pushaw  */
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xCBU) + carry_bit);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x3CU) + carry_bit);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x156FU) + carry_bit);
    hi_word = (uint16_t)((uint16_t)(hi_word) + (uint16_t)(mem_rd16(data_seg, dst_off)));
L_1460:
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x16F0U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x16F0U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x1740U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    src_off = (uint16_t)(acc);
    dst_off = (uint16_t)(mode_arg);
    SET_LO(count, 3U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xBCF4U, 0x173CU)));
    data_seg = (uint16_t)(mem_rd16(0xBCF4U, 0x173EU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(src_off));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    acc = (uint16_t)(tmp_word);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x7F80U));
    if ((uint16_t)(acc) != (uint16_t)(0x7F80U)) goto L_14AD;
    acc = (uint16_t)(0x27A1U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = str_copy(acc, stack_seg, acc, 0xBCF4U);
    goto L_15B0;
L_14AD:
    fpu_wait();
    fpu_push(fpu_rd_f32(stack_seg, (uint16_t)(frame_bp - 0x7AU)));
    acc = fpu_push_double();
    acc = (uint16_t)(0x27A2U);
L_14BA:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_a(acc, stack_seg, acc, 0xBCF4U);
    goto L_15B0;
L_14CB:
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x16F0U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x16F0U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x1740U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    src_off = (uint16_t)(acc);
    dst_off = (uint16_t)(mode_arg);
    SET_LO(count, 3U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xBCF4U, 0x173CU)));
    data_seg = (uint16_t)(mem_rd16(0xBCF4U, 0x173EU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(src_off));
    fpu_wait();
    fpu_push(fpu_rd_f64(data_seg, (uint16_t)(dst_off + 0x8U)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x76U), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x76U)));
    acc = fpu_push_double();
    acc = (uint16_t)(0x27A6U);
    goto L_14BA;
L_1503:
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x16F0U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x16F0U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x1740U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    src_off = (uint16_t)(acc);
    dst_off = (uint16_t)(mode_arg);
    SET_LO(count, 3U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xBCF4U, 0x173CU)));
    data_seg = (uint16_t)(mem_rd16(0xBCF4U, 0x173EU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(src_off));
    fpu_wait();
    fpu_push(fpu_rd_f64(data_seg, (uint16_t)(dst_off + 0x8U)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x76U), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x76U)));
    acc = fpu_push_double(0xBCF4U);
    acc = (uint16_t)(0x27AAU);
    goto L_14BA;
L_153C:
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x16F0U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x16F0U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x1740U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    src_off = (uint16_t)(acc);
    dst_off = (uint16_t)(mode_arg);
    SET_LO(count, 3U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xBCF4U, 0x173CU)));
    data_seg = (uint16_t)(mem_rd16(0xBCF4U, 0x173EU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(src_off));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)));
    /* cdq  */
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    acc = (uint16_t)(0x27AEU);
    goto L_15A2;
L_156F:
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x16F0U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x16F0U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x1740U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    src_off = (uint16_t)(acc);
    dst_off = (uint16_t)(mode_arg);
    SET_LO(count, 3U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xBCF4U, 0x173CU)));
    data_seg = (uint16_t)(mem_rd16(0xBCF4U, 0x173EU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(src_off));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    acc = (uint16_t)(0x27B2U);
L_15A2:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_a(acc, stack_seg, acc, 0xBCF4U, acc, hi_word);
L_15B0:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(0x27B6U);
    acc = sprintf_b(mem_rd16(0xBCF4U, 0x1748U), mem_rd16(0xBCF4U, 0x174AU), acc, 0xBCF4U, mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x174CU)), mem_rd16(0xBCF4U, (uint16_t)(dst_off + 0x174EU)), acc, acc, acc, stack_seg);
    (void)base;
    (void)loop_idx;
    (void)entry_off;
    (void)entry_seg;
    return acc;
}

/**
 * @brief Reference/graticule menu: Dispatch operation via switch jump table (reset)
 * @address BCF4:15E7 (phys 0xBE527, 250 bytes)
 */
uint16_t ref_menu_dispatch_state_reset(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xBCF4U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x16F0U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x16F0U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x1740U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xBCF4U, 0x173CU)));
    data_seg = (uint16_t)(mem_rd16(0xBCF4U, 0x173EU));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    if ((uint16_t)(acc) <= (uint16_t)(4U)) goto L_1612;
    goto L_16C5;
L_1612:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_1625;
        case 1U: goto L_1650;
        case 2U: goto L_1677;
        case 3U: goto L_169E;
        case 4U: goto L_1650;
        default: break;
    }
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x5016U));
    if ((uint16_t)(acc) != 0U) return acc;
L_1625:
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x16F0U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x16F0U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x1740U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    src_off = (uint16_t)(acc);
    dst_off = (uint16_t)(mode_arg);
    SET_LO(count, 3U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xBCF4U, 0x173CU)));
    data_seg = (uint16_t)(mem_rd16(0xBCF4U, 0x173EU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(src_off));
    fpu_wait();
    fpu_push(fpu_rd_f32(data_seg, (uint16_t)(dst_off + 0x8U)));
L_164A:
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x8U), fpu_pop());
    goto L_16CA;
L_1650:
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x16F0U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x16F0U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x1740U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    src_off = (uint16_t)(acc);
    dst_off = (uint16_t)(mode_arg);
    SET_LO(count, 3U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xBCF4U, 0x173CU)));
    data_seg = (uint16_t)(mem_rd16(0xBCF4U, 0x173EU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(src_off));
    fpu_wait();
    fpu_push(fpu_rd_f64(data_seg, (uint16_t)(dst_off + 0x8U)));
    goto L_164A;
L_1677:
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x16F0U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x16F0U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x1740U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    src_off = (uint16_t)(acc);
    dst_off = (uint16_t)(mode_arg);
    SET_LO(count, 3U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xBCF4U, 0x173CU)));
    data_seg = (uint16_t)(mem_rd16(0xBCF4U, 0x173EU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(src_off));
    fpu_wait();
    fpu_push((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U))));
    goto L_164A;
L_169E:
    dst_off = (uint16_t)(mem_rd16(0xBCF4U, 0x16F0U));
    data_seg = mem_rd16(0xBCF4U, (uint16_t)(0x16F0U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xBCF4U, 0x1740U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    src_off = (uint16_t)(acc);
    dst_off = (uint16_t)(mode_arg);
    SET_LO(count, 3U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xBCF4U, 0x173CU)));
    data_seg = (uint16_t)(mem_rd16(0xBCF4U, 0x173EU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(src_off));
    fpu_wait();
    fpu_push((double)(int16_t)(mem_rd32(data_seg, (uint16_t)(dst_off + 0x8U))));
    goto L_164A;
L_16C5:
    acc = fatal_panic_vector(stack_seg, acc, stack_seg, stack_seg);
L_16CA:
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    acc = fpu_push_double();
    acc = ref_menu_update_touch_field_open(0U);
    (void)base;
    (void)hi_word;
    return acc;
}
