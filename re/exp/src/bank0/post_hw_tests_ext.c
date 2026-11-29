/**
 * @file post_hw_tests_ext.c
 * @brief Tektronix 11801 Executive Processor (EXP Bank 0) — POST & Hardware Self-Tests.
 *
 * Idiomatic C99 reconstruction of all POST and hardware self-test routines in
 * ROM 0x82B50..0x8D85F (complements post_hw_tests.c):
 *   - Non-banked (0x3C000) & 4x64 KiB banked (0x20000) NVRAM (0xDEAD/0x2152)
 *   - 8254 PIT 2/6 MHz & wait-state/DIAGNSIG(L)/RAS gating (0x3200/0x8004/0x8020 -> INT 0x39)
 *   - Siemens SAB82258A ADMA Ch0 Command Block & GCR (0x0A00..0x0A22 -> INT 0x2E)
 *   - Intel 8279 Sensor Matrix / Display RAM & IRDIS(L) (0x3300/0x3302/0x3400 -> INT 0x24)
 *   - VLSI VF4157RC SDI ASIC knob quadrature test clock (0x2028/0x203A/0x203C -> INT 0x2C)
 *   - Intersil ICM7170 RTC (0x3700..0x3722 -> INT 0x3E) & SAR Temp DAC/Comp (0x3900)
 *   - Intel 8255A Centronics PC4 loopback & INTEA (0x6200..0x6206 -> INT 0x26)
 *   - Signetics SCN2681 DUART 3-byte RX FIFO overrun & baud loopback (0x4200..0x421E -> INT 0x3C)
 *   - A15 MMU Gate Array U210 MA[7:0] mux / 5-level arbitrator / DTalk & RAG strobes (0x1800..0x1980)
 *   - A16 WCA min/max vector compressor, comparators & saturating adder (0x1000..0x1008)
 *
 * Functions reconstructed in this module: 177
 */

#include "bank0_internal.h"

/**
 * @brief Diagnostic screen: Copy/measure string field
 * @address 82B5:0104 (phys 0x82C54, 61 bytes)
 */
uint16_t diag_scr_copy_text_field(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x82B5U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;

    acc = str_copy(mode_arg, flags_arg, idx_arg, val_arg);
    acc = str_len(mode_arg, flags_arg);
    mode_arg = (uint16_t)((uint16_t)(mode_arg) + (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x20U));
    mode_arg = (uint16_t)((uint16_t)(mode_arg) + 1U);
    acc = (uint16_t)(mode_arg);
    hi_word = (uint16_t)(flags_arg);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)hi_word;
    (void)src_off;
    return acc;
}

/**
 * @brief Diagnostic screen: Copy/measure string field (init)
 * @address 82B5:0141 (phys 0x82C91, 113 bytes)
 */
uint16_t diag_scr_copy_text_field_init(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x82B5U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    acc = str_len(mode_arg, flags_arg);
    cur_val = (uint16_t)(acc);
    state_val = (uint16_t)(0U);
L_015F:
    acc = (uint16_t)(state_val);
    if ((int16_t)(acc) >= (int16_t)(cur_val)) goto L_0176;
    dst_off = (uint16_t)(mem_rd16(0x82B5U, 0x2E0U));
    data_seg = mem_rd16(0x82B5U, (uint16_t)(0x2E0U + 2U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x20U));
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
    goto L_015F;
L_0176:
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((int16_t)(dst_off) >> ((1U) & 0x1FU));
    acc = (uint16_t)(0x1BU);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(dst_off));
    tmp_word = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x82B5U, 0x2E0U));
    hi_word = (uint16_t)(mem_rd16(0x82B5U, 0x2E2U));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(tmp_word));
    acc = str_copy(acc, hi_word, mode_arg, flags_arg);
    acc = (uint16_t)(3U);
    acc = dmm_copy_text_field_init(acc);
    return acc;
}

/**
 * @brief Diagnostic screen: Process subsystem entry/record
 * @address 82B5:01B2 (phys 0x82D02, 40 bytes)
 */
uint16_t diag_scr_process_entry(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2E4U);
    acc = diag_draw_polygons(acc, 0x82B5U, acc, acc);
    acc = diag_scr_copy_text_field_init(mode_arg, flags_arg);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Diagnostic screen: Execute extended subsystem routine
 * @address 82B5:01DA (phys 0x82D2A, 211 bytes)
 */
uint16_t diag_scr_exec_routine(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x82B5U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    uint16_t saved_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = dfw_process_entry_init(mode_arg, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = dfw_handle_operation_init(mode_arg, flags_arg, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = dfw_handle_operation(mode_arg, flags_arg, idx_arg, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = dfw_handle_operation_config(mode_arg, flags_arg, idx_arg, val_arg, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = diag_scr_copy_text_field(acc, stack_seg, acc, stack_seg);
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = diag_scr_copy_text_field(entry_seg, hi_word, acc, stack_seg);
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = diag_scr_copy_text_field(entry_seg, hi_word, acc, stack_seg);
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = diag_scr_copy_text_field(entry_seg, hi_word, acc, stack_seg);
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    entry_seg = (uint16_t)((uint16_t)(entry_seg) - 1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4AU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4AU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = diag_scr_copy_text_field_init(acc, stack_seg);
    (void)entry_off;
    return acc;
}

/**
 * @brief Diagnostic screen: Process subsystem entry/record (init)
 * @address 82B5:02AD (phys 0x82DFD, 46 bytes)
 */
uint16_t diag_scr_process_entry_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2E4U);
    acc = diag_draw_polygons(acc, 0x82B5U, acc, acc);
    acc = diag_scr_exec_routine(mode_arg, flags_arg, idx_arg, val_arg);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Diagnostic screen: Process subsystem entry/record (reset)
 * @address 82E5:0000 (phys 0x82E50, 54 bytes)
 */
uint16_t diag_scr_process_entry_reset(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = common_rom_f5f3_0b73_fn();
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0021;
    acc = (uint16_t)(6U);
    acc = common_rom_f5f3_0ab2_fn(acc);
    acc = common_rom_f5f3_0b4f_fn();
    goto L_0032;
L_0021:
    acc = (uint16_t)(6U);
    acc = common_rom_f5f3_0a17_fn(acc);
    acc = common_rom_f5f3_0b61_fn();
L_0032:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Diagnostic screen: Execute extended subsystem routine (init)
 * @address 82E9:0000 (phys 0x82E90, 265 bytes)
 */
uint16_t diag_scr_exec_routine_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x82E9U;
    uint16_t extra_seg = 0x82E9U;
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
    (void)idx_arg;
    (void)val_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    SET_LO(count, 4U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x82E9U, 0x10AU)));
    hi_word = (uint16_t)(mem_rd16(0x82E9U, 0x10CU));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0xCU))));
    match_flag = (uint16_t)(acc);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x82E9U, 0x112U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x82E9U, 0x10EU)));
    hi_word = (uint16_t)(mem_rd16(0x82E9U, 0x110U));
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x1EU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x1EU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x12U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0xDU))));
    retry_cnt = (uint16_t)(acc);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x82E9U, 0x118U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x82E9U, 0x114U)));
    hi_word = (uint16_t)(mem_rd16(0x82E9U, 0x116U));
    work_word = (uint16_t)(acc);
    saved_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x16U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x16U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x22U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x22U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) > (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x10U)))) goto L_007F;
    goto L_0103;
L_007F:
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x12U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x1EU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x1EU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) <= (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0xFU)))) goto L_0103;
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
L_0097:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) <= (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0xEU)))) goto L_00E2;
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
L_00AB:
    state_val = (uint16_t)((uint16_t)(state_val) + (uint16_t)(0x10U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((int16_t)(acc) > (int16_t)(8U)) goto L_00C4;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0xBU))) == (uint8_t)(0x4EU)) goto L_00AB;
L_00C4:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((int16_t)(acc) <= (int16_t)(8U)) goto L_00E2;
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    acc = (uint16_t)(mem_rd16(0x82E9U, 0x10AU));
    hi_word = (uint16_t)(mem_rd16(0x82E9U, 0x10CU));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
L_00E2:
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = dfw_handle_operation_init(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), acc, stack_seg);
    SET_LO(acc, LO_BYTE(tmp_word));
    SET_HI(acc, 0U);
    if ((uint16_t)(acc) != (uint16_t)(cmd_arg)) goto L_0097;
L_0103:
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
 * @brief Diagnostic screen: Update compact parameter/status word
 * @address 82E9:0120 (phys 0x82FB0, 35 bytes)
 */
uint16_t diag_scr_set_param_word(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;
    (void)flags_arg;

    acc = (uint16_t)(8U);
    acc = (uint16_t)(2U);
    acc = (uint16_t)(0x200U);
    acc = diag_scr_exec_routine_reset(acc, acc, acc, mode_arg);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Diagnostic screen: Update compact parameter/status word (init)
 * @address 82E9:0143 (phys 0x82FD3, 35 bytes)
 */
uint16_t diag_scr_set_param_word_init(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;
    (void)flags_arg;

    acc = (uint16_t)(8U);
    acc = (uint16_t)(2U);
    acc = (uint16_t)(0x400U);
    acc = diag_scr_exec_routine_reset(acc, acc, acc, mode_arg);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Diagnostic screen: Update compact parameter/status word (reset)
 * @address 82E9:0166 (phys 0x82FF6, 35 bytes)
 */
uint16_t diag_scr_set_param_word_reset(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;
    (void)flags_arg;

    acc = (uint16_t)(8U);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0x3100U);
    acc = diag_scr_exec_routine_reset(acc, acc, acc, mode_arg);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Diagnostic screen: Update compact parameter/status word (setup)
 * @address 82E9:0189 (phys 0x83019, 35 bytes)
 */
uint16_t diag_scr_set_param_word_setup(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;
    (void)flags_arg;

    acc = (uint16_t)(0x10U);
    acc = (uint16_t)(8U);
    acc = (uint16_t)(0xA00U);
    acc = diag_scr_exec_routine_reset(acc, acc, acc, mode_arg);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Diagnostic screen: Update compact parameter/status word (config)
 * @address 8302:001C (phys 0x8303C, 35 bytes)
 */
uint16_t diag_scr_set_param_word_config(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;
    (void)flags_arg;

    acc = (uint16_t)(8U);
    acc = (uint16_t)(4U);
    acc = (uint16_t)(0x4100U);
    acc = diag_scr_exec_routine_reset(acc, acc, acc, mode_arg);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Diagnostic screen: Update compact parameter/status word (open)
 * @address 8302:003F (phys 0x8305F, 35 bytes)
 */
uint16_t diag_scr_set_param_word_open(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;
    (void)flags_arg;

    acc = (uint16_t)(8U);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0x6200U);
    acc = diag_scr_exec_routine_reset(acc, acc, acc, mode_arg);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Diagnostic screen: Update compact parameter/status word (close)
 * @address 8302:0062 (phys 0x83082, 35 bytes)
 */
uint16_t diag_scr_set_param_word_close(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;
    (void)flags_arg;

    acc = (uint16_t)(0x10U);
    acc = (uint16_t)(7U);
    acc = (uint16_t)(0x1800U);
    acc = diag_scr_exec_routine_reset(acc, acc, acc, mode_arg);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Diagnostic screen: Update compact parameter/status word (start)
 * @address 8302:0085 (phys 0x830A5, 35 bytes)
 */
uint16_t diag_scr_set_param_word_start(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;
    (void)flags_arg;

    acc = (uint16_t)(8U);
    acc = (uint16_t)(6U);
    acc = (uint16_t)(0x3700U);
    acc = diag_scr_exec_routine_reset(acc, acc, acc, mode_arg);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Diagnostic screen: Execute extended subsystem routine (reset)
 * @address 830D:0000 (phys 0x830D0, 260 bytes)
 */
uint16_t diag_scr_exec_routine_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x830DU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    (void)val_arg;

    acc = (uint16_t)(mode_arg);
    hi_word = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x10U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x10U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(hi_word));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(0U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x20U));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xA000U);
    acc = io_out16(acc, acc);
    state_val = (uint16_t)(0U);
L_0037:
    acc = (uint16_t)(state_val);
    if ((uint16_t)(acc) >= (uint16_t)(flags_arg)) goto L_0066;
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x830DU, 0x104U)));
    data_seg = (uint16_t)(mem_rd16(0x830DU, 0x106U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mode_arg));
    acc = io_in16_ptr(acc, acc, stack_seg);
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
    goto L_0037;
L_0066:
    state_val = (uint16_t)(0U);
L_006B:
    acc = (uint16_t)(state_val);
    if ((uint16_t)(acc) >= (uint16_t)(flags_arg)) goto L_0098;
    acc = (uint16_t)(0U);
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x830DU, 0x104U)));
    data_seg = (uint16_t)(mem_rd16(0x830DU, 0x106U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mode_arg));
    acc = io_out16(acc, acc);
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
    goto L_006B;
L_0098:
    state_val = (uint16_t)(0U);
L_009D:
    acc = (uint16_t)(state_val);
    if ((uint16_t)(acc) >= (uint16_t)(flags_arg)) goto L_00EF;
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x830DU, 0x104U)));
    data_seg = (uint16_t)(mem_rd16(0x830DU, 0x106U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mode_arg));
    loop_idx = (uint16_t)(acc);
    cur_val = (uint16_t)(0U);
L_00C1:
    acc = (uint16_t)(cur_val);
    if ((uint16_t)(acc) >= (uint16_t)(idx_arg)) goto L_00EA;
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x830DU, 0x104U)));
    data_seg = (uint16_t)(mem_rd16(0x830DU, 0x106U));
    acc = io_out16(loop_idx, mem_rd16(data_seg, dst_off));
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_00C1;
L_00EA:
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
    goto L_009D;
L_00EF:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xA000U);
    acc = io_out16(acc, acc);
    return acc;
}

/**
 * @brief Diagnostic timer: Execute subsystem operation
 * @address 8326:0000 (phys 0x83260, 185 bytes)
 */
uint16_t diag_tmr_handle_operation(void)
{
    uint16_t acc = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x8004U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x8020U);
    acc = io_out8(acc, acc);
    cur_val = (uint16_t)(0U);
L_0029:
    if ((int16_t)(cur_val) >= (int16_t)(8U)) goto L_0044;
    acc = (uint16_t)(0x60U);
    acc = (uint16_t)(0x200U);
    acc = io_out8(acc, acc);
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_0029;
L_0044:
    cur_val = (uint16_t)(0U);
L_0049:
    if ((int16_t)(cur_val) >= (int16_t)(8U)) goto L_0064;
    acc = (uint16_t)(0x60U);
    acc = (uint16_t)(0x400U);
    acc = io_out8(acc, acc);
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_0049;
L_0064:
    cur_val = (uint16_t)(0U);
L_0069:
    if ((int16_t)(cur_val) >= (int16_t)(8U)) goto L_0084;
    acc = (uint16_t)(0x60U);
    acc = (uint16_t)(0x900U);
    acc = io_out8(acc, acc);
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_0069;
L_0084:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x3200U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0x70U);
    acc = (uint16_t)(0x3106U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xB0U);
    acc = (uint16_t)(0x3106U);
    acc = io_out8(acc, acc);
    return acc;
}

/**
 * @brief Diagnostic timer: Read/return compact state flag or constant
 * @address 8331:000A (phys 0x8331A, 12 bytes)
 */
uint16_t diag_tmr_get_state_flag(void)
{
    uint16_t acc = 0U;

    int_enable();
    return acc;
}

/**
 * @brief Post memory/bus test: Read/return compact state flag or constant
 * @address 8332:0006 (phys 0x83326, 12 bytes)
 */
uint16_t post_mem_get_state_flag(void)
{
    uint16_t acc = 0U;

    (void)int_disable();
    return acc;
}

/**
 * @brief Post memory/bus test: Process subsystem entry/record
 * @address 8332:0020 (phys 0x83340, 67 bytes)
 */
uint16_t post_mem_process_entry(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8332U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(1U);
    acc = (uint16_t)(0xC000U);
    acc = (uint16_t)(0U);
    acc = common_rom_e1d4_0000_fn(mode_arg, flags_arg, acc, acc, acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x30U)) goto L_005F;
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0xC000U);
    acc = (uint16_t)(0U);
    acc = common_post_log_result(dst_off, flags_arg, acc, acc, acc);
L_005F:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    return acc;
}

/**
 * @brief Post memory/bus test: Process subsystem entry/record (init)
 * @address 8332:0063 (phys 0x83383, 67 bytes)
 */
uint16_t post_mem_process_entry_init(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8332U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(1U);
    acc = (uint16_t)(0xA000U);
    acc = (uint16_t)(0U);
    acc = common_rom_e1d4_0000_fn(mode_arg, flags_arg, acc, acc, acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x30U)) goto L_00A2;
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0xA000U);
    acc = (uint16_t)(0U);
    acc = common_post_log_result(dst_off, flags_arg, acc, acc, acc);
L_00A2:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    return acc;
}

/**
 * @brief Post memory/bus test: Process subsystem entry/record (reset)
 * @address 8332:00A6 (phys 0x833C6, 67 bytes)
 */
uint16_t post_mem_process_entry_reset(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8332U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x8000U);
    acc = (uint16_t)(0U);
    acc = common_rom_e1d4_0000_fn(mode_arg, flags_arg, acc, acc, acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x30U)) goto L_00E5;
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x8000U);
    acc = (uint16_t)(0U);
    acc = common_post_log_result(dst_off, flags_arg, acc, acc, acc);
L_00E5:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    return acc;
}

/**
 * @brief Post memory/bus test: Process subsystem entry/record (setup)
 * @address 8332:00E9 (phys 0x83409, 65 bytes)
 */
uint16_t post_mem_process_entry_setup(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8332U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xC000U);
    acc = (uint16_t)(0U);
    acc = common_rom_e1d4_0000_fn(mode_arg, flags_arg, acc, acc, acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x30U)) goto L_0126;
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xC000U);
    acc = (uint16_t)(0U);
    acc = common_post_log_result(dst_off, flags_arg, acc, acc, acc);
L_0126:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    return acc;
}

/**
 * @brief Post memory/bus test: Process subsystem entry/record (config)
 * @address 8332:012A (phys 0x8344A, 65 bytes)
 */
uint16_t post_mem_process_entry_config(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8332U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xA000U);
    acc = (uint16_t)(0U);
    acc = common_rom_e1d4_0000_fn(mode_arg, flags_arg, acc, acc, acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x30U)) goto L_0167;
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xA000U);
    acc = (uint16_t)(0U);
    acc = common_post_log_result(dst_off, flags_arg, acc, acc, acc);
L_0167:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    return acc;
}

/**
 * @brief Post memory/bus test: Process subsystem entry/record (open)
 * @address 8332:0170 (phys 0x83490, 67 bytes)
 */
uint16_t post_mem_process_entry_open(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8332U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(1U);
    acc = (uint16_t)(0xC000U);
    acc = (uint16_t)(1U);
    acc = common_rom_e1d4_0000_fn(mode_arg, flags_arg, acc, acc, acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x30U)) goto L_01AF;
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0xC000U);
    acc = (uint16_t)(1U);
    acc = common_post_log_result(dst_off, flags_arg, acc, acc, acc);
L_01AF:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    return acc;
}

/**
 * @brief Post memory/bus test: Process subsystem entry/record (close)
 * @address 8332:01B3 (phys 0x834D3, 67 bytes)
 */
uint16_t post_mem_process_entry_close(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8332U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(1U);
    acc = (uint16_t)(0xA000U);
    acc = (uint16_t)(1U);
    acc = common_rom_e1d4_0000_fn(mode_arg, flags_arg, acc, acc, acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x30U)) goto L_01F2;
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0xA000U);
    acc = (uint16_t)(1U);
    acc = common_post_log_result(dst_off, flags_arg, acc, acc, acc);
L_01F2:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    return acc;
}

/**
 * @brief Post memory/bus test: Process subsystem entry/record (start)
 * @address 8332:01F6 (phys 0x83516, 67 bytes)
 */
uint16_t post_mem_process_entry_start(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8332U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x8000U);
    acc = (uint16_t)(1U);
    acc = common_rom_e1d4_0000_fn(mode_arg, flags_arg, acc, acc, acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x30U)) goto L_0235;
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x8000U);
    acc = (uint16_t)(1U);
    acc = common_post_log_result(dst_off, flags_arg, acc, acc, acc);
L_0235:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    return acc;
}

/**
 * @brief Post memory/bus test: Process subsystem entry/record (stop)
 * @address 8332:0239 (phys 0x83559, 65 bytes)
 */
uint16_t post_mem_process_entry_stop(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8332U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xC000U);
    acc = (uint16_t)(1U);
    acc = common_rom_e1d4_0000_fn(mode_arg, flags_arg, acc, acc, acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x30U)) goto L_0276;
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xC000U);
    acc = (uint16_t)(1U);
    acc = common_post_log_result(dst_off, flags_arg, acc, acc, acc);
L_0276:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    return acc;
}

/**
 * @brief Post memory/bus test: Process subsystem entry/record (update)
 * @address 8332:027A (phys 0x8359A, 65 bytes)
 */
uint16_t post_mem_process_entry_update(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8332U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xA000U);
    acc = (uint16_t)(1U);
    acc = common_rom_e1d4_0000_fn(mode_arg, flags_arg, acc, acc, acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x30U)) goto L_02B7;
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xA000U);
    acc = (uint16_t)(1U);
    acc = common_post_log_result(dst_off, flags_arg, acc, acc, acc);
L_02B7:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    return acc;
}

/**
 * @brief Post memory/bus test: Process subsystem entry/record (refresh)
 * @address 8332:02C0 (phys 0x835E0, 71 bytes)
 */
uint16_t post_mem_process_entry_refresh(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8332U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(1U);
    acc = (uint16_t)(0xC000U);
    acc = (uint16_t)(0U);
    acc = common_rom_e1d4_0000_fn(mode_arg, flags_arg, acc, acc, acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x30U)) goto L_0303;
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0xDAU);
    acc = (uint16_t)(0xC000U);
    acc = (uint16_t)(0xCU);
    acc = common_post_step_status(dst_off, flags_arg, acc, acc, acc, acc);
L_0303:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    return acc;
}

/**
 * @brief Post memory/bus test: Process subsystem entry/record (apply)
 * @address 8332:0307 (phys 0x83627, 71 bytes)
 */
uint16_t post_mem_process_entry_apply(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8332U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(1U);
    acc = (uint16_t)(0xA000U);
    acc = (uint16_t)(0U);
    acc = common_rom_e1d4_0000_fn(mode_arg, flags_arg, acc, acc, acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x30U)) goto L_034A;
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0xBAU);
    acc = (uint16_t)(0xA000U);
    acc = (uint16_t)(0xCU);
    acc = common_post_step_status(dst_off, flags_arg, acc, acc, acc, acc);
L_034A:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    return acc;
}

/**
 * @brief Post memory/bus test: Process subsystem entry/record (commit)
 * @address 8332:034E (phys 0x8366E, 71 bytes)
 */
uint16_t post_mem_process_entry_commit(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8332U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x8000U);
    acc = (uint16_t)(0U);
    acc = common_rom_e1d4_0000_fn(mode_arg, flags_arg, acc, acc, acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x30U)) goto L_0391;
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x9AU);
    acc = (uint16_t)(0x8000U);
    acc = (uint16_t)(0xCU);
    acc = common_post_step_status(dst_off, flags_arg, acc, acc, acc, acc);
L_0391:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    return acc;
}

/**
 * @brief Post memory/bus test: Process subsystem entry/record (sync)
 * @address 8332:0395 (phys 0x836B5, 69 bytes)
 */
uint16_t post_mem_process_entry_sync(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8332U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xC000U);
    acc = (uint16_t)(0U);
    acc = common_rom_e1d4_0000_fn(mode_arg, flags_arg, acc, acc, acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x30U)) goto L_03D6;
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xD8U);
    acc = (uint16_t)(0xC000U);
    acc = (uint16_t)(0xCU);
    acc = common_post_step_status(dst_off, flags_arg, acc, acc, acc, acc);
L_03D6:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    return acc;
}

/**
 * @brief Post memory/bus test: Process subsystem entry/record (flush)
 * @address 8332:03DA (phys 0x836FA, 69 bytes)
 */
uint16_t post_mem_process_entry_flush(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8332U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xA000U);
    acc = (uint16_t)(0U);
    acc = common_rom_e1d4_0000_fn(mode_arg, flags_arg, acc, acc, acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x30U)) goto L_041B;
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xB8U);
    acc = (uint16_t)(0xA000U);
    acc = (uint16_t)(0xCU);
    acc = common_post_step_status(dst_off, flags_arg, acc, acc, acc, acc);
L_041B:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    return acc;
}

/**
 * @brief Post memory/bus test: Process subsystem entry/record (clear)
 * @address 8332:0420 (phys 0x83740, 71 bytes)
 */
uint16_t post_mem_process_entry_clear(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8332U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(1U);
    acc = (uint16_t)(0xC000U);
    acc = (uint16_t)(1U);
    acc = common_rom_e1d4_0000_fn(mode_arg, flags_arg, acc, acc, acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x30U)) goto L_0463;
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0xDBU);
    acc = (uint16_t)(0xC000U);
    acc = (uint16_t)(0xDU);
    acc = common_post_step_status(dst_off, flags_arg, acc, acc, acc, acc);
L_0463:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    return acc;
}

/**
 * @brief Post memory/bus test: Process subsystem entry/record (drain)
 * @address 8332:0467 (phys 0x83787, 71 bytes)
 */
uint16_t post_mem_process_entry_drain(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8332U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(1U);
    acc = (uint16_t)(0xA000U);
    acc = (uint16_t)(1U);
    acc = common_rom_e1d4_0000_fn(mode_arg, flags_arg, acc, acc, acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x30U)) goto L_04AA;
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0xBBU);
    acc = (uint16_t)(0xA000U);
    acc = (uint16_t)(0xDU);
    acc = common_post_step_status(dst_off, flags_arg, acc, acc, acc, acc);
L_04AA:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    return acc;
}

/**
 * @brief Post memory/bus test: Process subsystem entry/record (read)
 * @address 8332:04AE (phys 0x837CE, 71 bytes)
 */
uint16_t post_mem_process_entry_read(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8332U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x8000U);
    acc = (uint16_t)(1U);
    acc = common_rom_e1d4_0000_fn(mode_arg, flags_arg, acc, acc, acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x30U)) goto L_04F1;
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x9BU);
    acc = (uint16_t)(0x8000U);
    acc = (uint16_t)(0xDU);
    acc = common_post_step_status(dst_off, flags_arg, acc, acc, acc, acc);
L_04F1:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    return acc;
}

/**
 * @brief Post memory/bus test: Process subsystem entry/record (write)
 * @address 8332:04F5 (phys 0x83815, 69 bytes)
 */
uint16_t post_mem_process_entry_write(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8332U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xC000U);
    acc = (uint16_t)(1U);
    acc = common_rom_e1d4_0000_fn(mode_arg, flags_arg, acc, acc, acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x30U)) goto L_0536;
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xD9U);
    acc = (uint16_t)(0xC000U);
    acc = (uint16_t)(0xDU);
    acc = common_post_step_status(dst_off, flags_arg, acc, acc, acc, acc);
L_0536:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    return acc;
}

/**
 * @brief Post memory/bus test: Process subsystem entry/record (load)
 * @address 8332:053A (phys 0x8385A, 69 bytes)
 */
uint16_t post_mem_process_entry_load(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8332U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xA000U);
    acc = (uint16_t)(1U);
    acc = common_rom_e1d4_0000_fn(mode_arg, flags_arg, acc, acc, acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x30U)) goto L_057B;
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xB9U);
    acc = (uint16_t)(0xA000U);
    acc = (uint16_t)(0xDU);
    acc = common_post_step_status(dst_off, flags_arg, acc, acc, acc, acc);
L_057B:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    return acc;
}

/**
 * @brief Post memory/bus test: Execute subsystem operation
 * @address 838A:0000 (phys 0x838A0, 134 bytes)
 */
uint16_t post_mem_handle_operation(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x838AU;
    uint16_t extra_seg = 0x838AU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;

    acc = common_rom_e061_0000_fn(mem_rd16(0x838AU, 0x52CU), mem_rd16(0x838AU, 0x52EU));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(hi_word));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0x2152U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(0x2152U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    dst_off = (uint16_t)(mem_rd16(0x838AU, 0x530U));
    data_seg = mem_rd16(0x838AU, (uint16_t)(0x530U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0xDEADU)) goto L_0065;
    acc = common_rom_e061_0000_fn(dst_off, mem_rd16(0x838AU, 0x532U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(hi_word));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0xDEADU));
    src_off = (uint16_t)(mem_rd16(0x838AU, 0x530U));
    extra_seg = mem_rd16(0x838AU, (uint16_t)(0x530U + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
    goto L_0082;
L_0065:
    dst_off = (uint16_t)(mem_rd16(0x838AU, 0x52CU));
    data_seg = mem_rd16(0x838AU, (uint16_t)(0x52CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0x2152U)) goto L_0082;
    src_off = (uint16_t)(mem_rd16(0x838AU, 0x52CU));
    extra_seg = mem_rd16(0x838AU, (uint16_t)(0x52CU + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x32U));
L_0082:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    return acc;
}

/**
 * @brief Post memory/bus test: Invoke subsystem helper action
 * @address 838A:0086 (phys 0x83926, 33 bytes)
 */
uint16_t post_mem_call_sub_action(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = common_rom_e1d4_01e6_fn(mode_arg, flags_arg, mem_rd16(0x838AU, 0x530U), mem_rd16(0x838AU, 0x532U));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Post memory/bus test: Execute subsystem operation (init)
 * @address 838A:00A7 (phys 0x83947, 140 bytes)
 */
uint16_t post_mem_handle_operation_init(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x838AU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    (void)mode_arg;
    (void)flags_arg;

    acc = (uint16_t)(mem_rd16(0x838AU, 0x530U));
    hi_word = (uint16_t)(mem_rd16(0x838AU, 0x532U));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = (uint16_t)(0x2000U);
    acc = (uint16_t)(0x4000U);
    acc = (uint16_t)(0U);
    acc = post_dsy_handle_operation(acc, acc, acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x30U)) goto L_012D;
    acc = (uint16_t)(0x2000U);
    acc = (uint16_t)(0x4000U);
    acc = (uint16_t)(0U);
    acc = post_dsy_set_param_word_setup(state_val, cur_val, acc);
    acc = (uint16_t)(0x2000U);
    acc = post_dsy_handle_operation_init(state_val, cur_val, acc);
    acc = (uint16_t)(0x2000U);
    acc = (uint16_t)(0x4000U);
    acc = (uint16_t)(0U);
    acc = post_dsy_process_entry(acc, acc, state_val);
L_012D:
    return acc;
}

/**
 * @brief Post memory/bus test: Execute subsystem operation (reset)
 * @address 838A:0133 (phys 0x839D3, 162 bytes)
 */
uint16_t post_mem_handle_operation_reset(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x838AU;
    uint16_t extra_seg = 0x838AU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    (void)mode_arg;

    acc = (uint16_t)(0U);
    acc = (uint16_t)switch_ram_bank(acc);
    cur_val = (uint16_t)(acc);
    acc = common_rom_e061_0000_fn(mem_rd16(0x838AU, 0x534U), mem_rd16(0x838AU, 0x536U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(hi_word));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0x2152U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(0x2152U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    dst_off = (uint16_t)(mem_rd16(0x838AU, 0x538U));
    data_seg = mem_rd16(0x838AU, (uint16_t)(0x538U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0xDEADU)) goto L_01A7;
    acc = common_rom_e061_0000_fn(dst_off, mem_rd16(0x838AU, 0x53AU));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(hi_word));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0xDEADU));
    src_off = (uint16_t)(mem_rd16(0x838AU, 0x538U));
    extra_seg = mem_rd16(0x838AU, (uint16_t)(0x538U + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
    goto L_01C4;
L_01A7:
    dst_off = (uint16_t)(mem_rd16(0x838AU, 0x534U));
    data_seg = mem_rd16(0x838AU, (uint16_t)(0x534U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0x2152U)) goto L_01C4;
    src_off = (uint16_t)(mem_rd16(0x838AU, 0x534U));
    extra_seg = mem_rd16(0x838AU, (uint16_t)(0x534U + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x32U));
L_01C4:
    acc = (uint16_t)switch_ram_bank(cur_val);
    return acc;
}

/**
 * @brief Post memory/bus test: Execute subsystem operation (setup)
 * @address 838A:01D5 (phys 0x83A75, 191 bytes)
 */
uint16_t post_mem_handle_operation_setup(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x838AU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    (void)cmd_arg;
    (void)chan_arg;

    acc = (uint16_t)(0U);
    acc = (uint16_t)switch_ram_bank(acc);
    acc = (uint16_t)(mem_rd16(0x838AU, 0x538U));
    hi_word = (uint16_t)(mem_rd16(0x838AU, 0x53AU));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    state_val = (uint16_t)((uint16_t)(state_val) + (uint16_t)(2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    tmp_word = (uint16_t)(acc);
    dst_off = (uint16_t)(state_val);
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    loop_idx = (uint16_t)(acc);
    mem_wr16(data_seg, dst_off, (uint16_t)(0xBAD2U));
    state_val = (uint16_t)((uint16_t)(state_val) - (uint16_t)(2U));
    dst_off = (uint16_t)(state_val);
    mem_wr16(data_seg, dst_off, (uint16_t)(0xBAD1U));
    acc = (uint16_t)switch_ram_bank(mode_arg);
    acc = (uint16_t)(0x4000U);
    acc = (uint16_t)(0U);
    acc = post_dsy_set_param_word_setup(flags_arg, idx_arg, acc);
    acc = post_dsy_handle_operation_init(flags_arg, idx_arg, val_arg);
    acc = (uint16_t)(0x4000U);
    acc = (uint16_t)(0U);
    acc = post_dsy_process_entry(acc, acc, flags_arg);
    acc = (uint16_t)(0U);
    acc = (uint16_t)switch_ram_bank(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    state_val = (uint16_t)((uint16_t)(state_val) + (uint16_t)(2U));
    acc = (uint16_t)(tmp_word);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(state_val);
    acc = (uint16_t)(loop_idx);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    (void)cur_val;
    return acc;
}

/**
 * @brief Post memory/bus test: Execute subsystem operation (config)
 * @address 838A:0294 (phys 0x83B34, 133 bytes)
 */
uint16_t post_mem_handle_operation_config(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x838AU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    (void)flags_arg;

    acc = (uint16_t)switch_ram_bank(mode_arg);
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(0x8000U);
    acc = (uint16_t)(0x4000U);
    acc = (uint16_t)(0U);
    acc = post_dsy_handle_operation(acc, acc, acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x30U)) goto L_0308;
    acc = (uint16_t)(0x8000U);
    acc = (uint16_t)(0x2000U);
    acc = (uint16_t)(0U);
    acc = post_mem_handle_operation_setup(mode_arg, acc, acc, acc, dst_off, idx_arg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x30U)) goto L_0308;
    acc = (uint16_t)(0x6000U);
    acc = (uint16_t)(0x3000U);
    acc = (uint16_t)(0U);
    acc = post_mem_handle_operation_setup(mode_arg, acc, acc, acc, dst_off, idx_arg);
L_0308:
    acc = (uint16_t)switch_ram_bank(cur_val);
    return acc;
}

/**
 * @brief Post memory/bus test: Process subsystem entry/record (store)
 * @address 838A:0319 (phys 0x83BB9, 61 bytes)
 */
uint16_t post_mem_process_entry_store(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)(0U);
    acc = (uint16_t)switch_ram_bank(acc);
    cur_val = (uint16_t)(acc);
    acc = common_rom_e1d4_01e6_fn(mode_arg, flags_arg, mem_rd16(0x838AU, 0x538U), mem_rd16(0x838AU, 0x53AU));
    acc = (uint16_t)switch_ram_bank(cur_val);
    return acc;
}

/**
 * @brief Post memory/bus test: Execute subsystem operation (open)
 * @address 838A:0356 (phys 0x83BF6, 157 bytes)
 */
uint16_t post_mem_handle_operation_open(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x838AU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    acc = (uint16_t)(0U);
    acc = (uint16_t)switch_ram_bank(acc);
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x838AU, 0x538U));
    hi_word = (uint16_t)(mem_rd16(0x838AU, 0x53AU));
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x6U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x6U) + 2U));
    tmp_word = (uint16_t)((uint16_t)(tmp_word) + (uint16_t)(2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    loop_idx = (uint16_t)(acc);
    dst_off = (uint16_t)(tmp_word);
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    entry_off = (uint16_t)(acc);
    mem_wr16(data_seg, dst_off, (uint16_t)(0xBAD4U));
    tmp_word = (uint16_t)((uint16_t)(tmp_word) - (uint16_t)(2U));
    dst_off = (uint16_t)(tmp_word);
    mem_wr16(data_seg, dst_off, (uint16_t)(0xBAD3U));
    acc = (uint16_t)(2U);
    acc = (uint16_t)switch_ram_bank(acc);
    acc = common_rom_e1d4_01e6_fn(mode_arg, flags_arg, mem_rd16(0x838AU, 0x53CU), mem_rd16(0x838AU, 0x53EU));
    acc = (uint16_t)(0U);
    acc = (uint16_t)switch_ram_bank(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x6U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x6U) + 2U));
    tmp_word = (uint16_t)((uint16_t)(tmp_word) + (uint16_t)(2U));
    acc = (uint16_t)(loop_idx);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(tmp_word);
    acc = (uint16_t)(entry_off);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    acc = (uint16_t)switch_ram_bank(cur_val);
    (void)state_val;
    return acc;
}

