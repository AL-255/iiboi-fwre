/**
 * @file gpib_rs232_parser.c
 * @brief Tektronix 11801 Executive Processor (EXP Bank 0) — GPIB IEEE-488 & RS-232 Command Parser.
 *
 * Idiomatic C99 reconstruction of all GPIB (TMS9914A) and RS-232 (SCN2681) command parser,
 * tokenizer, query formatter, and event reporting routines in ROM 0x9B200..0xAF02F.
 * Complements gpib_rs232_ui.c.
 *
 * Functions reconstructed in this module: 165
 */

#include "bank0_internal.h"

/**
 * @brief Rs-232 configuration: Invoke subsystem helper action
 * @address 9B20:0000 (phys 0x9B200, 36 bytes)
 */
uint16_t rs232_cfg_call_sub_action(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9B20U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x40U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x37U);
    acc = common_rom_f2eb_0549_fn(acc, acc, acc);
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x576U));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x576U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Rs-232 configuration: Invoke subsystem helper action (init)
 * @address 9B20:0024 (phys 0x9B224, 32 bytes)
 */
uint16_t rs232_cfg_call_sub_action_init(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9B20U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x38U);
    acc = common_rom_f2eb_0575_fn(acc, acc);
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x57AU));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x57AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief VRTX Task 14 (prio 80, Bank 0, FPU): RS-232 remote command parser
 * @address 9B20:0044 (phys 0x9B244, 1330 bytes)
 * @strings "rs232 echo:on", "rs232 verbose:on", "DCL"
 */
uint16_t task14_rs232_parser(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9B20U;
    uint16_t extra_seg = 0x9B20U;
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

    mode_val = (uint16_t)(1U);
    acc = common_rom_ecf2_0000_fn(mode_val);
    acc = vrtx_lock();
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x57EU));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x57EU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x582U));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x582U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    byte_val = (uint16_t)(0xFFFFU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&byte_val);
    acc = common_rom_ef35_0000_fn(acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x586U));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x586U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x58AU));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x58AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x58EU));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x58EU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x592U));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x592U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x596U));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x596U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xFFFEU));
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x59AU));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x59AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x59EU));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x59EU + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) == (uint8_t)(0U)) goto L_00D2;
    goto L_0341;
L_00D2:
    acc = vrtx_get_tid();
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x5A2U));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x5A2U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(0x9B20U, 0x5A6U));
    hi_word = (uint16_t)(mem_rd16(0x9B20U, 0x5A8U));
    mask_val = (uint16_t)(acc);
    flag_bits = (uint16_t)(hi_word);
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x498U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x498U) + 2U));
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x5AAU));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x5AAU + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x4U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x498U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x498U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x5AAU));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x5AAU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x5AEU));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x5AEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x5B2U));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x5B2U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x5B6U));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x5B6U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0U));
    src_off = (uint16_t)(0U);
L_0131:
    if ((int16_t)(src_off) >= (int16_t)(0x1AU)) goto L_015D;
    dst_off = (uint16_t)(src_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9B20U, 0x5BAU)));
    data_seg = (uint16_t)(mem_rd16(0x9B20U, 0x5BCU));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xFFFFU));
    dst_off = (uint16_t)(src_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9B20U, 0x5BAU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0xFFFFU));
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_0131;
L_015D:
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x5BEU));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x5BEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    acc = (uint16_t)(0x800U);
    acc = common_rom_f0bb_0034_fn(acc);
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x5C2U));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x5C2U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    next_idx = (uint16_t)(1U);
    SET_LO(delta_val, 0x45U);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x1B5U), (uint8_t)(0U));
    acc = str_len(mem_rd16(0x9B20U, 0x676U), mem_rd16(0x9B20U, 0x678U));
    chk_word = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&bound_val);
    acc = str_copy(acc, stack_seg, mem_rd16(0x9B20U, 0x676U), mem_rd16(0x9B20U, 0x678U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&mode_val);
    acc = gpib_tok_exec_routine(acc, stack_seg);
    SET_LO(delta_val, 0x56U);
    acc = str_len(mem_rd16(0x9B20U, 0x67EU), mem_rd16(0x9B20U, 0x680U));
    chk_word = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&bound_val);
    acc = str_copy(acc, stack_seg, mem_rd16(0x9B20U, 0x67EU), mem_rd16(0x9B20U, 0x680U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&mode_val);
    acc = gpib_tok_exec_routine(acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x5C6U));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x5C6U + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) == (uint8_t)(0x30U)) goto L_0213;
    goto L_030D;
L_0213:
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x5CAU));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x5CAU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x5CEU));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x5CEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x5D2U));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x5D2U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x5D6U));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x5D6U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x5DAU));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x5DAU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x5DEU));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x5DEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x5E2U));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x5E2U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x5E6U));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x5E6U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x5EAU));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x5EAU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x5EEU));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x5EEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x5F2U));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x5F2U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x5F6U));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x5F6U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x200U));
    fpu_wait();
    fpu_push(fpu_rd_f64(0x9B20U, 0x5FEU));
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x5FAU));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x5FAU + 2U));
    fpu_wait();
    fpu_wr_f64(data_seg, dst_off, fpu_pop());
    fpu_wait();
    fpu_push(0.0);
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x606U));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x606U + 2U));
    fpu_wait();
    fpu_wr_f64(data_seg, dst_off, fpu_pop());
    fpu_wait();
    fpu_push(0.0);
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x60AU));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x60AU + 2U));
    fpu_wait();
    fpu_wr_f32(data_seg, dst_off, fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(0x9B20U, 0x612U));
    fpu_wait();
    fpu_set_top(fpu_top() / fpu_rd_f64(0x9B20U, 0x61AU));
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x60EU));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x60EU + 2U));
    fpu_wait();
    fpu_wr_f32(data_seg, dst_off, fpu_pop());
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x622U));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x622U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(2U));
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x626U));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x626U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(7U));
    fpu_wait();
    fpu_push(fpu_rd_f64(0x9B20U, 0x612U));
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x62AU));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x62AU + 2U));
    fpu_wait();
    fpu_wr_f32(data_seg, dst_off, fpu_pop());
    fpu_wait();
    fpu_push(0.0);
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x62EU));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x62EU + 2U));
    fpu_wait();
    fpu_wr_f32(data_seg, dst_off, fpu_pop());
    src_off = (uint16_t)(0U);
L_02E4:
    if ((int16_t)(src_off) >= (int16_t)(8U)) goto L_02FE;
    dst_off = (uint16_t)(src_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9B20U, 0x632U)));
    data_seg = (uint16_t)(mem_rd16(0x9B20U, 0x634U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_02E4;
L_02FE:
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x632U));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x632U + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x10U), (uint16_t)(1U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x8U), (uint16_t)(1U));
L_030D:
    acc = common_rom_f487_0000_fn();
    acc = common_rom_f487_005f_fn();
    acc = gpib_cmd_self_test_bypassed(mode_val);
    acc = vrtx_unlock();
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x636U));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x636U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x63AU));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x63AU + 2U));
    acc = vrtx_qwait(mem_rd16(data_seg, dst_off));
    goto L_03FB;
L_0341:
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x63EU));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x63EU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_0385;
    acc = (uint16_t)(mem_rd16(0x9B20U, 0x672U));
    hi_word = (uint16_t)(mem_rd16(0x9B20U, 0x674U));
    active_id = (uint16_t)(acc);
    retry_cnt = (uint16_t)(hi_word);
    res_code = (uint16_t)(3U);
    field_off = (uint16_t)(0U);
    byte_val = (uint16_t)(0xFFFCU);
    field_seg = (uint16_t)(1U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&byte_val);
    acc = common_rom_ef35_0000_fn(acc, stack_seg);
    goto L_03BD;
L_0385:
    acc = (uint16_t)(mem_rd16(0x9B20U, 0x67AU));
    hi_word = (uint16_t)(mem_rd16(0x9B20U, 0x67CU));
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x642U));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x642U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x59AU));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x59AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(4U));
    acc = common_rom_ef35_0000_fn(mem_rd16(0x9B20U, 0x596U), mem_rd16(0x9B20U, 0x598U));
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x59AU));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x59AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
L_03BD:
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x646U));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x646U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0x191U)) goto L_03E5;
    acc = (uint16_t)(0xAU);
    acc = memcpy_ds(dst_off, mem_rd16(0x9B20U, 0x648U), mem_rd16(0x9B20U, 0x64AU), mem_rd16(0x9B20U, 0x64CU), acc);
L_03E5:
    acc = vrtx_unlock();
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x5DAU));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x5DAU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_03FB;
    acc = common_rom_fad2_0085_fn();
L_03FB:
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x5D6U));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x5D6U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_040D;
    byte_val = (uint16_t)(0xFFFBU);
    goto L_0413;
L_040D:
    byte_val = (uint16_t)(0U);
L_0413:
    acc = (uint16_t)((uint16_t)(uintptr_t)&byte_val);
    acc = common_rom_ef35_0000_fn(acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&mode_val);
    acc = common_rom_ec72_03d1_fn(acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x576U));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x576U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    match_flag = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x57AU));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x57AU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    work_word = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x64EU));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x64EU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    saved_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x9B20U, 0x652U));
    hi_word = (uint16_t)(mem_rd16(0x9B20U, 0x654U));
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    acc = (uint16_t)(mem_rd16(0x9B20U, 0x656U));
    hi_word = (uint16_t)(mem_rd16(0x9B20U, 0x658U));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    acc = (uint16_t)(mem_rd16(0x9B20U, 0x65AU));
    hi_word = (uint16_t)(mem_rd16(0x9B20U, 0x65CU));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xF2U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xF2U) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_04A4;
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x59EU));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x59EU + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    if ((uint8_t)(LO_BYTE(acc)) != (uint8_t)(1U)) goto L_04A4;
    acc = (uint16_t)((uint16_t)(uintptr_t)&mode_val);
    acc = common_rom_ecf2_006f_fn(acc, stack_seg);
L_04A4:
    acc = common_rom_ecf2_0029_fn(mode_val);
    acc = (uint16_t)(0x10U);
    acc = (uint16_t)(0U);
    acc = common_rom_f7d0_0031_fn(acc, acc);
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x65EU));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x65EU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x59EU));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x59EU + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) == (uint8_t)(0U)) goto L_04D6;
    goto L_0562;
L_04D6:
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x662U));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x662U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_04E7;
    acc = vrtx_sleep_80ms();
    goto L_04D6;
L_04E7:
    base = (uint16_t)(mem_rd16(0x9B20U, 0x63EU));
    extra_seg = mem_rd16(0x9B20U, (uint16_t)(0x63EU + 2U));
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x666U));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x666U + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, base));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x66AU));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x66AU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0553;
    item_val = (uint16_t)(0xBU);
    slot_val = (uint16_t)(0U);
    acc = (uint16_t)(mem_rd16(0x9B20U, 0x66EU));
    hi_word = (uint16_t)(mem_rd16(0x9B20U, 0x670U));
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x58AU));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x58AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    acc = (uint16_t)(0xAU);
    acc = memcpy_ds(mem_rd16(0x9B20U, 0x66EU), mem_rd16(0x9B20U, 0x670U), mem_rd16(0x9B20U, 0x646U), mem_rd16(0x9B20U, 0x648U), acc);
    acc = common_rom_e2ac_0000_fn();
    acc = (uint16_t)((uint16_t)(uintptr_t)&mode_val);
    acc = gpib_cmd_copy_text_field(acc, stack_seg);
L_0553:
    dst_off = (uint16_t)(mem_rd16(0x9B20U, 0x63EU));
    data_seg = mem_rd16(0x9B20U, (uint16_t)(0x63EU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0562;
    acc = rs232_rx_process_entry();
L_0562:
    acc = (uint16_t)((uint16_t)(uintptr_t)&mode_val);
    acc = gpib_parse_dispatch_state(acc, stack_seg);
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
    (void)active_id;
    (void)res_code;
    (void)field_off;
    (void)field_seg;
    (void)next_idx;
    (void)chk_word;
    (void)slot_val;
    (void)item_val;
    (void)flag_bits;
    (void)mask_val;
    return acc;
}

/**
 * @brief Gpib/rs-232 tokenizer: Invoke subsystem helper action
 * @address 9B8B:0000 (phys 0x9B8B0, 36 bytes)
 */
uint16_t gpib_tok_call_sub_action(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9B8BU;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x40U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x2AU);
    acc = common_rom_f2eb_0549_fn(acc, acc, acc);
    dst_off = (uint16_t)(mem_rd16(0x9B8BU, 0x30AU));
    data_seg = mem_rd16(0x9B8BU, (uint16_t)(0x30AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Gpib/rs-232 tokenizer: Invoke subsystem helper action (init)
 * @address 9B8B:0024 (phys 0x9B8D4, 32 bytes)
 */
uint16_t gpib_tok_call_sub_action_init(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9B8BU;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x2BU);
    acc = common_rom_f2eb_0575_fn(acc, acc);
    dst_off = (uint16_t)(mem_rd16(0x9B8BU, 0x30EU));
    data_seg = mem_rd16(0x9B8BU, (uint16_t)(0x30EU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief VRTX Task 12 (prio 80, Bank 0, FPU): GPIB remote command parser
 * @address 9B8B:0044 (phys 0x9B8F4, 709 bytes)
 */
uint16_t task12_gpib_parser(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9B8BU;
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
    acc = common_rom_ecf2_0000_fn(field_off);
    acc = vrtx_lock();
    dst_off = (uint16_t)(mem_rd16(0x9B8BU, 0x312U));
    data_seg = mem_rd16(0x9B8BU, (uint16_t)(0x312U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x9B8BU, 0x316U));
    data_seg = mem_rd16(0x9B8BU, (uint16_t)(0x316U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x9B8BU, 0x31AU));
    data_seg = mem_rd16(0x9B8BU, (uint16_t)(0x31AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x9B8BU, 0x31EU));
    data_seg = mem_rd16(0x9B8BU, (uint16_t)(0x31EU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x9B8BU, 0x322U));
    data_seg = mem_rd16(0x9B8BU, (uint16_t)(0x322U + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    retry_cnt = (uint16_t)(0xFFFFU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    acc = common_rom_e673_0123_fn(acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&active_id);
    hi_word = (uint16_t)(stack_seg);
    dst_off = (uint16_t)(mem_rd16(0x9B8BU, 0x326U));
    data_seg = mem_rd16(0x9B8BU, (uint16_t)(0x326U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    acc = (uint16_t)((uint16_t)(uintptr_t)&res_code);
    hi_word = (uint16_t)(stack_seg);
    dst_off = (uint16_t)(mem_rd16(0x9B8BU, 0x32AU));
    data_seg = mem_rd16(0x9B8BU, (uint16_t)(0x32AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(0x9B8BU, 0x32EU));
    data_seg = mem_rd16(0x9B8BU, (uint16_t)(0x32EU + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) == (uint8_t)(0U)) goto L_00D1;
    goto L_0183;
L_00D1:
    acc = vrtx_get_tid();
    dst_off = (uint16_t)(mem_rd16(0x9B8BU, 0x332U));
    data_seg = mem_rd16(0x9B8BU, (uint16_t)(0x332U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(0x9B8BU, 0x336U));
    data_seg = mem_rd16(0x9B8BU, (uint16_t)(0x336U + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x30U)) goto L_0124;
    dst_off = (uint16_t)(mem_rd16(0x9B8BU, 0x33AU));
    data_seg = mem_rd16(0x9B8BU, (uint16_t)(0x33AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x9B8BU, 0x33EU));
    data_seg = mem_rd16(0x9B8BU, (uint16_t)(0x33EU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    src_off = (uint16_t)(0U);
L_00FB:
    if ((int16_t)(src_off) >= (int16_t)(8U)) goto L_0115;
    dst_off = (uint16_t)(src_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9B8BU, 0x342U)));
    data_seg = (uint16_t)(mem_rd16(0x9B8BU, 0x344U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_00FB;
L_0115:
    dst_off = (uint16_t)(mem_rd16(0x9B8BU, 0x342U));
    data_seg = mem_rd16(0x9B8BU, (uint16_t)(0x342U + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x10U), (uint16_t)(1U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x8U), (uint16_t)(1U));
L_0124:
    acc = common_rom_f576_0000_fn();
    acc = common_rom_f576_0046_fn();
    dst_off = (uint16_t)(mem_rd16(0x9B8BU, 0x346U));
    data_seg = mem_rd16(0x9B8BU, (uint16_t)(0x346U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_0170;
    dst_off = (uint16_t)(mem_rd16(0x9B8BU, 0x34EU));
    data_seg = mem_rd16(0x9B8BU, (uint16_t)(0x34EU + 2U));
    acc = common_rom_f78e_030f_fn(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    dst_off = (uint16_t)(mem_rd16(0x9B8BU, 0x34AU));
    data_seg = mem_rd16(0x9B8BU, (uint16_t)(0x34AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(0x9B8BU, 0x356U));
    data_seg = mem_rd16(0x9B8BU, (uint16_t)(0x356U + 2U));
    acc = common_rom_f78e_030f_fn(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    dst_off = (uint16_t)(mem_rd16(0x9B8BU, 0x352U));
    data_seg = mem_rd16(0x9B8BU, (uint16_t)(0x352U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
L_0170:
    acc = gpib_cmd_self_test_bypassed(field_off);
    acc = vrtx_unlock();
    goto L_01CA;
L_0183:
    dst_off = (uint16_t)(mem_rd16(0x9B8BU, 0x35AU));
    data_seg = mem_rd16(0x9B8BU, (uint16_t)(0x35AU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0x191U)) goto L_01AB;
    acc = (uint16_t)(0xAU);
    acc = memcpy_ds(dst_off, mem_rd16(0x9B8BU, 0x35CU), mem_rd16(0x9B8BU, 0x35EU), mem_rd16(0x9B8BU, 0x360U), acc);
L_01AB:
    acc = vrtx_unlock();
    dst_off = (uint16_t)(mem_rd16(0x9B8BU, 0x362U));
    data_seg = mem_rd16(0x9B8BU, (uint16_t)(0x362U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    dst_off = (uint16_t)(mem_rd16(0x9B8BU, 0x366U));
    data_seg = mem_rd16(0x9B8BU, (uint16_t)(0x366U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_01CA;
    acc = common_rom_fad2_0085_fn();
L_01CA:
    dst_off = (uint16_t)(mem_rd16(0x9B8BU, 0x33AU));
    data_seg = mem_rd16(0x9B8BU, (uint16_t)(0x33AU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_01DC;
    retry_cnt = (uint16_t)(0xFFFBU);
    goto L_01E2;
L_01DC:
    retry_cnt = (uint16_t)(0U);
L_01E2:
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    acc = common_rom_e673_0123_fn(acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(0x9B8BU, 0x32EU));
    data_seg = mem_rd16(0x9B8BU, (uint16_t)(0x32EU + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0U)) goto L_0221;
    dst_off = (uint16_t)(mem_rd16(0x9B8BU, 0x36AU));
    data_seg = mem_rd16(0x9B8BU, (uint16_t)(0x36AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
    dst_off = (uint16_t)(mem_rd16(0x9B8BU, 0x36EU));
    data_seg = mem_rd16(0x9B8BU, (uint16_t)(0x36EU + 2U));
    acc = vrtx_qwait(mem_rd16(data_seg, dst_off));
L_0210:
    dst_off = (uint16_t)(mem_rd16(0x9B8BU, 0x372U));
    data_seg = mem_rd16(0x9B8BU, (uint16_t)(0x372U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0221;
    acc = vrtx_sleep_80ms();
    goto L_0210;
L_0221:
    dst_off = (uint16_t)(mem_rd16(0x9B8BU, 0x376U));
    data_seg = mem_rd16(0x9B8BU, (uint16_t)(0x376U + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    acc = (uint16_t)(0x410AU);
    outb(acc, (uint8_t)(acc));
    dst_off = (uint16_t)(mem_rd16(0x9B8BU, 0x33EU));
    data_seg = mem_rd16(0x9B8BU, (uint16_t)(0x33EU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0251;
    dst_off = (uint16_t)(mem_rd16(0x9B8BU, 0x35AU));
    data_seg = mem_rd16(0x9B8BU, (uint16_t)(0x35AU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0x190U)) goto L_0251;
    acc = (uint16_t)(0x98U);
    goto L_0254;
L_0251:
    acc = (uint16_t)(0x18U);
L_0254:
    acc = (uint16_t)(0x4106U);
    outb(acc, (uint8_t)(acc));
    acc = common_rom_f576_01dc_fn();
    acc = (uint16_t)((uint16_t)(uintptr_t)&field_off);
    acc = common_rom_ec72_03d1_fn(acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(0x9B8BU, 0x30AU));
    data_seg = mem_rd16(0x9B8BU, (uint16_t)(0x30AU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    match_flag = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0x9B8BU, 0x30EU));
    data_seg = mem_rd16(0x9B8BU, (uint16_t)(0x30EU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    work_word = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0x9B8BU, 0x37AU));
    data_seg = mem_rd16(0x9B8BU, (uint16_t)(0x37AU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    saved_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x9B8BU, 0x37EU));
    hi_word = (uint16_t)(mem_rd16(0x9B8BU, 0x380U));
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    acc = (uint16_t)(mem_rd16(0x9B8BU, 0x382U));
    hi_word = (uint16_t)(mem_rd16(0x9B8BU, 0x384U));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    acc = (uint16_t)(mem_rd16(0x9B8BU, 0x386U));
    hi_word = (uint16_t)(mem_rd16(0x9B8BU, 0x388U));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xF2U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xF2U) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_02E9;
    dst_off = (uint16_t)(mem_rd16(0x9B8BU, 0x32EU));
    data_seg = mem_rd16(0x9B8BU, (uint16_t)(0x32EU + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    if ((uint8_t)(LO_BYTE(acc)) != (uint8_t)(1U)) goto L_02E9;
    acc = (uint16_t)((uint16_t)(uintptr_t)&field_off);
    acc = common_rom_ecf2_006f_fn(acc, stack_seg);
L_02E9:
    acc = common_rom_ecf2_0029_fn(field_off);
    acc = (uint16_t)((uint16_t)(uintptr_t)&field_off);
    acc = gpib_parse_dispatch_state(acc, stack_seg);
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
 * @brief Gpib/rs-232 tokenizer: Execute extended subsystem routine
 * @address 9BC4:0000 (phys 0x9BC40, 1056 bytes)
 */
uint16_t gpib_tok_exec_routine(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9BC4U;
    uint16_t extra_seg = 0x9BC4U;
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

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x256U)));
    /* cwde  */
    state_val = (uint16_t)(acc);
    if ((uint16_t)(state_val) == (uint16_t)(0x20U)) goto L_0060;
    if ((uint16_t)(state_val) == (uint16_t)(0x2CU)) goto L_0060;
    if ((uint16_t)(state_val) == (uint16_t)(0xDU)) goto L_0060;
    if ((uint16_t)(state_val) == (uint16_t)(0x3AU)) goto L_0060;
    if ((uint16_t)(state_val) == (uint16_t)(0xAU)) goto L_0060;
    if ((uint16_t)(state_val) == (uint16_t)(0x3BU)) goto L_0060;
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x254U))) == (uint16_t)(0U)) goto L_0060;
    if (((mem_rd8(data_seg, (uint16_t)(dst_off + 0x2DEU))) & (0x80U)) != 0U) goto L_0060;
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    SET_LO(acc, mem_rd8(extra_seg, (uint16_t)(base + 0x2DEU)));
    /* cwde  */
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9BC4U, 0xB58U)));
    data_seg = (uint16_t)(mem_rd16(0x9BC4U, 0xB5AU));
    if (((mem_rd8(data_seg, dst_off)) & (3U)) != 0U) goto L_0078;
L_0060:
    acc = (uint16_t)(0x10BU);
    acc = gpib_evt_process_entry(mode_arg, flags_arg, acc);
    acc = (uint16_t)(0x10BU);
    goto L_041A;
L_0078:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x35EU)));
    active_id = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x254U)));
    retry_cnt = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x35EU)));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    dst_off = (uint16_t)(mem_rd16(0x9BC4U, 0xB5CU));
    data_seg = mem_rd16(0x9BC4U, (uint16_t)(0xB5CU + 2U));
    acc = common_ui_clear_field(mem_rd16(data_seg, dst_off), acc);
    byte_val = (uint16_t)(acc);
    field_seg = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x254U)));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    dst_off = (uint16_t)(mem_rd16(0x9BC4U, 0xB5CU));
    data_seg = mem_rd16(0x9BC4U, (uint16_t)(0xB5CU + 2U));
    acc = common_ui_clear_field(mem_rd16(data_seg, dst_off), acc);
    field_off = (uint16_t)(acc);
    res_code = (uint16_t)(hi_word);
    acc = (uint16_t)(byte_val);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(field_seg));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_00D1;
    acc = (uint16_t)(field_off);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(hi_word));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_00F6;
L_00D1:
    acc = (uint16_t)((uint16_t)(uintptr_t)&byte_val);
    acc = gpib_free_cmd_pair(acc, stack_seg);
    acc = (uint16_t)(0xFFU);
    acc = gpib_evt_process_entry(mode_arg, flags_arg, acc);
    acc = (uint16_t)(0xFFU);
    goto L_041A;
L_00F6:
    src_off = (uint16_t)(0U);
L_00F8:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((int16_t)(src_off) >= (int16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x35EU)))) goto L_012E;
    dst_off = (uint16_t)(src_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mode_arg));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x2DEU)));
    /* cwde  */
    cur_val = (uint16_t)(acc);
    if ((int16_t)(cur_val) < (int16_t)(0x61U)) goto L_011E;
    if ((int16_t)(cur_val) > (int16_t)(0x7AU)) goto L_011E;
    cur_val = (uint16_t)((uint16_t)(cur_val) - (uint16_t)(0x20U));
L_011E:
    dst_off = (uint16_t)(src_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(byte_val));
    data_seg = (uint16_t)(field_seg);
    acc = (uint16_t)(cur_val);
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_00F8;
L_012E:
    dst_off = (uint16_t)(src_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(byte_val));
    data_seg = (uint16_t)(field_seg);
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    src_off = (uint16_t)(0U);
L_013B:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(src_off) >= (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x254U)))) goto L_015E;
    dst_off = (uint16_t)(src_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(field_off));
    data_seg = (uint16_t)(res_code);
    base = (uint16_t)(src_off);
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(mode_arg));
    extra_seg = (uint16_t)(flags_arg);
    SET_LO(acc, mem_rd8(extra_seg, (uint16_t)(base + 0x256U)));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_013B;
L_015E:
    dst_off = (uint16_t)(src_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(field_off));
    data_seg = (uint16_t)(res_code);
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    base = (uint16_t)(mem_rd16(0x9BC4U, 0xB64U));
    extra_seg = mem_rd16(0x9BC4U, (uint16_t)(0xB64U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x9BC4U, 0xB60U));
    data_seg = mem_rd16(0x9BC4U, (uint16_t)(0xB60U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mem_rd16(extra_seg, base)));
    if ((int16_t)(acc) < (int16_t)(1U)) goto L_0180;
    goto L_021E;
L_0180:
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xAU));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9BC4U, 0xB68U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(mem_rd16(0x9BC4U, 0xB5CU));
    data_seg = mem_rd16(0x9BC4U, (uint16_t)(0xB5CU + 2U));
    acc = common_ui_clear_field(mem_rd16(data_seg, dst_off), acc);
    delta_val = (uint16_t)(acc);
    next_idx = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(hi_word));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_01A7;
    goto L_00D1;
L_01A7:
    acc = vrtx_lock();
    src_off = (uint16_t)(0U);
L_01AE:
    dst_off = (uint16_t)(mem_rd16(0x9BC4U, 0xB64U));
    data_seg = mem_rd16(0x9BC4U, (uint16_t)(0xB64U + 2U));
    if ((int16_t)(src_off) >= (int16_t)(mem_rd16(data_seg, dst_off))) goto L_01E8;
    acc = (uint16_t)(0xCU);
    dst_off = (uint16_t)(mem_rd16(0x9BC4U, 0xB6AU));
    data_seg = mem_rd16(0x9BC4U, (uint16_t)(0xB6AU + 2U));
    acc = (uint16_t)(src_off);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9BC4U, 0xB68U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(data_seg, dst_off)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    acc = (uint16_t)(src_off);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9BC4U, 0xB68U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(delta_val));
    hi_word = (uint16_t)(next_idx);
    acc = memcpy_ds(acc, hi_word, acc, hi_word, acc);
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_01AE;
L_01E8:
    dst_off = (uint16_t)(mem_rd16(0x9BC4U, 0xB6AU));
    data_seg = mem_rd16(0x9BC4U, (uint16_t)(0xB6AU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U))));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0201;
    acc = common_ui_draw_field(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
L_0201:
    acc = (uint16_t)(delta_val);
    hi_word = (uint16_t)(next_idx);
    dst_off = (uint16_t)(mem_rd16(0x9BC4U, 0xB6AU));
    data_seg = mem_rd16(0x9BC4U, (uint16_t)(0xB6AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(0x9BC4U, 0xB60U));
    data_seg = mem_rd16(0x9BC4U, (uint16_t)(0xB60U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + (uint16_t)(0xAU)));
    acc = vrtx_unlock();
L_021E:
    acc = vrtx_lock();
    dst_off = (uint16_t)(mem_rd16(0x9BC4U, 0xB64U));
    data_seg = mem_rd16(0x9BC4U, (uint16_t)(0xB64U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0259;
    acc = (uint16_t)(0xCU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&byte_val);
    dst_off = (uint16_t)(mem_rd16(0x9BC4U, 0xB6AU));
    data_seg = mem_rd16(0x9BC4U, (uint16_t)(0xB6AU + 2U));
    acc = memcpy_ds(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), acc, stack_seg, acc);
    dst_off = (uint16_t)(mem_rd16(0x9BC4U, 0xB64U));
    data_seg = mem_rd16(0x9BC4U, (uint16_t)(0xB64U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    tmp_word = (uint16_t)(0xFFFFU);
    goto L_0408;
L_0259:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x28U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x28U) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) - (uint16_t)(0x41U));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9BC4U, 0xB6EU)));
    data_seg = (uint16_t)(mem_rd16(0x9BC4U, 0xB70U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) goto L_0295;
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x28U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x28U) + 2U));
    SET_LO(acc, mem_rd8(extra_seg, base));
    /* cwde  */
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) - (uint16_t)(0x41U));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9BC4U, 0xB6EU)));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    entry_seg = (uint16_t)(acc);
    goto L_029A;
L_0295:
    entry_seg = (uint16_t)(0U);
L_029A:
    loop_idx = (uint16_t)(0U);
    src_off = (uint16_t)(entry_seg);
L_02A2:
    dst_off = (uint16_t)(mem_rd16(0x9BC4U, 0xB64U));
    data_seg = mem_rd16(0x9BC4U, (uint16_t)(0xB64U + 2U));
    if ((int16_t)(src_off) < (int16_t)(mem_rd16(data_seg, dst_off))) goto L_02AE;
    goto L_03D0;
L_02AE:
    dst_off = (uint16_t)(mem_rd16(0x9BC4U, 0xB6AU));
    data_seg = mem_rd16(0x9BC4U, (uint16_t)(0xB6AU + 2U));
    acc = (uint16_t)(src_off);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9BC4U, 0xB68U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(data_seg, dst_off)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    match_flag = (uint16_t)(acc);
    work_word = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x1CU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x1CU) + 2U));
    acc = common_rom_f98b_0050_fn(byte_val, field_seg, mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    tmp_word = (uint16_t)(acc);
    if ((uint16_t)(tmp_word) != (uint16_t)(0U)) goto L_0328;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x1CU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x1CU) + 2U));
    acc = common_ui_draw_field(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x1CU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x1CU) + 2U));
    acc = common_ui_draw_field(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    acc = (uint16_t)(0xCU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&byte_val);
    acc = memcpy_ds(match_flag, work_word, acc, stack_seg, acc);
    loop_idx = (uint16_t)(1U);
    goto L_03D0;
L_0324:
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_02A2;
L_0328:
    if ((int16_t)(tmp_word) >= (int16_t)(0U)) goto L_0324;
    entry_off = (uint16_t)(src_off);
L_0331:
    dst_off = (uint16_t)(mem_rd16(0x9BC4U, 0xB64U));
    data_seg = mem_rd16(0x9BC4U, (uint16_t)(0xB64U + 2U));
    acc = (uint16_t)(entry_off);
    if ((int16_t)(acc) >= (int16_t)(mem_rd16(data_seg, dst_off))) goto L_0399;
    dst_off = (uint16_t)(mem_rd16(0x9BC4U, 0xB6AU));
    data_seg = mem_rd16(0x9BC4U, (uint16_t)(0xB6AU + 2U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9BC4U, 0xB68U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(data_seg, dst_off)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    match_flag = (uint16_t)(acc);
    work_word = (uint16_t)(hi_word);
    acc = (uint16_t)(0xCU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = memcpy_ds(acc, stack_seg, match_flag, hi_word, acc);
    acc = (uint16_t)(0xCU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&byte_val);
    acc = memcpy_ds(match_flag, work_word, acc, stack_seg, acc);
    acc = (uint16_t)(0xCU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&byte_val);
    acc = memcpy_ds(acc, stack_seg, acc, stack_seg, acc);
    entry_off = (uint16_t)((uint16_t)(entry_off) + 1U);
    goto L_0331;
L_0399:
    acc = (uint16_t)(0xCU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&byte_val);
    base = (uint16_t)(mem_rd16(0x9BC4U, 0xB6AU));
    extra_seg = mem_rd16(0x9BC4U, (uint16_t)(0xB6AU + 2U));
    dst_off = (uint16_t)(mem_rd16(0x9BC4U, 0xB64U));
    data_seg = mem_rd16(0x9BC4U, (uint16_t)(0xB64U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9BC4U, 0xB68U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, base)));
    hi_word = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x2U)));
    acc = memcpy_ds(acc, hi_word, acc, stack_seg, acc);
    loop_idx = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(0x9BC4U, 0xB64U));
    data_seg = mem_rd16(0x9BC4U, (uint16_t)(0xB64U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
L_03D0:
    if ((uint16_t)(loop_idx) != (uint16_t)(0U)) goto L_0408;
    acc = (uint16_t)(0xCU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&byte_val);
    base = (uint16_t)(mem_rd16(0x9BC4U, 0xB6AU));
    extra_seg = mem_rd16(0x9BC4U, (uint16_t)(0xB6AU + 2U));
    dst_off = (uint16_t)(mem_rd16(0x9BC4U, 0xB64U));
    data_seg = mem_rd16(0x9BC4U, (uint16_t)(0xB64U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9BC4U, 0xB68U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, base)));
    hi_word = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x2U)));
    acc = memcpy_ds(acc, hi_word, acc, stack_seg, acc);
    dst_off = (uint16_t)(mem_rd16(0x9BC4U, 0xB64U));
    data_seg = mem_rd16(0x9BC4U, (uint16_t)(0xB64U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
L_0408:
    if ((uint16_t)(tmp_word) == (uint16_t)(0U)) goto L_0413;
    acc = gpib_build_alpha_index();
L_0413:
    acc = vrtx_unlock();
    acc = (uint16_t)(0U);
L_041A:
    (void)retry_cnt;
    (void)active_id;
    return acc;
}

/**
 * @brief Gpib/rs-232 tokenizer: Execute extended subsystem routine (init)
 * @address 9BC4:0459 (phys 0x9C099, 850 bytes)
 */
uint16_t gpib_tok_exec_routine_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9BC4U;
    uint16_t extra_seg = 0x9BC4U;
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

    if ((int16_t)(idx_arg) < (int16_t)(0x61U)) goto L_0472;
    if ((int16_t)(idx_arg) > (int16_t)(0x7AU)) goto L_0472;
    idx_arg = (uint16_t)((uint16_t)(idx_arg) - (uint16_t)(0x20U));
L_0472:
    dst_off = (uint16_t)(idx_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) - (uint16_t)(0x41U));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9BC4U, 0xB6EU)));
    data_seg = (uint16_t)(mem_rd16(0x9BC4U, 0xB70U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    src_off = (uint16_t)(acc);
    if ((uint16_t)(acc) != (uint16_t)(0xFFFFU)) goto L_0492;
    goto L_07A3;
L_0492:
    dst_off = (uint16_t)(idx_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) - (uint16_t)(0x41U));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9BC4U, 0xB6EU)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    entry_seg = (uint16_t)(acc);
    acc = (uint16_t)(idx_arg);
    loop_idx = (uint16_t)(acc);
    saved_val = (uint16_t)(0U);
    work_word = (uint16_t)(1U);
    acc = rs232_rx_exec_routine(mode_arg, flags_arg);
    cur_val = (uint16_t)(acc);
    if ((int16_t)(cur_val) < (int16_t)(0x61U)) goto L_04DC;
    if ((int16_t)(cur_val) > (int16_t)(0x7AU)) goto L_04DC;
    cur_val = (uint16_t)((uint16_t)(cur_val) - (uint16_t)(0x20U));
L_04DC:
    acc = (uint16_t)(cur_val);
    tmp_word = (uint16_t)(acc);
    retry_cnt = (uint16_t)(0U);
    match_flag = (uint16_t)(2U);
    dst_off = (uint16_t)(mem_rd16(0x9BC4U, 0xB6AU));
    data_seg = mem_rd16(0x9BC4U, (uint16_t)(0xB6AU + 2U));
    acc = (uint16_t)(src_off);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9BC4U, 0xB68U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(data_seg, dst_off)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    res_code = (uint16_t)(acc);
    active_id = (uint16_t)(hi_word);
L_0508:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x114U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x114U) + 2U));
    acc = (uint16_t)(work_word);
    if ((int16_t)(acc) >= (int16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)))) goto L_0568;
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x114U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x114U) + 2U));
    dst_off = (uint16_t)(work_word);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(extra_seg, base)));
    data_seg = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x2U)));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    if ((uint16_t)(acc) != (uint16_t)(cur_val)) goto L_0568;
    acc = rs232_rx_exec_routine(mode_arg, flags_arg);
    cur_val = (uint16_t)(acc);
    if ((int16_t)(cur_val) < (int16_t)(0x61U)) goto L_054D;
    if ((int16_t)(cur_val) > (int16_t)(0x7AU)) goto L_054D;
    cur_val = (uint16_t)((uint16_t)(cur_val) - (uint16_t)(0x20U));
L_054D:
    dst_off = (uint16_t)(match_flag);
    match_flag = (uint16_t)((uint16_t)(match_flag) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(frame_bp));
    data_seg = (uint16_t)(stack_seg);
    acc = (uint16_t)(cur_val);
    mem_wr16(data_seg, (uint16_t)(dst_off - 0x104U), (uint16_t)(acc));
    work_word = (uint16_t)((uint16_t)(work_word) + 1U);
    goto L_0508;
L_0568:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x114U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x114U) + 2U));
    acc = (uint16_t)(work_word);
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)))) goto L_0578;
    goto L_062C;
L_0578:
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    next_idx = (uint16_t)(acc);
    byte_val = (uint16_t)(hi_word);
    base = (uint16_t)(res_code);
    dst_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + 0x8U)));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(acc));
    data_seg = (uint16_t)(byte_val);
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off - 0x1U)));
    /* cwde  */
    state_val = (uint16_t)(acc);
    if (((cur_val) & (0xFF80U)) != 0U) goto L_060D;
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9BC4U, 0xB58U)));
    data_seg = (uint16_t)(mem_rd16(0x9BC4U, 0xB5AU));
    if (((mem_rd8(data_seg, dst_off)) & (8U)) != 0U) goto L_05D3;
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9BC4U, 0xB58U)));
    if (((mem_rd8(data_seg, dst_off)) & (3U)) != 0U) goto L_05D3;
    if ((uint16_t)(cur_val) == (uint16_t)(0x5FU)) goto L_05D3;
    if ((uint16_t)(cur_val) == (uint16_t)(0x2FU)) goto L_05D3;
    if ((uint16_t)(cur_val) != (uint16_t)(0x2EU)) goto L_060D;
L_05D3:
    if (((state_val) & (0xFF80U)) != 0U) goto L_060D;
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9BC4U, 0xB58U)));
    data_seg = (uint16_t)(mem_rd16(0x9BC4U, 0xB5AU));
    if (((mem_rd8(data_seg, dst_off)) & (8U)) != 0U) goto L_062C;
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9BC4U, 0xB58U)));
    if (((mem_rd8(data_seg, dst_off)) & (3U)) != 0U) goto L_062C;
    if ((uint16_t)(state_val) == (uint16_t)(0x5FU)) goto L_062C;
    if ((uint16_t)(state_val) == (uint16_t)(0x2FU)) goto L_062C;
    if ((uint16_t)(state_val) == (uint16_t)(0x2EU)) goto L_062C;
L_060D:
    acc = (uint16_t)(match_flag);
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    retry_cnt = (uint16_t)(acc);
    saved_val = (uint16_t)(1U);
    acc = (uint16_t)(res_code);
    hi_word = (uint16_t)(active_id);
    field_seg = (uint16_t)(acc);
    field_off = (uint16_t)(hi_word);
L_062C:
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    acc = (uint16_t)(src_off);
    if ((int16_t)(acc) > (int16_t)(entry_seg)) goto L_065D;
    dst_off = (uint16_t)(mem_rd16(0x9BC4U, 0xB6AU));
    data_seg = mem_rd16(0x9BC4U, (uint16_t)(0xB6AU + 2U));
    acc = (uint16_t)(src_off);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9BC4U, 0xB68U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(data_seg, dst_off)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    res_code = (uint16_t)(acc);
    active_id = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x114U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x114U) + 2U));
    acc = (uint16_t)(work_word);
    if ((int16_t)(acc) < (int16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)))) goto L_0668;
    goto L_06B9;
L_065D:
    if ((int16_t)(src_off) > (int16_t)(entry_seg)) goto L_0666;
    goto L_0508;
L_0666:
    goto L_06B9;
L_0668:
    if ((int16_t)(work_word) <= (int16_t)(1U)) goto L_065D;
    entry_off = (uint16_t)(1U);
L_0675:
    acc = (uint16_t)(entry_off);
    if ((int16_t)(acc) >= (int16_t)(work_word)) goto L_06AF;
    dst_off = (uint16_t)(entry_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(frame_bp));
    data_seg = (uint16_t)(stack_seg);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off - 0x104U)));
    byte_val = (uint16_t)(acc);
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x114U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x114U) + 2U));
    dst_off = (uint16_t)(entry_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(extra_seg, base)));
    data_seg = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x2U)));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    if ((uint16_t)(acc) != (uint16_t)(byte_val)) goto L_06AF;
    entry_off = (uint16_t)((uint16_t)(entry_off) + 1U);
    goto L_0675;
L_06AF:
    acc = (uint16_t)(entry_off);
    if ((uint16_t)(acc) == (uint16_t)(work_word)) goto L_065D;
L_06B9:
    if ((uint16_t)(saved_val) != (uint16_t)(0U)) goto L_06C3;
    goto L_0756;
L_06C3:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U))) - 1U));
    base = (uint16_t)(mode_arg);
    dst_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + 0x16U)));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(base));
    acc = (uint16_t)(cur_val);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(acc));
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x118U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x118U) + 2U));
    dst_off = (uint16_t)(mode_arg);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U)));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0x1EU));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0xAU))));
    if ((int16_t)(acc) >= (int16_t)(0U)) goto L_06F2;
L_06EC:
    acc = (uint16_t)(0x10AU);
    goto L_07A5;
L_06F2:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x14U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U))) + 1U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U)));
    if ((int16_t)(acc) <= (int16_t)(0x32U)) goto L_0706;
    acc = (uint16_t)(0x10CU);
    goto L_07A5;
L_0706:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x118U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x118U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    entry_off = (uint16_t)(acc);
L_0712:
    if ((int16_t)(entry_off) < (int16_t)(0U)) goto L_0751;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U))) - 1U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U)));
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(dst_off));
    hi_word = (uint16_t)(flags_arg);
    next_idx = (uint16_t)(acc);
    byte_val = (uint16_t)(hi_word);
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x118U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x118U) + 2U));
    dst_off = (uint16_t)(entry_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x4U))));
    data_seg = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x6U)));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x11CU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x11CU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(acc));
    entry_off = (uint16_t)((uint16_t)(entry_off) - 1U);
    goto L_0712;
L_0751:
    acc = (uint16_t)(1U);
    goto L_07A5;
L_0756:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U)));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0x1EU));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(match_flag));
    if ((int16_t)(acc) < (int16_t)(0U)) goto L_06EC;
    acc = (uint16_t)(match_flag);
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    entry_off = (uint16_t)(acc);
L_076E:
    if ((int16_t)(entry_off) <= (int16_t)(0U)) goto L_07A3;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U))) - 1U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U)));
    byte_val = (uint16_t)(acc);
    dst_off = (uint16_t)(byte_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mode_arg));
    base = (uint16_t)(entry_off);
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(frame_bp));
    extra_seg = (uint16_t)(stack_seg);
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base - 0x104U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(acc));
    entry_off = (uint16_t)((uint16_t)(entry_off) - 1U);
    goto L_076E;
L_07A3:
    acc = (uint16_t)(0U);
L_07A5:
    (void)tmp_word;
    (void)loop_idx;
    (void)retry_cnt;
    (void)field_off;
    (void)field_seg;
    (void)next_idx;
    return acc;
}

/**
 * @brief Gpib/rs-232 tokenizer: Execute extended subsystem routine (reset)
 * @address 9BC4:0A89 (phys 0x9C6C9, 207 bytes)
 */
uint16_t gpib_tok_exec_routine_reset(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9BC4U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    acc = vrtx_lock();
    dst_off = (uint16_t)(mem_rd16(0x9BC4U, 0xB6AU));
    data_seg = mem_rd16(0x9BC4U, (uint16_t)(0xB6AU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x9BC4U, 0xB60U));
    data_seg = mem_rd16(0x9BC4U, (uint16_t)(0xB60U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0x9BC4U, 0xB64U));
    data_seg = mem_rd16(0x9BC4U, (uint16_t)(0xB64U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    cur_val = (uint16_t)(acc);
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    src_off = (uint16_t)(0U);
L_0AC8:
    if ((int16_t)(src_off) >= (int16_t)(0x1AU)) goto L_0AF4;
    dst_off = (uint16_t)(src_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9BC4U, 0xB6EU)));
    data_seg = (uint16_t)(mem_rd16(0x9BC4U, 0xB70U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xFFFFU));
    dst_off = (uint16_t)(src_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9BC4U, 0xB6EU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0xFFFFU));
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_0AC8;
L_0AF4:
    acc = vrtx_unlock();
    src_off = (uint16_t)(0U);
L_0AFB:
    if ((int16_t)(src_off) >= (int16_t)(cur_val)) goto L_0B3C;
    acc = (uint16_t)(src_off);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9BC4U, 0xB68U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(tmp_word));
    data_seg = (uint16_t)(state_val);
    acc = common_ui_draw_field(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    acc = (uint16_t)(src_off);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9BC4U, 0xB68U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(tmp_word));
    data_seg = (uint16_t)(state_val);
    acc = common_ui_draw_field(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_0AFB;
L_0B3C:
    acc = (uint16_t)(tmp_word);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(state_val));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0B52;
    acc = common_ui_draw_field(tmp_word, state_val);
L_0B52:
    return acc;
}

/**
 * @brief Gpib command parser: Dispatch operation via switch jump table
 * @address 9C7C:0000 (phys 0x9C7C0, 1161 bytes)
 */
uint16_t gpib_parse_dispatch_state(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9C7CU;
    uint16_t extra_seg = 0x9C7CU;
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

    acc = (uint16_t)((uint16_t)(uintptr_t)&byte_val);
    hi_word = (uint16_t)(stack_seg);
    item_val = (uint16_t)(acc);
    slot_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)(0x11EU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x10U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x398U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x396U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x39AU), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x39CU), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3A0U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x12U), (uint16_t)(1U));
L_0048:
    acc = (uint16_t)(mem_rd16(0x9C7CU, 0x532U));
    hi_word = (uint16_t)(mem_rd16(0x9C7CU, 0x534U));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x8U), (uint16_t)(1U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x14U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xAU), (uint16_t)(0U));
    acc = gpib_parse_dispatch_state_init(dst_off, flags_arg, acc, hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x8U), (uint16_t)(0U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0095;
    dst_off = (uint16_t)(mem_rd16(0x9C7CU, 0x536U));
    data_seg = mem_rd16(0x9C7CU, (uint16_t)(0x536U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
L_0095:
    acc = (uint16_t)((uint16_t)(uintptr_t)&next_idx);
    hi_word = (uint16_t)(stack_seg);
    byte_val = (uint16_t)(acc);
    field_seg = (uint16_t)(hi_word);
    base = (uint16_t)(mem_rd16(0x9C7CU, 0x53AU));
    extra_seg = mem_rd16(0x9C7CU, (uint16_t)(0x53AU + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x1EU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x1EU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x2U)));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    byte_val = (uint16_t)((uint16_t)(byte_val) + (uint16_t)(2U));
    dst_off = (uint16_t)(byte_val);
    acc = (uint16_t)(mem_rd16(extra_seg, base));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    saved_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    match_flag = (uint16_t)(acc);
L_00C9:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x1EU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x1EU) + 2U));
    byte_val = (uint16_t)((uint16_t)(byte_val) - (uint16_t)(2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    chk_word = (uint16_t)(acc);
    if ((int16_t)(acc) > (int16_t)(match_flag)) goto L_00DD;
    goto L_0263;
L_00DD:
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(match_flag));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    src_off = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x12U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U)));
    flag_bits = (uint16_t)(acc);
    mode_val = (uint16_t)(hi_word);
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    dst_off = (uint16_t)(src_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0xEU))));
    data_seg = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x10U)));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(flag_bits));
    bound_val = (uint16_t)(acc);
    delta_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(src_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0xEU))));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    entry_off = (uint16_t)(acc);
    tmp_word = (uint16_t)(0U);
    if ((int16_t)(entry_off) > (int16_t)(8U)) goto L_0130;
    goto L_01BA;
L_0130:
    retry_cnt = (uint16_t)(0U);
L_0135:
    work_word = (uint16_t)(acc);
L_0138:
    acc = (uint16_t)(retry_cnt);
    if ((int16_t)(acc) <= (int16_t)(work_word)) goto L_0143;
    goto L_01EC;
L_0143:
    acc = (uint16_t)(work_word);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(retry_cnt));
    acc = (uint16_t)((int16_t)(acc) >> ((1U) & 0x1FU));
    active_id = (uint16_t)(acc);
    base = (uint16_t)(active_id);
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(bound_val));
    extra_seg = (uint16_t)(delta_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(extra_seg, base))) goto L_0192;
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    dst_off = (uint16_t)(active_id);
L_016C:
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(bound_val));
    data_seg = (uint16_t)(delta_val);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0xAU))));
    hi_word = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0xCU)));
    field_off = (uint16_t)(acc);
    res_code = (uint16_t)(hi_word);
    tmp_word = (uint16_t)(1U);
    goto L_01EC;
L_0192:
    base = (uint16_t)(active_id);
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(bound_val));
    extra_seg = (uint16_t)(delta_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    if ((int16_t)(acc) >= (int16_t)(mem_rd16(extra_seg, base))) goto L_01B0;
    acc = (uint16_t)(active_id);
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    goto L_0135;
L_01B0:
    acc = (uint16_t)(active_id);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    retry_cnt = (uint16_t)(acc);
    goto L_0138;
L_01BA:
    loop_idx = (uint16_t)(0U);
L_01BF:
    acc = (uint16_t)(loop_idx);
    if ((int16_t)(acc) >= (int16_t)(entry_off)) goto L_01EC;
    base = (uint16_t)(loop_idx);
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(bound_val));
    extra_seg = (uint16_t)(delta_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(extra_seg, base))) goto L_01E7;
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    dst_off = (uint16_t)(loop_idx);
    goto L_016C;
L_01E7:
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + 1U);
    goto L_01BF;
L_01EC:
    if ((uint16_t)(tmp_word) == (uint16_t)(0U)) goto L_024A;
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x1AU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x1AU) + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, base));
    data_seg = mem_rd16(extra_seg, (uint16_t)(base + 2U));
    src_off = (uint16_t)(mem_rd16(data_seg, dst_off));
L_01FA:
    if ((int16_t)(src_off) <= (int16_t)(0U)) goto L_0231;
    acc = (uint16_t)(byte_val);
    hi_word = (uint16_t)(field_seg);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    if ((uint16_t)(acc) >= (uint16_t)(item_val)) goto L_023F;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x1AU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x1AU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    flag_bits = (uint16_t)(acc);
    mode_val = (uint16_t)(hi_word);
    byte_val = (uint16_t)((uint16_t)(byte_val) + (uint16_t)(2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x1EU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x1EU) + 2U));
    base = (uint16_t)(src_off);
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(acc));
    extra_seg = (uint16_t)(mode_val);
    acc = (uint16_t)(mem_rd16(extra_seg, base));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    src_off = (uint16_t)((uint16_t)(src_off) - 1U);
    goto L_01FA;
L_0231:
    acc = (uint16_t)(chk_word);
    if ((uint16_t)(acc) == (uint16_t)(saved_val)) goto L_023C;
    goto L_00C9;
L_023C:
    goto L_044D;
L_023F:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0xA0U));
    goto L_0441;
L_024A:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    if ((uint16_t)(acc) == (uint16_t)(0xCU)) goto L_025A;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0x9DU));
L_025A:
    goto L_0445;
L_0263:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(chk_word);
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)))) goto L_0271;
    goto L_0326;
L_0271:
    if ((uint16_t)(acc) != (uint16_t)(saved_val)) goto L_0279;
    goto L_030E;
L_0279:
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    if ((uint16_t)(acc) > (uint16_t)(7U)) goto L_02F7;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 1U: goto L_02F7;
        case 2U: goto L_02E9;
        case 3U: goto L_02E9;
        case 4U: goto L_02E9;
        case 5U: goto L_02E9;
        case 6U: goto L_02E9;
        case 7U: goto L_02E9;
        default: break;
    }
    acc = rom_far_call(0xE902U, 0xF702U, mode_arg, flags_arg);
    SET_HI(count, (uint8_t)(HI_BYTE(count)) + (uint8_t)(LO_BYTE(count)));
    SET_HI(count, (uint8_t)(HI_BYTE(count)) + (uint8_t)(LO_BYTE(count)));
    SET_HI(count, (uint8_t)(HI_BYTE(count)) + (uint8_t)(LO_BYTE(count)));
    SET_HI(count, (uint8_t)(HI_BYTE(count)) + (uint8_t)(LO_BYTE(count)));
    SET_HI(count, (uint8_t)(HI_BYTE(count)) + (uint8_t)(LO_BYTE(count)));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(HI_BYTE(count)));
    if ((int8_t)(LO_BYTE(acc)) <= (int8_t)(0U)) return acc;
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_02C2;
    dst_off = (uint16_t)(mem_rd16(0x9C7CU, 0x53EU));
    data_seg = mem_rd16(0x9C7CU, (uint16_t)(0x53EU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_02B9;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0xA4U));
    goto L_0441;
L_02B9:
    dst_off = (uint16_t)(mem_rd16(0x9C7CU, 0x542U));
    data_seg = mem_rd16(0x9C7CU, (uint16_t)(0x542U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
L_02C2:
    acc = common_rom_ead2_0000_fn(mode_arg, flags_arg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(1U)) goto L_02DD;
    goto L_044D;
L_02DD:
    dst_off = (uint16_t)(mem_rd16(0x9C7CU, 0x542U));
    data_seg = mem_rd16(0x9C7CU, (uint16_t)(0x542U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    goto L_044D;
L_02E9:
    acc = gpib_evt_dispatch_state(mode_arg, flags_arg);
L_02F7:
    acc = gpib_parse_dispatch_state_init(mode_arg, flags_arg, state_val, cur_val);
    goto L_0231;
L_030E:
    acc = gpib_cmd_dispatch_ipc_event(mode_arg, flags_arg, 0U);
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0323;
    goto L_0231;
L_0323:
    goto L_044D;
L_0326:
    if ((int16_t)(chk_word) < (int16_t)(0U)) goto L_032F;
    goto L_0431;
L_032F:
    acc = (uint16_t)(chk_word);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x271CU));
    if ((uint16_t)(acc) <= (uint16_t)(0xCU)) goto L_033D;
    goto L_041D;
L_033D:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_03FA;
        case 1U: goto L_03E4;
        case 2U: goto L_0410;
        case 3U: goto L_03BF;
        case 4U: goto L_038B;
        case 5U: goto L_03AE;
        case 6U: goto L_039D;
        case 7U: goto L_03D8;
        case 8U: goto L_03CC;
        case 9U: goto L_037E;
        case 10U: goto L_037E;
        case 11U: goto L_03BF;
        default: break;
    }
    (void)int_disable();
    hi_word = (uint16_t)((uint16_t)(hi_word) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off))));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xBFU));
    count = (uint16_t)((uint16_t)(count) + (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off - 0x51FDU))));
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off - 0x27FDU))));
    count = (uint16_t)((uint16_t)(count) + (uint16_t)(stack_sp));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x3U))));
    if ((int16_t)(dst_off) <= (int16_t)(0U)) goto L_035F;
    dst_off = (uint16_t)(0x6003U);
L_035F:
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(dst_off));
    if ((uint16_t)(dst_off) == 0U) return acc;
    acc = gpib_cmd_dispatch_ipc_event(mode_arg, 0U, 0U);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0375;
    goto L_044D;
L_0375:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU))) + 1U));
    goto L_0231;
L_037E:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(chk_word);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x39AU), (uint16_t)(acc));
    goto L_0231;
L_038B:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x37CU), (uint16_t)(0U));
L_0394:
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x39AU), (uint16_t)(0U));
    goto L_0231;
L_039D:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x37AU), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x36CU), (uint16_t)(0U));
    goto L_0394;
L_03AE:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x37AU), (uint16_t)(0xFFFFU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x36CU), (uint16_t)(0xFFFFU));
    goto L_0394;
L_03BF:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(chk_word);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x39CU), (uint16_t)(acc));
    goto L_0231;
L_03CC:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x398U), (uint16_t)(1U));
    goto L_0231;
L_03D8:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x396U), (uint16_t)(1U));
    goto L_0231;
L_03E4:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x1EU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x1EU) + 2U));
    byte_val = (uint16_t)((uint16_t)(byte_val) - (uint16_t)(2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    entry_seg = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x360U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x360U))) - (uint16_t)(acc)));
    goto L_0231;
L_03FA:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x1EU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x1EU) + 2U));
    byte_val = (uint16_t)((uint16_t)(byte_val) - (uint16_t)(2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    entry_seg = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x378U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x378U))) - (uint16_t)(acc)));
    goto L_0231;
L_0410:
    acc = common_rom_ead2_0494_fn(mode_arg, flags_arg);
    goto L_044A;
L_041D:
    acc = gpib_evt_handle_operation(chk_word, mode_arg);
    goto L_0231;
L_0431:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    if ((uint16_t)(acc) == (uint16_t)(0xCU)) goto L_0441;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0x9DU));
L_0441:
L_0445:
    acc = gpib_parse_handle_operation(dst_off, flags_arg);
L_044A:
L_044D:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    if ((uint16_t)(acc) == (uint16_t)(0xBU)) goto L_045B;
    goto L_0048;
L_045B:
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(0U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(1U)) goto L_046A;
    goto L_0048;
L_046A:
    base = (uint16_t)(mem_rd16(0x9C7CU, 0x546U));
    extra_seg = mem_rd16(0x9C7CU, (uint16_t)(0x546U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x9C7CU, 0x53EU));
    data_seg = mem_rd16(0x9C7CU, (uint16_t)(0x53EU + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, base));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_0481;
    goto L_0048;
L_0481:
    acc = rs232_rx_process_entry();
    goto L_0048;
    (void)entry_seg;
    (void)res_code;
    (void)field_off;
    (void)slot_val;
    return acc;
}

/**
 * @brief Gpib command parser: Execute subsystem operation
 * @address 9C7C:048F (phys 0x9CC4F, 163 bytes)
 */
uint16_t gpib_parse_handle_operation(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9C7CU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(0U);
    SET_LO(cur_val, 0U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = gpib_report_event(dst_off, flags_arg, acc, stack_seg);
    acc = gpib_evt_exec_routine(mode_arg, flags_arg);
    dst_off = (uint16_t)(mem_rd16(0x9C7CU, 0x54AU));
    data_seg = mem_rd16(0x9C7CU, (uint16_t)(0x54AU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_050F;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_050F;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    if ((uint16_t)(acc) != (uint16_t)(0xBU)) goto L_0502;
    dst_off = (uint16_t)(mem_rd16(0x9C7CU, 0x536U));
    data_seg = mem_rd16(0x9C7CU, (uint16_t)(0x536U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_0502;
    dst_off = (uint16_t)(mem_rd16(0x9C7CU, 0x54EU));
    data_seg = mem_rd16(0x9C7CU, (uint16_t)(0x54EU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U))));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0502;
    goto L_0524;
L_0502:
    acc = gpib_cmd_copy_text_field(mode_arg, flags_arg);
    goto L_0529;
L_050F:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    if ((uint16_t)(acc) != (uint16_t)(0xBU)) goto L_052C;
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU))) <= (int16_t)(0U)) goto L_052C;
L_0524:
    acc = gpib_evt_handle_operation_init(dst_off, flags_arg);
L_0529:
L_052C:
    (void)state_val;
    return acc;
}

/**
 * @brief Gpib command parser: Dispatch operation via switch jump table (init)
 * @address 9CD2:0000 (phys 0x9CD20, 1399 bytes)
 */
uint16_t gpib_parse_dispatch_state_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9CD2U;
    uint16_t extra_seg = 0x9CD2U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t carry_bit = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

L_0008:
    acc = rs232_rx_exec_routine(mode_arg, flags_arg);
    src_off = (uint16_t)(acc);
L_0018:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0032;
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U))) != (uint16_t)(0U)) goto L_0032;
    if ((uint16_t)(src_off) == (uint16_t)(0xDU)) goto L_0050;
    if ((uint16_t)(src_off) == (uint16_t)(0xAU)) goto L_0050;
L_0032:
    if ((uint16_t)(src_off) == (uint16_t)(0U)) goto L_0050;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0090;
    if ((uint16_t)(src_off) != (uint16_t)(0xAU)) goto L_0090;
    dst_off = (uint16_t)(mem_rd16(0x9CD2U, 0x6C2U));
    data_seg = mem_rd16(0x9CD2U, (uint16_t)(0x6C2U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0090;
L_0050:
    if ((uint16_t)(src_off) != (uint16_t)(0xAU)) goto L_0076;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0076;
    dst_off = (uint16_t)(mem_rd16(0x9CD2U, 0x6C2U));
    data_seg = mem_rd16(0x9CD2U, (uint16_t)(0x6C2U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0076;
    acc = (uint16_t)(1U);
    acc = common_rom_f576_0302_fn(acc, acc);
L_0076:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(0xBU));
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x4U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x6U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x12U), (uint16_t)(1U));
    goto L_0571;
L_0090:
    if (((src_off) & (0xFF80U)) == 0U) goto L_0099;
    goto L_054B;
L_0099:
    dst_off = (uint16_t)(src_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9CD2U, 0x6C6U)));
    data_seg = (uint16_t)(mem_rd16(0x9CD2U, 0x6C8U));
    if (((mem_rd8(data_seg, dst_off)) & (3U)) == 0U) goto L_00EA;
    acc = gpib_tok_exec_routine_init(mode_arg, flags_arg, src_off);
    tmp_word = (uint16_t)(acc);
    if ((uint16_t)(tmp_word) != (uint16_t)(1U)) goto L_00C6;
    goto L_0008;
L_00C6:
    if ((uint16_t)(tmp_word) == (uint16_t)(0U)) goto L_00CF;
    goto L_0558;
L_00CF:
    acc = gpib_parse_dispatch_state_setup(mode_arg, flags_arg, idx_arg, val_arg, src_off);
L_00E1:
L_00E4:
    tmp_word = (uint16_t)(acc);
    goto L_0558;
L_00EA:
    dst_off = (uint16_t)(src_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9CD2U, 0x6C6U)));
    data_seg = (uint16_t)(mem_rd16(0x9CD2U, 0x6C8U));
    if (((mem_rd8(data_seg, dst_off)) & (8U)) == 0U) goto L_0116;
    acc = (uint16_t)(0U);
L_0100:
L_010C:
    acc = gpib_parse_calc_fpu_value(mode_arg, flags_arg, idx_arg, val_arg, src_off);
    goto L_00E4;
L_0116:
    acc = (uint16_t)(src_off);
    base = (uint16_t)(0x12CU);
    count = (uint16_t)(0xBU);
L_011E:
    base = (uint16_t)((uint16_t)(base) + 1U);
    base = (uint16_t)((uint16_t)(base) + 1U);
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_011E;
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(0x9CD2U, base))) goto L_012A;
    goto L_0476;
L_012A:
    (void)hi_word;
    (void)carry_bit;
    return indirect_call_near(0x9CD2U, mem_rd16(0x9CD2U, (uint16_t)(base + 0x16U)));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(0x2000U));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + src_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off))) + (uint8_t)(HI_BYTE(acc))));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off))) + (uint8_t)(HI_BYTE(acc))));
    mem_wr8(data_seg, dst_off, (uint8_t)((uint8_t)(mem_rd8(data_seg, dst_off)) + (uint8_t)(HI_BYTE(acc))));
    mem_wr8(data_seg, base, (uint8_t)((uint8_t)(mem_rd8(data_seg, base)) + (uint8_t)(HI_BYTE(acc))));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off))) + (uint8_t)(HI_BYTE(count))));
    mem_wr8(data_seg, dst_off, (uint8_t)((uint8_t)(mem_rd8(data_seg, dst_off)) + (uint8_t)(HI_BYTE(count))));
    mem_wr8(data_seg, 0x3B00U, (uint8_t)((uint8_t)(mem_rd8(data_seg, 0x3B00U)) + (uint8_t)(HI_BYTE(count))));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + src_off + 0x1U), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off + 0x1U))) + (uint8_t)(LO_BYTE(base))));
    hi_word = (uint16_t)(0U);
    mem_wr16(stack_seg, (uint16_t)(frame_bp + src_off + 0x1U), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + src_off + 0x1U))) + (uint16_t)(base)));
    acc = (uint16_t)((uint16_t)(acc) ^ (uint16_t)(mem_rd16(data_seg, src_off)));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x5FU));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x33U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x5FU));
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + 0x3U))));
    carry_bit = 0U;
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off - 0x76FEU))));
L_015B:
    if ((uint16_t)(acc) == 0U) goto L_015B;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0192;
L_0165:
    acc = rs232_rx_exec_routine(mode_arg, flags_arg);
    src_off = (uint16_t)(acc);
    if ((uint16_t)(acc) == (uint16_t)(0x20U)) goto L_0165;
    if ((uint16_t)(src_off) == (uint16_t)(0xDU)) goto L_0165;
    if ((uint16_t)(src_off) != (uint16_t)(0xAU)) goto L_01D2;
    dst_off = (uint16_t)(mem_rd16(0x9CD2U, 0x6C2U));
    data_seg = mem_rd16(0x9CD2U, (uint16_t)(0x6C2U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(1U)) goto L_01D2;
    goto L_0165;
L_0192:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U))) == (uint16_t)(0U)) goto L_01AA;
    base = (uint16_t)(mem_rd16(0x9CD2U, 0x6CEU));
    extra_seg = mem_rd16(0x9CD2U, (uint16_t)(0x6CEU + 2U));
    dst_off = (uint16_t)(mem_rd16(0x9CD2U, 0x6CAU));
    data_seg = mem_rd16(0x9CD2U, (uint16_t)(0x6CAU + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, base));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
L_01AA:
    acc = rs232_rx_exec_routine(mode_arg, flags_arg);
    src_off = (uint16_t)(acc);
    if ((uint16_t)(src_off) == (uint16_t)(0x20U)) goto L_0192;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U))) == (uint16_t)(0U)) goto L_01D2;
    if ((uint16_t)(src_off) == (uint16_t)(0xDU)) goto L_0192;
    if ((uint16_t)(src_off) == (uint16_t)(0xAU)) goto L_0192;
L_01D2:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U))) == (uint16_t)(0U)) goto L_01DE;
    goto L_0018;
L_01DE:
    if ((uint16_t)(src_off) != (uint16_t)(0x2CU)) goto L_01E6;
    goto L_0018;
L_01E6:
    if ((uint16_t)(src_off) != (uint16_t)(0x3AU)) goto L_01EE;
    goto L_0018;
L_01EE:
    if ((uint16_t)(src_off) != (uint16_t)(0x3BU)) goto L_01F6;
    goto L_0018;
L_01F6:
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0213;
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U))) != (uint16_t)(0U)) goto L_0213;
    if ((uint16_t)(src_off) != (uint16_t)(0xDU)) goto L_020B;
    goto L_0018;
L_020B:
    if ((uint16_t)(src_off) != (uint16_t)(0xAU)) goto L_0213;
    goto L_0018;
L_0213:
    if ((uint16_t)(src_off) != (uint16_t)(0U)) goto L_021B;
    goto L_0018;
L_021B:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0237;
    if ((uint16_t)(src_off) != (uint16_t)(0xAU)) goto L_0237;
    dst_off = (uint16_t)(mem_rd16(0x9CD2U, 0x6C2U));
    data_seg = mem_rd16(0x9CD2U, (uint16_t)(0x6C2U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0237;
    goto L_0018;
L_0237:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U))) - 1U));
    base = (uint16_t)(mode_arg);
    dst_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + 0x16U)));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(base));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(src_off));
    if ((uint16_t)(cur_val) != (uint16_t)(0x20U)) goto L_026B;
    dst_off = (uint16_t)(mode_arg);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(1U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    base = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    extra_seg = mem_rd16(data_seg, (uint16_t)((uint16_t)(dst_off + 0x6U) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x2U)));
L_0265:
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x6U), (uint16_t)(acc));
    goto L_0571;
L_026B:
L_026C:
    acc = gpib_parse_handle_operation_init(mode_arg, flags_arg, idx_arg);
    goto L_00E1;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_02B5;
L_0288:
    acc = rs232_rx_exec_routine(mode_arg, flags_arg);
    src_off = (uint16_t)(acc);
    if ((uint16_t)(acc) == (uint16_t)(0x20U)) goto L_0288;
    if ((uint16_t)(src_off) == (uint16_t)(0xDU)) goto L_0288;
    if ((uint16_t)(src_off) != (uint16_t)(0xAU)) goto L_02CA;
    dst_off = (uint16_t)(mem_rd16(0x9CD2U, 0x6C2U));
    data_seg = mem_rd16(0x9CD2U, (uint16_t)(0x6C2U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(1U)) goto L_02CA;
    goto L_0288;
L_02B5:
    acc = rs232_rx_exec_routine(mode_arg, flags_arg);
    src_off = (uint16_t)(acc);
    if ((uint16_t)(acc) == (uint16_t)(0x20U)) goto L_02B5;
L_02CA:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_02E4;
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U))) != (uint16_t)(0U)) goto L_02E4;
    if ((uint16_t)(src_off) == (uint16_t)(0xDU)) goto L_031F;
    if ((uint16_t)(src_off) == (uint16_t)(0xAU)) goto L_031F;
L_02E4:
    if ((uint16_t)(src_off) == (uint16_t)(0U)) goto L_031F;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0302;
    if ((uint16_t)(src_off) != (uint16_t)(0xAU)) goto L_0302;
    dst_off = (uint16_t)(mem_rd16(0x9CD2U, 0x6C2U));
    data_seg = mem_rd16(0x9CD2U, (uint16_t)(0x6C2U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(1U)) goto L_031F;
L_0302:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U))) - 1U));
    base = (uint16_t)(mode_arg);
    dst_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + 0x16U)));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(base));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(src_off));
    dst_off = (uint16_t)(mode_arg);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(0xAU));
    goto L_0352;
L_031F:
    if ((uint16_t)(src_off) != (uint16_t)(0xAU)) goto L_0345;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0345;
    dst_off = (uint16_t)(mem_rd16(0x9CD2U, 0x6C2U));
    data_seg = mem_rd16(0x9CD2U, (uint16_t)(0x6C2U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0345;
    acc = (uint16_t)(1U);
    acc = common_rom_f576_0302_fn(acc, acc);
L_0345:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(0xBU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x12U), (uint16_t)(1U));
L_0352:
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x4U)));
    goto L_0265;
    if ((uint16_t)(src_off) != (uint16_t)(0x2DU)) goto L_036B;
    state_val = (uint16_t)(0xFFFFU);
    goto L_0370;
L_036B:
    state_val = (uint16_t)(1U);
L_0370:
    acc = rs232_rx_exec_routine(mode_arg, flags_arg);
    cur_val = (uint16_t)(acc);
    if ((uint16_t)(cur_val) == (uint16_t)(0x2EU)) goto L_038A;
    goto L_0530;
L_038A:
    acc = rs232_rx_exec_routine(mode_arg, flags_arg);
    src_off = (uint16_t)(acc);
    if ((int16_t)(src_off) >= (int16_t)(0x30U)) goto L_03A2;
    goto L_0514;
L_03A2:
    if ((int16_t)(src_off) <= (int16_t)(0x39U)) goto L_03AA;
    goto L_0514;
L_03AA:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U))) - 1U));
    base = (uint16_t)(mode_arg);
    dst_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + 0x16U)));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(base));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(src_off));
L_03C0:
    goto L_010C;
L_03D0:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U))) - 1U));
    base = (uint16_t)(mode_arg);
    dst_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + 0x16U)));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(base));
    acc = (uint16_t)(cur_val);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(acc));
    if ((uint16_t)(state_val) != (uint16_t)(0U)) goto L_03F1;
    acc = (uint16_t)(0x2DU);
    goto L_03F4;
L_03F1:
    acc = (uint16_t)(0x2BU);
L_03F4:
    goto L_026C;
    cur_val = (uint16_t)(src_off);
    acc = rs232_rx_exec_routine(mode_arg, flags_arg);
    src_off = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U))) - 1U));
    base = (uint16_t)(mode_arg);
    dst_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + 0x16U)));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(base));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(src_off));
    if ((int16_t)(src_off) < (int16_t)(0x30U)) goto L_042D;
    if ((int16_t)(src_off) > (int16_t)(0x39U)) goto L_042D;
    acc = (uint16_t)(0U);
    goto L_03C0;
L_042D:
    goto L_026C;
    acc = gpib_parse_exec_routine_init(mode_arg, flags_arg, idx_arg, val_arg);
    goto L_00E1;
    acc = gpib_parse_dispatch_state_reset(mode_arg, flags_arg, idx_arg, val_arg);
    goto L_00E4;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    base = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    extra_seg = mem_rd16(data_seg, (uint16_t)((uint16_t)(dst_off + 0x6U) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, base));
    goto L_0265;
L_0476:
    acc = gpib_parse_handle_operation_init(mode_arg, flags_arg, idx_arg);
    tmp_word = (uint16_t)(acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0495;
    goto L_0558;
L_0495:
    if ((uint16_t)(src_off) == (uint16_t)(0x3AU)) goto L_049F;
    if ((uint16_t)(src_off) != (uint16_t)(0x2CU)) goto L_04FE;
L_049F:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_04D4;
L_04A7:
    acc = rs232_rx_exec_routine(mode_arg, flags_arg);
    src_off = (uint16_t)(acc);
    if ((uint16_t)(acc) == (uint16_t)(0x20U)) goto L_04A7;
    if ((uint16_t)(src_off) == (uint16_t)(0xDU)) goto L_04A7;
    if ((uint16_t)(src_off) != (uint16_t)(0xAU)) goto L_04E9;
    dst_off = (uint16_t)(mem_rd16(0x9CD2U, 0x6C2U));
    data_seg = mem_rd16(0x9CD2U, (uint16_t)(0x6C2U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(1U)) goto L_04E9;
    goto L_04A7;
L_04D4:
    acc = rs232_rx_exec_routine(mode_arg, flags_arg);
    src_off = (uint16_t)(acc);
    if ((uint16_t)(acc) == (uint16_t)(0x20U)) goto L_04D4;
L_04E9:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U))) - 1U));
    base = (uint16_t)(mode_arg);
    dst_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + 0x16U)));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(base));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(src_off));
    goto L_0571;
L_04FE:
    if ((uint16_t)(src_off) != (uint16_t)(0x3FU)) goto L_0571;
    acc = gpib_parse_exec_routine(mode_arg, flags_arg);
    goto L_00E4;
L_0514:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U))) - 1U));
    base = (uint16_t)(mode_arg);
    dst_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + 0x16U)));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(base));
    acc = (uint16_t)(cur_val);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(acc));
    cur_val = (uint16_t)(src_off);
    goto L_03D0;
L_0530:
    if ((int16_t)(cur_val) >= (int16_t)(0x30U)) goto L_0539;
    goto L_03D0;
L_0539:
    if ((int16_t)(cur_val) <= (int16_t)(0x39U)) goto L_0542;
    goto L_03D0;
L_0542:
    goto L_0100;
L_054B:
    if ((uint16_t)(src_off) == (uint16_t)(0U)) goto L_0553;
    goto L_026B;
L_0553:
    tmp_word = (uint16_t)(0x9DU);
L_0558:
    if ((uint16_t)(tmp_word) == (uint16_t)(0U)) goto L_0571;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(tmp_word);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x6U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(0xCU));
L_0571:
    (void)hi_word;
    (void)carry_bit;
    return acc;
}

/**
 * @brief Gpib command parser: Execute extended subsystem routine
 * @address 9CD2:0577 (phys 0x9D297, 331 bytes)
 */
uint16_t gpib_parse_exec_routine(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9CD2U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;

    acc = rs232_rx_exec_routine(mode_arg, flags_arg);
    cur_val = (uint16_t)(acc);
    src_off = (uint16_t)(cur_val);
L_0591:
    if ((uint16_t)(src_off) == (uint16_t)(0x3BU)) goto L_05C8;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_05AA;
    if ((uint16_t)(src_off) == (uint16_t)(0xDU)) goto L_05C8;
    if ((uint16_t)(src_off) == (uint16_t)(0xAU)) goto L_05C8;
L_05AA:
    if ((uint16_t)(src_off) == (uint16_t)(0U)) goto L_05C8;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_05E8;
    if ((uint16_t)(src_off) != (uint16_t)(0xAU)) goto L_05E8;
    dst_off = (uint16_t)(mem_rd16(0x9CD2U, 0x6C2U));
    data_seg = mem_rd16(0x9CD2U, (uint16_t)(0x6C2U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_05E8;
L_05C8:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U))) - 1U));
    base = (uint16_t)(mode_arg);
    dst_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + 0x16U)));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(base));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(src_off));
    dst_off = (uint16_t)(mode_arg);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xAU), (uint16_t)(1U));
    acc = (uint16_t)(0U);
    goto L_06BC;
L_05E8:
    if ((uint16_t)(src_off) == (uint16_t)(0x20U)) goto L_05F7;
    if ((uint16_t)(src_off) == (uint16_t)(0xDU)) goto L_05F7;
    if ((uint16_t)(src_off) != (uint16_t)(0xAU)) goto L_0609;
L_05F7:
    acc = rs232_rx_exec_routine(mode_arg, flags_arg);
    src_off = (uint16_t)(acc);
    goto L_0591;
L_0609:
    if ((uint16_t)(src_off) == (uint16_t)(0x2CU)) goto L_0611;
    goto L_06B0;
L_0611:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0646;
L_0619:
    acc = rs232_rx_exec_routine(mode_arg, flags_arg);
    src_off = (uint16_t)(acc);
    if ((uint16_t)(acc) == (uint16_t)(0x20U)) goto L_0619;
    if ((uint16_t)(src_off) == (uint16_t)(0xDU)) goto L_0619;
    if ((uint16_t)(src_off) != (uint16_t)(0xAU)) goto L_065B;
    dst_off = (uint16_t)(mem_rd16(0x9CD2U, 0x6C2U));
    data_seg = mem_rd16(0x9CD2U, (uint16_t)(0x6C2U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(1U)) goto L_065B;
    goto L_0619;
L_0646:
    acc = rs232_rx_exec_routine(mode_arg, flags_arg);
    src_off = (uint16_t)(acc);
    if ((uint16_t)(acc) == (uint16_t)(0x20U)) goto L_0646;
L_065B:
    if ((uint16_t)(src_off) == (uint16_t)(0x3BU)) goto L_069B;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0674;
    if ((uint16_t)(src_off) == (uint16_t)(0xDU)) goto L_069B;
    if ((uint16_t)(src_off) == (uint16_t)(0xAU)) goto L_069B;
L_0674:
    if ((uint16_t)(src_off) == (uint16_t)(0U)) goto L_069B;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_0684;
    goto L_05C8;
L_0684:
    if ((uint16_t)(src_off) == (uint16_t)(0xAU)) goto L_068C;
    goto L_05C8;
L_068C:
    dst_off = (uint16_t)(mem_rd16(0x9CD2U, 0x6C2U));
    data_seg = mem_rd16(0x9CD2U, (uint16_t)(0x6C2U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(1U)) goto L_069B;
    goto L_05C8;
L_069B:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U))) - 1U));
    base = (uint16_t)(mode_arg);
    dst_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + 0x16U)));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(base));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(src_off));
    goto L_06B9;
L_06B0:
    if ((uint16_t)(cur_val) != (uint16_t)(0x20U)) goto L_06B9;
    goto L_05C8;
L_06B9:
    acc = (uint16_t)(0x9DU);
L_06BC:
    return acc;
}

/**
 * @brief Gpib command parser: Dispatch operation via switch jump table (reset)
 * @address 9D40:0000 (phys 0x9D400, 545 bytes)
 */
uint16_t gpib_parse_dispatch_state_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9D40U;
    uint16_t extra_seg = 0x9D40U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    (void)val_arg;

    acc = rs232_rx_exec_routine(mode_arg, flags_arg);
    src_off = (uint16_t)(acc);
    acc = (uint16_t)(src_off);
    base = (uint16_t)(0x2EU);
    count = (uint16_t)(4U);
L_0020:
    base = (uint16_t)((uint16_t)(base) + 1U);
    base = (uint16_t)((uint16_t)(base) + 1U);
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_0020;
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(0x9D40U, base))) goto L_002C;
    goto L_01DA;
L_002C:
    return indirect_call_near(0x9D40U, mem_rd16(0x9D40U, (uint16_t)(base + 0x8U)));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    mem_wr8(data_seg, (uint16_t)(base + dst_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + dst_off))) + (uint8_t)(LO_BYTE(base))));
    SET_LO(hi_word, (uint8_t)(LO_BYTE(hi_word)) + (uint8_t)(LO_BYTE(count)));
    hi_word = (uint16_t)((uint16_t)(hi_word) + (uint16_t)(hi_word));
    hi_word = (uint16_t)((uint16_t)(hi_word) + (uint16_t)(count));
    hi_word = (uint16_t)((uint16_t)(hi_word) + (uint16_t)(hi_word));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(dst_off));
    if ((uint16_t)(dst_off) == 0U) return acc;
    acc = rs232_rx_exec_routine(mode_arg, 0x7900U);
    src_off = (uint16_t)(acc);
    if ((uint16_t)(cur_val) == (uint16_t)(0U)) goto L_006A;
    if ((uint16_t)(src_off) == (uint16_t)(0x30U)) goto L_009F;
    if ((uint16_t)(src_off) == (uint16_t)(0x31U)) goto L_009F;
    if ((uint16_t)(src_off) == (uint16_t)(0x63U)) goto L_009F;
    if ((uint16_t)(src_off) == (uint16_t)(0x78U)) goto L_009F;
L_006A:
    if ((uint16_t)(cur_val) == (uint16_t)(0U)) goto L_0073;
    goto L_0205;
L_0073:
    dst_off = (uint16_t)(src_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9D40U, 0x424U)));
    data_seg = (uint16_t)(mem_rd16(0x9D40U, 0x426U));
    if (((mem_rd8(data_seg, dst_off)) & (8U)) != 0U) goto L_009F;
    if ((int16_t)(src_off) < (int16_t)(0x41U)) goto L_008F;
    if ((int16_t)(src_off) <= (int16_t)(0x46U)) goto L_009F;
L_008F:
    if ((int16_t)(src_off) >= (int16_t)(0x61U)) goto L_0097;
    goto L_0205;
L_0097:
    if ((int16_t)(src_off) <= (int16_t)(0x66U)) goto L_009F;
    goto L_0205;
L_009F:
    acc = (uint16_t)(src_off);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x256U), (uint8_t)(LO_BYTE(acc)));
    tmp_word = (uint16_t)(1U);
    state_val = (uint16_t)(0U);
L_00B2:
    acc = rs232_rx_exec_routine(mode_arg, flags_arg);
    src_off = (uint16_t)(acc);
    if ((uint16_t)(cur_val) == (uint16_t)(0U)) goto L_00DC;
    if ((uint16_t)(src_off) == (uint16_t)(0x30U)) goto L_0108;
    if ((uint16_t)(src_off) == (uint16_t)(0x31U)) goto L_0108;
    if ((uint16_t)(src_off) == (uint16_t)(0x63U)) goto L_0108;
    if ((uint16_t)(src_off) == (uint16_t)(0x78U)) goto L_0108;
L_00DC:
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_0144;
    dst_off = (uint16_t)(src_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9D40U, 0x424U)));
    data_seg = (uint16_t)(mem_rd16(0x9D40U, 0x426U));
    if (((mem_rd8(data_seg, dst_off)) & (8U)) != 0U) goto L_0108;
    if ((int16_t)(src_off) < (int16_t)(0x41U)) goto L_00FE;
    if ((int16_t)(src_off) <= (int16_t)(0x46U)) goto L_0108;
L_00FE:
    if ((int16_t)(src_off) < (int16_t)(0x61U)) goto L_0144;
    if ((int16_t)(src_off) > (int16_t)(0x66U)) goto L_0144;
L_0108:
    state_val = (uint16_t)(0U);
    if ((uint16_t)(cur_val) == (uint16_t)(0U)) goto L_0119;
    if ((int16_t)(tmp_word) < (int16_t)(0x40U)) goto L_0125;
L_0119:
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_013A;
    if ((int16_t)(tmp_word) >= (int16_t)(0x40U)) goto L_013A;
L_0125:
    dst_off = (uint16_t)(tmp_word);
    tmp_word = (uint16_t)((uint16_t)(tmp_word) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mode_arg));
    data_seg = (uint16_t)(flags_arg);
    acc = (uint16_t)(src_off);
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x256U), (uint8_t)(LO_BYTE(acc)));
    goto L_00B2;
L_013A:
    acc = (uint16_t)(0x9AU);
    goto L_021B;
L_0144:
    if ((uint16_t)(src_off) == (uint16_t)(0x20U)) goto L_01C2;
    if ((uint16_t)(cur_val) == (uint16_t)(0U)) goto L_0166;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    base = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    extra_seg = mem_rd16(data_seg, (uint16_t)((uint16_t)(dst_off + 0x6U) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x4U)));
    goto L_017B;
L_0166:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(3U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    base = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    extra_seg = mem_rd16(data_seg, (uint16_t)((uint16_t)(dst_off + 0x6U) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x6U)));
L_017B:
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x6U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(tmp_word));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x256U), (uint8_t)(0U));
    dst_off = (uint16_t)(mode_arg);
    acc = (uint16_t)(tmp_word);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x254U), (uint16_t)(acc));
    if ((uint16_t)(state_val) == (uint16_t)(0U)) goto L_01AB;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U))) - 1U));
    base = (uint16_t)(mode_arg);
    dst_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + 0x16U)));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(base));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(0x20U));
L_01AB:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U))) - 1U));
    base = (uint16_t)(mode_arg);
    dst_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + 0x16U)));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(base));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(src_off));
    acc = (uint16_t)(0U);
    goto L_021B;
L_01C2:
    state_val = (uint16_t)(1U);
    goto L_00B2;
    cur_val = (uint16_t)(0U);
    return rom_far_call(0x9D40U, 0x0040U);
    cur_val = (uint16_t)(1U);
    return rom_far_call(0x9D40U, 0x0040U);
L_01DA:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U))) - 1U));
    base = (uint16_t)(mode_arg);
    dst_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + 0x16U)));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(base));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(src_off));
    acc = (uint16_t)(0x23U);
    acc = gpib_parse_handle_operation_init(base, flags_arg, idx_arg);
    goto L_021B;
L_0205:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U))) - 1U));
    base = (uint16_t)(mode_arg);
    dst_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + 0x16U)));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(base));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(src_off));
    acc = (uint16_t)(0x9DU);
L_021B:
    return acc;
}

/**
 * @brief Gpib command parser: Execute subsystem operation (init)
 * @address 9D40:0221 (phys 0x9D621, 107 bytes)
 */
uint16_t gpib_parse_handle_operation_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9D40U;
    uint16_t extra_seg = 0x9D40U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    (void)mode_arg;
    (void)flags_arg;

    src_off = (uint16_t)(0U);
L_022B:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    if ((int16_t)(src_off) >= (int16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)))) goto L_0283;
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(src_off);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9D40U, 0x428U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x1AU))));
    data_seg = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x1CU)));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x2U)));
    /* cwde  */
    if ((uint16_t)(acc) != (uint16_t)(idx_arg)) goto L_0280;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1AU)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1CU)));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = (uint16_t)(src_off);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9D40U, 0x428U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    base = (uint16_t)(acc);
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(state_val));
    extra_seg = (uint16_t)(cur_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, base));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x6U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(8U));
    acc = (uint16_t)(0U);
    goto L_0286;
L_0280:
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_022B;
L_0283:
    acc = (uint16_t)(0x9CU);
L_0286:
    return acc;
}

/**
 * @brief Gpib command parser: Execute extended subsystem routine (init)
 * @address 9D40:028C (phys 0x9D68C, 407 bytes)
 */
uint16_t gpib_parse_exec_routine_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9D40U;
    uint16_t extra_seg = 0x9D40U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    (void)idx_arg;

    cur_val = (uint16_t)(0U);
    state_val = (uint16_t)(1U);
    tmp_word = (uint16_t)(0U);
L_02A3:
    acc = rs232_rx_exec_routine(mode_arg, flags_arg);
    src_off = (uint16_t)(acc);
    if ((uint16_t)(acc) != (uint16_t)(0xFFFFU)) goto L_02D1;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U))) - 1U));
    base = (uint16_t)(mode_arg);
    dst_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + 0x16U)));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(base));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(src_off));
L_02CB:
    acc = (uint16_t)(0x9BU);
    goto L_041D;
L_02D1:
    if ((int16_t)(cur_val) < (int16_t)(0x80U)) goto L_02DB;
    goto L_036F;
L_02DB:
    if ((uint16_t)(src_off) != (uint16_t)(val_arg)) goto L_02E3;
    goto L_036F;
L_02E3:
    if ((uint16_t)(src_off) != (uint16_t)(0U)) goto L_02EA;
    goto L_036F;
L_02EA:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0330;
    dst_off = (uint16_t)(mem_rd16(0x9D40U, 0x42AU));
    data_seg = mem_rd16(0x9D40U, (uint16_t)(0x42AU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0330;
    if ((uint16_t)(src_off) == (uint16_t)(0xAU)) goto L_0308;
    if ((uint16_t)(src_off) != (uint16_t)(0xDU)) goto L_0330;
L_0308:
    base = (uint16_t)(mem_rd16(0x9D40U, 0x432U));
    extra_seg = mem_rd16(0x9D40U, (uint16_t)(0x432U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x9D40U, 0x42EU));
    data_seg = mem_rd16(0x9D40U, (uint16_t)(0x42EU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(extra_seg, base))) goto L_0330;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U))) - 1U));
    base = (uint16_t)(mode_arg);
    dst_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + 0x16U)));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(base));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(0xDU));
    goto L_02CB;
L_0330:
    dst_off = (uint16_t)(cur_val);
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mode_arg));
    data_seg = (uint16_t)(flags_arg);
    acc = (uint16_t)(src_off);
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x256U), (uint8_t)(LO_BYTE(acc)));
    if ((uint16_t)(src_off) == (uint16_t)(0xAU)) goto L_034A;
    goto L_03CC;
L_034A:
    dst_off = (uint16_t)(mode_arg);
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_03CC;
    dst_off = (uint16_t)(mem_rd16(0x9D40U, 0x436U));
    data_seg = mem_rd16(0x9D40U, (uint16_t)(0x436U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_03CC;
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_f576_0302_fn(acc, acc);
    goto L_03CC;
L_036F:
    if ((int16_t)(cur_val) >= (int16_t)(0x80U)) goto L_037A;
    if ((uint16_t)(src_off) != (uint16_t)(0U)) goto L_039D;
L_037A:
    cur_val = (uint16_t)(0U);
    tmp_word = (uint16_t)(1U);
    if ((uint16_t)(src_off) == (uint16_t)(0U)) goto L_03CC;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U))) - 1U));
    base = (uint16_t)(mode_arg);
    dst_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + 0x16U)));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(base));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(src_off));
    goto L_03CC;
L_039D:
    acc = rs232_rx_exec_routine(mode_arg, flags_arg);
    src_off = (uint16_t)(acc);
    if ((uint16_t)(acc) == (uint16_t)(val_arg)) goto L_03B9;
    state_val = (uint16_t)(0U);
    goto L_03CC;
L_03B9:
    dst_off = (uint16_t)(cur_val);
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mode_arg));
    data_seg = (uint16_t)(flags_arg);
    acc = (uint16_t)(val_arg);
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x256U), (uint8_t)(LO_BYTE(acc)));
L_03CC:
    if ((uint16_t)(state_val) == (uint16_t)(0U)) goto L_03D5;
    goto L_02A3;
L_03D5:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U))) - 1U));
    base = (uint16_t)(mode_arg);
    dst_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + 0x16U)));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(base));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(src_off));
    if ((uint16_t)(tmp_word) == (uint16_t)(0U)) goto L_03F1;
    goto L_02CB;
L_03F1:
    dst_off = (uint16_t)(mode_arg);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(5U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    base = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    extra_seg = mem_rd16(data_seg, (uint16_t)((uint16_t)(dst_off + 0x6U) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0xAU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x6U), (uint16_t)(acc));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(cur_val));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x256U), (uint8_t)(0U));
    dst_off = (uint16_t)(mode_arg);
    acc = (uint16_t)(cur_val);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x254U), (uint16_t)(acc));
    acc = (uint16_t)(0U);
L_041D:
    return acc;
}

/**
 * @brief Gpib command parser: Dispatch operation via switch jump table (setup)
 * @address 9D84:0000 (phys 0x9D840, 925 bytes)
 */
uint16_t gpib_parse_dispatch_state_setup(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9D84U;
    uint16_t extra_seg = 0x9D84U;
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

    acc = (uint16_t)(cmd_arg);
    res_code = (uint16_t)(acc);
    if ((int16_t)(res_code) < (int16_t)(0x61U)) goto L_001E;
    if ((int16_t)(res_code) > (int16_t)(0x7AU)) goto L_001E;
    res_code = (uint16_t)((uint16_t)(res_code) - (uint16_t)(0x20U));
L_001E:
    dst_off = (uint16_t)(res_code);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(idx_arg));
    data_seg = (uint16_t)(val_arg);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off - 0xE6U)));
    state_val = (uint16_t)(acc);
    if ((uint16_t)(acc) != (uint16_t)(0xFFFFU)) goto L_003A;
    goto L_0300;
L_003A:
    dst_off = (uint16_t)(res_code);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(idx_arg));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off - 0xE4U)));
    tmp_word = (uint16_t)(acc);
    loop_idx = (uint16_t)(0U);
    acc = rs232_rx_exec_routine(mode_arg, flags_arg);
    src_off = (uint16_t)(acc);
    if ((int16_t)(src_off) < (int16_t)(0x61U)) goto L_006D;
    if ((int16_t)(src_off) > (int16_t)(0x7AU)) goto L_006D;
    src_off = (uint16_t)((uint16_t)(src_off) - (uint16_t)(0x20U));
L_006D:
    active_id = (uint16_t)(src_off);
    acc = (uint16_t)(tmp_word);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(state_val));
    if ((int16_t)(acc) > (int16_t)(8U)) goto L_007E;
    goto L_0144;
L_007E:
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(state_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9D84U, 0x39EU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x16U))));
    data_seg = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x18U)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_009E;
    goto L_0144;
L_009E:
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(tmp_word));
    acc = (uint16_t)((int16_t)(acc) >> ((1U) & 0x1FU));
    entry_off = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9D84U, 0x39EU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    base = (uint16_t)(acc);
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U))));
    extra_seg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x18U)));
    dst_off = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x6U)));
    data_seg = mem_rd16(extra_seg, (uint16_t)((uint16_t)(base + 0x6U) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x1U)));
    /* cwde  */
    if ((int16_t)(acc) >= (int16_t)(src_off)) goto L_00D6;
L_00C5:
    acc = (uint16_t)(entry_off);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    state_val = (uint16_t)(acc);
L_00CC:
    acc = (uint16_t)(tmp_word);
    if ((int16_t)(acc) > (int16_t)(state_val)) goto L_009E;
    goto L_0144;
L_00D6:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(entry_off);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9D84U, 0x39EU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    base = (uint16_t)(acc);
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U))));
    extra_seg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x18U)));
    dst_off = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x6U)));
    data_seg = mem_rd16(extra_seg, (uint16_t)((uint16_t)(base + 0x6U) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x1U)));
    /* cwde  */
    if ((int16_t)(acc) <= (int16_t)(src_off)) goto L_00FE;
L_00F5:
    acc = (uint16_t)(entry_off);
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    tmp_word = (uint16_t)(acc);
    goto L_00CC;
L_00FE:
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(entry_off));
    acc = (uint16_t)((int16_t)(acc) >> ((1U) & 0x1FU));
    entry_off = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9D84U, 0x39EU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    base = (uint16_t)(acc);
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U))));
    extra_seg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x18U)));
    dst_off = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x6U)));
    data_seg = mem_rd16(extra_seg, (uint16_t)((uint16_t)(base + 0x6U) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x1U)));
    /* cwde  */
    if ((int16_t)(acc) > (int16_t)(src_off)) goto L_00F5;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(entry_off);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9D84U, 0x39EU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    base = (uint16_t)(acc);
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U))));
    extra_seg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x18U)));
    dst_off = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x6U)));
    data_seg = mem_rd16(extra_seg, (uint16_t)((uint16_t)(base + 0x6U) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x1U)));
    /* cwde  */
    if ((int16_t)(acc) < (int16_t)(src_off)) goto L_00C5;
L_0144:
    entry_seg = (uint16_t)(1U);
    saved_val = (uint16_t)(2U);
    work_word = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(state_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9D84U, 0x39EU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U))));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x18U)));
    retry_cnt = (uint16_t)(acc);
    match_flag = (uint16_t)(hi_word);
L_016A:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x14U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x14U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)));
    field_seg = (uint16_t)(acc);
    field_off = (uint16_t)(hi_word);
    base = (uint16_t)(entry_seg);
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(acc));
    data_seg = (uint16_t)(field_off);
    SET_LO(acc, mem_rd8(data_seg, base));
    /* cwde  */
    dst_off = (uint16_t)(acc);
    if ((uint16_t)(src_off) != (uint16_t)(dst_off)) goto L_01BF;
    if ((uint16_t)(src_off) == (uint16_t)(0U)) goto L_01BF;
    acc = rs232_rx_exec_routine(mode_arg, flags_arg);
    src_off = (uint16_t)(acc);
    if ((int16_t)(src_off) < (int16_t)(0x61U)) goto L_01AB;
    if ((int16_t)(src_off) > (int16_t)(0x7AU)) goto L_01AB;
    src_off = (uint16_t)((uint16_t)(src_off) - (uint16_t)(0x20U));
L_01AB:
    dst_off = (uint16_t)(saved_val);
    saved_val = (uint16_t)((uint16_t)(saved_val) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(frame_bp));
    data_seg = (uint16_t)(stack_seg);
    mem_wr16(data_seg, (uint16_t)(dst_off - 0x50U), (uint16_t)(src_off));
    entry_seg = (uint16_t)((uint16_t)(entry_seg) + 1U);
    goto L_016A;
L_01BF:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x14U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x14U) + 2U));
    acc = (uint16_t)(entry_seg);
    if ((int16_t)(acc) < (int16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)))) goto L_01F4;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(9U));
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x14U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x14U) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, base));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x6U), (uint16_t)(acc));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U))) == (uint16_t)(0U)) goto L_01E8;
    acc = (uint16_t)(state_val);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x364U), (uint16_t)(acc));
L_01E8:
    loop_idx = (uint16_t)(1U);
    acc = (uint16_t)(saved_val);
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    work_word = (uint16_t)(acc);
L_01F4:
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
    acc = (uint16_t)(state_val);
    if ((int16_t)(acc) > (int16_t)(tmp_word)) goto L_0220;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9D84U, 0x39EU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U))));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x18U)));
    retry_cnt = (uint16_t)(acc);
    match_flag = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x14U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x14U) + 2U));
    acc = (uint16_t)(entry_seg);
    if ((int16_t)(acc) < (int16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)))) goto L_022D;
    goto L_0272;
L_0220:
    acc = (uint16_t)(state_val);
    if ((int16_t)(acc) > (int16_t)(tmp_word)) goto L_022B;
    goto L_016A;
L_022B:
    goto L_0272;
L_022D:
    if ((int16_t)(entry_seg) <= (int16_t)(1U)) goto L_0220;
    cur_val = (uint16_t)(1U);
L_0238:
    acc = (uint16_t)(cur_val);
    if ((int16_t)(acc) >= (int16_t)(entry_seg)) goto L_026A;
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(frame_bp));
    data_seg = (uint16_t)(stack_seg);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off - 0x50U)));
    field_off = (uint16_t)(acc);
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x14U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x14U) + 2U));
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x6U))));
    data_seg = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x8U)));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    if ((uint16_t)(acc) != (uint16_t)(field_off)) goto L_026A;
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_0238;
L_026A:
    acc = (uint16_t)(cur_val);
    if ((uint16_t)(acc) == (uint16_t)(entry_seg)) goto L_0220;
L_0272:
    if ((uint16_t)(loop_idx) == (uint16_t)(0U)) goto L_02C8;
    acc = (uint16_t)(saved_val);
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    cur_val = (uint16_t)(acc);
L_027F:
    acc = (uint16_t)(cur_val);
    if ((int16_t)(acc) <= (int16_t)(work_word)) goto L_02B0;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U))) - 1U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U)));
    field_off = (uint16_t)(acc);
    dst_off = (uint16_t)(field_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mode_arg));
    base = (uint16_t)(cur_val);
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(frame_bp));
    extra_seg = (uint16_t)(stack_seg);
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base - 0x50U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(acc));
    cur_val = (uint16_t)((uint16_t)(cur_val) - 1U);
    goto L_027F;
L_02B0:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U))) - 1U));
    base = (uint16_t)(mode_arg);
    dst_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + 0x16U)));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(base));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(src_off));
L_02C3:
    acc = (uint16_t)(0U);
    goto L_0397;
L_02C8:
    acc = (uint16_t)(saved_val);
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    cur_val = (uint16_t)(acc);
L_02CF:
    acc = (uint16_t)(cur_val);
    if ((int16_t)(acc) < (int16_t)(work_word)) goto L_0300;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U))) - 1U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U)));
    field_off = (uint16_t)(acc);
    dst_off = (uint16_t)(field_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mode_arg));
    base = (uint16_t)(cur_val);
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(frame_bp));
    extra_seg = (uint16_t)(stack_seg);
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base - 0x50U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(acc));
    cur_val = (uint16_t)((uint16_t)(cur_val) - 1U);
    goto L_02CF;
L_0300:
    acc = (uint16_t)(res_code);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0x41U));
    if ((uint16_t)(acc) > (uint16_t)(0xCU)) goto L_0380;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_0354;
        case 1U: goto L_035F;
        case 2U: goto L_036A;
        case 3U: goto L_0375;
        case 4U: goto L_0380;
        case 5U: goto L_0380;
        case 6U: goto L_0380;
        case 7U: goto L_0380;
        case 8U: goto L_0380;
        case 9U: goto L_0380;
        case 10U: goto L_0380;
        case 11U: goto L_0380;
        case 12U: goto L_0349;
        default: break;
    }
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + 0x3U))));
    if ((uint16_t)(base) != (uint16_t)(0U)) goto L_031F;
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off))) + (uint8_t)(0x80U)));
L_031F:
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off - 0x7FFDU))));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off - 0x7FFDU))));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off - 0x7FFDU))));
    count = (uint16_t)((uint16_t)(count) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + dst_off + 0x3U))));
L_032E:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(7U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    base = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    extra_seg = mem_rd16(data_seg, (uint16_t)((uint16_t)(dst_off + 0x6U) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0xEU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x6U), (uint16_t)(acc));
    goto L_02C3;
L_0349:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x254U), (uint16_t)(1U));
    goto L_032E;
L_0354:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x254U), (uint16_t)(2U));
    goto L_032E;
L_035F:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x254U), (uint16_t)(3U));
    goto L_032E;
L_036A:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x254U), (uint16_t)(4U));
    goto L_032E;
L_0375:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x254U), (uint16_t)(5U));
    goto L_032E;
L_0380:
    acc = gpib_parse_handle_operation_init(mode_arg, flags_arg, idx_arg);
L_0397:
    (void)match_flag;
    (void)retry_cnt;
    (void)active_id;
    (void)field_seg;
    return acc;
}

/**
 * @brief Gpib command parser: Compute 80287 floating-point parameter value
 * @address 9DBE:0000 (phys 0x9DBE0, 1136 bytes)
 */
uint16_t gpib_parse_calc_fpu_value(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9DBEU;
    uint16_t extra_seg = 0x9DBEU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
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
    (void)idx_arg;

    src_off = (uint16_t)(val_arg);
    acc = (uint16_t)(0U);
    tmp_word = (uint16_t)(acc);
    entry_seg = (uint16_t)(acc);
    byte_val = (uint16_t)(acc);
    retry_cnt = (uint16_t)(acc);
    res_code = (uint16_t)(6U);
L_001E:
    if ((uint16_t)(src_off) != (uint16_t)(0x30U)) goto L_0035;
    acc = rs232_rx_exec_routine(mode_arg, flags_arg);
    src_off = (uint16_t)(acc);
    goto L_001E;
L_0035:
    if ((uint16_t)(src_off) != (uint16_t)(0x2EU)) goto L_005C;
    field_seg = (uint16_t)(1U);
L_003F:
    acc = rs232_rx_exec_routine(mode_arg, flags_arg);
    src_off = (uint16_t)(acc);
    if ((uint16_t)(acc) != (uint16_t)(0x30U)) goto L_0061;
    retry_cnt = (uint16_t)((uint16_t)(retry_cnt) - 1U);
    byte_val = (uint16_t)((uint16_t)(byte_val) - 1U);
    goto L_003F;
L_005C:
    field_seg = (uint16_t)(0U);
L_0061:
    dst_off = (uint16_t)(src_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9DBEU, 0x470U)));
    data_seg = (uint16_t)(mem_rd16(0x9DBEU, 0x472U));
    if (((mem_rd8(data_seg, dst_off)) & (8U)) != 0U) goto L_007B;
    if ((uint16_t)(src_off) == (uint16_t)(0x2EU)) goto L_007B;
    goto L_01A0;
L_007B:
    if ((uint16_t)(src_off) != (uint16_t)(0x2EU)) goto L_0083;
    goto L_0192;
L_0083:
    if ((uint16_t)(res_code) == (uint16_t)(6U)) goto L_008C;
    goto L_010D;
L_008C:
    if ((uint16_t)(tmp_word) < (uint16_t)(0x1999U)) goto L_009F;
    if ((uint16_t)(tmp_word) != (uint16_t)(0x1999U)) goto L_00B1;
    if ((int16_t)(src_off) >= (int16_t)(0x36U)) goto L_00B1;
L_009F:
    acc = (uint16_t)(tmp_word);
    { uint32_t prod = (uint32_t)acc * (uint32_t)(mem_rd16(0x9DBEU, 0x474U)); acc = (uint16_t)prod; hi_word = (uint16_t)(prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(src_off));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xFFD0U));
    tmp_word = (uint16_t)(acc);
    goto L_00E9;
L_00B1:
    acc = (uint16_t)(src_off);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0x30U));
    acc = fpu_load_i16(acc);
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x3CU), fpu_pop());
    acc = fpu_load_u16(tmp_word);
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x34U), fpu_pop());
    fpu_wait();
    fpu_push((double)(int16_t)(mem_rd16(0x9DBEU, 0x474U)));
    fpu_wait();
    fpu_set_top(fpu_top() * fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x34U)));
    fpu_wait();
    fpu_set_top(fpu_top() + fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x3CU)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x10U), fpu_pop());
    res_code = (uint16_t)(4U);
L_00E9:
    entry_seg = (uint16_t)((uint16_t)(entry_seg) + 1U);
    if ((uint16_t)(field_seg) == (uint16_t)(0U)) goto L_0108;
    retry_cnt = (uint16_t)((uint16_t)(retry_cnt) - 1U);
L_00F5:
    acc = rs232_rx_exec_routine(mode_arg, flags_arg);
    src_off = (uint16_t)(acc);
    goto L_0061;
L_0108:
    byte_val = (uint16_t)((uint16_t)(byte_val) + 1U);
    goto L_00F5;
L_010D:
    if ((int16_t)(entry_seg) >= (int16_t)(0xFU)) goto L_0139;
    acc = (uint16_t)(src_off);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0x30U));
    acc = fpu_load_i16(acc);
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x34U), fpu_pop());
    fpu_wait();
    fpu_push((double)(int16_t)(mem_rd16(0x9DBEU, 0x474U)));
    fpu_wait();
    fpu_set_top(fpu_top() * fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x10U)));
    fpu_wait();
    fpu_set_top(fpu_top() + fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x34U)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x10U), fpu_pop());
    goto L_00E9;
L_0139:
    if ((uint16_t)(entry_seg) != (uint16_t)(0xFU)) goto L_016E;
    if ((int16_t)(src_off) <= (int16_t)(0x34U)) goto L_0152;
    fpu_wait();
    fpu_push(fpu_rd_f64(0x9DBEU, 0x476U));
    fpu_wait();
    fpu_set_top(fpu_top() + fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x10U)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x10U), fpu_pop());
L_0152:
    if ((uint16_t)(field_seg) != (uint16_t)(0U)) goto L_0169;
    fpu_wait();
    fpu_push((double)(int16_t)(mem_rd16(0x9DBEU, 0x474U)));
    fpu_wait();
    fpu_set_top(fpu_top() * fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x10U)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x10U), fpu_pop());
    byte_val = (uint16_t)((uint16_t)(byte_val) + 1U);
L_0169:
    entry_seg = (uint16_t)((uint16_t)(entry_seg) + 1U);
    goto L_00F5;
L_016E:
    if ((uint16_t)(field_seg) != (uint16_t)(0U)) goto L_00F5;
    if ((int16_t)(byte_val) >= (int16_t)(0x12CU)) goto L_018C;
    fpu_wait();
    fpu_push((double)(int16_t)(mem_rd16(0x9DBEU, 0x474U)));
    fpu_wait();
    fpu_set_top(fpu_top() * fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x10U)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x10U), fpu_pop());
    goto L_0108;
L_018C:
    acc = (uint16_t)(0x9AU);
    goto L_046A;
L_0192:
    if ((uint16_t)(field_seg) != (uint16_t)(0U)) goto L_01A0;
    field_seg = (uint16_t)(1U);
    goto L_00F5;
L_01A0:
    saved_val = (uint16_t)(0U);
    field_off = (uint16_t)(0U);
    if ((uint16_t)(src_off) == (uint16_t)(0x45U)) goto L_01B7;
    if ((uint16_t)(src_off) == (uint16_t)(0x65U)) goto L_01B7;
    goto L_027F;
L_01B7:
    entry_off = (uint16_t)(src_off);
    field_off = (uint16_t)((uint16_t)(field_off) + 1U);
    match_flag = (uint16_t)(1U);
    acc = rs232_rx_exec_routine(mode_arg, flags_arg);
    src_off = (uint16_t)(acc);
    if ((uint16_t)(src_off) != (uint16_t)(0x2BU)) goto L_01EF;
    loop_idx = (uint16_t)(src_off);
    field_off = (uint16_t)((uint16_t)(field_off) + 1U);
    acc = rs232_rx_exec_routine(mode_arg, flags_arg);
    src_off = (uint16_t)(acc);
    goto L_020F;
L_01EF:
    if ((uint16_t)(src_off) != (uint16_t)(0x2DU)) goto L_020F;
    loop_idx = (uint16_t)(src_off);
    field_off = (uint16_t)((uint16_t)(field_off) + 1U);
    acc = rs232_rx_exec_routine(mode_arg, flags_arg);
    src_off = (uint16_t)(acc);
    match_flag = (uint16_t)(0xFFFFU);
L_020F:
    dst_off = (uint16_t)(src_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9DBEU, 0x470U)));
    data_seg = (uint16_t)(mem_rd16(0x9DBEU, 0x472U));
    if (((mem_rd8(data_seg, dst_off)) & (8U)) == 0U) goto L_0256;
    if ((int16_t)(saved_val) < (int16_t)(0xCCBU)) goto L_022B;
    goto L_018C;
L_022B:
    acc = (uint16_t)(saved_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9DBEU, 0x474U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(src_off);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(dst_off));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0x30U));
    saved_val = (uint16_t)(acc);
    acc = rs232_rx_exec_routine(mode_arg, flags_arg);
    src_off = (uint16_t)(acc);
    field_off = (uint16_t)(0U);
    goto L_020F;
L_0256:
    acc = (uint16_t)(saved_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(match_flag); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    saved_val = (uint16_t)(acc);
    if ((uint16_t)(res_code) != (uint16_t)(6U)) goto L_027F;
    if ((uint16_t)(field_off) != (uint16_t)(0U)) goto L_027F;
    res_code = (uint16_t)(4U);
    acc = fpu_load_u16(tmp_word);
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x10U), fpu_pop());
L_027F:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U))) - 1U));
    base = (uint16_t)(mode_arg);
    dst_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + 0x16U)));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(base));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(src_off));
    acc = (uint16_t)(field_off);
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    active_id = (uint16_t)(acc);
L_0299:
    if ((int16_t)(active_id) < (int16_t)(0U)) goto L_02C8;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U))) - 1U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U)));
    delta_val = (uint16_t)(acc);
    dst_off = (uint16_t)(delta_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mode_arg));
    base = (uint16_t)(active_id);
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(frame_bp));
    extra_seg = (uint16_t)(stack_seg);
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base - 0x16U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(acc));
    active_id = (uint16_t)((uint16_t)(active_id) - 1U);
    goto L_0299;
L_02C8:
    if ((uint16_t)(res_code) != (uint16_t)(6U)) goto L_034C;
    if ((uint16_t)(retry_cnt) != (uint16_t)(0U)) goto L_034C;
    if ((uint16_t)(cmd_arg) != (uint16_t)(0U)) goto L_0302;
    if ((uint16_t)(field_seg) != (uint16_t)(0U)) goto L_0302;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(6U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    base = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    extra_seg = mem_rd16(data_seg, (uint16_t)((uint16_t)(dst_off + 0x6U) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0xCU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x6U), (uint16_t)(acc));
    acc = (uint16_t)(tmp_word);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x254U), (uint16_t)(acc));
    goto L_0468;
L_0302:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(4U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    base = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    extra_seg = mem_rd16(data_seg, (uint16_t)((uint16_t)(dst_off + 0x6U) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x8U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x6U), (uint16_t)(acc));
    if ((uint16_t)(cmd_arg) != (uint16_t)(0U)) goto L_033B;
    acc = fpu_load_u16(tmp_word);
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x34U), fpu_pop());
    fpu_wait();
    fpu_push((double)(int16_t)(mem_rd16(0x9DBEU, 0x47EU)));
    fpu_wait();
    fpu_set_top(fpu_top() * fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x34U)));
    goto L_0346;
L_033B:
    acc = fpu_load_u16(tmp_word);
L_0346:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    goto L_0463;
L_034C:
    acc = (uint16_t)(byte_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(saved_val));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    work_word = (uint16_t)(acc);
    if ((int16_t)(work_word) <= (int16_t)(0xFED4U)) goto L_0364;
    if ((int16_t)(work_word) < (int16_t)(0x12CU)) goto L_03AD;
L_0364:
    fpu_wait();
    fpu_push((double)(int16_t)(mem_rd16(0x9DBEU, 0x480U)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x34U), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x10U)));
    acc = fpu_push_double();
    acc = common_rom_f9e6_0078_fn();
    fpu_wait();
    fpu_wait(); /* fiadd word ptr [bp - 0x1a] */
    fpu_wait();
    fpu_wait(); /* fiadd word ptr [bp - 0x20] */
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x8U), fpu_top());
    fpu_wait();
    acc = fpu_cmp(fpu_top(), fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x34U)));
    (void)fpu_pop();
    acc = fpu_status_to_flags();
    if (acc != 0U) goto L_0399;
    goto L_018C;
L_0399:
    fpu_wait();
    fpu_push((double)(int16_t)(mem_rd16(0x9DBEU, 0x482U)));
    fpu_wait();
    acc = fpu_cmp(fpu_top(), fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    (void)fpu_pop();
    acc = fpu_status_to_flags();
    if (acc != 0U) goto L_03AD;
    goto L_018C;
L_03AD:
    if ((uint16_t)(res_code) != (uint16_t)(6U)) goto L_03C2;
    acc = fpu_load_u16(tmp_word);
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x10U), fpu_pop());
L_03C2:
    acc = (uint16_t)(retry_cnt);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(saved_val));
L_03C8:
    next_idx = (uint16_t)(acc);
L_03CB:
    if ((int16_t)(next_idx) < (int16_t)(0U)) goto L_03D7;
    if ((int16_t)(next_idx) <= (int16_t)(0x14U)) goto L_0407;
L_03D7:
    if ((int16_t)(next_idx) <= (int16_t)(0U)) goto L_03F3;
    fpu_wait();
    fpu_push(fpu_rd_f64(0x9DBEU, 0x5CCU));
    fpu_wait();
    fpu_set_top(fpu_top() * fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x10U)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x10U), fpu_pop());
    acc = (uint16_t)(next_idx);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0x14U));
    goto L_03C8;
L_03F3:
    fpu_wait();
    fpu_push(fpu_rd_f64(0x9DBEU, 0x524U));
    fpu_wait();
    fpu_set_top(fpu_top() * fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x10U)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x10U), fpu_pop());
    next_idx = (uint16_t)((uint16_t)(next_idx) + (uint16_t)(0x14U));
    goto L_03CB;
L_0407:
    if ((int16_t)(next_idx) <= (int16_t)(0U)) goto L_041C;
    dst_off = (uint16_t)(next_idx);
    SET_LO(count, 3U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    fpu_wait();
    fpu_push(fpu_rd_f64(0x9DBEU, (uint16_t)(dst_off + 0x52CU)));
    goto L_042B;
L_041C:
    dst_off = (uint16_t)(next_idx);
    dst_off = (uint16_t)(0U - (uint16_t)(dst_off));
    SET_LO(count, 3U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    fpu_wait();
    fpu_push(fpu_rd_f64(0x9DBEU, (uint16_t)(dst_off + 0x484U)));
L_042B:
    fpu_wait();
    fpu_set_top(fpu_top() * fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x10U)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x10U), fpu_pop());
    if ((uint16_t)(cmd_arg) != (uint16_t)(0U)) goto L_0447;
    fpu_wait();
    fpu_push((double)(int16_t)(mem_rd16(0x9DBEU, 0x47EU)));
    fpu_wait();
    fpu_set_top(fpu_top() * fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x10U)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x10U), fpu_pop());
L_0447:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(4U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    base = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    extra_seg = mem_rd16(data_seg, (uint16_t)((uint16_t)(dst_off + 0x6U) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x8U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x6U), (uint16_t)(acc));
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x10U)));
L_0463:
    fpu_wait();
    fpu_wr_f64(data_seg, (uint16_t)(dst_off + 0x2D6U), fpu_pop());
L_0468:
    acc = (uint16_t)(0U);
L_046A:
    (void)hi_word;
    (void)loop_idx;
    (void)entry_off;
    return acc;
}

/**
 * @brief Gpib event/status reporter: Execute extended subsystem routine
 * @address 9E1C:01B0 (phys 0x9E370, 258 bytes)
 */
uint16_t gpib_evt_exec_routine(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x9E1CU;
    uint16_t extra_seg = 0x9E1CU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x3A0U)));
    state_val = (uint16_t)(acc);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3A0U), (uint16_t)(1U));
L_01C8:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    if ((uint16_t)(acc) == (uint16_t)(0xBU)) goto L_022D;
    if ((uint16_t)(acc) == (uint16_t)(0xAU)) goto L_022D;
L_01D8:
    acc = rs232_rx_exec_routine(mode_arg, flags_arg);
    dst_off = (uint16_t)(acc);
    src_off = (uint16_t)(dst_off);
    if (((dst_off) & (0xFF80U)) != 0U) goto L_0202;
    dst_off = (uint16_t)(src_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x9E1CU, 0x2F6U)));
    data_seg = (uint16_t)(mem_rd16(0x9E1CU, 0x2F8U));
    if (((mem_rd8(data_seg, dst_off)) & (3U)) != 0U) goto L_01D8;
L_0202:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U))) - 1U));
    base = (uint16_t)(mode_arg);
    dst_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + 0x16U)));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(base));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(src_off));
    acc = gpib_parse_dispatch_state_init(base, flags_arg, mem_rd16(0x9E1CU, 0x2FAU), mem_rd16(0x9E1CU, 0x2FCU));
    goto L_01C8;
L_022D:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(state_val);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3A0U), (uint16_t)(acc));
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x3A2U)));
    data_seg = mem_rd16(extra_seg, (uint16_t)((uint16_t)(base + 0x3A2U) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0291;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    if ((uint16_t)(acc) != (uint16_t)(0xAU)) goto L_0291;
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0260;
    dst_off = (uint16_t)(mem_rd16(0x9E1CU, 0x2FEU));
    data_seg = mem_rd16(0x9E1CU, (uint16_t)(0x2FEU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_0291;
L_0260:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U)));
    cur_val = (uint16_t)(acc);
L_0269:
    if ((int16_t)(cur_val) >= (int16_t)(0x11EU)) goto L_0291;
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mode_arg));
    data_seg = (uint16_t)(flags_arg);
    acc = common_rom_ec72_0000_fn(mode_arg, flags_arg, mem_rd16(data_seg, (uint16_t)(dst_off + 0x18U)));
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_0269;
L_0291:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x398U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x39AU), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x396U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x39CU), (uint16_t)(0U));
    return acc;
}

/**
 * @brief Gpib event/status reporter: Process subsystem entry/record
 * @address 9E1C:02B2 (phys 0x9E472, 48 bytes)
 */
uint16_t gpib_evt_process_entry(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    acc = (uint16_t)(idx_arg);
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(0U);
    SET_LO(cur_val, 0U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = gpib_report_event(mode_arg, flags_arg, acc, stack_seg);
    (void)state_val;
    return acc;
}

/**
 * @brief Gpib event/status reporter: Execute subsystem operation
 * @address A619:0000 (phys 0xA6190, 85 bytes)
 */
uint16_t gpib_evt_handle_operation(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA619U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)flags_arg;

    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)(0U - (uint16_t)(acc));
    src_off = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x39AU))) != (uint16_t)(0U)) goto L_0020;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x378U), (uint16_t)(src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x360U), (uint16_t)(src_off));
    goto L_0051;
L_0020:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x39AU)));
    if ((uint16_t)(acc) != (uint16_t)(0xD8EDU)) goto L_0032;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x37CU), (uint16_t)(src_off));
    goto L_004B;
L_0032:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU))) == (uint16_t)(0U)) goto L_0041;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x36CU), (uint16_t)(src_off));
    goto L_0048;
L_0041:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x37AU), (uint16_t)(src_off));
L_0048:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
L_004B:
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x39AU), (uint16_t)(0U));
L_0051:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    return acc;
}

/**
 * @brief Gpib event/status reporter: Dispatch operation via switch jump table
 * @address A619:0055 (phys 0xA61E5, 653 bytes)
 */
uint16_t gpib_evt_dispatch_state(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA619U;
    uint16_t extra_seg = 0xA619U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t stack_sp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(2U));
    if ((uint16_t)(acc) <= (uint16_t)(5U)) goto L_006E;
    goto L_02DC;
L_006E:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_0083;
        case 1U: goto L_0083;
        case 2U: goto L_013B;
        case 3U: goto L_0083;
        case 4U: goto L_00A6;
        case 5U: goto L_025E;
        default: break;
    }
    mem_wr16(data_seg, (uint16_t)(base + src_off), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off))) + (uint16_t)(0U)));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off))) + (uint8_t)(HI_BYTE(base))));
    mem_wr16(stack_seg, (uint16_t)(frame_bp + dst_off - 0x5A00U), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off - 0x5A00U))) + (uint16_t)(acc)));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + 0x2U), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + 0x2U))) + (uint8_t)(LO_BYTE(base))));
L_0083:
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x254U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x394U), (uint16_t)(acc));
    acc = (uint16_t)(mode_arg);
    hi_word = (uint16_t)(flags_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x256U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x390U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x392U), (uint16_t)(hi_word));
    goto L_02DC;
L_00A6:
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x254U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x36AU), (uint16_t)(acc));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU))) == (uint16_t)(0U)) goto L_00BE;
    goto L_02DC;
L_00BE:
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x39CU))) != (uint16_t)(0U)) goto L_00E5;
    base = (uint16_t)(mode_arg);
    dst_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + 0x398U)));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(base));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x254U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x380U), (uint16_t)(acc));
    dst_off = (uint16_t)(mode_arg);
L_00DC:
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x398U), (uint16_t)(0U));
    goto L_02DC;
L_00E5:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x39CU)));
    if ((uint16_t)(acc) != (uint16_t)(0xD8E7U)) goto L_011B;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x39CU), (uint16_t)(0U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x254U)));
    if ((uint16_t)(acc) > (uint16_t)(0x7FFFU)) goto L_010F;
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x254U)));
L_0108:
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x37EU), (uint16_t)(acc));
    goto L_02DC;
L_010F:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x37EU), (uint16_t)(0x7FFFU));
    goto L_02DC;
L_011B:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x39CU), (uint16_t)(0U));
    acc = fpu_load_u16(mem_rd16(data_seg, (uint16_t)(dst_off + 0x254U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
L_0133:
    fpu_wait();
    fpu_wr_f64(data_seg, (uint16_t)(dst_off + 0x384U), fpu_pop());
    goto L_02DC;
L_013B:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x39CU)));
    if ((uint16_t)(acc) != (uint16_t)(0xD8EFU)) goto L_0154;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x39CU), (uint16_t)(0U));
    fpu_wait();
    fpu_push(fpu_rd_f64(data_seg, (uint16_t)(dst_off + 0x2D6U)));
    goto L_0133;
L_0154:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x39CU)));
    if ((uint16_t)(acc) != (uint16_t)(0xD8E7U)) goto L_01CC;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x39CU), (uint16_t)(0U));
    fpu_wait();
    fpu_push((double)(int16_t)(mem_rd16(0xA619U, 0x3A8U)));
    fpu_wait();
    acc = fpu_cmp(fpu_top(), fpu_rd_f64(data_seg, (uint16_t)(dst_off + 0x2D6U)));
    (void)fpu_pop();
    acc = fpu_status_to_flags();
    if (acc != 0U) goto L_01A8;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    fpu_wait();
    fpu_push((double)(int16_t)(mem_rd32(0xA619U, 0x3AAU)));
    fpu_wait();
    acc = fpu_cmp(fpu_top(), fpu_rd_f64(data_seg, (uint16_t)(dst_off + 0x2D6U)));
    (void)fpu_pop();
    acc = fpu_status_to_flags();
    if (acc != 0U) goto L_01A8;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    fpu_wait();
    fpu_push(fpu_rd_f64(data_seg, (uint16_t)(dst_off + 0x2D6U)));
    acc = fpu_push_double();
    acc = fpu_trunc_to_int();
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    goto L_0108;
L_01A8:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    fpu_wait();
    fpu_push((double)(int16_t)(mem_rd16(0xA619U, 0x3A8U)));
    fpu_wait();
    acc = fpu_cmp(fpu_top(), fpu_rd_f64(data_seg, (uint16_t)(dst_off + 0x2D6U)));
    (void)fpu_pop();
    acc = fpu_status_to_flags();
    if (acc != 0U) goto L_01C0;
    goto L_010F;
L_01C0:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x37EU), (uint16_t)(0x8000U));
    goto L_02DC;
L_01CC:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    fpu_wait();
    fpu_push((double)(int16_t)(mem_rd32(0xA619U, 0x3AEU)));
    fpu_wait();
    acc = fpu_cmp(fpu_top(), fpu_rd_f64(data_seg, (uint16_t)(dst_off + 0x2D6U)));
    (void)fpu_pop();
    acc = fpu_status_to_flags();
    if (acc != 0U) goto L_0222;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    fpu_wait();
    fpu_push(0.0);
    fpu_wait();
    acc = fpu_cmp(fpu_top(), fpu_rd_f64(data_seg, (uint16_t)(dst_off + 0x2D6U)));
    (void)fpu_pop();
    acc = fpu_status_to_flags();
    if (acc != 0U) goto L_0222;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x398U)));
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(dst_off));
    hi_word = (uint16_t)(flags_arg);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    fpu_wait();
    fpu_push(fpu_rd_f64(data_seg, (uint16_t)(dst_off + 0x2D6U)));
    acc = fpu_push_double();
    acc = common_rom_f9ca_00a6_fn();
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x380U), (uint16_t)(acc));
    goto L_0258;
L_0222:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    fpu_wait();
    fpu_push(0.0);
    fpu_wait();
    acc = fpu_cmp(fpu_top(), fpu_rd_f64(data_seg, (uint16_t)(dst_off + 0x2D6U)));
    (void)fpu_pop();
    acc = fpu_status_to_flags();
    if (acc != 0U) goto L_0247;
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_off + 0x398U)));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x380U), (uint16_t)(0U));
    goto L_0258;
L_0247:
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_off + 0x398U)));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x380U), (uint16_t)(0xFFFFU));
L_0258:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    goto L_00DC;
L_025E:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x254U)));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    if ((uint16_t)(acc) > (uint16_t)(4U)) goto L_02B3;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 1U: goto L_0289;
        case 2U: goto L_0294;
        case 3U: goto L_029F;
        case 4U: goto L_02AA;
        default: break;
    }
    if ((int16_t)(acc) <= (int16_t)(0U)) goto L_0278;
    mem_wr16(stack_seg, (uint16_t)(frame_bp + src_off), (uint16_t)(acc));
L_0278:
    { uint16_t swap_tmp = (uint16_t)(stack_sp); stack_sp = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    SET_LO(base, (uint8_t)(LO_BYTE(base)) + (uint8_t)(mem_rd8(data_seg, (uint16_t)(base - 0x55FEU))));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(HI_BYTE(count)));
    if ((int8_t)(LO_BYTE(acc)) <= (int8_t)(0U)) return acc;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x368U), (uint16_t)(0xFFFFU));
    goto L_02B3;
L_0289:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x368U), (uint16_t)(7U));
    goto L_02B3;
L_0294:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x368U), (uint16_t)(0x27U));
    goto L_02B3;
L_029F:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x368U), (uint16_t)(0x47U));
    goto L_02B3;
L_02AA:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x368U), (uint16_t)(0x67U));
L_02B3:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU))) != (uint16_t)(0U)) goto L_02DC;
    base = (uint16_t)(mode_arg);
    dst_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + 0x396U)));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(base));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x368U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x38CU), (uint16_t)(acc));
    dst_off = (uint16_t)(mode_arg);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x396U), (uint16_t)(0U));
L_02DC:
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Gpib event/status reporter: Execute subsystem operation (init)
 * @address A619:02E2 (phys 0xA6472, 108 bytes)
 */
uint16_t gpib_evt_handle_operation_init(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA619U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x360U), (uint16_t)(0xFFFDU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_030B;
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x360U));
    acc = common_rom_ef35_0000_fn(acc, flags_arg);
    goto L_034A;
L_030B:
    dst_off = (uint16_t)(mem_rd16(0xA619U, 0x3B2U));
    data_seg = mem_rd16(0xA619U, (uint16_t)(0x3B2U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x360U));
    acc = common_rom_e673_0123_fn(acc, flags_arg);
    dst_off = (uint16_t)(mem_rd16(0xA619U, 0x3B2U));
    data_seg = mem_rd16(0xA619U, (uint16_t)(0x3B2U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_034A;
    acc = gpib_evt_handle_operation_reset(mem_rd16(data_seg, dst_off), mem_rd16(0xA619U, 0x3B6U), mem_rd16(0xA619U, 0x3B8U), mode_arg, flags_arg);
L_034A:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    return acc;
}

/**
 * @brief Gpib event/status reporter: Execute subsystem operation (reset)
 * @address A619:034E (phys 0xA64DE, 90 bytes)
 */
uint16_t gpib_evt_handle_operation_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA619U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    state_val = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
L_035D:
    if ((int16_t)(src_off) >= (int16_t)(mode_arg)) goto L_039F;
    if ((uint16_t)(state_val) != (uint16_t)(0U)) goto L_0384;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    cur_val = (uint16_t)(acc);
    if ((int16_t)(cur_val) < (int16_t)(0x1F4U)) goto L_037E;
    if ((int16_t)(cur_val) <= (int16_t)(0x257U)) goto L_0384;
L_037E:
    acc = (uint16_t)(cur_val);
    state_val = (uint16_t)(acc);
L_0384:
    acc = gpib_report_event(val_arg, cmd_arg, flags_arg, idx_arg);
    flags_arg = (uint16_t)((uint16_t)(flags_arg) + (uint16_t)(0xAU));
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_035D;
L_039F:
    acc = (uint16_t)(state_val);
    return acc;
}

/**
 * @brief Gpib command handler: Dispatch IPC/queue event via jump table
 * @address A655:0000 (phys 0xA6550, 4801 bytes)
 */
uint16_t gpib_cmd_dispatch_ipc_event(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA655U;
    uint16_t extra_seg = 0xA655U;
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
    uint16_t field_off = 0U;
    uint16_t field_seg = 0U;
    uint16_t byte_val = 0U;
    uint16_t next_idx = 0U;
    uint16_t delta_val = 0U;
    uint16_t bound_val = 0U;
    uint16_t chk_word = 0U;
    uint16_t slot_val = 0U;

    byte_val = (uint16_t)(0xF000U);
    field_seg = (uint16_t)(4U);
    src_off = (uint16_t)(0U);
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x3A2U)));
    data_seg = mem_rd16(extra_seg, (uint16_t)((uint16_t)(base + 0x3A2U) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_002D;
    acc = common_rom_ec72_0417_fn(base, flags_arg);
L_002D:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU))) != (uint16_t)(0U)) goto L_0039;
    goto L_062F;
L_0039:
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU))) != (uint16_t)(0U)) goto L_0047;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x362U), (uint16_t)(1U));
    goto L_0050;
L_0047:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x362U), (uint16_t)(0U));
L_0050:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    if ((uint16_t)(acc) != (uint16_t)(0xBU)) goto L_0063;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x366U), (uint16_t)(0U));
    goto L_006C;
L_0063:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x366U), (uint16_t)(1U));
L_006C:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x360U)));
    base = (uint16_t)(0x88U);
    count = (uint16_t)(0xB3U);
L_0079:
    base = (uint16_t)((uint16_t)(base) + 1U);
    base = (uint16_t)((uint16_t)(base) + 1U);
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_0079;
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(0xA655U, base))) goto L_0085;
    goto L_0586;
L_0085:
    switch (acc >> 1U) {
        case 2U: goto L_00C0;
        case 3U: goto L_00C1;
        case 6U: goto L_00C4;
        case 7U: goto L_00C5;
        case 9U: goto L_00D4;
        case 10U: goto L_00D5;
        default: break;
    }
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off))));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(0U));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(0xE00U));
    mem_wr8(data_seg, base, (uint8_t)((uint8_t)(mem_rd8(data_seg, base)) + (uint8_t)(LO_BYTE(count))));
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) + (uint8_t)(LO_BYTE(hi_word))));
    mem_wr8(data_seg, (uint16_t)(base + dst_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + dst_off))) + (uint8_t)(LO_BYTE(hi_word))));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + src_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off))) + (uint8_t)(LO_BYTE(hi_word))));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off))) + (uint8_t)(LO_BYTE(hi_word))));
    mem_wr8(data_seg, src_off, (uint8_t)((uint8_t)(mem_rd8(data_seg, src_off)) + (uint8_t)(LO_BYTE(hi_word))));
    mem_wr8(data_seg, dst_off, (uint8_t)((uint8_t)(mem_rd8(data_seg, dst_off)) + (uint8_t)(LO_BYTE(hi_word))));
    mem_wr8(data_seg, dst_off, (uint8_t)((uint8_t)(mem_rd8(data_seg, dst_off)) + (uint8_t)(HI_BYTE(acc))));
    mem_wr8(data_seg, base, (uint8_t)((uint8_t)(mem_rd8(data_seg, base)) + (uint8_t)(HI_BYTE(acc))));
    mem_wr8(data_seg, src_off, (uint8_t)((uint8_t)(mem_rd8(data_seg, src_off)) + (uint8_t)(HI_BYTE(hi_word))));
    mem_wr8(data_seg, dst_off, (uint8_t)((uint8_t)(mem_rd8(data_seg, dst_off)) + (uint8_t)(HI_BYTE(hi_word))));
    mem_wr8(data_seg, 0x4700U, (uint8_t)((uint8_t)(mem_rd8(data_seg, 0x4700U)) + (uint8_t)(HI_BYTE(hi_word))));
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) + (uint8_t)(LO_BYTE(count))));
    count = (uint16_t)((uint16_t)(count) - 1U);
    mem_wr8(stack_seg, (uint16_t)(frame_bp + src_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off))) + (uint8_t)(LO_BYTE(count))));
    base = (uint16_t)((uint16_t)(base) - 1U);
    mem_wr8(data_seg, src_off, (uint8_t)((uint8_t)(mem_rd8(data_seg, src_off)) + (uint8_t)(LO_BYTE(count))));
    frame_bp = (uint16_t)((uint16_t)(frame_bp) - 1U);
    mem_wr8(stack_seg, frame_bp, (uint8_t)((uint8_t)(mem_rd8(stack_seg, frame_bp)) + (uint8_t)(LO_BYTE(count))));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off))) + (uint8_t)(LO_BYTE(hi_word))));
L_00C0:
L_00C1:
    mem_wr8(data_seg, dst_off, (uint8_t)((uint8_t)(mem_rd8(data_seg, dst_off)) + (uint8_t)(LO_BYTE(hi_word))));
L_00C4:
L_00C5:
    mem_wr8(data_seg, base, (uint8_t)((uint8_t)(mem_rd8(data_seg, base)) + (uint8_t)(LO_BYTE(hi_word))));
    acc = (uint16_t)(src_off);
    mem_wr8(data_seg, (uint16_t)(base + dst_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + dst_off))) + (uint8_t)(LO_BYTE(base))));
    hi_word = (uint16_t)(stack_sp);
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off))) + (uint8_t)(LO_BYTE(base))));
    stack_sp = (uint16_t)(hi_word);
    mem_wr8(data_seg, dst_off, (uint8_t)((uint8_t)(mem_rd8(data_seg, dst_off)) + (uint8_t)(LO_BYTE(base))));
L_00D4:
    src_off = (uint16_t)(0U);
L_00D5:
    mem_wr8(data_seg, base, (uint8_t)((uint8_t)(mem_rd8(data_seg, base)) + (uint8_t)(LO_BYTE(base))));
    /* pushaw  */
    mem_wr8(data_seg, (uint16_t)(base + dst_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + dst_off))) + (uint8_t)(HI_BYTE(acc))));
    /* insw word ptr es:[di], dx */
    mem_wr8(stack_seg, frame_bp, (uint8_t)((uint8_t)(mem_rd8(stack_seg, frame_bp)) + (uint8_t)(HI_BYTE(count))));
    if ((uint8_t)(mem_rd8(stack_seg, frame_bp)) == (uint8_t)(0U)) goto L_00E2;
L_00E2:
    if ((uint8_t)(mem_rd8(stack_seg, frame_bp)) != (uint8_t)(0U)) goto L_00E4;
L_00E4:
    if ((uint8_t)(mem_rd8(stack_seg, frame_bp)) == 0U) goto L_00E6;
L_00E6:
    if ((uint8_t)(mem_rd8(stack_seg, frame_bp)) != 0U) goto L_00E8;
L_00E8:
    if ((int8_t)(mem_rd8(stack_seg, frame_bp)) < 0) goto L_00EA;
L_00EA:
    if ((int8_t)(mem_rd8(stack_seg, frame_bp)) >= 0) goto L_00EC;
L_00EC:
    /* jp 0xee */
    /* jnp 0xf0 */
    if ((int8_t)(mem_rd8(stack_seg, frame_bp)) < (int8_t)(0U)) goto L_00F2;
L_00F2:
    if ((int8_t)(mem_rd8(stack_seg, frame_bp)) >= (int8_t)(0U)) goto L_00F4;
L_00F4:
    if ((int8_t)(mem_rd8(stack_seg, frame_bp)) <= (int8_t)(0U)) goto L_00F6;
L_00F6:
    if ((int8_t)(mem_rd8(stack_seg, frame_bp)) > (int8_t)(0U)) goto L_00F8;
L_00F8:
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) + (uint8_t)(0x81U)));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + src_off - 0x7D00U), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off - 0x7D00U))) + (uint8_t)(LO_BYTE(acc))));
    mem_wr8(data_seg, (uint16_t)(src_off - 0x7B00U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(src_off - 0x7B00U))) + (uint8_t)(LO_BYTE(acc))));
    SET_LO(slot_val, (uint8_t)(LO_BYTE(slot_val)) + (uint8_t)(LO_BYTE(acc)));
    mem_wr8(data_seg, (uint16_t)(base + src_off - 0x7700U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off - 0x7700U))) + (uint8_t)(LO_BYTE(count))));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + src_off - 0x7500U), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off - 0x7500U))) + (uint8_t)(LO_BYTE(count))));
    mem_wr8(data_seg, (uint16_t)(src_off - 0x7300U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(src_off - 0x7300U))) + (uint8_t)(LO_BYTE(count))));
    SET_LO(chk_word, (uint8_t)(LO_BYTE(chk_word)) + (uint8_t)(LO_BYTE(count)));
    mem_wr8(data_seg, (uint16_t)(base + src_off - 0x6F00U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off - 0x6F00U))) + (uint8_t)(LO_BYTE(hi_word))));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + src_off - 0x6D00U), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off - 0x6D00U))) + (uint8_t)(LO_BYTE(hi_word))));
    mem_wr8(data_seg, (uint16_t)(src_off - 0x6B00U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(src_off - 0x6B00U))) + (uint8_t)(LO_BYTE(hi_word))));
    SET_LO(bound_val, (uint8_t)(LO_BYTE(bound_val)) + (uint8_t)(LO_BYTE(hi_word)));
    mem_wr8(data_seg, (uint16_t)(base + src_off - 0x6700U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off - 0x6700U))) + (uint8_t)(LO_BYTE(base))));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + src_off - 0x6500U), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off - 0x6500U))) + (uint8_t)(LO_BYTE(base))));
    mem_wr8(data_seg, (uint16_t)(src_off - 0x6300U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(src_off - 0x6300U))) + (uint8_t)(LO_BYTE(base))));
    SET_LO(delta_val, (uint8_t)(LO_BYTE(delta_val)) + (uint8_t)(LO_BYTE(base)));
    mem_wr8(data_seg, (uint16_t)(base + src_off - 0x5F00U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off - 0x5F00U))) + (uint8_t)(HI_BYTE(acc))));
    mem_wr8(data_seg, (uint16_t)(base + dst_off - 0x5600U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + dst_off - 0x5600U))) + (uint8_t)(HI_BYTE(count))));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off - 0x5400U), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off - 0x5400U))) + (uint8_t)(HI_BYTE(count))));
    mem_wr8(data_seg, (uint16_t)(dst_off - 0x5200U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off - 0x5200U))) + (uint8_t)(HI_BYTE(count))));
    mem_wr8(data_seg, (uint16_t)(base - 0x5000U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base - 0x5000U))) + (uint8_t)(HI_BYTE(count))));
    mem_wr8(data_seg, (uint16_t)(base + dst_off - 0x4E00U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + dst_off - 0x4E00U))) + (uint8_t)(HI_BYTE(hi_word))));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off - 0x4C00U), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off - 0x4C00U))) + (uint8_t)(HI_BYTE(hi_word))));
    mem_wr8(data_seg, (uint16_t)(dst_off - 0x4A00U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off - 0x4A00U))) + (uint8_t)(HI_BYTE(hi_word))));
    mem_wr8(data_seg, (uint16_t)(base - 0x4800U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base - 0x4800U))) + (uint8_t)(HI_BYTE(hi_word))));
    mem_wr8(data_seg, (uint16_t)(base + dst_off - 0x4600U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + dst_off - 0x4600U))) + (uint8_t)(HI_BYTE(base))));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off - 0x4400U), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off - 0x4400U))) + (uint8_t)(HI_BYTE(base))));
    mem_wr8(data_seg, (uint16_t)(dst_off - 0x4200U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off - 0x4200U))) + (uint8_t)(HI_BYTE(base))));
    mem_wr8(data_seg, (uint16_t)(base - 0x4000U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base - 0x4000U))) + (uint8_t)(HI_BYTE(base))));
    SET_LO(count, (uint8_t)(LO_BYTE(count)) + (uint8_t)(LO_BYTE(acc)));
    SET_LO(hi_word, (uint8_t)(LO_BYTE(hi_word)) + (uint8_t)(LO_BYTE(acc)));
    SET_LO(base, (uint8_t)(LO_BYTE(base)) + (uint8_t)(LO_BYTE(acc)));
    SET_HI(acc, (uint8_t)(HI_BYTE(acc)) + (uint8_t)(LO_BYTE(acc)));
    SET_HI(count, (uint8_t)(HI_BYTE(count)) + (uint8_t)(LO_BYTE(acc)));
    SET_LO(base, (uint8_t)(LO_BYTE(base)) + (uint8_t)(LO_BYTE(count)));
    SET_HI(acc, (uint8_t)(HI_BYTE(acc)) + (uint8_t)(LO_BYTE(hi_word)));
    SET_HI(count, (uint8_t)(HI_BYTE(count)) + (uint8_t)(LO_BYTE(hi_word)));
    SET_HI(hi_word, (uint8_t)(HI_BYTE(hi_word)) + (uint8_t)(LO_BYTE(hi_word)));
    SET_HI(base, (uint8_t)(HI_BYTE(base)) + (uint8_t)(LO_BYTE(hi_word)));
    SET_HI(count, (uint8_t)(HI_BYTE(count)) + (uint8_t)(LO_BYTE(base)));
    SET_HI(hi_word, (uint8_t)(HI_BYTE(hi_word)) + (uint8_t)(LO_BYTE(base)));
    SET_HI(base, (uint8_t)(HI_BYTE(base)) + (uint8_t)(LO_BYTE(base)));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(HI_BYTE(acc)));
    SET_LO(count, (uint8_t)(LO_BYTE(count)) + (uint8_t)(HI_BYTE(acc)));
    SET_LO(hi_word, (uint8_t)(LO_BYTE(hi_word)) + (uint8_t)(HI_BYTE(acc)));
    SET_LO(base, (uint8_t)(LO_BYTE(base)) + (uint8_t)(HI_BYTE(acc)));
    SET_HI(acc, (uint8_t)(HI_BYTE(acc)) + (uint8_t)(HI_BYTE(acc)));
    SET_HI(count, (uint8_t)(HI_BYTE(count)) + (uint8_t)(HI_BYTE(acc)));
    SET_HI(hi_word, (uint8_t)(HI_BYTE(hi_word)) + (uint8_t)(HI_BYTE(acc)));
    SET_HI(base, (uint8_t)(HI_BYTE(base)) + (uint8_t)(HI_BYTE(acc)));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(HI_BYTE(count)));
    SET_LO(count, (uint8_t)(LO_BYTE(count)) + (uint8_t)(HI_BYTE(count)));
    SET_LO(hi_word, (uint8_t)(LO_BYTE(hi_word)) + (uint8_t)(HI_BYTE(count)));
    SET_LO(base, (uint8_t)(LO_BYTE(base)) + (uint8_t)(HI_BYTE(count)));
    SET_HI(acc, (uint8_t)(HI_BYTE(acc)) + (uint8_t)(HI_BYTE(count)));
    SET_HI(count, (uint8_t)(HI_BYTE(count)) + (uint8_t)(HI_BYTE(count)));
    SET_HI(count, (uint8_t)(HI_BYTE(count)) + (uint8_t)(HI_BYTE(hi_word)));
    SET_LO(hi_word, (uint8_t)(LO_BYTE(hi_word)) + (uint8_t)(HI_BYTE(base)));
    SET_HI(acc, (uint8_t)(HI_BYTE(acc)) + (uint8_t)(HI_BYTE(base)));
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) + (uint8_t)(LO_BYTE(count))));
    mem_wr16(stack_seg, (uint16_t)(frame_bp + src_off), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + src_off))) + (uint16_t)(count)));
    mem_wr16(stack_seg, (uint16_t)(frame_bp + dst_off), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off))) + (uint16_t)(count)));
    mem_wr16(data_seg, src_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, src_off)) + (uint16_t)(count)));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + (uint16_t)(count)));
    mem_wr16(data_seg, 0xF01U, (uint16_t)((uint16_t)(mem_rd16(data_seg, 0xF01U)) + (uint16_t)(count)));
    mem_wr16(data_seg, (uint16_t)(base + src_off), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off))) + (uint16_t)(hi_word)));
    mem_wr16(data_seg, (uint16_t)(base + dst_off), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + dst_off))) + (uint16_t)(hi_word)));
    mem_wr16(stack_seg, (uint16_t)(frame_bp + src_off), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + src_off))) + (uint16_t)(hi_word)));
    mem_wr16(stack_seg, (uint16_t)(frame_bp + dst_off), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off))) + (uint16_t)(hi_word)));
    mem_wr16(data_seg, src_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, src_off)) + (uint16_t)(hi_word)));
    mem_wr16(data_seg, src_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, src_off)) + (uint16_t)(frame_bp)));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + (uint16_t)(frame_bp)));
    mem_wr16(data_seg, 0x3001U, (uint16_t)((uint16_t)(mem_rd16(data_seg, 0x3001U)) + (uint16_t)(frame_bp)));
    mem_wr16(data_seg, (uint16_t)(base + dst_off), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + dst_off))) + (uint16_t)(src_off)));
    mem_wr16(stack_seg, (uint16_t)(frame_bp + src_off), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + src_off))) + (uint16_t)(src_off)));
    mem_wr16(stack_seg, (uint16_t)(frame_bp + dst_off), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off))) + (uint16_t)(src_off)));
    mem_wr16(data_seg, src_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, src_off)) + (uint16_t)(src_off)));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + (uint16_t)(src_off)));
    mem_wr16(data_seg, 0x3701U, (uint16_t)((uint16_t)(mem_rd16(data_seg, 0x3701U)) + (uint16_t)(src_off)));
    mem_wr16(data_seg, (uint16_t)(base + src_off), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off))) + (uint16_t)(dst_off)));
    mem_wr16(data_seg, (uint16_t)(base + dst_off), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + dst_off))) + (uint16_t)(dst_off)));
    mem_wr16(stack_seg, (uint16_t)(frame_bp + src_off), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + src_off))) + (uint16_t)(dst_off)));
    mem_wr16(stack_seg, (uint16_t)(frame_bp + dst_off), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off))) + (uint16_t)(dst_off)));
    mem_wr16(data_seg, src_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, src_off)) + (uint16_t)(dst_off)));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + (uint16_t)(dst_off)));
    mem_wr16(data_seg, 0x3F01U, (uint16_t)((uint16_t)(mem_rd16(data_seg, 0x3F01U)) + (uint16_t)(dst_off)));
    mem_wr16(data_seg, (uint16_t)(base + src_off + 0x1U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off + 0x1U))) + (uint16_t)(acc)));
    count = (uint16_t)((uint16_t)(count) + 1U);
    mem_wr16(stack_seg, (uint16_t)(frame_bp + src_off + 0x1U), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + src_off + 0x1U))) + (uint16_t)(acc)));
    base = (uint16_t)((uint16_t)(base) + 1U);
    mem_wr16(data_seg, (uint16_t)(base + src_off + 0x7413U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off + 0x7413U))) + (uint16_t)(src_off)));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_off + 0x3U))));
    if ((uint16_t)(src_off) == (uint16_t)(0U)) return acc;
    if ((uint16_t)(src_off) == (uint16_t)(0U)) return acc;
    if ((uint16_t)(src_off) == (uint16_t)(0U)) return acc;
    if ((uint16_t)(src_off) == (uint16_t)(0U)) return acc;
    if ((uint16_t)(src_off) == (uint16_t)(0U)) return acc;
    if ((uint16_t)(src_off) == (uint16_t)(0U)) return acc;
    if ((uint16_t)(src_off) == (uint16_t)(0U)) return acc;
    if ((uint16_t)(src_off) == (uint16_t)(0U)) return acc;
    if ((uint16_t)(src_off) == (uint16_t)(0U)) return acc;
    if ((uint16_t)(src_off) == (uint16_t)(0U)) return acc;
    SET_HI(count, 3U);
    outb(0x0004U, (uint8_t)(LO_BYTE(acc)));
    /* hlt  */
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + src_off))));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xF4U));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off))));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x33U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x33U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x33U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x33U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x33U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x33U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x33U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x33U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x33U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x33U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x33U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x33U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x33U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x33U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x65U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x33U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x33U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x33U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x33U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x33U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x33U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x7AU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x57AU));
    if ((uint16_t)(acc) == (uint16_t)(0U)) return acc;
    if ((uint16_t)(acc) == (uint16_t)(0U)) return acc;
    /* jp 0x265 */
    /* jp 0x267 */
    /* jp 0x269 */
    /* jp 0x26b */
    /* jp 0x26d */
    /* jp 0x26f */
    /* hlt  */
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xF4U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xF4U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xF4U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xF4U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xF4U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xF4U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xF4U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xF4U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xF4U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xF4U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xF4U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xF4U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xF4U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xF4U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xF4U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x7AU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x57AU));
    /* jp 0x295 */
    /* jp 0x297 */
    /* jp 0x299 */
    /* jp 0x29b */
    /* jp 0x29d */
    /* jp 0x29f */
    /* jp 0x2a1 */
    /* jp 0x2a3 */
    /* jp 0x2a5 */
    /* jp 0x2a7 */
    if ((uint16_t)(acc) == (uint16_t)(0U)) return acc;
    if ((uint16_t)(acc) == (uint16_t)(0U)) return acc;
    mem_wr16(stack_seg, (uint16_t)(frame_bp + dst_off), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off))) + (uint16_t)(0x374U)));
    if ((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off))) == (uint16_t)(0U)) return acc;
    if ((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off))) == (uint16_t)(0U)) return acc;
    mem_wr16(stack_seg, (uint16_t)(frame_bp + dst_off), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off))) + (uint16_t)(0x381U)));
    if ((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off))) == (uint16_t)(0U)) return acc;
    if ((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off))) == (uint16_t)(0U)) return acc;
    if ((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off))) == (uint16_t)(0U)) return acc;
    if ((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off))) == (uint16_t)(0U)) return acc;
    if ((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off))) == (uint16_t)(0U)) return acc;
    if ((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off))) == (uint16_t)(0U)) return acc;
    if ((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off))) == (uint16_t)(0U)) return acc;
    if ((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off))) == (uint16_t)(0U)) return acc;
    if ((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off))) == (uint16_t)(0U)) return acc;
    if ((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off))) == (uint16_t)(0U)) return acc;
    if ((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off))) == (uint16_t)(0U)) return acc;
    if ((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off))) == (uint16_t)(0U)) return acc;
    mem_wr16(stack_seg, (uint16_t)(frame_bp + dst_off), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off))) + (uint16_t)(0x381U)));
    if ((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off))) == (uint16_t)(0U)) return acc;
    if ((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off))) == (uint16_t)(0U)) return acc;
    if ((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off))) == (uint16_t)(0U)) return acc;
    if ((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off))) == (uint16_t)(0U)) return acc;
    if ((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off))) == (uint16_t)(0U)) return acc;
    if ((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off))) == (uint16_t)(0U)) return acc;
    acc = (uint16_t)((uint16_t)(acc) ^ (uint16_t)(mem_rd16(data_seg, src_off)));
    if (1) return acc;
    (void)active_id;
    (void)res_code;
    (void)field_seg;
    return acc;
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x57U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x56U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_off - 0x43FCU))));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xBCU));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xBCU));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xBCU));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xBCU));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xBCU));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xBCU));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xBCU));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xBCU));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xBCU));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xBCU));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xBCU));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xBCU));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xBCU));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xBCU));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xBCU));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x74U));
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(acc));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x42U));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x55EU));
    stack_sp = (uint16_t)(0xBC04U);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x7AU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x57AU));
    /* jp 0x31f */
    /* jp 0x321 */
    /* insb byte ptr es:[di], dx */
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x57AU));
    acc = (uint16_t)((uint16_t)(acc) ^ (uint16_t)(mem_rd16(data_seg, src_off)));
    acc = (uint16_t)((uint16_t)(acc) ^ (uint16_t)(mem_rd16(data_seg, src_off)));
    acc = (uint16_t)((uint16_t)(acc) ^ (uint16_t)(mem_rd16(data_seg, src_off)));
    stack_sp = (uint16_t)(0x6704U);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x1704U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x25U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xE6U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x17U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x25U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x17U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x67U));
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off + 0x6703U))));
    mem_copy16(extra_seg, dst_off, data_seg, src_off, 1U);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x81U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x90U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x67U));
    count = (uint16_t)((uint16_t)(count) + (uint16_t)(idx_arg));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x441U));
    acc = common_rom_e9f5_0000_fn(mode_arg, flags_arg, acc);
L_0361:
    goto L_061D;
    acc = common_rom_e77c_0645_fn(mode_arg, flags_arg);
    goto L_0361;
    acc = common_rom_e77c_0506_fn(mode_arg, flags_arg);
    goto L_0361;
    acc = common_rom_e77c_0f61_fn(mode_arg, flags_arg);
    goto L_0361;
    acc = common_rom_e77c_17b1_fn(mode_arg, flags_arg);
    goto L_0361;
    acc = common_rom_e77c_0bb5_fn(mode_arg, flags_arg);
    goto L_0361;
    acc = common_rom_e77c_0aad_fn(mode_arg, flags_arg);
    goto L_0361;
    acc = common_rom_e93e_004c_fn(mode_arg, flags_arg);
    src_off = (uint16_t)(acc);
    acc = common_rom_e93e_0af1_fn();
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_03D1;
    goto L_061F;
L_03D1:
    acc = (uint16_t)(0x23CU);
L_03DB:
    acc = gpib_evt_process_entry(mode_arg, flags_arg, acc);
    goto L_061F;
    acc = common_rom_e77c_0946_fn(mode_arg, flags_arg);
    goto L_0361;
    acc = common_rom_e77c_0858_fn(mode_arg, flags_arg);
    goto L_0361;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x36CU), (uint16_t)(0x44U));
    acc = common_rom_e93e_004c_fn(dst_off, flags_arg);
    goto L_0361;
    acc = common_rom_e77c_0353_fn(mode_arg, flags_arg);
    goto L_0361;
    acc = common_rom_e77c_0044_fn(mode_arg, flags_arg);
    goto L_0361;
    acc = common_rom_e77c_0000_fn(mode_arg, flags_arg);
    goto L_0361;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = common_rom_e77c_1aba_fn(dst_off, flags_arg, mem_rd16(data_seg, (uint16_t)(dst_off + 0x360U)));
    goto L_061D;
    acc = common_rom_e77c_18fa_fn(mode_arg, flags_arg);
    goto L_0361;
    acc = common_rom_e77c_0d65_fn(mode_arg, flags_arg);
    goto L_0361;
    acc = common_rom_e77c_1343_fn(mode_arg, flags_arg);
    goto L_0361;
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x380U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x382U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
L_0493:
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x36CU), (uint16_t)(0xFFFEU));
    acc = common_rom_e77c_1088_fn(dst_off, flags_arg);
    goto L_0361;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x380U), (uint16_t)(1U));
    base = (uint16_t)(mem_rd16(0xA655U, 0x12C2U));
    extra_seg = mem_rd16(0xA655U, (uint16_t)(0x12C2U + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, base));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x382U), (uint16_t)(acc));
    goto L_0493;
    acc = common_rom_e77c_1429_fn(mode_arg, flags_arg);
    goto L_0361;
    acc = common_rom_e77c_0cc0_fn(mode_arg, flags_arg);
    goto L_0361;
    acc = common_rom_e77c_1918_fn(mode_arg, flags_arg);
    goto L_0361;
    acc = common_rom_e77c_1950_fn(mode_arg, flags_arg);
    goto L_0361;
    acc = common_rom_e93e_0000_fn();
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0515;
L_04FD:
    acc = (uint16_t)(0xFAU);
    acc = gpib_evt_process_entry(mode_arg, flags_arg, acc);
    src_off = (uint16_t)(0xFAU);
    goto L_061F;
L_0515:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = common_rom_ecf2_0000_fn(mem_rd16(data_seg, dst_off));
    acc = common_rom_e77c_1967_fn(mode_arg, flags_arg);
    src_off = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = common_rom_ecf2_0029_fn(mem_rd16(data_seg, dst_off));
    goto L_061F;
    acc = common_rom_e77c_199a_fn(mode_arg, flags_arg);
    goto L_0361;
    acc = common_rom_e77c_19eb_fn(mode_arg, flags_arg);
    goto L_0361;
    acc = common_rom_e77c_1a7d_fn(mode_arg, flags_arg);
    goto L_0361;
    acc = common_rom_e77c_1b84_fn(mode_arg, flags_arg);
    goto L_0361;
    acc = common_rom_e93e_0000_fn();
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0586;
    goto L_04FD;
L_0586:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_05C7;
    dst_off = (uint16_t)(mem_rd16(0xA655U, 0x12C6U));
    data_seg = mem_rd16(0xA655U, (uint16_t)(0x12C6U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x360U));
    acc = common_rom_ef35_0000_fn(acc, flags_arg);
    dst_off = (uint16_t)(mem_rd16(0xA655U, 0x12C6U));
    data_seg = mem_rd16(0xA655U, (uint16_t)(0x12C6U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_061F;
    goto L_0613;
L_05C7:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x360U)));
    if ((uint16_t)(acc) != (uint16_t)(0x23U)) goto L_05DE;
    src_off = (uint16_t)(0x9DU);
    goto L_03DB;
L_05DE:
    dst_off = (uint16_t)(mem_rd16(0xA655U, 0x12CEU));
    data_seg = mem_rd16(0xA655U, (uint16_t)(0x12CEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x360U));
    acc = common_rom_e673_0123_fn(acc, flags_arg);
    dst_off = (uint16_t)(mem_rd16(0xA655U, 0x12CEU));
    data_seg = mem_rd16(0xA655U, (uint16_t)(0x12CEU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_061F;
L_0613:
    acc = gpib_evt_handle_operation_reset(mem_rd16(data_seg, dst_off), mem_rd16(0xA655U, 0x12D2U), mem_rd16(0xA655U, 0x12D4U), mode_arg, flags_arg);
L_061D:
    src_off = (uint16_t)(acc);
L_061F:
    if ((uint16_t)(src_off) == (uint16_t)(0U)) goto L_0626;
    (void)active_id;
    (void)res_code;
    (void)field_seg;
    return rom_far_call(0xA655U, 0x119AU);
L_0626:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU))) + 1U));
    (void)active_id;
    (void)res_code;
    (void)field_seg;
    return rom_far_call(0xA655U, 0x119AU);
L_062F:
    loop_idx = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x10U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U))) + 1U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x378U)));
    base = (uint16_t)(0x652U);
    count = (uint16_t)(0x2EU);
L_0644:
    base = (uint16_t)((uint16_t)(base) + 1U);
    base = (uint16_t)((uint16_t)(base) + 1U);
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_0644;
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(0xA655U, base))) goto L_0650;
    (void)active_id;
    (void)res_code;
    (void)field_seg;
    return rom_far_call(0xA655U, 0x1180U);
L_0650:
    (void)active_id;
    (void)res_code;
    (void)field_seg;
    return indirect_call_near(0xA655U, mem_rd16(0xA655U, (uint16_t)(base + 0x5CU)));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off))) - carry_bit);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0x1F00U) - carry_bit);
    mem_wr8(data_seg, (uint16_t)(base + dst_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + dst_off))) + (uint8_t)(HI_BYTE(acc))));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + src_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off))) + (uint8_t)(HI_BYTE(hi_word))));
    mem_wr8(data_seg, (uint16_t)(base + dst_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + dst_off))) + (uint8_t)(LO_BYTE(acc))));
    hi_word = (uint16_t)((uint16_t)(hi_word) + 1U);
    mem_wr8(data_seg, src_off, (uint8_t)((uint8_t)(mem_rd8(data_seg, src_off)) + (uint8_t)(LO_BYTE(acc))));
    count = (uint16_t)((uint16_t)(count) - 1U);
    mem_wr8(data_seg, dst_off, (uint8_t)((uint8_t)(mem_rd8(data_seg, dst_off)) + (uint8_t)(LO_BYTE(count))));
    mem_wr8(stack_seg, frame_bp, (uint8_t)((uint8_t)(mem_rd8(stack_seg, frame_bp)) + (uint8_t)(LO_BYTE(hi_word))));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off - 0x7A00U), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off - 0x7A00U))) + (uint8_t)(LO_BYTE(acc))));
    mem_wr8(data_seg, (uint16_t)(base + dst_off - 0x4B00U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + dst_off - 0x4B00U))) + (uint8_t)(LO_BYTE(hi_word))));
    mem_wr8(data_seg, base, (uint8_t)((uint8_t)(mem_rd8(data_seg, base)) + (uint8_t)(HI_BYTE(count))));
    mem_wr16(data_seg, (uint16_t)(base + dst_off), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + dst_off))) + (uint16_t)(src_off)));
    mem_wr16(data_seg, (uint16_t)(base + src_off), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off))) + (uint16_t)(dst_off)));
    mem_wr16(stack_seg, (uint16_t)(frame_bp + src_off + 0x1U), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + src_off + 0x1U))) + (uint16_t)(hi_word)));
    (void)active_id;
    (void)res_code;
    (void)field_seg;
    return rom_far_call(0xA655U, 0xF084U);
    frame_bp = (uint16_t)((uint16_t)(frame_bp) + (uint16_t)(base));
    frame_bp = (uint16_t)((uint16_t)(frame_bp) + (uint16_t)(stack_sp));
    frame_bp = (uint16_t)((uint16_t)(frame_bp) + (uint16_t)(frame_bp));
    frame_bp = (uint16_t)((uint16_t)(frame_bp) + (uint16_t)(src_off));
    count = (uint16_t)((uint16_t)(count) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_off + 0x4U))));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x57U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x58U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x59U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x5AU));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x5FU));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x60U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x61U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x62U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x65U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x66U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x67U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x68U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x69U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x6AU));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xAEU));
    frame_bp = (uint16_t)((uint16_t)(frame_bp) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + 0x1D13U))) + carry_bit);
    /* daa  */
    stack_sp = (uint16_t)((uint16_t)(stack_sp) + 1U);
    extra_seg = (uint16_t)(src_off);
    stack_sp = (uint16_t)((uint16_t)(stack_sp) + 1U);
    extra_seg = (uint16_t)(dst_off);
    stack_sp = (uint16_t)((uint16_t)(stack_sp) + 1U);
    extra_seg = (uint16_t)(frame_bp);
    stack_sp = (uint16_t)((uint16_t)(stack_sp) + 1U);
    extra_seg = (uint16_t)(dst_off);
    count = (uint16_t)((uint16_t)(count) - 1U);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(0x44U));
    extra_seg = (uint16_t)(flags_arg);
    acc = (uint16_t)((uint16_t)(acc) ^ (uint16_t)(mem_rd16(data_seg, base)));
    mem_wr16(data_seg, base, (uint16_t)((uint16_t)(mem_rd16(data_seg, base)) + (uint16_t)(0xC8CU)));
    acc = (uint16_t)(base);
    stack_sp = (uint16_t)((uint16_t)(stack_sp) + 1U);
    extra_seg = (uint16_t)(src_off);
    stack_sp = (uint16_t)((uint16_t)(stack_sp) + 1U);
    extra_seg = (uint16_t)(mem_rd16(0xA655U, 0x12CAU));
    stack_sp = (uint16_t)((uint16_t)(stack_sp) + 1U);
    extra_seg = (uint16_t)(mem_rd16(0xA655U, 0x12CCU));
    /* hlt  */
    extra_seg = (uint16_t)(mode_arg);
    mem_wr8(data_seg, 0x710CU, (uint8_t)(LO_BYTE(acc)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(0x714U));
    mem_wr16(data_seg, base, (uint16_t)(rotl16((uint16_t)(mem_rd16(data_seg, base)), (uint8_t)(LO_BYTE(count)))));
    outb(0x0007U, (uint8_t)(LO_BYTE(acc)));
    extra_seg = (uint16_t)(flags_arg);
    src_off = (uint16_t)((uint16_t)(src_off) | (uint16_t)(count));
    mem_wr8(data_seg, (uint16_t)(src_off + 0x5A08U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(src_off + 0x5A08U))) | (uint8_t)(LO_BYTE(base))));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(0x5AU));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(0xD6U));
    frame_bp = (uint16_t)((uint16_t)(frame_bp) | (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off + 0x9U))));
    if ((int16_t)(frame_bp) <= (int16_t)(0U)) return acc;
    /* aaa  */
    dst_off = (uint16_t)((uint16_t)(dst_off) | (uint16_t)(mode_arg));
    outb(hi_word, (uint8_t)(LO_BYTE(acc)));
    count = (uint16_t)((uint16_t)(count) | (uint16_t)(dst_off));
    mem_wr16(data_seg, base, (uint16_t)((uint16_t)(mem_rd16(data_seg, base)) | (uint16_t)(count)));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(mem_rd8(data_seg, src_off)));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(mem_rd8(data_seg, 0x2508U)));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + src_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off))) | (uint8_t)(LO_BYTE(base))));
    SET_HI(count, (uint8_t)(HI_BYTE(count)) | (uint8_t)(mem_rd8(data_seg, 0xEA0AU)));
    SET_HI(base, (uint8_t)(HI_BYTE(base)) | (uint8_t)(mem_rd8(data_seg, (uint16_t)(base + dst_off))));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off + 0x5B0BU))));
    SET_LO(base, (uint8_t)(LO_BYTE(base)) | (uint8_t)(LO_BYTE(next_idx)));
    extra_seg = (uint16_t)(extra_seg);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(7U));
L_070C:
    loop_idx = (uint16_t)(0U);
    (void)active_id;
    (void)res_code;
    (void)field_seg;
    return rom_far_call(0xA655U, 0x1180U);
L_0714:
    acc = (uint16_t)(1U);
    acc = (uint16_t)(6U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&byte_val);
    dst_off = (uint16_t)(mem_rd16(0xA655U, 0x12D6U));
    data_seg = mem_rd16(0xA655U, (uint16_t)(0x12D6U + 2U));
    acc = ipc_send_msg(mem_rd16(data_seg, dst_off), acc, stack_seg, acc, acc);
    (void)active_id;
    (void)res_code;
    (void)field_seg;
    return rom_far_call(0xA655U, 0x1180U);
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x380U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x37AU), (uint16_t)(acc));
    goto L_0714;
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x380U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x37AU), (uint16_t)(acc));
    (void)active_id;
    (void)res_code;
    (void)field_seg;
    return rom_far_call(0xA655U, 0x1180U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x37CU)));
    if ((uint16_t)(acc) == (uint16_t)(1U)) goto L_0765;
    (void)active_id;
    (void)res_code;
    (void)field_seg;
    return rom_far_call(0xA655U, 0x1180U);
L_0765:
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    if ((uint16_t)(acc) == (uint16_t)(0xBU)) goto L_0775;
    if ((uint16_t)(acc) == (uint16_t)(0xAU)) goto L_0775;
    (void)active_id;
    (void)res_code;
    (void)field_seg;
    return rom_far_call(0xA655U, 0x1180U);
L_0775:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x37CU), (uint16_t)(2U));
    (void)active_id;
    (void)res_code;
    (void)field_seg;
    return rom_far_call(0xA655U, 0x1180U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x37AU), (uint16_t)(0xFFFEU));
    (void)active_id;
    (void)res_code;
    (void)field_seg;
    return rom_far_call(0xA655U, 0x1180U);
    acc = common_rom_eceb_0000_fn(mode_arg, flags_arg);
    goto L_070C;
    loop_idx = (uint16_t)(0U);
    src_off = (uint16_t)(0x9CU);
    acc = (uint16_t)(0x9CU);
    acc = gpib_evt_process_entry(mode_arg, flags_arg, acc);
    (void)active_id;
    (void)res_code;
    (void)field_seg;
    return rom_far_call(0xA655U, 0x1180U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = common_rom_e77c_1aba_fn(dst_off, flags_arg, mem_rd16(data_seg, (uint16_t)(dst_off + 0x378U)));
    src_off = (uint16_t)(acc);
    goto L_070C;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x380U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x380U))) - 1U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x37EU)));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
L_07DF:
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x382U), (uint16_t)(acc));
    (void)active_id;
    (void)res_code;
    (void)field_seg;
    return rom_far_call(0xA655U, 0x1180U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x380U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x380U))) - 1U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x382U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x382U))) - 1U));
    (void)active_id;
    (void)res_code;
    (void)field_seg;
    return rom_far_call(0xA655U, 0x1180U);
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x37CU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x37EU), (uint16_t)(acc));
    (void)active_id;
    (void)res_code;
    (void)field_seg;
    return rom_far_call(0xA655U, 0x1180U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    fpu_wait();
    fpu_push(fpu_rd_f64(data_seg, (uint16_t)(dst_off + 0x384U)));
    acc = fpu_push_double();
    acc = fpu_trunc_to_int();
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x37EU), (uint16_t)(acc));
    goto L_070C;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = common_rom_ecf2_0000_fn(mem_rd16(data_seg, dst_off));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    fpu_wait();
    fpu_push(fpu_rd_f64(data_seg, (uint16_t)(dst_off + 0x384U)));
    acc = fpu_push_double();
    acc = fpu_trunc_to_int();
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = common_rom_f5f3_0c6e_fn(mem_rd16(data_seg, (uint16_t)(dst_off + 0x37EU)), acc);
    cur_val = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = common_rom_ecf2_0029_fn(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(cur_val) == (uint16_t)(0U)) goto L_0870;
    goto L_070C;
L_0870:
    src_off = (uint16_t)(1U);
    res_code = (uint16_t)(0U);
    SET_LO(retry_cnt, 0U);
    field_off = (uint16_t)(0xCDU);
    active_id = (uint16_t)(0x20U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&field_off);
    acc = gpib_report_event(mode_arg, flags_arg, acc, stack_seg);
    goto L_070C;
    loop_idx = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = common_rom_ecf2_0000_fn(mem_rd16(data_seg, dst_off));
    acc = gpib_tok_exec_routine(mode_arg, flags_arg);
L_08B9:
    src_off = (uint16_t)(acc);
L_08BE:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = common_rom_ecf2_0029_fn(mem_rd16(data_seg, dst_off));
    (void)active_id;
    (void)res_code;
    (void)field_seg;
    return rom_far_call(0xA655U, 0x1180U);
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x254U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x35EU), (uint16_t)(acc));
    state_val = (uint16_t)(0U);
L_08E2:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(state_val);
    if ((int16_t)(acc) <= (int16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x35EU)))) goto L_08F1;
    goto L_070C;
L_08F1:
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(acc));
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(acc));
    SET_LO(acc, mem_rd8(extra_seg, (uint16_t)(base + 0x256U)));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x2DEU), (uint8_t)(LO_BYTE(acc)));
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
    goto L_08E2;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x37CU))) != (uint16_t)(0U)) goto L_0918;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x360U), (uint16_t)(0xFFFBU));
    goto L_0921;
L_0918:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x360U), (uint16_t)(0U));
L_0921:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0947;
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x360U));
    acc = common_rom_ef35_0000_fn(acc, flags_arg);
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(0xA655U, 0x12DAU));
    data_seg = mem_rd16(0xA655U, (uint16_t)(0x12DAU + 2U));
    goto L_0961;
L_0947:
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x360U));
    acc = common_rom_e673_0123_fn(acc, flags_arg);
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(0xA655U, 0x12DEU));
    data_seg = mem_rd16(0xA655U, (uint16_t)(0x12DEU + 2U));
L_0961:
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x37CU)));
L_0966:
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    goto L_070C;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x37AU)));
    tmp_word = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0997;
    dst_off = (uint16_t)(tmp_word);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA655U, 0x12E2U)));
    data_seg = (uint16_t)(mem_rd16(0xA655U, 0x12E4U));
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x37CU)));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    goto L_09D9;
L_0997:
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(tmp_word);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA655U, 0x12E6U)));
    data_seg = (uint16_t)(mem_rd16(0xA655U, 0x12E8U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x37CU)))) goto L_09D9;
    dst_off = (uint16_t)(tmp_word);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA655U, 0x12E6U)));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x37CU)));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(0xA655U, 0x12EAU));
    data_seg = mem_rd16(0xA655U, (uint16_t)(0x12EAU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_09D9;
    acc = (uint16_t)(1U);
    acc = common_rom_e55f_0c63_fn(acc);
L_09D9:
    if ((uint16_t)(tmp_word) == (uint16_t)(8U)) goto L_09E2;
    goto L_070C;
L_09E2:
    dst_off = (uint16_t)(mem_rd16(0xA655U, 0x12EEU));
    data_seg = mem_rd16(0xA655U, (uint16_t)(0x12EEU + 2U));
L_09E7:
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    goto L_070C;
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(0xA655U, 0x12F2U));
    data_seg = mem_rd16(0xA655U, (uint16_t)(0x12F2U + 2U));
    goto L_0961;
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(0xA655U, 0x12F6U));
    data_seg = mem_rd16(0xA655U, (uint16_t)(0x12F6U + 2U));
    goto L_0961;
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(0xA655U, 0x12FAU));
    data_seg = mem_rd16(0xA655U, (uint16_t)(0x12FAU + 2U));
    goto L_0961;
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(0xA655U, 0x12FEU));
    data_seg = mem_rd16(0xA655U, (uint16_t)(0x12FEU + 2U));
    goto L_0961;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU))) > (int16_t)(0U)) goto L_0A26;
    goto L_070C;
L_0A26:
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(0xBU));
    goto L_070C;
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(0xA655U, 0x1302U));
    data_seg = mem_rd16(0xA655U, (uint16_t)(0x1302U + 2U));
    goto L_0961;
    dst_off = (uint16_t)(mem_rd16(0xA655U, 0x1306U));
    data_seg = mem_rd16(0xA655U, (uint16_t)(0x1306U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0xA655U, 0x130AU));
    data_seg = mem_rd16(0xA655U, (uint16_t)(0x130AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    dst_off = (uint16_t)(mem_rd16(0xA655U, 0x130EU));
    data_seg = mem_rd16(0xA655U, (uint16_t)(0x130EU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x100U));
L_0A54:
    dst_off = (uint16_t)(mem_rd16(0xA655U, 0x1312U));
    data_seg = mem_rd16(0xA655U, (uint16_t)(0x1312U + 2U));
    goto L_09E7;
    dst_off = (uint16_t)(mem_rd16(0xA655U, 0x1306U));
    data_seg = mem_rd16(0xA655U, (uint16_t)(0x1306U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    dst_off = (uint16_t)(mem_rd16(0xA655U, 0x130AU));
    data_seg = mem_rd16(0xA655U, (uint16_t)(0x130AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    base = (uint16_t)(mem_rd16(0xA655U, 0x12C2U));
    extra_seg = mem_rd16(0xA655U, (uint16_t)(0x12C2U + 2U));
    dst_off = (uint16_t)(mem_rd16(0xA655U, 0x130EU));
    data_seg = mem_rd16(0xA655U, (uint16_t)(0x130EU + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, base));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    goto L_0A54;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x380U)));
    entry_seg = (uint16_t)(acc);
    if ((int16_t)(entry_seg) < (int16_t)(1U)) goto L_0AD2;
    if ((int16_t)(entry_seg) > (int16_t)(0x100U)) goto L_0AD2;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x378U)));
    if ((uint16_t)(acc) != (uint16_t)(0x456U)) goto L_0AC7;
    dst_off = (uint16_t)(mem_rd16(0xA655U, 0x1306U));
    data_seg = mem_rd16(0xA655U, (uint16_t)(0x1306U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0xA655U, 0x130AU));
    data_seg = mem_rd16(0xA655U, (uint16_t)(0x130AU + 2U));
    acc = (uint16_t)(entry_seg);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(0xA655U, 0x130EU));
    data_seg = mem_rd16(0xA655U, (uint16_t)(0x130EU + 2U));
    acc = (uint16_t)(entry_seg);
L_0AB9:
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(0xA655U, 0x1312U));
    data_seg = mem_rd16(0xA655U, (uint16_t)(0x1312U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    goto L_070C;
L_0AC7:
    dst_off = (uint16_t)(mem_rd16(0xA655U, 0x1316U));
    data_seg = mem_rd16(0xA655U, (uint16_t)(0x1316U + 2U));
    acc = (uint16_t)(entry_seg);
    goto L_0966;
L_0AD2:
    acc = (uint16_t)(0x101U);
    acc = gpib_evt_process_entry(mode_arg, flags_arg, acc);
    src_off = (uint16_t)(0x101U);
    goto L_070C;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x380U)));
    entry_seg = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x382U)));
    saved_val = (uint16_t)(acc);
    if ((int16_t)(entry_seg) < (int16_t)(1U)) goto L_0AD2;
    if ((int16_t)(entry_seg) > (int16_t)(0x100U)) goto L_0AD2;
    if ((int16_t)(saved_val) < (int16_t)(1U)) goto L_0AD2;
    if ((int16_t)(saved_val) > (int16_t)(0x100U)) goto L_0AD2;
    if ((int16_t)(acc) < (int16_t)(entry_seg)) goto L_0AD2;
    dst_off = (uint16_t)(mem_rd16(0xA655U, 0x1306U));
    data_seg = mem_rd16(0xA655U, (uint16_t)(0x1306U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0xA655U, 0x130AU));
    data_seg = mem_rd16(0xA655U, (uint16_t)(0x130AU + 2U));
    acc = (uint16_t)(entry_seg);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(0xA655U, 0x130EU));
    data_seg = mem_rd16(0xA655U, (uint16_t)(0x130EU + 2U));
    acc = (uint16_t)(saved_val);
    goto L_0AB9;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x380U)));
    work_word = (uint16_t)(acc);
    if ((int16_t)(work_word) < (int16_t)(1U)) goto L_0B6B;
    dst_off = (uint16_t)(mem_rd16(0xA655U, 0x12C2U));
    data_seg = mem_rd16(0xA655U, (uint16_t)(0x12C2U + 2U));
    if ((int16_t)(acc) > (int16_t)(mem_rd16(data_seg, dst_off))) goto L_0B6B;
    dst_off = (uint16_t)(mem_rd16(0xA655U, 0x1306U));
    data_seg = mem_rd16(0xA655U, (uint16_t)(0x1306U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    dst_off = (uint16_t)(mem_rd16(0xA655U, 0x130AU));
    data_seg = mem_rd16(0xA655U, (uint16_t)(0x130AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(0xA655U, 0x130EU));
    data_seg = mem_rd16(0xA655U, (uint16_t)(0x130EU + 2U));
    acc = (uint16_t)(work_word);
    goto L_0AB9;
L_0B6B:
    acc = (uint16_t)(0xFBU);
    acc = gpib_evt_process_entry(mode_arg, flags_arg, acc);
    src_off = (uint16_t)(0xFBU);
    goto L_070C;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x380U)));
    work_word = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x382U)));
    match_flag = (uint16_t)(acc);
    if ((int16_t)(work_word) < (int16_t)(1U)) goto L_0B6B;
    dst_off = (uint16_t)(mem_rd16(0xA655U, 0x12C2U));
    data_seg = mem_rd16(0xA655U, (uint16_t)(0x12C2U + 2U));
    acc = (uint16_t)(work_word);
    if ((int16_t)(acc) > (int16_t)(mem_rd16(data_seg, dst_off))) goto L_0B6B;
    if ((int16_t)(match_flag) < (int16_t)(1U)) goto L_0B6B;
    acc = (uint16_t)(match_flag);
    if ((int16_t)(acc) > (int16_t)(mem_rd16(data_seg, dst_off))) goto L_0B6B;
    if ((int16_t)(acc) < (int16_t)(work_word)) goto L_0B6B;
    dst_off = (uint16_t)(mem_rd16(0xA655U, 0x1306U));
    data_seg = mem_rd16(0xA655U, (uint16_t)(0x1306U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    dst_off = (uint16_t)(mem_rd16(0xA655U, 0x130AU));
    data_seg = mem_rd16(0xA655U, (uint16_t)(0x130AU + 2U));
    acc = (uint16_t)(work_word);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(0xA655U, 0x130EU));
    data_seg = mem_rd16(0xA655U, (uint16_t)(0x130EU + 2U));
    acc = (uint16_t)(match_flag);
    goto L_0AB9;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0C29;
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(0xA655U, 0x12EAU));
    data_seg = mem_rd16(0xA655U, (uint16_t)(0x12EAU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x37CU)))) goto L_0BF2;
    goto L_070C;
L_0BF2:
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x37CU)));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0C0C;
    acc = (uint16_t)(0U);
    acc = common_rom_e55f_0c63_fn(acc);
    goto L_070C;
L_0C0C:
    acc = common_rom_f576_023b_fn();
    acc = (uint16_t)(0x18U);
    acc = (uint16_t)(0x4106U);
    outb(acc, (uint8_t)(acc));
    acc = common_rom_f576_01dc_fn();
    goto L_070C;
L_0C29:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x37CU))) == (uint16_t)(0U)) goto L_0C36;
    goto L_070C;
L_0C36:
    src_off = (uint16_t)(0x9DU);
    acc = gpib_evt_process_entry(dst_off, flags_arg, src_off);
    goto L_070C;
    dst_off = (uint16_t)(mem_rd16(0xA655U, 0x131AU));
    data_seg = mem_rd16(0xA655U, (uint16_t)(0x131AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0U));
    (void)active_id;
    (void)res_code;
    (void)field_seg;
    return rom_far_call(0xA655U, 0x1180U);
    loop_idx = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = common_rom_ecf2_0000_fn(mem_rd16(data_seg, dst_off));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x378U)));
    if ((uint16_t)(acc) != (uint16_t)(0x3EDU)) goto L_0C84;
    acc = gpib_uppercase_token(dst_off, flags_arg);
    goto L_08B9;
L_0C84:
    acc = gpib_tok_exec_routine_reset();
    goto L_08BE;
    loop_idx = (uint16_t)(0U);
    acc = common_rom_e77c_163a_fn(mode_arg, flags_arg);
    (void)active_id;
    (void)res_code;
    (void)field_seg;
    return rom_far_call(0xA655U, 0x1180U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    if ((uint16_t)(acc) == (uint16_t)(0xBU)) goto L_0CC4;
    src_off = (uint16_t)(0x9DU);
    acc = gpib_evt_process_entry(dst_off, flags_arg, src_off);
    loop_idx = (uint16_t)(0U);
    goto L_0CFA;
L_0CC4:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0CE5;
    dst_off = (uint16_t)(mem_rd16(0xA655U, 0x131EU));
    data_seg = mem_rd16(0xA655U, (uint16_t)(0x131EU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0CE5;
    acc = gpib_cmd_copy_text_field(mode_arg, flags_arg);
    goto L_0CF7;
L_0CE5:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU))) <= (int16_t)(0U)) goto L_0CFA;
    acc = gpib_evt_handle_operation_init(dst_off, flags_arg);
L_0CF7:
L_0CFA:
    if ((uint16_t)(loop_idx) != (uint16_t)(0U)) goto L_0D03;
    (void)active_id;
    (void)res_code;
    (void)field_seg;
    return rom_far_call(0xA655U, 0x1180U);
L_0D03:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0D24;
L_0D0B:
    base = (uint16_t)(mem_rd16(0xA655U, 0x1322U));
    extra_seg = mem_rd16(0xA655U, (uint16_t)(0x1322U + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, base));
    data_seg = mem_rd16(extra_seg, (uint16_t)(base + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(0x400U)) goto L_0D1D;
    (void)active_id;
    (void)res_code;
    (void)field_seg;
    return rom_far_call(0xA655U, 0x1180U);
L_0D1D:
    acc = vrtx_sleep_80ms();
    goto L_0D0B;
L_0D24:
    base = (uint16_t)(mem_rd16(0xA655U, 0x1326U));
    extra_seg = mem_rd16(0xA655U, (uint16_t)(0x1326U + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, base));
    data_seg = mem_rd16(extra_seg, (uint16_t)(base + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(0x400U)) goto L_0D36;
    (void)active_id;
    (void)res_code;
    (void)field_seg;
    return rom_far_call(0xA655U, 0x1180U);
L_0D36:
    acc = vrtx_sleep_80ms();
    goto L_0D24;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x37CU)));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0D55;
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x380U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x37CU), (uint16_t)(acc));
L_0D55:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x380U)));
    entry_off = (uint16_t)(acc);
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x382U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x380U), (uint16_t)(acc));
    acc = (uint16_t)(entry_off);
    goto L_07DF;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x37AU)));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    if ((uint16_t)(acc) <= (uint16_t)(9U)) goto L_0D81;
    (void)active_id;
    (void)res_code;
    (void)field_seg;
    return rom_far_call(0xA655U, 0x114CU);
L_0D81:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        default: break;
    }
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(0xE53U));
    SET_LO(hi_word, 0xEU);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0xA80FU));
    (void)active_id;
    (void)res_code;
    (void)field_seg;
    return acc;
}

/**
 * @brief Gpib command handler: Copy/measure string field
 * @address A78E:0000 (phys 0xA78E0, 497 bytes)
 */
uint16_t gpib_cmd_copy_text_field(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA78EU;
    uint16_t extra_seg = 0xA78EU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    dst_off = (uint16_t)(mem_rd16(0xA78EU, 0x1F2U));
    data_seg = mem_rd16(0xA78EU, (uint16_t)(0x1F2U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U))));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0022;
    dst_off = (uint16_t)(mem_rd16(0xA78EU, 0x1F6U));
    data_seg = mem_rd16(0xA78EU, (uint16_t)(0x1F6U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_0022;
    goto L_01EB;
L_0022:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x360U), (uint16_t)(0xFFFCU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x362U), (uint16_t)(1U));
    dst_off = (uint16_t)(mem_rd16(0xA78EU, 0x1F2U));
    data_seg = mem_rd16(0xA78EU, (uint16_t)(0x1F2U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U))));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_007E;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x370U), (uint16_t)(0x1FEU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x372U), (uint16_t)(0xA78EU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x36EU), (uint16_t)(2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    if ((uint16_t)(acc) != (uint16_t)(0xBU)) goto L_0060;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x366U), (uint16_t)(0U));
    goto L_0069;
L_0060:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x366U), (uint16_t)(1U));
L_0069:
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x360U));
    acc = common_rom_ef35_0000_fn(acc, flags_arg);
    goto L_01EB;
L_007E:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x366U), (uint16_t)(1U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x370U), (uint16_t)(0x201U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x372U), (uint16_t)(0xA78EU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x36EU), (uint16_t)(6U));
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x360U));
    acc = common_rom_ef35_0000_fn(acc, flags_arg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x362U), (uint16_t)(0U));
    src_off = (uint16_t)(mem_rd16(0xA78EU, 0x1F2U));
    extra_seg = mem_rd16(0xA78EU, (uint16_t)(0x1F2U + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(0x208U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_a(acc, stack_seg, acc, 0xA78EU, mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    hi_word = (uint16_t)(stack_seg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x370U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x372U), (uint16_t)(hi_word));
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = str_len(acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x36EU), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(0xA78EU, 0x1FAU));
    data_seg = mem_rd16(0xA78EU, (uint16_t)(0x1FAU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0115;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    if ((uint16_t)(acc) == (uint16_t)(0xBU)) goto L_010C;
    goto L_01C2;
L_010C:
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x366U), (uint16_t)(0U));
    goto L_01CB;
L_0115:
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x360U));
    acc = common_rom_ef35_0000_fn(acc, flags_arg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x370U), (uint16_t)(0x20BU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x372U), (uint16_t)(0xA78EU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x36EU), (uint16_t)(2U));
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x360U));
    acc = common_rom_ef35_0000_fn(acc, flags_arg);
    acc = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(0xA78EU, 0x1F2U));
    data_seg = mem_rd16(0xA78EU, (uint16_t)(0x1F2U + 2U));
    acc = (uint16_t)(0x78U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = common_rom_e55f_07a1_fn(acc, stack_seg, acc, mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    hi_word = (uint16_t)(stack_seg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x370U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x372U), (uint16_t)(hi_word));
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = str_len(acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x36EU), (uint16_t)(acc));
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x360U));
    acc = common_rom_ef35_0000_fn(acc, flags_arg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x370U), (uint16_t)(0x20EU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x372U), (uint16_t)(0xA78EU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x36EU), (uint16_t)(1U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    if ((uint16_t)(acc) != (uint16_t)(0xBU)) goto L_01C2;
    goto L_010C;
L_01C2:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x366U), (uint16_t)(1U));
L_01CB:
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x360U));
    acc = common_rom_ef35_0000_fn(acc, flags_arg);
    dst_off = (uint16_t)(mem_rd16(0xA78EU, 0x1F2U));
    data_seg = mem_rd16(0xA78EU, (uint16_t)(0x1F2U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0U));
L_01EB:
    return acc;
}

/**
 * @brief Gpib command handler: handle 'Self Test Bypassed'
 * @address A7AF:0000 (phys 0xA7AF0, 247 bytes)
 * @strings "Self Test Bypassed"
 */
uint16_t gpib_cmd_self_test_bypassed(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA7AFU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    if ((uint16_t)(mode_arg) != (uint16_t)(1U)) goto L_002A;
    acc = (uint16_t)(mem_rd16(0xA7AFU, 0xF8U));
    hi_word = (uint16_t)(mem_rd16(0xA7AFU, 0xFAU));
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    acc = (uint16_t)(mem_rd16(0xA7AFU, 0xFCU));
    hi_word = (uint16_t)(mem_rd16(0xA7AFU, 0xFEU));
    goto L_0044;
L_002A:
    acc = (uint16_t)(mem_rd16(0xA7AFU, 0x100U));
    hi_word = (uint16_t)(mem_rd16(0xA7AFU, 0x102U));
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    acc = (uint16_t)(mem_rd16(0xA7AFU, 0x104U));
    hi_word = (uint16_t)(mem_rd16(0xA7AFU, 0x106U));
L_0044:
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
    cur_val = (uint16_t)(2U);
    acc = (uint16_t)(0x12U);
    acc = common_rom_f98b_0077_fn(mem_rd16(0xA7AFU, 0x108U), mem_rd16(0xA7AFU, 0x10AU), mem_rd16(0xA7AFU, 0x10CU), mem_rd16(0xA7AFU, 0x10EU), acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_00A6;
    dst_off = (uint16_t)(mem_rd16(0xA7AFU, 0x108U));
    data_seg = mem_rd16(0xA7AFU, (uint16_t)(0x108U + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0xCU))) != (uint8_t)(0x46U)) goto L_008E;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU))) != (uint16_t)(0U)) goto L_00A6;
    cur_val = (uint16_t)(0U);
    goto L_00A6;
L_008E:
    dst_off = (uint16_t)(mem_rd16(0xA7AFU, 0x110U));
    data_seg = mem_rd16(0xA7AFU, (uint16_t)(0x110U + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) == (uint8_t)(0x30U)) goto L_00A6;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU))) != (uint16_t)(0U)) goto L_00A6;
    cur_val = (uint16_t)(1U);
L_00A6:
    acc = (uint16_t)(cur_val);
    if ((uint16_t)(acc) > (uint16_t)(2U)) goto L_00F1;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_00CF;
        case 1U: goto L_00E1;
        default: break;
    }
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    (void)entry_off;
    return acc;
    SET_LO(count, (uint8_t)(LO_BYTE(count)) + (uint8_t)(HI_BYTE(acc)));
L_00BA:
    mem_wr8(data_seg, (uint16_t)(dst_off - 0x3B00U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off - 0x3B00U))) + (uint8_t)(HI_BYTE(base))));
    if ((int8_t)(mem_rd8(data_seg, (uint16_t)(dst_off - 0x3B00U))) <= (int8_t)(0U)) goto L_00BA;
    mem_wr16(data_seg, dst_off, (uint16_t)(0x191U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x8U), (uint8_t)(1U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0x24U));
    goto L_00F1;
L_00CF:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x6U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x6U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x18AU));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x8U), (uint8_t)(0x23U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0x22U));
    goto L_00F1;
L_00E1:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x6U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x6U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x1CCU));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x8U), (uint8_t)(2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0x29U));
L_00F1:
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    (void)entry_off;
    return acc;
}

/**
 * @brief Rs-232 receiver/formatter: Execute extended subsystem routine
 * @address A7C1:0000 (phys 0xA7C10, 963 bytes)
 */
uint16_t rs232_rx_exec_routine(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA7C1U;
    uint16_t extra_seg = 0xA7C1U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

L_0008:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U)));
    if ((uint16_t)(acc) == (uint16_t)(0x11EU)) goto L_0026;
    base = (uint16_t)(mode_arg);
    dst_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + 0x16U)));
    mem_wr16(data_seg, (uint16_t)(base + 0x16U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + 0x16U))) + 1U));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(base));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x18U)));
    goto L_03BD;
L_0026:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_0031;
    goto L_00C2;
L_0031:
    acc = common_rom_f576_00cc_fn();
    src_off = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x12U))) == (uint16_t)(0U)) goto L_004D;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x12U), (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x96EU));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x96EU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
L_004D:
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x3A2U)));
    data_seg = mem_rd16(extra_seg, (uint16_t)((uint16_t)(base + 0x3A2U) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0071;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x3A0U))) != (uint16_t)(0U)) goto L_0071;
    acc = common_rom_ec72_0000_fn(base, flags_arg, src_off);
L_0071:
    if ((int16_t)(src_off) >= (int16_t)(0U)) goto L_00BD;
    if (((src_off) & (0x100U)) == 0U) goto L_00B9;
    acc = (uint16_t)(src_off);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFFU));
    if ((uint16_t)(acc) != (uint16_t)(0xAU)) goto L_00A4;
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x972U));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x972U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_00A4;
    acc = (uint16_t)(1U);
    acc = common_rom_f576_0302_fn(acc, acc);
    acc = (uint16_t)(0xFFFFU);
    goto L_03BD;
L_00A4:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U))) - 1U));
    base = (uint16_t)(mode_arg);
    dst_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + 0x16U)));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(base));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(0xFFFFU));
L_00B9:
    src_off = (uint16_t)((uint16_t)(src_off) & (uint16_t)(0xFFU));
L_00BD:
    acc = (uint16_t)(src_off);
    goto L_03BD;
L_00C2:
    base = (uint16_t)(mem_rd16(0xA7C1U, 0x97AU));
    extra_seg = mem_rd16(0xA7C1U, (uint16_t)(0x97AU + 2U));
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x976U));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x976U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((int16_t)(acc) >= (int16_t)(mem_rd16(extra_seg, base))) goto L_0111;
    base = (uint16_t)(mem_rd16(0xA7C1U, 0x976U));
    dst_off = (uint16_t)(mem_rd16(data_seg, base));
    mem_wr16(data_seg, base, (uint16_t)((uint16_t)(mem_rd16(data_seg, base)) + 1U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA7C1U, 0x97EU)));
    data_seg = (uint16_t)(mem_rd16(0xA7C1U, 0x980U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    cur_val = (uint16_t)(acc);
    if ((uint16_t)(cur_val) == (uint16_t)(0x5CU)) goto L_00F5;
    goto L_03BA;
L_00F5:
    data_seg = (uint16_t)(mem_rd16(0xA7C1U, 0x978U));
    dst_off = (uint16_t)(mem_rd16(data_seg, base));
    mem_wr16(data_seg, base, (uint16_t)((uint16_t)(mem_rd16(data_seg, base)) + 1U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA7C1U, 0x97EU)));
    data_seg = (uint16_t)(mem_rd16(0xA7C1U, 0x980U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    cur_val = (uint16_t)(acc);
    goto L_03BA;
L_0111:
    acc = common_rom_f487_0084_fn();
    cur_val = (uint16_t)(acc);
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x3A2U)));
    data_seg = mem_rd16(extra_seg, (uint16_t)((uint16_t)(base + 0x3A2U) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0158;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x3A0U))) != (uint16_t)(0U)) goto L_0158;
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x7FU));
    acc = common_rom_ec72_0000_fn(base, flags_arg, acc);
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x982U));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x982U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0158;
    acc = common_rom_ec72_0100_fn(mode_arg, flags_arg);
L_0158:
    if ((int16_t)(cur_val) >= (int16_t)(0U)) goto L_0174;
    acc = rs232_process_rx_word(cur_val, mode_arg, flags_arg);
    cur_val = (uint16_t)(acc);
    goto L_018A;
L_0174:
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x986U));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x986U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_0185;
    cur_val = (uint16_t)((uint16_t)(cur_val) & (uint16_t)(0x7FU));
    goto L_018A;
L_0185:
    cur_val = (uint16_t)((uint16_t)(cur_val) & (uint16_t)(0xFFU));
L_018A:
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x982U));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x982U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0199;
    goto L_03BA;
L_0199:
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x97AU));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x97AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x976U));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x976U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    state_val = (uint16_t)(0U);
L_01B0:
    if ((uint16_t)(cur_val) == (uint16_t)(0xDU)) goto L_01BF;
    if ((uint16_t)(cur_val) == (uint16_t)(0xAU)) goto L_01BF;
    goto L_026A;
L_01BF:
    acc = rs232_rx_dispatch_state(cur_val, mode_arg, flags_arg);
    base = (uint16_t)(mem_rd16(0xA7C1U, 0x98AU));
    extra_seg = mem_rd16(0xA7C1U, (uint16_t)(0x98AU + 2U));
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x982U));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x982U + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, base));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_01E7;
    goto L_0008;
L_01E7:
    acc = rs232_rx_process_entry();
    acc = common_rom_f487_0084_fn();
    cur_val = (uint16_t)(acc);
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x3A2U)));
    data_seg = mem_rd16(extra_seg, (uint16_t)((uint16_t)(base + 0x3A2U) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0233;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x3A0U))) != (uint16_t)(0U)) goto L_0233;
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x7FU));
    acc = common_rom_ec72_0000_fn(base, flags_arg, acc);
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x982U));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x982U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0233;
    acc = common_rom_ec72_0100_fn(mode_arg, flags_arg);
L_0233:
    if ((int16_t)(cur_val) >= (int16_t)(0U)) goto L_0250;
    acc = rs232_process_rx_word(cur_val, mode_arg, flags_arg);
    cur_val = (uint16_t)(acc);
    goto L_01B0;
L_0250:
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x986U));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x986U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_0262;
    cur_val = (uint16_t)((uint16_t)(cur_val) & (uint16_t)(0x7FU));
    goto L_01B0;
L_0262:
    cur_val = (uint16_t)((uint16_t)(cur_val) & (uint16_t)(0xFFU));
    goto L_01B0;
L_026A:
    acc = rs232_rx_dispatch_state(cur_val, mode_arg, flags_arg);
L_027B:
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x97AU));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x97AU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((int16_t)(acc) < (int16_t)(0x100U)) goto L_028A;
    goto L_03A3;
L_028A:
    acc = common_rom_f487_0084_fn();
    cur_val = (uint16_t)(acc);
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x3A2U)));
    data_seg = mem_rd16(extra_seg, (uint16_t)((uint16_t)(base + 0x3A2U) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_02D1;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x3A0U))) != (uint16_t)(0U)) goto L_02D1;
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x7FU));
    acc = common_rom_ec72_0000_fn(base, flags_arg, acc);
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x982U));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x982U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_02D1;
    acc = common_rom_ec72_0100_fn(mode_arg, flags_arg);
L_02D1:
    if ((int16_t)(cur_val) >= (int16_t)(0U)) goto L_02ED;
    acc = rs232_process_rx_word(cur_val, mode_arg, flags_arg);
    cur_val = (uint16_t)(acc);
    goto L_0303;
L_02ED:
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x986U));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x986U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_02FE;
    cur_val = (uint16_t)((uint16_t)(cur_val) & (uint16_t)(0x7FU));
    goto L_0303;
L_02FE:
    cur_val = (uint16_t)((uint16_t)(cur_val) & (uint16_t)(0xFFU));
L_0303:
    acc = rs232_rx_dispatch_state(cur_val, mode_arg, flags_arg);
    if ((uint16_t)(cur_val) == (uint16_t)(0xDU)) goto L_0323;
    if ((uint16_t)(cur_val) == (uint16_t)(0xAU)) goto L_0323;
    goto L_03B1;
L_0323:
    state_val = (uint16_t)(1U);
L_0328:
    base = (uint16_t)(mem_rd16(0xA7C1U, 0x97AU));
    extra_seg = mem_rd16(0xA7C1U, (uint16_t)(0x97AU + 2U));
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x976U));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x976U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((int16_t)(acc) >= (int16_t)(mem_rd16(extra_seg, base))) goto L_0357;
    base = (uint16_t)(mem_rd16(0xA7C1U, 0x976U));
    dst_off = (uint16_t)(mem_rd16(data_seg, base));
    mem_wr16(data_seg, base, (uint16_t)((uint16_t)(mem_rd16(data_seg, base)) + 1U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA7C1U, 0x97EU)));
    data_seg = (uint16_t)(mem_rd16(0xA7C1U, 0x980U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    cur_val = (uint16_t)(acc);
    if ((uint16_t)(acc) == (uint16_t)(0x20U)) goto L_0328;
L_0357:
    base = (uint16_t)(mem_rd16(0xA7C1U, 0x97AU));
    extra_seg = mem_rd16(0xA7C1U, (uint16_t)(0x97AU + 2U));
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x976U));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x976U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(extra_seg, base))) goto L_0382;
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x97AU));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x97AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x976U));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x976U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    acc = rs232_rx_process_entry();
    goto L_0008;
L_0382:
    if ((uint16_t)(cur_val) != (uint16_t)(0x5CU)) goto L_03B1;
    base = (uint16_t)(mem_rd16(0xA7C1U, 0x976U));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x976U + 2U));
    dst_off = (uint16_t)(mem_rd16(data_seg, base));
    mem_wr16(data_seg, base, (uint16_t)((uint16_t)(mem_rd16(data_seg, base)) + 1U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA7C1U, 0x97EU)));
    data_seg = (uint16_t)(mem_rd16(0xA7C1U, 0x980U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    cur_val = (uint16_t)(acc);
    goto L_03B1;
L_03A3:
    acc = rs232_rx_handle_operation(mode_arg, flags_arg);
L_03B1:
    if ((uint16_t)(state_val) != (uint16_t)(0U)) goto L_03BA;
    goto L_027B;
L_03BA:
    acc = (uint16_t)(cur_val);
L_03BD:
    return acc;
}

/**
 * @brief Rs-232 receiver/formatter: Dispatch operation via switch jump table
 * @address A7C1:03C3 (phys 0xA7FD3, 977 bytes)
 */
uint16_t rs232_rx_dispatch_state(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA7C1U;
    uint16_t extra_seg = 0xA7C1U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    acc = (uint16_t)(mode_arg);
    base = (uint16_t)(0x3E2U);
    count = (uint16_t)(7U);
L_03D4:
    base = (uint16_t)((uint16_t)(base) + 1U);
    base = (uint16_t)((uint16_t)(base) + 1U);
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_03D4;
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(0xA7C1U, base))) goto L_03E0;
    goto L_0734;
L_03E0:
    return indirect_call_near(0xA7C1U, mem_rd16(0xA7C1U, (uint16_t)(base + 0xEU)));
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) | (uint8_t)(LO_BYTE(acc))));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(0x1200U));
    mem_wr8(data_seg, dst_off, (uint8_t)((uint8_t)(mem_rd8(data_seg, dst_off)) + (uint8_t)(LO_BYTE(hi_word))));
    mem_wr8(data_seg, src_off, (uint8_t)((uint8_t)(mem_rd8(data_seg, src_off)) + (uint8_t)(LO_BYTE(base))));
    if ((int8_t)(mem_rd8(data_seg, src_off)) > (int8_t)(0U)) goto L_03F2;
L_03F2:
    mem_wr8(data_seg, src_off, (uint8_t)((uint8_t)(mem_rd8(data_seg, src_off)) + (uint8_t)(LO_BYTE(acc))));
    /* pushaw  */
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x560U));
    if ((int16_t)(acc) >= (int16_t)(0U)) goto L_03FE;
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x5A0U));
L_03FE:
    mem_wr8(data_seg, src_off, (uint8_t)((uint8_t)(mem_rd8(data_seg, src_off)) + (uint8_t)(LO_BYTE(acc))));
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x97AU));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x97AU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_040D;
    goto L_078E;
L_040D:
    src_off = (uint16_t)(mem_rd16(0xA7C1U, 0x97AU));
    dst_off = (uint16_t)(mem_rd16(data_seg, src_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA7C1U, 0x97EU)));
    data_seg = (uint16_t)(mem_rd16(0xA7C1U, 0x980U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off - 0x1U)));
    /* cwde  */
    tmp_word = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x98EU));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x98EU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(3U));
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x992U));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x992U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x9B6U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0xA7C1U));
    acc = common_rom_ef35_0000_fn(mem_rd16(0xA7C1U, 0x996U), mem_rd16(0xA7C1U, 0x998U));
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x97AU));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x97AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) - 1U));
    if ((int16_t)(tmp_word) < (int16_t)(0x20U)) goto L_045F;
    if ((uint16_t)(tmp_word) != (uint16_t)(0x7FU)) goto L_0471;
L_045F:
    acc = common_rom_ef35_0000_fn(mem_rd16(0xA7C1U, 0x996U), mem_rd16(0xA7C1U, 0x998U));
L_0471:
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x98EU));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x98EU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    goto L_078E;
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x98EU));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x98EU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(4U));
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x992U));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x992U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x99EU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0xA7C1U));
    acc = common_rom_ef35_0000_fn(mem_rd16(0xA7C1U, 0x996U), mem_rd16(0xA7C1U, 0x998U));
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x98EU));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x98EU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    cur_val = (uint16_t)(0U);
L_04B2:
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x97AU));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x97AU + 2U));
    acc = (uint16_t)(cur_val);
    if ((int16_t)(acc) < (int16_t)(mem_rd16(data_seg, dst_off))) goto L_04C1;
    goto L_078E;
L_04C1:
    acc = (uint16_t)(mem_rd16(0xA7C1U, 0x97EU));
    hi_word = (uint16_t)(mem_rd16(0xA7C1U, 0x980U));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(cur_val));
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x992U));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x992U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    src_off = (uint16_t)(mem_rd16(0xA7C1U, 0x992U));
    extra_seg = mem_rd16(0xA7C1U, (uint16_t)(0x992U + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    state_val = (uint16_t)(acc);
    if ((int16_t)(state_val) < (int16_t)(0x20U)) goto L_0506;
    if ((uint16_t)(state_val) == (uint16_t)(0x7FU)) goto L_0506;
    acc = common_rom_ef35_0000_fn(mem_rd16(0xA7C1U, 0x996U), mem_rd16(0xA7C1U, 0x998U));
    goto L_0511;
L_0506:
    acc = rs232_rx_handle_operation_init(state_val);
L_0511:
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_04B2;
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x97AU));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x97AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x976U));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x976U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x98EU));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x98EU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(4U));
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x992U));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x992U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x9A4U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0xA7C1U));
    acc = common_rom_ef35_0000_fn(mem_rd16(0xA7C1U, 0x996U), mem_rd16(0xA7C1U, 0x998U));
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x98EU));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x98EU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    acc = rs232_rx_process_entry();
    goto L_078E;
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x98EU));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x98EU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(2U));
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x992U));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x992U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x9AAU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0xA7C1U));
    acc = common_rom_ef35_0000_fn(mem_rd16(0xA7C1U, 0x996U), mem_rd16(0xA7C1U, 0x998U));
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x98EU));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x98EU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x97AU));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x97AU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_059D;
    goto L_078E;
L_059D:
    goto L_0774;
    acc = (uint16_t)(mode_arg);
    SET_LO(loop_idx, LO_BYTE(acc));
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    hi_word = (uint16_t)(stack_seg);
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x992U));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x992U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    acc = common_rom_ef35_0000_fn(mem_rd16(0xA7C1U, 0x996U), mem_rd16(0xA7C1U, 0x998U));
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x97AU));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x97AU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((int16_t)(acc) < (int16_t)(0x100U)) goto L_05D6;
    goto L_0727;
L_05D6:
    acc = common_rom_f487_0084_fn();
    state_val = (uint16_t)(acc);
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x3A2U)));
    data_seg = mem_rd16(extra_seg, (uint16_t)((uint16_t)(src_off + 0x3A2U) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0620;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x3A0U))) != (uint16_t)(0U)) goto L_0620;
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x7FU));
    acc = common_rom_ec72_0000_fn(src_off, idx_arg, acc);
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x982U));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x982U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0620;
    acc = common_rom_ec72_0100_fn(flags_arg, idx_arg);
L_0620:
    if ((int16_t)(state_val) >= (int16_t)(0U)) goto L_063C;
    acc = rs232_process_rx_word(state_val, flags_arg, idx_arg);
    state_val = (uint16_t)(acc);
    goto L_0652;
L_063C:
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x986U));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x986U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_064D;
    state_val = (uint16_t)((uint16_t)(state_val) & (uint16_t)(0x7FU));
    goto L_0652;
L_064D:
    state_val = (uint16_t)((uint16_t)(state_val) & (uint16_t)(0xFFU));
L_0652:
    acc = (uint16_t)(state_val);
    base = (uint16_t)(0x666U);
    count = (uint16_t)(6U);
L_065B:
    base = (uint16_t)((uint16_t)(base) + 1U);
    base = (uint16_t)((uint16_t)(base) + 1U);
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_065B;
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(0xA7C1U, base))) goto L_06CD;
    return indirect_call_near(0xA7C1U, mem_rd16(0xA7C1U, (uint16_t)(base + 0xCU)));
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) | (uint8_t)(LO_BYTE(acc))));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(0x1200U));
    mem_wr8(data_seg, dst_off, (uint8_t)((uint8_t)(mem_rd8(data_seg, dst_off)) + (uint8_t)(LO_BYTE(hi_word))));
    mem_wr8(data_seg, base, (uint8_t)((uint8_t)(mem_rd8(data_seg, base)) + (uint8_t)(HI_BYTE(base))));
    mem_wr8(data_seg, 0x680U, (uint8_t)((uint8_t)(mem_rd8(data_seg, 0x680U)) + (uint8_t)(0x80U)));
    mem_wr8(data_seg, 0x680U, (uint8_t)((uint8_t)(mem_rd8(data_seg, 0x680U)) + (uint8_t)(0x80U)));
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x98EU));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x98EU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(3U));
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x992U));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x992U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x9B6U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0xA7C1U));
    acc = common_rom_ef35_0000_fn(mem_rd16(0xA7C1U, 0x996U), mem_rd16(0xA7C1U, 0x998U));
    acc = rs232_rx_handle_operation_init(state_val);
    src_off = (uint16_t)(mem_rd16(0xA7C1U, 0x97AU));
    extra_seg = mem_rd16(0xA7C1U, (uint16_t)(0x97AU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(extra_seg, src_off, (uint16_t)((uint16_t)(mem_rd16(extra_seg, src_off)) + 1U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA7C1U, 0x97EU)));
    data_seg = (uint16_t)(mem_rd16(0xA7C1U, 0x980U));
    acc = (uint16_t)(state_val);
    goto L_078C;
L_06CD:
    src_off = (uint16_t)(mem_rd16(0xA7C1U, 0x97AU));
    extra_seg = mem_rd16(0xA7C1U, (uint16_t)(0x97AU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(extra_seg, src_off, (uint16_t)((uint16_t)(mem_rd16(extra_seg, src_off)) + 1U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA7C1U, 0x97EU)));
    data_seg = (uint16_t)(mem_rd16(0xA7C1U, 0x980U));
    acc = (uint16_t)(mode_arg);
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    acc = (uint16_t)(state_val);
    SET_LO(loop_idx, LO_BYTE(acc));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(extra_seg, src_off, (uint16_t)((uint16_t)(mem_rd16(extra_seg, src_off)) + 1U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA7C1U, 0x97EU)));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    if ((int16_t)(state_val) < (int16_t)(0x20U)) goto L_0706;
    if ((uint16_t)(state_val) != (uint16_t)(0x7FU)) goto L_0713;
L_0706:
    acc = rs232_rx_handle_operation_init(state_val);
    goto L_078E;
L_0713:
    acc = common_rom_ef35_0000_fn(mem_rd16(0xA7C1U, 0x996U), mem_rd16(0xA7C1U, 0x998U), extra_seg, extra_seg);
L_0722:
    goto L_078E;
L_0727:
    acc = rs232_rx_handle_operation(flags_arg, idx_arg);
    goto L_0722;
L_0734:
    if ((int16_t)(mode_arg) < (int16_t)(0x20U)) goto L_0740;
    if ((uint16_t)(mode_arg) != (uint16_t)(0x7FU)) goto L_074D;
L_0740:
    acc = rs232_rx_handle_operation_init(mode_arg);
    goto L_0774;
L_074D:
    acc = (uint16_t)(mode_arg);
    SET_LO(loop_idx, LO_BYTE(acc));
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    hi_word = (uint16_t)(stack_seg);
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x992U));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x992U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    acc = common_rom_ef35_0000_fn(mem_rd16(0xA7C1U, 0x996U), mem_rd16(0xA7C1U, 0x998U));
L_0774:
    src_off = (uint16_t)(mem_rd16(0xA7C1U, 0x97AU));
    extra_seg = mem_rd16(0xA7C1U, (uint16_t)(0x97AU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(extra_seg, src_off, (uint16_t)((uint16_t)(mem_rd16(extra_seg, src_off)) + 1U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA7C1U, 0x97EU)));
    data_seg = (uint16_t)(mem_rd16(0xA7C1U, 0x980U));
    acc = (uint16_t)(mode_arg);
L_078C:
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
L_078E:
    return acc;
}

/**
 * @brief Rs-232 receiver/formatter: Process subsystem entry/record
 * @address A7C1:0794 (phys 0xA83A4, 57 bytes)
 */
uint16_t rs232_rx_process_entry(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA7C1U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x98EU));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x98EU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(2U));
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x992U));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x992U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x9B2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0xA7C1U));
    acc = common_rom_ef35_0000_fn(mem_rd16(0xA7C1U, 0x996U), mem_rd16(0xA7C1U, 0x998U));
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x98EU));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x98EU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Rs-232 receiver/formatter: Execute subsystem operation
 * @address A7C1:07CD (phys 0xA83DD, 99 bytes)
 */
uint16_t rs232_rx_handle_operation(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA7C1U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x97AU));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x97AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) - 1U));
    acc = (uint16_t)(0xDU);
    acc = rs232_rx_dispatch_state(acc, 0U, 0U);
    acc = (uint16_t)(0xA3U);
    acc = gpib_evt_process_entry(mode_arg, flags_arg, acc);
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x99AU));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x99AU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0815;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(0xBU));
    acc = gpib_cmd_copy_text_field(dst_off, flags_arg);
L_0815:
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x97AU));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x97AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x976U));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x976U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    acc = rs232_rx_process_entry();
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    return acc;
}

/**
 * @brief Rs-232 receiver/formatter: Execute subsystem operation (init)
 * @address A7C1:0830 (phys 0xA8440, 98 bytes)
 */
uint16_t rs232_rx_handle_operation_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA7C1U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x98EU));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x98EU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(2U));
    if ((int16_t)(mode_arg) >= (int16_t)(0x20U)) goto L_0861;
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xA7C1U, (uint16_t)(dst_off + 0x9BAU)));
    hi_word = (uint16_t)(mem_rd16(0xA7C1U, (uint16_t)(dst_off + 0x9BCU)));
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x992U));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x992U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    goto L_0873;
L_0861:
    if ((uint16_t)(mode_arg) != (uint16_t)(0x7FU)) goto L_0885;
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x992U));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x992U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x9AEU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0xA7C1U));
L_0873:
    acc = common_rom_ef35_0000_fn(mem_rd16(0xA7C1U, 0x996U), mem_rd16(0xA7C1U, 0x998U));
L_0885:
    dst_off = (uint16_t)(mem_rd16(0xA7C1U, 0x98EU));
    data_seg = mem_rd16(0xA7C1U, (uint16_t)(0x98EU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Gpib query handler: Process subsystem entry/record
 * @address A86B:006F (phys 0xA871F, 68 bytes)
 */
uint16_t gpib_qry_process_entry(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xC8U));
    acc = common_sys_db_update(dst_off, flags_arg, idx_arg, val_arg);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0096;
    acc = (uint16_t)(3U);
    goto L_00AF;
L_0096:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xCAU));
    acc = gpib_sto_improper_internal_enumeration(dst_off, flags_arg, idx_arg, val_arg);
L_00AF:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    return acc;
}

/**
 * @brief Gpib query handler: handle 'STO%d'
 * @address A86B:00B3 (phys 0xA8763, 58 bytes)
 * @strings "STO%d"
 */
uint16_t gpib_qry_sto(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    dst_off = (uint16_t)(mem_rd16(0xA86BU, 0x2F6U));
    data_seg = mem_rd16(0xA86BU, (uint16_t)(0x2F6U + 2U));
    acc = (uint16_t)(0x312U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_a(acc, stack_seg, acc, 0xA86BU, mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, mode_arg, flags_arg);
    return acc;
}

/**
 * @brief Gpib query handler: Format display/output text string
 * @address A86B:00ED (phys 0xA879D, 313 bytes)
 */
uint16_t gpib_qry_format_label_text(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    hi_word = (uint16_t)(stack_seg);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    base = (uint16_t)(mem_rd16(0xA86BU, 0x2FAU));
    data_seg = mem_rd16(0xA86BU, (uint16_t)(0x2FAU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, base)) != (uint16_t)(0U)) goto L_010F;
    src_off = (uint16_t)(0x138U);
    goto L_0112;
L_010F:
    src_off = (uint16_t)(0x152U);
L_0112:
    if ((uint16_t)(src_off) != (uint16_t)(0x138U)) goto L_013C;
    base = (uint16_t)(mem_rd16(0xA86BU, 0x2FEU));
    data_seg = mem_rd16(0xA86BU, (uint16_t)(0x2FEU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, base)) == (uint16_t)(0U)) goto L_013C;
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(0xEU);
L_012B:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = common_sys_db_query(acc, stack_seg, acc, mem_rd16(data_seg, (uint16_t)(base + 0x6U)));
    goto L_0207;
L_013C:
    if ((uint16_t)(src_off) != (uint16_t)(0x152U)) goto L_0157;
    base = (uint16_t)(mem_rd16(0xA86BU, 0x2FEU));
    data_seg = mem_rd16(0xA86BU, (uint16_t)(0x2FEU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, base)) == (uint16_t)(0U)) goto L_0157;
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(0xFU);
    goto L_012B;
L_0157:
    base = (uint16_t)(mem_rd16(0xA86BU, 0x306U));
    data_seg = mem_rd16(0xA86BU, (uint16_t)(0x306U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, base));
    loop_idx = (uint16_t)(acc);
    base = (uint16_t)(mem_rd16(0xA86BU, 0x302U));
    data_seg = mem_rd16(0xA86BU, (uint16_t)(0x302U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, base));
    if ((uint16_t)(acc) == (uint16_t)(loop_idx)) goto L_01D6;
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = common_sys_db_query(acc, stack_seg, src_off, mem_rd16(data_seg, (uint16_t)(base + 0x6U)));
    base = (uint16_t)(mem_rd16(0xA86BU, 0x302U));
    data_seg = mem_rd16(0xA86BU, (uint16_t)(0x302U + 2U));
    acc = (uint16_t)(0x318U);
    acc = sprintf_len(state_val, cur_val, acc, 0xA86BU, mem_rd16(data_seg, base));
    state_val = (uint16_t)((uint16_t)(state_val) + (uint16_t)(acc));
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(0x14EU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = common_sys_db_query(acc, stack_seg, acc, mem_rd16(data_seg, (uint16_t)(base + 0x6U)));
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = common_sys_db_query(acc, stack_seg, src_off, mem_rd16(data_seg, (uint16_t)(base + 0x6U)));
    base = (uint16_t)(mem_rd16(0xA86BU, 0x306U));
    data_seg = mem_rd16(0xA86BU, (uint16_t)(0x306U + 2U));
    acc = (uint16_t)(0x31BU);
    goto L_01F5;
L_01D6:
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = common_sys_db_query(acc, stack_seg, src_off, mem_rd16(data_seg, (uint16_t)(base + 0x6U)));
    base = (uint16_t)(mem_rd16(0xA86BU, 0x302U));
    data_seg = mem_rd16(0xA86BU, (uint16_t)(0x302U + 2U));
    acc = (uint16_t)(0x31EU);
L_01F5:
    acc = sprintf_len(state_val, cur_val, acc, 0xA86BU, mem_rd16(data_seg, base));
    state_val = (uint16_t)((uint16_t)(state_val) + (uint16_t)(acc));
L_0207:
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr8(data_seg, base, (uint8_t)(0U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = gpib_keyword_lookup(acc, stack_seg, mode_arg, flags_arg);
    return acc;
}

/**
 * @brief Gpib query handler: handle 'MSB'
 * @address A86B:0226 (phys 0xA88D6, 67 bytes)
 * @strings "MSB", "LSB"
 */
uint16_t gpib_qry_msb(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    dst_off = (uint16_t)(mem_rd16(0xA86BU, 0x30AU));
    data_seg = mem_rd16(0xA86BU, (uint16_t)(0x30AU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_023E;
    acc = (uint16_t)(0x321U);
    goto L_0242;
L_023E:
    acc = (uint16_t)(0x325U);
L_0242:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = str_copy(acc, stack_seg, acc, 0xA86BU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, mode_arg, flags_arg);
    return acc;
}

/**
 * @brief Gpib query handler: Process subsystem entry/record (init)
 * @address A86B:0269 (phys 0xA8919, 64 bytes)
 */
uint16_t gpib_qry_process_entry_init(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    hi_word = (uint16_t)(stack_seg);
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(0xA86BU, 0x30EU));
    data_seg = mem_rd16(0xA86BU, (uint16_t)(0x30EU + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = gpib_sto_process_entry_config(acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, mode_arg, flags_arg);
    (void)dst_off;
    (void)data_seg;
    (void)state_val;
    return acc;
}

/**
 * @brief Gpib query handler: Process subsystem entry/record (reset)
 * @address A86B:02A9 (phys 0xA8959, 68 bytes)
 */
uint16_t gpib_qry_process_entry_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x2BU));
    acc = common_sys_db_update(dst_off, flags_arg, idx_arg, val_arg);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_02D0;
    acc = (uint16_t)(3U);
    goto L_02E9;
L_02D0:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x2AU));
    acc = gpib_sto_improper_internal_enumeration(dst_off, flags_arg, idx_arg, val_arg);
L_02E9:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    return acc;
}

/**
 * @brief Gpib query handler: Copy/measure string field
 * @address A86B:0330 (phys 0xA89E0, 819 bytes)
 */
uint16_t gpib_qry_copy_text_field(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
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

    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    hi_word = (uint16_t)(stack_seg);
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    acc = (uint16_t)(0x978U);
    acc = str_copy(loop_idx, hi_word, acc, 0xA86BU);
    acc = str_len(loop_idx, tmp_word);
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + (uint16_t)(acc));
    acc = (uint16_t)(0x982U);
    acc = str_copy(loop_idx, tmp_word, acc, 0xA86BU);
    acc = str_len(loop_idx, tmp_word);
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + (uint16_t)(acc));
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x22U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = str_copy(loop_idx, tmp_word, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = str_len(acc, stack_seg);
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + (uint16_t)(acc));
    acc = (uint16_t)(0x98EU);
    acc = str_copy(loop_idx, tmp_word, acc, 0xA86BU);
    acc = str_len(loop_idx, tmp_word);
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + (uint16_t)(acc));
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x23U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = str_copy(loop_idx, tmp_word, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = str_len(acc, stack_seg);
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + (uint16_t)(acc));
    acc = (uint16_t)(0x994U);
    acc = str_copy(loop_idx, tmp_word, acc, 0xA86BU);
    acc = str_len(loop_idx, tmp_word);
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + (uint16_t)(acc));
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x24U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = str_copy(loop_idx, tmp_word, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = str_len(acc, stack_seg);
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(0xA86BU, 0x94AU));
    hi_word = (uint16_t)(mem_rd16(0xA86BU, 0x94CU));
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    saved_val = (uint16_t)(0U);
L_04BA:
    if ((int16_t)(saved_val) < (int16_t)(2U)) goto L_04C4;
    goto L_055E;
L_04C4:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x20EU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x20EU) + 2U));
    entry_seg = (uint16_t)((uint16_t)(entry_seg) + 1U);
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) == (uint8_t)(0x59U)) goto L_04D4;
    goto L_0557;
L_04D4:
    acc = (uint16_t)(0x99AU);
    acc = str_copy(loop_idx, tmp_word, acc, 0xA86BU);
    acc = str_len(loop_idx, tmp_word);
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x20AU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x20AU) + 2U));
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + 1U);
    acc = (uint16_t)(saved_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x31U));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    dst_off = (uint16_t)(loop_idx);
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + 1U);
    mem_wr8(data_seg, dst_off, (uint8_t)(0x2FU));
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2CU);
    acc = trampoline_b1_aae8_0009(acc, acc, saved_val, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = str_copy(loop_idx, tmp_word, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = str_len(acc, stack_seg);
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + (uint16_t)(acc));
L_0557:
    saved_val = (uint16_t)((uint16_t)(saved_val) + 1U);
    goto L_04BA;
L_055E:
    work_word = (uint16_t)(1U);
L_0564:
    if ((int16_t)(work_word) <= (int16_t)(4U)) goto L_056E;
    goto L_0642;
L_056E:
    saved_val = (uint16_t)(0U);
L_0574:
    if ((int16_t)(saved_val) < (int16_t)(8U)) goto L_057E;
    goto L_063B;
L_057E:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x20EU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x20EU) + 2U));
    entry_seg = (uint16_t)((uint16_t)(entry_seg) + 1U);
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) == (uint8_t)(0x59U)) goto L_058E;
    goto L_0634;
L_058E:
    acc = (uint16_t)(0x9A0U);
    acc = str_copy(loop_idx, tmp_word, acc, 0xA86BU);
    acc = str_len(loop_idx, tmp_word);
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x20AU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x20AU) + 2U));
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + 1U);
    src_off = (uint16_t)(work_word);
    SET_LO(acc, mem_rd8(0xA86BU, (uint16_t)(src_off + 0x96AU)));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    dst_off = (uint16_t)(loop_idx);
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + 1U);
    acc = (uint16_t)(saved_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x31U));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    dst_off = (uint16_t)(loop_idx);
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + 1U);
    mem_wr8(data_seg, dst_off, (uint8_t)(0x2FU));
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    dst_off = (uint16_t)(work_word);
    dst_off = (uint16_t)((uint16_t)(dst_off) - 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xA86BU, (uint16_t)(dst_off + 0x970U)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(saved_val));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = str_copy(loop_idx, tmp_word, acc, stack_seg);
    acc = str_len(loop_idx, tmp_word);
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + (uint16_t)(acc));
L_0634:
    saved_val = (uint16_t)((uint16_t)(saved_val) + 1U);
    goto L_0574;
L_063B:
    work_word = (uint16_t)((uint16_t)(work_word) + 1U);
    goto L_0564;
L_0642:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x20AU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x20AU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = gpib_keyword_lookup(acc, stack_seg, mode_arg, flags_arg);
    (void)entry_off;
    return acc;
}

/**
 * @brief Gpib query handler: Dispatch operation via switch jump table
 * @address A86B:0663 (phys 0xA8D13, 166 bytes)
 */
uint16_t gpib_qry_dispatch_state(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    (void)mode_arg;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2BU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)), acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)));
    base = (uint16_t)(0x36CU);
    count = (uint16_t)(5U);
L_0691:
    base = (uint16_t)((uint16_t)(base) + 1U);
    base = (uint16_t)((uint16_t)(base) + 1U);
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_0691;
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(0xA86BU, base))) return acc;
    return indirect_call_near(0xA86BU, mem_rd16(0xA86BU, (uint16_t)(base + 0xAU)));
}

/**
 * @brief Gpib query handler: Dispatch operation via switch jump table (init)
 * @address A86B:0709 (phys 0xA8DB9, 166 bytes)
 */
uint16_t gpib_qry_dispatch_state_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    (void)mode_arg;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2DU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)), acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)));
    base = (uint16_t)(0x412U);
    count = (uint16_t)(5U);
L_0737:
    base = (uint16_t)((uint16_t)(base) + 1U);
    base = (uint16_t)((uint16_t)(base) + 1U);
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_0737;
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(0xA86BU, base))) return acc;
    return indirect_call_near(0xA86BU, mem_rd16(0xA86BU, (uint16_t)(base + 0xAU)));
}

/**
 * @brief Gpib query handler: Execute subsystem operation
 * @address A86B:07AF (phys 0xA8E5F, 160 bytes)
 */
uint16_t gpib_qry_handle_operation(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    hi_word = (uint16_t)(stack_seg);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = (uint16_t)(mem_rd16(0xA86BU, 0x94EU));
    hi_word = (uint16_t)(mem_rd16(0xA86BU, 0x950U));
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
    src_off = (uint16_t)(1U);
L_07D5:
    if ((int16_t)(src_off) > (int16_t)(4U)) goto L_0830;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
    base = (uint16_t)(src_off);
    SET_LO(acc, mem_rd8(0xA86BU, (uint16_t)(base + 0x96AU)));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    dst_off = (uint16_t)(state_val);
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
    mem_wr8(data_seg, dst_off, (uint8_t)(0x3AU));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x44U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x44U) + 2U));
    entry_off = (uint16_t)((uint16_t)(entry_off) + 1U);
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x59U)) goto L_0808;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(9U);
    goto L_0811;
L_0808:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(0x9AU);
L_0811:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = common_sys_db_query(acc, stack_seg, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    if ((int16_t)(src_off) >= (int16_t)(4U)) goto L_082D;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
    mem_wr8(data_seg, dst_off, (uint8_t)(0x2CU));
L_082D:
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_07D5;
L_0830:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = gpib_keyword_lookup(acc, stack_seg, mode_arg, flags_arg);
    (void)cur_val;
    (void)loop_idx;
    return acc;
}

/**
 * @brief Gpib query handler: Execute subsystem operation (init)
 * @address A86B:084F (phys 0xA8EFF, 111 bytes)
 */
uint16_t gpib_qry_handle_operation_init(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    hi_word = (uint16_t)(stack_seg);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(0x152U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = common_sys_db_query(acc, stack_seg, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xBU);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
    acc = (uint16_t)(loop_idx);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x31U));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    dst_off = (uint16_t)(state_val);
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = gpib_keyword_lookup(acc, stack_seg, mode_arg, flags_arg);
    (void)cur_val;
    return acc;
}

/**
 * @brief Gpib query handler: Copy/measure string field (init)
 * @address A86B:08BE (phys 0xA8F6E, 89 bytes)
 */
uint16_t gpib_qry_copy_text_field_init(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xDU);
    acc = (uint16_t)(0x16U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)(state_val);
    if ((uint16_t)(acc) == (uint16_t)(1U)) goto L_08EC;
    acc = (uint16_t)(0x9C0U);
    goto L_08F0;
L_08EC:
    acc = (uint16_t)(0x9BBU);
L_08F0:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = str_copy(acc, stack_seg, acc, 0xA86BU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, mode_arg, flags_arg);
    return acc;
}

/**
 * @brief Gpib query handler: Execute subsystem operation (reset)
 * @address A86B:0917 (phys 0xA8FC7, 138 bytes)
 */
uint16_t gpib_qry_handle_operation_reset(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xFU);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((int16_t)(state_val) >= (int16_t)(8U)) goto L_0947;
    tmp_word = (uint16_t)(0U);
    acc = (uint16_t)(state_val);
    goto L_0967;
L_0947:
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(8U));
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(0xA86BU, 0x952U)); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    tmp_word = (uint16_t)(acc);
    dst_off = (uint16_t)(tmp_word);
    dst_off = (uint16_t)((uint16_t)(dst_off) - 1U);
    SET_LO(count, 5U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(8U));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(dst_off));
L_0967:
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    loop_idx = (uint16_t)(acc);
    dst_off = (uint16_t)(tmp_word);
    SET_LO(acc, mem_rd8(0xA86BU, (uint16_t)(dst_off + 0x96AU)));
    /* cwde  */
    acc = (uint16_t)(0x9C4U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_a(acc, stack_seg, acc, 0xA86BU, acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, mode_arg, flags_arg);
    (void)loop_idx;
    return acc;
}

/**
 * @brief Gpib query handler: Execute subsystem operation (setup)
 * @address A86B:09A1 (phys 0xA9051, 121 bytes)
 */
uint16_t gpib_qry_handle_operation_setup(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    acc = (uint16_t)(mem_rd16(0xA86BU, 0x94AU));
    hi_word = (uint16_t)(mem_rd16(0xA86BU, 0x94CU));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x59U)) goto L_09C9;
    acc = (uint16_t)(1U);
    goto L_09CB;
L_09C9:
    acc = (uint16_t)(0U);
L_09CB:
    tmp_word = (uint16_t)(acc);
    entry_off = (uint16_t)(1U);
L_09D3:
    if ((int16_t)(entry_off) >= (int16_t)(0x22U)) goto L_09EC;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x59U)) goto L_09E7;
    tmp_word = (uint16_t)((uint16_t)(tmp_word) + 1U);
L_09E7:
    entry_off = (uint16_t)((uint16_t)(entry_off) + 1U);
    goto L_09D3;
L_09EC:
    acc = (uint16_t)(0x9CAU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = sprintf_a(acc, stack_seg, acc, 0xA86BU, tmp_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = gpib_keyword_lookup(acc, stack_seg, mode_arg, flags_arg);
    (void)cur_val;
    return acc;
}

/**
 * @brief Gpib query handler: Execute subsystem operation (config)
 * @address A86B:0A1A (phys 0xA90CA, 126 bytes)
 */
uint16_t gpib_qry_handle_operation_config(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xA5U));
    acc = common_sys_db_update(dst_off, flags_arg, idx_arg, val_arg);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0A41;
L_0A3C:
    acc = (uint16_t)(3U);
    goto L_0A94;
L_0A41:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xA4U));
    acc = common_sys_db_update(dst_off, flags_arg, idx_arg, val_arg);
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0A3C;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xA6U));
    acc = common_sys_db_update(dst_off, flags_arg, idx_arg, val_arg);
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0A3C;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xA7U));
    acc = gpib_sto_improper_internal_enumeration(dst_off, flags_arg, idx_arg, val_arg);
L_0A94:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    return acc;
}

/**
 * @brief Gpib query handler: Dispatch operation via switch jump table (reset)
 * @address A86B:0A98 (phys 0xA9148, 165 bytes)
 */
uint16_t gpib_qry_dispatch_state_reset(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    (void)mode_arg;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(6U);
    acc = (uint16_t)(0x1DU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)), acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)));
    base = (uint16_t)(0x7A2U);
    count = (uint16_t)(5U);
L_0AC7:
    base = (uint16_t)((uint16_t)(base) + 1U);
    base = (uint16_t)((uint16_t)(base) + 1U);
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_0AC7;
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(0xA86BU, base))) return acc;
    return indirect_call_near(0xA86BU, mem_rd16(0xA86BU, (uint16_t)(base + 0xAU)));
}

/**
 * @brief Gpib query handler: Execute subsystem operation (open)
 * @address A86B:0B3D (phys 0xA91ED, 158 bytes)
 */
uint16_t gpib_qry_handle_operation_open(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t extra_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    acc = vrtx_lock();
    src_off = (uint16_t)(mem_rd16(0xA86BU, 0x958U));
    extra_seg = mem_rd16(0xA86BU, (uint16_t)(0x958U + 2U));
    dst_off = (uint16_t)(mem_rd16(0xA86BU, 0x954U));
    data_seg = mem_rd16(0xA86BU, (uint16_t)(0x954U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(extra_seg, src_off))) goto L_0B66;
    acc = (uint16_t)(0xFFFFU);
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(acc);
    goto L_0BA5;
L_0B66:
    dst_off = (uint16_t)(mem_rd16(0xA86BU, 0x958U));
    data_seg = mem_rd16(0xA86BU, (uint16_t)(0x958U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((int16_t)(acc) < (int16_t)(0x15U)) goto L_0B78;
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
L_0B78:
    src_off = (uint16_t)(mem_rd16(0xA86BU, 0x958U));
    extra_seg = mem_rd16(0xA86BU, (uint16_t)(0x958U + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA86BU, 0x95CU)));
    data_seg = (uint16_t)(mem_rd16(0xA86BU, 0x95EU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    state_val = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA86BU, 0x95CU)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    tmp_word = (uint16_t)(acc);
L_0BA5:
    acc = vrtx_unlock();
    acc = (uint16_t)(0x9D8U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_a(acc, stack_seg, acc, 0xA86BU, state_val, tmp_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, mode_arg, flags_arg);
    return acc;
}

/**
 * @brief Gpib query handler: Process subsystem entry/record (setup)
 * @address A86B:0BDB (phys 0xA928B, 58 bytes)
 */
uint16_t gpib_qry_process_entry_setup(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    dst_off = (uint16_t)(mem_rd16(0xA86BU, 0x960U));
    data_seg = mem_rd16(0xA86BU, (uint16_t)(0x960U + 2U));
    acc = (uint16_t)(0x9DEU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_a(acc, stack_seg, acc, 0xA86BU, mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, mode_arg, flags_arg);
    return acc;
}

/**
 * @brief Gpib query handler: Execute subsystem operation (close)
 * @address A86B:0C15 (phys 0xA92C5, 100 bytes)
 */
uint16_t gpib_qry_handle_operation_close(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t extra_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    (void)mode_arg;

    src_off = (uint16_t)(mem_rd16(0xA86BU, 0x964U));
    extra_seg = mem_rd16(0xA86BU, (uint16_t)(0x964U + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA86BU, 0x968U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, src_off)));
    hi_word = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x2U)));
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x104U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x104U) + 2U));
    acc = (uint16_t)(0x9E2U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_a(acc, stack_seg, acc, 0xA86BU, mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    (void)state_val;
    (void)tmp_word;
    return acc;
}

/**
 * @brief Gpib query handler: Process subsystem entry/record (config)
 * @address A86B:0D20 (phys 0xA93D0, 68 bytes)
 */
uint16_t gpib_qry_process_entry_config(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xFFU));
    acc = common_sys_db_update(dst_off, flags_arg, idx_arg, val_arg);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0D47;
    acc = (uint16_t)(3U);
    goto L_0D60;
L_0D47:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x101U));
    acc = gpib_sto_improper_internal_enumeration(dst_off, flags_arg, idx_arg, val_arg);
L_0D60:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    return acc;
}

/**
 * @brief Gpib query handler: Dispatch operation via switch jump table (setup)
 * @address A86B:0D64 (phys 0xA9414, 196 bytes)
 */
uint16_t gpib_qry_dispatch_state_setup(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    (void)mode_arg;

    cur_val = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    tmp_word = (uint16_t)(acc);
L_0D7A:
    dst_off = (uint16_t)(cur_val);
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xA86BU, (uint16_t)(dst_off + 0x4B0U)));
    src_off = (uint16_t)(acc);
    if ((int16_t)(acc) <= (int16_t)(0U)) goto L_0E09;
    state_val = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0x104U));
    if ((uint16_t)(acc) > (uint16_t)(3U)) goto L_0DDB;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        default: break;
    }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off)));
    mem_wr16(data_seg, 0x9100U, (uint16_t)(acc));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off - 0x582U), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off - 0x582U))) + (uint8_t)(LO_BYTE(acc))));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xEBU));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off - 0x582U), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off - 0x582U))) - (uint8_t)(LO_BYTE(acc))));
    if ((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off - 0x582U))) == (uint8_t)(0U)) goto L_0DDB;
    if ((uint16_t)(tmp_word) == (uint16_t)(2U)) goto L_0DDB;
    goto L_0DD9;
    if ((uint16_t)(tmp_word) == (uint16_t)(4U)) goto L_0DDB;
    if ((uint16_t)(tmp_word) == (uint16_t)(2U)) goto L_0DDB;
    if ((uint16_t)(tmp_word) == (uint16_t)(3U)) goto L_0DDB;
L_0DD9:
    if ((uint16_t)(tmp_word) != (uint16_t)(5U)) goto L_0DE0;
L_0DDB:
    state_val = (uint16_t)(1U);
L_0DE0:
    if ((uint16_t)(state_val) == (uint16_t)(0U)) goto L_0D7A;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(src_off));
    acc = common_sys_db_update(dst_off, flags_arg, idx_arg, val_arg);
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0E04;
    goto L_0D7A;
L_0E04:
    acc = (uint16_t)(3U);
    goto L_0E22;
L_0E09:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x109U));
    acc = gpib_sto_improper_internal_enumeration(dst_off, flags_arg, idx_arg, val_arg);
L_0E22:
    return acc;
}

/**
 * @brief Gpib query handler: Execute subsystem operation (start)
 * @address A86B:0E28 (phys 0xA94D8, 111 bytes)
 */
uint16_t gpib_qry_handle_operation_start(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    (void)mode_arg;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    hi_word = (uint16_t)(stack_seg);
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA86BU, 0x4AEU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA86BU, 0x4AAU)));
    data_seg = (uint16_t)(mem_rd16(0xA86BU, 0x4ACU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    SET_LO(count, 4U);
    acc = (uint16_t)((uint16_t)(acc) >> ((LO_BYTE(count)) & 0x1FU));
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) & (uint16_t)(7U));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = common_sys_db_query(acc, stack_seg, mem_rd16(0xA86BU, (uint16_t)(dst_off + 0x4CCU)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x24U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x24U) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    (void)state_val;
    return acc;
}

/**
 * @brief Gpib query handler: Execute subsystem operation (stop)
 * @address A86B:0E97 (phys 0xA9547, 109 bytes)
 */
uint16_t gpib_qry_handle_operation_stop(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t extra_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    (void)mode_arg;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    hi_word = (uint16_t)(stack_seg);
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0xCU)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA86BU, 0x4AEU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA86BU, 0x4AAU)));
    data_seg = (uint16_t)(mem_rd16(0xA86BU, 0x4ACU));
    if (((mem_rd16(data_seg, (uint16_t)(dst_off + 0x1U))) & (1U)) == 0U) goto L_0ECE;
    src_off = (uint16_t)(0xD9U);
    goto L_0ED1;
L_0ECE:
    src_off = (uint16_t)(0xD6U);
L_0ED1:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = common_sys_db_query(acc, stack_seg, src_off, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x24U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x24U) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    (void)state_val;
    return acc;
}

/**
 * @brief Gpib query handler: Execute subsystem operation (update)
 * @address A86B:0F04 (phys 0xA95B4, 109 bytes)
 */
uint16_t gpib_qry_handle_operation_update(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t extra_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    (void)mode_arg;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    hi_word = (uint16_t)(stack_seg);
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0xCU)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA86BU, 0x4AEU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA86BU, 0x4AAU)));
    data_seg = (uint16_t)(mem_rd16(0xA86BU, 0x4ACU));
    if (((mem_rd16(data_seg, (uint16_t)(dst_off + 0x1U))) & (2U)) == 0U) goto L_0F3B;
    src_off = (uint16_t)(0x1CU);
    goto L_0F3E;
L_0F3B:
    src_off = (uint16_t)(0x1BU);
L_0F3E:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = common_sys_db_query(acc, stack_seg, src_off, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x24U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x24U) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    (void)state_val;
    return acc;
}

/**
 * @brief Gpib query handler: Execute subsystem operation (refresh)
 * @address A86B:0F71 (phys 0xA9621, 108 bytes)
 */
uint16_t gpib_qry_handle_operation_refresh(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t extra_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    (void)mode_arg;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    hi_word = (uint16_t)(stack_seg);
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0xCU)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA86BU, 0x4AEU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA86BU, 0x4AAU)));
    data_seg = (uint16_t)(mem_rd16(0xA86BU, 0x4ACU));
    if (((mem_rd16(data_seg, dst_off)) & (0x80U)) == 0U) goto L_0FA7;
    src_off = (uint16_t)(0x16AU);
    goto L_0FAA;
L_0FA7:
    src_off = (uint16_t)(0x91U);
L_0FAA:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = common_sys_db_query(acc, stack_seg, src_off, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x24U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x24U) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    (void)state_val;
    return acc;
}

/**
 * @brief Gpib query handler: Execute subsystem operation (apply)
 * @address A86B:0FDD (phys 0xA968D, 165 bytes)
 */
uint16_t gpib_qry_handle_operation_apply(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t extra_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    (void)mode_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    loop_idx = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    hi_word = (uint16_t)(stack_seg);
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA86BU, 0x4AEU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    entry_off = (uint16_t)(acc);
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0xCU)));
    if ((uint16_t)(acc) != (uint16_t)(6U)) goto L_1015;
    acc = (uint16_t)(1U);
    goto L_1017;
L_1015:
    acc = (uint16_t)(0U);
L_1017:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    count = (uint16_t)(acc);
    base = (uint16_t)(loop_idx);
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(count));
    dst_off = (uint16_t)(mem_rd16(0xA86BU, (uint16_t)(base + 0x4BCU)));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA86BU, 0x4AAU)));
    data_seg = (uint16_t)(mem_rd16(0xA86BU, 0x4ACU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(entry_off));
    src_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(0x2FU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = common_sys_db_query(acc, stack_seg, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    acc = (uint16_t)(0x4DCU);
    acc = sprintf_a(tmp_word, state_val, acc, 0xA86BU, loop_idx, src_off);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    return acc;
}

/**
 * @brief Gpib query handler: Format display/output text string (init)
 * @address A86B:1082 (phys 0xA9732, 216 bytes)
 */
uint16_t gpib_qry_format_label_text_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    (void)mode_arg;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    hi_word = (uint16_t)(stack_seg);
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    entry_off = (uint16_t)(acc);
    src_off = (uint16_t)(0U);
L_10A5:
    if ((int16_t)(src_off) < (int16_t)(4U)) goto L_10AD;
    goto L_1139;
L_10AD:
    if ((uint16_t)(src_off) == (uint16_t)(0U)) goto L_10BC;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xA4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xA4U) + 2U));
    tmp_word = (uint16_t)((uint16_t)(tmp_word) + 1U);
    mem_wr8(data_seg, dst_off, (uint8_t)(0x2CU));
L_10BC:
    acc = (uint16_t)(entry_off);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA86BU, 0x4AEU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    entry_seg = (uint16_t)(acc);
    if ((uint16_t)(entry_off) != (uint16_t)(6U)) goto L_10D5;
    acc = (uint16_t)(1U);
    goto L_10D7;
L_10D5:
    acc = (uint16_t)(0U);
L_10D7:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    count = (uint16_t)(acc);
    base = (uint16_t)(src_off);
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(count));
    dst_off = (uint16_t)(mem_rd16(0xA86BU, (uint16_t)(base + 0x4BCU)));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA86BU, 0x4AAU)));
    data_seg = (uint16_t)(mem_rd16(0xA86BU, 0x4ACU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(entry_seg));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    loop_idx = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(0x2FU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = common_sys_db_query(acc, stack_seg, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    acc = (uint16_t)(0x4E2U);
    acc = sprintf_len(tmp_word, state_val, acc, 0xA86BU, src_off, loop_idx);
    tmp_word = (uint16_t)((uint16_t)(tmp_word) + (uint16_t)(acc));
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_10A5;
L_1139:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xA4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xA4U) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    return acc;
}

/**
 * @brief Gpib query handler: Execute subsystem operation (commit)
 * @address A86B:115A (phys 0xA980A, 112 bytes)
 */
uint16_t gpib_qry_handle_operation_commit(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    (void)mode_arg;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    hi_word = (uint16_t)(stack_seg);
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA86BU, 0x4AEU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA86BU, 0x4AAU)));
    data_seg = (uint16_t)(mem_rd16(0xA86BU, 0x4ACU));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1U)));
    SET_LO(count, 5U);
    acc = (uint16_t)((uint16_t)(acc) >> ((LO_BYTE(count)) & 0x1FU));
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) & (uint16_t)(3U));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = common_sys_db_query(acc, stack_seg, mem_rd16(0xA86BU, (uint16_t)(dst_off + 0x4D6U)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x24U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x24U) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    (void)state_val;
    return acc;
}

/**
 * @brief Gpib query handler: Dispatch operation via switch jump table (config)
 * @address A86B:1210 (phys 0xA98C0, 400 bytes)
 */
uint16_t gpib_qry_dispatch_state_config(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t extra_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t stack_sp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x8U))));
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(0x2FAU);
    cur_val = (uint16_t)(0xA86BU);
L_1230:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    state_val = (uint16_t)((uint16_t)(state_val) + (uint16_t)(2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    if ((int16_t)(acc) > (int16_t)(0U)) goto L_1245;
    goto L_1381;
L_1245:
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0x5BU));
    if ((uint16_t)(acc) <= (uint16_t)(4U)) goto L_1250;
    goto L_1361;
L_1250:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        default: break;
    }
    mem_wr8(data_seg, (uint16_t)(base + dst_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + dst_off))) | (uint8_t)(LO_BYTE(acc))));
    mem_wr8(data_seg, (uint16_t)(src_off + 0x5100U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(src_off + 0x5100U))) + (uint8_t)(HI_BYTE(hi_word))));
    mem_wr16(data_seg, src_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, src_off)) + (uint16_t)(stack_sp)));
    mem_wr16(stack_seg, (uint16_t)(frame_bp + dst_off - 0x5BAU), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off - 0x5BAU))) + (uint16_t)(count)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA86BU, 0x2F8U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA86BU, 0x2F4U)));
    data_seg = (uint16_t)(mem_rd16(0xA86BU, 0x2F6U));
    if (((mem_rd16(data_seg, dst_off)) & (0x100U)) != 0U) goto L_1280;
    goto L_1314;
L_1280:
    acc = (uint16_t)(tmp_word);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA86BU, 0x2F8U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA86BU, 0x2F4U)));
    if (((mem_rd16(data_seg, dst_off)) & (0x100U)) == 0U) goto L_12AF;
    acc = (uint16_t)(tmp_word);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA86BU, 0x2F8U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA86BU, 0x2F4U)));
    if (((mem_rd16(data_seg, dst_off)) & (8U)) == 0U) goto L_12AF;
    acc = (uint16_t)(1U);
    goto L_12B1;
L_12AF:
    acc = (uint16_t)(0U);
L_12B1:
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_1314;
L_12B6:
    acc = (uint16_t)(1U);
L_12B9:
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_12C1;
    goto L_1361;
L_12C1:
    goto L_1230;
    acc = (uint16_t)(tmp_word);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA86BU, 0x2F8U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA86BU, 0x2F4U)));
    data_seg = (uint16_t)(mem_rd16(0xA86BU, 0x2F6U));
    if (((mem_rd16(data_seg, dst_off)) & (0x100U)) == 0U) goto L_1314;
    acc = (uint16_t)(tmp_word);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA86BU, 0x2F8U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA86BU, 0x2F4U)));
    if (((mem_rd16(data_seg, dst_off)) & (0x100U)) == 0U) goto L_130D;
    acc = (uint16_t)(tmp_word);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA86BU, 0x2F8U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA86BU, 0x2F4U)));
    if (((mem_rd16(data_seg, dst_off)) & (0x20U)) == 0U) goto L_130D;
    acc = (uint16_t)(1U);
    goto L_130F;
L_130D:
    acc = (uint16_t)(0U);
L_130F:
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_12B6;
L_1314:
    acc = (uint16_t)(0U);
    goto L_12B9;
    acc = (uint16_t)(tmp_word);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA86BU, 0x2F8U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA86BU, 0x2F4U)));
    data_seg = (uint16_t)(mem_rd16(0xA86BU, 0x2F6U));
    if (((mem_rd16(data_seg, dst_off)) & (0x200U)) == 0U) goto L_1314;
    goto L_12B6;
    acc = (uint16_t)(tmp_word);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA86BU, 0x2F8U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA86BU, 0x2F4U)));
    data_seg = (uint16_t)(mem_rd16(0xA86BU, 0x2F6U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xC00U));
    if ((uint16_t)(acc) != (uint16_t)(0xC00U)) goto L_1357;
    acc = (uint16_t)(1U);
    goto L_1359;
L_1357:
    acc = (uint16_t)(0U);
L_1359:
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_1361;
    goto L_1230;
L_1361:
    acc = common_sys_db_update(mode_arg, flags_arg, idx_arg, val_arg);
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_137C;
    goto L_1230;
L_137C:
    acc = (uint16_t)(3U);
    goto L_139A;
L_1381:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x5EU));
    acc = gpib_sto_improper_internal_enumeration(dst_off, flags_arg, idx_arg, val_arg);
L_139A:
    (void)cur_val;
    return acc;
}

/**
 * @brief Gpib query handler: Compute 80287 floating-point parameter value
 * @address A86B:13A0 (phys 0xA9A50, 178 bytes)
 */
uint16_t gpib_qry_calc_fpu_value(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t extra_seg = 0xA86BU;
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
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x8U))));
    loop_idx = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    hi_word = (uint16_t)(stack_seg);
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(0xDBU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = common_sys_db_query(acc, stack_seg, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)(0x1DU);
    acc = trampoline_b1_aae8_0009(acc, acc, loop_idx, acc, stack_seg);
    if ((uint16_t)(entry_off) != (uint16_t)(0U)) goto L_1405;
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(4U);
    goto L_1410;
L_1405:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(5U);
L_1410:
    acc = (uint16_t)(0x2EU);
    acc = trampoline_b1_aae8_0009(acc, acc, loop_idx, acc, stack_seg);
    fpu_wait();
    fpu_push(fpu_rd_f32(stack_seg, (uint16_t)(frame_bp - 0x24U)));
    acc = fpu_push_double(loop_idx, acc, stack_seg);
    acc = (uint16_t)(0x304U);
    acc = sprintf_a(tmp_word, state_val, acc, 0xA86BU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    return acc;
}

/**
 * @brief Gpib query handler: Compute 80287 floating-point parameter value (init)
 * @address A86B:1452 (phys 0xA9B02, 178 bytes)
 */
uint16_t gpib_qry_calc_fpu_value_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t extra_seg = 0xA86BU;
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
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x8U))));
    loop_idx = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    hi_word = (uint16_t)(stack_seg);
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(0x144U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = common_sys_db_query(acc, stack_seg, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(8U);
    acc = (uint16_t)(0x1DU);
    acc = trampoline_b1_aae8_0009(acc, acc, loop_idx, acc, stack_seg);
    if ((uint16_t)(entry_off) != (uint16_t)(0U)) goto L_14B7;
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(7U);
    goto L_14C2;
L_14B7:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(6U);
L_14C2:
    acc = (uint16_t)(0x2EU);
    acc = trampoline_b1_aae8_0009(acc, acc, loop_idx, acc, stack_seg);
    fpu_wait();
    fpu_push(fpu_rd_f32(stack_seg, (uint16_t)(frame_bp - 0x30U)));
    acc = fpu_push_double(loop_idx, acc, stack_seg);
    acc = (uint16_t)(0x309U);
    acc = sprintf_a(tmp_word, state_val, acc, 0xA86BU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    return acc;
}

/**
 * @brief Gpib query handler: Dispatch operation via switch jump table (open)
 * @address A86B:1520 (phys 0xA9BD0, 905 bytes)
 */
uint16_t gpib_qry_dispatch_state_open(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t extra_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t stack_sp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x8U))));
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(0x412U);
    cur_val = (uint16_t)(0xA86BU);
L_1540:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    state_val = (uint16_t)((uint16_t)(state_val) + (uint16_t)(2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    if ((int16_t)(acc) > (int16_t)(0U)) goto L_1555;
    goto L_188A;
L_1555:
    base = (uint16_t)(0x49U);
    count = (uint16_t)(0xFU);
L_155B:
    base = (uint16_t)((uint16_t)(base) + 1U);
    base = (uint16_t)((uint16_t)(base) + 1U);
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_155B;
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(0xA86BU, base))) goto L_1567;
    goto L_186A;
L_1567:
    (void)cur_val;
    return indirect_call_near(0xA86BU, mem_rd16(0xA86BU, (uint16_t)(base + 0x1EU)));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    mem_wr8(data_seg, (uint16_t)(base + dst_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + dst_off))) + (uint8_t)(LO_BYTE(count))));
    hi_word = (uint16_t)((uint16_t)(hi_word) - 1U);
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off))) + (uint8_t)(LO_BYTE(count))));
    stack_sp = (uint16_t)((uint16_t)(stack_sp) - 1U);
    mem_wr8(data_seg, dst_off, (uint8_t)((uint8_t)(mem_rd8(data_seg, dst_off)) + (uint8_t)(LO_BYTE(count))));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off))) + (uint8_t)(LO_BYTE(hi_word))));
    mem_wr8(data_seg, dst_off, (uint8_t)((uint8_t)(mem_rd8(data_seg, dst_off)) + (uint8_t)(LO_BYTE(hi_word))));
    mem_wr8(data_seg, base, (uint8_t)((uint8_t)(mem_rd8(data_seg, base)) + (uint8_t)(LO_BYTE(hi_word))));
    acc = (uint16_t)(src_off);
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off))) + (uint8_t)(LO_BYTE(hi_word))));
    mem_wr16(data_seg, src_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, src_off)) + (uint16_t)(hi_word)));
    mem_wr16(stack_seg, (uint16_t)(frame_bp + dst_off), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off))) + (uint16_t)(acc)));
    mem_wr16(data_seg, (uint16_t)(base - 0x5100U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base - 0x5100U))) + (uint16_t)(acc)));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + 0x2U), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + 0x2U))) + (uint8_t)(LO_BYTE(hi_word))));
    acc = (uint16_t)(inw(0x0002U));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off))));
    { uint16_t swap_tmp = (uint16_t)(mem_rd8(data_seg, (uint16_t)(base + dst_off))); mem_wr8(data_seg, (uint16_t)(base + dst_off), (uint8_t)(LO_BYTE(acc))); SET_LO(acc, swap_tmp); }
    (void)cur_val;
    return acc;
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(LO_BYTE(cmd_arg)));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(LO_BYTE(chan_arg)));
    frame_bp = (uint16_t)((uint16_t)(frame_bp) + (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off + 0x5602U))));
    mem_wr16(stack_seg, (uint16_t)(frame_bp + dst_off - 0x5BAU), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off - 0x5BAU))) + (uint16_t)(count)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA86BU, 0x410U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA86BU, 0x40CU)));
    data_seg = (uint16_t)(mem_rd16(0xA86BU, 0x40EU));
L_15BF:
    if (((mem_rd16(data_seg, dst_off)) & (0x100U)) == 0U) goto L_161F;
L_15C1:
    acc = (uint16_t)(1U);
L_15C4:
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_15CC;
    goto L_186A;
L_15CC:
    goto L_1540;
    acc = (uint16_t)(tmp_word);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA86BU, 0x410U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA86BU, 0x40CU)));
    data_seg = (uint16_t)(mem_rd16(0xA86BU, 0x40EU));
    if (((mem_rd16(data_seg, dst_off)) & (0x100U)) == 0U) goto L_161F;
    acc = (uint16_t)(tmp_word);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA86BU, 0x410U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA86BU, 0x40CU)));
    if (((mem_rd16(data_seg, dst_off)) & (0x100U)) == 0U) goto L_1618;
    acc = (uint16_t)(tmp_word);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA86BU, 0x410U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA86BU, 0x40CU)));
    if (((mem_rd16(data_seg, dst_off)) & (8U)) == 0U) goto L_1618;
    acc = (uint16_t)(1U);
    goto L_161A;
L_1618:
    acc = (uint16_t)(0U);
L_161A:
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_15C1;
L_161F:
    acc = (uint16_t)(0U);
    goto L_15C4;
    acc = (uint16_t)(tmp_word);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA86BU, 0x410U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA86BU, 0x40CU)));
    data_seg = (uint16_t)(mem_rd16(0xA86BU, 0x40EU));
    if (((mem_rd16(data_seg, dst_off)) & (0x100U)) == 0U) goto L_161F;
    acc = (uint16_t)(tmp_word);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA86BU, 0x410U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA86BU, 0x40CU)));
    if (((mem_rd16(data_seg, dst_off)) & (0x100U)) == 0U) goto L_166C;
    acc = (uint16_t)(tmp_word);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA86BU, 0x410U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA86BU, 0x40CU)));
    if (((mem_rd16(data_seg, dst_off)) & (0x20U)) == 0U) goto L_166C;
    acc = (uint16_t)(1U);
    goto L_166E;
L_166C:
    acc = (uint16_t)(0U);
L_166E:
L_1671:
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_161F;
    goto L_15C1;
    acc = (uint16_t)(tmp_word);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA86BU, 0x410U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA86BU, 0x40CU)));
    data_seg = (uint16_t)(mem_rd16(0xA86BU, 0x40EU));
    if (((mem_rd16(data_seg, dst_off)) & (0x100U)) == 0U) goto L_161F;
    acc = (uint16_t)(tmp_word);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA86BU, 0x410U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA86BU, 0x40CU)));
    goto L_15BF;
    acc = (uint16_t)(tmp_word);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA86BU, 0x410U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA86BU, 0x40CU)));
    data_seg = (uint16_t)(mem_rd16(0xA86BU, 0x40EU));
    if (((mem_rd16(data_seg, dst_off)) & (0x100U)) == 0U) goto L_16C5;
    acc = (uint16_t)(1U);
    goto L_16C7;
L_16C5:
    acc = (uint16_t)(0U);
L_16C7:
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_16CF;
    goto L_161F;
L_16CF:
    acc = (uint16_t)(tmp_word);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA86BU, 0x410U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA86BU, 0x40CU)));
    data_seg = (uint16_t)(mem_rd16(0xA86BU, 0x40EU));
    goto L_15BF;
    acc = (uint16_t)(tmp_word);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA86BU, 0x410U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA86BU, 0x40CU)));
    data_seg = (uint16_t)(mem_rd16(0xA86BU, 0x40EU));
    if (((mem_rd16(data_seg, dst_off)) & (0x100U)) == 0U) goto L_1709;
    acc = (uint16_t)(1U);
    goto L_170B;
L_1709:
    acc = (uint16_t)(0U);
L_170B:
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_1713;
    goto L_161F;
L_1713:
    acc = (uint16_t)(tmp_word);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA86BU, 0x410U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA86BU, 0x40CU)));
    data_seg = (uint16_t)(mem_rd16(0xA86BU, 0x40EU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x1002U));
    goto L_1671;
    acc = (uint16_t)(tmp_word);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA86BU, 0x410U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA86BU, 0x40CU)));
    data_seg = (uint16_t)(mem_rd16(0xA86BU, 0x40EU));
    if (((mem_rd16(data_seg, dst_off)) & (0x100U)) == 0U) goto L_1751;
    acc = (uint16_t)(1U);
    goto L_1753;
L_1751:
    acc = (uint16_t)(0U);
L_1753:
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_175B;
    goto L_161F;
L_175B:
    acc = (uint16_t)(tmp_word);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA86BU, 0x410U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA86BU, 0x40CU)));
    data_seg = (uint16_t)(mem_rd16(0xA86BU, 0x40EU));
    goto L_15BF;
    acc = (uint16_t)(tmp_word);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFFFEU));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA86BU, 0x410U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA86BU, 0x40CU)));
    data_seg = (uint16_t)(mem_rd16(0xA86BU, 0x40EU));
    if (((mem_rd16(data_seg, dst_off)) & (0x1000U)) != 0U) goto L_1796;
    goto L_161F;
L_1796:
    acc = (uint16_t)(tmp_word);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFFFEU));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA86BU, 0x410U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA86BU, 0x40CU)));
    if (((mem_rd16(data_seg, dst_off)) & (0x1000U)) != 0U) goto L_17B2;
    goto L_161F;
L_17B2:
    acc = (uint16_t)(tmp_word);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFFFEU));
L_17B8:
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA86BU, 0x410U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA86BU, 0x40CU)));
L_17C4:
    goto L_15BF;
    acc = (uint16_t)(tmp_word);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFFFEU));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA86BU, 0x410U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA86BU, 0x40CU)));
    data_seg = (uint16_t)(mem_rd16(0xA86BU, 0x40EU));
    if (((mem_rd16(data_seg, dst_off)) & (0x1000U)) != 0U) goto L_17EB;
    goto L_161F;
L_17EB:
    acc = (uint16_t)(tmp_word);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFFFEU));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA86BU, 0x410U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA86BU, 0x40CU)));
    goto L_1671;
    acc = (uint16_t)(tmp_word);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA86BU, 0x410U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA86BU, 0x40CU)));
    data_seg = (uint16_t)(mem_rd16(0xA86BU, 0x40EU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xC00U));
    if ((uint16_t)(acc) != (uint16_t)(0x400U)) goto L_1826;
    goto L_161F;
L_1826:
    acc = (uint16_t)(tmp_word);
    goto L_17B8;
    acc = (uint16_t)(tmp_word);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA86BU, 0x410U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA86BU, 0x40CU)));
    data_seg = (uint16_t)(mem_rd16(0xA86BU, 0x40EU));
    goto L_17C4;
    acc = (uint16_t)(tmp_word);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA86BU, 0x410U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA86BU, 0x40CU)));
    data_seg = (uint16_t)(mem_rd16(0xA86BU, 0x40EU));
    if (((mem_rd16(data_seg, dst_off)) & (0x2000U)) == 0U) goto L_1860;
    acc = (uint16_t)(1U);
    goto L_1862;
L_1860:
    acc = (uint16_t)(0U);
L_1862:
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_186A;
    goto L_1540;
L_186A:
    acc = common_sys_db_update(mode_arg, flags_arg, idx_arg, val_arg);
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_1885;
    goto L_1540;
L_1885:
    acc = (uint16_t)(3U);
    goto L_18A3;
L_188A:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x4EU));
    acc = gpib_sto_improper_internal_enumeration(dst_off, flags_arg, idx_arg, val_arg);
L_18A3:
    (void)cur_val;
    return acc;
}

/**
 * @brief Gpib query handler: Execute subsystem operation (sync)
 * @address A86B:18A9 (phys 0xA9F59, 131 bytes)
 */
uint16_t gpib_qry_handle_operation_sync(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t extra_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    (void)mode_arg;

    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    hi_word = (uint16_t)(stack_seg);
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x8U))));
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2EU);
    acc = trampoline_b1_aae8_0009(acc, acc, cur_val, acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(0x14U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = common_sys_db_query(acc, stack_seg, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    acc = (uint16_t)(0x434U);
    acc = sprintf_a(entry_off, loop_idx, acc, 0xA86BU, tmp_word, state_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    return acc;
}

/**
 * @brief Gpib query handler: Process subsystem entry/record (open)
 * @address A86B:1960 (phys 0xAA010, 68 bytes)
 */
uint16_t gpib_qry_process_entry_open(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x70U));
    acc = common_sys_db_update(dst_off, flags_arg, idx_arg, val_arg);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_1987;
    acc = (uint16_t)(3U);
    goto L_19A0;
L_1987:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x71U));
    acc = gpib_sto_improper_internal_enumeration(dst_off, flags_arg, idx_arg, val_arg);
L_19A0:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    return acc;
}

/**
 * @brief Gpib query handler: Execute extended subsystem routine
 * @address A86B:19A4 (phys 0xAA054, 245 bytes)
 */
uint16_t gpib_qry_exec_routine(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0x16U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(cur_val) == (uint16_t)(0U)) goto L_19F2;
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(9U);
    acc = (uint16_t)(0x16U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(cur_val) == (uint16_t)(0U)) goto L_19ED;
    src_off = (uint16_t)(0x21U);
    goto L_1A3B;
L_19ED:
    src_off = (uint16_t)(0x17U);
    goto L_1A3B;
L_19F2:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(9U);
    acc = (uint16_t)(0x16U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(cur_val) == (uint16_t)(0U)) goto L_1A15;
    src_off = (uint16_t)(0x69U);
    goto L_1A3B;
L_1A15:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xEU);
    acc = (uint16_t)(0x16U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(cur_val) == (uint16_t)(0U)) goto L_1A38;
    src_off = (uint16_t)(0xFDU);
    goto L_1A3B;
L_1A38:
    src_off = (uint16_t)(0x33U);
L_1A3B:
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    hi_word = (uint16_t)(stack_seg);
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(0x15AU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = common_sys_db_query(acc, stack_seg, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x6U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x6U) + 2U));
    tmp_word = (uint16_t)((uint16_t)(tmp_word) + 1U);
    mem_wr8(data_seg, dst_off, (uint8_t)(0x3AU));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = common_sys_db_query(acc, stack_seg, src_off, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x6U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x6U) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = gpib_keyword_lookup(acc, stack_seg, mode_arg, flags_arg);
    (void)state_val;
    return acc;
}

/**
 * @brief Gpib query handler: Execute extended subsystem routine (init)
 * @address A86B:1A99 (phys 0xAA149, 267 bytes)
 */
uint16_t gpib_qry_exec_routine_init(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;

    loop_idx = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xDU);
    acc = (uint16_t)(0x16U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(entry_seg) == (uint16_t)(0U)) goto L_1AC7;
    goto L_1B53;
L_1AC7:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0x16U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(entry_off) == (uint16_t)(0U)) goto L_1B1D;
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(9U);
    acc = (uint16_t)(0x16U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(entry_off) == (uint16_t)(0U)) goto L_1B10;
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x12U);
    goto L_1B46;
L_1B10:
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(4U);
    goto L_1B46;
L_1B1D:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(9U);
    acc = (uint16_t)(0x16U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(entry_off) == (uint16_t)(0U)) goto L_1B53;
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xAU);
L_1B46:
    acc = (uint16_t)(0x16U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
L_1B53:
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    hi_word = (uint16_t)(stack_seg);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(0x10EU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = common_sys_db_query(acc, stack_seg, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    acc = (uint16_t)(0x244U);
    acc = sprintf_a(state_val, cur_val, acc, 0xA86BU, loop_idx);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = gpib_keyword_lookup(acc, stack_seg, mode_arg, flags_arg);
    return acc;
}

/**
 * @brief Gpib query handler: Dispatch operation via switch jump table (close)
 * @address A86B:1BB0 (phys 0xAA260, 137 bytes)
 */
uint16_t gpib_qry_dispatch_state_close(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t stack_sp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    hi_word = (uint16_t)(stack_seg);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(0xA86BU, 0x9D4U));
    data_seg = mem_rd16(0xA86BU, (uint16_t)(0x9D4U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA86BU, 0x9DCU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA86BU, 0x9D8U)));
    data_seg = (uint16_t)(mem_rd16(0xA86BU, 0x9DAU));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x24U)));
    if ((uint16_t)(acc) > (uint16_t)(3U)) goto L_1C06;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        default: break;
    }
    stack_sp = (uint16_t)((uint16_t)(stack_sp) + 1U);
    mem_wr8(data_seg, (uint16_t)(base + dst_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + dst_off))) + (uint8_t)(LO_BYTE(count))));
    src_off = (uint16_t)((uint16_t)(src_off) - 1U);
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off))) + (uint8_t)(LO_BYTE(hi_word))));
    src_off = (uint16_t)(0xE1U);
    goto L_1C06;
    src_off = (uint16_t)(0x12EU);
    goto L_1C06;
    src_off = (uint16_t)(0x8BU);
    goto L_1C06;
    src_off = (uint16_t)(0x166U);
L_1C06:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = common_sys_db_query(acc, stack_seg, src_off, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = gpib_keyword_lookup(acc, stack_seg, mode_arg, flags_arg);
    (void)cur_val;
    return acc;
}

/**
 * @brief Gpib query handler: Execute subsystem operation (flush)
 * @address A86B:1C39 (phys 0xAA2E9, 118 bytes)
 */
uint16_t gpib_qry_handle_operation_flush(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t extra_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    hi_word = (uint16_t)(stack_seg);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    base = (uint16_t)(mem_rd16(0xA86BU, 0x9D4U));
    extra_seg = mem_rd16(0xA86BU, (uint16_t)(0x9D4U + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, base));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA86BU, 0x9DCU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA86BU, 0x9D8U)));
    data_seg = (uint16_t)(mem_rd16(0xA86BU, 0x9DAU));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    loop_idx = (uint16_t)(acc);
    src_off = (uint16_t)(0x152U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = common_sys_db_query(acc, stack_seg, src_off, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
    acc = (uint16_t)(loop_idx);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x31U));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    dst_off = (uint16_t)(state_val);
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = gpib_keyword_lookup(acc, stack_seg, mode_arg, flags_arg);
    (void)cur_val;
    return acc;
}

/**
 * @brief Gpib query handler: Compute 80287 floating-point parameter value (reset)
 * @address A86B:1CAF (phys 0xAA35F, 124 bytes)
 */
uint16_t gpib_qry_calc_fpu_value_reset(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    hi_word = (uint16_t)(stack_seg);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(0xA86BU, 0x9D4U));
    data_seg = mem_rd16(0xA86BU, (uint16_t)(0x9D4U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA86BU, 0x9DCU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xA86BU, 0x9D8U)));
    data_seg = (uint16_t)(mem_rd16(0xA86BU, 0x9DAU));
    fpu_wait();
    fpu_push(fpu_rd_f32(data_seg, (uint16_t)(dst_off + 0x5EU)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x34U), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x34U)));
    acc = fpu_push_double();
    acc = common_rom_eeb5_0512_fn();
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x34U), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x34U)));
    acc = fpu_push_double();
    acc = (uint16_t)(0xA68U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = sprintf_a(acc, stack_seg, acc, 0xA86BU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = gpib_keyword_lookup(acc, stack_seg, mode_arg, flags_arg);
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Gpib query handler: Process subsystem entry/record (close)
 * @address A86B:1D2B (phys 0xAA3DB, 77 bytes)
 */
uint16_t gpib_qry_process_entry_close(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    hi_word = (uint16_t)(stack_seg);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(0xA86BU, 0x9DEU));
    data_seg = mem_rd16(0xA86BU, (uint16_t)(0x9DEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_1D4E;
    src_off = (uint16_t)(0U);
    goto L_1D51;
L_1D4E:
    src_off = (uint16_t)(1U);
L_1D51:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = gpib_sto_process_entry_config(acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = gpib_keyword_lookup(acc, stack_seg, mode_arg, flags_arg);
    (void)src_off;
    (void)cur_val;
    return acc;
}

/**
 * @brief Gpib query handler: Execute subsystem operation (clear)
 * @address A86B:1D78 (phys 0xAA428, 106 bytes)
 */
uint16_t gpib_qry_handle_operation_clear(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;

    src_off = (uint16_t)(0U);
L_1D7F:
    dst_off = (uint16_t)(src_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xA86BU, (uint16_t)(dst_off + 0xA48U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) goto L_1DC0;
    base = (uint16_t)(src_off);
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xA86BU, (uint16_t)(base + 0xA4AU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(acc));
    acc = common_sys_db_update(dst_off, flags_arg, idx_arg, val_arg);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_1DBD;
    acc = (uint16_t)(3U);
    goto L_1DDE;
L_1DBD:
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_1D7F;
L_1DC0:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x10DU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(2U));
    acc = gpib_sto_improper_internal_enumeration(dst_off, flags_arg, idx_arg, val_arg);
L_1DDE:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    return acc;
}

/**
 * @brief Gpib query handler: Execute subsystem operation (drain)
 * @address A86B:1DE2 (phys 0xAA492, 106 bytes)
 */
uint16_t gpib_qry_handle_operation_drain(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;

    src_off = (uint16_t)(0U);
L_1DE9:
    dst_off = (uint16_t)(src_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xA86BU, (uint16_t)(dst_off + 0xA58U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) goto L_1E2A;
    base = (uint16_t)(src_off);
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xA86BU, (uint16_t)(base + 0xA5AU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(acc));
    acc = common_sys_db_update(dst_off, flags_arg, idx_arg, val_arg);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_1E27;
    acc = (uint16_t)(3U);
    goto L_1E48;
L_1E27:
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_1DE9;
L_1E2A:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x10FU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(2U));
    acc = gpib_sto_improper_internal_enumeration(dst_off, flags_arg, idx_arg, val_arg);
L_1E48:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    return acc;
}

/**
 * @brief Gpib query handler: Process subsystem entry/record (start)
 * @address A86B:1E4C (phys 0xAA4FC, 78 bytes)
 */
uint16_t gpib_qry_process_entry_start(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x9EU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(1U));
    acc = common_sys_db_update(dst_off, flags_arg, idx_arg, val_arg);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_1E78;
    acc = (uint16_t)(3U);
    goto L_1E96;
L_1E78:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x9FU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(0U));
    acc = gpib_sto_improper_internal_enumeration(dst_off, flags_arg, idx_arg, val_arg);
L_1E96:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    return acc;
}

/**
 * @brief Gpib query handler: Process subsystem entry/record (stop)
 * @address A86B:1E9A (phys 0xAA54A, 78 bytes)
 */
uint16_t gpib_qry_process_entry_stop(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xA0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(1U));
    acc = common_sys_db_update(dst_off, flags_arg, idx_arg, val_arg);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_1EC6;
    acc = (uint16_t)(3U);
    goto L_1EE4;
L_1EC6:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xA1U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(0U));
    acc = gpib_sto_improper_internal_enumeration(dst_off, flags_arg, idx_arg, val_arg);
L_1EE4:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    return acc;
}

/**
 * @brief Gpib query handler: Execute subsystem operation (read)
 * @address A86B:1EE8 (phys 0xAA598, 109 bytes)
 */
uint16_t gpib_qry_handle_operation_read(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t extra_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;

    src_off = (uint16_t)(0U);
L_1EEF:
    dst_off = (uint16_t)(src_off);
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xA86BU, (uint16_t)(dst_off + 0x9F2U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) goto L_1F38;
    if ((uint16_t)(acc) == (uint16_t)(0x110U)) goto L_1F0D;
    if ((uint16_t)(acc) != (uint16_t)(0x111U)) goto L_1F1B;
L_1F0D:
    base = (uint16_t)(mem_rd16(0xA86BU, 0x9D4U));
    extra_seg = mem_rd16(0xA86BU, (uint16_t)(0x9D4U + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, base));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(acc));
L_1F1B:
    acc = common_sys_db_update(mode_arg, flags_arg, idx_arg, val_arg);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_1EEF;
    acc = (uint16_t)(3U);
    goto L_1F51;
L_1F38:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x85U));
    acc = gpib_sto_improper_internal_enumeration(dst_off, flags_arg, idx_arg, val_arg);
L_1F51:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    return acc;
}

/**
 * @brief Gpib query handler: Execute subsystem operation (write)
 * @address A86B:1F55 (phys 0xAA605, 106 bytes)
 */
uint16_t gpib_qry_handle_operation_write(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;

    src_off = (uint16_t)(0U);
L_1F5C:
    dst_off = (uint16_t)(src_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xA86BU, (uint16_t)(dst_off + 0xA00U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) goto L_1F9D;
    base = (uint16_t)(src_off);
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xA86BU, (uint16_t)(base + 0xA02U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(acc));
    acc = common_sys_db_update(dst_off, flags_arg, idx_arg, val_arg);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_1F9A;
    acc = (uint16_t)(3U);
    goto L_1FBB;
L_1F9A:
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_1F5C;
L_1F9D:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x10DU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(0U));
    acc = gpib_sto_improper_internal_enumeration(dst_off, flags_arg, idx_arg, val_arg);
L_1FBB:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    return acc;
}

/**
 * @brief Gpib query handler: Execute subsystem operation (load)
 * @address A86B:1FBF (phys 0xAA66F, 106 bytes)
 */
uint16_t gpib_qry_handle_operation_load(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;

    src_off = (uint16_t)(0U);
L_1FC6:
    dst_off = (uint16_t)(src_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xA86BU, (uint16_t)(dst_off + 0xA24U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) goto L_2007;
    base = (uint16_t)(src_off);
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xA86BU, (uint16_t)(base + 0xA26U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(acc));
    acc = common_sys_db_update(dst_off, flags_arg, idx_arg, val_arg);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_2004;
    acc = (uint16_t)(3U);
    goto L_2025;
L_2004:
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_1FC6;
L_2007:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x10FU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(0U));
    acc = gpib_sto_improper_internal_enumeration(dst_off, flags_arg, idx_arg, val_arg);
L_2025:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    return acc;
}

/**
 * @brief Gpib query handler: Compute 80287 floating-point parameter value (setup)
 * @address A86B:2029 (phys 0xAA6D9, 89 bytes)
 */
uint16_t gpib_qry_calc_fpu_value_setup(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    (void)mode_arg;

    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(0U);
    acc = common_nvram_read_word(acc, acc, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)), acc, stack_seg, acc, stack_seg);
    fpu_wait();
    fpu_push(fpu_rd_f32(stack_seg, (uint16_t)(frame_bp - 0x2CU)));
    acc = fpu_push_double();
    acc = (uint16_t)(0xA6CU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_a(acc, stack_seg, acc, 0xA86BU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    return acc;
}

/**
 * @brief Gpib query handler: Compute 80287 floating-point parameter value (config)
 * @address A86B:2082 (phys 0xAA732, 94 bytes)
 */
uint16_t gpib_qry_calc_fpu_value_config(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    (void)mode_arg;

    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_nvram_read_word(acc, acc, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)), acc, stack_seg, acc, stack_seg);
    fpu_wait();
    fpu_push(fpu_rd_f32(stack_seg, (uint16_t)(frame_bp - 0x2CU)));
    acc = fpu_push_double();
    acc = (uint16_t)(0xA70U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_a(acc, stack_seg, acc, 0xA86BU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    return acc;
}

/**
 * @brief Gpib query handler: Compute 80287 floating-point parameter value (open)
 * @address A86B:20E0 (phys 0xAA790, 92 bytes)
 */
uint16_t gpib_qry_calc_fpu_value_open(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    (void)mode_arg;

    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_nvram_read_word(acc, acc, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)), acc, stack_seg, acc, stack_seg);
    fpu_wait();
    fpu_push(fpu_rd_f32(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    acc = fpu_push_double();
    acc = (uint16_t)(0xA74U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = sprintf_a(acc, stack_seg, acc, 0xA86BU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    return acc;
}

/**
 * @brief Gpib query handler: Compute 80287 floating-point parameter value (close)
 * @address A86B:213C (phys 0xAA7EC, 92 bytes)
 */
uint16_t gpib_qry_calc_fpu_value_close(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    (void)mode_arg;

    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_nvram_read_word(acc, acc, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)), acc, stack_seg, acc, stack_seg);
    fpu_wait();
    fpu_push(fpu_rd_f32(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    acc = fpu_push_double();
    acc = (uint16_t)(0xA78U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = sprintf_a(acc, stack_seg, acc, 0xA86BU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    return acc;
}

/**
 * @brief Gpib query handler: Dispatch operation via switch jump table (start)
 * @address A86B:2198 (phys 0xAA848, 209 bytes)
 */
uint16_t gpib_qry_dispatch_state_start(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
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
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0x92U)) goto L_21AF;
    if ((uint16_t)(acc) != (uint16_t)(0x94U)) goto L_21B6;
L_21AF:
    loop_idx = (uint16_t)(0U);
    goto L_21BB;
L_21B6:
    loop_idx = (uint16_t)(1U);
L_21BB:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0x94U)) goto L_21CA;
    if ((uint16_t)(acc) != (uint16_t)(0x95U)) goto L_21D1;
L_21CA:
    cur_val = (uint16_t)(1U);
    goto L_21D6;
L_21D1:
    cur_val = (uint16_t)(0U);
L_21D6:
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    hi_word = (uint16_t)(stack_seg);
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(0U);
    acc = common_nvram_read_word(loop_idx, cur_val, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)), acc, stack_seg, acc, stack_seg);
    entry_off = (uint16_t)(acc);
    base = (uint16_t)(0x666U);
    count = (uint16_t)(3U);
L_220B:
    base = (uint16_t)((uint16_t)(base) + 1U);
    base = (uint16_t)((uint16_t)(base) + 1U);
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_220B;
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(0xA86BU, base))) return acc;
    (void)state_val;
    (void)tmp_word;
    (void)entry_off;
    return indirect_call_near(0xA86BU, mem_rd16(0xA86BU, (uint16_t)(base + 0x6U)));
    mem_wr8(data_seg, (uint16_t)(base + src_off - 0x7FFFU), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off - 0x7FFFU))) + (uint8_t)(LO_BYTE(acc))));
    (void)state_val;
    (void)tmp_word;
    (void)entry_off;
    return acc;
}

/**
 * @brief Gpib query handler: Compute 80287 floating-point parameter value (start)
 * @address A86B:2269 (phys 0xAA919, 95 bytes)
 */
uint16_t gpib_qry_calc_fpu_value_start(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    (void)mode_arg;

    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(2U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_nvram_read_word(acc, acc, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)), acc, stack_seg, acc, stack_seg);
    fpu_wait();
    fpu_push(fpu_rd_f32(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    acc = fpu_push_double();
    acc = (uint16_t)(0xA7CU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = sprintf_a(acc, stack_seg, acc, 0xA86BU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    return acc;
}

/**
 * @brief Gpib query handler: Compute 80287 floating-point parameter value (stop)
 * @address A86B:22C8 (phys 0xAA978, 92 bytes)
 */
uint16_t gpib_qry_calc_fpu_value_stop(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    (void)mode_arg;

    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_nvram_read_word(acc, acc, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)), acc, stack_seg, acc, stack_seg);
    fpu_wait();
    fpu_push(fpu_rd_f32(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    acc = fpu_push_double();
    acc = (uint16_t)(0xA80U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = sprintf_a(acc, stack_seg, acc, 0xA86BU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    return acc;
}

/**
 * @brief Gpib query handler: Compute 80287 floating-point parameter value (update)
 * @address A86B:2324 (phys 0xAA9D4, 93 bytes)
 */
uint16_t gpib_qry_calc_fpu_value_update(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    (void)mode_arg;

    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(2U);
    acc = (uint16_t)(1U);
    acc = common_nvram_read_word(acc, acc, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)), acc, stack_seg, acc, stack_seg);
    fpu_wait();
    fpu_push(fpu_rd_f32(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    acc = fpu_push_double();
    acc = (uint16_t)(0xA84U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = sprintf_a(acc, stack_seg, acc, 0xA86BU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    return acc;
}

/**
 * @brief Gpib query handler: Compute 80287 floating-point parameter value (refresh)
 * @address A86B:2381 (phys 0xAAA31, 95 bytes)
 */
uint16_t gpib_qry_calc_fpu_value_refresh(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    (void)mode_arg;

    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_nvram_read_word(acc, acc, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)), acc, stack_seg, acc, stack_seg);
    fpu_wait();
    fpu_push(fpu_rd_f32(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    acc = fpu_push_double();
    acc = (uint16_t)(0xA88U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = sprintf_a(acc, stack_seg, acc, 0xA86BU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    return acc;
}

/**
 * @brief Gpib query handler: Compute 80287 floating-point parameter value (apply)
 * @address A86B:23E0 (phys 0xAAA90, 184 bytes)
 */
uint16_t gpib_qry_calc_fpu_value_apply(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    (void)mode_arg;

    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x29U);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = gpib_chan_dispatch_state_init(state_val);
    if ((uint16_t)(acc) != (uint16_t)(0x112U)) goto L_245A;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(0x10CU)) goto L_2421;
    tmp_word = (uint16_t)(0U);
    goto L_2426;
L_2421:
    tmp_word = (uint16_t)(1U);
L_2426:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(4U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(1U);
    acc = common_nvram_read_word(tmp_word, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)), acc, acc, stack_seg, acc, stack_seg);
    fpu_wait();
    fpu_push(fpu_rd_f32(stack_seg, (uint16_t)(frame_bp - 0x30U)));
    fpu_wait();
    acc = fpu_cmp(fpu_top(), fpu_rd_f64(0xA86BU, 0x9EAU));
    (void)fpu_pop();
    acc = fpu_status_to_flags();
    if (acc != 0U) goto L_2464;
L_245A:
    fpu_wait();
    fpu_push(fpu_rd_f64(0xA86BU, 0x9E2U));
    fpu_wait();
    fpu_wr_f32(stack_seg, (uint16_t)(frame_bp - 0x30U), fpu_pop());
L_2464:
    fpu_wait();
    fpu_push(fpu_rd_f32(stack_seg, (uint16_t)(frame_bp - 0x30U)));
    acc = fpu_push_double();
    acc = (uint16_t)(0xA8CU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_a(acc, stack_seg, acc, 0xA86BU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    return acc;
}

/**
 * @brief Gpib query handler: Dispatch operation via switch jump table (stop)
 * @address A86B:2498 (phys 0xAAB48, 236 bytes)
 */
uint16_t gpib_qry_dispatch_state_stop(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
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

    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    hi_word = (uint16_t)(stack_seg);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x29U);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = gpib_chan_dispatch_state_init(loop_idx);
    if ((uint16_t)(acc) == (uint16_t)(0x112U)) goto L_24DA;
    entry_seg = (uint16_t)(0x6CU);
    (void)cur_val;
    (void)state_val;
    (void)entry_seg;
    (void)saved_val;
    return rom_far_call(0xA86BU, 0x254FU);
L_24DA:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(0x10DU)) goto L_24EB;
    entry_off = (uint16_t)(0U);
    goto L_24F0;
L_24EB:
    entry_off = (uint16_t)(1U);
L_24F0:
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = (uint16_t)(4U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(1U);
    acc = common_nvram_read_word(entry_off, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)), acc, acc, stack_seg, acc, stack_seg);
    saved_val = (uint16_t)(acc);
    base = (uint16_t)(0x977U);
    count = (uint16_t)(3U);
L_251C:
    base = (uint16_t)((uint16_t)(base) + 1U);
    base = (uint16_t)((uint16_t)(base) + 1U);
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_251C;
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(0xA86BU, base))) return acc;
    (void)cur_val;
    (void)state_val;
    (void)entry_seg;
    (void)saved_val;
    return indirect_call_near(0xA86BU, mem_rd16(0xA86BU, (uint16_t)(base + 0x6U)));
    mem_wr8(data_seg, (uint16_t)(base + src_off - 0x7FFFU), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off - 0x7FFFU))) + (uint8_t)(LO_BYTE(acc))));
    (void)cur_val;
    (void)state_val;
    (void)entry_seg;
    (void)saved_val;
    return acc;
}

/**
 * @brief Gpib query handler: Copy/measure string field (reset)
 * @address A86B:2640 (phys 0xAACF0, 717 bytes)
 */
uint16_t gpib_qry_copy_text_field_reset(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t extra_seg = 0xA86BU;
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

    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    hi_word = (uint16_t)(stack_seg);
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    acc = (uint16_t)(0x12U);
    acc = (uint16_t)(0x2DAU);
    acc = common_rom_f98b_0077_fn(mem_rd16(0xA86BU, 0x2CEU), mem_rd16(0xA86BU, 0x2D0U), acc, 0xA86BU, acc);
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_26A8;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(0x22U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = common_sys_db_query(acc, stack_seg, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
L_268E:
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = gpib_keyword_lookup(acc, stack_seg, mode_arg, flags_arg);
    goto L_2907;
L_26A8:
    acc = (uint16_t)(mem_rd16(0xA86BU, 0x2CEU));
    hi_word = (uint16_t)(mem_rd16(0xA86BU, 0x2D0U));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xCU));
    active_id = (uint16_t)(acc);
    retry_cnt = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xB4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xB4U) + 2U));
    active_id = (uint16_t)((uint16_t)(active_id) + 1U);
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x46U)) goto L_26D5;
    entry_seg = (uint16_t)(0U);
    src_off = (uint16_t)(0x74U);
    goto L_26DE;
L_26D5:
    entry_seg = (uint16_t)(1U);
    src_off = (uint16_t)(0xE5U);
L_26DE:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = common_sys_db_query(acc, stack_seg, src_off, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + 1U);
    mem_wr8(data_seg, dst_off, (uint8_t)(0x3AU));
    dst_off = (uint16_t)(loop_idx);
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + 1U);
    mem_wr8(data_seg, dst_off, (uint8_t)(0x22U));
L_2704:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xB4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xB4U) + 2U));
    active_id = (uint16_t)((uint16_t)(active_id) + 1U);
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x3AU)) goto L_2704;
    if ((uint16_t)(entry_seg) == (uint16_t)(0U)) goto L_2772;
    dst_off = (uint16_t)(active_id);
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0U)) goto L_2730;
    dst_off = (uint16_t)(mem_rd16(0xA86BU, 0x2D2U));
    data_seg = mem_rd16(0xA86BU, (uint16_t)(0x2D2U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x808U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x80AU)));
    goto L_2738;
L_2730:
    acc = (uint16_t)(active_id);
    hi_word = (uint16_t)(retry_cnt);
L_2738:
    match_flag = (uint16_t)(acc);
    work_word = (uint16_t)(hi_word);
    acc = str_copy(loop_idx, tmp_word, acc, hi_word);
    acc = str_len(match_flag, work_word);
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + 1U);
    mem_wr8(data_seg, dst_off, (uint8_t)(0x22U));
    dst_off = (uint16_t)(loop_idx);
    goto L_268E;
L_2772:
    acc = str_copy(loop_idx, tmp_word, active_id, retry_cnt);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = str_len(acc, stack_seg);
    saved_val = (uint16_t)(acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = common_rom_ec39_0000_fn(saved_val, acc, stack_seg, acc, mode_arg, flags_arg);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_27BE;
L_27B8:
    acc = (uint16_t)(3U);
    goto L_2907;
L_27BE:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = memcpy_bytes(state_val, cur_val, acc, stack_seg, saved_val);
    acc = common_rom_ec3e_0000_fn(mode_arg, flags_arg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    hi_word = (uint16_t)(stack_seg);
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    acc = (uint16_t)(mem_rd16(0xA86BU, 0x2D6U));
    hi_word = (uint16_t)(mem_rd16(0xA86BU, 0x2D8U));
    active_id = (uint16_t)(acc);
    retry_cnt = (uint16_t)(hi_word);
    saved_val = (uint16_t)(0U);
L_2808:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xB4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xB4U) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0U)) goto L_2814;
    goto L_28AD;
L_2814:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + 1U);
    mem_wr8(data_seg, dst_off, (uint8_t)(0x2CU));
    saved_val = (uint16_t)((uint16_t)(saved_val) + 1U);
    acc = (uint16_t)(5U);
    acc = memcpy_bytes(loop_idx, tmp_word, active_id, retry_cnt, acc);
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + (uint16_t)(5U));
    active_id = (uint16_t)((uint16_t)(active_id) + (uint16_t)(5U));
    saved_val = (uint16_t)((uint16_t)(saved_val) + (uint16_t)(5U));
    if ((int16_t)(saved_val) <= (int16_t)(0x8CU)) goto L_2808;
    acc = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = common_rom_ec39_0000_fn(saved_val, acc, stack_seg, acc, mode_arg, flags_arg);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_2872;
    goto L_27B8;
L_2872:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = memcpy_bytes(state_val, cur_val, acc, stack_seg, saved_val);
    acc = common_rom_ec3e_0000_fn(mode_arg, flags_arg);
    saved_val = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    hi_word = (uint16_t)(stack_seg);
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    goto L_2808;
L_28AD:
    if ((int16_t)(saved_val) <= (int16_t)(0U)) goto L_28FB;
    acc = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = common_rom_ec39_0000_fn(saved_val, acc, stack_seg, acc, mode_arg, flags_arg);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_28D5;
    goto L_27B8;
L_28D5:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = memcpy_bytes(state_val, cur_val, acc, stack_seg, saved_val);
    acc = common_rom_ec3e_0000_fn(mode_arg, flags_arg);
L_28FB:
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x16U)));
    data_seg = mem_rd16(extra_seg, (uint16_t)((uint16_t)(base + 0x16U) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x22U));
    acc = (uint16_t)(0U);
L_2907:
    return acc;
}

/**
 * @brief Gpib query handler: Execute subsystem operation (store)
 * @address A86B:2930 (phys 0xAAFE0, 97 bytes)
 */
uint16_t gpib_qry_handle_operation_store(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x1FU));
    acc = common_sys_db_update(dst_off, flags_arg, idx_arg, val_arg);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_2957;
L_2952:
    acc = (uint16_t)(3U);
    goto L_298D;
L_2957:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x1DU));
    acc = common_sys_db_update(dst_off, flags_arg, idx_arg, val_arg);
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_2952;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x1EU));
    acc = gpib_sto_improper_internal_enumeration(dst_off, flags_arg, idx_arg, val_arg);
L_298D:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    return acc;
}

/**
 * @brief Gpib query handler: Execute subsystem operation (fetch)
 * @address A86B:2991 (phys 0xAB041, 108 bytes)
 */
uint16_t gpib_qry_handle_operation_fetch(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xA86BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    hi_word = (uint16_t)(stack_seg);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(loop_idx) != (uint16_t)(1U)) goto L_29C7;
    src_off = (uint16_t)(0x127U);
    goto L_29CA;
L_29C7:
    src_off = (uint16_t)(0x63U);
L_29CA:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = common_sys_db_query(acc, stack_seg, src_off, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = gpib_keyword_lookup(acc, stack_seg, mode_arg, flags_arg);
    (void)cur_val;
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Process subsystem entry/record
 * @address AB0B:0000 (phys 0xAB0B0, 60 bytes)
 */
uint16_t gpib_sto_process_entry(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAB0BU;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    dst_off = (uint16_t)(mem_rd16(0xAB0BU, 0x262U));
    data_seg = mem_rd16(0xAB0BU, (uint16_t)(0x262U + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    acc = (uint16_t)(0x28CU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_a(acc, stack_seg, acc, 0xAB0BU, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, mode_arg, flags_arg);
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Execute extended subsystem routine
 * @address AB0B:003C (phys 0xAB0EC, 308 bytes)
 */
uint16_t gpib_sto_exec_routine(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAB0BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;

    acc = vrtx_lock();
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U))) == (uint16_t)(0U)) goto L_0055;
    goto L_011E;
L_0055:
    acc = common_rom_f576_023b_fn();
    dst_off = (uint16_t)(mem_rd16(0xAB0BU, 0x266U));
    data_seg = mem_rd16(0xAB0BU, (uint16_t)(0x266U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_00A0;
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = memcpy_ds(acc, stack_seg, mem_rd16(0xAB0BU, 0x26AU), mem_rd16(0xAB0BU, 0x26CU), acc);
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)(0x282U);
L_0096:
    acc = memcpy_ds(mem_rd16(0xAB0BU, 0x26AU), mem_rd16(0xAB0BU, 0x26CU), acc, 0xAB0BU, acc);
    goto L_0117;
L_00A0:
    dst_off = (uint16_t)(mem_rd16(0xAB0BU, 0x26EU));
    data_seg = mem_rd16(0xAB0BU, (uint16_t)(0x26EU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(0x190U)) goto L_00BD;
    acc = (uint16_t)(0xAU);
L_00B6:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    goto L_0096;
L_00BD:
    dst_off = (uint16_t)(mem_rd16(0xAB0BU, 0x272U));
    data_seg = mem_rd16(0xAB0BU, (uint16_t)(0x272U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_00D2;
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)(0x282U);
    goto L_00B6;
L_00D2:
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = memcpy_ds(acc, stack_seg, mem_rd16(0xAB0BU, 0x26EU), mem_rd16(0xAB0BU, 0x270U), acc);
    acc = common_rom_e2ac_00a2_fn(acc, 0xAB0BU, acc, acc, stack_seg, dst_off, mem_rd16(0xAB0BU, 0x270U), acc);
    dst_off = (uint16_t)(mem_rd16(0xAB0BU, 0x276U));
    data_seg = mem_rd16(0xAB0BU, (uint16_t)(0x276U + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    acc = (uint16_t)(0x410AU);
    outb(acc, (uint8_t)(acc));
    if ((uint16_t)(cur_val) != (uint16_t)(0x193U)) goto L_0117;
    dst_off = (uint16_t)(mem_rd16(0xAB0BU, 0x27AU));
    data_seg = mem_rd16(0xAB0BU, (uint16_t)(0x27AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
L_0117:
    acc = common_rom_f576_01dc_fn();
    goto L_014E;
L_011E:
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = memcpy_ds(acc, stack_seg, mem_rd16(0xAB0BU, 0x27EU), mem_rd16(0xAB0BU, 0x280U), acc);
    if ((uint16_t)(cur_val) != (uint16_t)(0x193U)) goto L_0149;
    dst_off = (uint16_t)(mem_rd16(0xAB0BU, 0x27AU));
    data_seg = mem_rd16(0xAB0BU, (uint16_t)(0x27AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
L_0149:
    acc = common_rom_e2ac_0000_fn();
L_014E:
    acc = vrtx_unlock();
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_format_fps_storage(acc, stack_seg, mode_arg, flags_arg);
    src_off = (uint16_t)(acc);
    acc = (uint16_t)(src_off);
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Process subsystem entry/record (init)
 * @address AB0B:0370 (phys 0xAB420, 61 bytes)
 */
uint16_t gpib_sto_process_entry_init(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAB0BU;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    dst_off = (uint16_t)(mem_rd16(0xAB0BU, 0x31AU));
    data_seg = mem_rd16(0xAB0BU, (uint16_t)(0x31AU + 2U));
    acc = (uint16_t)(0x324U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_a(acc, stack_seg, acc, 0xAB0BU, mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, mode_arg, flags_arg);
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Format display/output text string
 * @address AB0B:03AD (phys 0xAB45D, 249 bytes)
 */
uint16_t gpib_sto_format_label_text(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAB0BU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    hi_word = (uint16_t)(stack_seg);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = vrtx_lock();
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x16U);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(entry_off) != (uint16_t)(0U)) goto L_0407;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(0x66U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = common_sys_db_query(acc, stack_seg, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    goto L_0487;
L_0407:
    loop_idx = (uint16_t)(0U);
    src_off = (uint16_t)(1U);
L_0410:
    if ((int16_t)(src_off) > (int16_t)(0xAU)) goto L_0487;
    acc = (uint16_t)(src_off);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xAB0BU, 0x322U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xAB0BU, 0x31EU)));
    data_seg = (uint16_t)(mem_rd16(0xAB0BU, 0x320U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U))));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0484;
    acc = (uint16_t)(loop_idx);
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + 1U);
    if ((int16_t)(acc) <= (int16_t)(0U)) goto L_0445;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
    mem_wr8(data_seg, dst_off, (uint8_t)(0x2CU));
L_0445:
    acc = (uint16_t)(src_off);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xAB0BU, 0x322U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xAB0BU, 0x31EU)));
    data_seg = (uint16_t)(mem_rd16(0xAB0BU, 0x320U));
    acc = (uint16_t)(src_off);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xAB0BU, 0x322U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xAB0BU, 0x31EU)));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    acc = (uint16_t)(0x328U);
    acc = sprintf_len(state_val, cur_val, acc, 0xAB0BU, src_off, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    state_val = (uint16_t)((uint16_t)(state_val) + (uint16_t)(acc));
L_0484:
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_0410;
L_0487:
    acc = vrtx_unlock();
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = gpib_keyword_lookup(acc, stack_seg, mode_arg, flags_arg);
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Format display/output text string (init)
 * @address AB0B:04A6 (phys 0xAB556, 483 bytes)
 */
uint16_t gpib_sto_format_label_text_init(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAB0BU;
    uint16_t extra_seg = 0xAB0BU;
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

    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(6U);
    acc = (uint16_t)(9U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(work_word) != (uint16_t)(0U)) goto L_050F;
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    hi_word = (uint16_t)(stack_seg);
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(0x66U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = common_sys_db_query(acc, stack_seg, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = gpib_keyword_lookup(acc, stack_seg, mode_arg, flags_arg);
    goto L_0683;
L_050F:
    src_off = (uint16_t)(0U);
    saved_val = (uint16_t)(0U);
    entry_seg = (uint16_t)(1U);
    match_flag = (uint16_t)(1U);
L_0523:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&match_flag);
    acc = (uint16_t)(0xDU);
    acc = (uint16_t)(4U);
    acc = common_rom_eeb5_00ef_fn(acc, acc, acc, stack_seg, acc, stack_seg);
    entry_seg = (uint16_t)(acc);
    if ((int16_t)(acc) >= (int16_t)(0U)) goto L_054A;
    goto L_060B;
L_054A:
    if ((int16_t)(src_off) <= (int16_t)(0U)) goto L_0555;
    acc = (uint16_t)(0x334U);
    goto L_0559;
L_0555:
    acc = (uint16_t)(0x33BU);
L_0559:
    acc = (uint16_t)(frame_bp);
    hi_word = (uint16_t)(stack_seg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(saved_val));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0xA8U));
    acc = sprintf_len(acc, hi_word, acc, 0xAB0BU, 0xAB0BU);
    saved_val = (uint16_t)((uint16_t)(saved_val) + (uint16_t)(acc));
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    entry_seg = (uint16_t)((uint16_t)(entry_seg) + 1U);
    if ((int16_t)(saved_val) <= (int16_t)(0x8CU)) goto L_0523;
    saved_val = (uint16_t)((uint16_t)(saved_val) - 1U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = common_rom_ec39_0000_fn(saved_val, acc, stack_seg, acc, mode_arg, flags_arg);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_05A8;
L_05A2:
    acc = (uint16_t)(3U);
    goto L_0683;
L_05A8:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = memcpy_bytes(state_val, cur_val, acc, stack_seg, saved_val);
    acc = common_rom_ec3e_0000_fn(mode_arg, flags_arg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x18U)));
    active_id = (uint16_t)(acc);
    retry_cnt = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xB4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xB4U) + 2U));
    base = (uint16_t)(frame_bp);
    extra_seg = (uint16_t)(stack_seg);
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(saved_val));
    SET_LO(acc, mem_rd8(extra_seg, (uint16_t)(base - 0xA8U)));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    dst_off = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(stack_seg);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(saved_val));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off - 0xA8U)));
    SET_LO(entry_off, LO_BYTE(acc));
    saved_val = (uint16_t)(1U);
    goto L_0523;
L_060B:
    if ((int16_t)(saved_val) <= (int16_t)(1U)) goto L_0681;
    saved_val = (uint16_t)((uint16_t)(saved_val) - 1U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = common_rom_ec39_0000_fn(saved_val, acc, stack_seg, acc, mode_arg, flags_arg);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0637;
    goto L_05A2;
L_0637:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = memcpy_bytes(state_val, cur_val, acc, stack_seg, saved_val);
    acc = common_rom_ec3e_0000_fn(mode_arg, flags_arg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x18U)));
    active_id = (uint16_t)(acc);
    retry_cnt = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xB4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xB4U) + 2U));
    base = (uint16_t)(frame_bp);
    extra_seg = (uint16_t)(stack_seg);
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(saved_val));
    SET_LO(acc, mem_rd8(extra_seg, (uint16_t)(base - 0xA8U)));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
L_0681:
    acc = (uint16_t)(0U);
L_0683:
    (void)tmp_word;
    (void)retry_cnt;
    (void)active_id;
    return acc;
}

/**
 * @brief Gpib waveform/storage query: handle 'IMPROPER_INTERNAL_ENUMERATION'
 * @address AB77:0000 (phys 0xAB770, 1152 bytes)
 * @strings "%ld", "%.1f", "IMPROPER_INTERNAL_ENUMERATION"
 */
uint16_t gpib_sto_improper_internal_enumeration(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAB77U;
    uint16_t extra_seg = 0xAB77U;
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

    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    hi_word = (uint16_t)(stack_seg);
    match_flag = (uint16_t)(acc);
    work_word = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xAB77U, 0x484U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0xAB77U, 0x480U)));
    hi_word = (uint16_t)(mem_rd16(0xAB77U, 0x482U));
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    loop_idx = (uint16_t)(acc);
    if ((int16_t)(loop_idx) < (int16_t)(0U)) goto L_00B4;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U))) != (uint16_t)(0U)) goto L_005F;
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xAB77U, 0x484U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xAB77U, 0x486U)));
    data_seg = (uint16_t)(mem_rd16(0xAB77U, 0x488U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    goto L_0076;
L_005F:
    acc = (uint16_t)(loop_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xAB77U, 0x484U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xAB77U, 0x486U)));
    data_seg = (uint16_t)(mem_rd16(0xAB77U, 0x488U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
L_0076:
    src_off = (uint16_t)(acc);
    acc = (uint16_t)(loop_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xAB77U, 0x484U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xAB77U, 0x486U)));
    data_seg = (uint16_t)(mem_rd16(0xAB77U, 0x488U));
    acc = memcpy_bytes(match_flag, work_word, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)), src_off);
    acc = (uint16_t)(src_off);
    match_flag = (uint16_t)((uint16_t)(match_flag) + (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xB4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xB4U) + 2U));
    match_flag = (uint16_t)((uint16_t)(match_flag) + 1U);
    mem_wr8(data_seg, dst_off, (uint8_t)(0x3AU));
L_00B4:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    if ((int16_t)(acc) > (int16_t)(0xFFFFU)) goto L_00C2;
    goto L_0154;
L_00C2:
    if ((int16_t)(loop_idx) < (int16_t)(0U)) goto L_0127;
    base = (uint16_t)(frame_bp);
    count = (uint16_t)(stack_seg);
    base = (uint16_t)((uint16_t)(base) - (uint16_t)(0xB0U));
    acc = (uint16_t)(match_flag);
    hi_word = (uint16_t)(work_word);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(base));
    src_off = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U))) == (uint16_t)(0U)) goto L_00E8;
    goto L_0459;
L_00E8:
    acc = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = comm_read_with_abort(src_off, acc, stack_seg, acc, dst_off, val_arg);
    goto L_046D;
L_00FD:
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = memcpy_bytes(state_val, cur_val, acc, stack_seg, src_off);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U))) != (uint16_t)(0U)) goto L_0122;
    acc = common_rom_f576_01dc_fn();
    goto L_0127;
L_0122:
    acc = common_rom_f487_01b7_fn();
L_0127:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    base = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(mem_rd16(0xAB77U, 0x48AU)));
    extra_seg = (uint16_t)(mem_rd16(0xAB77U, 0x48CU));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, base)), mode_arg, flags_arg, idx_arg, val_arg);
    bound_val = (uint16_t)(acc);
    goto L_047A;
L_0154:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(7U));
    if ((uint16_t)(acc) <= (uint16_t)(6U)) goto L_0165;
    goto L_032F;
L_0165:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_0272;
        case 1U: goto L_0230;
        case 2U: goto L_01FE;
        case 3U: goto L_02A5;
        case 4U: goto L_032F;
        case 6U: goto L_01BA;
        default: break;
    }
    if (0) goto L_0172;
    mem_wr8(stack_seg, (uint16_t)(frame_bp + src_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off))) ^ (uint8_t)(LO_BYTE(acc))));
L_0172:
    mem_wr8(data_seg, (uint16_t)(base + dst_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + dst_off))) + 1U));
    mem_copy16(extra_seg, dst_off, data_seg, src_off, 1U);
    SET_HI(count, (uint8_t)(HI_BYTE(count)) + (uint8_t)(mem_rd8(data_seg, base)));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_off + 0x1U))));
    hi_word = (uint16_t)(0x1601U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&res_code);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x1U)));
    SET_HI(acc, 0U);
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    SET_HI(acc, 0U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)), acc);
    acc = (uint16_t)(0x494U);
    acc = sprintf_a(match_flag, work_word, acc, 0xAB77U, res_code);
    goto L_0443;
L_01BA:
    acc = (uint16_t)((uint16_t)(uintptr_t)&byte_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x1U)));
    SET_HI(acc, 0U);
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    SET_HI(acc, 0U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)), acc, stack_seg);
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0xC6U)));
    acc = fpu_push_double();
    acc = (uint16_t)(0x497U);
L_01EA:
    acc = sprintf_a(match_flag, work_word, acc, 0xAB77U);
    goto L_0443;
L_01FE:
    acc = (uint16_t)((uint16_t)(uintptr_t)&next_idx);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x1U)));
    SET_HI(acc, 0U);
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    SET_HI(acc, 0U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)), acc, stack_seg);
    fpu_wait();
    fpu_push(fpu_rd_f32(stack_seg, (uint16_t)(frame_bp - 0xCAU)));
    acc = fpu_push_double();
    acc = (uint16_t)(0x49BU);
    goto L_01EA;
L_0230:
    acc = (uint16_t)((uint16_t)(uintptr_t)&field_seg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x1U)));
    SET_HI(acc, 0U);
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    SET_HI(acc, 0U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)), acc, stack_seg);
    acc = (uint16_t)(0x49FU);
    acc = sprintf_a(match_flag, work_word, acc, 0xAB77U, field_seg, field_off);
    goto L_0443;
L_0272:
    acc = (uint16_t)((uint16_t)(uintptr_t)&byte_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x1U)));
    SET_HI(acc, 0U);
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    SET_HI(acc, 0U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)), acc, stack_seg);
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0xC6U)));
    acc = fpu_push_double(0xAB77U);
    acc = (uint16_t)(0x4A3U);
    goto L_01EA;
L_02A5:
    acc = (uint16_t)((uint16_t)(uintptr_t)&delta_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x1U)));
    SET_HI(acc, 0U);
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    SET_HI(acc, 0U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)), acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xB4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xB4U) + 2U));
    match_flag = (uint16_t)((uint16_t)(match_flag) + 1U);
    mem_wr8(data_seg, dst_off, (uint8_t)(0x22U));
    src_off = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&delta_val);
    hi_word = (uint16_t)(stack_seg);
    active_id = (uint16_t)(acc);
    retry_cnt = (uint16_t)(hi_word);
L_02E2:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xB8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xB8U) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) == (uint8_t)(0U)) goto L_031A;
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    acc = (uint16_t)(src_off);
    if ((int16_t)(acc) >= (int16_t)(0x80U)) goto L_031A;
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x22U)) goto L_0303;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xB4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xB4U) + 2U));
    match_flag = (uint16_t)((uint16_t)(match_flag) + 1U);
    mem_wr8(data_seg, dst_off, (uint8_t)(0x22U));
L_0303:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xB4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xB4U) + 2U));
    match_flag = (uint16_t)((uint16_t)(match_flag) + 1U);
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xB8U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xB8U) + 2U));
    active_id = (uint16_t)((uint16_t)(active_id) + 1U);
    SET_LO(acc, mem_rd8(extra_seg, base));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    goto L_02E2;
L_031A:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xB4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xB4U) + 2U));
    match_flag = (uint16_t)((uint16_t)(match_flag) + 1U);
    mem_wr8(data_seg, dst_off, (uint8_t)(0x22U));
    dst_off = (uint16_t)(match_flag);
L_0329:
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    goto L_0443;
L_032F:
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x1U)));
    SET_HI(acc, 0U);
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    SET_HI(acc, 0U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)), acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    loop_idx = (uint16_t)(acc);
L_0359:
    if ((int16_t)(loop_idx) >= (int16_t)(0x42U)) goto L_0381;
    acc = (uint16_t)(loop_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xAB77U, 0x492U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xAB77U, 0x48EU)));
    data_seg = (uint16_t)(mem_rd16(0xAB77U, 0x490U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    SET_HI(acc, 0U);
    if ((uint16_t)(acc) == (uint16_t)(tmp_word)) goto L_0381;
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + 1U);
    goto L_0359;
L_0381:
    if ((int16_t)(loop_idx) < (int16_t)(0x42U)) goto L_038A;
    goto L_0414;
L_038A:
    acc = (uint16_t)(loop_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xAB77U, 0x492U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xAB77U, 0x48EU)));
    data_seg = (uint16_t)(mem_rd16(0xAB77U, 0x490U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1U)));
    loop_idx = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U))) != (uint16_t)(0U)) goto L_03C3;
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xAB77U, 0x484U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xAB77U, 0x486U)));
    data_seg = (uint16_t)(mem_rd16(0xAB77U, 0x488U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    goto L_03DA;
L_03C3:
    acc = (uint16_t)(loop_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xAB77U, 0x484U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xAB77U, 0x486U)));
    data_seg = (uint16_t)(mem_rd16(0xAB77U, 0x488U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
L_03DA:
    src_off = (uint16_t)(acc);
    acc = (uint16_t)(loop_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xAB77U, 0x484U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xAB77U, 0x486U)));
    data_seg = (uint16_t)(mem_rd16(0xAB77U, 0x488U));
    acc = memcpy_bytes(match_flag, work_word, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)), mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)), src_off);
    dst_off = (uint16_t)(src_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(match_flag));
    data_seg = (uint16_t)(work_word);
    goto L_0329;
L_0414:
    acc = (uint16_t)(0x4A8U);
    acc = str_copy(match_flag, work_word, acc, 0xAB77U);
    acc = (uint16_t)(0xF000U);
    acc = (uint16_t)(0xFFFFU);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x290U);
    acc = common_rom_e29d_0000_fn(acc, acc, acc, acc, acc, acc, acc);
L_0443:
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = gpib_keyword_lookup(acc, stack_seg, idx_arg, val_arg);
    goto L_047A;
L_0459:
    acc = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = common_rom_efc9_0000_fn(src_off, acc, stack_seg, acc, idx_arg, val_arg, 0xAB77U);
L_046D:
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0477;
    goto L_00FD;
L_0477:
    acc = (uint16_t)(3U);
L_047A:
    (void)entry_off;
    (void)entry_seg;
    (void)retry_cnt;
    (void)bound_val;
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Execute subsystem operation
 * @address AC72:0000 (phys 0xAC720, 83 bytes)
 */
uint16_t gpib_sto_handle_operation(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAC72U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;

    src_off = (uint16_t)(0U);
L_0007:
    dst_off = (uint16_t)(src_off);
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xAC72U, (uint16_t)(dst_off + 0x316U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) goto L_0036;
    acc = common_sys_db_update(dst_off, flags_arg, idx_arg, val_arg);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0007;
    acc = (uint16_t)(3U);
    goto L_004F;
L_0036:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xC4U));
    acc = gpib_sto_improper_internal_enumeration(dst_off, flags_arg, idx_arg, val_arg);
L_004F:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Execute subsystem operation (init)
 * @address AC72:0053 (phys 0xAC773, 154 bytes)
 * @strings "%1d"
 */
uint16_t gpib_sto_handle_operation_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAC72U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    (void)mode_arg;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    hi_word = (uint16_t)(stack_seg);
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(0x10BU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = common_sys_db_query(acc, stack_seg, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x18U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x18U) + 2U));
    tmp_word = (uint16_t)((uint16_t)(tmp_word) + 1U);
    mem_wr8(data_seg, dst_off, (uint8_t)(0x3AU));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(0x152U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = common_sys_db_query(acc, stack_seg, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xFFFFU));
    acc = (uint16_t)(0x16U);
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)(loop_idx);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)(0x348U);
    acc = sprintf_a(tmp_word, state_val, acc, 0xAC72U, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Execute subsystem operation (reset)
 * @address AC72:00ED (phys 0xAC80D, 102 bytes)
 */
uint16_t gpib_sto_handle_operation_reset(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    hi_word = (uint16_t)(stack_seg);
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xBU);
    acc = (uint16_t)(0x10U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(loop_idx) == (uint16_t)(0U)) goto L_0125;
    loop_idx = (uint16_t)(0U);
    goto L_012A;
L_0125:
    loop_idx = (uint16_t)(1U);
L_012A:
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = gpib_sto_process_entry_config(acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, mode_arg, flags_arg);
    (void)state_val;
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Execute subsystem operation (setup)
 * @address AC72:0153 (phys 0xAC873, 180 bytes)
 */
uint16_t gpib_sto_handle_operation_setup(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAC72U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    (void)mode_arg;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    hi_word = (uint16_t)(stack_seg);
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    entry_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
L_016D:
    if ((int16_t)(src_off) >= (int16_t)(6U)) goto L_01CB;
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xFFFFU));
    acc = common_rom_eeb5_0137_fn(acc, src_off, acc, acc, stack_seg);
    if ((uint16_t)(entry_seg) == (uint16_t)(0U)) goto L_01C8;
    entry_off = (uint16_t)((uint16_t)(entry_off) + 1U);
    if ((uint16_t)(entry_off) == (uint16_t)(1U)) goto L_01A6;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x54U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x54U) + 2U));
    tmp_word = (uint16_t)((uint16_t)(tmp_word) + 1U);
    mem_wr8(data_seg, dst_off, (uint8_t)(0x2CU));
L_01A6:
    acc = gpib_sto_dispatch_state(entry_seg, 0U);
    loop_idx = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = common_sys_db_query(acc, stack_seg, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
L_01C8:
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_016D;
L_01CB:
    if ((uint16_t)(entry_off) != (uint16_t)(0U)) goto L_01E8;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(0x66U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = common_sys_db_query(acc, stack_seg, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
L_01E8:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x54U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x54U) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    (void)state_val;
    (void)loop_idx;
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Process subsystem entry/record (reset)
 * @address AC72:0207 (phys 0xAC927, 63 bytes)
 */
uint16_t gpib_sto_process_entry_reset(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    hi_word = (uint16_t)(stack_seg);
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    acc = gpib_sto_process_entry_setup();
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = gpib_sto_process_entry_config(acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, mode_arg, flags_arg);
    (void)state_val;
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Process subsystem entry/record (setup)
 * @address AC72:0246 (phys 0xAC966, 46 bytes)
 */
uint16_t gpib_sto_process_entry_setup(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x10U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(cur_val) != (uint16_t)(1U)) goto L_026B;
    acc = (uint16_t)(0U);
    goto L_026E;
L_026B:
    acc = (uint16_t)(1U);
L_026E:
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Dispatch operation via switch jump table
 * @address AC72:0274 (phys 0xAC994, 162 bytes)
 */
uint16_t gpib_sto_dispatch_state(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAC72U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0x13DU));
    if ((uint16_t)(acc) <= (uint16_t)(0x13U)) goto L_0287;
    goto L_0310;
L_0287:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_02E0;
        case 1U: goto L_02C7;
        case 2U: goto L_02CC;
        case 3U: goto L_02DB;
        case 4U: goto L_02E5;
        case 5U: goto L_02D6;
        case 6U: goto L_02D1;
        case 7U: goto L_02EF;
        case 8U: goto L_02EA;
        case 9U: goto L_02BD;
        case 10U: goto L_02F4;
        case 11U: goto L_02C2;
        case 12U: goto L_0303;
        case 13U: goto L_02FE;
        case 14U: goto L_02F9;
        case 16U: goto L_0310;
        case 17U: goto L_02D1;
        case 18U: goto L_0308;
        case 19U: goto L_030D;
        default: break;
    }
    count = (uint16_t)(count - 1U);
    if (count != 0U) return acc;
    mem_wr16(stack_seg, (uint16_t)(frame_bp + src_off), (uint16_t)(0x2CCU));
    fpu_push((double)(int16_t)(mem_rd32(stack_seg, (uint16_t)(frame_bp + src_off))));
    acc = (uint16_t)(inw(0x0002U));
    /* salc  */
    SET_LO(hi_word, (uint8_t)(LO_BYTE(hi_word)) + (uint8_t)(LO_BYTE(count)));
    SET_HI(count, (uint8_t)(HI_BYTE(count)) + (uint8_t)(HI_BYTE(base)));
    SET_HI(count, (uint8_t)(HI_BYTE(count)) + (uint8_t)(LO_BYTE(hi_word)));
    SET_HI(base, (uint8_t)(HI_BYTE(base)) + (uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off - 0xBFEU))));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(LO_BYTE(hi_word)));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off))));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(src_off));
    SET_HI(base, (uint8_t)(HI_BYTE(base)) + (uint8_t)(LO_BYTE(count)));
    SET_HI(base, (uint8_t)(HI_BYTE(base)) + (uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off + 0x1002U))));
    hi_word = (uint16_t)((uint16_t)(hi_word) + (uint16_t)(count));
    SET_LO(count, (uint8_t)(LO_BYTE(count)) + (uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))));
    count = (uint16_t)((uint16_t)(count) + (uint16_t)(mem_rd16(data_seg, dst_off)));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(flags_arg));
    goto L_0310;
L_02BD:
    src_off = (uint16_t)(0x75U);
    goto L_0310;
L_02C2:
    src_off = (uint16_t)(0x37U);
    goto L_0310;
L_02C7:
    src_off = (uint16_t)(0x83U);
    goto L_0310;
L_02CC:
    src_off = (uint16_t)(0xB3U);
    goto L_0310;
L_02D1:
    src_off = (uint16_t)(0xB5U);
    goto L_0310;
L_02D6:
    src_off = (uint16_t)(0xBAU);
    goto L_0310;
L_02DB:
    src_off = (uint16_t)(0xBBU);
    goto L_0310;
L_02E0:
    src_off = (uint16_t)(0xE8U);
    goto L_0310;
L_02E5:
    src_off = (uint16_t)(0xF1U);
    goto L_0310;
L_02EA:
    src_off = (uint16_t)(0x118U);
    goto L_0310;
L_02EF:
    src_off = (uint16_t)(0x119U);
    goto L_0310;
L_02F4:
    src_off = (uint16_t)(0x174U);
    goto L_0310;
L_02F9:
    src_off = (uint16_t)(0x18DU);
    goto L_0310;
L_02FE:
    src_off = (uint16_t)(0x18EU);
    goto L_0310;
L_0303:
    src_off = (uint16_t)(0x18FU);
    goto L_0310;
L_0308:
    src_off = (uint16_t)(0x137U);
    goto L_0310;
L_030D:
    src_off = (uint16_t)(0xCAU);
L_0310:
    acc = (uint16_t)(src_off);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Execute subsystem operation (config)
 * @address AC72:0350 (phys 0xACA70, 167 bytes)
 */
uint16_t gpib_sto_handle_operation_config(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAC72U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x6EU));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    if ((uint16_t)(acc) > (uint16_t)(8U)) goto L_03A1;
    src_off = (uint16_t)(0U);
L_0366:
    dst_off = (uint16_t)(src_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xAC72U, (uint16_t)(dst_off + 0x1CCU)));
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) goto L_03A1;
    base = (uint16_t)(src_off);
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(0xAC72U, (uint16_t)(base + 0x1CCU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(acc));
    acc = common_sys_db_update(dst_off, flags_arg, idx_arg, val_arg);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_039E;
L_0399:
    acc = (uint16_t)(3U);
    goto L_03F3;
L_039E:
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_0366;
L_03A1:
    src_off = (uint16_t)(0U);
L_03A3:
    dst_off = (uint16_t)(src_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xAC72U, (uint16_t)(dst_off + 0x1E0U)));
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) goto L_03D9;
    base = (uint16_t)(src_off);
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(0xAC72U, (uint16_t)(base + 0x1E0U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(acc));
    acc = common_sys_db_update(dst_off, flags_arg, idx_arg, val_arg);
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0399;
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_03A3;
L_03D9:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(0x147U));
    acc = gpib_sto_improper_internal_enumeration(dst_off, flags_arg, idx_arg, val_arg);
L_03F3:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Dispatch operation via switch jump table (init)
 * @address AC72:03F7 (phys 0xACB17, 292 bytes)
 */
uint16_t gpib_sto_dispatch_state_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAC72U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t carry_bit = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    (void)mode_arg;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    hi_word = (uint16_t)(stack_seg);
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0x13DU));
    if ((uint16_t)(acc) <= (uint16_t)(0xFU)) goto L_041B;
    goto L_04B2;
L_041B:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        default: break;
    }
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) - (uint8_t)(1U));
    mem_wr16(data_seg, (uint16_t)(base + dst_off), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + dst_off))) | (uint16_t)(acc)));
    mem_wr8(data_seg, (uint16_t)(base + dst_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + dst_off))) + (uint8_t)(LO_BYTE(acc)) + carry_bit));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x3301U));
    mem_wr16(data_seg, 0x1701U, (uint16_t)((uint16_t)(mem_rd16(data_seg, 0x1701U)) + (uint16_t)(base)));
    mem_wr16(data_seg, (uint16_t)(base + dst_off + 0x1U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + dst_off + 0x1U))) + (uint16_t)(acc)));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(mem_rd8(data_seg, (uint16_t)(base + dst_off))));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x1U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x1U))) + (uint8_t)(LO_BYTE(base))));
    mem_wr16(data_seg, (uint16_t)(base + 0x1U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + 0x1U))) + (uint16_t)(count)));
    int_enable();
    SET_HI(base, (uint8_t)(HI_BYTE(base)) + (uint8_t)(LO_BYTE(acc)));
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    /* into  */
    /* aaa  */
    SET_LO(base, (uint8_t)(LO_BYTE(base)) + (uint8_t)(HI_BYTE(count)));
    mem_wr16(data_seg, (uint16_t)(0U - 0x32U), (uint16_t)(0xE7U));
    goto L_04B2;
    entry_off = (uint16_t)(0x75U);
    goto L_04B2;
    entry_off = (uint16_t)(0x83U);
    goto L_04B2;
    entry_off = (uint16_t)(0xB3U);
    goto L_04B2;
    entry_off = (uint16_t)(0xB5U);
    goto L_04B2;
    entry_off = (uint16_t)(0xBAU);
    goto L_04B2;
    entry_off = (uint16_t)(0xBBU);
    goto L_04B2;
    entry_off = (uint16_t)(0xE8U);
    goto L_04B2;
    entry_off = (uint16_t)(0xF1U);
    goto L_04B2;
    entry_off = (uint16_t)(0x118U);
    goto L_04B2;
    entry_off = (uint16_t)(0x119U);
    goto L_04B2;
    entry_off = (uint16_t)(0x174U);
    goto L_04B2;
    entry_off = (uint16_t)(0x18DU);
    goto L_04B2;
    entry_off = (uint16_t)(0x18EU);
    goto L_04B2;
    entry_off = (uint16_t)(0x18FU);
L_04B2:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = common_sys_db_query(acc, stack_seg, entry_off, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(2U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xFFFFU));
    acc = common_rom_eeb5_0174_fn(acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)), acc, acc, stack_seg);
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x30U)));
    acc = fpu_push_double(src_off);
    acc = (uint16_t)(0x1EEU);
    acc = sprintf_a(tmp_word, state_val, acc, 0xAC72U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Execute subsystem operation (open)
 * @address ACC7:0000 (phys 0xACC70, 81 bytes)
 */
uint16_t gpib_sto_handle_operation_open(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xACC7U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    hi_word = (uint16_t)(stack_seg);
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U))) != (uint16_t)(0U)) goto L_0023;
    dst_off = (uint16_t)(mem_rd16(0xACC7U, 0x23EU));
    data_seg = mem_rd16(0xACC7U, (uint16_t)(0x23EU + 2U));
    goto L_0028;
L_0023:
    dst_off = (uint16_t)(mem_rd16(0xACC7U, 0x242U));
    data_seg = mem_rd16(0xACC7U, (uint16_t)(0x242U + 2U));
L_0028:
    src_off = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = gpib_sto_process_entry_config(acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, mode_arg, flags_arg);
    (void)src_off;
    (void)state_val;
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Execute subsystem operation (close)
 * @address ACC7:0051 (phys 0xACCC1, 81 bytes)
 */
uint16_t gpib_sto_handle_operation_close(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xACC7U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    hi_word = (uint16_t)(stack_seg);
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U))) != (uint16_t)(0U)) goto L_0074;
    dst_off = (uint16_t)(mem_rd16(0xACC7U, 0x246U));
    data_seg = mem_rd16(0xACC7U, (uint16_t)(0x246U + 2U));
    goto L_0079;
L_0074:
    dst_off = (uint16_t)(mem_rd16(0xACC7U, 0x24AU));
    data_seg = mem_rd16(0xACC7U, (uint16_t)(0x24AU + 2U));
L_0079:
    src_off = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = gpib_sto_process_entry_config(acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, mode_arg, flags_arg);
    (void)src_off;
    (void)state_val;
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Process subsystem entry/record (config)
 * @address ACC7:00A2 (phys 0xACD12, 80 bytes)
 */
uint16_t gpib_sto_process_entry_config(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xACC7U;
    uint16_t extra_seg = 0xACC7U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    (void)mode_arg;

    if ((uint16_t)(flags_arg) != (uint16_t)(0U)) goto L_00BA;
    src_off = (uint16_t)(2U);
    state_val = (uint16_t)(0x268U);
    goto L_00C2;
L_00BA:
    src_off = (uint16_t)(3U);
    state_val = (uint16_t)(0x26CU);
L_00C2:
    cur_val = (uint16_t)(0xACC7U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = memcpy_bytes(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), state_val, cur_val, src_off);
    acc = (uint16_t)(src_off);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + (uint16_t)(acc)));
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, base));
    data_seg = mem_rd16(extra_seg, (uint16_t)(base + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Dispatch operation via switch jump table (reset)
 * @address ACC7:00F2 (phys 0xACD62, 184 bytes)
 */
uint16_t gpib_sto_dispatch_state_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xACC7U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    (void)mode_arg;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    hi_word = (uint16_t)(stack_seg);
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0x3DU));
    if ((uint16_t)(acc) > (uint16_t)(8U)) goto L_0157;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 2U: goto L_0136;
        case 3U: goto L_0145;
        case 4U: goto L_013B;
        case 5U: goto L_014A;
        case 6U: goto L_014F;
        case 7U: goto L_0154;
        case 8U: goto L_0140;
        default: break;
    }
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0x3101U));
    mem_wr16(data_seg, 0x4501U, (uint16_t)((uint16_t)(mem_rd16(data_seg, 0x4501U)) + (uint16_t)(src_off)));
    mem_wr16(stack_seg, (uint16_t)(frame_bp + dst_off), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off))) + (uint16_t)(dst_off)));
    mem_wr16(stack_seg, (uint16_t)(frame_bp + src_off + 0x1U), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + src_off + 0x1U))) + (uint16_t)(count)));
    dst_off = (uint16_t)((uint16_t)(dst_off) - 1U);
    mem_wr16(data_seg, (uint16_t)(src_off + 0x1U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(src_off + 0x1U))) + (uint16_t)(hi_word)));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    mem_wr16(stack_seg, (uint16_t)(frame_bp + dst_off), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off))) + (uint16_t)(frame_bp)));
    acc = (uint16_t)((int16_t)(int8_t)LO_BYTE(acc) * (int16_t)(int8_t)(LO_BYTE(base)));
    src_off = (uint16_t)(1U);
    goto L_0157;
L_0136:
    src_off = (uint16_t)(2U);
    goto L_0157;
L_013B:
    src_off = (uint16_t)(3U);
    goto L_0157;
L_0140:
    src_off = (uint16_t)(4U);
    goto L_0157;
L_0145:
    src_off = (uint16_t)(5U);
    goto L_0157;
L_014A:
    src_off = (uint16_t)(6U);
    goto L_0157;
L_014F:
    src_off = (uint16_t)(7U);
    goto L_0157;
L_0154:
    src_off = (uint16_t)(8U);
L_0157:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U))) != (uint16_t)(0U)) goto L_0170;
    dst_off = (uint16_t)(src_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xACC7U, 0x24EU)));
    data_seg = (uint16_t)(mem_rd16(0xACC7U, 0x250U));
    goto L_017E;
L_0170:
    dst_off = (uint16_t)(src_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xACC7U, 0x252U)));
    data_seg = (uint16_t)(mem_rd16(0xACC7U, 0x254U));
L_017E:
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    loop_idx = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = gpib_sto_process_entry_config(acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    (void)state_val;
    (void)loop_idx;
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Execute subsystem operation (start)
 * @address ACC7:01AA (phys 0xACE1A, 83 bytes)
 */
uint16_t gpib_sto_handle_operation_start(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xACC7U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;

    src_off = (uint16_t)(0U);
L_01B1:
    dst_off = (uint16_t)(src_off);
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xACC7U, (uint16_t)(dst_off + 0x25AU)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) goto L_01E0;
    acc = common_sys_db_update(dst_off, flags_arg, idx_arg, val_arg);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_01B1;
    acc = (uint16_t)(3U);
    goto L_01F9;
L_01E0:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x44U));
    acc = gpib_sto_improper_internal_enumeration(dst_off, flags_arg, idx_arg, val_arg);
L_01F9:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Process subsystem entry/record (open)
 * @address ACC7:01FD (phys 0xACE6D, 64 bytes)
 */
uint16_t gpib_sto_process_entry_open(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xACC7U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    hi_word = (uint16_t)(stack_seg);
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(0xACC7U, 0x256U));
    data_seg = mem_rd16(0xACC7U, (uint16_t)(0x256U + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = gpib_sto_process_entry_config(acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, mode_arg, flags_arg);
    (void)dst_off;
    (void)data_seg;
    (void)state_val;
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Execute subsystem operation (stop)
 * @address ACC7:0270 (phys 0xACEE0, 126 bytes)
 */
uint16_t gpib_sto_handle_operation_stop(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xACC7U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xF1U));
    acc = common_sys_db_update(dst_off, flags_arg, idx_arg, val_arg);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0297;
L_0292:
    acc = (uint16_t)(3U);
    goto L_02EA;
L_0297:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xF2U));
    acc = common_sys_db_update(dst_off, flags_arg, idx_arg, val_arg);
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0292;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xF3U));
    acc = common_sys_db_update(dst_off, flags_arg, idx_arg, val_arg);
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0292;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xF4U));
    acc = gpib_sto_improper_internal_enumeration(dst_off, flags_arg, idx_arg, val_arg);
L_02EA:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Execute subsystem operation (update)
 * @address ACC7:02EE (phys 0xACF5E, 108 bytes)
 */
uint16_t gpib_sto_handle_operation_update(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xACC7U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    hi_word = (uint16_t)(stack_seg);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x28U);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = gpib_chan_dispatch_state_init(loop_idx);
    entry_off = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = common_sys_db_query(acc, stack_seg, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = gpib_keyword_lookup(acc, stack_seg, mode_arg, flags_arg);
    (void)cur_val;
    (void)entry_off;
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Execute subsystem operation (refresh)
 * @address ACC7:035A (phys 0xACFCA, 108 bytes)
 */
uint16_t gpib_sto_handle_operation_refresh(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xACC7U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    hi_word = (uint16_t)(stack_seg);
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x29U);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = gpib_chan_dispatch_state_init(loop_idx);
    entry_off = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = common_sys_db_query(acc, stack_seg, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x18U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x18U) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, mode_arg, flags_arg);
    (void)state_val;
    (void)entry_off;
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Execute subsystem operation (apply)
 * @address ACC7:03D0 (phys 0xAD040, 82 bytes)
 */
uint16_t gpib_sto_handle_operation_apply(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xACC7U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;

    src_off = (uint16_t)(0U);
L_03D7:
    dst_off = (uint16_t)(src_off);
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xACC7U, (uint16_t)(dst_off + 0x52U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    if ((int16_t)(acc) < (int16_t)(0U)) goto L_0405;
    acc = common_sys_db_update(dst_off, flags_arg, idx_arg, val_arg);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_03D7;
    acc = (uint16_t)(3U);
    goto L_041E;
L_0405:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(8U));
    acc = gpib_sto_improper_internal_enumeration(dst_off, flags_arg, idx_arg, val_arg);
L_041E:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Execute subsystem operation (commit)
 * @address AD2E:0000 (phys 0xAD2E0, 102 bytes)
 */
uint16_t gpib_sto_handle_operation_commit(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAD2EU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    (void)mode_arg;

    state_val = (uint16_t)(0x2FEU);
    cur_val = (uint16_t)(0xAD2EU);
L_0010:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    state_val = (uint16_t)((uint16_t)(state_val) + (uint16_t)(2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(acc));
    if ((int16_t)(acc) <= (int16_t)(0U)) goto L_0042;
    mem_wr16(data_seg, dst_off, (uint16_t)(0xD5U));
    acc = common_sys_db_update(dst_off, flags_arg, idx_arg, val_arg);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0010;
    acc = (uint16_t)(3U);
    goto L_0060;
L_0042:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xD5U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(0x150U));
    acc = gpib_sto_improper_internal_enumeration(dst_off, flags_arg, idx_arg, val_arg);
L_0060:
    (void)cur_val;
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Execute subsystem operation (sync)
 * @address AD2E:0066 (phys 0xAD346, 109 bytes)
 */
uint16_t gpib_sto_handle_operation_sync(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAD2EU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    (void)mode_arg;

    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    hi_word = (uint16_t)(stack_seg);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = gpib_sto_dispatch_state(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)), 0U);
    loop_idx = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = common_sys_db_query(acc, stack_seg, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
    mem_wr8(data_seg, dst_off, (uint8_t)(0x3AU));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = gpib_sto_calc_fpu_value(acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    (void)cur_val;
    (void)loop_idx;
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Compute 80287 floating-point parameter value
 * @address AD2E:00D3 (phys 0xAD3B3, 308 bytes)
 */
uint16_t gpib_sto_calc_fpu_value(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAD2EU;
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

    src_off = (uint16_t)(flags_arg);
    if ((uint16_t)(src_off) != (uint16_t)(0x150U)) goto L_0135;
    entry_off = (uint16_t)(0x304U);
    loop_idx = (uint16_t)(0xAD2EU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0x150U);
    acc = (uint16_t)(9U);
    acc = (uint16_t)(0xCU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x12U)));
    acc = fpu_push_double(entry_off, loop_idx);
    acc = fpu_trunc_to_int();
    acc = (uint16_t)(0x307U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = common_sprintf_fmt(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), acc, 0xAD2EU, acc);
    goto L_01F9;
L_0135:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(2U);
    acc = (uint16_t)(0xCU);
    acc = trampoline_b1_aae8_0009(acc, acc, src_off, acc, stack_seg);
    if ((uint16_t)(cur_val) != (uint16_t)(1U)) goto L_0158;
    entry_off = (uint16_t)(0x30DU);
    goto L_0180;
L_0158:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0xCU);
    acc = trampoline_b1_aae8_0009(acc, acc, src_off, acc, stack_seg);
    if ((uint16_t)(entry_seg) != (uint16_t)(1U)) goto L_017B;
    entry_off = (uint16_t)(0x310U);
    goto L_0180;
L_017B:
    entry_off = (uint16_t)(0x313U);
L_0180:
    loop_idx = (uint16_t)(0xAD2EU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(9U);
    acc = (uint16_t)(0xCU);
    acc = trampoline_b1_aae8_0009(acc, acc, src_off, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    dst_off = (uint16_t)(mem_rd16(0xAD2EU, 0x2FAU));
    data_seg = mem_rd16(0xAD2EU, (uint16_t)(0x2FAU + 2U));
    acc = (uint16_t)(0x14U);
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0xAU)));
    acc = fpu_push_double(entry_off, loop_idx);
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0xAU)));
    acc = fpu_push_double();
    acc = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(0xAD2EU, 0x2FAU));
    data_seg = mem_rd16(0xAD2EU, (uint16_t)(0x2FAU + 2U));
    acc = common_rom_eb96_026c_fn(mem_rd16(data_seg, dst_off), saved_val, acc);
    acc = (uint16_t)(0x316U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = common_sprintf_fmt(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), acc, 0xAD2EU, acc);
L_01F9:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Process subsystem entry/record (close)
 * @address AD2E:0207 (phys 0xAD4E7, 68 bytes)
 */
uint16_t gpib_sto_process_entry_close(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAD2EU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xD3U));
    acc = common_sys_db_update(dst_off, flags_arg, idx_arg, val_arg);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_022E;
    acc = (uint16_t)(3U);
    goto L_0247;
L_022E:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xD2U));
    acc = gpib_sto_improper_internal_enumeration(dst_off, flags_arg, idx_arg, val_arg);
L_0247:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Execute subsystem operation (flush)
 * @address AD2E:024B (phys 0xAD52B, 175 bytes)
 */
uint16_t gpib_sto_handle_operation_flush(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAD2EU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    hi_word = (uint16_t)(stack_seg);
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(0xB6U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = common_sys_db_query(acc, stack_seg, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x1CU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x1CU) + 2U));
    tmp_word = (uint16_t)((uint16_t)(tmp_word) + 1U);
    mem_wr8(data_seg, dst_off, (uint8_t)(0x3AU));
    dst_off = (uint16_t)(mem_rd16(0xAD2EU, 0x2FAU));
    data_seg = mem_rd16(0xAD2EU, (uint16_t)(0x2FAU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) goto L_02A3;
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(0x14U);
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    goto L_02A8;
L_02A3:
    entry_off = (uint16_t)(0xFFFFU);
L_02A8:
    if ((uint16_t)(entry_off) == (uint16_t)(0U)) goto L_02C4;
    acc = gpib_sto_dispatch_state(entry_off, 0U);
    loop_idx = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    goto L_02CD;
L_02C4:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(0xCDU);
L_02CD:
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = common_sys_db_query(acc, stack_seg, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x1CU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x1CU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, mode_arg, flags_arg);
    (void)state_val;
    (void)loop_idx;
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Execute subsystem operation (clear)
 * @address AD2E:0320 (phys 0xAD600, 97 bytes)
 */
uint16_t gpib_sto_handle_operation_clear(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAD2EU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x19U));
    acc = common_sys_db_update(dst_off, flags_arg, idx_arg, val_arg);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0347;
L_0342:
    acc = (uint16_t)(3U);
    goto L_037D;
L_0347:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x18U));
    acc = common_sys_db_update(dst_off, flags_arg, idx_arg, val_arg);
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0342;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x1AU));
    acc = gpib_sto_improper_internal_enumeration(dst_off, flags_arg, idx_arg, val_arg);
L_037D:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Execute subsystem operation (drain)
 * @address AD67:0000 (phys 0xAD670, 110 bytes)
 */
uint16_t gpib_sto_handle_operation_drain(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAD67U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    (void)mode_arg;

    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    hi_word = (uint16_t)(stack_seg);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x23U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)), acc, stack_seg);
    if ((uint16_t)(loop_idx) != (uint16_t)(1U)) goto L_0038;
    src_off = (uint16_t)(0x15FU);
    goto L_003B;
L_0038:
    src_off = (uint16_t)(0xADU);
L_003B:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = common_sys_db_query(acc, stack_seg, src_off, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    (void)cur_val;
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Execute subsystem operation (read)
 * @address AD67:006E (phys 0xAD6DE, 82 bytes)
 */
uint16_t gpib_sto_handle_operation_read(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAD67U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    (void)mode_arg;

    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(1U);
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)), acc, stack_seg);
    if ((uint16_t)(tmp_word) != (uint16_t)(3U)) goto L_009E;
    state_val = (uint16_t)(0x760U);
    goto L_00A3;
L_009E:
    state_val = (uint16_t)(0x763U);
L_00A3:
    cur_val = (uint16_t)(0xAD67U);
    acc = gpib_keyword_lookup(state_val, cur_val, flags_arg, idx_arg);
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Compute 80287 floating-point parameter value (init)
 * @address AD67:00C0 (phys 0xAD730, 119 bytes)
 */
uint16_t gpib_sto_calc_fpu_value_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAD67U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    (void)mode_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = gpib_sto_dispatch_state_setup(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)), mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_00F9;
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(7U);
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)), acc, stack_seg);
    goto L_0103;
L_00F9:
    fpu_wait();
    fpu_push(fpu_rd_f64(0xAD67U, 0x742U));
    fpu_wait();
    fpu_wr_f32(stack_seg, (uint16_t)(frame_bp - 0x18U), fpu_pop());
L_0103:
    fpu_wait();
    fpu_push(fpu_rd_f32(stack_seg, (uint16_t)(frame_bp - 0x18U)));
    acc = fpu_push_double();
    acc = (uint16_t)(0x767U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_a(acc, stack_seg, acc, 0xAD67U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Compute 80287 floating-point parameter value (reset)
 * @address AD67:0137 (phys 0xAD7A7, 116 bytes)
 */
uint16_t gpib_sto_calc_fpu_value_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAD67U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    (void)mode_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = gpib_sto_dispatch_state_setup(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)), mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_016D;
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)), acc, stack_seg);
    goto L_0177;
L_016D:
    fpu_wait();
    fpu_push((double)(int16_t)(mem_rd16(0xAD67U, 0x74AU)));
    fpu_wait();
    fpu_wr_f32(stack_seg, (uint16_t)(frame_bp - 0x18U), fpu_pop());
L_0177:
    fpu_wait();
    fpu_push(fpu_rd_f32(stack_seg, (uint16_t)(frame_bp - 0x18U)));
    acc = fpu_push_double();
    acc = (uint16_t)(0x76BU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_a(acc, stack_seg, acc, 0xAD67U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Compute 80287 floating-point parameter value (setup)
 * @address AD67:01AB (phys 0xAD81B, 123 bytes)
 */
uint16_t gpib_sto_calc_fpu_value_setup(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAD67U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    (void)mode_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = gpib_sto_dispatch_state_setup(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)), mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_01E8;
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(0x24U);
    acc = (uint16_t)(2U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)), acc, stack_seg);
    fpu_wait();
    fpu_push((double)(int16_t)(tmp_word));
    goto L_01EE;
L_01E8:
    fpu_wait();
    fpu_push(fpu_rd_f64(0xAD67U, 0x742U));
L_01EE:
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x8U), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    acc = fpu_push_double();
    acc = (uint16_t)(0x76FU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = sprintf_a(acc, stack_seg, acc, 0xAD67U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Compute 80287 floating-point parameter value (config)
 * @address AD67:0226 (phys 0xAD896, 119 bytes)
 */
uint16_t gpib_sto_calc_fpu_value_config(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAD67U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    (void)mode_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = gpib_sto_dispatch_state_setup(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)), mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_025F;
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(0x16U);
    acc = (uint16_t)(0x23U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)), acc, stack_seg);
    goto L_0269;
L_025F:
    fpu_wait();
    fpu_push((double)(int16_t)(mem_rd16(0xAD67U, 0x74AU)));
    fpu_wait();
    fpu_wr_f32(stack_seg, (uint16_t)(frame_bp - 0x18U), fpu_pop());
L_0269:
    fpu_wait();
    fpu_push(fpu_rd_f32(stack_seg, (uint16_t)(frame_bp - 0x18U)));
    acc = fpu_push_double();
    acc = (uint16_t)(0x773U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_a(acc, stack_seg, acc, 0xAD67U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Execute extended subsystem routine (init)
 * @address AD67:029D (phys 0xAD90D, 266 bytes)
 * @strings "%1d"
 */
uint16_t gpib_sto_exec_routine_init(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAD67U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    uint16_t saved_val = 0U;

    cur_val = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
L_02AC:
    dst_off = (uint16_t)(mem_rd16(0xAD67U, 0x74CU));
    data_seg = mem_rd16(0xAD67U, (uint16_t)(0x74CU + 2U));
    if ((int16_t)(src_off) < (int16_t)(mem_rd16(data_seg, dst_off))) goto L_02B8;
    goto L_0354;
L_02B8:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(1U);
    acc = trampoline_b1_aae8_0009(acc, acc, src_off, acc, stack_seg);
    if ((uint16_t)(state_val) != (uint16_t)(0U)) goto L_0350;
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    hi_word = (uint16_t)(stack_seg);
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
    if ((int16_t)(cur_val) <= (int16_t)(0U)) goto L_02F6;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x12U) + 2U));
    entry_off = (uint16_t)((uint16_t)(entry_off) + 1U);
    SET_LO(acc, LO_BYTE(saved_val));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    dst_off = (uint16_t)(entry_off);
    entry_off = (uint16_t)((uint16_t)(entry_off) + 1U);
    mem_wr8(data_seg, dst_off, (uint8_t)(0x2CU));
L_02F6:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(0x152U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = common_sys_db_query(acc, stack_seg, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    acc = (uint16_t)(src_off);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)(0x777U);
    acc = common_sprintf_fmt(entry_off, loop_idx, acc, 0xAD67U, acc);
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x12U) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off - 0x1U)));
    SET_LO(saved_val, LO_BYTE(acc));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = gpib_keyword_lookup(acc, stack_seg, mode_arg, flags_arg);
    entry_seg = (uint16_t)(acc);
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_03A1;
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
L_0350:
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_02AC;
L_0354:
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_0384;
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    hi_word = (uint16_t)(stack_seg);
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(0x66U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = common_sys_db_query(acc, stack_seg, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x12U) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    goto L_038E;
L_0384:
    SET_LO(acc, LO_BYTE(saved_val));
    SET_LO(tmp_word, LO_BYTE(acc));
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0xDU), (uint8_t)(0U));
L_038E:
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = gpib_keyword_lookup(acc, stack_seg, mode_arg, flags_arg);
L_03A1:
    (void)entry_seg;
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Execute subsystem operation (write)
 * @address AD67:03A7 (phys 0xADA17, 101 bytes)
 * @strings "%1d"
 */
uint16_t gpib_sto_handle_operation_write(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAD67U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    cur_val = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
L_03B6:
    dst_off = (uint16_t)(mem_rd16(0xAD67U, 0x74CU));
    data_seg = mem_rd16(0xAD67U, (uint16_t)(0x74CU + 2U));
    if ((int16_t)(src_off) >= (int16_t)(mem_rd16(data_seg, dst_off))) goto L_03DE;
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(1U);
    acc = trampoline_b1_aae8_0009(acc, acc, src_off, acc, stack_seg);
    if ((uint16_t)(state_val) != (uint16_t)(0U)) goto L_03DB;
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
L_03DB:
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_03B6;
L_03DE:
    acc = (uint16_t)(0x77BU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = sprintf_a(acc, stack_seg, acc, 0xAD67U, cur_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = gpib_keyword_lookup(acc, stack_seg, mode_arg, flags_arg);
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Process subsystem entry/record (start)
 * @address AD67:040C (phys 0xADA7C, 68 bytes)
 */
uint16_t gpib_sto_process_entry_start(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAD67U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xCU));
    acc = common_sys_db_update(dst_off, flags_arg, idx_arg, val_arg);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0433;
    acc = (uint16_t)(3U);
    goto L_044C;
L_0433:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xBU));
    acc = gpib_sto_improper_internal_enumeration(dst_off, flags_arg, idx_arg, val_arg);
L_044C:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Execute subsystem operation (load)
 * @address AD67:0450 (phys 0xADAC0, 157 bytes)
 */
uint16_t gpib_sto_handle_operation_load(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAD67U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    (void)mode_arg;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    hi_word = (uint16_t)(stack_seg);
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(0x170U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = common_sys_db_query(acc, stack_seg, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x14U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x14U) + 2U));
    tmp_word = (uint16_t)((uint16_t)(tmp_word) + 1U);
    mem_wr8(data_seg, dst_off, (uint8_t)(0x3AU));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    if ((int16_t)(acc) >= (int16_t)(8U)) goto L_04B3;
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0x20U);
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)), acc, stack_seg);
    if ((uint16_t)(loop_idx) != (uint16_t)(1U)) goto L_04B3;
    entry_off = (uint16_t)(0x8EU);
    goto L_04B8;
L_04B3:
    entry_off = (uint16_t)(0x76U);
L_04B8:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = common_sys_db_query(acc, stack_seg, entry_off, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x14U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x14U) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    (void)state_val;
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Execute subsystem operation (store)
 * @address AD67:04ED (phys 0xADB5D, 83 bytes)
 */
uint16_t gpib_sto_handle_operation_store(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAD67U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;

    src_off = (uint16_t)(0U);
L_04F4:
    dst_off = (uint16_t)(src_off);
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xAD67U, (uint16_t)(dst_off + 0x750U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) goto L_0523;
    acc = common_sys_db_update(dst_off, flags_arg, idx_arg, val_arg);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_04F4;
    acc = (uint16_t)(3U);
    goto L_053C;
L_0523:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x13U));
    acc = gpib_sto_improper_internal_enumeration(dst_off, flags_arg, idx_arg, val_arg);
L_053C:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Execute subsystem operation (fetch)
 * @address AD67:0540 (phys 0xADBB0, 105 bytes)
 */
uint16_t gpib_sto_handle_operation_fetch(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAD67U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    (void)mode_arg;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    hi_word = (uint16_t)(stack_seg);
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(0x15U);
    acc = (uint16_t)(0x23U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)), acc, stack_seg);
    if ((uint16_t)(loop_idx) == (uint16_t)(0U)) goto L_057B;
    loop_idx = (uint16_t)(0U);
    goto L_0580;
L_057B:
    loop_idx = (uint16_t)(1U);
L_0580:
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = gpib_sto_process_entry_config(acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    (void)state_val;
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Compute 80287 floating-point parameter value (open)
 * @address AD67:05A9 (phys 0xADC19, 119 bytes)
 */
uint16_t gpib_sto_calc_fpu_value_open(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAD67U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    (void)mode_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = gpib_sto_dispatch_state_setup(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)), mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_05E2;
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(0x1EU);
    acc = (uint16_t)(0x23U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)), acc, stack_seg);
    goto L_05EC;
L_05E2:
    fpu_wait();
    fpu_push(fpu_rd_f64(0xAD67U, 0x742U));
    fpu_wait();
    fpu_wr_f32(stack_seg, (uint16_t)(frame_bp - 0x18U), fpu_pop());
L_05EC:
    fpu_wait();
    fpu_push(fpu_rd_f32(stack_seg, (uint16_t)(frame_bp - 0x18U)));
    acc = fpu_push_double();
    acc = (uint16_t)(0x77FU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_a(acc, stack_seg, acc, 0xAD67U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Dispatch operation via switch jump table (setup)
 * @address AD67:0620 (phys 0xADC90, 193 bytes)
 */
uint16_t gpib_sto_dispatch_state_setup(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    acc = (uint16_t)(flags_arg);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0xEU));
    if ((uint16_t)(acc) <= (uint16_t)(4U)) goto L_0636;
    goto L_06D8;
L_0636:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_0674;
        case 1U: goto L_0663;
        case 2U: goto L_0663;
        case 3U: goto L_0649;
        case 4U: goto L_0649;
        default: break;
    }
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0647;
    /* arpl word ptr [0x663], ax */
    count = (uint16_t)((uint16_t)(count) - 1U);
L_0647:
    count = (uint16_t)((uint16_t)(count) - 1U);
L_0649:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x15U);
    acc = (uint16_t)(0x23U);
L_0658:
    acc = trampoline_b1_aae8_0009(acc, acc, mode_arg, acc, stack_seg);
    goto L_06D8;
L_0663:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x20U);
    acc = (uint16_t)(5U);
    goto L_0658;
L_0674:
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0x20U);
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, mode_arg, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0xAU);
    acc = trampoline_b1_aae8_0009(acc, acc, mode_arg, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, mode_arg, acc, stack_seg);
    if ((uint16_t)(tmp_word) != (uint16_t)(0U)) goto L_06D3;
    if ((uint16_t)(state_val) == (uint16_t)(1U)) goto L_06D3;
    if ((uint16_t)(loop_idx) != (uint16_t)(1U)) goto L_06D3;
    acc = (uint16_t)(1U);
    goto L_06D5;
L_06D3:
    acc = (uint16_t)(0U);
L_06D5:
    cur_val = (uint16_t)(acc);
L_06D8:
    acc = (uint16_t)(cur_val);
    (void)base;
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Execute subsystem operation (emit)
 * @address AD67:06E1 (phys 0xADD51, 97 bytes)
 * @strings "%1d"
 */
uint16_t gpib_sto_handle_operation_emit(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    cur_val = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
L_06F0:
    if ((int16_t)(src_off) >= (int16_t)(8U)) goto L_0714;
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(1U);
    acc = trampoline_b1_aae8_0009(acc, acc, src_off, acc, stack_seg);
    if ((uint16_t)(state_val) != (uint16_t)(0U)) goto L_0711;
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
L_0711:
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_06F0;
L_0714:
    acc = (uint16_t)(0x783U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = sprintf_a(acc, stack_seg, acc, 0xAD67U, cur_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = gpib_keyword_lookup(acc, stack_seg, mode_arg, flags_arg);
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Execute subsystem operation (send)
 * @address AD67:0790 (phys 0xADE00, 82 bytes)
 */
uint16_t gpib_sto_handle_operation_send(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAD67U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;

    src_off = (uint16_t)(0U);
L_0797:
    dst_off = (uint16_t)(src_off);
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xAD67U, (uint16_t)(dst_off + 0x228U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    if ((int16_t)(acc) < (int16_t)(0U)) goto L_07C5;
    acc = common_sys_db_update(dst_off, flags_arg, idx_arg, val_arg);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0797;
    acc = (uint16_t)(3U);
    goto L_07DE;
L_07C5:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x3BU));
    acc = gpib_sto_improper_internal_enumeration(dst_off, flags_arg, idx_arg, val_arg);
L_07DE:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Dispatch operation via switch jump table (config)
 * @address AD67:07E2 (phys 0xADE52, 342 bytes)
 */
uint16_t gpib_sto_dispatch_state_config(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAD67U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    (void)mode_arg;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    hi_word = (uint16_t)(stack_seg);
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(0x12CU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = common_sys_db_query(acc, stack_seg, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x18U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x18U) + 2U));
    tmp_word = (uint16_t)((uint16_t)(tmp_word) + 1U);
    mem_wr8(data_seg, dst_off, (uint8_t)(0x3AU));
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x22U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)(loop_idx);
    if ((uint16_t)(acc) <= (uint16_t)(4U)) goto L_0835;
    (void)state_val;
    return rom_far_call(0xAD67U, 0x091FU);
L_0835:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        default: break;
    }
    acc = (uint16_t)(0xD800U);
    SET_LO(base, (uint8_t)(LO_BYTE(base)) + (uint8_t)(HI_BYTE(acc)));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + 0x1U), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + 0x1U))) + (uint8_t)(HI_BYTE(hi_word))));
    if ((int8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + 0x1U))) < (int8_t)(0U)) return acc;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(0xA0U);
L_0851:
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = common_sys_db_query(acc, stack_seg, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x18U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x18U) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    (void)state_val;
    return rom_far_call(0xAD67U, 0x091FU);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(0x72U);
    goto L_0851;
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x22U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(2U);
    acc = (uint16_t)(0x22U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)(entry_off);
    base = (uint16_t)(0x127U);
    count = (uint16_t)(5U);
L_08AC:
    base = (uint16_t)((uint16_t)(base) + 1U);
    base = (uint16_t)((uint16_t)(base) + 1U);
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_08AC;
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(0xAD67U, base))) return acc;
    switch (acc >> 1U) {
        default: break;
    }
    (void)state_val;
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Execute subsystem operation (recv)
 * @address AD67:0938 (phys 0xADFA8, 123 bytes)
 */
uint16_t gpib_sto_handle_operation_recv(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAD67U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    hi_word = (uint16_t)(stack_seg);
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(0x134U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = common_sys_db_query(acc, stack_seg, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x18U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x18U) + 2U));
    tmp_word = (uint16_t)((uint16_t)(tmp_word) + 1U);
    mem_wr8(data_seg, dst_off, (uint8_t)(0x3AU));
    dst_off = (uint16_t)(mem_rd16(0xAD67U, 0x224U));
    data_seg = mem_rd16(0xAD67U, (uint16_t)(0x224U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_097A;
    acc = (uint16_t)(0x157U);
    goto L_097D;
L_097A:
    acc = (uint16_t)(0xCFU);
L_097D:
    loop_idx = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = common_sys_db_query(acc, stack_seg, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x18U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x18U) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, mode_arg, flags_arg);
    (void)state_val;
    (void)loop_idx;
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Compute 80287 floating-point parameter value (close)
 * @address AD67:09E0 (phys 0xAE050, 64 bytes)
 */
uint16_t gpib_sto_calc_fpu_value_close(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAD67U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    dst_off = (uint16_t)(mem_rd16(0xAD67U, 0x7AU));
    data_seg = mem_rd16(0xAD67U, (uint16_t)(0x7AU + 2U));
    fpu_wait();
    fpu_push(fpu_rd_f32(data_seg, dst_off));
    acc = fpu_push_double();
    acc = (uint16_t)(0x82U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_a(acc, stack_seg, acc, 0xAD67U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, mode_arg, flags_arg);
    return acc;
}

/**
 * @brief Gpib waveform/storage query: Process subsystem entry/record (stop)
 * @address AD67:0A20 (phys 0xAE090, 58 bytes)
 * @strings "ce %d"
 */
uint16_t gpib_sto_process_entry_stop(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAD67U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    dst_off = (uint16_t)(mem_rd16(0xAD67U, 0x7EU)); /* "ce %d  " */
    data_seg = mem_rd16(0xAD67U, (uint16_t)(0x7EU + 2U));
    acc = (uint16_t)(0x86U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_a(acc, stack_seg, acc, 0xAD67U, mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, mode_arg, flags_arg);
    return acc;
}

/**
 * @brief Gpib channel/slot query: Dispatch operation via switch jump table
 * @address AE0E:0000 (phys 0xAE0E0, 149 bytes)
 */
uint16_t gpib_chan_dispatch_state(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAE0EU;
    uint16_t extra_seg = 0xAE0EU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;

    src_off = (uint16_t)(0U);
L_0007:
    dst_off = (uint16_t)(src_off);
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xAE0EU, (uint16_t)(dst_off + 0xBEAU)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) goto L_0078;
    dst_off = (uint16_t)(mem_rd16(0xAE0EU, 0xBBCU));
    data_seg = mem_rd16(0xAE0EU, (uint16_t)(0xBBCU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) return acc;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0xDEU));
    if ((uint16_t)(acc) > (uint16_t)(0xFU)) return acc;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_0007;
        case 1U: goto L_0007;
        case 2U: goto L_0007;
        case 3U: goto L_0007;
        case 4U: goto L_0007;
        case 10U: goto L_0007;
        case 13U: goto L_0007;
        case 14U: goto L_0007;
        case 15U: goto L_0007;
        default: break;
    }
    extra_seg = (uint16_t)(0U);
    mem_wr8(data_seg, base, (uint8_t)((uint8_t)(mem_rd8(data_seg, base)) + (uint8_t)(LO_BYTE(acc))));
    mem_wr8(data_seg, base, (uint8_t)((uint8_t)(mem_rd8(data_seg, base)) + (uint8_t)(LO_BYTE(acc))));
    mem_wr8(data_seg, base, (uint8_t)((uint8_t)(mem_rd8(data_seg, base)) + (uint8_t)(LO_BYTE(acc))));
    mem_wr8(data_seg, base, (uint8_t)((uint8_t)(mem_rd8(data_seg, base)) + (uint8_t)(LO_BYTE(acc))));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off))) + (uint8_t)(LO_BYTE(base))));
    base = (uint16_t)(0U);
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off))) + (uint8_t)(LO_BYTE(base))));
    base = (uint16_t)(0U);
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off))) + (uint8_t)(LO_BYTE(base))));
    extra_seg = (uint16_t)(0U);
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off))) + (uint8_t)(LO_BYTE(base))));
    base = (uint16_t)(0U);
    mem_wr8(data_seg, base, (uint8_t)((uint8_t)(mem_rd8(data_seg, base)) + (uint8_t)(LO_BYTE(acc))));
    mem_wr8(data_seg, base, (uint8_t)((uint8_t)(mem_rd8(data_seg, base)) + (uint8_t)(LO_BYTE(acc))));
    mem_wr8(data_seg, base, (uint8_t)((uint8_t)(mem_rd8(data_seg, base)) + (uint8_t)(LO_BYTE(acc))));
    SET_HI(base, (uint8_t)(HI_BYTE(base)) + (uint8_t)(HI_BYTE(base)));
    if ((uint8_t)(HI_BYTE(base)) == 0U) return acc;
    acc = common_sys_db_update(mode_arg, flags_arg, idx_arg);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0007;
    acc = (uint16_t)(3U);
    goto L_0091;
L_0078:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xE9U));
    acc = gpib_sto_improper_internal_enumeration(dst_off, flags_arg, idx_arg, val_arg);
L_0091:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)extra_seg;
    return acc;
}

/**
 * @brief Gpib channel/slot query: Execute subsystem operation
 * @address AE0E:0095 (phys 0xAE175, 115 bytes)
 * @strings "%1d"
 */
uint16_t gpib_chan_handle_operation(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAE0EU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    (void)mode_arg;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    hi_word = (uint16_t)(stack_seg);
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(0xAE0EU, 0xBC0U));
    data_seg = mem_rd16(0xAE0EU, (uint16_t)(0xBC0U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_00BB;
    loop_idx = (uint16_t)(0x152U);
    goto L_00C0;
L_00BB:
    loop_idx = (uint16_t)(0x138U);
L_00C0:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = common_sys_db_query(acc, stack_seg, loop_idx, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(0xC1AU);
    acc = sprintf_a(tmp_word, state_val, acc, 0xAE0EU, mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    return acc;
}

/**
 * @brief Gpib channel/slot query: Execute subsystem operation (init)
 * @address AE0E:0108 (phys 0xAE1E8, 103 bytes)
 */
uint16_t gpib_chan_handle_operation_init(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAE0EU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    hi_word = (uint16_t)(stack_seg);
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(0xAE0EU, 0xBC4U));
    data_seg = mem_rd16(0xAE0EU, (uint16_t)(0xBC4U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_012A;
    src_off = (uint16_t)(0xCDU);
    goto L_013C;
L_012A:
    dst_off = (uint16_t)(mem_rd16(0xAE0EU, 0xBC0U));
    data_seg = mem_rd16(0xAE0EU, (uint16_t)(0xBC0U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0139;
    src_off = (uint16_t)(0x2CU);
    goto L_013C;
L_0139:
    src_off = (uint16_t)(0xD3U);
L_013C:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = common_sys_db_query(acc, stack_seg, src_off, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x18U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x18U) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, mode_arg, flags_arg);
    (void)state_val;
    return acc;
}

/**
 * @brief Gpib channel/slot query: Update compact parameter/status word
 * @address AE0E:016F (phys 0xAE24F, 34 bytes)
 */
uint16_t gpib_chan_set_param_word(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAE0EU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xCAU));
    acc = gpib_send_id_query(dst_off, flags_arg, idx_arg, val_arg);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    return acc;
}

/**
 * @brief Gpib channel/slot query: Execute subsystem operation (reset)
 * @address AE0E:0191 (phys 0xAE271, 172 bytes)
 */
uint16_t gpib_chan_handle_operation_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAE0EU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    (void)mode_arg;

    dst_off = (uint16_t)(mem_rd16(0xAE0EU, 0xBC0U));
    data_seg = mem_rd16(0xAE0EU, (uint16_t)(0xBC0U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_01B7;
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(1U);
    acc = (uint16_t)(4U);
    goto L_0206;
L_01B7:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU))) == (uint16_t)(0U)) goto L_01D9;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    if ((uint16_t)(acc) > (uint16_t)(8U)) goto L_01D9;
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xFFFFU));
    acc = common_rom_e93e_018d_fn(acc);
    state_val = (uint16_t)(acc);
    goto L_020F;
L_01D9:
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xFFFFU));
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0xAU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1FU);
L_0206:
    acc = trampoline_b1_aae8_0009(acc, acc, tmp_word, acc, stack_seg);
L_020F:
    acc = (uint16_t)(0xC1EU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_a(acc, stack_seg, acc, 0xAE0EU, state_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    return acc;
}

/**
 * @brief Gpib channel/slot query: Process subsystem entry/record
 * @address AE0E:023D (phys 0xAE31D, 60 bytes)
 */
uint16_t gpib_chan_process_entry(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAE0EU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    (void)mode_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = gpib_query_channel_slot(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    cur_val = (uint16_t)(acc);
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = gpib_keyword_lookup(mem_rd16(0xAE0EU, (uint16_t)(dst_off + 0xC0EU)), mem_rd16(0xAE0EU, (uint16_t)(dst_off + 0xC10U)), flags_arg, idx_arg);
    return acc;
}

/**
 * @brief Gpib channel/slot query: Compute 80287 floating-point parameter value
 * @address AE0E:0279 (phys 0xAE359, 253 bytes)
 */
uint16_t gpib_chan_calc_fpu_value(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAE0EU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    (void)mode_arg;

    loop_idx = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(0xAE0EU, 0xBC0U));
    data_seg = mem_rd16(0xAE0EU, (uint16_t)(0xBC0U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_02AD;
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(0xFU);
    acc = (uint16_t)(4U);
L_02A2:
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)), acc, stack_seg);
    goto L_0327;
L_02AD:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    if ((uint16_t)(acc) <= (uint16_t)(8U)) goto L_02E5;
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xFFFFU));
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0xAU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0x1FU);
    goto L_02A2;
L_02E5:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = gpib_query_channel_slot(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    if ((uint16_t)(acc) != (uint16_t)(2U)) goto L_0305;
    loop_idx = (uint16_t)(0U);
    fpu_wait();
    fpu_push(fpu_rd_f64(0xAE0EU, 0xBC8U));
    goto L_0323;
L_0305:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xFFFFU));
    { uint32_t prod = (uint32_t)acc * (uint32_t)(mem_rd16(0xAE0EU, 0xBD4U)); acc = (uint16_t)prod; hi_word = (uint16_t)(prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xAE0EU, 0xBD0U)));
    data_seg = (uint16_t)(mem_rd16(0xAE0EU, 0xBD2U));
    fpu_wait();
    fpu_push(fpu_rd_f64(data_seg, (uint16_t)(dst_off + 0x3AU)));
L_0323:
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x1EU), fpu_pop());
L_0327:
    if ((uint16_t)(loop_idx) == (uint16_t)(0U)) goto L_0342;
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x1EU)));
    acc = fpu_push_double(acc, state_val, acc, stack_seg);
    acc = common_rom_eeb5_0512_fn();
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x1EU), fpu_pop());
L_0342:
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x1EU)));
    acc = fpu_push_double();
    acc = (uint16_t)(0xC2AU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_a(acc, stack_seg, acc, 0xAE0EU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    (void)hi_word;
    return acc;
}

/**
 * @brief Gpib channel/slot query: Compute 80287 floating-point parameter value (init)
 * @address AE0E:0376 (phys 0xAE456, 127 bytes)
 */
uint16_t gpib_chan_calc_fpu_value_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAE0EU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    (void)mode_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = gpib_query_channel_slot(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_03A2;
    fpu_wait();
    fpu_push(fpu_rd_f64(0xAE0EU, 0xBD6U));
    fpu_wait();
    fpu_set_top(fpu_top() / fpu_rd_f64(0xAE0EU, 0xBDEU));
    fpu_wait();
    fpu_wr_f32(stack_seg, (uint16_t)(frame_bp - 0x18U), fpu_pop());
    goto L_03C1;
L_03A2:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xFFFFU));
    acc = (uint16_t)(0x18U);
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
L_03C1:
    fpu_wait();
    fpu_push(fpu_rd_f32(stack_seg, (uint16_t)(frame_bp - 0x18U)));
    acc = fpu_push_double();
    acc = (uint16_t)(0xC2EU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_a(acc, stack_seg, acc, 0xAE0EU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    return acc;
}

/**
 * @brief Gpib channel/slot query: Execute extended subsystem routine
 * @address AE0E:03F5 (phys 0xAE4D5, 223 bytes)
 */
uint16_t gpib_chan_exec_routine(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAE0EU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    (void)mode_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(0x84U)) goto L_0415;
    dst_off = (uint16_t)(mem_rd16(0xAE0EU, 0xBE6U));
    data_seg = mem_rd16(0xAE0EU, (uint16_t)(0xBE6U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xAU), (uint16_t)(acc));
L_0415:
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    hi_word = (uint16_t)(stack_seg);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(0xAE0EU, 0xBC0U));
    data_seg = mem_rd16(0xAE0EU, (uint16_t)(0xBC0U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0466;
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(0xCU);
    acc = (uint16_t)(4U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)), acc, stack_seg);
    acc = gpib_chan_dispatch_state_init(loop_idx);
    if ((uint16_t)(acc) == (uint16_t)(0x57U)) goto L_0493;
L_0455:
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x28U);
    acc = (uint16_t)(0x1CU);
    goto L_048A;
L_0466:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU))) == (uint16_t)(0U)) goto L_0455;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    if ((uint16_t)(acc) > (uint16_t)(8U)) goto L_0455;
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xFFFFU));
    acc = (uint16_t)(0x2DU);
    acc = (uint16_t)(0x23U);
L_048A:
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
L_0493:
    acc = gpib_chan_dispatch_state_init(loop_idx);
    entry_off = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = common_sys_db_query(acc, stack_seg, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    (void)cur_val;
    (void)entry_off;
    return acc;
}

/**
 * @brief Gpib channel/slot query: Compute 80287 floating-point parameter value (reset)
 * @address AE0E:04D4 (phys 0xAE5B4, 348 bytes)
 */
uint16_t gpib_chan_calc_fpu_value_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAE0EU;
    uint16_t extra_seg = 0xAE0EU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    (void)mode_arg;

    dst_off = (uint16_t)(mem_rd16(0xAE0EU, 0xBC0U));
    data_seg = mem_rd16(0xAE0EU, (uint16_t)(0xBC0U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0504;
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(0x10U);
    acc = (uint16_t)(4U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)), acc, stack_seg);
    goto L_05D4;
L_0504:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU))) == (uint16_t)(0U)) goto L_0568;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    if ((uint16_t)(acc) > (uint16_t)(8U)) goto L_0568;
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xFFFFU));
    { uint32_t prod = (uint32_t)acc * (uint32_t)(mem_rd16(0xAE0EU, 0xBD4U)); acc = (uint16_t)prod; hi_word = (uint16_t)(prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0xAE0EU, 0xBD0U)));
    hi_word = (uint16_t)(mem_rd16(0xAE0EU, 0xBD2U));
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x18U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x18U) + 2U));
    fpu_wait();
    fpu_push(fpu_rd_f64(data_seg, (uint16_t)(dst_off + 0x42U)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x20U), fpu_pop());
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = gpib_query_channel_slot(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_054D;
    goto L_05D4;
L_054D:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x18U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x18U) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2AU))) == (uint16_t)(0U)) goto L_05D4;
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x18U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x18U) + 2U));
    fpu_wait();
    fpu_push((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2CU))));
    fpu_wait();
    fpu_set_top(fpu_top() * fpu_rd_f64(extra_seg, (uint16_t)(src_off + 0x3AU)));
    fpu_wait();
    fpu_set_top(fpu_top() + fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x20U)));
    goto L_05D0;
L_0568:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xFFFFU));
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0xAU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(entry_off) != (uint16_t)(0U)) goto L_059E;
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(4U);
    acc = (uint16_t)(0x1FU);
    goto L_05B3;
L_059E:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xFFFFU));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x21U);
L_05B3:
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x2AU)));
    acc = fpu_push_double(acc, entry_off, acc, stack_seg);
    acc = common_rom_eeb5_072c_fn(entry_off);
L_05D0:
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x20U), fpu_pop());
L_05D4:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = gpib_query_channel_slot(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    if ((uint16_t)(acc) == (uint16_t)(2U)) goto L_05FC;
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x20U)));
    acc = fpu_push_double();
    acc = common_rom_eeb5_0512_fn();
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x20U), fpu_pop());
L_05FC:
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x20U)));
    acc = fpu_push_double();
    acc = (uint16_t)(0xC32U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_a(acc, stack_seg, acc, 0xAE0EU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    (void)state_val;
    (void)tmp_word;
    return acc;
}

/**
 * @brief Gpib channel/slot query: Execute extended subsystem routine (init)
 * @address AE0E:0630 (phys 0xAE710, 220 bytes)
 */
uint16_t gpib_chan_exec_routine_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAE0EU;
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
    if ((uint16_t)(acc) != (uint16_t)(0x85U)) goto L_0650;
    dst_off = (uint16_t)(mem_rd16(0xAE0EU, 0xBE6U));
    data_seg = mem_rd16(0xAE0EU, (uint16_t)(0xBE6U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xAU), (uint16_t)(acc));
L_0650:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    hi_word = (uint16_t)(stack_seg);
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(0xAE0EU, 0xBC0U));
    data_seg = mem_rd16(0xAE0EU, (uint16_t)(0xBC0U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_06A1;
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(0xBU);
    acc = (uint16_t)(4U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)), acc, stack_seg);
    acc = gpib_chan_dispatch_state_init(loop_idx);
    if ((uint16_t)(acc) == (uint16_t)(0x57U)) goto L_06CE;
L_0690:
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x29U);
    acc = (uint16_t)(0x1CU);
    goto L_06C5;
L_06A1:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU))) == (uint16_t)(0U)) goto L_0690;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    if ((uint16_t)(acc) > (uint16_t)(8U)) goto L_0690;
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xFFFFU));
    acc = (uint16_t)(0x1CU);
    acc = (uint16_t)(5U);
L_06C5:
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
L_06CE:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = gpib_chan_dispatch_state_init(loop_idx);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = common_sys_db_query(acc, stack_seg, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x18U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x18U) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    (void)state_val;
    return acc;
}

/**
 * @brief Gpib channel/slot query: Compute 80287 floating-point parameter value (setup)
 * @address AE0E:070C (phys 0xAE7EC, 355 bytes)
 */
uint16_t gpib_chan_calc_fpu_value_setup(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAE0EU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    (void)mode_arg;

    dst_off = (uint16_t)(mem_rd16(0xAE0EU, 0xBC0U));
    data_seg = mem_rd16(0xAE0EU, (uint16_t)(0xBC0U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0781;
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(8U);
    acc = (uint16_t)(4U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)), acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(0xBU);
    acc = (uint16_t)(4U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)), acc, stack_seg);
    acc = gpib_chan_dispatch_state_init(entry_off);
    if ((uint16_t)(acc) != (uint16_t)(0x57U)) goto L_076A;
    goto L_083B;
L_076A:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    fpu_wait();
    fpu_push(fpu_rd_f32(stack_seg, (uint16_t)(frame_bp - 0x18U)));
    acc = fpu_push_double(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    acc = common_rom_eeb5_061c_fn();
    goto L_0834;
L_0781:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU))) == (uint16_t)(0U)) goto L_07B0;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    if ((uint16_t)(acc) > (uint16_t)(8U)) goto L_07B0;
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xFFFFU));
    acc = (uint16_t)(8U);
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    goto L_0806;
L_07B0:
    acc = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xFFFFU));
    acc = common_rom_eeb5_0770_fn(acc, acc, stack_seg, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = common_rom_eeb5_07b2_fn(acc, stack_seg);
    loop_idx = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x1DU);
    acc = trampoline_b1_aae8_0009(acc, acc, loop_idx, acc, stack_seg);
    fpu_wait();
    fpu_push(fpu_rd_f32(stack_seg, (uint16_t)(frame_bp - 0xD6U)));
    fpu_wait();
    fpu_set_top(fpu_top() / fpu_rd_f64(0xAE0EU, 0xBDEU));
    fpu_wait();
    fpu_wr_f32(stack_seg, (uint16_t)(frame_bp - 0x18U), fpu_pop());
L_0806:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xFFFFU));
    acc = common_rom_fad2_00d3_fn(acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_083B;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xFFFFU));
    fpu_wait();
    fpu_push(fpu_rd_f32(stack_seg, (uint16_t)(frame_bp - 0x18U)));
    acc = fpu_push_double(acc);
    acc = common_rom_eeb5_05d8_fn();
L_0834:
    fpu_wait();
    fpu_wr_f32(stack_seg, (uint16_t)(frame_bp - 0x18U), fpu_pop());
L_083B:
    fpu_wait();
    fpu_push(fpu_rd_f32(stack_seg, (uint16_t)(frame_bp - 0x18U)));
    acc = fpu_push_double();
    acc = (uint16_t)(0xC36U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_a(acc, stack_seg, acc, 0xAE0EU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    return acc;
}

/**
 * @brief Gpib channel/slot query: Compute 80287 floating-point parameter value (config)
 * @address AE0E:086F (phys 0xAE94F, 329 bytes)
 */
uint16_t gpib_chan_calc_fpu_value_config(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAE0EU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    (void)mode_arg;

    dst_off = (uint16_t)(mem_rd16(0xAE0EU, 0xBC0U));
    data_seg = mem_rd16(0xAE0EU, (uint16_t)(0xBC0U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_08E4;
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(5U);
    acc = (uint16_t)(4U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)), acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(0xBU);
    acc = (uint16_t)(4U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)), acc, stack_seg);
    acc = gpib_chan_dispatch_state_init(entry_off);
    if ((uint16_t)(acc) != (uint16_t)(0x57U)) goto L_08CD;
    goto L_0984;
L_08CD:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    fpu_wait();
    fpu_push(fpu_rd_f32(stack_seg, (uint16_t)(frame_bp - 0x18U)));
    acc = fpu_push_double(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    acc = common_rom_eeb5_06e8_fn();
    goto L_097D;
L_08E4:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU))) == (uint16_t)(0U)) goto L_090A;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    if ((uint16_t)(acc) > (uint16_t)(8U)) goto L_090A;
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xFFFFU));
    acc = (uint16_t)(6U);
    acc = (uint16_t)(5U);
    goto L_0946;
L_090A:
    acc = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xFFFFU));
    acc = common_rom_eeb5_0770_fn(acc, acc, stack_seg, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = common_rom_eeb5_07b2_fn(acc, stack_seg);
    loop_idx = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1DU);
L_0946:
    acc = trampoline_b1_aae8_0009(acc, acc, loop_idx, acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xFFFFU));
    acc = common_rom_fad2_00d3_fn(acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0984;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xFFFFU));
    fpu_wait();
    fpu_push(fpu_rd_f32(stack_seg, (uint16_t)(frame_bp - 0x18U)));
    acc = fpu_push_double(acc, acc, acc, acc, stack_seg);
    acc = common_rom_eeb5_06a4_fn();
L_097D:
    fpu_wait();
    fpu_wr_f32(stack_seg, (uint16_t)(frame_bp - 0x18U), fpu_pop());
L_0984:
    fpu_wait();
    fpu_push(fpu_rd_f32(stack_seg, (uint16_t)(frame_bp - 0x18U)));
    acc = fpu_push_double();
    acc = (uint16_t)(0xC3AU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_a(acc, stack_seg, acc, 0xAE0EU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    return acc;
}

/**
 * @brief Gpib channel/slot query: Dispatch operation via switch jump table (init)
 * @address AE0E:0A09 (phys 0xAEAE9, 107 bytes)
 */
uint16_t gpib_chan_dispatch_state_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t data_seg = 0xAE0EU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(2U);
    acc = (uint16_t)(0x15U);
    acc = trampoline_b1_aae8_0009(acc, acc, mode_arg, acc, stack_seg);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(2U));
    if ((uint16_t)(acc) > (uint16_t)(7U)) goto L_0A69;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_0A4B;
        case 1U: goto L_0A50;
        case 2U: goto L_0A55;
        case 3U: goto L_0A5A;
        case 4U: goto L_0A69;
        case 5U: goto L_0A5F;
        case 6U: goto L_0A69;
        case 7U: goto L_0A64;
        default: break;
    }
    base = (uint16_t)((uint16_t)(base) - 1U);
    SET_LO(hi_word, (uint8_t)(LO_BYTE(hi_word)) | (uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off + 0xAU))));
    SET_LO(base, (uint8_t)(LO_BYTE(base)) | (uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off + 0xAU))));
    count = (uint16_t)((int16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + src_off))) * (int16_t)(0xA5FU));
    count = (uint16_t)((int16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + src_off))) * (int16_t)(0xA64U));
L_0A4B:
    src_off = (uint16_t)(0x16BU);
    goto L_0A6C;
L_0A50:
    src_off = (uint16_t)(0x112U);
    goto L_0A6C;
L_0A55:
    src_off = (uint16_t)(0x77U);
    goto L_0A6C;
L_0A5A:
    src_off = (uint16_t)(0xB8U);
    goto L_0A6C;
L_0A5F:
    src_off = (uint16_t)(0x121U);
    goto L_0A6C;
L_0A64:
    src_off = (uint16_t)(0x9BU);
    goto L_0A6C;
L_0A69:
    src_off = (uint16_t)(0x57U);
L_0A6C:
    acc = (uint16_t)(src_off);
    (void)count;
    return acc;
}

/**
 * @brief Gpib channel/slot query: Dispatch operation via switch jump table (reset)
 * @address AE0E:0A74 (phys 0xAEB54, 84 bytes)
 */
uint16_t gpib_chan_dispatch_state_reset(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAE0EU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    (void)mode_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0xDEU));
    if ((uint16_t)(acc) > (uint16_t)(2U)) return acc;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        default: break;
    }
    /* cwde  */
    SET_HI(acc, (uint8_t)(HI_BYTE(acc)) | (uint8_t)(LO_BYTE(cur_val)));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(HI_BYTE(base)));
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(0xEBU));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(0xC7U));
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(0xEBU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x46C7U));
    base = (uint16_t)((uint16_t)(base) + 1U);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(0x8CU));
    src_off = (uint16_t)((uint16_t)(src_off) - 1U);
    return acc;
}

/**
 * @brief Gpib channel/slot query: Compute 80287 floating-point parameter value (open)
 * @address AE0E:0AC8 (phys 0xAEBA8, 122 bytes)
 */
uint16_t gpib_chan_calc_fpu_value_open(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAE0EU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    (void)mode_arg;

    dst_off = (uint16_t)(mem_rd16(0xAE0EU, 0xBC0U));
    data_seg = mem_rd16(0xAE0EU, (uint16_t)(0xBC0U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0AEF;
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(0x14U);
    acc = (uint16_t)(4U);
    goto L_0B05;
L_0AEF:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xFFFFU));
    acc = (uint16_t)(0x2CU);
    acc = (uint16_t)(0x23U);
L_0B05:
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    fpu_wait();
    fpu_push(fpu_rd_f32(stack_seg, (uint16_t)(frame_bp - 0x18U)));
    acc = fpu_push_double(acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)), acc, stack_seg);
    acc = (uint16_t)(0xC46U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_a(acc, stack_seg, acc, 0xAE0EU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    return acc;
}

/**
 * @brief Gpib channel/slot query: Compute 80287 floating-point parameter value (close)
 * @address AE0E:0B42 (phys 0xAEC22, 122 bytes)
 */
uint16_t gpib_chan_calc_fpu_value_close(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAE0EU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    (void)mode_arg;

    dst_off = (uint16_t)(mem_rd16(0xAE0EU, 0xBC0U));
    data_seg = mem_rd16(0xAE0EU, (uint16_t)(0xBC0U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0B69;
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(0x13U);
    acc = (uint16_t)(4U);
    goto L_0B7F;
L_0B69:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xFFFFU));
    acc = (uint16_t)(0x2AU);
    acc = (uint16_t)(0x23U);
L_0B7F:
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    fpu_wait();
    fpu_push(fpu_rd_f32(stack_seg, (uint16_t)(frame_bp - 0x18U)));
    acc = fpu_push_double(acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)), acc, stack_seg);
    acc = (uint16_t)(0xC4AU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_a(acc, stack_seg, acc, 0xAE0EU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    return acc;
}

/**
 * @brief Gpib channel/slot query: Execute subsystem operation (setup)
 * @address AE0E:0C50 (phys 0xAED30, 94 bytes)
 */
uint16_t gpib_chan_handle_operation_setup(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAE0EU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;

    src_off = (uint16_t)(0U);
L_0C57:
    dst_off = (uint16_t)(src_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xAE0EU, (uint16_t)(dst_off + 0x2C8U)));
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) goto L_0C91;
    base = (uint16_t)(src_off);
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(0xAE0EU, (uint16_t)(base + 0x2C8U)));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    acc = common_sys_db_update(dst_off, flags_arg, idx_arg, val_arg);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0C8E;
    acc = (uint16_t)(3U);
    goto L_0CAA;
L_0C8E:
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_0C57;
L_0C91:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x7FU));
    acc = gpib_sto_improper_internal_enumeration(dst_off, flags_arg, idx_arg, val_arg);
L_0CAA:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    return acc;
}

/**
 * @brief Gpib channel/slot query: Dispatch operation via switch jump table (setup)
 * @address AE0E:0CAE (phys 0xAED8E, 188 bytes)
 */
uint16_t gpib_chan_dispatch_state_setup(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAE0EU;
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

    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    hi_word = (uint16_t)(stack_seg);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xFFFFU));
    acc = (uint16_t)(0x18U);
    acc = (uint16_t)(0x21U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xFFFFU));
    acc = (uint16_t)(0xCU);
    acc = (uint16_t)(0x21U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)(entry_off);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(3U));
    if ((uint16_t)(acc) > (uint16_t)(2U)) goto L_0D27;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        default: break;
    }
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(LO_BYTE(hi_word)));
    SET_LO(count, (uint8_t)(LO_BYTE(count)) + (uint8_t)(LO_BYTE(count)));
    SET_HI(base, (uint8_t)(HI_BYTE(base)) + (uint8_t)(LO_BYTE(acc)));
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    /* salc  */
    fpu_wait(); /* fiadd word ptr [bp + si] */
    goto L_0D2C;
    saved_val = (uint16_t)(0x2E1U);
    goto L_0D2C;
L_0D27:
    saved_val = (uint16_t)(0x2E4U);
L_0D2C:
    entry_seg = (uint16_t)(0xAE0EU);
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x20U)));
    acc = fpu_push_double(saved_val, entry_seg);
    acc = (uint16_t)(0x2E7U);
    acc = sprintf_a(state_val, cur_val, acc, 0xAE0EU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = gpib_keyword_lookup(acc, stack_seg, flags_arg, idx_arg);
    return acc;
}

/**
 * @brief Gpib channel/slot query: Execute subsystem operation (config)
 * @address AE0E:0D6A (phys 0xAEE4A, 129 bytes)
 */
uint16_t gpib_chan_handle_operation_config(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAE0EU;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    cur_val = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
L_0D79:
    dst_off = (uint16_t)(mem_rd16(0xAE0EU, 0x2C4U));
    data_seg = mem_rd16(0xAE0EU, (uint16_t)(0x2C4U + 2U));
    if ((int16_t)(src_off) >= (int16_t)(mem_rd16(data_seg, dst_off))) goto L_0DBD;
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(1U);
    acc = trampoline_b1_aae8_0009(acc, acc, src_off, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0xAU);
    acc = trampoline_b1_aae8_0009(acc, acc, src_off, acc, stack_seg);
    if ((uint16_t)(state_val) != (uint16_t)(0U)) goto L_0DBA;
    if ((uint16_t)(tmp_word) != (uint16_t)(1U)) goto L_0DBA;
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
L_0DBA:
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_0D79;
L_0DBD:
    acc = (uint16_t)(0x2EEU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = sprintf_a(acc, stack_seg, acc, 0xAE0EU, cur_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = gpib_keyword_lookup(acc, stack_seg, mode_arg, flags_arg);
    return acc;
}

/**
 * @brief Gpib channel/slot query: Execute extended subsystem routine (reset)
 * @address AE0E:0DEB (phys 0xAEECB, 297 bytes)
 */
uint16_t gpib_chan_exec_routine_reset(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAE0EU;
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

    cur_val = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
L_0DFA:
    dst_off = (uint16_t)(mem_rd16(0xAE0EU, 0x2C4U));
    data_seg = mem_rd16(0xAE0EU, (uint16_t)(0x2C4U + 2U));
    if ((int16_t)(src_off) < (int16_t)(mem_rd16(data_seg, dst_off))) goto L_0E06;
    goto L_0EC1;
L_0E06:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(1U);
    acc = trampoline_b1_aae8_0009(acc, acc, src_off, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0xAU);
    acc = trampoline_b1_aae8_0009(acc, acc, src_off, acc, stack_seg);
    if ((uint16_t)(state_val) == (uint16_t)(0U)) goto L_0E38;
    goto L_0EBD;
L_0E38:
    if ((uint16_t)(tmp_word) != (uint16_t)(1U)) goto L_0EBD;
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    hi_word = (uint16_t)(stack_seg);
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    if ((int16_t)(cur_val) <= (int16_t)(0U)) goto L_0E63;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x14U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x14U) + 2U));
    entry_seg = (uint16_t)((uint16_t)(entry_seg) + 1U);
    SET_LO(acc, LO_BYTE(work_word));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    dst_off = (uint16_t)(entry_seg);
    entry_seg = (uint16_t)((uint16_t)(entry_seg) + 1U);
    mem_wr8(data_seg, dst_off, (uint8_t)(0x2CU));
L_0E63:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(0x175U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = common_sys_db_query(acc, stack_seg, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    acc = (uint16_t)(src_off);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)(0x2F2U);
    acc = common_sprintf_fmt(entry_seg, entry_off, acc, 0xAE0EU, acc);
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x14U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x14U) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off - 0x1U)));
    SET_LO(work_word, LO_BYTE(acc));
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = gpib_keyword_lookup(acc, stack_seg, mode_arg, flags_arg);
    saved_val = (uint16_t)(acc);
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0F0E;
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
L_0EBD:
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_0DFA;
L_0EC1:
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_0EF1;
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    hi_word = (uint16_t)(stack_seg);
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(0x66U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = common_sys_db_query(acc, stack_seg, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x14U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x14U) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    goto L_0EFB;
L_0EF1:
    SET_LO(acc, LO_BYTE(work_word));
    SET_LO(loop_idx, LO_BYTE(acc));
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0xFU), (uint8_t)(0U));
L_0EFB:
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = gpib_keyword_lookup(acc, stack_seg, mode_arg, flags_arg);
L_0F0E:
    (void)saved_val;
    return acc;
}