/**
 * @brief Post memory/bus test: Invoke subsystem helper action (init)
 * @address 838A:03F3 (phys 0x83C93, 26 bytes)
 */
uint16_t post_mem_call_sub_action_init(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0U);
    acc = post_mem_handle_operation_config(acc, mode_arg, flags_arg);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Post memory/bus test: Invoke subsystem helper action (reset)
 * @address 838A:040D (phys 0x83CAD, 27 bytes)
 */
uint16_t post_mem_call_sub_action_reset(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(2U);
    acc = post_mem_handle_operation_config(acc, mode_arg, flags_arg);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Enter Extended Diagnostics mode when NVRAM magic == 0x07CF
 * @address 838A:0428 (phys 0x83CC8, 259 bytes)
 */
uint16_t bank0_enter_ext_diag(void)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x838AU;
    uint16_t carry_bit = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;

    acc = common_rom_e061_0000_fn(mem_rd16(0x838AU, 0x540U), mem_rd16(0x838AU, 0x542U));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    acc = (uint16_t)(mem_rd16(0x838AU, 0x540U));
    hi_word = (uint16_t)(mem_rd16(0x838AU, 0x542U));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    if (((loop_idx) & (1U)) == 0U) goto L_0478;
    dst_off = (uint16_t)(mem_rd16(0x838AU, 0x540U));
    data_seg = mem_rd16(0x838AU, (uint16_t)(0x540U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xDEADU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0xDEADU));
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + (uint16_t)(1U));
    tmp_word = (uint16_t)((uint16_t)(tmp_word) + (uint16_t)(0U) + carry_bit);
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
L_0478:
    acc = (uint16_t)(0U);
    hi_word = (uint16_t)(4U);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(loop_idx));
    hi_word = (uint16_t)((uint16_t)(hi_word) - (uint16_t)(tmp_word) - carry_bit);
    count = (uint16_t)(1U);
L_0486:
    hi_word = (uint16_t)((uint16_t)(hi_word) >> ((1U) & 0x1FU));
    acc = (uint16_t)(rotr16((uint16_t)(acc), (uint8_t)(1U)));
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_0486;
    entry_off = (uint16_t)(acc);
    acc = post_dsy_set_param_word_init(state_val, cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)switch_ram_bank(acc);
    entry_seg = (uint16_t)(acc);
    acc = (uint16_t)(0x7FFEU);
    acc = (uint16_t)(0x2000U);
    acc = (uint16_t)(4U);
    acc = post_dsy_set_param_word_init(acc, acc);
    acc = (uint16_t)(0x6000U);
    acc = (uint16_t)(0x3000U);
    acc = (uint16_t)(0U);
    acc = post_dsy_set_param_word_init(acc, acc);
    acc = (uint16_t)(2U);
    acc = (uint16_t)switch_ram_bank(acc);
    acc = (uint16_t)(0x8000U);
    acc = (uint16_t)(0x2000U);
    acc = (uint16_t)(0U);
    acc = post_dsy_set_param_word_init(acc, acc);
    acc = (uint16_t)(0x6000U);
    acc = (uint16_t)(0x3000U);
    acc = (uint16_t)(0U);
    acc = post_dsy_set_param_word_init(acc, acc);
    acc = (uint16_t)switch_ram_bank(entry_seg);
    dst_off = (uint16_t)(mem_rd16(0x838AU, 0x544U));
    data_seg = mem_rd16(0x838AU, (uint16_t)(0x544U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xBADU));
    dst_off = (uint16_t)(mem_rd16(0x838AU, 0x548U));
    data_seg = mem_rd16(0x838AU, (uint16_t)(0x548U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xF00DU));
    (void)entry_off;
    return acc;
}

/**
 * @brief Post memory/bus test: Execute extended subsystem routine
 * @address 838A:0550 (phys 0x83DF0, 208 bytes)
 */
uint16_t post_mem_exec_routine(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x838AU;
    uint16_t extra_seg = 0x838AU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    (void)mode_arg;

    tmp_word = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x902U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    src_off = (uint16_t)(mem_rd16(0x838AU, 0x25CU));
    extra_seg = mem_rd16(0x838AU, (uint16_t)(0x25CU + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0xEU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0xEU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    acc = post_mem_get_state_flag();
    state_val = (uint16_t)(0U);
L_058A:
    if ((uint16_t)(state_val) >= (uint16_t)(8U)) goto L_0605;
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x838AU, 0x25CU)));
    data_seg = (uint16_t)(mem_rd16(0x838AU, 0x25EU));
    acc = (uint16_t)(0x902U);
    acc = io_out8(acc, mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x902U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x838AU, 0x25CU)));
    data_seg = (uint16_t)(mem_rd16(0x838AU, 0x25EU));
    acc = (uint16_t)(cur_val);
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(data_seg, dst_off))) goto L_0600;
    if ((uint16_t)(tmp_word) != (uint16_t)(0U)) goto L_0600;
    tmp_word = (uint16_t)(1U);
    src_off = (uint16_t)(state_val);
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(mem_rd16(0x838AU, 0x25CU)));
    extra_seg = (uint16_t)(mem_rd16(0x838AU, 0x25EU));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    acc = (uint16_t)(cur_val);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
L_0600:
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
    goto L_058A;
L_0605:
    acc = (uint16_t)(0xFFU);
    acc = (uint16_t)(0x902U);
    acc = io_out8(acc, acc);
    acc = diag_tmr_get_state_flag();
    return acc;
}

/**
 * @brief Post memory/bus test: Execute subsystem operation (close)
 * @address 83E1:00B0 (phys 0x83EC0, 198 bytes)
 */
uint16_t post_mem_handle_operation_close(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x83E1U;
    uint16_t extra_seg = 0x83E1U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    (void)mode_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x202U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    src_off = (uint16_t)(mem_rd16(0x83E1U, 0x25CU));
    extra_seg = mem_rd16(0x83E1U, (uint16_t)(0x25CU + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0xEU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0xEU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    state_val = (uint16_t)(0U);
    tmp_word = (uint16_t)(0U);
L_00E5:
    if ((uint16_t)(tmp_word) >= (uint16_t)(8U)) goto L_0160;
    dst_off = (uint16_t)(tmp_word);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x83E1U, 0x25CU)));
    data_seg = (uint16_t)(mem_rd16(0x83E1U, 0x25EU));
    acc = (uint16_t)(0x202U);
    acc = io_out8(acc, mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x202U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    dst_off = (uint16_t)(tmp_word);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x83E1U, 0x25CU)));
    data_seg = (uint16_t)(mem_rd16(0x83E1U, 0x25EU));
    acc = (uint16_t)(cur_val);
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(data_seg, dst_off))) goto L_015B;
    if ((uint16_t)(state_val) != (uint16_t)(0U)) goto L_015B;
    state_val = (uint16_t)(1U);
    src_off = (uint16_t)(tmp_word);
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(mem_rd16(0x83E1U, 0x25CU)));
    extra_seg = (uint16_t)(mem_rd16(0x83E1U, 0x25EU));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    acc = (uint16_t)(cur_val);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
L_015B:
    tmp_word = (uint16_t)((uint16_t)(tmp_word) + 1U);
    goto L_00E5;
L_0160:
    acc = (uint16_t)(0xFFU);
    acc = (uint16_t)(0x202U);
    acc = io_out8(acc, acc);
    return acc;
}

/**
 * @brief Post memory/bus test: Execute subsystem operation (start)
 * @address 83E1:0176 (phys 0x83F86, 198 bytes)
 */
uint16_t post_mem_handle_operation_start(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x83E1U;
    uint16_t extra_seg = 0x83E1U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    (void)mode_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x402U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    src_off = (uint16_t)(mem_rd16(0x83E1U, 0x25CU));
    extra_seg = mem_rd16(0x83E1U, (uint16_t)(0x25CU + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0xEU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0xEU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    state_val = (uint16_t)(0U);
    tmp_word = (uint16_t)(0U);
L_01AB:
    if ((uint16_t)(tmp_word) >= (uint16_t)(8U)) goto L_0226;
    dst_off = (uint16_t)(tmp_word);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x83E1U, 0x25CU)));
    data_seg = (uint16_t)(mem_rd16(0x83E1U, 0x25EU));
    acc = (uint16_t)(0x402U);
    acc = io_out8(acc, mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x402U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    dst_off = (uint16_t)(tmp_word);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x83E1U, 0x25CU)));
    data_seg = (uint16_t)(mem_rd16(0x83E1U, 0x25EU));
    acc = (uint16_t)(cur_val);
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(data_seg, dst_off))) goto L_0221;
    if ((uint16_t)(state_val) != (uint16_t)(0U)) goto L_0221;
    state_val = (uint16_t)(1U);
    src_off = (uint16_t)(tmp_word);
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(mem_rd16(0x83E1U, 0x25CU)));
    extra_seg = (uint16_t)(mem_rd16(0x83E1U, 0x25EU));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    acc = (uint16_t)(cur_val);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
L_0221:
    tmp_word = (uint16_t)((uint16_t)(tmp_word) + 1U);
    goto L_01AB;
L_0226:
    acc = (uint16_t)(0xFFU);
    acc = (uint16_t)(0x402U);
    acc = io_out8(acc, acc);
    return acc;
}

/**
 * @brief Post acquisition/ag test: Update compact parameter/status word
 * @address 8405:0000 (phys 0x84050, 33 bytes)
 */
uint16_t post_ag_set_param_word(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = post_dsy_set_param_word_reset(mode_arg, flags_arg, mem_rd16(0x8405U, 0x7D0U));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Post acquisition/ag test: Poll/delay for hardware timing completion
 * @address 8405:0021 (phys 0x84071, 226 bytes)
 */
uint16_t post_ag_poll_hw_timing(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8405U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    (void)mode_arg;

    loop_idx = (uint16_t)(0xF0U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x3200U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0x34U);
    acc = (uint16_t)(0x3106U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0x64U);
    acc = (uint16_t)(0x3100U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0x64U);
    acc = (uint16_t)(0x3100U);
    acc = io_out8(acc, acc);
    acc = diag_delay_spin(loop_idx);
    acc = (uint16_t)(0x34U);
    acc = (uint16_t)(0x3106U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xD2U);
    acc = (uint16_t)(0x3106U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x3100U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0x3100U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    acc = pit_init_50hz();
    acc = (uint16_t)(state_val);
    SET_LO(count, 8U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(cur_val));
    tmp_word = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x51D9U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0x5269U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    if ((uint16_t)(tmp_word) >= (uint16_t)(0x51D9U)) goto L_00E8;
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
    goto L_00FD;
L_00E8:
    if ((uint16_t)(tmp_word) <= (uint16_t)(0x5269U)) goto L_00F7;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x32U));
    goto L_00FD;
L_00F7:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
L_00FD:
    return acc;
}

/**
 * @brief Post acquisition/ag test: Update compact parameter/status word (init)
 * @address 8405:0103 (phys 0x84153, 33 bytes)
 */
uint16_t post_ag_set_param_word_init(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = post_dsy_set_param_word_reset(mode_arg, flags_arg, mem_rd16(0x8405U, 0x7D4U));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Post acquisition/ag test: Poll/delay for hardware timing completion (init)
 * @address 8405:0124 (phys 0x84174, 221 bytes)
 */
uint16_t post_ag_poll_hw_timing_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8405U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    (void)mode_arg;

    loop_idx = (uint16_t)(0xF0U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x3200U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0x70U);
    acc = (uint16_t)(0x3106U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0x64U);
    acc = (uint16_t)(0x3102U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0x64U);
    acc = (uint16_t)(0x3102U);
    acc = io_out8(acc, acc);
    acc = diag_delay_spin(loop_idx);
    acc = (uint16_t)(0x70U);
    acc = (uint16_t)(0x3106U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xD4U);
    acc = (uint16_t)(0x3106U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x3102U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0x3102U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    acc = (uint16_t)(state_val);
    SET_LO(count, 8U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(cur_val));
    tmp_word = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x2CC7U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0x2E67U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    if ((uint16_t)(tmp_word) >= (uint16_t)(0x2CC7U)) goto L_01E6;
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
    goto L_01FB;
L_01E6:
    if ((uint16_t)(tmp_word) <= (uint16_t)(0x2E67U)) goto L_01F5;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x32U));
    goto L_01FB;
L_01F5:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
L_01FB:
    return acc;
}

/**
 * @brief Post acquisition/ag test: Update compact parameter/status word (reset)
 * @address 8405:0201 (phys 0x84251, 33 bytes)
 */
uint16_t post_ag_set_param_word_reset(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = post_dsy_set_param_word_reset(mode_arg, flags_arg, mem_rd16(0x8405U, 0x7D8U));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Post acquisition/ag test: Poll/delay for hardware timing completion (reset)
 * @address 8405:0222 (phys 0x84272, 269 bytes)
 */
uint16_t post_ag_poll_hw_timing_reset(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8405U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    (void)mode_arg;

    loop_idx = (uint16_t)(0x78U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x3200U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xB0U);
    acc = (uint16_t)(0x3106U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0x64U);
    acc = (uint16_t)(0x3104U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0x64U);
    acc = (uint16_t)(0x3104U);
    acc = io_out8(acc, acc);
    acc = diag_delay_spin(loop_idx);
    acc = (uint16_t)(0x40U);
    acc = (uint16_t)(0x3200U);
    acc = io_out8(acc, acc);
    acc = diag_delay_spin(loop_idx);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x3200U);
    acc = io_out8(acc, acc);
    acc = diag_delay_spin(loop_idx);
    acc = (uint16_t)(0xB0U);
    acc = (uint16_t)(0x3106U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xD8U);
    acc = (uint16_t)(0x3106U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x3104U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0x3104U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    acc = (uint16_t)(state_val);
    SET_LO(count, 8U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(cur_val));
    tmp_word = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x2BF0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0x2D90U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    if ((uint16_t)(tmp_word) < (uint16_t)(0x2BF0U)) goto L_031B;
    if ((uint16_t)(tmp_word) <= (uint16_t)(0x2D90U)) goto L_0323;
L_031B:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
    goto L_0329;
L_0323:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
L_0329:
    return acc;
}

/**
 * @brief Post acquisition/ag test: Update compact parameter/status word (setup)
 * @address 8405:032F (phys 0x8437F, 33 bytes)
 */
uint16_t post_ag_set_param_word_setup(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = post_dsy_set_param_word_reset(mode_arg, flags_arg, mem_rd16(0x8405U, 0x7DCU));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Post acquisition/ag test: Execute extended subsystem routine
 * @address 8405:0350 (phys 0x843A0, 291 bytes)
 */
uint16_t post_ag_exec_routine(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8405U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    (void)mode_arg;

    entry_off = (uint16_t)(0x100U);
    acc = (uint16_t)(0x80U);
    acc = (uint16_t)(0x3200U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xB0U);
    acc = (uint16_t)(0x3106U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0x64U);
    acc = (uint16_t)(0x3104U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0x64U);
    acc = (uint16_t)(0x3104U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x8004U);
    acc = io_out8(acc, acc);
    cur_val = (uint16_t)(0U);
L_03B2:
    acc = (uint16_t)(cur_val);
    if ((uint16_t)(acc) >= (uint16_t)(entry_off)) goto L_03CF;
    acc = (uint16_t)(0xE8U);
    acc = (uint16_t)(0x3106U);
    acc = io_out8(acc, acc);
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_03B2;
L_03CF:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x8004U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xB0U);
    acc = (uint16_t)(0x3106U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xD8U);
    acc = (uint16_t)(0x3106U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0x3104U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0x3104U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    acc = (uint16_t)(tmp_word);
    SET_LO(count, 8U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(state_val));
    loop_idx = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x6357U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0x6375U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    if ((uint16_t)(loop_idx) >= (uint16_t)(0x6357U)) goto L_0449;
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
    goto L_045E;
L_0449:
    if ((uint16_t)(loop_idx) <= (uint16_t)(0x6375U)) goto L_0458;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x32U));
    goto L_045E;
L_0458:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
L_045E:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x3200U);
    acc = io_out8(acc, acc);
    return acc;
}

/**
 * @brief POST[9] (LED 0x13): Non-banked NVRAM test
 * @address 8405:0473 (phys 0x844C3, 273 bytes)
 */
uint16_t post_nvram_nobank(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8405U;
    uint16_t extra_seg = 0x8405U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    (void)mode_arg;

    cur_val = (uint16_t)(0xF0U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x3200U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0x34U);
    acc = (uint16_t)(0x3106U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0x3200U);
    acc = io_in8_ptr(acc, acc, stack_seg);
    acc = (uint16_t)(2U);
    acc = (uint16_t)(0U);
    acc = common_ipc_init_channel(acc, acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_04C6;
    goto L_055F;
L_04C6:
    acc = (uint16_t)(0x22U);
    acc = common_ipc_post_cmd(acc);
    acc = (uint16_t)(2U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0x80U);
    acc = (uint16_t)(0x3100U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x3100U);
    acc = io_out8(acc, acc);
    acc = diag_delay_abortable(cur_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x3100U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0x22U));
    src_off = (uint16_t)(mem_rd16(0x8405U, 0x7E0U));
    extra_seg = mem_rd16(0x8405U, (uint16_t)(0x7E0U + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    dst_off = (uint16_t)(mem_rd16(0x8405U, 0x7E0U));
    data_seg = mem_rd16(0x8405U, (uint16_t)(0x7E0U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(0xFFU)) goto L_053E;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
L_053E:
    acc = (uint16_t)(2U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0x22U);
    acc = common_ipc_wait_reply(acc);
    goto L_0579;
L_055F:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x3100U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x32U));
L_0579:
    acc = pit_init_50hz();
    return acc;
}

/**
 * @brief POST[10] (LED 0x12): Banked NVRAM test
 * @address 8405:0584 (phys 0x845D4, 308 bytes)
 */
uint16_t post_nvram_banked(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8405U;
    uint16_t extra_seg = 0x8405U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    (void)mode_arg;

    cur_val = (uint16_t)(0xF0U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x3102U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x3200U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0x70U);
    acc = (uint16_t)(0x3106U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(2U);
    acc = common_ipc_init_channel(acc, acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_05D1;
    goto L_06A2;
L_05D1:
    acc = (uint16_t)(0x38U);
    acc = common_ipc_post_cmd(acc);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(2U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x3200U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0x70U);
    acc = (uint16_t)(0x3106U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0x80U);
    acc = (uint16_t)(0x3102U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x3102U);
    acc = io_out8(acc, acc);
    acc = diag_delay_abortable(cur_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0x38U));
    src_off = (uint16_t)(mem_rd16(0x8405U, 0x7E0U));
    extra_seg = mem_rd16(0x8405U, (uint16_t)(0x7E0U + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    dst_off = (uint16_t)(mem_rd16(0x8405U, 0x7E0U));
    data_seg = mem_rd16(0x8405U, (uint16_t)(0x7E0U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(0xFFU)) goto L_066E;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
L_066E:
    acc = (uint16_t)(3U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(2U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0x38U);
    acc = common_ipc_wait_reply(acc);
    goto L_06B2;
L_06A2:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(0U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x32U));
L_06B2:
    return acc;
}

/**
 * @brief POST[11] (LED 0x11): Expansion RAM test
 * @address 8405:06B8 (phys 0x84708, 279 bytes)
 */
uint16_t post_ram_expansion(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8405U;
    uint16_t extra_seg = 0x8405U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    (void)mode_arg;

    cur_val = (uint16_t)(0xF0U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x3104U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x3200U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xB0U);
    acc = (uint16_t)(0x3106U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(2U);
    acc = common_ipc_init_channel(acc, acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0706;
    goto L_07B9;
L_0706:
    acc = (uint16_t)(0x39U);
    acc = common_ipc_post_cmd(acc);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(2U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0x80U);
    acc = (uint16_t)(0x3104U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x3104U);
    acc = io_out8(acc, acc);
    acc = diag_delay_abortable(cur_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0x39U));
    src_off = (uint16_t)(mem_rd16(0x8405U, 0x7E0U));
    extra_seg = mem_rd16(0x8405U, (uint16_t)(0x7E0U + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    dst_off = (uint16_t)(mem_rd16(0x8405U, 0x7E0U));
    data_seg = mem_rd16(0x8405U, (uint16_t)(0x7E0U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(0xFFU)) goto L_0787;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
L_0787:
    acc = (uint16_t)(3U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(2U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0x39U);
    acc = common_ipc_wait_reply(acc);
    goto L_07C9;
L_07B9:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(1U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x32U));
L_07C9:
    return acc;
}

/**
 * @brief Post acquisition/ag test: Execute extended subsystem routine (init)
 * @address 8405:07F0 (phys 0x84840, 276 bytes)
 */
uint16_t post_ag_exec_routine_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8405U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    (void)mode_arg;

    entry_off = (uint16_t)(0x100U);
    acc = (uint16_t)(0x40U);
    acc = (uint16_t)(0x3200U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xB0U);
    acc = (uint16_t)(0x3106U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0x64U);
    acc = (uint16_t)(0x3104U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0x64U);
    acc = (uint16_t)(0x3104U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x8004U);
    acc = io_out8(acc, acc);
    cur_val = (uint16_t)(0U);
L_0852:
    acc = (uint16_t)(cur_val);
    if ((uint16_t)(acc) >= (uint16_t)(entry_off)) goto L_086E;
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x8020U);
    acc = io_out8(acc, acc);
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_0852;
L_086E:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x8004U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xB0U);
    acc = (uint16_t)(0x3106U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xD8U);
    acc = (uint16_t)(0x3106U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0x3104U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0x3104U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    acc = (uint16_t)(tmp_word);
    SET_LO(count, 8U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(state_val));
    loop_idx = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x6455U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0x6473U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    acc = (uint16_t)(0x6464U);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(loop_idx));
    acc = common_rom_f7fe_0000_fn(acc);
    if ((int16_t)(acc) > (int16_t)(0xFU)) goto L_08F8;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    goto L_08FE;
L_08F8:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
L_08FE:
    return acc;
}

/**
 * @brief Post acquisition/ag test: Execute extended subsystem routine (reset)
 * @address 8405:0904 (phys 0x84954, 277 bytes)
 */
uint16_t post_ag_exec_routine_reset(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8405U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    (void)mode_arg;

    entry_off = (uint16_t)(0x100U);
    acc = (uint16_t)(0x40U);
    acc = (uint16_t)(0x3200U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xB0U);
    acc = (uint16_t)(0x3106U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0x64U);
    acc = (uint16_t)(0x3104U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0x64U);
    acc = (uint16_t)(0x3104U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x8004U);
    acc = io_out8(acc, acc);
    cur_val = (uint16_t)(0U);
L_0966:
    acc = (uint16_t)(cur_val);
    if ((uint16_t)(acc) >= (uint16_t)(entry_off)) goto L_0983;
    acc = (uint16_t)(0x70U);
    acc = (uint16_t)(0x3106U);
    acc = io_out8(acc, acc);
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_0966;
L_0983:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x8004U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xB0U);
    acc = (uint16_t)(0x3106U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xD8U);
    acc = (uint16_t)(0x3106U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0x3104U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0x3104U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    acc = (uint16_t)(tmp_word);
    SET_LO(count, 8U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(state_val));
    loop_idx = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x6355U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0x6373U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    acc = (uint16_t)(0x6364U);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(loop_idx));
    acc = common_rom_f7fe_0000_fn(acc);
    if ((int16_t)(acc) > (int16_t)(0xFU)) goto L_0A0D;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    goto L_0A13;
L_0A0D:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
L_0A13:
    return acc;
}

/**
 * @brief Post acquisition/ag test: Execute extended subsystem routine (setup)
 * @address 8405:0A19 (phys 0x84A69, 277 bytes)
 */
uint16_t post_ag_exec_routine_setup(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8405U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    (void)mode_arg;

    entry_off = (uint16_t)(0x100U);
    acc = (uint16_t)(0x40U);
    acc = (uint16_t)(0x3200U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xB0U);
    acc = (uint16_t)(0x3106U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0x64U);
    acc = (uint16_t)(0x3104U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0x64U);
    acc = (uint16_t)(0x3104U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x8004U);
    acc = io_out8(acc, acc);
    cur_val = (uint16_t)(0U);
L_0A7B:
    acc = (uint16_t)(cur_val);
    if ((uint16_t)(acc) >= (uint16_t)(entry_off)) goto L_0A98;
    acc = (uint16_t)(0x60U);
    acc = (uint16_t)(0x3302U);
    acc = io_out8(acc, acc);
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_0A7B;
L_0A98:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x8004U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xB0U);
    acc = (uint16_t)(0x3106U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xD8U);
    acc = (uint16_t)(0x3106U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0x3104U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0x3104U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    acc = (uint16_t)(tmp_word);
    SET_LO(count, 8U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(state_val));
    loop_idx = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x6255U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0x6273U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    acc = (uint16_t)(0x6264U);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(loop_idx));
    acc = common_rom_f7fe_0000_fn(acc);
    if ((int16_t)(acc) > (int16_t)(0xFU)) goto L_0B22;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    goto L_0B28;
L_0B22:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
L_0B28:
    return acc;
}

/**
 * @brief Post acquisition/ag test: Execute extended subsystem routine (config)
 * @address 8405:0B2E (phys 0x84B7E, 277 bytes)
 */
uint16_t post_ag_exec_routine_config(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8405U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    (void)mode_arg;

    entry_off = (uint16_t)(0x100U);
    acc = (uint16_t)(0x40U);
    acc = (uint16_t)(0x3200U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xB0U);
    acc = (uint16_t)(0x3106U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0x64U);
    acc = (uint16_t)(0x3104U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0x64U);
    acc = (uint16_t)(0x3104U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x8004U);
    acc = io_out8(acc, acc);
    cur_val = (uint16_t)(0U);
L_0B90:
    acc = (uint16_t)(cur_val);
    if ((uint16_t)(acc) >= (uint16_t)(entry_off)) goto L_0BAD;
    acc = (uint16_t)(0xA6U);
    acc = (uint16_t)(0x6206U);
    acc = io_out8(acc, acc);
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_0B90;
L_0BAD:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x8004U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xB0U);
    acc = (uint16_t)(0x3106U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xD8U);
    acc = (uint16_t)(0x3106U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0x3104U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0x3104U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    acc = (uint16_t)(tmp_word);
    SET_LO(count, 8U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(state_val));
    loop_idx = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x6055U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0x6073U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    acc = (uint16_t)(0x6064U);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(loop_idx));
    acc = common_rom_f7fe_0000_fn(acc);
    if ((int16_t)(acc) > (int16_t)(0xFU)) goto L_0C37;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    goto L_0C3D;
L_0C37:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
L_0C3D:
    return acc;
}

/**
 * @brief Halt acquisition group and verify diagnostic ID
 * @address 8405:0C50 (phys 0x84CA0, 280 bytes)
 * @strings "aghalt : expected diag id"
 */
uint16_t post_ag_halt_diag(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8405U;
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

    work_word = (uint16_t)(0x100U);
    acc = (uint16_t)(0x40U);
    acc = (uint16_t)(0x3200U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xB0U);
    acc = (uint16_t)(0x3106U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0x64U);
    acc = (uint16_t)(0x3104U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0x64U);
    acc = (uint16_t)(0x3104U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x8020U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0U);
    hi_word = (uint16_t)(0xD000U);
    saved_val = (uint16_t)(acc);
    entry_seg = (uint16_t)(hi_word);
    cur_val = (uint16_t)(0U);
L_0CBD:
    acc = (uint16_t)(cur_val);
    if ((uint16_t)(acc) >= (uint16_t)(work_word)) goto L_0CD2;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    entry_off = (uint16_t)(acc);
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_0CBD;
L_0CD2:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x8020U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xB0U);
    acc = (uint16_t)(0x3106U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xD8U);
    acc = (uint16_t)(0x3106U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0x3104U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0x3104U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    acc = (uint16_t)(tmp_word);
    SET_LO(count, 8U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(state_val));
    loop_idx = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x6455U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0x6473U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    acc = (uint16_t)(0x6464U);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(loop_idx));
    acc = common_rom_f7fe_0000_fn(acc);
    if ((int16_t)(acc) > (int16_t)(0xFU)) goto L_0D5C;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    goto L_0D62;
L_0D5C:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
L_0D62:
    (void)entry_off;
    (void)entry_seg;
    (void)saved_val;
    return acc;
}

/**
 * @brief Post acquisition/ag test: Compute 80287 floating-point parameter value
 * @address 84DC:0000 (phys 0x84DC0, 319 bytes)
 */
uint16_t post_ag_calc_fpu_value(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x84DCU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;

    fpu_wait();
    fpu_push(fpu_rd_f64(0x84DCU, 0x140U));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x8U), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(0x84DCU, 0x148U));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x10U), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(0x84DCU, 0x150U));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x18U), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(0x84DCU, 0x158U));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x30U), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(0x84DCU, 0x160U));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x38U), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x18U)));
    acc = fpu_push_double();
    acc = common_rom_f9e6_0028_fn();
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x48U), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x10U)));
    acc = fpu_push_double();
    acc = common_rom_f9e6_0014_fn();
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x40U), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    acc = fpu_push_double();
    acc = common_rom_f9e6_0000_fn();
    fpu_wait();
    fpu_set_top(fpu_top() * fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x40U)));
    fpu_wait();
    fpu_set_top(fpu_top() * fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x48U)));
    acc = fpu_push_double();
    acc = common_rom_f9e6_0064_fn();
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x20U), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(0x84DCU, 0x178U));
    acc = fpu_push_double();
    acc = common_rom_f9e6_00a0_fn();
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x48U), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(0x84DCU, 0x170U));
    acc = fpu_push_double();
    acc = common_rom_f9e6_0078_fn();
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x40U), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(0x84DCU, 0x168U));
    acc = fpu_push_double();
    acc = common_rom_f9e6_008c_fn();
    fpu_wait();
    fpu_set_top(fpu_top() * fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x40U)));
    fpu_wait();
    fpu_set_top(fpu_top() * fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x48U)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x28U), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x28U)));
    fpu_wait();
    fpu_set_top(fpu_top() / fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x20U)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x28U), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x30U)));
    fpu_wait();
    fpu_set_top(fpu_top() - fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x38U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    fpu_wait();
    fpu_wr_f32(data_seg, (uint16_t)(dst_off + 0x1U), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x30U)));
    fpu_wait();
    fpu_set_top(fpu_top() + fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x38U)));
    fpu_wait();
    fpu_wr_f32(data_seg, (uint16_t)(dst_off + 0x5U), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x28U)));
    fpu_wait();
    fpu_wr_f32(data_seg, (uint16_t)(dst_off + 0x9U), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f32(data_seg, (uint16_t)(dst_off + 0x1U)));
    fpu_wait();
    acc = fpu_cmp(fpu_top(), fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x28U)));
    (void)fpu_pop();
    acc = fpu_status_to_flags();
    if (acc != 0U) goto L_0133;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    fpu_wait();
    fpu_push(fpu_rd_f32(data_seg, (uint16_t)(dst_off + 0x5U)));
    fpu_wait();
    acc = fpu_cmp(fpu_top(), fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x28U)));
    (void)fpu_pop();
    acc = fpu_status_to_flags();
    if (acc != 0U) goto L_0133;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    goto L_0139;
L_0133:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
L_0139:
    return acc;
}

/**
 * @brief POST[23] (LED 0x05): Timer IRQ & pre-RTOS check
 * @address 84F4:0132 (phys 0x85072, 362 bytes)
 */
uint16_t post_timer_irq_final(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x84F4U;
    uint16_t extra_seg = 0x84F4U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    cur_val = (uint16_t)(0U);
    tmp_word = (uint16_t)(0x10U);
    acc = post_test_dsy_ipc_reg(mode_arg, flags_arg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) == (uint8_t)(0x30U)) goto L_015D;
    goto L_0296;
L_015D:
    acc = post_init_dma_test_buffers();
    acc = (uint16_t)(0x7F01U);
    acc = (uint16_t)(0xA08U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xA0AU);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xA0CU);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0x13U);
    acc = (uint16_t)(0xA22U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xA20U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0x1AU);
    acc = (uint16_t)(0xA00U);
    acc = io_out8(acc, acc);
    acc = diag_delay_spin(tmp_word);
    acc = (uint16_t)(0x18U);
    acc = (uint16_t)(0xA00U);
    acc = io_out16(acc, acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x48U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(3U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0x5555U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(0x5555U));
    acc = (uint16_t)(0x20U);
    hi_word = (uint16_t)(0x3000U);
    dst_off = (uint16_t)(mem_rd16(0x84F4U, 0x3FEU));
    data_seg = mem_rd16(0x84F4U, (uint16_t)(0x3FEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    acc = (uint16_t)(0x40U);
    hi_word = (uint16_t)(0x3000U);
    dst_off = (uint16_t)(mem_rd16(0x84F4U, 0x402U));
    data_seg = mem_rd16(0x84F4U, (uint16_t)(0x402U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    state_val = (uint16_t)(0U);
L_0216:
    if ((int16_t)(state_val) >= (int16_t)(5U)) goto L_0296;
    src_off = (uint16_t)(mem_rd16(0x84F4U, 0x402U));
    extra_seg = mem_rd16(0x84F4U, (uint16_t)(0x402U + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    loop_idx = (uint16_t)(acc);
    src_off = (uint16_t)(mem_rd16(0x84F4U, 0x3FEU));
    extra_seg = mem_rd16(0x84F4U, (uint16_t)(0x3FEU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(loop_idx)) goto L_0281;
    if ((uint16_t)(cur_val) == (uint16_t)(1U)) goto L_0281;
    cur_val = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(0x84F4U, 0x402U));
    data_seg = mem_rd16(0x84F4U, (uint16_t)(0x402U + 2U));
    acc = common_rom_e061_0000_fn(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(0x84F4U, 0x3FEU));
    data_seg = mem_rd16(0x84F4U, (uint16_t)(0x3FEU + 2U));
    src_off = (uint16_t)(mem_rd16(data_seg, dst_off));
    extra_seg = mem_rd16(data_seg, (uint16_t)(dst_off + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(0x84F4U, 0x402U));
    data_seg = mem_rd16(0x84F4U, (uint16_t)(0x402U + 2U));
    src_off = (uint16_t)(mem_rd16(data_seg, dst_off));
    extra_seg = mem_rd16(data_seg, (uint16_t)(dst_off + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x32U));
L_0281:
    dst_off = (uint16_t)(mem_rd16(0x84F4U, 0x3FEU));
    data_seg = mem_rd16(0x84F4U, (uint16_t)(0x3FEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + (uint16_t)(2U)));
    dst_off = (uint16_t)(mem_rd16(0x84F4U, 0x402U));
    data_seg = mem_rd16(0x84F4U, (uint16_t)(0x402U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + (uint16_t)(2U)));
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
    goto L_0216;
L_0296:
    return acc;
}

/**
 * @brief Post display ipc/dma test: Execute extended subsystem routine
 * @address 84F4:029C (phys 0x851DC, 350 bytes)
 */
uint16_t post_dsy_exec_routine(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x84F4U;
    uint16_t extra_seg = 0x84F4U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;

    cur_val = (uint16_t)(0x10U);
    acc = post_test_dsy_ipc_reg(mode_arg, flags_arg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) == (uint8_t)(0x30U)) goto L_02C0;
    goto L_03F4;
L_02C0:
    acc = (uint16_t)(0x7B01U);
    acc = (uint16_t)(0xA08U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xA0AU);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xA0CU);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0x13U);
    acc = (uint16_t)(0xA22U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xA20U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0x18U);
    acc = (uint16_t)(0xA00U);
    acc = io_out16(acc, acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0xA08U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    acc = (uint16_t)(6U);
    acc = (uint16_t)(1U);
    acc = common_ipc_init_channel(acc, acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0341;
    goto L_03E4;
L_0341:
    acc = post_init_dma_test_buffers(acc);
    acc = (uint16_t)(0x2EU);
    acc = common_ipc_post_cmd(acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(6U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0x1AU);
    acc = (uint16_t)(0xA00U);
    acc = io_out8(acc, acc);
    acc = diag_delay_abortable(cur_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0x2EU));
    src_off = (uint16_t)(mem_rd16(0x84F4U, 0x406U));
    extra_seg = mem_rd16(0x84F4U, (uint16_t)(0x406U + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(0x84F4U, 0x406U));
    data_seg = mem_rd16(0x84F4U, (uint16_t)(0x406U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0x2EU)) goto L_03B5;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x32U));
L_03B5:
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(6U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0x2EU);
    acc = common_ipc_wait_reply(acc);
    goto L_03F4;
L_03E4:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(6U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x33U));
L_03F4:
    return acc;
}

/**
 * @brief Post display ipc/dma test: Update compact parameter/status word
 * @address 8535:0000 (phys 0x85350, 36 bytes)
 */
uint16_t post_dsy_set_param_word(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8535U;
    uint16_t extra_seg = 0x8535U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;
    (void)flags_arg;

    count = (uint16_t)(idx_arg);
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    mem_copy16(extra_seg, dst_off, data_seg, src_off, count);
    acc = (uint16_t)(stack_seg);
    src_off = (uint16_t)(val_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(src_off));
    stack_seg = (uint16_t)(acc);
    extra_seg = (uint16_t)(extra_seg);
    data_seg = (uint16_t)(data_seg);
    return acc;
}

/**
 * @brief Post display ipc/dma test: Execute subsystem operation
 * @address 8538:0000 (phys 0x85380, 155 bytes)
 */
uint16_t post_dsy_handle_operation(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8538U;
    uint16_t extra_seg = 0x8538U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t carry_bit = 0U;
    (void)mode_arg;
    (void)idx_arg;

    hi_word = (uint16_t)(flags_arg);
    count = (uint16_t)(hi_word);
    acc = (uint16_t)(0xAAAAU);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_fill16(extra_seg, dst_off, acc, count);
    count = (uint16_t)(hi_word);
    base = (uint16_t)(0xCCCCU);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
L_0020:
    /* scasw ax, word ptr es:[di] */
    if (acc != 0U) goto L_0065;
    mem_wr16(extra_seg, (uint16_t)(dst_off - 0x2U), (uint16_t)(base));
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_0020;
    acc = (uint16_t)(base);
    count = (uint16_t)(hi_word);
    base = (uint16_t)(0x5555U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
L_0033:
    /* scasw ax, word ptr es:[di] */
    if (acc != 0U) goto L_0065;
    mem_wr16(extra_seg, (uint16_t)(dst_off - 0x2U), (uint16_t)(base));
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_0033;
    acc = (uint16_t)(base);
    count = (uint16_t)(hi_word);
    base = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
L_0046:
    /* scasw ax, word ptr es:[di] */
    if (acc != 0U) goto L_0065;
    mem_wr16(extra_seg, (uint16_t)(dst_off - 0x2U), (uint16_t)(base));
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_0046;
    dst_off = (uint16_t)((uint16_t)(dst_off) - (uint16_t)(2U));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x10U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x10U) + 2U));
    mem_wr8(data_seg, src_off, (uint8_t)(0x30U));
    mem_wr16(data_seg, (uint16_t)(src_off + 0x5U), (uint16_t)(0x5555U));
    mem_wr16(data_seg, (uint16_t)(src_off + 0x9U), (uint16_t)(0x5555U));
    goto L_0077;
L_0065:
    dst_off = (uint16_t)((uint16_t)(dst_off) - (uint16_t)(2U));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x10U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x10U) + 2U));
    mem_wr8(data_seg, src_off, (uint8_t)(0x31U));
    mem_wr16(data_seg, (uint16_t)(src_off + 0x5U), (uint16_t)(acc));
    base = (uint16_t)(mem_rd16(extra_seg, dst_off));
    mem_wr16(data_seg, (uint16_t)(src_off + 0x9U), (uint16_t)(base));
L_0077:
    acc = (uint16_t)(0U);
    hi_word = (uint16_t)(extra_seg);
    count = (uint16_t)(4U);
L_007F:
    hi_word = (uint16_t)((uint16_t)(hi_word) << ((1U) & 0x1FU));
    acc = (uint16_t)(rotl16((uint16_t)(acc), (uint8_t)(1U)));
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_007F;
    hi_word = (uint16_t)((uint16_t)(hi_word) + (uint16_t)(dst_off));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0U) + carry_bit);
    mem_wr16(data_seg, (uint16_t)(src_off + 0x1U), (uint16_t)(hi_word));
    mem_wr16(data_seg, (uint16_t)(src_off + 0x3U), (uint16_t)(acc));
    data_seg = (uint16_t)(data_seg);
    extra_seg = (uint16_t)(extra_seg);
    base = (uint16_t)(base);
    count = (uint16_t)(count);
    hi_word = (uint16_t)(hi_word);
    return acc;
}

/**
 * @brief Post display ipc/dma test: Execute subsystem operation (init)
 * @address 8542:0000 (phys 0x85420, 179 bytes)
 * @strings "4;7m"
 */
uint16_t post_dsy_handle_operation_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8542U;
    uint16_t extra_seg = 0x8542U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t carry_bit = 0U;
    (void)mode_arg;
    (void)idx_arg;

    hi_word = (uint16_t)(flags_arg);
    count = (uint16_t)(hi_word);
    acc = (uint16_t)(0xAAAAU);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_fill16(extra_seg, dst_off, acc, count);
    count = (uint16_t)(hi_word);
    base = (uint16_t)(0xCCCCU);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
L_0020:
    /* scasw ax, word ptr es:[di] */
    if (acc != 0U) goto L_0070;
    mem_wr16(extra_seg, (uint16_t)(dst_off - 0x2U), (uint16_t)(base));
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_0020;
    acc = (uint16_t)(base);
    count = (uint16_t)(hi_word);
    base = (uint16_t)(0xF0F0U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
L_0033:
    /* scasw ax, word ptr es:[di] */
    if (acc != 0U) goto L_0070;
    mem_wr16(extra_seg, (uint16_t)(dst_off - 0x2U), (uint16_t)(base));
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_0033;
    acc = (uint16_t)(base);
    count = (uint16_t)(hi_word);
    base = (uint16_t)(0x5555U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
L_0046:
    /* scasw ax, word ptr es:[di] */
    if (acc != 0U) goto L_0070;
    mem_wr16(extra_seg, (uint16_t)(dst_off - 0x2U), (uint16_t)(base));
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_0046;
    acc = (uint16_t)(base);
    count = (uint16_t)(hi_word);
    base = (uint16_t)(0xAAAAU);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
L_0059:
    /* scasw ax, word ptr es:[di] */
    if (acc != 0U) goto L_0070;
    mem_wr16(extra_seg, (uint16_t)(dst_off - 0x2U), (uint16_t)(base));
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_0059;
    acc = (uint16_t)(base);
    count = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
L_0069:
    /* scasw ax, word ptr es:[di] */
    if (acc != 0U) goto L_0070;
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_0069;
    acc = (uint16_t)(base);
L_0070:
    dst_off = (uint16_t)((uint16_t)(dst_off) - (uint16_t)(2U));
    base = (uint16_t)(acc);
    acc = (uint16_t)(0U);
    hi_word = (uint16_t)(extra_seg);
    count = (uint16_t)(4U);
L_007D:
    hi_word = (uint16_t)((uint16_t)(hi_word) << ((1U) & 0x1FU));
    acc = (uint16_t)(rotl16((uint16_t)(acc), (uint8_t)(1U)));
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_007D;
    hi_word = (uint16_t)((uint16_t)(hi_word) + (uint16_t)(dst_off));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0U) + carry_bit);
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x10U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x10U) + 2U));
    if ((uint16_t)(base) == (uint16_t)(mem_rd16(extra_seg, dst_off))) goto L_0096;
    mem_wr8(data_seg, src_off, (uint8_t)(0x31U));
    goto L_0099;
L_0096:
    mem_wr8(data_seg, src_off, (uint8_t)(0x30U));
L_0099:
    mem_wr16(data_seg, (uint16_t)(src_off + 0x1U), (uint16_t)(hi_word));
    mem_wr16(data_seg, (uint16_t)(src_off + 0x3U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(src_off + 0x5U), (uint16_t)(base));
    base = (uint16_t)(mem_rd16(extra_seg, dst_off));
    mem_wr16(data_seg, (uint16_t)(src_off + 0x9U), (uint16_t)(base));
    data_seg = (uint16_t)(data_seg);
    extra_seg = (uint16_t)(extra_seg);
    base = (uint16_t)(base);
    count = (uint16_t)(count);
    hi_word = (uint16_t)(hi_word);
    return acc;
}

/**
 * @brief Post display ipc/dma test: Update compact parameter/status word (init)
 * @address 854E:0000 (phys 0x854E0, 27 bytes)
 */
uint16_t post_dsy_set_param_word_init(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t dst_off = 0U;
    uint16_t extra_seg = 0x854EU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;

    count = (uint16_t)(flags_arg);
    acc = (uint16_t)(0xDEADU);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_fill16(extra_seg, dst_off, acc, count);
    extra_seg = (uint16_t)(extra_seg);
    count = (uint16_t)(count);
    return acc;
}

/**
 * @brief Post display ipc/dma test: Update compact parameter/status word (reset)
 * @address 8550:0000 (phys 0x85500, 35 bytes)
 */
uint16_t post_dsy_set_param_word_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_sp = 0U;

    acc = (uint16_t)(stack_sp);
    acc = (uint16_t)(rotr16((uint16_t)(acc), (uint8_t)(1U)));
    if (acc != 0U) goto L_000E;
    goto L_000F;
L_000E:
    stack_sp = (uint16_t)((uint16_t)(stack_sp) - 1U);
L_000F:
    acc = (uint16_t)(flags_arg);
    acc = (uint16_t)(mode_arg);
    acc = indirect_call_far((uint32_t)(idx_arg), acc, acc);
    return acc;
}

/**
 * @brief Post display ipc/dma test: Update compact parameter/status word (setup)
 * @address 8553:0000 (phys 0x85530, 27 bytes)
 */
uint16_t post_dsy_set_param_word_setup(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8553U;
    uint16_t extra_seg = 0x8553U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;
    (void)flags_arg;

    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    count = (uint16_t)(idx_arg);
    mem_copy16(extra_seg, dst_off, data_seg, src_off, count);
    extra_seg = (uint16_t)(extra_seg);
    data_seg = (uint16_t)(data_seg);
    return acc;
}

/**
 * @brief Post display ipc/dma test: Process subsystem entry/record
 * @address 8555:0000 (phys 0x85550, 48 bytes)
 */
uint16_t post_dsy_process_entry(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8555U;
    uint16_t extra_seg = 0x8555U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;
    (void)flags_arg;

    acc = (uint16_t)(idx_arg);
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(2U));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(acc));
    count = (uint16_t)(idx_arg);
L_001D:
    if (count == 0U) goto L_0028;
    mem_copy16(extra_seg, dst_off, data_seg, src_off, 1U);
    src_off = (uint16_t)((uint16_t)(src_off) - (uint16_t)(4U));
    dst_off = (uint16_t)((uint16_t)(dst_off) - (uint16_t)(4U));
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_001D;
L_0028:
    extra_seg = (uint16_t)(extra_seg);
    data_seg = (uint16_t)(data_seg);
    return acc;
}

/**
 * @brief Initialize NVRAM structures post-POST
 * @address 8558:0099 (phys 0x85619, 100 bytes)
 */
uint16_t bank0_nvram_init(void)
{
    uint16_t acc = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)(4U);
    acc = (uint16_t)(0x3302U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xFFU);
    acc = diag_delay_spin(acc);
    acc = (uint16_t)(0x22U);
    acc = (uint16_t)(0x3302U);
    acc = io_out8(acc, acc);
    cur_val = (uint16_t)(0U);
L_00D0:
    if ((uint16_t)(cur_val) >= (uint16_t)(0x41U)) goto L_00F7;
    acc = (uint16_t)(0xFFU);
    acc = diag_delay_spin(acc);
    acc = (uint16_t)(0xE0U);
    acc = (uint16_t)(0x3302U);
    acc = io_out8(acc, acc);
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_00D0;
L_00F7:
    return acc;
}

/**
 * @brief Post 8279 front-panel test: Poll/delay for hardware timing completion
 * @address 8558:00FD (phys 0x8567D, 572 bytes)
 */
uint16_t post_kbd_poll_hw_timing(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8558U;
    uint16_t extra_seg = 0x8558U;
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
    (void)mode_arg;

    cur_val = (uint16_t)(0x3300U);
    res_code = (uint16_t)(0xAAU);
    active_id = (uint16_t)(0xCCU);
    retry_cnt = (uint16_t)(0xF0U);
    match_flag = (uint16_t)(0x55U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    acc = (uint16_t)(match_flag);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    acc = bank0_nvram_init();
    acc = (uint16_t)(0x70U);
    acc = (uint16_t)(0x3302U);
    acc = io_out8(acc, acc);
    work_word = (uint16_t)(0U);
L_0147:
    if ((int16_t)(work_word) >= (int16_t)(8U)) goto L_0176;
    acc = (uint16_t)(frame_bp);
    hi_word = (uint16_t)(stack_seg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(work_word));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0x18U));
    acc = (uint16_t)(0x3300U);
    acc = io_in8_ptr(acc, acc, hi_word);
    acc = (uint16_t)(0xFFU);
    acc = diag_delay_spin(acc);
    work_word = (uint16_t)((uint16_t)(work_word) + 1U);
    goto L_0147;
L_0176:
    acc = (uint16_t)(0x90U);
    acc = (uint16_t)(0x3302U);
    acc = io_out8(acc, acc);
    work_word = (uint16_t)(0U);
L_018B:
    if ((int16_t)(work_word) >= (int16_t)(8U)) goto L_01A5;
    acc = (uint16_t)(0x3300U);
    acc = io_out8(acc, res_code);
    work_word = (uint16_t)((uint16_t)(work_word) + 1U);
    goto L_018B;
L_01A5:
    work_word = (uint16_t)(0xFFFFU);
    saved_val = (uint16_t)(1U);
    entry_seg = (uint16_t)(1U);
L_01B4:
    if ((int16_t)(entry_seg) < (int16_t)(4U)) goto L_01BD;
    goto L_027E;
L_01BD:
    acc = (uint16_t)(saved_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(work_word));
    work_word = (uint16_t)(acc);
    if ((int16_t)(work_word) < (int16_t)(8U)) goto L_01CF;
    goto L_0270;
L_01CF:
    if ((int16_t)(work_word) >= (int16_t)(0U)) goto L_01D8;
    goto L_0270;
L_01D8:
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(0x60U));
    loop_idx = (uint16_t)(acc);
    acc = (uint16_t)(0x3302U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0x3300U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    dst_off = (uint16_t)(entry_seg);
    dst_off = (uint16_t)((uint16_t)(dst_off) - 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(frame_bp));
    data_seg = (uint16_t)(stack_seg);
    acc = (uint16_t)(tmp_word);
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off - 0x20U)))) goto L_023F;
    if ((uint16_t)(state_val) == (uint16_t)(1U)) goto L_023F;
    state_val = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
    src_off = (uint16_t)(entry_seg);
    src_off = (uint16_t)((uint16_t)(src_off) - 1U);
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(frame_bp));
    extra_seg = (uint16_t)(stack_seg);
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off - 0x20U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    acc = (uint16_t)(tmp_word);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    acc = (uint16_t)(work_word);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(cur_val));
    cur_val = (uint16_t)(acc);
L_023F:
    acc = (uint16_t)(work_word);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(0x80U));
    entry_off = (uint16_t)(acc);
    acc = (uint16_t)(0x3302U);
    acc = io_out8(acc, acc);
    dst_off = (uint16_t)(entry_seg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(frame_bp));
    data_seg = (uint16_t)(stack_seg);
    acc = (uint16_t)(0x3300U);
    acc = io_out8(acc, mem_rd16(data_seg, (uint16_t)(dst_off - 0x20U)));
    goto L_01BD;
L_0270:
    acc = (uint16_t)(saved_val);
    acc = (uint16_t)(0U - (uint16_t)(acc));
    saved_val = (uint16_t)(acc);
    entry_seg = (uint16_t)((uint16_t)(entry_seg) + 1U);
    goto L_01B4;
L_027E:
    work_word = (uint16_t)(7U);
L_0283:
    if ((int16_t)(work_word) >= (int16_t)(0U)) goto L_028C;
    goto L_0315;
L_028C:
    acc = (uint16_t)(work_word);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(0x60U));
    loop_idx = (uint16_t)(acc);
    acc = (uint16_t)(0x3302U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0x3300U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    acc = (uint16_t)(tmp_word);
    if ((uint16_t)(acc) == (uint16_t)(match_flag)) goto L_02E1;
    if ((uint16_t)(state_val) == (uint16_t)(1U)) goto L_02E1;
    state_val = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
    acc = (uint16_t)(match_flag);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    acc = (uint16_t)(tmp_word);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    acc = (uint16_t)(work_word);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(cur_val));
    cur_val = (uint16_t)(acc);
L_02E1:
    acc = (uint16_t)(work_word);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(0x80U));
    entry_off = (uint16_t)(acc);
    acc = (uint16_t)(0x3302U);
    acc = io_out8(acc, acc);
    dst_off = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(stack_seg);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(work_word));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off - 0x18U)));
    /* cwde  */
    acc = (uint16_t)(0x3300U);
    acc = io_out8(acc, acc);
    work_word = (uint16_t)((uint16_t)(work_word) - 1U);
    goto L_0283;
L_0315:
    acc = (uint16_t)(cur_val);
    /* cdq  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(hi_word));
    acc = bank0_nvram_init();
    acc = (uint16_t)(0x7FFFU);
    acc = diag_delay_spin(acc);
    (void)loop_idx;
    (void)entry_off;
    (void)retry_cnt;
    (void)active_id;
    return acc;
}

/**
 * @brief Post 8279 front-panel test: Poll/delay for hardware timing completion (init)
 * @address 8558:0339 (phys 0x858B9, 512 bytes)
 */
uint16_t post_kbd_poll_hw_timing_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8558U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    (void)mode_arg;

    tmp_word = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x3300U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    acc = (uint16_t)(0U);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    acc = (uint16_t)(0x70U);
    acc = (uint16_t)(0x3302U);
    acc = io_out8(acc, acc);
    cur_val = (uint16_t)(0U);
L_0373:
    if ((int16_t)(cur_val) >= (int16_t)(8U)) goto L_03A2;
    acc = (uint16_t)(frame_bp);
    hi_word = (uint16_t)(stack_seg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(cur_val));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0x10U));
    acc = (uint16_t)(0x3300U);
    acc = io_in8_ptr(acc, acc, hi_word);
    acc = (uint16_t)(0xFFU);
    acc = diag_delay_spin(acc);
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_0373;
L_03A2:
    acc = bank0_nvram_init();
    acc = (uint16_t)(0xDDU);
    acc = (uint16_t)(0x3302U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0x3302U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x80U));
    if ((uint16_t)(acc) == (uint16_t)(0x80U)) goto L_03F6;
    tmp_word = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0x80U));
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x80U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x3302U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
L_03F6:
    acc = (uint16_t)(0xFFU);
    acc = diag_delay_spin(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0x3302U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x80U));
    if ((uint16_t)(acc) != (uint16_t)(0x80U)) goto L_0447;
    if ((uint16_t)(tmp_word) == (uint16_t)(1U)) goto L_0447;
    tmp_word = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x32U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0U));
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x80U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x3302U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
L_0447:
    acc = (uint16_t)(0x60U);
    acc = (uint16_t)(0x3302U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0x3300U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    if ((uint16_t)(loop_idx) == (uint16_t)(0xFFU)) goto L_048B;
    if ((uint16_t)(tmp_word) == (uint16_t)(1U)) goto L_048B;
    tmp_word = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x33U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0xFFU));
    acc = (uint16_t)(loop_idx);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
L_048B:
    acc = (uint16_t)(0xD3U);
    acc = (uint16_t)(0x3302U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xFFU);
    acc = diag_delay_spin(acc);
    acc = (uint16_t)(0x60U);
    acc = (uint16_t)(0x3302U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0x3300U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    if ((uint16_t)(loop_idx) == (uint16_t)(0U)) goto L_04EA;
    if ((uint16_t)(tmp_word) == (uint16_t)(1U)) goto L_04EA;
    tmp_word = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x34U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0U));
    acc = (uint16_t)(loop_idx);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
L_04EA:
    acc = bank0_nvram_init();
    acc = (uint16_t)(0x90U);
    acc = (uint16_t)(0x3302U);
    acc = io_out8(acc, acc);
    cur_val = (uint16_t)(0U);
L_0504:
    if ((int16_t)(cur_val) >= (int16_t)(8U)) goto L_0527;
    dst_off = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(stack_seg);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(cur_val));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off - 0x10U)));
    /* cwde  */
    acc = (uint16_t)(0x3300U);
    acc = io_out8(acc, acc);
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_0504;
L_0527:
    acc = (uint16_t)(0x7FFFU);
    acc = diag_delay_spin(acc);
    return acc;
}

/**
 * @brief POST[14] (LED 0x0E): 8279 / Front-panel interface test
 * @address 8558:0539 (phys 0x85AB9, 235 bytes)
 */
uint16_t post_8279_front_panel(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8558U;
    uint16_t extra_seg = 0x8558U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;

    acc = bank0_nvram_init();
    acc = (uint16_t)(4U);
    acc = (uint16_t)(0U);
    acc = common_ipc_init_channel(acc, acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0559;
    goto L_05FF;
L_0559:
    acc = (uint16_t)(0x24U);
    acc = common_ipc_post_cmd(acc);
    acc = (uint16_t)(4U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x3400U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0x400U);
    acc = diag_delay_spin(acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x3400U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0x400U);
    acc = diag_delay_abortable(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x3302U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0x24U));
    src_off = (uint16_t)(mem_rd16(0x8558U, 0x624U));
    extra_seg = mem_rd16(0x8558U, (uint16_t)(0x624U + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    dst_off = (uint16_t)(mem_rd16(0x8558U, 0x624U));
    data_seg = mem_rd16(0x8558U, (uint16_t)(0x624U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0x24U)) goto L_05DE;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
L_05DE:
    acc = (uint16_t)(4U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0x24U);
    acc = common_ipc_wait_reply(acc);
    goto L_060F;
L_05FF:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(4U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x32U));
L_060F:
    acc = bank0_nvram_init();
    acc = (uint16_t)(0x7FFFU);
    acc = diag_delay_spin(acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    return acc;
}

/**
 * @brief Check NVRAM for Extended Diagnostics request (0x07CF)
 * @address 85BB:0000 (phys 0x85BB0, 162 bytes)
 */
uint16_t bank0_check_diag_request(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x85BBU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    (void)mode_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x3300U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0x7FFU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(0x7FFU));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x3400U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = post_test_8279_fifo_drain(acc, stack_seg);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x3400U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0x3FFFU);
    acc = diag_delay_spin(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = post_test_8279_fifo_drain(acc, stack_seg);
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x7FU));
    loop_idx = (uint16_t)(acc);
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) & (uint16_t)(0xFU));
    SET_LO(count, 4U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(dst_off));
    loop_idx = (uint16_t)(acc);
    if ((uint16_t)(loop_idx) == (uint16_t)(0x7FFU)) goto L_0090;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
L_0090:
    acc = (uint16_t)(0x7FFFU);
    acc = diag_delay_spin(acc);
    return acc;
}

/**
 * @brief Post 8279 front-panel test: Send IPC/VRTX notification message
 * @address 85BB:00A2 (phys 0x85C52, 759 bytes)
 */
uint16_t post_kbd_send_ipc_msg(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x85BBU;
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
    (void)mode_arg;

    retry_cnt = (uint16_t)(0U);
    work_word = (uint16_t)(0U);
L_00B4:
    if ((int16_t)(work_word) >= (int16_t)(8U)) goto L_00D5;
    dst_off = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(stack_seg);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(work_word));
    mem_wr8(data_seg, (uint16_t)(dst_off - 0x2AU), (uint8_t)(0x32U));
    acc = common_rom_f5f3_0ab2_fn(work_word);
    work_word = (uint16_t)((uint16_t)(work_word) + 1U);
    goto L_00B4;
L_00D5:
    acc = (uint16_t)(0x32U);
    SET_LO(active_id, LO_BYTE(acc));
    SET_HI(acc, 0U);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x21U), (uint8_t)(LO_BYTE(acc)));
    SET_HI(acc, 0U);
    SET_LO(res_code, LO_BYTE(acc));
    acc = bank0_nvram_init();
    acc = diag_prepare_screen();
    dst_off = (uint16_t)(mem_rd16(0x85BBU, 0x3A6U));
    data_seg = mem_rd16(0x85BBU, (uint16_t)(0x3A6U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x85BBU, 0x3A2U));
    data_seg = mem_rd16(0x85BBU, (uint16_t)(0x3A2U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x85BBU, 0x39EU));
    data_seg = mem_rd16(0x85BBU, (uint16_t)(0x39EU + 2U));
    dst_off = (uint16_t)(mem_rd16(0x85BBU, 0x39AU));
    data_seg = mem_rd16(0x85BBU, (uint16_t)(0x39AU + 2U));
    acc = diag_scr_process_entry_init(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off));
    work_word = (uint16_t)(0U);
L_0118:
    if ((int16_t)(work_word) >= (int16_t)(0x11U)) goto L_016B;
    acc = (uint16_t)(0xEU);
    acc = (uint16_t)(work_word);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x85BBU, 0x3AAU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x49AU));
    hi_word = (uint16_t)(0x85BBU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = memcpy_ds(acc, stack_seg, acc, hi_word, acc);
    dst_off = (uint16_t)(mem_rd16(0x85BBU, 0x3ACU));
    data_seg = mem_rd16(0x85BBU, (uint16_t)(0x3ACU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    loop_idx = (uint16_t)(acc);
    dst_off = (uint16_t)(work_word);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = dtex_dispatch_state_sync(acc, stack_seg, mem_rd16(0x85BBU, (uint16_t)(dst_off + 0x456U)), mem_rd16(0x85BBU, (uint16_t)(dst_off + 0x458U)));
    work_word = (uint16_t)((uint16_t)(work_word) + 1U);
    goto L_0118;
L_016B:
    work_word = (uint16_t)(0U);
L_0170:
    if ((int16_t)(work_word) >= (int16_t)(0xBU)) goto L_01D6;
    acc = (uint16_t)(0xEU);
    acc = (uint16_t)(work_word);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x85BBU, 0x3AAU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x3BCU));
    hi_word = (uint16_t)(0x85BBU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = memcpy_ds(acc, stack_seg, acc, hi_word, acc);
    dst_off = (uint16_t)(mem_rd16(0x85BBU, 0x3ACU));
    data_seg = mem_rd16(0x85BBU, (uint16_t)(0x3ACU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    loop_idx = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = dtex_dispatch_state_sync(acc, stack_seg, mem_rd16(0x85BBU, 0x3B0U), mem_rd16(0x85BBU, 0x3B2U));
    entry_seg = (uint16_t)((uint16_t)(entry_seg) + 1U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = dtex_dispatch_state_sync(acc, stack_seg, mem_rd16(0x85BBU, 0x3B0U), mem_rd16(0x85BBU, 0x3B2U));
    work_word = (uint16_t)((uint16_t)(work_word) + 1U);
    goto L_0170;
L_01D6:
    acc = dtex_input_value_out();
L_01DB:
    dst_off = (uint16_t)(mem_rd16(0x85BBU, 0x3B4U));
    data_seg = mem_rd16(0x85BBU, (uint16_t)(0x3B4U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) goto L_01F9;
    acc = vrtx_qsignal(acc);
    dst_off = (uint16_t)(mem_rd16(0x85BBU, 0x3B4U));
    data_seg = mem_rd16(0x85BBU, (uint16_t)(0x3B4U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xFFFFU));
L_01F9:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    dst_off = (uint16_t)(mem_rd16(0x85BBU, 0x3B8U));
    data_seg = mem_rd16(0x85BBU, (uint16_t)(0x3B8U + 2U));
    acc = common_ipc_recv_msg(mem_rd16(data_seg, dst_off), acc, stack_seg, acc, acc);
    match_flag = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(frame_bp - 0x2BU));
    acc = (uint16_t)(0x4202U);
    acc = io_in8_ptr(acc, acc, stack_seg);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x2BU), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp - 0x2BU))) & (uint8_t)(1U)));
    if ((uint16_t)(match_flag) != (uint16_t)(0U)) goto L_0238;
    if ((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp - 0x2BU))) != (uint8_t)(1U)) goto L_01F9;
L_0238:
    if ((uint16_t)(match_flag) == (uint16_t)(1U)) goto L_0241;
    goto L_0325;
L_0241:
    dst_off = (uint16_t)(mem_rd16(0x85BBU, 0x3B4U));
    data_seg = mem_rd16(0x85BBU, (uint16_t)(0x3B4U + 2U));
    acc = (uint16_t)(tmp_word);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    acc = dtex_dispatch_state_close(state_val, cur_val, 0U);
    SET_LO(field_seg, LO_BYTE(acc));
    if ((uint16_t)(state_val) == (uint16_t)(0xBU)) goto L_0265;
    goto L_0347;
L_0265:
    acc = common_rom_f5f3_0b83_fn();
    acc = (uint16_t)(0xEU);
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x85BBU, 0x3AAU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x3BCU));
    hi_word = (uint16_t)(0x85BBU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = memcpy_ds(acc, stack_seg, acc, hi_word, acc);
    dst_off = (uint16_t)(mem_rd16(0x85BBU, 0x3ACU));
    data_seg = mem_rd16(0x85BBU, (uint16_t)(0x3ACU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    loop_idx = (uint16_t)(acc);
    dst_off = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(stack_seg);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(cur_val));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off - 0x2AU))) != (uint8_t)(0x33U)) goto L_02C4;
    if ((int16_t)(cur_val) >= (int16_t)(8U)) goto L_02B2;
    acc = common_rom_f5f3_0ab2_fn(cur_val);
L_02B2:
    dst_off = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(stack_seg);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(cur_val));
    mem_wr8(data_seg, (uint16_t)(dst_off - 0x2AU), (uint8_t)(0x32U));
    entry_off = (uint16_t)(2U);
    goto L_02F2;
L_02C4:
    dst_off = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(stack_seg);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(cur_val));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off - 0x2AU))) != (uint8_t)(0x32U)) goto L_02F2;
    if ((int16_t)(cur_val) >= (int16_t)(8U)) goto L_02E2;
    acc = common_rom_f5f3_0a17_fn(cur_val);
L_02E2:
    dst_off = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(stack_seg);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(cur_val));
    mem_wr8(data_seg, (uint16_t)(dst_off - 0x2AU), (uint8_t)(0x33U));
    entry_off = (uint16_t)(3U);
L_02F2:
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = dtex_dispatch_state_sync(acc, stack_seg, mem_rd16(0x85BBU, 0x3B0U), mem_rd16(0x85BBU, 0x3B2U));
    entry_seg = (uint16_t)((uint16_t)(entry_seg) + 1U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = dtex_dispatch_state_sync(acc, stack_seg, mem_rd16(0x85BBU, 0x3B0U), mem_rd16(0x85BBU, 0x3B2U));
    goto L_0347;
L_0325:
    acc = (uint16_t)((uint16_t)(uintptr_t)&field_off);
    acc = (uint16_t)(0x4206U);
    acc = io_in8_ptr(acc, acc, stack_seg);
    SET_LO(acc, LO_BYTE(field_off));
    SET_HI(acc, 0U);
    acc = dtex_dispatch_state_start(acc);
    SET_LO(field_seg, LO_BYTE(acc));
L_0347:
    if ((uint8_t)(LO_BYTE(field_seg)) == (uint8_t)(0x58U)) goto L_0350;
    goto L_01DB;
L_0350:
    acc = bank0_nvram_init();
    work_word = (uint16_t)(0U);
L_035A:
    if ((int16_t)(work_word) >= (int16_t)(8U)) goto L_0370;
    acc = common_rom_f5f3_0ab2_fn(work_word);
    work_word = (uint16_t)((uint16_t)(work_word) + 1U);
    goto L_035A;
L_0370:
    acc = (uint16_t)(5U);
    acc = common_rom_f5f3_0a17_fn(acc);
    acc = (uint16_t)(6U);
    acc = common_rom_f5f3_0a17_fn(acc);
    acc = dtex_process_entry_open();
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x20U));
    (void)loop_idx;
    (void)entry_off;
    (void)retry_cnt;
    return acc;
}

/**
 * @brief Post 8279 front-panel test: Poll/delay for hardware timing completion (reset)
 * @address 85BB:0620 (phys 0x861D0, 253 bytes)
 */
uint16_t post_kbd_poll_hw_timing_reset(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x85BBU;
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
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x3300U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x7U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xBU), (uint16_t)(0U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x3400U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = post_test_8279_fifo_drain(acc, stack_seg);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x3400U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0x3FFFU);
    acc = diag_delay_spin(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = post_test_8279_fifo_drain(acc, stack_seg);
    acc = (uint16_t)(cur_val);
    /* cdq  */
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    acc = (uint16_t)(state_val);
    /* cdq  */
    work_word = (uint16_t)(acc);
    saved_val = (uint16_t)(hi_word);
    acc = (uint16_t)(entry_seg);
    hi_word = (uint16_t)(entry_off);
    count = (uint16_t)(8U);
L_06AE:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    hi_word = (uint16_t)(rotl16((uint16_t)(hi_word), (uint8_t)(1U)));
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_06AE;
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(work_word));
    hi_word = (uint16_t)((uint16_t)(hi_word) | (uint16_t)(saved_val));
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    acc = (uint16_t)(tmp_word);
    /* cdq  */
    work_word = (uint16_t)(acc);
    saved_val = (uint16_t)(hi_word);
    acc = (uint16_t)(entry_seg);
    hi_word = (uint16_t)(entry_off);
    count = (uint16_t)(8U);
L_06D3:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    hi_word = (uint16_t)(rotl16((uint16_t)(hi_word), (uint8_t)(1U)));
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_06D3;
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(work_word));
    hi_word = (uint16_t)((uint16_t)(hi_word) | (uint16_t)(saved_val));
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    count = (uint16_t)(2U);
L_06E8:
    hi_word = (uint16_t)((uint16_t)(hi_word) >> ((1U) & 0x1FU));
    acc = (uint16_t)(rotr16((uint16_t)(acc), (uint8_t)(1U)));
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_06E8;
    hi_word = (uint16_t)((uint16_t)(hi_word) & (uint16_t)(0x3FU));
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(hi_word));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_070B;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
    acc = (uint16_t)(entry_seg);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xBU), (uint16_t)(hi_word));
L_070B:
    acc = (uint16_t)(0x7FFFU);
    acc = diag_delay_spin(acc);
    return acc;
}

/**
 * @brief Post 8279 front-panel test: Poll/delay for hardware timing completion (setup)
 * @address 85BB:071D (phys 0x862CD, 220 bytes)
 */
uint16_t post_kbd_poll_hw_timing_setup(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x85BBU;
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

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x3300U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x7U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xBU), (uint16_t)(0U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x3400U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = post_test_8279_fifo_drain(acc, stack_seg);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x3400U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0x3FFFU);
    acc = diag_delay_spin(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = post_test_8279_fifo_drain(acc, stack_seg);
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) & (uint16_t)(7U));
    acc = (uint16_t)(dst_off);
    /* cdq  */
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
    acc = (uint16_t)(state_val);
    /* cdq  */
    saved_val = (uint16_t)(acc);
    entry_seg = (uint16_t)(hi_word);
    acc = (uint16_t)(entry_off);
    hi_word = (uint16_t)(loop_idx);
    count = (uint16_t)(8U);
L_07B1:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    hi_word = (uint16_t)(rotl16((uint16_t)(hi_word), (uint8_t)(1U)));
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_07B1;
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(saved_val));
    hi_word = (uint16_t)((uint16_t)(hi_word) | (uint16_t)(entry_seg));
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
    entry_off = (uint16_t)((uint16_t)(entry_off) & (uint16_t)(0x7FFU));
    loop_idx = (uint16_t)(0U);
    acc = (uint16_t)(entry_off);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(loop_idx));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_07E7;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
    acc = (uint16_t)(entry_off);
    hi_word = (uint16_t)(loop_idx);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xBU), (uint16_t)(hi_word));
L_07E7:
    acc = (uint16_t)(0x7FFFU);
    acc = diag_delay_spin(acc);
    return acc;
}

/**
 * @brief Post 8279 front-panel test: Poll/delay for hardware timing completion (config)
 * @address 85BB:07F9 (phys 0x863A9, 264 bytes)
 */
uint16_t post_kbd_poll_hw_timing_config(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x85BBU;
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
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x3300U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0xFFFFU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x7U), (uint16_t)(0x3FU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(0xFFFFU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xBU), (uint16_t)(0x3FU));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x3400U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0x3FFFU);
    acc = diag_delay_spin(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = post_test_8279_fifo_drain(acc, stack_seg);
    acc = (uint16_t)(cur_val);
    /* cdq  */
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    acc = (uint16_t)(state_val);
    /* cdq  */
    work_word = (uint16_t)(acc);
    saved_val = (uint16_t)(hi_word);
    acc = (uint16_t)(entry_seg);
    hi_word = (uint16_t)(entry_off);
    count = (uint16_t)(8U);
L_086A:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    hi_word = (uint16_t)(rotl16((uint16_t)(hi_word), (uint8_t)(1U)));
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_086A;
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(work_word));
    hi_word = (uint16_t)((uint16_t)(hi_word) | (uint16_t)(saved_val));
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    acc = (uint16_t)(tmp_word);
    /* cdq  */
    work_word = (uint16_t)(acc);
    saved_val = (uint16_t)(hi_word);
    acc = (uint16_t)(entry_seg);
    hi_word = (uint16_t)(entry_off);
    count = (uint16_t)(8U);
L_088F:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    hi_word = (uint16_t)(rotl16((uint16_t)(hi_word), (uint8_t)(1U)));
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_088F;
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(work_word));
    hi_word = (uint16_t)((uint16_t)(hi_word) | (uint16_t)(saved_val));
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    count = (uint16_t)(2U);
L_08A4:
    hi_word = (uint16_t)((uint16_t)(hi_word) >> ((1U) & 0x1FU));
    acc = (uint16_t)(rotr16((uint16_t)(acc), (uint8_t)(1U)));
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_08A4;
    hi_word = (uint16_t)((uint16_t)(hi_word) & (uint16_t)(0x3FU));
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    if ((uint16_t)(entry_off) != (uint16_t)(0x3FU)) goto L_08C0;
    if ((uint16_t)(entry_seg) == (uint16_t)(0U)) goto L_08D2;
L_08C0:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
    acc = (uint16_t)(entry_seg);
    hi_word = (uint16_t)(entry_off);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xBU), (uint16_t)(hi_word));
L_08D2:
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x3400U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = post_test_8279_fifo_drain(acc, stack_seg);
    acc = (uint16_t)(0x7FFFU);
    acc = diag_delay_spin(acc);
    return acc;
}

/**
 * @brief Post 8279 front-panel test: Poll/delay for hardware timing completion (open)
 * @address 85BB:0901 (phys 0x864B1, 225 bytes)
 */
uint16_t post_kbd_poll_hw_timing_open(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x85BBU;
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

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x3300U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0x7FFU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x7U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(0x7FFU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xBU), (uint16_t)(0U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x3400U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0x3FFFU);
    acc = diag_delay_spin(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = post_test_8279_fifo_drain(acc, stack_seg);
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) & (uint16_t)(7U));
    acc = (uint16_t)(dst_off);
    /* cdq  */
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
    acc = (uint16_t)(state_val);
    /* cdq  */
    saved_val = (uint16_t)(acc);
    entry_seg = (uint16_t)(hi_word);
    acc = (uint16_t)(entry_off);
    hi_word = (uint16_t)(loop_idx);
    count = (uint16_t)(8U);
L_0978:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    hi_word = (uint16_t)(rotl16((uint16_t)(hi_word), (uint8_t)(1U)));
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_0978;
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(saved_val));
    hi_word = (uint16_t)((uint16_t)(hi_word) | (uint16_t)(entry_seg));
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
    entry_off = (uint16_t)((uint16_t)(entry_off) & (uint16_t)(0x7FFU));
    loop_idx = (uint16_t)(0U);
    if ((uint16_t)(loop_idx) != (uint16_t)(0U)) goto L_09A1;
    if ((uint16_t)(entry_off) == (uint16_t)(0x7FFU)) goto L_09B3;
L_09A1:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
    acc = (uint16_t)(entry_off);
    hi_word = (uint16_t)(loop_idx);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xBU), (uint16_t)(hi_word));
L_09B3:
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x3400U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = post_test_8279_fifo_drain(acc, stack_seg);
    acc = (uint16_t)(0x7FFFU);
    acc = diag_delay_spin(acc);
    return acc;
}

/**
 * @brief Post 8279 front-panel test: Send IPC/VRTX notification message (init)
 * @address 85BB:09E2 (phys 0x86592, 408 bytes)
 */
uint16_t post_kbd_send_ipc_msg_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x85BBU;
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
    (void)mode_arg;

    acc = bank0_nvram_init();
    acc = diag_prepare_screen();
    dst_off = (uint16_t)(mem_rd16(0x85BBU, 0x55AU));
    data_seg = mem_rd16(0x85BBU, (uint16_t)(0x55AU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    cur_val = (uint16_t)(acc);
    entry_seg = (uint16_t)(0xAU);
    entry_off = (uint16_t)(0U);
    tmp_word = (uint16_t)(0x225U);
    acc = (uint16_t)(0x2BFU);
    state_val = (uint16_t)(acc);
    loop_idx = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = dtex_dispatch_state_commit(acc);
    retry_cnt = (uint16_t)(0U);
L_0A28:
    if ((int16_t)(retry_cnt) > (int16_t)(0x2BU)) goto L_0A69;
    acc = (uint16_t)(0x2BU);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(retry_cnt));
    SET_LO(count, 4U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    state_val = (uint16_t)(acc);
    loop_idx = (uint16_t)(acc);
    acc = (uint16_t)(retry_cnt);
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(0x85BBU, 0x55EU)); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    if ((uint16_t)(hi_word) == (uint16_t)(0U)) goto L_0A52;
    entry_seg = (uint16_t)(0xAU);
    goto L_0A57;
L_0A52:
    entry_seg = (uint16_t)(6U);
L_0A57:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = dtex_dispatch_state_commit(acc);
    retry_cnt = (uint16_t)((uint16_t)(retry_cnt) + 1U);
    goto L_0A28;
L_0A69:
    loop_idx = (uint16_t)(0U);
    state_val = (uint16_t)(0x2BFU);
    retry_cnt = (uint16_t)(0U);
L_0A78:
    if ((int16_t)(retry_cnt) > (int16_t)(0x37U)) goto L_0AB7;
    acc = (uint16_t)(retry_cnt);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x85BBU, 0x560U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    tmp_word = (uint16_t)(acc);
    entry_off = (uint16_t)(acc);
    acc = (uint16_t)(retry_cnt);
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(0x85BBU, 0x562U)); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    if ((uint16_t)(hi_word) != (uint16_t)(0U)) goto L_0AA0;
    entry_seg = (uint16_t)(0xAU);
    goto L_0AA5;
L_0AA0:
    entry_seg = (uint16_t)(6U);
L_0AA5:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = dtex_dispatch_state_commit(acc);
    retry_cnt = (uint16_t)((uint16_t)(retry_cnt) + 1U);
    goto L_0A78;
L_0AB7:
    acc = dtex_input_value_out();
L_0ABC:
    dst_off = (uint16_t)(mem_rd16(0x85BBU, 0x564U));
    data_seg = mem_rd16(0x85BBU, (uint16_t)(0x564U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) goto L_0ADA;
    acc = vrtx_qsignal(acc);
    dst_off = (uint16_t)(mem_rd16(0x85BBU, 0x564U));
    data_seg = mem_rd16(0x85BBU, (uint16_t)(0x564U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xFFFFU));
L_0ADA:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&match_flag);
    dst_off = (uint16_t)(mem_rd16(0x85BBU, 0x568U));
    data_seg = mem_rd16(0x85BBU, (uint16_t)(0x568U + 2U));
    acc = common_ipc_recv_msg(mem_rd16(data_seg, dst_off), acc, stack_seg, acc, acc);
    active_id = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(frame_bp - 0x1BU));
    acc = (uint16_t)(0x4202U);
    acc = io_in8_ptr(acc, acc, stack_seg);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x1BU), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp - 0x1BU))) & (uint8_t)(1U)));
    if ((uint16_t)(active_id) != (uint16_t)(0U)) goto L_0B19;
    if ((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp - 0x1BU))) != (uint8_t)(1U)) goto L_0ADA;
L_0B19:
    if ((uint16_t)(active_id) != (uint16_t)(1U)) goto L_0B39;
    dst_off = (uint16_t)(mem_rd16(0x85BBU, 0x564U));
    data_seg = mem_rd16(0x85BBU, (uint16_t)(0x564U + 2U));
    acc = (uint16_t)(match_flag);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    acc = dtex_dispatch_state_close(work_word, saved_val, 0U);
    goto L_0B58;
L_0B39:
    acc = (uint16_t)((uint16_t)(uintptr_t)&res_code);
    acc = (uint16_t)(0x4206U);
    acc = io_in8_ptr(acc, acc, stack_seg);
    SET_LO(acc, LO_BYTE(res_code));
    SET_HI(acc, 0U);
    acc = dtex_dispatch_state_start(acc);
L_0B58:
    SET_LO(field_off, LO_BYTE(acc));
    if ((uint8_t)(LO_BYTE(field_off)) == (uint8_t)(0x58U)) goto L_0B64;
    goto L_0ABC;
L_0B64:
    acc = bank0_nvram_init();
    acc = dtex_process_entry_open();
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x20U));
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    (void)entry_off;
    return acc;
}

/**
 * @brief Post front-panel led/knob test: Execute subsystem operation
 * @address 8674:0099 (phys 0x867D9, 97 bytes)
 */
uint16_t post_fp_handle_operation(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8674U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    uint16_t saved_val = 0U;

    entry_off = (uint16_t)(0x80U);
    loop_idx = (uint16_t)(0xC0U);
    tmp_word = (uint16_t)(0xE0U);
    state_val = (uint16_t)(0xA0U);
    cur_val = (uint16_t)(0x80U);
    saved_val = (uint16_t)(0U);
L_00BF:
    acc = (uint16_t)(saved_val);
    if ((int16_t)(acc) >= (int16_t)(mode_arg)) goto L_00F4;
    entry_seg = (uint16_t)(0U);
L_00CC:
    if ((int16_t)(entry_seg) >= (int16_t)(5U)) goto L_00EF;
    dst_off = (uint16_t)(entry_seg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(frame_bp));
    data_seg = (uint16_t)(stack_seg);
    acc = (uint16_t)(0x203AU);
    acc = io_out8(acc, mem_rd16(data_seg, (uint16_t)(dst_off - 0xAU)));
    entry_seg = (uint16_t)((uint16_t)(entry_seg) + 1U);
    goto L_00CC;
L_00EF:
    saved_val = (uint16_t)((uint16_t)(saved_val) + 1U);
    goto L_00BF;
L_00F4:
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    (void)entry_off;
    return acc;
}

/**
 * @brief Post front-panel led/knob test: Poll/delay for hardware timing completion
 * @address 8674:00FA (phys 0x8683A, 333 bytes)
 */
uint16_t post_fp_poll_hw_timing(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8674U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    (void)mode_arg;

    state_val = (uint16_t)(0U);
    acc = (uint16_t)(flags_arg);
    /* cdq  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(hi_word));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(0U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    acc = fp_ctrl_pulse_reset();
    acc = (uint16_t)(0x1FFFU);
    acc = diag_delay_spin(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = io_in8_u16ptr(flags_arg, acc, stack_seg);
    cur_val = (uint16_t)((uint16_t)(cur_val) & (uint16_t)(0x3FU));
    if ((uint16_t)(cur_val) == (uint16_t)(0x3FU)) goto L_0163;
    state_val = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0x3FU));
    acc = (uint16_t)(cur_val);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
L_0163:
    acc = (uint16_t)(1U);
    acc = fp_led_walk_sequence(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = io_in8_u16ptr(flags_arg, acc, stack_seg);
    cur_val = (uint16_t)((uint16_t)(cur_val) & (uint16_t)(0x3FU));
    acc = (uint16_t)(cur_val);
    if ((uint16_t)(acc) == (uint16_t)(0x3EU)) goto L_01B8;
    if ((uint16_t)(acc) != (uint16_t)(0x3FU)) goto L_01C4;
    acc = (uint16_t)(1U);
    acc = fp_led_walk_sequence(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = io_in8_u16ptr(flags_arg, acc, stack_seg);
    cur_val = (uint16_t)((uint16_t)(cur_val) & (uint16_t)(0x3FU));
    if ((uint16_t)(cur_val) != (uint16_t)(0x3EU)) goto L_01C4;
L_01B8:
    acc = (uint16_t)(2U);
    acc = post_fp_handle_operation(acc);
L_01C4:
    acc = (uint16_t)(0x40U);
    acc = post_fp_handle_operation(acc);
    acc = (uint16_t)(1U);
    acc = fp_led_walk_sequence(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = io_in8_u16ptr(flags_arg, acc, stack_seg);
    cur_val = (uint16_t)((uint16_t)(cur_val) & (uint16_t)(0x3FU));
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_0203;
    acc = (uint16_t)(1U);
    acc = fp_led_walk_sequence(acc);
L_0203:
    acc = (uint16_t)(0x3FU);
    acc = fp_led_walk_sequence(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = io_in8_u16ptr(flags_arg, acc, stack_seg);
    cur_val = (uint16_t)((uint16_t)(cur_val) & (uint16_t)(0x3FU));
    if ((uint16_t)(cur_val) == (uint16_t)(0U)) goto L_0241;
    if ((uint16_t)(state_val) != (uint16_t)(0U)) goto L_0241;
    state_val = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x32U));
    acc = (uint16_t)(cur_val);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
L_0241:
    return acc;
}

/**
 * @brief Post front-panel led/knob test: Invoke subsystem helper action
 * @address 8674:0247 (phys 0x86987, 27 bytes)
 */
uint16_t post_fp_call_sub_action(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x202CU);
    acc = post_fp_poll_hw_timing(mode_arg, flags_arg);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Post front-panel led/knob test: Invoke subsystem helper action (init)
 * @address 8674:0262 (phys 0x869A2, 27 bytes)
 */
uint16_t post_fp_call_sub_action_init(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x202EU);
    acc = post_fp_poll_hw_timing(mode_arg, flags_arg);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Post front-panel led/knob test: Compute 80287 floating-point parameter value
 * @address 8674:027D (phys 0x869BD, 58 bytes)
 */
uint16_t post_fp_calc_fpu_value(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;

    fpu_wait();
    fpu_push(0.0);
    fpu_wait();
    acc = fpu_cmp(fpu_top(), fpu_rd_f64(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    (void)fpu_pop();
    acc = fpu_status_to_flags();
    if (acc != 0U) goto L_029C;
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    fpu_wait();
    fpu_set_top(fpu_top() + fpu_rd_f64(0x8674U, 0xC84U));
    goto L_02A6;
L_029C:
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    fpu_wait();
    fpu_set_top(fpu_top() - fpu_rd_f64(0x8674U, 0xC84U));
L_02A6:
    acc = fpu_push_double();
    acc = fpu_trunc_to_int();
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    return acc;
}

/**
 * @brief Post front-panel led/knob test: Compute 80287 floating-point parameter value (init)
 * @address 8674:02B7 (phys 0x869F7, 273 bytes)
 */
uint16_t post_fp_calc_fpu_value_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8674U;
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

    acc = (uint16_t)(flags_arg);
    entry_seg = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0x8674U, 0xC8CU));
    data_seg = mem_rd16(0x8674U, (uint16_t)(0xC8CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    cur_val = (uint16_t)(acc);
    fpu_wait();
    fpu_push((double)(int16_t)(mode_arg));
    fpu_wait();
    fpu_set_top(fpu_top() * fpu_rd_f64(0x8674U, 0xC90U));
    fpu_wait();
    fpu_set_top(fpu_top() * fpu_rd_f64(0x8674U, 0xC98U));
    fpu_wait();
    fpu_set_top(fpu_top() / fpu_rd_f64(0x8674U, 0xCA0U));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x24U), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x24U)));
    acc = fpu_push_double();
    acc = common_rom_f9e6_0014_fn();
    fpu_wait();
    fpu_set_top(fpu_top() * fpu_rd_f64(0x8674U, 0xCA8U));
    fpu_wait();
    fpu_set_top(fpu_top() + fpu_rd_f64(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x14U), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x24U)));
    acc = fpu_push_double();
    acc = common_rom_f9e6_0000_fn();
    fpu_wait();
    fpu_set_top(fpu_top() * fpu_rd_f64(0x8674U, 0xCA8U));
    fpu_wait();
    fpu_set_top(fpu_top() + fpu_rd_f64(stack_seg, (uint16_t)(frame_bp + 0x16U)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x1CU), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x14U)));
    acc = fpu_push_double();
    acc = post_fp_calc_fpu_value(0U);
    entry_off = (uint16_t)(acc);
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x1CU)));
    acc = fpu_push_double();
    acc = post_fp_calc_fpu_value(0U);
    loop_idx = (uint16_t)(acc);
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x24U)));
    acc = fpu_push_double();
    acc = common_rom_f9e6_0014_fn();
    fpu_wait();
    fpu_set_top(fpu_top() * fpu_rd_f64(0x8674U, 0xCB0U));
    fpu_wait();
    fpu_set_top(fpu_top() + fpu_rd_f64(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x14U), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x24U)));
    acc = fpu_push_double();
    acc = common_rom_f9e6_0000_fn();
    fpu_wait();
    fpu_set_top(fpu_top() * fpu_rd_f64(0x8674U, 0xCB0U));
    fpu_wait();
    fpu_set_top(fpu_top() + fpu_rd_f64(stack_seg, (uint16_t)(frame_bp + 0x16U)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x1CU), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x14U)));
    acc = fpu_push_double();
    acc = post_fp_calc_fpu_value(0U);
    tmp_word = (uint16_t)(acc);
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x1CU)));
    acc = fpu_push_double();
    acc = post_fp_calc_fpu_value(0U);
    state_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = dtex_dispatch_state_commit(acc);
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    (void)entry_off;
    return acc;
}

/**
 * @brief Post front-panel led/knob test: Compute 80287 floating-point parameter value (reset)
 * @address 8674:03C8 (phys 0x86B08, 303 bytes)
 */
uint16_t post_fp_calc_fpu_value_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8674U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    (void)mode_arg;
    (void)flags_arg;
    (void)idx_arg;

    entry_seg = (uint16_t)(0xBU);
    dst_off = (uint16_t)(mem_rd16(0x8674U, 0xC8CU));
    data_seg = mem_rd16(0x8674U, (uint16_t)(0xC8CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    cur_val = (uint16_t)(acc);
    fpu_wait();
    fpu_push(0.0);
    acc = fpu_push_double();
    acc = common_rom_f9e6_0014_fn();
    fpu_wait();
    fpu_set_top(fpu_top() * fpu_rd_f64(stack_seg, (uint16_t)(frame_bp + 0x1AU)));
    fpu_wait();
    fpu_set_top(fpu_top() + fpu_rd_f64(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x14U), fpu_pop());
    fpu_wait();
    fpu_push(0.0);
    acc = fpu_push_double();
    acc = common_rom_f9e6_0000_fn();
    fpu_wait();
    fpu_set_top(fpu_top() * fpu_rd_f64(stack_seg, (uint16_t)(frame_bp + 0x1AU)));
    fpu_wait();
    fpu_set_top(fpu_top() + fpu_rd_f64(stack_seg, (uint16_t)(frame_bp + 0x12U)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x1CU), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x14U)));
    acc = fpu_push_double();
    acc = post_fp_calc_fpu_value(0U);
    entry_off = (uint16_t)(acc);
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x1CU)));
    acc = fpu_push_double();
    acc = post_fp_calc_fpu_value(0U);
    loop_idx = (uint16_t)(acc);
    fpu_wait();
    fpu_push(fpu_rd_f64(0x8674U, 0xCB8U));
L_0445:
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x24U), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(0x8674U, 0xC90U));
    fpu_wait();
    fpu_set_top(fpu_top() * fpu_rd_f64(0x8674U, 0xC98U));
    fpu_wait();
    fpu_set_top(fpu_top() + fpu_rd_f64(0x8674U, 0xCB8U));
    fpu_wait();
    acc = fpu_cmp(fpu_top(), fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x24U)));
    (void)fpu_pop();
    acc = fpu_status_to_flags();
    if (acc != 0U) goto L_0469;
    goto L_04F1;
L_0469:
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x24U)));
    acc = fpu_push_double();
    acc = common_rom_f9e6_0014_fn();
    fpu_wait();
    fpu_set_top(fpu_top() * fpu_rd_f64(stack_seg, (uint16_t)(frame_bp + 0x1AU)));
    fpu_wait();
    fpu_set_top(fpu_top() + fpu_rd_f64(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x14U), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x24U)));
    acc = fpu_push_double();
    acc = common_rom_f9e6_0000_fn();
    fpu_wait();
    fpu_set_top(fpu_top() * fpu_rd_f64(stack_seg, (uint16_t)(frame_bp + 0x1AU)));
    fpu_wait();
    fpu_set_top(fpu_top() + fpu_rd_f64(stack_seg, (uint16_t)(frame_bp + 0x12U)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x1CU), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x14U)));
    acc = fpu_push_double();
    acc = post_fp_calc_fpu_value(0U);
    tmp_word = (uint16_t)(acc);
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x1CU)));
    acc = fpu_push_double();
    acc = post_fp_calc_fpu_value(0U);
    state_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = dtex_dispatch_state_commit(acc);
    acc = (uint16_t)(tmp_word);
    entry_off = (uint16_t)(acc);
    acc = (uint16_t)(state_val);
    loop_idx = (uint16_t)(acc);
    fpu_wait();
    fpu_push(fpu_rd_f64(0x8674U, 0xCB8U));
    fpu_wait();
    fpu_set_top(fpu_top() + fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x24U)));
    goto L_0445;
L_04F1:
    (void)cur_val;
    (void)loop_idx;
    (void)entry_off;
    return acc;
}

/**
 * @brief Post front-panel led/knob test: Process subsystem entry/record
 * @address 8674:04F7 (phys 0x86C37, 76 bytes)
 */
uint16_t post_fp_process_entry(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8674U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    uint16_t saved_val = 0U;

    acc = (uint16_t)(idx_arg);
    saved_val = (uint16_t)(acc);
    acc = (uint16_t)(val_arg);
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(2U);
    acc = (uint16_t)(cmd_arg);
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0x8674U, 0xC8CU));
    data_seg = mem_rd16(0x8674U, (uint16_t)(0xC8CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(1U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = dtex_dispatch_state_sync(acc, stack_seg, mode_arg, flags_arg);
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    (void)entry_off;
    (void)entry_seg;
    return acc;
}

/**
 * @brief Post front-panel led/knob test: Process subsystem entry/record (init)
 * @address 8674:0543 (phys 0x86C83, 55 bytes)
 * @strings "%02x"
 */
uint16_t post_fp_process_entry_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x1034U);
    acc = sprintf_a(mode_arg, flags_arg, acc, 0x8674U, cmd_arg);
    acc = (uint16_t)(2U);
    acc = post_fp_process_entry(mode_arg, flags_arg, idx_arg, val_arg, acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Post front-panel led/knob test: Compute 80287 floating-point parameter value (setup)
 * @address 8674:057A (phys 0x86CBA, 192 bytes)
 */
uint16_t post_fp_calc_fpu_value_setup(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8674U;
    uint16_t extra_seg = 0x8674U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    (void)mode_arg;
    (void)flags_arg;
    (void)idx_arg;
    (void)val_arg;
    (void)cmd_arg;
    (void)chan_arg;

    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp + 0x1EU)));
    acc = fpu_push_double(acc);
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp + 0x16U)));
    acc = fpu_push_double();
    acc = (uint16_t)(0xBU);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x12U) + 2U));
    acc = post_fp_calc_fpu_value_init(mem_rd16(data_seg, dst_off), acc, 0U, 0U);
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mem_rd16(extra_seg, src_off)));
    cur_val = (uint16_t)(acc);
    if ((int16_t)(cur_val) <= (int16_t)(0x20U)) goto L_05BD;
    cur_val = (uint16_t)((uint16_t)(cur_val) - (uint16_t)(0x40U));
    goto L_05C7;
L_05BD:
    if ((int16_t)(cur_val) >= (int16_t)(0U)) goto L_05C7;
    cur_val = (uint16_t)((uint16_t)(cur_val) + (uint16_t)(0x40U));
L_05C7:
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    acc = (uint16_t)(cur_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x12U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) - (uint16_t)(acc)));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((int16_t)(acc) <= (int16_t)(0x31U)) goto L_05E6;
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) - (uint16_t)(0x32U)));
    goto L_05F1;
L_05E6:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x12U) + 2U));
    if ((int16_t)(mem_rd16(data_seg, dst_off)) >= (int16_t)(0U)) goto L_05F1;
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + (uint16_t)(0x32U)));
L_05F1:
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp + 0x1EU)));
    acc = fpu_push_double();
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp + 0x16U)));
    acc = fpu_push_double();
    acc = (uint16_t)(0xFU);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x12U) + 2U));
    acc = post_fp_calc_fpu_value_init(mem_rd16(data_seg, dst_off), acc, 0U, 0U);
    acc = (uint16_t)(cur_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x26U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x26U) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)((uint8_t)(mem_rd8(data_seg, dst_off)) + (uint8_t)(LO_BYTE(acc))));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x26U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x26U) + 2U));
    if ((int8_t)(mem_rd8(data_seg, dst_off)) <= (int8_t)(0x7EU)) goto L_0629;
    mem_wr8(data_seg, dst_off, (uint8_t)((uint8_t)(mem_rd8(data_seg, dst_off)) - (uint8_t)(0x5FU)));
    goto L_0634;
L_0629:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x26U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x26U) + 2U));
    if ((int8_t)(mem_rd8(data_seg, dst_off)) >= (int8_t)(0x20U)) goto L_0634;
    mem_wr8(data_seg, dst_off, (uint8_t)((uint8_t)(mem_rd8(data_seg, dst_off)) + (uint8_t)(0x5FU)));
L_0634:
    return acc;
}

/**
 * @brief Post front-panel led/knob test: Send IPC/VRTX notification message
 * @address 8674:063A (phys 0x86D7A, 1610 bytes)
 */
uint16_t post_fp_send_ipc_msg(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8674U;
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
    (void)mode_arg;

    SET_LO(mode_val, 0x20U);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x37U), (uint8_t)(0x20U));
    SET_LO(item_val, 0U);
    SET_LO(mask_val, 0x20U);
    SET_LO(flag_bits, 0x20U);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x39U), (uint8_t)(0U));
    acc = fp_ctrl_pulse_reset();
    acc = diag_prepare_screen();
    dst_off = (uint16_t)(mem_rd16(0x8674U, 0xCCCU));
    data_seg = mem_rd16(0x8674U, (uint16_t)(0xCCCU + 2U));
    dst_off = (uint16_t)(mem_rd16(0x8674U, 0xCC8U));
    data_seg = mem_rd16(0x8674U, (uint16_t)(0xCC8U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x8674U, 0xCC4U));
    data_seg = mem_rd16(0x8674U, (uint16_t)(0xCC4U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x8674U, 0xCC0U));
    data_seg = mem_rd16(0x8674U, (uint16_t)(0xCC0U + 2U));
    acc = diag_scr_process_entry_init(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off));
    fpu_wait();
    fpu_push(fpu_rd_f64(0x8674U, 0xCA8U));
    acc = fpu_push_double();
    fpu_wait();
    fpu_push(fpu_rd_f64(0x8674U, 0xCD8U));
    acc = fpu_push_double();
    fpu_wait();
    fpu_push(fpu_rd_f64(0x8674U, 0xCD0U));
    acc = fpu_push_double();
    acc = post_fp_calc_fpu_value_reset(0U, 0U, 0U);
    fpu_wait();
    fpu_push(fpu_rd_f64(0x8674U, 0xCB0U));
    acc = fpu_push_double();
    fpu_wait();
    fpu_push(fpu_rd_f64(0x8674U, 0xCD8U));
    acc = fpu_push_double();
    fpu_wait();
    fpu_push(fpu_rd_f64(0x8674U, 0xCD0U));
    acc = fpu_push_double();
    acc = post_fp_calc_fpu_value_reset(0U, 0U, 0U);
    fpu_wait();
    fpu_push(fpu_rd_f64(0x8674U, 0xCA8U));
    acc = fpu_push_double();
    fpu_wait();
    fpu_push(fpu_rd_f64(0x8674U, 0xCE0U));
    acc = fpu_push_double();
    fpu_wait();
    fpu_push(fpu_rd_f64(0x8674U, 0xCD0U));
    acc = fpu_push_double();
    acc = post_fp_calc_fpu_value_reset(0U, 0U, 0U);
    fpu_wait();
    fpu_push(fpu_rd_f64(0x8674U, 0xCB0U));
    acc = fpu_push_double();
    fpu_wait();
    fpu_push(fpu_rd_f64(0x8674U, 0xCE0U));
    acc = fpu_push_double();
    fpu_wait();
    fpu_push(fpu_rd_f64(0x8674U, 0xCD0U));
    acc = fpu_push_double();
    acc = post_fp_calc_fpu_value_reset(0U, 0U, 0U);
    work_word = (uint16_t)(0U);
L_0731:
    if ((int16_t)(work_word) >= (int16_t)(0x32U)) goto L_0761;
    fpu_wait();
    fpu_push(fpu_rd_f64(0x8674U, 0xCD8U));
    acc = fpu_push_double();
    fpu_wait();
    fpu_push(fpu_rd_f64(0x8674U, 0xCD0U));
    acc = fpu_push_double();
    acc = (uint16_t)(0xBU);
    acc = post_fp_calc_fpu_value_init(work_word, acc, 0U, 0U);
    work_word = (uint16_t)((uint16_t)(work_word) + 1U);
    goto L_0731;
L_0761:
    work_word = (uint16_t)(0U);
L_0766:
    if ((int16_t)(work_word) >= (int16_t)(0x32U)) goto L_0796;
    fpu_wait();
    fpu_push(fpu_rd_f64(0x8674U, 0xCE0U));
    acc = fpu_push_double();
    fpu_wait();
    fpu_push(fpu_rd_f64(0x8674U, 0xCD0U));
    acc = fpu_push_double();
    acc = (uint16_t)(0xBU);
    acc = post_fp_calc_fpu_value_init(work_word, acc, 0U, 0U);
    work_word = (uint16_t)((uint16_t)(work_word) + 1U);
    goto L_0766;
L_0796:
    acc = (uint16_t)(0U);
    field_off = (uint16_t)(acc);
    res_code = (uint16_t)(acc);
    fpu_wait();
    fpu_push(fpu_rd_f64(0x8674U, 0xCD8U));
    acc = fpu_push_double();
    fpu_wait();
    fpu_push(fpu_rd_f64(0x8674U, 0xCD0U));
    acc = fpu_push_double();
    acc = (uint16_t)(0xFU);
    acc = post_fp_calc_fpu_value_init(res_code, acc, 0U, 0U);
    fpu_wait();
    fpu_push(fpu_rd_f64(0x8674U, 0xCE0U));
    acc = fpu_push_double();
    fpu_wait();
    fpu_push(fpu_rd_f64(0x8674U, 0xCD0U));
    acc = fpu_push_double();
    acc = (uint16_t)(0xFU);
    acc = post_fp_calc_fpu_value_init(field_off, acc, 0U, 0U);
    acc = (uint16_t)(0x3FU);
    next_idx = (uint16_t)(acc);
    field_seg = (uint16_t)(acc);
    acc = (uint16_t)(0x3FU);
    acc = (uint16_t)(0xDU);
    acc = (uint16_t)(0x1BU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&mode_val);
    acc = post_fp_process_entry_init(acc, stack_seg, acc, acc, acc);
    acc = (uint16_t)(0x3FU);
    acc = (uint16_t)(0x1DU);
    acc = (uint16_t)(0x1BU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&mask_val);
    acc = post_fp_process_entry_init(acc, stack_seg, acc, acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&pos_val);
    hi_word = (uint16_t)(stack_seg);
    mem_wr16(stack_seg, (uint16_t)(frame_bp - 0x43U), (uint16_t)(acc));
    len_val = (uint16_t)(hi_word);
    col_val = (uint16_t)(acc);
    row_val = (uint16_t)(hi_word);
    acc = dtex_input_value_out();
    acc = (uint16_t)(0U);
    chk_word = (uint16_t)(acc);
    bound_val = (uint16_t)(acc);
L_0841:
    dst_off = (uint16_t)(mem_rd16(0x8674U, 0xCE8U));
    data_seg = mem_rd16(0x8674U, (uint16_t)(0xCE8U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) goto L_085F;
    acc = vrtx_qsignal(acc);
    dst_off = (uint16_t)(mem_rd16(0x8674U, 0xCE8U));
    data_seg = mem_rd16(0x8674U, (uint16_t)(0xCE8U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xFFFFU));
L_085F:
    acc = (uint16_t)((uint16_t)(uintptr_t)&byte_val);
    acc = (uint16_t)(0x202CU);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&delta_val);
    acc = (uint16_t)(0x202EU);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    byte_val = (uint16_t)((uint16_t)(byte_val) & (uint16_t)(0x3FU));
    delta_val = (uint16_t)((uint16_t)(delta_val) & (uint16_t)(0x3FU));
    acc = (uint16_t)(field_seg);
    if ((uint16_t)(acc) == (uint16_t)(byte_val)) goto L_0901;
    fpu_wait();
    fpu_push(fpu_rd_f64(0x8674U, 0xCD8U));
    acc = fpu_push_double(col_val, row_val);
    fpu_wait();
    fpu_push(fpu_rd_f64(0x8674U, 0xCD0U));
    acc = fpu_push_double();
    acc = (uint16_t)((uint16_t)(uintptr_t)&res_code);
    acc = (uint16_t)((uint16_t)(uintptr_t)&byte_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&field_seg);
    acc = post_fp_calc_fpu_value_setup(acc, stack_seg, acc, stack_seg, acc, stack_seg);
    if ((uint16_t)(bound_val) != (uint16_t)(0U)) goto L_08E9;
    if ((uint16_t)(chk_word) != (uint16_t)(0U)) goto L_08E9;
    acc = (uint16_t)(0xDU);
    acc = (uint16_t)(0x1BU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&mode_val);
    acc = post_fp_process_entry_init(acc, stack_seg, acc, acc, byte_val);
    goto L_08FE;
L_08E9:
    acc = (uint16_t)(3U);
    acc = post_fp_process_entry(col_val, row_val, retry_cnt, active_id, acc);
L_08FE:
L_0901:
    acc = (uint16_t)(next_idx);
    if ((uint16_t)(acc) == (uint16_t)(delta_val)) goto L_0977;
    fpu_wait();
    fpu_push(fpu_rd_f64(0x8674U, 0xCE0U));
    acc = fpu_push_double(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x43U)), len_val);
    fpu_wait();
    fpu_push(fpu_rd_f64(0x8674U, 0xCD0U));
    acc = fpu_push_double();
    acc = (uint16_t)((uint16_t)(uintptr_t)&field_off);
    acc = (uint16_t)((uint16_t)(uintptr_t)&delta_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&next_idx);
    acc = post_fp_calc_fpu_value_setup(acc, stack_seg, acc, stack_seg, acc, stack_seg);
    if ((uint16_t)(bound_val) != (uint16_t)(0U)) goto L_095F;
    if ((uint16_t)(chk_word) != (uint16_t)(0U)) goto L_095F;
    acc = (uint16_t)(0x1DU);
    acc = (uint16_t)(0x1BU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&mask_val);
    acc = post_fp_process_entry_init(acc, stack_seg, acc, acc, delta_val);
    goto L_0974;
L_095F:
    acc = (uint16_t)(3U);
    acc = post_fp_process_entry(col_val, row_val, retry_cnt, active_id, acc);
L_0974:
L_0977:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    dst_off = (uint16_t)(mem_rd16(0x8674U, 0xCECU));
    data_seg = mem_rd16(0x8674U, (uint16_t)(0xCECU + 2U));
    acc = common_ipc_recv_msg(mem_rd16(data_seg, dst_off), acc, stack_seg, acc, acc);
    saved_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(frame_bp - 0x33U));
    acc = (uint16_t)(0x4202U);
    acc = io_in8_ptr(acc, acc, stack_seg);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x33U), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp - 0x33U))) & (uint8_t)(1U)));
    if ((uint16_t)(saved_val) != (uint16_t)(0U)) goto L_09B9;
    if ((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp - 0x33U))) == (uint8_t)(1U)) goto L_09B9;
    goto L_085F;
L_09B9:
    if ((uint16_t)(saved_val) == (uint16_t)(1U)) goto L_09C2;
    goto L_0B1F;
L_09C2:
    dst_off = (uint16_t)(mem_rd16(0x8674U, 0xCE8U));
    data_seg = mem_rd16(0x8674U, (uint16_t)(0xCE8U + 2U));
    acc = (uint16_t)(tmp_word);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    acc = dtex_dispatch_state_close(state_val, cur_val, 0U);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x35U), (uint8_t)(LO_BYTE(acc)));
    if ((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp - 0x35U))) != (uint8_t)(0x58U)) goto L_09E6;
    goto L_0B41;
L_09E6:
    acc = (uint16_t)(state_val);
    if ((uint16_t)(acc) == (uint16_t)(5U)) goto L_09F1;
    goto L_0B41;
L_09F1:
    if ((uint16_t)(cur_val) == (uint16_t)(6U)) goto L_09FA;
    goto L_0AAD;
L_09FA:
    if ((uint16_t)(bound_val) == (uint16_t)(0U)) goto L_0A49;
    bound_val = (uint16_t)(0U);
L_0A05:
    acc = (uint16_t)((uint16_t)(uintptr_t)&pos_val);
    hi_word = (uint16_t)(stack_seg);
    mem_wr16(stack_seg, (uint16_t)(frame_bp - 0x43U), (uint16_t)(acc));
    len_val = (uint16_t)(hi_word);
    col_val = (uint16_t)(acc);
    row_val = (uint16_t)(hi_word);
    acc = (uint16_t)(0xDU);
    acc = (uint16_t)(0x1BU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&mode_val);
    acc = post_fp_process_entry_init(acc, stack_seg, acc, acc, byte_val);
    acc = (uint16_t)(0x1DU);
    acc = (uint16_t)(0x1BU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&mask_val);
    acc = post_fp_process_entry_init(acc, stack_seg, acc, acc, delta_val);
L_0A43:
    goto L_0B41;
L_0A49:
    bound_val = (uint16_t)(1U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&mode_val);
    hi_word = (uint16_t)(stack_seg);
    col_val = (uint16_t)(acc);
    row_val = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(frame_bp - 0x37U));
    hi_word = (uint16_t)(stack_seg);
    mem_wr16(stack_seg, (uint16_t)(frame_bp - 0x43U), (uint16_t)(acc));
    len_val = (uint16_t)(hi_word);
    retry_cnt = (uint16_t)(0x1BU);
    active_id = (uint16_t)(0xDU);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0xDU);
    acc = (uint16_t)(0x1BU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&mode_val);
    acc = post_fp_process_entry(acc, stack_seg, acc, acc, acc);
    if ((uint16_t)(chk_word) != (uint16_t)(0U)) goto L_0A90;
    goto L_0B41;
L_0A90:
    chk_word = (uint16_t)(0U);
    acc = (uint16_t)(2U);
    acc = (uint16_t)(0x1DU);
    acc = (uint16_t)(0x1BU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&mask_val);
L_0AA5:
    acc = post_fp_process_entry(acc, stack_seg, acc, acc, acc);
    goto L_0A43;
L_0AAD:
    if ((uint16_t)(cur_val) == (uint16_t)(0xEU)) goto L_0AB6;
    goto L_0B41;
L_0AB6:
    if ((uint16_t)(chk_word) == (uint16_t)(0U)) goto L_0AC4;
    chk_word = (uint16_t)(0U);
    goto L_0A05;
L_0AC4:
    chk_word = (uint16_t)(1U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&mask_val);
    hi_word = (uint16_t)(stack_seg);
    col_val = (uint16_t)(acc);
    row_val = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&flag_bits);
    hi_word = (uint16_t)(stack_seg);
    mem_wr16(stack_seg, (uint16_t)(frame_bp - 0x43U), (uint16_t)(acc));
    len_val = (uint16_t)(hi_word);
    retry_cnt = (uint16_t)(0x1BU);
    active_id = (uint16_t)(0x1DU);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0x1DU);
    acc = (uint16_t)(0x1BU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&mask_val);
    acc = post_fp_process_entry(acc, stack_seg, acc, acc, acc);
    if ((uint16_t)(bound_val) == (uint16_t)(0U)) goto L_0B41;
    bound_val = (uint16_t)(0U);
    acc = (uint16_t)(2U);
    acc = (uint16_t)(0xDU);
    acc = (uint16_t)(0x1BU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&mode_val);
    goto L_0AA5;
L_0B1F:
    acc = (uint16_t)((uint16_t)(uintptr_t)&slot_val);
    acc = (uint16_t)(0x4206U);
    acc = io_in8_ptr(acc, acc, stack_seg);
    SET_LO(acc, LO_BYTE(slot_val));
    SET_HI(acc, 0U);
    acc = dtex_dispatch_state_start(acc);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x35U), (uint8_t)(LO_BYTE(acc)));
L_0B41:
    if ((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp - 0x35U))) == (uint8_t)(0x58U)) goto L_0B4A;
    goto L_0841;
L_0B4A:
    if ((uint8_t)(LO_BYTE(mode_val)) != (uint8_t)(0x42U)) goto L_0B56;
    if ((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp - 0x37U))) == (uint8_t)(0x52U)) goto L_0B68;
L_0B56:
    if ((uint8_t)(LO_BYTE(mask_val)) == (uint8_t)(0x42U)) goto L_0B5F;
    goto L_0C73;
L_0B5F:
    if ((uint8_t)(LO_BYTE(flag_bits)) == (uint8_t)(0x52U)) goto L_0B68;
    goto L_0C73;
L_0B68:
    acc = diag_clear_screen(stack_seg, acc, acc, acc);
    acc = (uint16_t)(0x25FU);
    acc = (uint16_t)(0x47U);
    acc = (uint16_t)(0xD50U);
    acc = diag_draw_polygons(acc, 0x8674U, acc, acc);
    acc = (uint16_t)(0x25FU);
    acc = (uint16_t)(0x93U);
    acc = (uint16_t)(0xD50U);
    acc = diag_draw_polygons(acc, 0x8674U, acc, acc);
    acc = (uint16_t)(0x25FU);
    acc = (uint16_t)(0xE4U);
    acc = (uint16_t)(0xF50U);
    acc = diag_draw_polygons(acc, 0x8674U, acc, acc);
    acc = (uint16_t)(0x25FU);
    acc = (uint16_t)(0x13FU);
    acc = (uint16_t)(0xCF0U);
    acc = diag_draw_polygons(acc, 0x8674U, acc, acc);
    acc = (uint16_t)(0x25FU);
    acc = (uint16_t)(0x190U);
    acc = (uint16_t)(0xD50U);
    acc = diag_draw_polygons(acc, 0x8674U, acc, acc);
    if ((uint16_t)(bound_val) == (uint16_t)(0U)) goto L_0BE2;
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0xBU), (uint8_t)(0x34U));
    goto L_0BE6;
L_0BE2:
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0xBU), (uint8_t)(0x35U));
L_0BE6:
    SET_LO(loop_idx, 0xFEU);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(6U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(2U);
    acc = common_rom_e082_0000_fn(acc, acc, stack_seg, acc, acc);
    match_flag = (uint16_t)(0U);
    if ((uint16_t)(bound_val) == (uint16_t)(0U)) goto L_0C22;
    if ((uint8_t)(LO_BYTE(mask_val)) != (uint8_t)(0x5AU)) goto L_0C22;
    if ((uint8_t)(LO_BYTE(flag_bits)) != (uint8_t)(0x7BU)) goto L_0C22;
    match_flag = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    goto L_0C36;
L_0C22:
    if ((uint8_t)(LO_BYTE(mode_val)) != (uint8_t)(0x39U)) goto L_0C3F;
    if ((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp - 0x37U))) != (uint8_t)(0x25U)) goto L_0C3F;
    match_flag = (uint16_t)(1U);
    acc = (uint16_t)(1U);
L_0C36:
    acc = post_fp_exec_routine(acc);
L_0C3F:
    acc = (uint16_t)(1U);
    acc = (uint16_t)(8U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(2U);
    acc = dfw_set_param_word_init(acc);
    acc = common_ipc_recv_msg(acc, acc, stack_seg, acc, acc);
    if ((uint16_t)(match_flag) != (uint16_t)(0U)) goto L_0C73;
    acc = (uint16_t)(0x7D0U);
    acc = vrtx_delay_ms(acc);
L_0C73:
    acc = dtex_process_entry_open();
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x20U));
    return acc;
}

/**
 * @brief Post front-panel led/knob test: Compute 80287 floating-point parameter value (config)
 * @address 8778:0000 (phys 0x87780, 109 bytes)
 */
uint16_t post_fp_calc_fpu_value_config(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;

    acc = fpu_load_u16(mode_arg);
    fpu_wait();
    fpu_set_top(fpu_top() / fpu_rd_f64(0x8778U, 0x320U));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x8U), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(0x8778U, 0x328U));
    acc = fpu_push_double();
    acc = common_rom_f9e6_008c_fn();
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x10U), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    fpu_wait();
    fpu_set_top(fpu_top() * fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x10U)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x10U), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x10U)));
    acc = fpu_push_double();
    acc = common_rom_f9e6_00a0_fn();
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x8U), fpu_pop());
    fpu_wait();
    fpu_push((double)(int16_t)(mem_rd16(0x8778U, 0x330U)));
    fpu_wait();
    fpu_set_top(fpu_top() * fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x8U), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    return acc;
}

/**
 * @brief Post front-panel led/knob test: Compute 80287 floating-point parameter value (open)
 * @address 8778:006D (phys 0x877ED, 60 bytes)
 */
uint16_t post_fp_calc_fpu_value_open(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    (void)mode_arg;

    fpu_wait();
    fpu_push((double)(int16_t)(mem_rd16(0x8778U, 0x334U)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0xAU), fpu_pop());
    fpu_wait();
    fpu_push((double)(int16_t)(mem_rd16(0x8778U, 0x332U)));
    fpu_wait();
    fpu_set_top(fpu_top() * fpu_rd_f64(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    fpu_wait();
    fpu_set_top(fpu_top() / fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0xAU)));
    fpu_wait();
    fpu_set_top(-fpu_top());
    acc = fpu_push_double();
    acc = fpu_trunc_to_int();
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xFFU));
    cur_val = (uint16_t)(acc);
    (void)cur_val;
    return acc;
}

/**
 * @brief Post front-panel led/knob test: Execute subsystem operation (init)
 * @address 8778:00A9 (phys 0x87829, 200 bytes)
 */
uint16_t post_fp_handle_operation_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8778U;
    uint16_t extra_seg = 0x8778U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;

    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0x8778U, (uint16_t)(dst_off + 0x662U)));
    hi_word = (uint16_t)(mem_rd16(0x8778U, (uint16_t)(dst_off + 0x664U)));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
L_00C8:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U))) != (uint16_t)(0U)) goto L_00D4;
    goto L_016B;
L_00D4:
    entry_seg = (uint16_t)(1U);
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((int16_t)(acc) <= (int16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x2U)))) goto L_00E9;
    entry_seg = (uint16_t)(0xFFFFU);
L_00E9:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    entry_off = (uint16_t)(acc);
L_00F2:
    acc = (uint16_t)(entry_off);
    entry_off = (uint16_t)((uint16_t)(entry_off) - 1U);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0164;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    loop_idx = (uint16_t)(acc);
L_0104:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(loop_idx);
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)))) goto L_013C;
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(0x100U));
    acc = (uint16_t)(0x3800U);
    acc = io_out16(acc, acc);
    tmp_word = (uint16_t)(0U);
L_0124:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(tmp_word);
    if ((int16_t)(acc) >= (int16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)))) goto L_0134;
    tmp_word = (uint16_t)((uint16_t)(tmp_word) + 1U);
    goto L_0124;
L_0134:
    acc = (uint16_t)(entry_seg);
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + (uint16_t)(acc));
    goto L_0104;
L_013C:
    acc = (uint16_t)(loop_idx);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFFU));
    acc = (uint16_t)(0x3800U);
    acc = io_out16(acc, acc);
    tmp_word = (uint16_t)(0U);
L_0154:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(tmp_word);
    if ((int16_t)(acc) >= (int16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)))) goto L_00F2;
    tmp_word = (uint16_t)((uint16_t)(tmp_word) + 1U);
    goto L_0154;
L_0164:
    state_val = (uint16_t)((uint16_t)(state_val) + (uint16_t)(0xAU));
    goto L_00C8;
L_016B:
    (void)cur_val;
    return acc;
}

/**
 * @brief Post front-panel led/knob test: Compute 80287 floating-point parameter value (close)
 * @address 8778:0171 (phys 0x878F1, 189 bytes)
 */
uint16_t post_fp_calc_fpu_value_close(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t carry_bit = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    uint16_t saved_val = 0U;

    acc = post_fp_calc_fpu_value_config(mode_arg);
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x8U), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    acc = fpu_push_double();
    acc = post_fp_calc_fpu_value_open(0U);
    state_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFFU));
    acc = (uint16_t)(0x3800U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(0x100U));
    acc = (uint16_t)(0x3800U);
    acc = io_out16(acc, acc);
    entry_off = (uint16_t)(0x57FU);
    loop_idx = (uint16_t)(0U);
    SET_LO(tmp_word, 0U);
L_01CD:
    SET_LO(acc, LO_BYTE(tmp_word));
    SET_HI(acc, 0U);
    if ((uint16_t)(acc) >= (uint16_t)(flags_arg)) goto L_0215;
    SET_LO(saved_val, 0U);
L_01DB:
    SET_LO(acc, LO_BYTE(saved_val));
    SET_HI(acc, 0U);
    if ((uint16_t)(acc) >= (uint16_t)(idx_arg)) goto L_0210;
    mem_wr16(stack_seg, (uint16_t)(frame_bp - 0x13U), (uint16_t)(0U));
    entry_seg = (uint16_t)(0U);
L_01EF:
    acc = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x13U)));
    hi_word = (uint16_t)(entry_seg);
    if ((int16_t)(hi_word) < (int16_t)(loop_idx)) goto L_0201;
    if ((int16_t)(hi_word) > (int16_t)(loop_idx)) goto L_020B;
    if ((uint16_t)(acc) >= (uint16_t)(entry_off)) goto L_020B;
L_0201:
    mem_wr16(stack_seg, (uint16_t)(frame_bp - 0x13U), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x13U))) + (uint16_t)(1U)));
    entry_seg = (uint16_t)((uint16_t)(entry_seg) + (uint16_t)(0U) + carry_bit);
    goto L_01EF;
L_020B:
    SET_LO(saved_val, (uint8_t)(LO_BYTE(saved_val)) + 1U);
    goto L_01DB;
L_0210:
    SET_LO(tmp_word, (uint8_t)(LO_BYTE(tmp_word)) + 1U);
    goto L_01CD;
L_0215:
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFFU));
    acc = (uint16_t)(0x3800U);
    acc = io_out16(acc, acc);
    return acc;
}

/**
 * @brief Post front-panel led/knob test: Execute extended subsystem routine
 * @address 8778:022E (phys 0x879AE, 241 bytes)
 */
uint16_t post_fp_exec_routine(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8778U;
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
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8778U, 0x336U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x63EU));
    hi_word = (uint16_t)(0x8778U);
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    saved_val = (uint16_t)(acc);
    entry_seg = (uint16_t)(hi_word);
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x3U), (uint8_t)(LO_BYTE(acc)));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x1U)));
    SET_LO(state_val, LO_BYTE(acc));
    cur_val = (uint16_t)(0U);
L_0268:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xEU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0xC8U)) goto L_0273;
    goto L_0319;
L_0273:
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0xC9U)) goto L_028E;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)));
    saved_val = (uint16_t)(acc);
    entry_seg = (uint16_t)(hi_word);
    cur_val = (uint16_t)(1U);
    goto L_02B3;
L_028E:
    if ((uint16_t)(cur_val) == (uint16_t)(0U)) goto L_02B3;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xAU) + 2U));
    acc = (uint16_t)(saved_val);
    hi_word = (uint16_t)(entry_seg);
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)))) goto L_02B3;
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)))) goto L_02B3;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U)));
    saved_val = (uint16_t)(acc);
    entry_seg = (uint16_t)(hi_word);
L_02B3:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xEU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0xFEU)) goto L_02CB;
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x1U)));
    SET_HI(acc, 0U);
    acc = post_fp_handle_operation_init(acc);
    goto L_0312;
L_02CB:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xEU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x1U)));
    SET_LO(tmp_word, LO_BYTE(acc));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x1U))) > (uint8_t)(0x10U)) goto L_02F2;
    SET_LO(acc, LO_BYTE(state_val));
    SET_HI(acc, 0U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0xFFU);
    acc = post_fp_calc_fpu_value_close(acc, acc, acc);
    goto L_02F6;
L_02F2:
    SET_LO(tmp_word, (uint8_t)(LO_BYTE(tmp_word)) - (uint8_t)(0x10U));
L_02F6:
    SET_LO(acc, mem_rd8(stack_seg, (uint16_t)(frame_bp - 0x3U)));
    SET_HI(acc, 0U);
    SET_LO(acc, LO_BYTE(tmp_word));
    SET_HI(acc, 0U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xEU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    SET_HI(acc, 0U);
    acc = post_fp_calc_fpu_value_close(acc, acc, acc);
L_0312:
    saved_val = (uint16_t)((uint16_t)(saved_val) + (uint16_t)(2U));
    goto L_0268;
L_0319:
    (void)loop_idx;
    (void)entry_off;
    return acc;
}

/**
 * @brief POST[15] (LED 0x0D): RS-232 SCN2681 DUART test
 * @address 87DF:00B9 (phys 0x87EA9, 240 bytes)
 */
uint16_t post_rs232_duart(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x87DFU;
    uint16_t extra_seg = 0x87DFU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    (void)mode_arg;

    cur_val = (uint16_t)(0xFFU);
    acc = fp_diag_led_init(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x203CU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    acc = (uint16_t)(4U);
    acc = (uint16_t)(1U);
    acc = common_ipc_init_channel(acc, acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_00ED;
    goto L_018E;
L_00ED:
    acc = (uint16_t)(0x2CU);
    acc = common_ipc_post_cmd(acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(4U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x203CU);
    acc = io_out8(acc, acc);
    acc = diag_delay_abortable(cur_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0x2CU));
    src_off = (uint16_t)(mem_rd16(0x87DFU, 0x1AAU));
    extra_seg = mem_rd16(0x87DFU, (uint16_t)(0x1AAU + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    dst_off = (uint16_t)(mem_rd16(0x87DFU, 0x1AAU));
    data_seg = mem_rd16(0x87DFU, (uint16_t)(0x1AAU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0x2CU)) goto L_015F;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
L_015F:
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(4U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0x2CU);
    acc = common_ipc_wait_reply(acc);
    goto L_019E;
L_018E:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(4U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x32U));
L_019E:
    acc = fp_diag_led_probe();
    return acc;
}

/**
 * @brief Post front-panel led/knob test: Poll/delay for hardware timing completion (init)
 * @address 87FA:0000 (phys 0x87FA0, 157 bytes)
 */
uint16_t post_fp_poll_hw_timing_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x87FAU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    (void)mode_arg;

    entry_off = (uint16_t)(0xFFFU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x3700U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0x3706U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    acc = diag_delay_spin(entry_off);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0x3700U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0x3706U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x3700U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    acc = (uint16_t)(state_val);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    acc = (uint16_t)(state_val);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    acc = (uint16_t)(state_val);
    if ((uint16_t)(acc) != (uint16_t)(cur_val)) goto L_0097;
    acc = (uint16_t)(loop_idx);
    if ((uint16_t)(acc) != (uint16_t)(tmp_word)) goto L_0097;
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
    acc = (uint16_t)(state_val);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    acc = (uint16_t)(cur_val);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
L_0097:
    return acc;
}

/**
 * @brief Post front-panel led/knob test: Execute extended subsystem routine (init)
 * @address 87FA:009D (phys 0x8803D, 302 bytes)
 */
uint16_t post_fp_exec_routine_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x87FAU;
    uint16_t extra_seg = 0x87FAU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    (void)mode_arg;

    cur_val = (uint16_t)(0xFFFU);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x3720U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0x3720U);
    acc = io_in8_ptr(acc, acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x3720U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    acc = (uint16_t)(6U);
    acc = (uint16_t)(2U);
    acc = common_ipc_init_channel(acc, acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_00EE;
    goto L_01B5;
L_00EE:
    acc = (uint16_t)(0x3EU);
    acc = common_ipc_post_cmd(acc);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(6U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(2U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0x1CU);
    acc = (uint16_t)(0x3722U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(2U);
    acc = (uint16_t)(0x3720U);
    acc = io_out8(acc, acc);
    acc = diag_delay_abortable(cur_val);
    acc = (uint16_t)(0xCU);
    acc = (uint16_t)(0x3722U);
    acc = io_out8(acc, acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0x3EU));
    src_off = (uint16_t)(mem_rd16(0x87FAU, 0x35CU));
    extra_seg = mem_rd16(0x87FAU, (uint16_t)(0x35CU + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    dst_off = (uint16_t)(mem_rd16(0x87FAU, 0x35CU));
    data_seg = mem_rd16(0x87FAU, (uint16_t)(0x35CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0x3EU)) goto L_0180;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
L_0180:
    acc = (uint16_t)(3U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(6U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(2U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0x3EU);
    acc = common_ipc_wait_reply(acc);
    goto L_01C5;
L_01B5:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(6U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x32U));
L_01C5:
    return acc;
}

/**
 * @brief Post front-panel led/knob test: Send IPC/VRTX notification message (init)
 * @address 8800:016B (phys 0x8816B, 400 bytes)
 */
uint16_t post_fp_send_ipc_msg_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8800U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    (void)mode_arg;

    acc = diag_prepare_screen();
    dst_off = (uint16_t)(mem_rd16(0x8800U, 0x36CU));
    data_seg = mem_rd16(0x8800U, (uint16_t)(0x36CU + 2U));
    dst_off = (uint16_t)(mem_rd16(0x8800U, 0x368U));
    data_seg = mem_rd16(0x8800U, (uint16_t)(0x368U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x8800U, 0x364U));
    data_seg = mem_rd16(0x8800U, (uint16_t)(0x364U + 2U));
    dst_off = (uint16_t)(mem_rd16(0x8800U, 0x360U));
    data_seg = mem_rd16(0x8800U, (uint16_t)(0x360U + 2U));
    acc = diag_scr_process_entry_init(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off));
    acc = (uint16_t)(0x3EU);
    acc = common_ipc_post_cmd(acc);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(6U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(2U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0x1CU);
    acc = (uint16_t)(0x3722U);
    acc = io_out8(acc, acc);
    acc = dtex_input_value_out();
L_01E0:
    dst_off = (uint16_t)(mem_rd16(0x8800U, 0x370U));
    data_seg = mem_rd16(0x8800U, (uint16_t)(0x370U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) goto L_01FE;
    acc = vrtx_qsignal(acc);
    dst_off = (uint16_t)(mem_rd16(0x8800U, 0x370U));
    data_seg = mem_rd16(0x8800U, (uint16_t)(0x370U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xFFFFU));
L_01FE:
    acc = (uint16_t)(8U);
    acc = (uint16_t)(0x3720U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    dst_off = (uint16_t)(mem_rd16(0x8800U, 0x374U));
    data_seg = mem_rd16(0x8800U, (uint16_t)(0x374U + 2U));
    acc = common_ipc_recv_msg(mem_rd16(data_seg, dst_off), acc, stack_seg, acc, acc);
    loop_idx = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(frame_bp - 0xDU));
    acc = (uint16_t)(0x4202U);
    acc = io_in8_ptr(acc, acc, stack_seg);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0xDU), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp - 0xDU))) & (uint8_t)(1U)));
    if ((uint16_t)(loop_idx) != (uint16_t)(0U)) goto L_024D;
    if ((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp - 0xDU))) != (uint8_t)(1U)) goto L_01FE;
L_024D:
    if ((uint16_t)(loop_idx) != (uint16_t)(1U)) goto L_026D;
    dst_off = (uint16_t)(mem_rd16(0x8800U, 0x370U));
    data_seg = mem_rd16(0x8800U, (uint16_t)(0x370U + 2U));
    acc = (uint16_t)(tmp_word);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    acc = dtex_dispatch_state_close(state_val, cur_val, 0U);
    goto L_028C;
L_026D:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(0x4206U);
    acc = io_in8_ptr(acc, acc, stack_seg);
    SET_LO(acc, LO_BYTE(entry_off));
    SET_HI(acc, 0U);
    acc = dtex_dispatch_state_start(acc);
L_028C:
    SET_LO(entry_seg, LO_BYTE(acc));
    if ((uint8_t)(LO_BYTE(entry_seg)) == (uint8_t)(0x58U)) goto L_0298;
    goto L_01E0;
L_0298:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x3720U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xCU);
    acc = (uint16_t)(0x3722U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(6U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(2U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0x3EU);
    acc = common_ipc_wait_reply(acc);
    acc = dtex_process_entry_open();
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x20U));
    return acc;
}

/**
 * @brief Post front-panel led/knob test: Execute subsystem operation (reset)
 * @address 8800:0320 (phys 0x88320, 161 bytes)
 */
uint16_t post_fp_handle_operation_reset(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8800U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    (void)mode_arg;

    cur_val = (uint16_t)(0U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x3900U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0x3900U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    state_val = (uint16_t)(2U);
L_0352:
    if ((int16_t)(state_val) >= (int16_t)(0xFFU)) goto L_0392;
    acc = (uint16_t)(0x3900U);
    acc = io_out8(acc, state_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0x3900U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    acc = (uint16_t)(loop_idx);
    if ((uint16_t)(acc) == (uint16_t)(tmp_word)) goto L_0387;
    tmp_word = (uint16_t)(acc);
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
L_0387:
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(6U));
    state_val = (uint16_t)(acc);
    goto L_0352;
L_0392:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x3900U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(1U));
    acc = (uint16_t)(cur_val);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    if ((uint16_t)(cur_val) != (uint16_t)(1U)) goto L_03B5;
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    goto L_03BB;
L_03B5:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
L_03BB:
    return acc;
}

/**
 * @brief Post front-panel led/knob test: Execute subsystem operation (setup)
 * @address 8800:03D0 (phys 0x883D0, 83 bytes)
 */
uint16_t post_fp_handle_operation_setup(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8800U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    (void)mode_arg;

    cur_val = (uint16_t)(0x100U);
L_03DD:
    if ((uint16_t)(cur_val) > (uint16_t)(0x1FFU)) goto L_0408;
    acc = (uint16_t)(0x3800U);
    acc = io_out16(acc, cur_val);
    state_val = (uint16_t)(0U);
L_03F8:
    if ((uint16_t)(state_val) >= (uint16_t)(1U)) goto L_0403;
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
    goto L_03F8;
L_0403:
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_03DD;
L_0408:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x3800U);
    acc = io_out16(acc, acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x20U));
    return acc;
}

/**
 * @brief POST[17] (LED 0x0B): Centronics parallel port test
 * @address 8843:0000 (phys 0x88430, 246 bytes)
 */
uint16_t post_centronics(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8843U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    (void)mode_arg;

    cur_val = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x402U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(0U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    acc = (uint16_t)(0x80U);
    acc = (uint16_t)(0x4106U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x4100U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x4102U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x4106U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0x4100U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    if ((uint16_t)(state_val) == (uint16_t)(0U)) goto L_0096;
    cur_val = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x4100U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    acc = (uint16_t)(state_val);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
L_0096:
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0x4102U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    if ((uint16_t)(tmp_word) == (uint16_t)(0U)) goto L_00CE;
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_00CE;
    cur_val = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x32U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x4102U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    acc = (uint16_t)(tmp_word);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
L_00CE:
    acc = (uint16_t)(2U);
    acc = common_ipc_init_channel(acc, acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_00F0;
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_00F0;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x33U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(2U));
L_00F0:
    return acc;
}

/**
 * @brief Post front-panel led/knob test: Execute extended subsystem routine (reset)
 * @address 8843:00F6 (phys 0x88526, 202 bytes)
 */
uint16_t post_fp_exec_routine_reset(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8843U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    (void)mode_arg;

    cur_val = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x4106U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(0U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    acc = (uint16_t)(0x80U);
    acc = (uint16_t)(0x4106U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x4100U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x4102U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x4106U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0x4104U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    state_val = (uint16_t)((uint16_t)(state_val) & (uint16_t)(0xFEU));
    if ((uint16_t)(state_val) == (uint16_t)(0U)) goto L_0191;
    cur_val = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x4104U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    acc = (uint16_t)(state_val);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
L_0191:
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0x4106U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    if ((uint16_t)(tmp_word) == (uint16_t)(0U)) goto L_01BA;
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_01BA;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x32U));
    acc = (uint16_t)(tmp_word);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
L_01BA:
    return acc;
}

/**
 * @brief Post front-panel led/knob test: Execute extended subsystem routine (setup)
 * @address 8843:01C0 (phys 0x885F0, 351 bytes)
 */
uint16_t post_fp_exec_routine_setup(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8843U;
    uint16_t extra_seg = 0x8843U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    (void)mode_arg;

    cur_val = (uint16_t)(0xFFU);
    acc = (uint16_t)(0x80U);
    acc = (uint16_t)(0x4106U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x4100U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x4102U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x4106U);
    acc = io_out8(acc, acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x4106U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    acc = (uint16_t)(2U);
    acc = common_ipc_init_channel(acc, acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0229;
    goto L_02FF;
L_0229:
    acc = (uint16_t)(0x3AU);
    acc = common_ipc_post_cmd(acc);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(2U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(2U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0x10U);
    acc = (uint16_t)(0x4100U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0x8AU);
    acc = (uint16_t)(0x4106U);
    acc = io_out8(acc, acc);
    acc = diag_delay_abortable(cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x4100U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)(0x4106U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0x3AU);
    acc = common_ipc_wait_reply(acc);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(2U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(2U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0x3AU));
    src_off = (uint16_t)(mem_rd16(0x8843U, 0x432U));
    extra_seg = mem_rd16(0x8843U, (uint16_t)(0x432U + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    dst_off = (uint16_t)(mem_rd16(0x8843U, 0x432U));
    data_seg = mem_rd16(0x8843U, (uint16_t)(0x432U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0x3AU)) goto L_0319;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
    goto L_0319;
L_02FF:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x32U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x402U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(2U));
L_0319:
    return acc;
}

/**
 * @brief Post front-panel led/knob test: Execute extended subsystem routine (config)
 * @address 8843:031F (phys 0x8874F, 275 bytes)
 */
uint16_t post_fp_exec_routine_config(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8843U;
    uint16_t extra_seg = 0x8843U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    (void)mode_arg;

    cur_val = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x410EU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    src_off = (uint16_t)(mem_rd16(0x8843U, 0x436U));
    extra_seg = mem_rd16(0x8843U, (uint16_t)(0x436U + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0xEU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0xEU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    acc = (uint16_t)(0x80U);
    acc = (uint16_t)(0x4106U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x4100U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x4102U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x4106U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0x8AU);
    acc = (uint16_t)(0x4106U);
    acc = io_out8(acc, acc);
    state_val = (uint16_t)(0U);
L_03A1:
    if ((int16_t)(state_val) >= (int16_t)(8U)) goto L_041C;
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x8843U, 0x436U)));
    data_seg = (uint16_t)(mem_rd16(0x8843U, 0x438U));
    acc = (uint16_t)(0x410EU);
    acc = io_out8(acc, mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0x410CU);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x8843U, 0x436U)));
    data_seg = (uint16_t)(mem_rd16(0x8843U, 0x438U));
    acc = (uint16_t)(tmp_word);
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(data_seg, dst_off))) goto L_0417;
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_0417;
    cur_val = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
    src_off = (uint16_t)(state_val);
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(mem_rd16(0x8843U, 0x436U)));
    extra_seg = (uint16_t)(mem_rd16(0x8843U, 0x438U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    acc = (uint16_t)(tmp_word);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
L_0417:
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
    goto L_03A1;
L_041C:
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)(0x4106U);
    acc = io_out8(acc, acc);
    return acc;
}

/**
 * @brief Post centronics parallel test: Poll/delay for hardware timing completion
 * @address 8887:0000 (phys 0x88870, 221 bytes)
 */
uint16_t post_par_poll_hw_timing(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8887U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    (void)mode_arg;

    cur_val = (uint16_t)(0U);
    loop_idx = (uint16_t)(0x10U);
    acc = (uint16_t)(0xA6U);
    acc = (uint16_t)(0x6206U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(8U);
    acc = (uint16_t)(0x6206U);
    acc = io_out8(acc, acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x6202U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    acc = (uint16_t)(mem_rd16(0x8887U, 0x412U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(0x8887U, 0x412U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    state_val = (uint16_t)(0U);
L_0057:
    if ((int16_t)(state_val) >= (int16_t)(5U)) goto L_00C7;
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(0x6200U);
    acc = io_out8(acc, mem_rd16(0x8887U, (uint16_t)(dst_off + 0x40AU)));
    acc = diag_delay_spin(loop_idx);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0x6202U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(tmp_word);
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(0x8887U, (uint16_t)(dst_off + 0x40AU)))) goto L_00C2;
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_00C2;
    src_off = (uint16_t)(state_val);
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(0x8887U, (uint16_t)(src_off + 0x40AU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    acc = (uint16_t)(tmp_word);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
    cur_val = (uint16_t)(1U);
L_00C2:
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
    goto L_0057;
L_00C7:
    acc = (uint16_t)(9U);
    acc = (uint16_t)(0x6206U);
    acc = io_out8(acc, acc);
    return acc;
}

/**
 * @brief POST[18] (LED 0x0A): TBC / Acquisition interrupt test
 * @address 8887:00DD (phys 0x8894D, 307 bytes)
 */
uint16_t post_tbc_acq_int(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8887U;
    uint16_t extra_seg = 0x8887U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    (void)mode_arg;

    cur_val = (uint16_t)(0x10U);
    acc = (uint16_t)(0xA6U);
    acc = (uint16_t)(0x6206U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(8U);
    acc = (uint16_t)(0x6206U);
    acc = io_out8(acc, acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x6206U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    acc = (uint16_t)(6U);
    acc = (uint16_t)(0U);
    acc = common_ipc_init_channel(acc, acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_012D;
    goto L_01EA;
L_012D:
    acc = (uint16_t)(0x26U);
    acc = common_ipc_post_cmd(acc);
    acc = (uint16_t)(6U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0xDU);
    acc = (uint16_t)(0x6206U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0x6200U);
    acc = io_out8(acc, mem_rd16(0x8887U, 0x40AU));
    acc = diag_delay_spin(cur_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0x6202U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    acc = diag_delay_abortable(cur_val);
    acc = (uint16_t)(0xCU);
    acc = (uint16_t)(0x6206U);
    acc = io_out8(acc, acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0x26U));
    src_off = (uint16_t)(mem_rd16(0x8887U, 0x406U));
    extra_seg = mem_rd16(0x8887U, (uint16_t)(0x406U + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    dst_off = (uint16_t)(mem_rd16(0x8887U, 0x406U));
    data_seg = mem_rd16(0x8887U, (uint16_t)(0x406U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0x26U)) goto L_01C9;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
L_01C9:
    acc = (uint16_t)(6U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0x26U);
    acc = common_ipc_wait_reply(acc);
    goto L_01FA;
L_01EA:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(6U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x32U));
L_01FA:
    acc = (uint16_t)(9U);
    acc = (uint16_t)(0x6206U);
    acc = io_out8(acc, acc);
    return acc;
}

/**
 * @brief Post centronics parallel test: Execute extended subsystem routine
 * @address 8887:0290 (phys 0x88B00, 373 bytes)
 */
uint16_t post_par_exec_routine(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8887U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    (void)mode_arg;

    cur_val = (uint16_t)(0U);
    acc = (uint16_t)(0xA6U);
    acc = (uint16_t)(0x6206U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(9U);
    acc = (uint16_t)(0x6206U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xDU);
    acc = (uint16_t)(0x6206U);
L_02C2:
    acc = io_out8(acc, acc);
    acc = post_test_centronics_loopback(acc);
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_02EE;
    if ((uint16_t)(cur_val) >= (uint16_t)(4U)) goto L_02EE;
    dst_off = (uint16_t)(cur_val);
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    SET_LO(acc, mem_rd8(0x8887U, (uint16_t)(dst_off + 0x414U)));
    SET_HI(acc, 0U);
    acc = (uint16_t)(0x6200U);
    goto L_02C2;
L_02EE:
    cur_val = (uint16_t)(0x20U);
L_02F3:
    acc = post_test_centronics_loopback(acc);
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0349;
    if ((uint16_t)(cur_val) >= (uint16_t)(0x7FU)) goto L_0349;
    acc = (uint16_t)(cur_val);
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    acc = (uint16_t)(0x6200U);
    acc = io_out8(acc, acc);
    if (((cur_val) & (0x1FU)) != 0U) goto L_02F3;
    acc = post_test_centronics_loopback();
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_02F3;
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)(0x6200U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xDU);
    acc = (uint16_t)(0x6200U);
    acc = io_out8(acc, acc);
    goto L_02F3;
L_0349:
    acc = post_test_centronics_loopback();
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0373;
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)(0x6200U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xDU);
    acc = (uint16_t)(0x6200U);
    acc = io_out8(acc, acc);
L_0373:
    cur_val = (uint16_t)(0xA0U);
L_0378:
    acc = post_test_centronics_loopback();
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_03CF;
    if ((uint16_t)(cur_val) > (uint16_t)(0xFFU)) goto L_03CF;
    acc = (uint16_t)(cur_val);
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    acc = (uint16_t)(0x6200U);
    acc = io_out8(acc, acc);
    if (((cur_val) & (0x1FU)) != 0U) goto L_0378;
    acc = post_test_centronics_loopback();
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0378;
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)(0x6200U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xDU);
    acc = (uint16_t)(0x6200U);
    acc = io_out8(acc, acc);
    goto L_0378;
L_03CF:
    acc = post_test_centronics_loopback();
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_03F9;
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)(0x6200U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xDU);
    acc = (uint16_t)(0x6200U);
    acc = io_out8(acc, acc);
L_03F9:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x20U));
    return acc;
}

/**
 * @brief Post rs-232 duart test: Poll/delay for hardware timing completion
 * @address 88C9:02F1 (phys 0x88F81, 214 bytes)
 */
uint16_t post_duart_poll_hw_timing(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x88C9U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    (void)flags_arg;

    cur_val = (uint16_t)(0U);
    loop_idx = (uint16_t)(0x100U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x4206U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    SET_LO(acc, mem_rd8(0x88C9U, 0x822U));
    SET_HI(acc, 0U);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    SET_LO(acc, mem_rd8(0x88C9U, 0x822U));
    SET_HI(acc, 0U);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    if ((uint16_t)(mode_arg) != (uint16_t)(0U)) goto L_0334;
    acc = duart_diag_init_normal();
    goto L_033F;
L_0334:
    if ((uint16_t)(mode_arg) != (uint16_t)(1U)) goto L_033F;
    acc = duart_diag_init_loopback();
L_033F:
    state_val = (uint16_t)(0U);
L_0344:
    if ((uint16_t)(state_val) >= (uint16_t)(5U)) goto L_03BC;
    acc = duart_diag_wait_tx_empty();
    dst_off = (uint16_t)(state_val);
    SET_LO(acc, mem_rd8(0x88C9U, (uint16_t)(dst_off + 0x81EU)));
    SET_HI(acc, 0U);
    acc = (uint16_t)(0x4206U);
    acc = io_out8(acc, acc);
    acc = duart_diag_wait_rx_ready();
    acc = diag_delay_spin(loop_idx);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0x4206U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    dst_off = (uint16_t)(state_val);
    SET_LO(acc, mem_rd8(0x88C9U, (uint16_t)(dst_off + 0x81EU)));
    SET_HI(acc, 0U);
    if ((uint16_t)(acc) == (uint16_t)(tmp_word)) goto L_03B7;
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_03B7;
    SET_LO(acc, mem_rd8(0x88C9U, (uint16_t)(dst_off + 0x81EU)));
    SET_HI(acc, 0U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    acc = (uint16_t)(tmp_word);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
    cur_val = (uint16_t)(1U);
L_03B7:
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
    goto L_0344;
L_03BC:
    acc = duart_diag_init_normal();
    return acc;
}

/**
 * @brief Post rs-232 duart test: Invoke subsystem helper action
 * @address 88C9:03C7 (phys 0x89057, 27 bytes)
 */
uint16_t post_duart_call_sub_action(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;
    (void)flags_arg;

    acc = (uint16_t)(1U);
    acc = post_duart_poll_hw_timing(acc, mode_arg);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief POST[19] (LED 0x09): WCA control register test
 * @address 88C9:03E2 (phys 0x89072, 304 bytes)
 */
uint16_t post_wca_control(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x88C9U;
    uint16_t extra_seg = 0x88C9U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    (void)mode_arg;

    cur_val = (uint16_t)(0x100U);
    state_val = (uint16_t)(0x55U);
    acc = duart_diag_init_loopback();
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x420AU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    acc = (uint16_t)(4U);
    acc = (uint16_t)(2U);
    acc = common_ipc_init_channel(acc, acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_041D;
    goto L_04F7;
L_041D:
    acc = (uint16_t)(0x3CU);
    acc = common_ipc_post_cmd(acc);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(4U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(2U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(2U);
    acc = (uint16_t)(0x420AU);
    acc = io_out8(acc, acc);
    acc = duart_diag_wait_tx_empty();
    acc = (uint16_t)(0x4206U);
    acc = io_out8(acc, state_val);
    acc = diag_delay_abortable(cur_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0x3CU));
    src_off = (uint16_t)(mem_rd16(0x88C9U, 0x81AU));
    extra_seg = mem_rd16(0x88C9U, (uint16_t)(0x81AU + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    dst_off = (uint16_t)(mem_rd16(0x88C9U, 0x81AU));
    data_seg = mem_rd16(0x88C9U, (uint16_t)(0x81AU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0x3CU)) goto L_04A3;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
L_04A3:
    acc = (uint16_t)(0x20U);
    acc = (uint16_t)(0x4204U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x420AU);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(4U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(2U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0x3CU);
    acc = common_ipc_wait_reply(acc);
    goto L_0507;
L_04F7:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(4U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x32U));
L_0507:
    acc = duart_diag_init_normal();
    return acc;
}

/**
 * @brief Post rs-232 duart test: Execute RS-232 DUART diagnostic test sequence
 * @address 88C9:0512 (phys 0x891A2, 486 bytes)
 */
uint16_t post_duart_test_duart_path(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x88C9U;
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

    state_val = (uint16_t)(0xFFFU);
    tmp_word = (uint16_t)(0x55U);
    saved_val = (uint16_t)(0xFFFFU);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x4202U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    acc = duart_diag_init_loopback();
    acc = (uint16_t)(0x3CU);
    acc = common_ipc_post_cmd(acc);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(4U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(2U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(2U);
    acc = (uint16_t)(0x420AU);
    acc = io_out8(acc, acc);
    dst_off = (uint16_t)(mem_rd16(0x88C9U, 0x81AU));
    data_seg = mem_rd16(0x88C9U, (uint16_t)(0x81AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xFFU));
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)(0x4204U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xBBU);
    acc = (uint16_t)(0x4202U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xE0U);
    acc = (uint16_t)(0x4208U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(5U);
    acc = (uint16_t)(0x4204U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xB0U);
    acc = (uint16_t)(0x3106U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xFFU);
    acc = (uint16_t)(0x3104U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xFFU);
    acc = (uint16_t)(0x3104U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x3200U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0x4206U);
    acc = io_out8(acc, tmp_word);
    acc = diag_delay_abortable(state_val);
    acc = (uint16_t)(0xD8U);
    acc = (uint16_t)(0x3106U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(0x3104U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0x3104U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    acc = (uint16_t)(loop_idx);
    SET_LO(count, 8U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(entry_off));
    entry_seg = (uint16_t)(acc);
    acc = (uint16_t)(saved_val);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(entry_seg));
    cur_val = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    if ((uint16_t)(cur_val) >= (uint16_t)(0x16FBU)) goto L_067E;
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0x16FBU));
    goto L_069B;
L_067E:
    if ((uint16_t)(cur_val) <= (uint16_t)(0x19D9U)) goto L_0692;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0x19D9U));
    goto L_069B;
L_0692:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(cur_val);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
L_069B:
    acc = (uint16_t)(3U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(4U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(2U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x420AU);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0x3CU);
    acc = common_ipc_wait_reply(acc);
    acc = (uint16_t)(0x20U);
    acc = (uint16_t)(0x4204U);
    acc = io_out8(acc, acc);
    acc = duart_diag_init_normal();
    return acc;
}

/**
 * @brief Post rs-232 duart test: Poll/delay for hardware timing completion (init)
 * @address 88C9:06F8 (phys 0x89388, 264 bytes)
 */
uint16_t post_duart_poll_hw_timing_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x88C9U;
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

    work_word = (uint16_t)(0xAAU);
    saved_val = (uint16_t)(0xCCU);
    entry_seg = (uint16_t)(0xF0U);
    entry_off = (uint16_t)(0xFU);
    loop_idx = (uint16_t)(0x55U);
    tmp_word = (uint16_t)(0x56U);
    match_flag = (uint16_t)(0x100U);
    acc = duart_diag_init_loopback();
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x4202U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    acc = duart_diag_wait_tx_empty();
    state_val = (uint16_t)(0U);
L_0743:
    if ((uint16_t)(state_val) >= (uint16_t)(6U)) goto L_0776;
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(frame_bp));
    data_seg = (uint16_t)(stack_seg);
    acc = (uint16_t)(0x4206U);
    acc = io_out8(acc, mem_rd16(data_seg, (uint16_t)(dst_off - 0x10U)));
    acc = duart_diag_wait_tx_empty();
    acc = diag_delay_spin(match_flag);
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
    goto L_0743;
L_0776:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x4202U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x4202U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0x10U));
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x10U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x10U));
    if ((uint16_t)(acc) == (uint16_t)(0x10U)) goto L_07B3;
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
L_07B3:
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    acc = (uint16_t)(0x4206U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    acc = (uint16_t)(0x4206U);
    acc = io_in8_u16ptr(acc, acc, stack_seg);
    acc = (uint16_t)(0x20U);
    acc = (uint16_t)(0x4204U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0x45U);
    acc = (uint16_t)(0x4204U);
    acc = io_out8(acc, acc);
    acc = duart_diag_init_normal();
    (void)tmp_word;
    (void)loop_idx;
    (void)entry_off;
    (void)entry_seg;
    (void)saved_val;
    (void)work_word;
    return acc;
}

/**
 * @brief Post rs-232 duart test: Invoke subsystem helper action (init)
 * @address 88C9:0800 (phys 0x89490, 26 bytes)
 */
uint16_t post_duart_call_sub_action_init(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;
    (void)flags_arg;

    acc = (uint16_t)(0U);
    acc = post_duart_poll_hw_timing(acc, mode_arg);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Post wca adder/fifo test: Process subsystem entry/record
 * @address 894C:0038 (phys 0x894F8, 57 bytes)
 */
uint16_t post_wca_process_entry(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x1AU);
    acc = (uint16_t)(0x1980U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0x7FU);
    acc = (uint16_t)(0x1860U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(4U);
    acc = (uint16_t)(0x1900U);
    acc = io_out16(acc, acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Post wca adder/fifo test: Process subsystem entry/record (init)
 * @address 894C:0071 (phys 0x89531, 41 bytes)
 */
uint16_t post_wca_process_entry_init(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(5U);
    acc = (uint16_t)(0x1900U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0x7FU);
    acc = (uint16_t)(0x1860U);
    acc = io_out16(acc, acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Post wca adder/fifo test: Process subsystem entry/record (reset)
 * @address 894C:009A (phys 0x8955A, 40 bytes)
 */
uint16_t post_wca_process_entry_reset(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x1980U);
    acc = io_out16(acc, mode_arg);
    acc = (uint16_t)(0x1AU);
    acc = (uint16_t)(0x1980U);
    acc = io_out16(acc, acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Post wca adder/fifo test: Execute extended subsystem routine
 * @address 8963:0000 (phys 0x89630, 206 bytes)
 */
uint16_t post_wca_exec_routine(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8963U;
    uint16_t extra_seg = 0x8963U;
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
    (void)mode_arg;

    tmp_word = (uint16_t)(0U);
    match_flag = (uint16_t)(1U);
    work_word = (uint16_t)(2U);
    saved_val = (uint16_t)(0x20U);
    entry_seg = (uint16_t)(0x40U);
    entry_off = (uint16_t)(0x80U);
    loop_idx = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x1860U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    acc = (uint16_t)(loop_idx);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    acc = (uint16_t)(loop_idx);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    acc = wca_diag_reset();
    cur_val = (uint16_t)(0U);
L_0051:
    if ((uint16_t)(cur_val) >= (uint16_t)(6U)) goto L_00C3;
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(frame_bp));
    data_seg = (uint16_t)(stack_seg);
    acc = (uint16_t)(0x1860U);
    acc = io_out16(acc, mem_rd16(data_seg, (uint16_t)(dst_off - 0x12U)));
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0x1860U);
    acc = io_in16_ptr(acc, acc, stack_seg);
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(frame_bp));
    data_seg = (uint16_t)(stack_seg);
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xE3U));
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off - 0x12U)))) goto L_00BE;
    if ((uint16_t)(tmp_word) != (uint16_t)(0U)) goto L_00BE;
    tmp_word = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
    src_off = (uint16_t)(cur_val);
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(frame_bp));
    extra_seg = (uint16_t)(stack_seg);
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off - 0x12U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xE3U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
L_00BE:
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_0051;
L_00C3:
    acc = post_wca_process_entry_init();
    (void)entry_off;
    (void)entry_seg;
    (void)saved_val;
    (void)work_word;
    (void)match_flag;
    return acc;
}

/**
 * @brief POST[20] (LED 0x08): WCA compressor test
 * @address 8963:00CE (phys 0x896FE, 252 bytes)
 */
uint16_t post_wca_compressor(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8963U;
    uint16_t extra_seg = 0x8963U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    (void)mode_arg;

    cur_val = (uint16_t)(0xFFU);
    acc = post_wca_process_entry();
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x1860U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    acc = (uint16_t)(2U);
    acc = (uint16_t)(1U);
    acc = common_ipc_init_channel(acc, acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0102;
    goto L_01AF;
L_0102:
    acc = (uint16_t)(0x2AU);
    acc = common_ipc_post_cmd(acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(2U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0x1EU);
    acc = post_wca_process_entry_reset(acc);
    acc = diag_delay_abortable(cur_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0x2AU));
    src_off = (uint16_t)(mem_rd16(0x8963U, 0x41AU));
    extra_seg = mem_rd16(0x8963U, (uint16_t)(0x41AU + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    dst_off = (uint16_t)(mem_rd16(0x8963U, 0x41AU));
    data_seg = mem_rd16(0x8963U, (uint16_t)(0x41AU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0x2AU)) goto L_0170;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
L_0170:
    acc = (uint16_t)(1U);
    acc = (uint16_t)(2U);
    acc = wca_diag_set_ctrl_bit(acc, acc);
    acc = (uint16_t)(0x2AU);
    acc = common_ipc_wait_reply(acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(2U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    goto L_01BF;
L_01AF:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x32U));
L_01BF:
    acc = post_wca_process_entry_init();
    return acc;
}

/**
 * @brief POST[21] (LED 0x07): WCA adder test
 * @address 8963:01CA (phys 0x897FA, 309 bytes)
 */
uint16_t post_wca_adder(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8963U;
    uint16_t extra_seg = 0x8963U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    (void)mode_arg;

    cur_val = (uint16_t)(0xFFFU);
    acc = post_wca_process_entry();
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x1860U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_ipc_init_channel(acc, acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_01FD;
    goto L_02E4;
L_01FD:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1840U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1846U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x1842U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0x28U);
    acc = common_ipc_post_cmd(acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(9U);
    acc = wca_diag_set_ctrl_bit(acc, acc);
    acc = (uint16_t)(0x18U);
    acc = post_wca_process_entry_reset(acc);
    acc = diag_delay_abortable(cur_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0x28U));
    src_off = (uint16_t)(mem_rd16(0x8963U, 0x41AU));
    extra_seg = mem_rd16(0x8963U, (uint16_t)(0x41AU + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    dst_off = (uint16_t)(mem_rd16(0x8963U, 0x41AU));
    data_seg = mem_rd16(0x8963U, (uint16_t)(0x41AU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0x28U)) goto L_02A6;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
L_02A6:
    acc = (uint16_t)(1U);
    acc = (uint16_t)(3U);
    acc = wca_diag_set_ctrl_bit(acc, acc);
    acc = (uint16_t)(0x28U);
    acc = common_ipc_wait_reply(acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    goto L_02F4;
L_02E4:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(0U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x32U));
L_02F4:
    acc = post_wca_process_entry_init();
    return acc;
}

/**
 * @brief POST[22] (LED 0x06): WCA memory/pipeline test
 * @address 8963:02FF (phys 0x8992F, 282 bytes)
 */
uint16_t post_wca_memory(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8963U;
    uint16_t extra_seg = 0x8963U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    (void)mode_arg;

    cur_val = (uint16_t)(0xFFU);
    acc = post_wca_process_entry();
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x1860U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    acc = (uint16_t)(1U);
    acc = common_ipc_init_channel(acc, acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0330;
    goto L_03FE;
L_0330:
    acc = (uint16_t)(0x29U);
    acc = common_ipc_post_cmd(acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0x8AU);
    acc = (uint16_t)(0x1980U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0x9AU);
    acc = (uint16_t)(0x1980U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(4U);
    acc = (uint16_t)(0x1980U);
    acc = io_out16(acc, acc);
    acc = diag_delay_abortable(cur_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0x29U));
    src_off = (uint16_t)(mem_rd16(0x8963U, 0x41AU));
    extra_seg = mem_rd16(0x8963U, (uint16_t)(0x41AU + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    dst_off = (uint16_t)(mem_rd16(0x8963U, 0x41AU));
    data_seg = mem_rd16(0x8963U, (uint16_t)(0x41AU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0x29U)) goto L_03C2;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
L_03C2:
    acc = (uint16_t)(1U);
    acc = (uint16_t)(4U);
    acc = wca_diag_set_ctrl_bit(acc, acc);
    acc = (uint16_t)(0x29U);
    acc = common_ipc_wait_reply(acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    goto L_040E;
L_03FE:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(1U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x32U));
L_040E:
    acc = post_wca_process_entry_init();
    return acc;
}

/**
 * @brief Post wca adder/fifo test: Execute WCA diagnostic register/FIFO test sequence
 * @address 8963:0420 (phys 0x89A50, 379 bytes)
 */
uint16_t post_wca_test_wca_path(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8963U;
    uint16_t extra_seg = 0x8963U;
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
    (void)mode_arg;

    state_val = (uint16_t)(0U);
    loop_idx = (uint16_t)(0xFFU);
    slot_val = (uint16_t)(0U);
    chk_word = (uint16_t)(0U);
    bound_val = (uint16_t)(0U);
    delta_val = (uint16_t)(0U);
    next_idx = (uint16_t)(0U);
    byte_val = (uint16_t)(0U);
    field_seg = (uint16_t)(0U);
    field_off = (uint16_t)(0U);
    res_code = (uint16_t)(0U);
    active_id = (uint16_t)(0U);
    retry_cnt = (uint16_t)(0U);
    match_flag = (uint16_t)(0U);
    work_word = (uint16_t)(0U);
    saved_val = (uint16_t)(0U);
    entry_seg = (uint16_t)(0U);
    entry_off = (uint16_t)(8U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x1840U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    src_off = (uint16_t)(mem_rd16(0x8963U, 0x436U));
    extra_seg = mem_rd16(0x8963U, (uint16_t)(0x436U + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x1EU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x1EU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    acc = wca_diag_reset();
    cur_val = (uint16_t)(0U);
L_04AF:
    if ((uint16_t)(cur_val) < (uint16_t)(0x10U)) goto L_04B8;
    goto L_0590;
L_04B8:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1846U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0x7FFFU);
    acc = (uint16_t)(0x1840U);
    acc = io_out16(acc, acc);
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x8963U, 0x436U)));
    data_seg = (uint16_t)(mem_rd16(0x8963U, 0x438U));
    acc = (uint16_t)(0x1842U);
    acc = io_out16(acc, mem_rd16(data_seg, dst_off));
    acc = (uint16_t)(1U);
    acc = (uint16_t)(9U);
    acc = wca_diag_set_ctrl_bit(acc, acc);
    acc = (uint16_t)(0x18U);
    acc = post_wca_process_entry_reset(acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x4000U);
    acc = post_wca_dma_io_wca_reg(acc, acc);
    acc = (uint16_t)(6U);
    acc = wca_diag_clock_pulses(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0x1860U);
    acc = io_in16_ptr(acc, acc, stack_seg);
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(frame_bp));
    data_seg = (uint16_t)(stack_seg);
    acc = (uint16_t)(tmp_word);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(8U));
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off - 0x28U)))) goto L_057A;
    if ((uint16_t)(state_val) != (uint16_t)(0U)) goto L_057A;
    state_val = (uint16_t)(1U);
    src_off = (uint16_t)(cur_val);
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(frame_bp));
    extra_seg = (uint16_t)(stack_seg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off - 0x28U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    acc = (uint16_t)(tmp_word);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(8U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
L_057A:
    acc = (uint16_t)(1U);
    acc = (uint16_t)(3U);
    acc = wca_diag_set_ctrl_bit(acc, acc);
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_04AF;
L_0590:
    acc = post_wca_process_entry_init();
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
    (void)byte_val;
    (void)next_idx;
    (void)delta_val;
    (void)bound_val;
    (void)chk_word;
    (void)slot_val;
    return acc;
}

/**
 * @brief Post wca adder/fifo test: Execute WCA diagnostic register/FIFO test sequence (init)
 * @address 8963:059B (phys 0x89BCB, 698 bytes)
 */
uint16_t post_wca_test_wca_path_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8963U;
    uint16_t extra_seg = 0x8963U;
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
    (void)mode_arg;

    entry_off = (uint16_t)(0U);
    item_val = (uint16_t)(0U);
    slot_val = (uint16_t)(0x11U);
    chk_word = (uint16_t)(0x22U);
    bound_val = (uint16_t)(0x44U);
    delta_val = (uint16_t)(0x88U);
    next_idx = (uint16_t)(0x110U);
    byte_val = (uint16_t)(0x220U);
    field_seg = (uint16_t)(0x440U);
    field_off = (uint16_t)(0x880U);
    res_code = (uint16_t)(0x1100U);
    active_id = (uint16_t)(0x2200U);
    retry_cnt = (uint16_t)(0x4400U);
    match_flag = (uint16_t)(0x8800U);
    work_word = (uint16_t)(0x1000U);
    saved_val = (uint16_t)(0x2000U);
    entry_seg = (uint16_t)(0x4000U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x1840U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    acc = (uint16_t)(entry_seg);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    acc = (uint16_t)(entry_seg);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    acc = wca_diag_reset();
    acc = (uint16_t)(0x101U);
    acc = post_wca_dma_io_wca_reg(acc, acc);
    acc = (uint16_t)(0x14U);
    acc = wca_diag_clock_pulses(acc);
    cur_val = (uint16_t)(1U);
L_0637:
    if ((uint16_t)(cur_val) < (uint16_t)(0x10U)) goto L_0640;
    goto L_0760;
L_0640:
    acc = (uint16_t)(2U);
    acc = (uint16_t)(0x1842U);
    acc = io_out16(acc, acc);
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x8963U, 0x436U)));
    data_seg = (uint16_t)(mem_rd16(0x8963U, 0x438U));
    acc = (uint16_t)(0x1840U);
    acc = io_out16(acc, mem_rd16(data_seg, dst_off));
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x8963U, 0x436U)));
    data_seg = (uint16_t)(mem_rd16(0x8963U, 0x438U));
    acc = (uint16_t)(0x1846U);
    acc = io_out16(acc, mem_rd16(data_seg, dst_off));
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0xAU);
    acc = wca_diag_set_ctrl_bit(acc, acc);
    acc = (uint16_t)(0x1EU);
    acc = post_wca_process_entry_reset(acc);
    acc = (uint16_t)(1U);
    acc = post_wca_dma_io_wca_reg(acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0x1980U);
    acc = io_in16_ptr(acc, acc, stack_seg);
    state_val = (uint16_t)((uint16_t)(state_val) & (uint16_t)(0xFFU));
    acc = (uint16_t)(2U);
    acc = wca_diag_clock_pulses(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0x1980U);
    acc = io_in16_ptr(acc, acc, stack_seg);
    tmp_word = (uint16_t)((uint16_t)(tmp_word) & (uint16_t)(0xFFU));
    dst_off = (uint16_t)(tmp_word);
    dst_off = (uint16_t)((uint16_t)(dst_off) >> ((1U) & 0x1FU));
    acc = (uint16_t)(tmp_word);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(1U));
    SET_LO(count, 7U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(dst_off));
    tmp_word = (uint16_t)(acc);
    SET_LO(count, 8U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(state_val));
    loop_idx = (uint16_t)(acc);
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(frame_bp));
    data_seg = (uint16_t)(stack_seg);
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off - 0x2AU)))) goto L_073E;
    if ((uint16_t)(entry_off) != (uint16_t)(0U)) goto L_073E;
    entry_off = (uint16_t)(1U);
    src_off = (uint16_t)(cur_val);
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(frame_bp));
    extra_seg = (uint16_t)(stack_seg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off - 0x2AU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    acc = (uint16_t)(loop_idx);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
L_073E:
    acc = (uint16_t)(4U);
    acc = wca_diag_clock_pulses(acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(3U);
    acc = wca_diag_set_ctrl_bit(acc, acc);
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_0637;
L_0760:
    acc = (uint16_t)(0x11U);
    acc = (uint16_t)(0x1842U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0x10U);
    acc = (uint16_t)(0x1840U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0x3FFFU);
    acc = (uint16_t)(0x1846U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0xAU);
    acc = wca_diag_set_ctrl_bit(acc, acc);
    acc = (uint16_t)(0x1EU);
    acc = post_wca_process_entry_reset(acc);
    acc = (uint16_t)(1U);
    acc = post_wca_dma_io_wca_reg(acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0x1980U);
    acc = io_in16_ptr(acc, acc, stack_seg);
    state_val = (uint16_t)((uint16_t)(state_val) & (uint16_t)(0xFFU));
    acc = (uint16_t)(2U);
    acc = wca_diag_clock_pulses(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0x1980U);
    acc = io_in16_ptr(acc, acc, stack_seg);
    tmp_word = (uint16_t)((uint16_t)(tmp_word) & (uint16_t)(0xFFU));
    dst_off = (uint16_t)(tmp_word);
    dst_off = (uint16_t)((uint16_t)(dst_off) >> ((1U) & 0x1FU));
    acc = (uint16_t)(tmp_word);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(1U));
    SET_LO(count, 7U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(dst_off));
    tmp_word = (uint16_t)(acc);
    SET_LO(count, 8U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(state_val));
    loop_idx = (uint16_t)(acc);
    if ((uint16_t)(loop_idx) == (uint16_t)(0U)) goto L_082E;
    if ((uint16_t)(entry_off) != (uint16_t)(0U)) goto L_082E;
    entry_off = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x32U));
L_082E:
    acc = (uint16_t)(4U);
    acc = wca_diag_clock_pulses(acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(3U);
    acc = wca_diag_set_ctrl_bit(acc, acc);
    acc = post_wca_process_entry_init();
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
    (void)bound_val;
    (void)chk_word;
    (void)slot_val;
    (void)item_val;
    return acc;
}

/**
 * @brief Post wca adder/fifo test: Execute WCA diagnostic register/FIFO test sequence (reset)
 * @address 8963:0860 (phys 0x89E90, 394 bytes)
 */
uint16_t post_wca_test_wca_path_reset(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8963U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    (void)mode_arg;

    tmp_word = (uint16_t)(0U);
    acc = (uint16_t)(mem_rd16(0x8963U, 0x1AAU));
    hi_word = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(hi_word));
    acc = (uint16_t)(mem_rd16(0x8963U, 0x1BCU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(0x8963U, 0x1BCU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    cur_val = (uint16_t)(0U);
L_0895:
    if ((uint16_t)(cur_val) < (uint16_t)(0xFU)) goto L_089E;
    goto L_09DF;
L_089E:
    state_val = (uint16_t)(0U);
L_08A3:
    if ((uint16_t)(state_val) < (uint16_t)(9U)) goto L_08AC;
    goto L_09D9;
L_08AC:
    acc = wca_diag_reset();
    acc = (uint16_t)(0x101U);
    acc = post_wca_dma_io_wca_reg(acc, acc);
    acc = (uint16_t)(0x14U);
    acc = wca_diag_clock_pulses(acc);
    acc = (uint16_t)(0xAU);
    acc = post_wca_process_entry_reset(acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x40U);
    acc = post_wca_dma_io_wca_reg(acc, acc);
    acc = (uint16_t)(0x1874U);
    acc = io_out16(acc, cur_val);
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x8963U, 0x18AU)));
    data_seg = (uint16_t)(mem_rd16(0x8963U, 0x18CU));
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = io_out16(mem_rd16(0x8963U, (uint16_t)(dst_off + 0x18EU)), mem_rd16(data_seg, dst_off));
    acc = (uint16_t)(0xAU);
    acc = post_wca_process_entry_reset(acc);
    acc = (uint16_t)(2U);
    acc = wca_diag_clock_pulses(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0x1980U);
    acc = io_in16_ptr(acc, acc, stack_seg);
    loop_idx = (uint16_t)((uint16_t)(loop_idx) & (uint16_t)(0xFFU));
    acc = (uint16_t)(2U);
    acc = wca_diag_clock_pulses(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(0x1980U);
    acc = io_in16_ptr(acc, acc, stack_seg);
    entry_off = (uint16_t)((uint16_t)(entry_off) & (uint16_t)(0xFFU));
    dst_off = (uint16_t)(entry_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) >> ((1U) & 0x1FU));
    acc = (uint16_t)(entry_off);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(1U));
    SET_LO(count, 7U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(dst_off));
    entry_off = (uint16_t)(acc);
    SET_LO(count, 8U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(loop_idx));
    entry_seg = (uint16_t)(acc);
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(0x8963U, (uint16_t)(dst_off + 0x1ACU)))) goto L_09CE;
    if ((uint16_t)(tmp_word) != (uint16_t)(0U)) goto L_09CE;
    tmp_word = (uint16_t)(1U);
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0x8963U, (uint16_t)(dst_off + 0x18EU)));
    hi_word = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(hi_word));
    src_off = (uint16_t)(state_val);
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0x8963U, (uint16_t)(src_off + 0x1ACU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    acc = (uint16_t)(entry_seg);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    src_off = (uint16_t)(cur_val);
    SET_LO(acc, mem_rd8(0x8963U, (uint16_t)(src_off + 0x1BEU)));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
L_09CE:
    acc = post_wca_process_entry_init();
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
    goto L_08A3;
L_09D9:
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_0895;
L_09DF:
    acc = common_rom_f1d1_00dd_fn();
    return acc;
}

/**
 * @brief Post wca adder/fifo test: Execute WCA diagnostic register/FIFO test sequence (setup)
 * @address 8963:0A30 (phys 0x8A060, 387 bytes)
 */
uint16_t post_wca_test_wca_path_setup(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8963U;
    uint16_t extra_seg = 0x8963U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    (void)mode_arg;

    state_val = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x1870U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    src_off = (uint16_t)(mem_rd16(0x8963U, 0x184U));
    extra_seg = mem_rd16(0x8963U, (uint16_t)(0x184U + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0xEU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0xEU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    acc = wca_diag_reset();
    acc = (uint16_t)(0x101U);
    acc = post_wca_dma_io_wca_reg(acc, acc);
    acc = (uint16_t)(0x14U);
    acc = wca_diag_clock_pulses(acc);
    entry_off = (uint16_t)(0U);
    entry_seg = (uint16_t)(0U);
L_0A88:
    if ((uint16_t)(entry_off) < (uint16_t)(0xEBU)) goto L_0A92;
    goto L_0B23;
L_0A92:
    acc = (uint16_t)(1U);
    acc = wca_diag_clock_pulses(acc);
    acc = (uint16_t)(0xE3U);
    acc = (uint16_t)(0x1860U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0x187EU);
    acc = io_in16_ptr(acc, acc, stack_seg);
    acc = (uint16_t)(0x63U);
    acc = (uint16_t)(0x1860U);
    acc = io_out16(acc, acc);
    loop_idx = (uint16_t)((uint16_t)(loop_idx) & (uint16_t)(0x101U));
    acc = (uint16_t)(loop_idx);
    if ((uint16_t)(acc) != (uint16_t)(0x101U)) goto L_0B1D;
    if ((uint16_t)(entry_off) >= (uint16_t)(0xEBU)) goto L_0B1D;
    acc = (uint16_t)(0x14U);
    acc = wca_diag_clock_pulses(acc);
    entry_off = (uint16_t)(0U);
    acc = (uint16_t)(entry_seg);
    entry_seg = (uint16_t)((uint16_t)(entry_seg) + 1U);
    if ((uint16_t)(acc) <= (uint16_t)(5U)) goto L_0B1D;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x187EU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0U));
    acc = (uint16_t)(loop_idx);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
    goto L_0BA8;
L_0B1D:
    entry_off = (uint16_t)((uint16_t)(entry_off) + 1U);
    goto L_0A88;
L_0B23:
    cur_val = (uint16_t)(0U);
L_0B28:
    if ((uint16_t)(cur_val) >= (uint16_t)(8U)) goto L_0BA8;
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x8963U, 0x184U)));
    data_seg = (uint16_t)(mem_rd16(0x8963U, 0x186U));
    acc = (uint16_t)(0x1870U);
    acc = io_out16(acc, mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0x1980U);
    acc = io_in16_ptr(acc, acc, stack_seg);
    tmp_word = (uint16_t)((uint16_t)(tmp_word) & (uint16_t)(0xFFU));
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x8963U, 0x184U)));
    data_seg = (uint16_t)(mem_rd16(0x8963U, 0x186U));
    acc = (uint16_t)(tmp_word);
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(data_seg, dst_off))) goto L_0BA3;
    if ((uint16_t)(state_val) != (uint16_t)(0U)) goto L_0BA3;
    state_val = (uint16_t)(1U);
    src_off = (uint16_t)(cur_val);
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(mem_rd16(0x8963U, 0x184U)));
    extra_seg = (uint16_t)(mem_rd16(0x8963U, 0x186U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    acc = (uint16_t)(tmp_word);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x32U));
L_0BA3:
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_0B28;
L_0BA8:
    acc = post_wca_process_entry_init();
    return acc;
}

/**
 * @brief Post wca adder/fifo test: Execute extended subsystem routine (init)
 * @address 8A1F:0000 (phys 0x8A1F0, 372 bytes)
 */
uint16_t post_wca_exec_routine_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8A1FU;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    cur_val = (uint16_t)(0U);
    state_val = (uint16_t)(0U);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x20U));
    if ((uint16_t)(acc) != (uint16_t)(0x20U)) goto L_002F;
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(val_arg));
    data_seg = (uint16_t)(cmd_arg);
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
L_002F:
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x10U));
    if ((uint16_t)(acc) != (uint16_t)(0x10U)) goto L_004C;
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(val_arg));
    data_seg = (uint16_t)(cmd_arg);
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
L_004C:
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(1U));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0069;
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(val_arg));
    data_seg = (uint16_t)(cmd_arg);
    mem_wr16(data_seg, dst_off, (uint16_t)(5U));
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
L_0069:
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(4U));
    if ((uint16_t)(acc) != (uint16_t)(4U)) goto L_0086;
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(val_arg));
    data_seg = (uint16_t)(cmd_arg);
    mem_wr16(data_seg, dst_off, (uint16_t)(3U));
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
L_0086:
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(2U));
    if ((uint16_t)(acc) != (uint16_t)(2U)) goto L_00A3;
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(val_arg));
    data_seg = (uint16_t)(cmd_arg);
    mem_wr16(data_seg, dst_off, (uint16_t)(4U));
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
L_00A3:
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(8U));
    if ((uint16_t)(acc) != (uint16_t)(8U)) goto L_00C0;
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(val_arg));
    data_seg = (uint16_t)(cmd_arg);
    mem_wr16(data_seg, dst_off, (uint16_t)(2U));
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
L_00C0:
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x20U));
    if ((uint16_t)(acc) != (uint16_t)(0x20U)) goto L_00DD;
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(flags_arg));
    data_seg = (uint16_t)(idx_arg);
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
L_00DD:
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(4U));
    if ((uint16_t)(acc) != (uint16_t)(4U)) goto L_00FA;
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(flags_arg));
    data_seg = (uint16_t)(idx_arg);
    mem_wr16(data_seg, dst_off, (uint16_t)(3U));
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
L_00FA:
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x10U));
    if ((uint16_t)(acc) != (uint16_t)(0x10U)) goto L_0117;
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(flags_arg));
    data_seg = (uint16_t)(idx_arg);
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
L_0117:
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(8U));
    if ((uint16_t)(acc) != (uint16_t)(8U)) goto L_0134;
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(flags_arg));
    data_seg = (uint16_t)(idx_arg);
    mem_wr16(data_seg, dst_off, (uint16_t)(2U));
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
L_0134:
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(1U));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0151;
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(flags_arg));
    data_seg = (uint16_t)(idx_arg);
    mem_wr16(data_seg, dst_off, (uint16_t)(5U));
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
L_0151:
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(2U));
    if ((uint16_t)(acc) != (uint16_t)(2U)) goto L_016E;
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(flags_arg));
    data_seg = (uint16_t)(idx_arg);
    mem_wr16(data_seg, dst_off, (uint16_t)(4U));
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
L_016E:
    return acc;
}

/**
 * @brief Post wca adder/fifo test: Execute subsystem operation
 * @address 8A1F:0174 (phys 0x8A364, 143 bytes)
 */
uint16_t post_wca_handle_operation(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8A1FU;
    uint16_t extra_seg = 0x8A1FU;
    uint16_t cur_val = 0U;

    cur_val = (uint16_t)(0U);
L_017F:
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mode_arg));
    data_seg = (uint16_t)(flags_arg);
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0xFFU)) goto L_01FD;
    base = (uint16_t)(cur_val);
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(idx_arg));
    extra_seg = (uint16_t)(val_arg);
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mode_arg));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8A1FU, 0x7B4U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    src_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x8A1FU, (uint16_t)(src_off + 0x7BEU)));
    mem_wr16(extra_seg, base, (uint16_t)(acc));
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mode_arg));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0xFFU)) goto L_017F;
    base = (uint16_t)(cur_val);
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(0U));
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(idx_arg));
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mode_arg));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8A1FU, 0x7B4U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    src_off = (uint16_t)(acc);
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(0U));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(idx_arg));
    data_seg = (uint16_t)(val_arg);
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mem_rd16(0x8A1FU, (uint16_t)(src_off + 0x7BEU))));
    mem_wr16(extra_seg, base, (uint16_t)(acc));
    goto L_017F;
L_01FD:
    (void)hi_word;
    return acc;
}

/**
 * @brief Post wca adder/fifo test: Update compact parameter/status word
 * @address 8A1F:0203 (phys 0x8A3F3, 25 bytes)
 */
uint16_t post_wca_set_param_word(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x55U);
    acc = (uint16_t)(0x1870U);
    acc = io_out16(acc, acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Post wca adder/fifo test: Execute WCA diagnostic register/FIFO test sequence (config)
 * @address 8A1F:021C (phys 0x8A40C, 84 bytes)
 */
uint16_t post_wca_test_wca_path_config(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1846U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0xA9U);
    acc = (uint16_t)(0x1842U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0xAAU);
    acc = (uint16_t)(0x1840U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0xBU);
    acc = wca_diag_set_ctrl_bit(acc, acc);
    acc = (uint16_t)(0x12U);
    acc = post_wca_process_entry_reset(acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Post wca adder/fifo test: Execute WCA diagnostic register/FIFO test sequence (open)
 * @address 8A1F:0270 (phys 0x8A460, 84 bytes)
 */
uint16_t post_wca_test_wca_path_open(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1846U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0xA9U);
    acc = (uint16_t)(0x1842U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0xAAU);
    acc = (uint16_t)(0x1840U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(9U);
    acc = wca_diag_set_ctrl_bit(acc, acc);
    acc = (uint16_t)(0x18U);
    acc = post_wca_process_entry_reset(acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Post wca adder/fifo test: Execute WCA diagnostic register/FIFO test sequence (close)
 * @address 8A1F:02C4 (phys 0x8A4B4, 77 bytes)
 */
uint16_t post_wca_test_wca_path_close(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8A1FU;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1874U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0xCCU);
    acc = (uint16_t)(0x1800U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(7U);
    acc = wca_diag_set_ctrl_bit(acc, acc);
    dst_off = (uint16_t)(mem_rd16(0x8A1FU, 0x7B6U));
    data_seg = mem_rd16(0x8A1FU, (uint16_t)(0x7B6U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    acc = (uint16_t)(0xAU);
    acc = post_wca_process_entry_reset(acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Post wca adder/fifo test: Execute WCA diagnostic register/FIFO test sequence (start)
 * @address 8A1F:0311 (phys 0x8A501, 83 bytes)
 */
uint16_t post_wca_test_wca_path_start(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8A1FU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    state_val = (uint16_t)(0xDCU);
    cur_val = (uint16_t)(0x4000U);
    entry_off = (uint16_t)(0x1234U);
    dst_off = (uint16_t)(mem_rd16(0x8A1FU, 0x7B6U));
    data_seg = mem_rd16(0x8A1FU, (uint16_t)(0x7B6U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_034A;
    acc = (uint16_t)(0U);
    acc = (uint16_t)(7U);
    acc = wca_diag_set_ctrl_bit(acc, acc);
    dst_off = (uint16_t)(mem_rd16(0x8A1FU, 0x7B6U));
    data_seg = mem_rd16(0x8A1FU, (uint16_t)(0x7B6U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
L_034A:
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    acc = (uint16_t)(entry_off);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    (void)tmp_word;
    (void)loop_idx;
    return acc;
}

/**
 * @brief Post wca adder/fifo test: Execute WCA diagnostic register/FIFO test sequence (stop)
 * @address 8A1F:0364 (phys 0x8A554, 84 bytes)
 */
uint16_t post_wca_test_wca_path_stop(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1846U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0xA9U);
    acc = (uint16_t)(0x1842U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0xAAU);
    acc = (uint16_t)(0x1840U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0xAU);
    acc = wca_diag_set_ctrl_bit(acc, acc);
    acc = (uint16_t)(0x1EU);
    acc = post_wca_process_entry_reset(acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Post wca adder/fifo test: Dispatch operation via switch jump table
 * @address 8A1F:03B8 (phys 0x8A5A8, 137 bytes)
 */
uint16_t post_wca_dispatch_state(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8A1FU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t carry_bit = 0U;
    uint16_t cur_val = 0U;

    cur_val = (uint16_t)(0U);
L_03C3:
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mode_arg));
    data_seg = (uint16_t)(flags_arg);
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0xFFU)) goto L_043B;
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mode_arg));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) > (uint16_t)(5U)) return acc;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        default: break;
    }
    carry_bit = 1U;
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off))));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(7U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xEU));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x15U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x1CU));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x9AU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + src_off))));
    data_seg = (uint16_t)(acc);
    SET_HI(count, LO_BYTE(base));
    mem_wr16(stack_seg, (uint16_t)(frame_bp + src_off + 0x21CU), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + src_off + 0x21CU))) & (uint16_t)(base)));
    data_seg = (uint16_t)(0U);
    SET_HI(count, LO_BYTE(base));
    SET_LO(base, (uint8_t)(LO_BYTE(base)) - (uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off + 0x270U))) - carry_bit);
    data_seg = (uint16_t)(0U);
    SET_HI(count, LO_BYTE(base));
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + src_off + 0x2C4U))) + carry_bit);
    data_seg = (uint16_t)(0U);
    SET_HI(count, LO_BYTE(base));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(0x9AU));
    mem_wr16(stack_seg, (uint16_t)(frame_bp + dst_off), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off))) + (uint16_t)(acc) + carry_bit));
    data_seg = (uint16_t)(0U);
    SET_HI(count, LO_BYTE(base));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x649AU));
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(mem_rd16(data_seg, base)));
    SET_LO(count, mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off - 0x182U)));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(idx_arg));
    data_seg = (uint16_t)(val_arg);
    acc = wca_diag_clock_pulses(mem_rd16(data_seg, dst_off));
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_03C3;
L_043B:
    return acc;
}

/**
 * @brief Post wca adder/fifo test: Execute WCA diagnostic register/FIFO test sequence (update)
 * @address 8A1F:0441 (phys 0x8A631, 382 bytes)
 */
uint16_t post_wca_test_wca_path_update(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8A1FU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    (void)val_arg;

    cur_val = (uint16_t)(0U);
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(flags_arg));
    data_seg = (uint16_t)(idx_arg);
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0xFFU)) goto L_047E;
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(flags_arg));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8A1FU, 0x7B4U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = wca_diag_clock_pulses(mem_rd16(0x8A1FU, (uint16_t)(dst_off + 0x7C0U)));
L_047E:
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(flags_arg));
    data_seg = (uint16_t)(idx_arg);
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(0xFFU)) goto L_0493;
    goto L_05B9;
L_0493:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0x1980U);
    acc = io_in16_ptr(acc, acc, stack_seg);
    state_val = (uint16_t)((uint16_t)(state_val) & (uint16_t)(0xFFU));
    src_off = (uint16_t)(cur_val);
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(flags_arg));
    data_seg = (uint16_t)(idx_arg);
    acc = (uint16_t)(mem_rd16(data_seg, src_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8A1FU, 0x7B4U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(state_val);
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(0x8A1FU, (uint16_t)(dst_off + 0x7C6U)))) goto L_0502;
    dst_off = (uint16_t)(mem_rd16(0x8A1FU, 0x7BAU));
    data_seg = mem_rd16(0x8A1FU, (uint16_t)(0x7BAU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0502;
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(flags_arg));
    data_seg = (uint16_t)(idx_arg);
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8A1FU, 0x7B4U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    src_off = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x10U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x10U) + 2U));
    acc = (uint16_t)(mem_rd16(0x8A1FU, (uint16_t)(src_off + 0x7C6U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    acc = (uint16_t)(state_val);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x31U));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
L_0502:
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(flags_arg));
    data_seg = (uint16_t)(idx_arg);
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8A1FU, 0x7B4U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = wca_diag_clock_pulses(mem_rd16(0x8A1FU, (uint16_t)(dst_off + 0x7C2U)));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0x1980U);
    acc = io_in16_ptr(acc, acc, stack_seg);
    tmp_word = (uint16_t)((uint16_t)(tmp_word) & (uint16_t)(0xFFU));
    src_off = (uint16_t)(cur_val);
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(flags_arg));
    data_seg = (uint16_t)(idx_arg);
    acc = (uint16_t)(mem_rd16(data_seg, src_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8A1FU, 0x7B4U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(tmp_word);
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(0x8A1FU, (uint16_t)(dst_off + 0x7C8U)))) goto L_0592;
    dst_off = (uint16_t)(mem_rd16(0x8A1FU, 0x7BAU));
    data_seg = mem_rd16(0x8A1FU, (uint16_t)(0x7BAU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0592;
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(flags_arg));
    data_seg = (uint16_t)(idx_arg);
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8A1FU, 0x7B4U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    src_off = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x10U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x10U) + 2U));
    acc = (uint16_t)(mem_rd16(0x8A1FU, (uint16_t)(src_off + 0x7C8U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    acc = (uint16_t)(tmp_word);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x31U));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
L_0592:
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(flags_arg));
    data_seg = (uint16_t)(idx_arg);
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8A1FU, 0x7B4U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = wca_diag_clock_pulses(mem_rd16(0x8A1FU, (uint16_t)(dst_off + 0x7C4U)));
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_047E;
L_05B9:
    (void)hi_word;
    return acc;
}

/**
 * @brief Post wca adder/fifo test: Poll/delay for hardware timing completion
 * @address 8A1F:05BF (phys 0x8A7AF, 501 bytes)
 */
uint16_t post_wca_poll_hw_timing(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8A1FU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    (void)flags_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x1980U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(0U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    dst_off = (uint16_t)(mem_rd16(0x8A1FU, 0x7BAU));
    data_seg = mem_rd16(0x8A1FU, (uint16_t)(0x7BAU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    cur_val = (uint16_t)(0U);
L_05EF:
    if ((uint16_t)(cur_val) < (uint16_t)(8U)) goto L_05F8;
    goto L_07AE;
L_05F8:
    dst_off = (uint16_t)(mem_rd16(0x8A1FU, 0x7B6U));
    data_seg = mem_rd16(0x8A1FU, (uint16_t)(0x7B6U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    state_val = (uint16_t)(0U);
L_0606:
    if ((uint16_t)(state_val) >= (uint16_t)(6U)) goto L_063B;
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(frame_bp));
    data_seg = (uint16_t)(stack_seg);
    mem_wr16(data_seg, (uint16_t)(dst_off - 0x10U), (uint16_t)(0xFFU));
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(frame_bp));
    data_seg = (uint16_t)(stack_seg);
    mem_wr16(data_seg, (uint16_t)(dst_off - 0x1CU), (uint16_t)(0xFFU));
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(frame_bp));
    data_seg = (uint16_t)(stack_seg);
    mem_wr16(data_seg, (uint16_t)(dst_off - 0x28U), (uint16_t)(0xFFU));
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
    goto L_0606;
L_063B:
    acc = wca_diag_reset();
    acc = (uint16_t)(0x101U);
    acc = post_wca_dma_io_wca_reg(acc, acc);
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0x8A1FU, (uint16_t)(dst_off + 0x806U)));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x20U));
    if ((uint16_t)(acc) != (uint16_t)(0x20U)) goto L_0673;
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x101U);
    acc = post_wca_dma_io_wca_reg(acc, acc);
    acc = (uint16_t)(0xFCU);
    goto L_0676;
L_0673:
    acc = (uint16_t)(0x14U);
L_0676:
    acc = wca_diag_clock_pulses(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = post_wca_exec_routine_init(mem_rd16(0x8A1FU, (uint16_t)(dst_off + 0x806U)), acc, stack_seg, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = post_wca_handle_operation(acc, stack_seg, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = post_wca_dispatch_state(acc, stack_seg, acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(0x8A1FU, 0x7B6U));
    data_seg = mem_rd16(0x8A1FU, (uint16_t)(0x7B6U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_06E1;
    acc = (uint16_t)(0U);
    acc = (uint16_t)(7U);
    acc = wca_diag_set_ctrl_bit(acc, acc);
    dst_off = (uint16_t)(mem_rd16(0x8A1FU, 0x7B6U));
    data_seg = mem_rd16(0x8A1FU, (uint16_t)(0x7B6U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
L_06E1:
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = post_wca_test_wca_path_update(cur_val, acc, stack_seg, mode_arg);
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    if (((mem_rd16(0x8A1FU, (uint16_t)(dst_off + 0x806U))) & (0x19U)) != 0U) goto L_0708;
    goto L_07A3;
L_0708:
    acc = post_wca_process_entry();
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1846U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x1842U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1840U);
    acc = io_out16(acc, acc);
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0x8A1FU, (uint16_t)(dst_off + 0x806U)));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(1U));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0752;
    acc = (uint16_t)(0x1EU);
    goto L_077E;
L_0752:
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0x8A1FU, (uint16_t)(dst_off + 0x806U)));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(8U));
    if ((uint16_t)(acc) != (uint16_t)(8U)) goto L_0769;
    acc = (uint16_t)(0x18U);
    goto L_077E;
L_0769:
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0x8A1FU, (uint16_t)(dst_off + 0x806U)));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x10U));
    if ((uint16_t)(acc) != (uint16_t)(0x10U)) goto L_0787;
    acc = (uint16_t)(0x12U);
L_077E:
    acc = post_wca_process_entry_reset(acc);
L_0787:
    acc = (uint16_t)(0xFFU);
    acc = diag_delay_spin(acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(3U);
    acc = wca_diag_set_ctrl_bit(acc, acc);
L_07A3:
    acc = post_wca_process_entry_init();
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_05EF;
L_07AE:
    return acc;
}

/**
 * @brief Post wca adder/fifo test: Read/return compact state flag or constant
 * @address 8AA1:0000 (phys 0x8AA10, 12 bytes)
 */
uint16_t post_wca_get_state_flag(void)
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
 * @brief Post wca adder/fifo test: Execute WCA diagnostic register/FIFO test sequence (refresh)
 * @address 8AA1:000C (phys 0x8AA1C, 313 bytes)
 */
uint16_t post_wca_test_wca_path_refresh(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8AA1U;
    uint16_t extra_seg = 0x8AA1U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    (void)mode_arg;

    cur_val = (uint16_t)(0U);
    acc = post_wca_process_entry_init();
    acc = (uint16_t)(0U);
    acc = (uint16_t)(6U);
    acc = wca_diag_set_ctrl_bit(acc, acc);
    acc = post_wca_get_state_flag();
    loop_idx = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    entry_off = (uint16_t)(acc);
    dst_off = (uint16_t)(entry_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = common_rom_e061_0000_fn(mem_rd16(0x8AA1U, (uint16_t)(dst_off + 0x21AU)), mem_rd16(0x8AA1U, (uint16_t)(dst_off + 0x21CU)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(hi_word));
    base = (uint16_t)(entry_off);
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(mem_rd16(0x8AA1U, 0x216U)));
    extra_seg = (uint16_t)(mem_rd16(0x8AA1U, 0x218U));
    acc = (uint16_t)(mem_rd16(extra_seg, base));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    base = (uint16_t)(entry_off);
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(mem_rd16(0x8AA1U, 0x216U)));
    acc = (uint16_t)(mem_rd16(extra_seg, base));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    src_off = (uint16_t)(0U);
L_0085:
    if ((uint16_t)(src_off) >= (uint16_t)(loop_idx)) goto L_00B9;
    dst_off = (uint16_t)(src_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0x8AA1U, (uint16_t)(dst_off + 0x21AU)));
    hi_word = (uint16_t)(mem_rd16(0x8AA1U, (uint16_t)(dst_off + 0x21CU)));
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    base = (uint16_t)(src_off);
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(mem_rd16(0x8AA1U, 0x216U)));
    extra_seg = (uint16_t)(mem_rd16(0x8AA1U, 0x218U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x6U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x6U) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, base));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_0085;
L_00B9:
    src_off = (uint16_t)(0U);
L_00BB:
    if ((uint16_t)(src_off) >= (uint16_t)(loop_idx)) goto L_012F;
    dst_off = (uint16_t)(src_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0x8AA1U, (uint16_t)(dst_off + 0x21AU)));
    hi_word = (uint16_t)(mem_rd16(0x8AA1U, (uint16_t)(dst_off + 0x21CU)));
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    base = (uint16_t)(src_off);
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(mem_rd16(0x8AA1U, 0x216U)));
    extra_seg = (uint16_t)(mem_rd16(0x8AA1U, 0x218U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x6U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x6U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(extra_seg, base))) goto L_012C;
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_012C;
    acc = common_rom_e061_0000_fn(dst_off, hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(hi_word));
    base = (uint16_t)(src_off);
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(mem_rd16(0x8AA1U, 0x216U)));
    extra_seg = (uint16_t)(mem_rd16(0x8AA1U, 0x218U));
    acc = (uint16_t)(mem_rd16(extra_seg, base));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x6U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x6U) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, base));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
    cur_val = (uint16_t)(1U);
L_012C:
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_00BB;
L_012F:
    acc = (uint16_t)(1U);
    acc = (uint16_t)(6U);
    acc = wca_diag_set_ctrl_bit(acc, acc);
    (void)state_val;
    (void)tmp_word;
    return acc;
}

/**
 * @brief Post wca adder/fifo test: Execute WCA diagnostic register/FIFO test sequence (apply)
 * @address 8AA1:0145 (phys 0x8AB55, 89 bytes)
 */
uint16_t post_wca_test_wca_path_apply(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t cur_val = 0U;

    acc = post_wca_process_entry_init();
    acc = (uint16_t)(0U);
    acc = (uint16_t)(6U);
    acc = wca_diag_set_ctrl_bit(acc, acc);
    acc = post_wca_get_state_flag();
    cur_val = (uint16_t)(acc);
    if ((uint16_t)(cur_val) != (uint16_t)(4U)) goto L_0172;
    acc = (uint16_t)(0x7000U);
    goto L_0175;
L_0172:
    acc = (uint16_t)(0x5000U);
L_0175:
    acc = (uint16_t)(0xFFFEU);
    acc = common_rom_e1d4_01e6_fn(mode_arg, flags_arg, acc, acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(6U);
    acc = wca_diag_set_ctrl_bit(acc, acc);
    return acc;
}

/**
 * @brief Post wca adder/fifo test: Execute WCA diagnostic register/FIFO test sequence (commit)
 * @address 8AA1:019E (phys 0x8ABAE, 119 bytes)
 */
uint16_t post_wca_test_wca_path_commit(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8AA1U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    (void)mode_arg;
    (void)flags_arg;

    acc = post_wca_process_entry_init();
    acc = (uint16_t)(0U);
    acc = (uint16_t)(6U);
    acc = wca_diag_set_ctrl_bit(acc, acc);
    acc = post_wca_get_state_flag();
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(0U);
L_01C7:
    acc = (uint16_t)(cur_val);
    if ((int16_t)(acc) >= (int16_t)(state_val)) goto L_01FF;
    acc = (uint16_t)(0x8000U);
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = post_dsy_handle_operation(mem_rd16(0x8AA1U, (uint16_t)(dst_off + 0x21AU)), mem_rd16(0x8AA1U, (uint16_t)(dst_off + 0x21CU)), acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) == (uint8_t)(0x31U)) goto L_01FF;
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_01C7;
L_01FF:
    acc = (uint16_t)(1U);
    acc = (uint16_t)(6U);
    acc = wca_diag_set_ctrl_bit(acc, acc);
    return acc;
}

/**
 * @brief Post wca adder/fifo test: Execute subsystem operation (init)
 * @address 8AA1:0230 (phys 0x8AC40, 124 bytes)
 */
uint16_t post_wca_handle_operation_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8AA1U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    (void)mode_arg;

    state_val = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1002U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0x1004U);
    acc = io_out16(acc, state_val);
    acc = (uint16_t)(5U);
    acc = (uint16_t)(0x1000U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x1000U);
    acc = io_in16_ptr(acc, acc, stack_seg);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xC3U));
    cur_val = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x1000U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0x40U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    if ((uint16_t)(cur_val) == (uint16_t)(0x40U)) goto L_02A6;
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
L_02A6:
    return acc;
}

/**
 * @brief Post wca adder/fifo test: Execute WCA diagnostic register/FIFO test sequence (sync)
 * @address 8AA1:02AC (phys 0x8ACBC, 465 bytes)
 */
uint16_t post_wca_test_wca_path_sync(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8AA1U;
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

    state_val = (uint16_t)(0U);
    tmp_word = (uint16_t)(4U);
    loop_idx = (uint16_t)(0x8000U);
    entry_seg = (uint16_t)(0x8200U);
    entry_off = (uint16_t)(0x8000U);
    work_word = (uint16_t)(0x8000U);
    saved_val = (uint16_t)(0x8200U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x1000U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(0U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    acc = post_wca_process_entry_init();
    acc = (uint16_t)(0x28U);
    acc = common_ipc_post_cmd(acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1002U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0x1004U);
    acc = io_out16(acc, tmp_word);
    acc = (uint16_t)(5U);
    acc = (uint16_t)(0x1000U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(1U);
    acc = wca_diag_load_and_start(acc, acc, acc, stack_seg);
    acc = wca_diag_wait_idle();
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x1000U);
    acc = io_in16_ptr(acc, acc, stack_seg);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x40U));
    if ((uint16_t)(acc) == (uint16_t)(0x40U)) goto L_039C;
    state_val = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0x40U));
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x40U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
L_039C:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(2U);
    acc = (uint16_t)(1U);
    acc = wca_diag_load_and_start(acc, acc, acc, stack_seg);
    acc = wca_diag_wait_idle();
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x1000U);
    acc = io_in16_ptr(acc, acc, stack_seg);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x40U));
    if ((uint16_t)(acc) != (uint16_t)(0x40U)) goto L_03EC;
    if ((uint16_t)(state_val) == (uint16_t)(1U)) goto L_03EC;
    state_val = (uint16_t)(1U);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x40U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x32U));
L_03EC:
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = (uint16_t)(2U);
    acc = (uint16_t)(1U);
    acc = wca_diag_load_and_start(acc, acc, acc, stack_seg);
    acc = wca_diag_wait_idle();
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x1000U);
    acc = io_in16_ptr(acc, acc, stack_seg);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x40U));
    if ((uint16_t)(acc) != (uint16_t)(0x40U)) goto L_043C;
    if ((uint16_t)(state_val) == (uint16_t)(1U)) goto L_043C;
    state_val = (uint16_t)(1U);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x40U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x33U));
L_043C:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1002U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0x28U);
    acc = common_ipc_wait_reply(acc);
    (void)entry_off;
    (void)saved_val;
    return acc;
}

/**
 * @brief Post wca adder/fifo test: Execute WCA diagnostic register/FIFO test sequence (flush)
 * @address 8AA1:047D (phys 0x8AE8D, 469 bytes)
 */
uint16_t post_wca_test_wca_path_flush(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8AA1U;
    uint16_t extra_seg = 0x8AA1U;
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
    (void)mode_arg;

    state_val = (uint16_t)(0U);
    tmp_word = (uint16_t)(3U);
    entry_off = (uint16_t)(0x8200U);
    loop_idx = (uint16_t)(0x8300U);
    saved_val = (uint16_t)(0x8400U);
    entry_seg = (uint16_t)(0x8500U);
    match_flag = (uint16_t)(5U);
    work_word = (uint16_t)(7U);
    active_id = (uint16_t)(0x20U);
    retry_cnt = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x1000U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(0U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    acc = post_wca_process_entry_init();
    acc = (uint16_t)(0x28U);
    acc = common_ipc_post_cmd(acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    res_code = (uint16_t)(0U);
L_0507:
    if ((int16_t)(res_code) < (int16_t)(2U)) goto L_0510;
    goto L_0611;
L_0510:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1002U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0x1004U);
    acc = io_out16(acc, tmp_word);
    dst_off = (uint16_t)(res_code);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(frame_bp));
    data_seg = (uint16_t)(stack_seg);
    acc = (uint16_t)(0x1000U);
    acc = io_out16(acc, mem_rd16(data_seg, (uint16_t)(dst_off - 0x12U)));
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(2U);
    acc = (uint16_t)(1U);
    acc = wca_diag_load_and_start(acc, acc, acc, stack_seg);
    acc = wca_diag_wait_idle();
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x1000U);
    acc = io_in16_ptr(acc, acc, stack_seg);
    cur_val = (uint16_t)((uint16_t)(cur_val) & (uint16_t)(0x20U));
    if ((uint16_t)(cur_val) == (uint16_t)(0U)) goto L_0599;
    state_val = (uint16_t)(1U);
    acc = (uint16_t)(res_code);
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x31U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0U));
    acc = (uint16_t)(cur_val);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
L_0599:
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = (uint16_t)(2U);
    acc = (uint16_t)(1U);
    acc = wca_diag_load_and_start(acc, acc, acc, stack_seg);
    acc = wca_diag_wait_idle();
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x1000U);
    acc = io_in16_ptr(acc, acc, stack_seg);
    cur_val = (uint16_t)((uint16_t)(cur_val) & (uint16_t)(0x20U));
    dst_off = (uint16_t)(res_code);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(frame_bp));
    data_seg = (uint16_t)(stack_seg);
    acc = (uint16_t)(cur_val);
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off - 0x16U)))) goto L_060B;
    if ((uint16_t)(state_val) == (uint16_t)(1U)) goto L_060B;
    state_val = (uint16_t)(1U);
    acc = (uint16_t)(res_code);
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x32U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    src_off = (uint16_t)(res_code);
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(frame_bp));
    extra_seg = (uint16_t)(stack_seg);
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off - 0x16U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x20U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
L_060B:
    res_code = (uint16_t)((uint16_t)(res_code) + 1U);
    goto L_0507;
L_0611:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1002U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0x28U);
    acc = common_ipc_wait_reply(acc);
    (void)loop_idx;
    (void)entry_seg;
    (void)work_word;
    (void)match_flag;
    (void)retry_cnt;
    (void)active_id;
    return acc;
}

/**
 * @brief Post wca adder/fifo test: Execute WCA diagnostic register/FIFO test sequence (clear)
 * @address 8AA1:0652 (phys 0x8B062, 383 bytes)
 */
uint16_t post_wca_test_wca_path_clear(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8AA1U;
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

    state_val = (uint16_t)(0U);
    tmp_word = (uint16_t)(2U);
    entry_off = (uint16_t)(0x8200U);
    loop_idx = (uint16_t)(0x8300U);
    saved_val = (uint16_t)(0x8400U);
    entry_seg = (uint16_t)(0x8500U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x1000U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(3U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(3U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    acc = post_wca_process_entry_init();
    acc = (uint16_t)(0x28U);
    acc = common_ipc_post_cmd(acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1002U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0x1004U);
    acc = io_out16(acc, tmp_word);
    acc = (uint16_t)(5U);
    acc = (uint16_t)(0x1000U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(2U);
    acc = (uint16_t)(1U);
    acc = wca_diag_load_and_start(acc, acc, acc, stack_seg);
    acc = wca_diag_wait_idle();
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x1000U);
    acc = io_in16_ptr(acc, acc, stack_seg);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(3U));
    if ((uint16_t)(acc) == (uint16_t)(1U)) goto L_0740;
    state_val = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(3U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(1U));
L_0740:
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = (uint16_t)(2U);
    acc = (uint16_t)(1U);
    acc = wca_diag_load_and_start(acc, acc, acc, stack_seg);
    acc = wca_diag_wait_idle();
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x1000U);
    acc = io_in16_ptr(acc, acc, stack_seg);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(3U));
    if ((uint16_t)(acc) == (uint16_t)(3U)) goto L_0790;
    if ((uint16_t)(state_val) == (uint16_t)(1U)) goto L_0790;
    state_val = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x32U));
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(3U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
L_0790:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1002U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0x28U);
    acc = common_ipc_wait_reply(acc);
    (void)loop_idx;
    (void)entry_seg;
    return acc;
}

/**
 * @brief Post wca adder/fifo test: Execute WCA diagnostic register/FIFO test sequence (drain)
 * @address 8AA1:07D1 (phys 0x8B1E1, 270 bytes)
 */
uint16_t post_wca_test_wca_path_drain(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8AA1U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    (void)mode_arg;

    state_val = (uint16_t)(1U);
    tmp_word = (uint16_t)(0x8000U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x1000U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0x10U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(0x10U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    acc = post_wca_process_entry_init();
    acc = (uint16_t)(0x28U);
    acc = common_ipc_post_cmd(acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1002U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0x1004U);
    acc = io_out16(acc, state_val);
    acc = (uint16_t)(5U);
    acc = (uint16_t)(0x1000U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(1U);
    acc = wca_diag_load_and_start(acc, acc, acc, stack_seg);
    acc = wca_diag_wait_idle();
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x1000U);
    acc = io_in16_ptr(acc, acc, stack_seg);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x1CU));
    if ((uint16_t)(acc) == (uint16_t)(0x10U)) goto L_089E;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x1CU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
L_089E:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1002U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0x28U);
    acc = common_ipc_wait_reply(acc);
    return acc;
}

/**
 * @brief Post wca adder/fifo test: Execute WCA diagnostic register/FIFO test sequence (read)
 * @address 8AA1:08DF (phys 0x8B2EF, 270 bytes)
 */
uint16_t post_wca_test_wca_path_read(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8AA1U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    (void)mode_arg;

    state_val = (uint16_t)(1U);
    tmp_word = (uint16_t)(0x8000U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x1000U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(0U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    acc = post_wca_process_entry_init();
    acc = (uint16_t)(0x28U);
    acc = common_ipc_post_cmd(acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1002U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0x1004U);
    acc = io_out16(acc, state_val);
    acc = (uint16_t)(4U);
    acc = (uint16_t)(0x1000U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(1U);
    acc = wca_diag_load_and_start(acc, acc, acc, stack_seg);
    acc = wca_diag_wait_idle();
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x1000U);
    acc = io_in16_ptr(acc, acc, stack_seg);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x1CU));
    if ((uint16_t)(acc) != (uint16_t)(0x10U)) goto L_09AC;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x1CU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
L_09AC:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1002U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0x28U);
    acc = common_ipc_wait_reply(acc);
    return acc;
}

/**
 * @brief Post wca adder/fifo test: Execute WCA diagnostic register/FIFO test sequence (write)
 * @address 8AA1:09ED (phys 0x8B3FD, 270 bytes)
 */
uint16_t post_wca_test_wca_path_write(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8AA1U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    (void)mode_arg;

    state_val = (uint16_t)(1U);
    tmp_word = (uint16_t)(0x7FFFU);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x1000U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(4U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(4U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    acc = post_wca_process_entry_init();
    acc = (uint16_t)(0x28U);
    acc = common_ipc_post_cmd(acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1002U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0x1004U);
    acc = io_out16(acc, state_val);
    acc = (uint16_t)(5U);
    acc = (uint16_t)(0x1000U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(1U);
    acc = wca_diag_load_and_start(acc, acc, acc, stack_seg);
    acc = wca_diag_wait_idle();
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x1000U);
    acc = io_in16_ptr(acc, acc, stack_seg);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x1CU));
    if ((uint16_t)(acc) == (uint16_t)(4U)) goto L_0ABA;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x1CU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
L_0ABA:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1002U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0x28U);
    acc = common_ipc_wait_reply(acc);
    return acc;
}

/**
 * @brief Post wca adder/fifo test: Execute WCA diagnostic register/FIFO test sequence (load)
 * @address 8AA1:0AFB (phys 0x8B50B, 270 bytes)
 */
uint16_t post_wca_test_wca_path_load(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8AA1U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    (void)mode_arg;

    state_val = (uint16_t)(1U);
    tmp_word = (uint16_t)(0x7FFFU);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x1000U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(0U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    acc = post_wca_process_entry_init();
    acc = (uint16_t)(0x28U);
    acc = common_ipc_post_cmd(acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1002U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0x1004U);
    acc = io_out16(acc, state_val);
    acc = (uint16_t)(4U);
    acc = (uint16_t)(0x1000U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(1U);
    acc = wca_diag_load_and_start(acc, acc, acc, stack_seg);
    acc = wca_diag_wait_idle();
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x1000U);
    acc = io_in16_ptr(acc, acc, stack_seg);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x1CU));
    if ((uint16_t)(acc) != (uint16_t)(4U)) goto L_0BC8;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x1CU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
L_0BC8:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1002U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0x28U);
    acc = common_ipc_wait_reply(acc);
    return acc;
}

/**
 * @brief Post wca adder/fifo test: Execute WCA diagnostic register/FIFO test sequence (store)
 * @address 8AA1:0C09 (phys 0x8B619, 270 bytes)
 */
uint16_t post_wca_test_wca_path_store(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8AA1U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    (void)mode_arg;

    state_val = (uint16_t)(1U);
    tmp_word = (uint16_t)(0x8001U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x1000U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(8U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(8U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    acc = post_wca_process_entry_init();
    acc = (uint16_t)(0x28U);
    acc = common_ipc_post_cmd(acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1002U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0x1004U);
    acc = io_out16(acc, state_val);
    acc = (uint16_t)(5U);
    acc = (uint16_t)(0x1000U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(1U);
    acc = wca_diag_load_and_start(acc, acc, acc, stack_seg);
    acc = wca_diag_wait_idle();
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x1000U);
    acc = io_in16_ptr(acc, acc, stack_seg);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x1CU));
    if ((uint16_t)(acc) == (uint16_t)(8U)) goto L_0CD6;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x1CU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
L_0CD6:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1002U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0x28U);
    acc = common_ipc_wait_reply(acc);
    return acc;
}

/**
 * @brief Post wca adder/fifo test: Execute WCA diagnostic register/FIFO test sequence (fetch)
 * @address 8AA1:0D17 (phys 0x8B727, 270 bytes)
 */
uint16_t post_wca_test_wca_path_fetch(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8AA1U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    (void)mode_arg;

    state_val = (uint16_t)(1U);
    tmp_word = (uint16_t)(0x8001U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x1000U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(0U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    acc = post_wca_process_entry_init();
    acc = (uint16_t)(0x28U);
    acc = common_ipc_post_cmd(acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1002U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0x1004U);
    acc = io_out16(acc, state_val);
    acc = (uint16_t)(4U);
    acc = (uint16_t)(0x1000U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(1U);
    acc = wca_diag_load_and_start(acc, acc, acc, stack_seg);
    acc = wca_diag_wait_idle();
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x1000U);
    acc = io_in16_ptr(acc, acc, stack_seg);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x1CU));
    if ((uint16_t)(acc) != (uint16_t)(8U)) goto L_0DE4;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x1CU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
L_0DE4:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1002U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0x28U);
    acc = common_ipc_wait_reply(acc);
    return acc;
}

/**
 * @brief Post wca adder/fifo test: Execute WCA diagnostic register/FIFO test sequence (emit)
 * @address 8AA1:0E25 (phys 0x8B835, 309 bytes)
 */
uint16_t post_wca_test_wca_path_emit(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8AA1U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    (void)mode_arg;

    tmp_word = (uint16_t)(0U);
    loop_idx = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x1000U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(0U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    acc = post_wca_process_entry_init();
    acc = (uint16_t)(0x28U);
    acc = common_ipc_post_cmd(acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    state_val = (uint16_t)(0U);
L_0E87:
    if ((int16_t)(state_val) < (int16_t)(0xFU)) goto L_0E90;
    goto L_0F19;
L_0E90:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1002U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0x1004U);
    acc = io_out16(acc, loop_idx);
    acc = (uint16_t)(5U);
    acc = (uint16_t)(0x1000U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0x8AA1U, 0xD2AU)));
    hi_word = (uint16_t)(mem_rd16(0x8AA1U, 0xD2CU));
    acc = (uint16_t)(1U);
    acc = wca_diag_load_and_start(acc, acc, acc, hi_word);
    acc = wca_diag_wait_idle();
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x1000U);
    acc = io_in16_ptr(acc, acc, stack_seg);
    if (((cur_val) & (0x1CU)) == 0U) goto L_0F13;
    if ((uint16_t)(tmp_word) == (uint16_t)(1U)) goto L_0F13;
    tmp_word = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x1CU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
L_0F13:
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
    goto L_0E87;
L_0F19:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1002U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0x28U);
    acc = common_ipc_wait_reply(acc);
    return acc;
}

/**
 * @brief Post wca adder/fifo test: Execute WCA diagnostic register/FIFO test sequence (send)
 * @address 8AA1:0F60 (phys 0x8B970, 348 bytes)
 */
uint16_t post_wca_test_wca_path_send(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8AA1U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    (void)mode_arg;

    state_val = (uint16_t)(0U);
    tmp_word = (uint16_t)(2U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x1000U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0x5E00U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(0x5E00U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    acc = post_wca_process_entry_init();
    acc = (uint16_t)(0x28U);
    acc = common_ipc_post_cmd(acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    src_off = (uint16_t)(0U);
L_0FBF:
    if ((int16_t)(src_off) < (int16_t)(0xCU)) goto L_0FC7;
    goto L_107B;
L_0FC7:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1002U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0x1004U);
    acc = io_out16(acc, tmp_word);
    acc = (uint16_t)(5U);
    acc = (uint16_t)(0x1000U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(src_off);
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x558U));
    hi_word = (uint16_t)(0x8AA1U);
    acc = (uint16_t)(1U);
    acc = wca_diag_load_and_start(acc, acc, acc, hi_word);
    acc = wca_diag_wait_idle();
    acc = (uint16_t)(src_off);
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x570U));
    hi_word = (uint16_t)(0x8AA1U);
    acc = (uint16_t)(1U);
    acc = wca_diag_load_and_start(acc, acc, acc, hi_word);
    acc = wca_diag_wait_idle();
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x1000U);
    acc = io_in16_ptr(acc, acc, stack_seg);
    dst_off = (uint16_t)(src_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFF00U));
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(0x8AA1U, (uint16_t)(dst_off + 0x588U)))) goto L_1077;
    if ((uint16_t)(state_val) == (uint16_t)(1U)) goto L_1077;
    state_val = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
    base = (uint16_t)(src_off);
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0x8AA1U, (uint16_t)(base + 0x588U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFF00U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
L_1077:
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_0FBF;
L_107B:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1002U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0x28U);
    acc = common_ipc_wait_reply(acc);
    return acc;
}

/**
 * @brief Post wca adder/fifo test: Execute WCA diagnostic register/FIFO test sequence (recv)
 * @address 8AA1:10BC (phys 0x8BACC, 321 bytes)
 */
uint16_t post_wca_test_wca_path_recv(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8AA1U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    (void)mode_arg;

    state_val = (uint16_t)(0U);
    tmp_word = (uint16_t)(0x10U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x1000U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    acc = (uint16_t)(mem_rd16(0x8AA1U, 0x5DEU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(0x8AA1U, 0x5DEU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    acc = post_wca_process_entry_init();
    acc = (uint16_t)(0x28U);
    acc = common_ipc_post_cmd(acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1002U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0x1004U);
    acc = io_out16(acc, tmp_word);
    acc = (uint16_t)(5U);
    acc = (uint16_t)(0x1000U);
    acc = io_out16(acc, acc);
    src_off = (uint16_t)(0U);
L_114F:
    if ((int16_t)(src_off) >= (int16_t)(0x10U)) goto L_11BC;
    acc = (uint16_t)(src_off);
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x5A0U));
    hi_word = (uint16_t)(0x8AA1U);
    acc = (uint16_t)(1U);
    acc = wca_diag_load_and_start(acc, acc, acc, hi_word);
    acc = wca_diag_wait_idle();
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x1000U);
    acc = io_in16_ptr(acc, acc, stack_seg);
    dst_off = (uint16_t)(src_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFF00U));
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(0x8AA1U, (uint16_t)(dst_off + 0x5C0U)))) goto L_11B9;
    if ((uint16_t)(state_val) == (uint16_t)(1U)) goto L_11B9;
    state_val = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
    base = (uint16_t)(src_off);
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0x8AA1U, (uint16_t)(base + 0x5C0U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFF00U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
L_11B9:
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_114F;
L_11BC:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1002U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0x28U);
    acc = common_ipc_wait_reply(acc);
    return acc;
}

/**
 * @brief Post wca adder/fifo test: Execute WCA diagnostic register/FIFO test sequence (parse)
 * @address 8AA1:11FD (phys 0x8BC0D, 336 bytes)
 */
uint16_t post_wca_test_wca_path_parse(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8AA1U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    (void)mode_arg;

    state_val = (uint16_t)(0U);
    tmp_word = (uint16_t)(0xEU);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x1000U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    acc = (uint16_t)(mem_rd16(0x8AA1U, 0x616U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(0x8AA1U, 0x616U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    acc = post_wca_process_entry_init();
    acc = (uint16_t)(0x28U);
    acc = common_ipc_post_cmd(acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1002U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0x1004U);
    acc = io_out16(acc, tmp_word);
    acc = (uint16_t)(5U);
    acc = (uint16_t)(0x1000U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1008U);
    acc = io_out16(acc, acc);
    src_off = (uint16_t)(0U);
L_129F:
    if ((int16_t)(src_off) >= (int16_t)(0xEU)) goto L_130C;
    acc = (uint16_t)(src_off);
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x5E0U));
    hi_word = (uint16_t)(0x8AA1U);
    acc = (uint16_t)(1U);
    acc = wca_diag_load_and_start(acc, acc, acc, hi_word);
    acc = wca_diag_wait_idle();
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x1000U);
    acc = io_in16_ptr(acc, acc, stack_seg);
    dst_off = (uint16_t)(src_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFF00U));
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(0x8AA1U, (uint16_t)(dst_off + 0x5FCU)))) goto L_1309;
    if ((uint16_t)(state_val) == (uint16_t)(1U)) goto L_1309;
    state_val = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
    base = (uint16_t)(src_off);
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0x8AA1U, (uint16_t)(base + 0x5FCU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFF00U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
L_1309:
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_129F;
L_130C:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1002U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0x28U);
    acc = common_ipc_wait_reply(acc);
    return acc;
}

/**
 * @brief Post wca adder/fifo test: Execute WCA diagnostic register/FIFO test sequence (scan)
 * @address 8AA1:134D (phys 0x8BD5D, 363 bytes)
 */
uint16_t post_wca_test_wca_path_scan(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8AA1U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    (void)mode_arg;

    state_val = (uint16_t)(0U);
    tmp_word = (uint16_t)(2U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x1000U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0x5E00U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(0x5E00U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    acc = post_wca_process_entry_init();
    acc = (uint16_t)(0x28U);
    acc = common_ipc_post_cmd(acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    src_off = (uint16_t)(0U);
L_13AC:
    if ((int16_t)(src_off) < (int16_t)(0xCU)) goto L_13B4;
    goto L_1477;
L_13B4:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1002U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0x1004U);
    acc = io_out16(acc, tmp_word);
    acc = (uint16_t)(5U);
    acc = (uint16_t)(0x1000U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1008U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(src_off);
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x618U));
    hi_word = (uint16_t)(0x8AA1U);
    acc = (uint16_t)(1U);
    acc = wca_diag_load_and_start(acc, acc, acc, hi_word);
    acc = wca_diag_wait_idle();
    acc = (uint16_t)(src_off);
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x630U));
    hi_word = (uint16_t)(0x8AA1U);
    acc = (uint16_t)(1U);
    acc = wca_diag_load_and_start(acc, acc, acc, hi_word);
    acc = wca_diag_wait_idle();
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x1000U);
    acc = io_in16_ptr(acc, acc, stack_seg);
    dst_off = (uint16_t)(src_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFF00U));
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(0x8AA1U, (uint16_t)(dst_off + 0x648U)))) goto L_1473;
    if ((uint16_t)(state_val) == (uint16_t)(1U)) goto L_1473;
    state_val = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
    base = (uint16_t)(src_off);
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0x8AA1U, (uint16_t)(base + 0x648U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFF00U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
L_1473:
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_13AC;
L_1477:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1002U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0x28U);
    acc = common_ipc_wait_reply(acc);
    return acc;
}

/**
 * @brief Post wca adder/fifo test: Execute WCA diagnostic register/FIFO test sequence (decode)
 * @address 8AA1:15C0 (phys 0x8BFD0, 373 bytes)
 */
uint16_t post_wca_test_wca_path_decode(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8AA1U;
    uint16_t extra_seg = 0x8AA1U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    (void)mode_arg;

    tmp_word = (uint16_t)(0U);
    loop_idx = (uint16_t)(1U);
    entry_off = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x1002U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    src_off = (uint16_t)(mem_rd16(0x8AA1U, 0x558U));
    extra_seg = mem_rd16(0x8AA1U, (uint16_t)(0x558U + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x1EU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x1EU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    acc = post_wca_process_entry_init();
    acc = (uint16_t)(0x28U);
    acc = common_ipc_post_cmd(acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    state_val = (uint16_t)(0U);
L_1630:
    if ((int16_t)(state_val) < (int16_t)(0x10U)) goto L_1639;
    goto L_16F4;
L_1639:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1002U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0x1004U);
    acc = io_out16(acc, loop_idx);
    acc = (uint16_t)(4U);
    acc = (uint16_t)(0x1000U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(1U);
    acc = wca_diag_load_and_start(acc, acc, acc, stack_seg);
    acc = wca_diag_wait_idle();
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x8AA1U, 0x558U)));
    data_seg = (uint16_t)(mem_rd16(0x8AA1U, 0x55AU));
    acc = (uint16_t)(0x1006U);
    acc = io_out16(acc, mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x1002U);
    acc = io_in16_ptr(acc, acc, stack_seg);
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x8AA1U, 0x558U)));
    data_seg = (uint16_t)(mem_rd16(0x8AA1U, 0x55AU));
    acc = (uint16_t)(cur_val);
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(data_seg, dst_off))) goto L_16EE;
    if ((uint16_t)(tmp_word) == (uint16_t)(1U)) goto L_16EE;
    tmp_word = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
    src_off = (uint16_t)(state_val);
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(mem_rd16(0x8AA1U, 0x558U)));
    extra_seg = (uint16_t)(mem_rd16(0x8AA1U, 0x55AU));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    acc = (uint16_t)(cur_val);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
L_16EE:
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
    goto L_1630;
L_16F4:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1002U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0x28U);
    acc = common_ipc_wait_reply(acc);
    return acc;
}

/**
 * @brief Post wca adder/fifo test: Execute WCA diagnostic register/FIFO test sequence (encode)
 * @address 8AA1:1735 (phys 0x8C145, 428 bytes)
 */
uint16_t post_wca_test_wca_path_encode(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8AA1U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    (void)mode_arg;

    state_val = (uint16_t)(0U);
    tmp_word = (uint16_t)(1U);
    loop_idx = (uint16_t)(0U);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0xBU), (uint8_t)(0x31U));
    SET_LO(entry_seg, 0x32U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x1002U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    acc = (uint16_t)(mem_rd16(0x8AA1U, 0x57EU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(0x8AA1U, 0x57EU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    acc = post_wca_process_entry_init();
    acc = (uint16_t)(0x28U);
    acc = common_ipc_post_cmd(acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    entry_off = (uint16_t)(0U);
L_17AA:
    if ((int16_t)(entry_off) < (int16_t)(0x12U)) goto L_17B3;
    goto L_18A0;
L_17B3:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1002U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0x1004U);
    acc = io_out16(acc, tmp_word);
    acc = (uint16_t)(0x1006U);
    acc = io_out16(acc, loop_idx);
    acc = (uint16_t)(5U);
    acc = (uint16_t)(0x1000U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(entry_off);
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x55CU));
    hi_word = (uint16_t)(0x8AA1U);
    acc = (uint16_t)(1U);
    acc = wca_diag_load_and_start(acc, acc, acc, hi_word);
    acc = wca_diag_wait_idle();
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x1002U);
    acc = io_in16_ptr(acc, acc, stack_seg);
    dst_off = (uint16_t)(entry_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(cur_val);
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(0x8AA1U, (uint16_t)(dst_off + 0x55CU)))) goto L_1854;
    if ((uint16_t)(state_val) == (uint16_t)(1U)) goto L_1854;
    state_val = (uint16_t)(1U);
    src_off = (uint16_t)(entry_off);
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(0x8AA1U, (uint16_t)(src_off + 0x55CU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    acc = (uint16_t)(cur_val);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    SET_LO(acc, mem_rd8(stack_seg, (uint16_t)(frame_bp - 0xBU)));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
L_1854:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x1002U);
    acc = io_in16_ptr(acc, acc, stack_seg);
    dst_off = (uint16_t)(entry_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(cur_val);
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(0x8AA1U, (uint16_t)(dst_off + 0x55CU)))) goto L_189A;
    if ((uint16_t)(state_val) == (uint16_t)(1U)) goto L_189A;
    state_val = (uint16_t)(1U);
    src_off = (uint16_t)(entry_off);
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(0x8AA1U, (uint16_t)(src_off + 0x55CU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    acc = (uint16_t)(cur_val);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    SET_LO(acc, LO_BYTE(entry_seg));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
L_189A:
    entry_off = (uint16_t)((uint16_t)(entry_off) + 1U);
    goto L_17AA;
L_18A0:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1002U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0x28U);
    acc = common_ipc_wait_reply(acc);
    return acc;
}

/**
 * @brief Post wca adder/fifo test: Execute WCA diagnostic register/FIFO test sequence (pack)
 * @address 8AA1:18E1 (phys 0x8C2F1, 283 bytes)
 */
uint16_t post_wca_test_wca_path_pack(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8AA1U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    (void)mode_arg;

    state_val = (uint16_t)(1U);
    tmp_word = (uint16_t)(2U);
    loop_idx = (uint16_t)(0x7FFFU);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x1002U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0x7FFFU));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(0x7FFFU));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    acc = post_wca_process_entry_init();
    acc = (uint16_t)(0x28U);
    acc = common_ipc_post_cmd(acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1002U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0x1004U);
    acc = io_out16(acc, state_val);
    acc = (uint16_t)(0x1006U);
    acc = io_out16(acc, tmp_word);
    acc = (uint16_t)(4U);
    acc = (uint16_t)(0x1000U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(1U);
    acc = wca_diag_load_and_start(acc, acc, acc, stack_seg);
    acc = wca_diag_wait_idle();
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x1002U);
    acc = io_in16_ptr(acc, acc, stack_seg);
    if ((uint16_t)(cur_val) == (uint16_t)(0x7FFFU)) goto L_19BB;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(cur_val);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
L_19BB:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1002U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0x28U);
    acc = common_ipc_wait_reply(acc);
    return acc;
}

/**
 * @brief Post wca adder/fifo test: Execute WCA diagnostic register/FIFO test sequence (unpack)
 * @address 8AA1:19FC (phys 0x8C40C, 283 bytes)
 */
uint16_t post_wca_test_wca_path_unpack(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8AA1U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    (void)mode_arg;

    state_val = (uint16_t)(1U);
    tmp_word = (uint16_t)(0xFFFCU);
    loop_idx = (uint16_t)(0x8002U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0x1002U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0x8001U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(0x8001U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    acc = post_wca_process_entry_init();
    acc = (uint16_t)(0x28U);
    acc = common_ipc_post_cmd(acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1002U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0x1004U);
    acc = io_out16(acc, state_val);
    acc = (uint16_t)(0x1006U);
    acc = io_out16(acc, tmp_word);
    acc = (uint16_t)(4U);
    acc = (uint16_t)(0x1000U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(1U);
    acc = wca_diag_load_and_start(acc, acc, acc, stack_seg);
    acc = wca_diag_wait_idle();
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x1002U);
    acc = io_in16_ptr(acc, acc, stack_seg);
    if ((uint16_t)(cur_val) == (uint16_t)(0x8001U)) goto L_1AD6;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(cur_val);
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
L_1AD6:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1002U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = common_rom_e206_0000_fn(acc, acc, acc);
    acc = (uint16_t)(0x28U);
    acc = common_ipc_wait_reply(acc);
    return acc;
}

/**
 * @brief Post wca handshake/dma test: Execute WCA diagnostic register/FIFO test sequence
 * @address 8C55:00D0 (phys 0x8C620, 902 bytes)
 */
uint16_t post_wca_dma_test_wca_path(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8C55U;
    uint16_t extra_seg = 0x8C55U;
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

    active_id = (uint16_t)(0U);
    res_code = (uint16_t)(0U);
    acc = post_wca_dma_process_entry_init();
    acc = common_rom_f1d1_0e1d_fn(mode_arg, flags_arg);
    acc = common_rom_f1d1_0e2d_fn(acc);
    acc = post_dsy_handle_operation(acc, hi_word, 0U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) == (uint8_t)(0x30U)) goto L_010D;
    goto L_044A;
L_010D:
    dst_off = (uint16_t)(mem_rd16(0x8C55U, 0x506U));
    data_seg = mem_rd16(0x8C55U, (uint16_t)(0x506U + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x59U)) goto L_011A;
    goto L_02BA;
L_011A:
    acc = common_rom_f1d1_0e40_fn();
    match_flag = (uint16_t)(acc);
    work_word = (uint16_t)(hi_word);
    acc = common_rom_f1d1_0e53_fn();
    saved_val = (uint16_t)(acc);
    entry_seg = (uint16_t)(hi_word);
    retry_cnt = (uint16_t)(0U);
L_0135:
    if ((int16_t)(retry_cnt) >= (int16_t)(0x20U)) goto L_0175;
    acc = (uint16_t)(retry_cnt);
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(saved_val));
    hi_word = (uint16_t)(entry_seg);
    byte_val = (uint16_t)(acc);
    field_seg = (uint16_t)(hi_word);
    src_off = (uint16_t)(retry_cnt);
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(match_flag));
    extra_seg = (uint16_t)(work_word);
    dst_off = (uint16_t)(retry_cnt);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x8C55U, 0x50AU)));
    data_seg = (uint16_t)(mem_rd16(0x8C55U, 0x50CU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    mem_wr16(extra_seg, src_off, (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x60U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x60U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    retry_cnt = (uint16_t)((uint16_t)(retry_cnt) + 1U);
    goto L_0135;
L_0175:
    acc = common_rom_f1d1_00dd_fn();
    acc = post_wca_dma_process_entry_reset();
    field_off = (uint16_t)(acc);
    acc = (uint16_t)(saved_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x3EU));
    acc = common_rom_e061_0000_fn(acc, entry_seg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(0x8C55U, 0x50AU));
    data_seg = mem_rd16(0x8C55U, (uint16_t)(0x50AU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x3EU)));
    acc = (uint16_t)(~(uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x50U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x50U) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    entry_off = (uint16_t)(0U);
L_01BB:
    if ((int16_t)(entry_off) < (int16_t)(0x20U)) goto L_01C4;
    goto L_02B2;
L_01C4:
    acc = (uint16_t)(1U);
    acc = (uint16_t)(3U);
    acc = wca_diag_run_transfer(acc, acc, field_off, entry_off);
    acc = wca_diag_poll_irq_bit4();
    active_id = (uint16_t)(acc);
    if ((uint16_t)(active_id) != (uint16_t)(1U)) goto L_0261;
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x50U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x50U) + 2U));
    dst_off = (uint16_t)(entry_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x8C55U, 0x50AU)));
    data_seg = (uint16_t)(mem_rd16(0x8C55U, 0x50CU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)(~(uint16_t)(acc));
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(extra_seg, src_off))) goto L_0206;
    goto L_02A8;
L_0206:
    if ((uint16_t)(res_code) == (uint16_t)(0U)) goto L_020F;
    goto L_02A8;
L_020F:
    res_code = (uint16_t)(1U);
    acc = common_rom_e061_0000_fn(src_off, entry_seg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(entry_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x8C55U, 0x50AU)));
    data_seg = (uint16_t)(mem_rd16(0x8C55U, 0x50CU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)(~(uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x50U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x50U) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
    dst_off = (uint16_t)(entry_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(match_flag));
    data_seg = (uint16_t)(work_word);
    mem_wr16(data_seg, dst_off, (uint16_t)(0xDEADU));
    goto L_02A8;
L_0261:
    if ((uint16_t)(res_code) != (uint16_t)(0U)) goto L_02A8;
    res_code = (uint16_t)(1U);
    acc = common_rom_e061_0000_fn(saved_val, entry_seg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(entry_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x8C55U, 0x50AU)));
    data_seg = (uint16_t)(mem_rd16(0x8C55U, 0x50CU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)(~(uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x50U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x50U) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x32U));
L_02A8:
    entry_off = (uint16_t)((uint16_t)(entry_off) + 1U);
    saved_val = (uint16_t)((uint16_t)(saved_val) + (uint16_t)(2U));
    goto L_01BB;
L_02B2:
    acc = post_wca_dma_process_entry_init();
    goto L_0450;
L_02BA:
    acc = (uint16_t)(0xF9U);
    acc = (uint16_t)(0x902U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xFCU);
    acc = (uint16_t)(0x202U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xFCU);
    acc = (uint16_t)(0x402U);
    acc = io_out8(acc, acc);
    SET_LO(cur_val, 0x16U);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x41U), (uint8_t)(7U));
    entry_off = (uint16_t)(0U);
L_02F7:
    if ((int16_t)(entry_off) >= (int16_t)(0x20U)) goto L_0324;
    acc = (uint16_t)(entry_off);
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    count = (uint16_t)(acc);
    dst_off = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(stack_seg);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(count));
    src_off = (uint16_t)(entry_off);
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(mem_rd16(0x8C55U, 0x50AU)));
    extra_seg = (uint16_t)(mem_rd16(0x8C55U, 0x50CU));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off - 0x40U), (uint16_t)(acc));
    entry_off = (uint16_t)((uint16_t)(entry_off) + 1U);
    goto L_02F7;
L_0324:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x46U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(3U);
    acc = common_rom_e082_0000_fn(acc, acc, stack_seg, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(3U);
    acc = common_diag_report_status(acc, acc, mem_rd16(0x8C55U, 0x50EU), mem_rd16(0x8C55U, 0x510U));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x44U));
    acc = common_rom_e061_0000_fn(acc, hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(hi_word));
    src_off = (uint16_t)(mem_rd16(0x8C55U, 0x50AU));
    extra_seg = mem_rd16(0x8C55U, (uint16_t)(0x50AU + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    entry_off = (uint16_t)(0U);
L_0387:
    if ((int16_t)(entry_off) < (int16_t)(0x20U)) goto L_0390;
    goto L_041A;
L_0390:
    src_off = (uint16_t)(entry_off);
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(loop_idx));
    extra_seg = (uint16_t)(tmp_word);
    dst_off = (uint16_t)(entry_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x8C55U, 0x50AU)));
    data_seg = (uint16_t)(mem_rd16(0x8C55U, 0x50CU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)(~(uint16_t)(acc));
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x6U)))) goto L_0414;
    if ((uint16_t)(res_code) != (uint16_t)(0U)) goto L_0414;
    res_code = (uint16_t)(1U);
    acc = (uint16_t)(entry_off);
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(loop_idx));
    hi_word = (uint16_t)(tmp_word);
    base = (uint16_t)(acc);
    count = (uint16_t)(hi_word);
    acc = (uint16_t)(base);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(6U));
    acc = common_rom_e061_0000_fn(acc, count);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(entry_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x8C55U, 0x50AU)));
    data_seg = (uint16_t)(mem_rd16(0x8C55U, 0x50CU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)(~(uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    src_off = (uint16_t)(entry_off);
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(loop_idx));
    extra_seg = (uint16_t)(tmp_word);
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x6U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x33U));
L_0414:
    entry_off = (uint16_t)((uint16_t)(entry_off) + 1U);
    goto L_0387;
L_041A:
    acc = common_ui_draw_field(loop_idx, tmp_word);
    acc = (uint16_t)(0xFFU);
    acc = (uint16_t)(0x902U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xFFU);
    acc = (uint16_t)(0x202U);
    acc = io_out8(acc, acc);
    goto L_0450;
L_044A:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x35U));
L_0450:
    (void)field_seg;
    (void)byte_val;
    return acc;
}

/**
 * @brief Post wca handshake/dma test: Execute extended subsystem routine
 * @address 8C55:0456 (phys 0x8C9A6, 384 bytes)
 */
uint16_t post_wca_dma_exec_routine(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8C55U;
    uint16_t extra_seg = 0x8C55U;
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
    acc = (uint16_t)(3U);
    acc = dfw_process_entry_init(acc, acc, stack_seg);
    if ((uint8_t)(LO_BYTE(entry_off)) != (uint8_t)(0x4EU)) goto L_049B;
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = common_rom_e061_0000_fn(acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(hi_word));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(0x59U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(0x4EU));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x3FU));
    goto L_05D0;
L_049B:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(1U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(1U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x30U));
    acc = (uint16_t)(0xF9U);
    acc = (uint16_t)(0x902U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xFCU);
    acc = (uint16_t)(0x202U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xFCU);
    acc = (uint16_t)(0x402U);
    acc = io_out8(acc, acc);
    SET_LO(cur_val, 0xFDU);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x1U), (uint8_t)(6U));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(6U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(3U);
    acc = common_rom_e082_0000_fn(acc, acc, stack_seg, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(3U);
    acc = common_diag_report_status(acc, acc, mem_rd16(0x8C55U, 0x512U), mem_rd16(0x8C55U, 0x514U));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x6U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    acc = common_ui_draw_field(src_off, hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x9U)));
    if ((uint16_t)(acc) == (uint16_t)(1U)) goto L_054B;
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
    goto L_05B0;
L_054B:
    mmu_pulse_strobe();
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x1U), (uint8_t)(7U));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(6U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(3U);
    acc = common_rom_e082_0000_fn(acc, acc, stack_seg, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(3U);
    acc = common_diag_report_status(acc, acc, mem_rd16(0x8C55U, 0x516U), mem_rd16(0x8C55U, 0x518U));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x6U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    acc = common_ui_draw_field(src_off, hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x9U)));
    if ((uint16_t)(acc) == (uint16_t)(1U)) goto L_05B0;
    mem_wr8(data_seg, dst_off, (uint8_t)(0x32U));
L_05B0:
    acc = (uint16_t)(0xFFU);
    acc = (uint16_t)(0x902U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xFFU);
    acc = (uint16_t)(0x202U);
    acc = io_out8(acc, acc);
L_05D0:
    (void)tmp_word;
    (void)loop_idx;
    return acc;
}

/**
 * @brief Post wca handshake/dma test: Execute WCA diagnostic register/FIFO test sequence (init)
 * @address 8C55:0680 (phys 0x8CBD0, 893 bytes)
 */
uint16_t post_wca_dma_test_wca_path_init(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8C55U;
    uint16_t extra_seg = 0x8C55U;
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
    res_code = (uint16_t)(0U);
    acc = post_wca_dma_process_entry_init();
    acc = post_wca_dma_process_entry();
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1002U);
    acc = io_out16(acc, acc);
    acc = common_rom_f1d1_0e1d_fn(mode_arg, flags_arg);
    acc = common_rom_f1d1_0e2d_fn(acc);
    acc = post_dsy_handle_operation(acc, hi_word, 0U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) == (uint8_t)(0x30U)) goto L_06D1;
    goto L_09F1;
L_06D1:
    dst_off = (uint16_t)(mem_rd16(0x8C55U, 0x37EU));
    data_seg = mem_rd16(0x8C55U, (uint16_t)(0x37EU + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x59U)) goto L_06DE;
    goto L_086D;
L_06DE:
    acc = common_rom_f1d1_0e40_fn();
    saved_val = (uint16_t)(acc);
    entry_seg = (uint16_t)(hi_word);
    match_flag = (uint16_t)(acc);
    work_word = (uint16_t)(hi_word);
    acc = post_wca_dma_process_entry_reset();
    field_off = (uint16_t)(acc);
    retry_cnt = (uint16_t)(0U);
L_06FC:
    if ((int16_t)(retry_cnt) >= (int16_t)(0x20U)) goto L_0722;
    src_off = (uint16_t)(retry_cnt);
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(mem_rd16(0x8C55U, 0x382U)));
    extra_seg = (uint16_t)(mem_rd16(0x8C55U, 0x384U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x54U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x54U) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    match_flag = (uint16_t)((uint16_t)(match_flag) + (uint16_t)(2U));
    retry_cnt = (uint16_t)((uint16_t)(retry_cnt) + 1U);
    goto L_06FC;
L_0722:
    acc = (uint16_t)(saved_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x3EU));
    acc = common_rom_e061_0000_fn(acc, entry_seg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(0x8C55U, 0x382U));
    data_seg = mem_rd16(0x8C55U, (uint16_t)(0x382U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x3EU)));
    acc = (uint16_t)(~(uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x50U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x50U) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    entry_off = (uint16_t)(0U);
L_075B:
    if ((int16_t)(entry_off) < (int16_t)(0x20U)) goto L_0764;
    goto L_0856;
L_0764:
    acc = (uint16_t)(1U);
    acc = (uint16_t)(2U);
    acc = wca_diag_run_transfer(acc, acc, field_off, entry_off);
    acc = (uint16_t)(1U);
    acc = wca_diag_handshake_transfer(acc, field_off, entry_off);
    active_id = (uint16_t)(acc);
    if ((uint16_t)(active_id) != (uint16_t)(1U)) goto L_0805;
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x50U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x50U) + 2U));
    dst_off = (uint16_t)(entry_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x8C55U, 0x382U)));
    data_seg = (uint16_t)(mem_rd16(0x8C55U, 0x384U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)(~(uint16_t)(acc));
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(extra_seg, src_off))) goto L_07B3;
    goto L_084C;
L_07B3:
    if ((uint16_t)(res_code) == (uint16_t)(0U)) goto L_07BC;
    goto L_084C;
L_07BC:
    res_code = (uint16_t)(1U);
    acc = common_rom_e061_0000_fn(src_off, entry_seg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(entry_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x8C55U, 0x382U)));
    data_seg = (uint16_t)(mem_rd16(0x8C55U, 0x384U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)(~(uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x50U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x50U) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x31U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x50U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x50U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0xDEADU));
    goto L_084C;
L_0805:
    if ((uint16_t)(res_code) != (uint16_t)(0U)) goto L_084C;
    res_code = (uint16_t)(1U);
    acc = common_rom_e061_0000_fn(saved_val, entry_seg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(entry_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x8C55U, 0x382U)));
    data_seg = (uint16_t)(mem_rd16(0x8C55U, 0x384U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)(~(uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x50U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x50U) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x32U));
L_084C:
    entry_off = (uint16_t)((uint16_t)(entry_off) + 1U);
    saved_val = (uint16_t)((uint16_t)(saved_val) + (uint16_t)(2U));
    goto L_075B;
L_0856:
    acc = post_wca_dma_process_entry_init();
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1002U);
    acc = io_out16(acc, acc);
L_0867:
    goto L_09F7;
L_086D:
    acc = (uint16_t)(0xF9U);
    acc = (uint16_t)(0x902U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xFAU);
    acc = (uint16_t)(0x202U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xFCU);
    acc = (uint16_t)(0x402U);
    acc = io_out8(acc, acc);
    SET_LO(cur_val, 0x16U);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x41U), (uint8_t)(7U));
    entry_off = (uint16_t)(0U);
L_08AA:
    if ((int16_t)(entry_off) >= (int16_t)(0x20U)) goto L_08D7;
    acc = (uint16_t)(entry_off);
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    count = (uint16_t)(acc);
    dst_off = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(stack_seg);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(count));
    src_off = (uint16_t)(entry_off);
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(mem_rd16(0x8C55U, 0x382U)));
    extra_seg = (uint16_t)(mem_rd16(0x8C55U, 0x384U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off - 0x40U), (uint16_t)(acc));
    entry_off = (uint16_t)((uint16_t)(entry_off) + 1U);
    goto L_08AA;
L_08D7:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x46U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(2U);
    acc = common_rom_e082_0000_fn(acc, acc, stack_seg, acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(2U);
    acc = common_rom_e091_0000_fn(acc, acc);
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x44U));
    acc = common_rom_e061_0000_fn(acc, hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(hi_word));
    src_off = (uint16_t)(mem_rd16(0x8C55U, 0x382U));
    extra_seg = mem_rd16(0x8C55U, (uint16_t)(0x382U + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    entry_off = (uint16_t)(0U);
L_0930:
    if ((int16_t)(entry_off) < (int16_t)(0x20U)) goto L_0939;
    goto L_09C3;
L_0939:
    src_off = (uint16_t)(entry_off);
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(loop_idx));
    extra_seg = (uint16_t)(tmp_word);
    dst_off = (uint16_t)(entry_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x8C55U, 0x382U)));
    data_seg = (uint16_t)(mem_rd16(0x8C55U, 0x384U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)(~(uint16_t)(acc));
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x6U)))) goto L_09BD;
    if ((uint16_t)(res_code) != (uint16_t)(0U)) goto L_09BD;
    res_code = (uint16_t)(1U);
    acc = (uint16_t)(entry_off);
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(loop_idx));
    hi_word = (uint16_t)(tmp_word);
    base = (uint16_t)(acc);
    count = (uint16_t)(hi_word);
    acc = (uint16_t)(base);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(6U));
    acc = common_rom_e061_0000_fn(acc, count);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x3U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(entry_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0x8C55U, 0x382U)));
    data_seg = (uint16_t)(mem_rd16(0x8C55U, 0x384U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)(~(uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x5U), (uint16_t)(acc));
    src_off = (uint16_t)(entry_off);
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(loop_idx));
    extra_seg = (uint16_t)(tmp_word);
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x6U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x9U), (uint16_t)(acc));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x33U));
L_09BD:
    entry_off = (uint16_t)((uint16_t)(entry_off) + 1U);
    goto L_0930;
L_09C3:
    acc = common_ui_draw_field(loop_idx, tmp_word);
    acc = (uint16_t)(0xFFU);
    acc = (uint16_t)(0x902U);
    acc = io_out8(acc, acc);
    acc = (uint16_t)(0xFFU);
    acc = (uint16_t)(0x202U);
    acc = io_out8(acc, acc);
    goto L_0867;
L_09F1:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x35U));
L_09F7:
    (void)work_word;
    return acc;
}

/**
 * @brief Post wca handshake/dma test: Process subsystem entry/record
 * @address 8CF6:00B2 (phys 0x8D012, 70 bytes)
 */
uint16_t post_wca_dma_process_entry(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1002U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1000U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x1004U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1006U);
    acc = io_out16(acc, acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Post wca handshake/dma test: Process subsystem entry/record (init)
 * @address 8CF6:00F8 (phys 0x8D058, 41 bytes)
 */
uint16_t post_wca_dma_process_entry_init(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(5U);
    acc = (uint16_t)(0x1900U);
    acc = io_out16(acc, acc);
    acc = (uint16_t)(0x7FU);
    acc = (uint16_t)(0x1860U);
    acc = io_out16(acc, acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Post wca handshake/dma test: Process subsystem entry/record (reset)
 * @address 8CF6:0253 (phys 0x8D1B3, 58 bytes)
 */
uint16_t post_wca_dma_process_entry_reset(void)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0x8CF6U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    acc = common_rom_f1d1_0e40_fn();
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    hi_word = (uint16_t)(stack_seg);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    src_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    src_off = (uint16_t)((uint16_t)(src_off) >> ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    SET_LO(count, 5U);
    acc = (uint16_t)((uint16_t)(acc) >> ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(src_off));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xE000U));
    entry_off = (uint16_t)(acc);
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)entry_off;
    return acc;
}

/**
 * @brief Post wca handshake/dma test: Access WCA acquisition/FIFO hardware registers
 * @address 8D1E:000E (phys 0x8D1EE, 82 bytes)
 */
uint16_t post_wca_dma_io_wca_reg(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;

    src_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)(flags_arg);
    hi_word = (uint16_t)(0x1860U);
    acc = (uint16_t)(0xE3U);
    outw(IO_WCA_IRQ_CTRL, (uint16_t)(acc));
    hi_word = (uint16_t)(0x187EU);
    acc = (uint16_t)(inw(IO_WCA_STATUS_HI));
    base = (uint16_t)(acc);
    hi_word = (uint16_t)(0x1860U);
    acc = (uint16_t)(0x63U);
    outw(IO_WCA_IRQ_CTRL, (uint16_t)(acc));
    count = (uint16_t)(0x200U);
L_0030:
    base = (uint16_t)((uint16_t)(base) & (uint16_t)(src_off));
    if ((uint16_t)(base) == (uint16_t)(dst_off)) goto L_005A;
    if (count == 0U) goto L_005A;
    hi_word = (uint16_t)(0x1900U);
    acc = (uint16_t)(2U);
    outw(IO_WCA_MODE_REG, (uint16_t)(acc));
    acc = (uint16_t)(0U);
    outw(IO_WCA_MODE_REG, (uint16_t)(acc));
    hi_word = (uint16_t)(0x1860U);
    acc = (uint16_t)(0xE3U);
    outw(IO_WCA_IRQ_CTRL, (uint16_t)(acc));
    hi_word = (uint16_t)(0x187EU);
    acc = (uint16_t)(inw(IO_WCA_STATUS_HI));
    base = (uint16_t)(acc);
    hi_word = (uint16_t)(0x1860U);
    acc = (uint16_t)(0x63U);
    outw(IO_WCA_IRQ_CTRL, (uint16_t)(acc));
    count = (uint16_t)((uint16_t)(count) - 1U);
    goto L_0030;
L_005A:
    (void)hi_word;
    return acc;
}
