/**
 * @file menus_tdr_storage.c
 * @brief Tektronix 11801 Executive Processor (EXP Bank 0) — TDR/TDT, Acquisition Mode & Waveform Storage Menus.
 *
 * Idiomatic C99 reconstruction of all Measurement Mode, TDR/TDT Step Generator, Main/Window,
 * Waveform Storage/Recall, and Hardcopy Setup menu handlers in ROM 0xC0060..0xCCFFF.
 *
 * Functions reconstructed in this module: 223
 */

#include "bank0_internal.h"

/**
 * @brief Measurement/acq mode menu: Execute extended subsystem routine
 * @address C006:0000 (phys 0xC0060, 245 bytes)
 */
uint16_t acq_menu_exec_routine(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC006U;
    uint16_t extra_seg = 0xC006U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    dst_off = (uint16_t)(mem_rd16(0xC006U, 0xE86U));
    data_seg = mem_rd16(0xC006U, (uint16_t)(0xE86U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    tmp_word = (uint16_t)(1U);
L_0016:
    dst_off = (uint16_t)(mem_rd16(0xC006U, 0xE8AU));
    data_seg = mem_rd16(0xC006U, (uint16_t)(0xE8AU + 2U));
    acc = (uint16_t)(tmp_word);
    if ((int16_t)(acc) <= (int16_t)(mem_rd16(data_seg, dst_off))) goto L_0025;
    goto L_00BA;
L_0025:
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(tmp_word);
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xAU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((int16_t)(tmp_word) > (int16_t)(8U)) goto L_0080;
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    dst_off = (uint16_t)(mem_rd16(0xC006U, 0xE8EU));
    data_seg = mem_rd16(0xC006U, (uint16_t)(0xE8EU + 2U));
    acc = (uint16_t)(0x11U);
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((uint16_t)(state_val) != (uint16_t)(1U)) goto L_0078;
    if ((uint8_t)(LO_BYTE(loop_idx)) == (uint8_t)(0U)) goto L_00B4;
    acc = (uint16_t)(tmp_word);
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    acc = common_rom_fad2_0149_fn(acc);
    goto L_0090;
L_0078:
    if ((uint8_t)(LO_BYTE(loop_idx)) == (uint8_t)(0U)) goto L_00B4;
    goto L_0098;
L_0080:
    if ((uint8_t)(LO_BYTE(loop_idx)) == (uint8_t)(0U)) goto L_00B4;
    acc = (uint16_t)(tmp_word);
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    acc = common_rom_e93e_07f3_fn(acc);
L_0090:
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_00B4;
L_0098:
    src_off = (uint16_t)(mem_rd16(0xC006U, 0xE86U));
    extra_seg = mem_rd16(0xC006U, (uint16_t)(0xE86U + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(extra_seg, src_off, (uint16_t)((uint16_t)(mem_rd16(extra_seg, src_off)) + 1U));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC006U, 0xE92U)));
    data_seg = (uint16_t)(mem_rd16(0xC006U, 0xE94U));
    acc = (uint16_t)(tmp_word);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
L_00B4:
    tmp_word = (uint16_t)((uint16_t)(tmp_word) + 1U);
    goto L_0016;
L_00BA:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    dst_off = (uint16_t)(mem_rd16(0xC006U, 0xE8EU));
    data_seg = mem_rd16(0xC006U, (uint16_t)(0xE8EU + 2U));
    acc = (uint16_t)(0x14U);
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(0xC006U, 0xE96U));
    data_seg = mem_rd16(0xC006U, (uint16_t)(0xE96U + 2U));
    acc = (uint16_t)(cur_val);
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(data_seg, dst_off))) goto L_00ED;
    if ((uint16_t)(cur_val) == (uint16_t)(0U)) goto L_00ED;
    acc = (uint16_t)(1U);
    goto L_00EF;
L_00ED:
    acc = (uint16_t)(0U);
L_00EF:
    return acc;
}

/**
 * @brief Measurement/acq mode menu: Process subsystem entry/record
 * @address C006:00F5 (phys 0xC0155, 54 bytes)
 */
uint16_t acq_menu_process_entry(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC006U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    dst_off = (uint16_t)(mem_rd16(0xC006U, 0xE8EU));
    data_seg = mem_rd16(0xC006U, (uint16_t)(0xE8EU + 2U));
    acc = (uint16_t)(0x14U);
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((uint16_t)(cur_val) == (uint16_t)(0x14CU)) goto L_0123;
    acc = (uint16_t)(1U);
    goto L_0125;
L_0123:
    acc = (uint16_t)(0U);
L_0125:
    return acc;
}

/**
 * @brief Measurement/acq mode menu: Process subsystem entry/record (init)
 * @address C006:012B (phys 0xC018B, 54 bytes)
 */
uint16_t acq_menu_process_entry_init(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC006U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    dst_off = (uint16_t)(mem_rd16(0xC006U, 0xE8EU));
    data_seg = mem_rd16(0xC006U, (uint16_t)(0xE8EU + 2U));
    acc = (uint16_t)(0x14U);
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((uint16_t)(cur_val) != (uint16_t)(0x14CU)) goto L_0159;
    acc = (uint16_t)(1U);
    goto L_015B;
L_0159:
    acc = (uint16_t)(0U);
L_015B:
    return acc;
}

/**
 * @brief Measurement/acq mode menu: Execute extended subsystem routine (init)
 * @address C006:0161 (phys 0xC01C1, 276 bytes)
 */
uint16_t acq_menu_exec_routine_init(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC006U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    cur_val = (uint16_t)(0U);
L_016E:
    if ((int16_t)(cur_val) >= (int16_t)(0x2EU)) goto L_018C;
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC006U, 0xE9AU)));
    data_seg = (uint16_t)(mem_rd16(0xC006U, 0xE9CU));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_016E;
L_018C:
    dst_off = (uint16_t)(mem_rd16(0xC006U, 0xE8EU));
    data_seg = mem_rd16(0xC006U, (uint16_t)(0xE8EU + 2U));
    acc = (uint16_t)(0x14U);
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), mem_rd16(0xC006U, 0xE96U), mem_rd16(0xC006U, 0xE98U));
    dst_off = (uint16_t)(mem_rd16(0xC006U, 0xE96U));
    data_seg = mem_rd16(0xC006U, (uint16_t)(0xE96U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(0xFFFFU)) goto L_01BC;
    goto L_0252;
L_01BC:
    acc = meas_find_table_index(acc);
    cur_val = (uint16_t)(acc);
    if ((int16_t)(acc) >= (int16_t)(0U)) goto L_01CF;
    goto L_0252;
L_01CF:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    dst_off = (uint16_t)(mem_rd16(0xC006U, 0xE8EU));
    data_seg = mem_rd16(0xC006U, (uint16_t)(0xE8EU + 2U));
    acc = (uint16_t)(0x11U);
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((uint16_t)(entry_off) != (uint16_t)(1U)) goto L_020D;
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, 0xEA2U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC006U, 0xE9EU)));
    data_seg = (uint16_t)(mem_rd16(0xC006U, 0xEA0U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x14U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x16U)));
    goto L_0227;
L_020D:
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, 0xEA2U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC006U, 0xE9EU)));
    data_seg = (uint16_t)(mem_rd16(0xC006U, 0xEA0U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x12U)));
L_0227:
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
L_022D:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x6U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x6U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((int16_t)(acc) <= (int16_t)(0xFFFFU)) goto L_0252;
    src_off = (uint16_t)(tmp_word);
    tmp_word = (uint16_t)((uint16_t)(tmp_word) + (uint16_t)(2U));
    dst_off = (uint16_t)(mem_rd16(data_seg, src_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC006U, 0xE9AU)));
    data_seg = (uint16_t)(mem_rd16(0xC006U, 0xE9CU));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    goto L_022D;
L_0252:
    loop_idx = (uint16_t)(1U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(7U);
    acc = (uint16_t)(0x10U);
    acc = common_rom_fad2_0373_fn(acc, acc, acc, acc, stack_seg);
    (void)state_val;
    return acc;
}

/**
 * @brief Measurement/acq mode menu: Process subsystem entry/record (reset)
 * @address C006:0275 (phys 0xC02D5, 41 bytes)
 */
uint16_t acq_menu_process_entry_reset(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    cur_val = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(7U);
    acc = (uint16_t)(0x10U);
    acc = common_rom_fad2_0373_fn(acc, acc, acc, acc, stack_seg);
    return acc;
}

/**
 * @brief Measurement/acq mode menu: Update compact parameter/status word
 * @address C006:029E (phys 0xC02FE, 26 bytes)
 */
uint16_t acq_menu_set_param_word(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC006U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC006U, 0xE9AU)));
    data_seg = (uint16_t)(mem_rd16(0xC006U, 0xE9CU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Measurement/acq mode menu: Dispatch operation via switch jump table
 * @address C006:02B8 (phys 0xC0318, 305 bytes)
 */
uint16_t acq_menu_dispatch_state(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC006U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    loop_idx = (uint16_t)(0U);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0x12U));
    if ((uint16_t)(acc) <= (uint16_t)(0x17U)) goto L_02D3;
    goto L_03DB;
L_02D3:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 4U: goto L_0388;
        case 5U: goto L_0388;
        case 6U: goto L_0388;
        case 7U: goto L_0388;
        case 8U: goto L_0388;
        case 9U: goto L_03DB;
        case 10U: goto L_03DB;
        case 13U: goto L_03DB;
        case 15U: goto L_03DB;
        case 16U: goto L_03DB;
        case 17U: goto L_03DB;
        case 18U: goto L_03DB;
        case 19U: goto L_03DB;
        case 20U: goto L_03B9;
        case 21U: goto L_03DB;
        case 22U: goto L_03DB;
        case 23U: goto L_03B9;
        default: break;
    }
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(3U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(3U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(3U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(3U));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off), (uint8_t)(LO_BYTE(acc)));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off), (uint8_t)(LO_BYTE(acc)));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off), (uint8_t)(LO_BYTE(acc)));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off), (uint8_t)(LO_BYTE(acc)));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off), (uint8_t)(LO_BYTE(acc)));
    fpu_push((double)(int16_t)(mem_rd32(stack_seg, (uint16_t)(frame_bp + dst_off))));
    fpu_push((double)(int16_t)(mem_rd32(stack_seg, (uint16_t)(frame_bp + dst_off))));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(3U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(3U));
    fpu_push((double)(int16_t)(mem_rd32(stack_seg, (uint16_t)(frame_bp + dst_off))));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(3U));
    fpu_push((double)(int16_t)(mem_rd32(stack_seg, (uint16_t)(frame_bp + dst_off))));
    fpu_push((double)(int16_t)(mem_rd32(stack_seg, (uint16_t)(frame_bp + dst_off))));
    fpu_push((double)(int16_t)(mem_rd32(stack_seg, (uint16_t)(frame_bp + dst_off))));
    fpu_push((double)(int16_t)(mem_rd32(stack_seg, (uint16_t)(frame_bp + dst_off))));
    fpu_push((double)(int16_t)(mem_rd32(stack_seg, (uint16_t)(frame_bp + dst_off))));
    count = (uint16_t)(0xDB03U);
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(base));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + dst_off + 0x1603U))));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    dst_off = (uint16_t)(mem_rd16(0xC006U, 0xE8EU));
    data_seg = mem_rd16(0xC006U, (uint16_t)(0xE8EU + 2U));
    acc = (uint16_t)(0x15U);
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc);
    if ((uint16_t)(tmp_word) != (uint16_t)(1U)) goto L_0331;
    goto L_03DB;
L_0331:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    dst_off = (uint16_t)(mem_rd16(0xC006U, 0xE8EU));
    data_seg = mem_rd16(0xC006U, (uint16_t)(0xE8EU + 2U));
    acc = (uint16_t)(0xEU);
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    dst_off = (uint16_t)(mem_rd16(0xC006U, 0xE8EU));
    data_seg = mem_rd16(0xC006U, (uint16_t)(0xE8EU + 2U));
    acc = (uint16_t)(7U);
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(0xC006U, 0xE9AU));
    data_seg = mem_rd16(0xC006U, (uint16_t)(0xE9AU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1AU))) == (uint16_t)(0U)) goto L_037A;
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_03B5;
L_037A:
    if ((uint16_t)(state_val) != (uint16_t)(1U)) goto L_03B5;
L_0380:
    acc = (uint16_t)(1U);
L_0383:
    loop_idx = (uint16_t)(acc);
    goto L_03E0;
L_0388:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    dst_off = (uint16_t)(mem_rd16(0xC006U, 0xE8EU));
    data_seg = mem_rd16(0xC006U, (uint16_t)(0xE8EU + 2U));
    acc = (uint16_t)(0xEU);
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(0xC006U, 0xE9AU));
    data_seg = mem_rd16(0xC006U, (uint16_t)(0xE9AU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1AU))) == (uint16_t)(0U)) goto L_0380;
    if ((uint16_t)(cur_val) == (uint16_t)(0U)) goto L_0380;
L_03B5:
    acc = (uint16_t)(0U);
    goto L_0383;
L_03B9:
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    dst_off = (uint16_t)(mem_rd16(0xC006U, 0xE8EU));
    data_seg = mem_rd16(0xC006U, (uint16_t)(0xE8EU + 2U));
    acc = (uint16_t)(0x15U);
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((uint16_t)(tmp_word) != (uint16_t)(1U)) goto L_0388;
L_03DB:
    loop_idx = (uint16_t)(0U);
L_03E0:
    acc = (uint16_t)(loop_idx);
    (void)count;
    return acc;
}

/**
 * @brief Measurement/acq mode menu: Process subsystem entry/record (setup)
 * @address C006:03E9 (phys 0xC0449, 57 bytes)
 */
uint16_t acq_menu_process_entry_setup(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    cur_val = (uint16_t)(1U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(1U);
    acc = trampoline_b1_aae8_0009(acc, acc, mode_arg, acc, stack_seg);
    if ((uint16_t)(flags_arg) != (uint16_t)(4U)) goto L_0419;
    if ((uint16_t)(cur_val) == (uint16_t)(0U)) goto L_0419;
    acc = (uint16_t)(0U);
    goto L_041C;
L_0419:
    acc = (uint16_t)(1U);
L_041C:
    return acc;
}

/**
 * @brief Measurement/acq mode menu: Dispatch operation via switch jump table (init)
 * @address C006:0422 (phys 0xC0482, 330 bytes)
 */
uint16_t acq_menu_dispatch_state_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC006U;
    uint16_t extra_seg = 0xC006U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    cur_val = (uint16_t)(0U);
    state_val = (uint16_t)(0U);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(9U));
    if ((uint16_t)(acc) <= (uint16_t)(0x24U)) goto L_0442;
    goto L_055E;
L_0442:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 4U: goto L_055E;
        case 9U: goto L_04A4;
        case 10U: goto L_04A4;
        case 11U: goto L_04A4;
        case 12U: goto L_04A4;
        case 13U: goto L_0501;
        case 14U: goto L_0501;
        case 17U: goto L_0501;
        case 18U: goto L_04A4;
        case 19U: goto L_04A4;
        case 20U: goto L_055E;
        case 21U: goto L_055E;
        case 22U: goto L_04A4;
        case 23U: goto L_055E;
        case 25U: goto L_055E;
        case 26U: goto L_055E;
        case 27U: goto L_04A4;
        case 28U: goto L_055E;
        case 29U: goto L_055E;
        case 30U: goto L_055E;
        case 31U: goto L_055E;
        case 32U: goto L_055E;
        case 33U: goto L_055E;
        case 36U: goto L_04A4;
        default: break;
    }
    { uint16_t swap_tmp = (uint16_t)(frame_bp); frame_bp = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x95U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x95U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x95U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x5EU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x495U));
    { uint16_t swap_tmp = (uint16_t)(frame_bp); frame_bp = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x95U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x95U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xA4U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xA4U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xA4U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xA4U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(1U));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x501U));
    { uint16_t swap_tmp = (uint16_t)(frame_bp); frame_bp = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x95U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(1U));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x4A4U));
    mem_copy8(extra_seg, dst_off, data_seg, src_off, 1U);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x5EU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x55EU));
    mem_copy8(extra_seg, dst_off, data_seg, src_off, 1U);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x5EU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x495U));
    src_off = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x55EU));
    mem_copy8(extra_seg, dst_off, data_seg, src_off, 1U);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x5EU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x55EU));
    src_off = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x55EU));
    src_off = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x55EU));
    { uint16_t swap_tmp = (uint16_t)(frame_bp); frame_bp = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x95U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xA4U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x2EU));
    dst_off = (uint16_t)(mem_rd16(data_seg, 0xEA4U));
    data_seg = mem_rd16(data_seg, (uint16_t)(0xEA4U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(0x3E7U)) goto L_04A4;
    goto L_055E;
L_04A4:
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1AU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1AU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, 0xEA8U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(tmp_word);
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(0xC006U, (uint16_t)(dst_off + 0xFEEU)))) goto L_04F9;
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, 0xEA8U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(loop_idx);
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(0xC006U, (uint16_t)(dst_off + 0xFEEU)))) goto L_055A;
L_04F9:
    acc = (uint16_t)(1U);
L_04FC:
    cur_val = (uint16_t)(acc);
    goto L_0563;
L_0501:
    dst_off = (uint16_t)(mem_rd16(0xC006U, 0xEA4U));
    data_seg = mem_rd16(0xC006U, (uint16_t)(0xEA4U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0x3E7U)) goto L_055E;
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1AU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1AU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(tmp_word) == (uint16_t)(0x1DU)) goto L_04F9;
    if ((uint16_t)(tmp_word) == (uint16_t)(0x3FU)) goto L_04F9;
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, 0xEA8U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(loop_idx);
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(0xC006U, (uint16_t)(dst_off + 0xFEEU)))) goto L_04F9;
L_055A:
    acc = (uint16_t)(0U);
    goto L_04FC;
L_055E:
    cur_val = (uint16_t)(0U);
L_0563:
    acc = (uint16_t)(cur_val);
    (void)base;
    (void)hi_word;
    (void)state_val;
    return acc;
}

/**
 * @brief Measurement/acq mode menu: Execute subsystem operation
 * @address C006:056C (phys 0xC05CC, 84 bytes)
 */
uint16_t acq_menu_handle_operation(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC006U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    dst_off = (uint16_t)(mem_rd16(0xC006U, 0xE8EU));
    data_seg = mem_rd16(0xC006U, (uint16_t)(0xE8EU + 2U));
    acc = (uint16_t)(0x16U);
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((uint16_t)(flags_arg) != (uint16_t)(4U)) goto L_05A1;
    acc = (uint16_t)(cur_val);
    if ((uint16_t)(acc) != (uint16_t)(mode_arg)) goto L_05B8;
L_059C:
    acc = (uint16_t)(1U);
    goto L_05BA;
L_05A1:
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC006U, 0xE92U)));
    data_seg = (uint16_t)(mem_rd16(0xC006U, 0xE94U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    if ((uint16_t)(acc) == (uint16_t)(cur_val)) goto L_059C;
L_05B8:
    acc = (uint16_t)(0U);
L_05BA:
    return acc;
}

/**
 * @brief Measurement/acq mode menu: Read/return compact state flag or constant
 * @address C006:05C0 (phys 0xC0620, 16 bytes)
 */
uint16_t acq_menu_get_state_flag(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC006U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xC006U, 0xEAAU));
    data_seg = mem_rd16(0xC006U, (uint16_t)(0xEAAU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Measurement/acq mode menu: Read/return compact state flag or constant (init)
 * @address C006:05D0 (phys 0xC0630, 16 bytes)
 */
uint16_t acq_menu_get_state_flag_init(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC006U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xC006U, 0xE86U));
    data_seg = mem_rd16(0xC006U, (uint16_t)(0xE86U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Measurement/acq mode menu: Format display/output text string
 * @address C006:05E0 (phys 0xC0640, 227 bytes)
 */
uint16_t acq_menu_format_label_text(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC006U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    uint16_t saved_val = 0U;
    uint16_t work_word = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    dst_off = (uint16_t)(mem_rd16(0xC006U, 0xE8EU));
    data_seg = mem_rd16(0xC006U, (uint16_t)(0xE8EU + 2U));
    acc = (uint16_t)(0x14U);
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((uint16_t)(tmp_word) == (uint16_t)(0U)) goto L_066A;
    acc = meas_find_table_index(tmp_word);
    cur_val = (uint16_t)(acc);
    if ((int16_t)(acc) < (int16_t)(0U)) goto L_066A;
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, 0xEA2U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC006U, 0xE9EU)));
    data_seg = (uint16_t)(mem_rd16(0xC006U, 0xEA0U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x18U)));
    state_val = (uint16_t)(acc);
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, 0xEA2U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC006U, 0xE9EU)));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, 0xEA2U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC006U, 0xE9EU)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    saved_val = (uint16_t)(acc);
    entry_seg = (uint16_t)(hi_word);
    goto L_0680;
L_066A:
    state_val = (uint16_t)(0x14U);
    acc = (uint16_t)(0x2430U);
    hi_word = (uint16_t)(0xC006U);
    saved_val = (uint16_t)(acc);
    entry_seg = (uint16_t)(hi_word);
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
L_0680:
    acc = (uint16_t)(0x2435U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = sprintf_b(acc, stack_seg, acc, 0xC006U, entry_off, loop_idx, saved_val, entry_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = (uint16_t)(0x243BU);
    acc = sprintf_b(mem_rd16(0xC006U, 0xEAEU), mem_rd16(0xC006U, 0xEB0U), acc, 0xC006U, state_val, acc, stack_seg);
    return acc;
}

/**
 * @brief Measurement/acq mode menu: Format display/output text string (init)
 * @address C006:06C3 (phys 0xC0723, 153 bytes)
 */
uint16_t acq_menu_format_label_text_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC006U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    dst_off = (uint16_t)(mem_rd16(0xC006U, 0xE8EU));
    data_seg = mem_rd16(0xC006U, (uint16_t)(0xE8EU + 2U));
    if ((int16_t)(mem_rd16(data_seg, dst_off)) >= (int16_t)(0U)) goto L_06DC;
    acc = (uint16_t)(0x2440U);
    hi_word = (uint16_t)(0xC006U);
    goto L_0756;
L_06DC:
    SET_LO(state_val, 0U);
    dst_off = (uint16_t)(mem_rd16(0xC006U, 0xE8EU));
    data_seg = mem_rd16(0xC006U, (uint16_t)(0xE8EU + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = meas_menu_one_period(acc, stack_seg, mem_rd16(data_seg, dst_off), mode_arg);
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, 0xEA8U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(dst_off + 0xFE6U)));
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, 0xEA8U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, 0xEA8U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(0x2443U);
    acc = sprintf_b(mem_rd16(0xC006U, 0xEAEU), mem_rd16(0xC006U, 0xEB0U), acc, 0xC006U, cur_val, mem_rd16(0xC006U, (uint16_t)(dst_off + 0xFD6U)), mem_rd16(0xC006U, (uint16_t)(dst_off + 0xFD8U)), cur_val, mem_rd16(0xC006U, (uint16_t)(dst_off + 0xFDAU)), mem_rd16(0xC006U, (uint16_t)(dst_off + 0xFDCU)), cur_val, acc, stack_seg);
L_0756:
    (void)hi_word;
    return acc;
}

/**
 * @brief Format Hardware/Software measurement mode readout
 * @address C006:075C (phys 0xC07BC, 198 bytes)
 * @strings "Hardware", "Software", "Measurement Mode: %s"
 */
uint16_t acq_menu_format_meas_mode(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC006U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, 0xEA8U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(dst_off + 0xFE6U)));
    state_val = (uint16_t)(acc);
    SET_LO(tmp_word, 0U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    dst_off = (uint16_t)(mem_rd16(0xC006U, 0xE8EU));
    data_seg = mem_rd16(0xC006U, (uint16_t)(0xE8EU + 2U));
    acc = (uint16_t)(0x11U);
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((uint16_t)(cur_val) != (uint16_t)(1U)) goto L_07A3;
    acc = (uint16_t)(0x2450U);
    goto L_07A7;
L_07A3:
    acc = (uint16_t)(0x2459U);
L_07A7:
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = sprintf_b(acc, stack_seg, acc, 0xC006U);
    if ((uint16_t)(mode_arg) != (uint16_t)(3U)) goto L_07F5;
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0x2462U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = sprintf_b(acc, stack_seg, acc, 0xC006U, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0x2477U);
    acc = sprintf_b(mem_rd16(0xC006U, 0xEAEU), mem_rd16(0xC006U, 0xEB0U), acc, 0xC006U, state_val, acc, stack_seg);
    goto L_081C;
L_07F5:
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0x2485U);
    acc = (uint16_t)(0x247CU);
    acc = sprintf_b(mem_rd16(0xC006U, 0xEAEU), mem_rd16(0xC006U, 0xEB0U), acc, 0xC006U, state_val, acc, 0xC006U, state_val, acc, stack_seg);
L_081C:
    (void)hi_word;
    return acc;
}

/**
 * @brief Format Main/Window timebase selector label
 * @address C006:0822 (phys 0xC0882, 292 bytes)
 * @strings "From: Selected Trace %s", "%s,Main", "%s,Window"
 */
uint16_t win_menu_format_timebase_sel(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC006U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;

    if ((uint16_t)(mode_arg) != (uint16_t)(6U)) goto L_086C;
    acc = (uint16_t)(0x14U);
    acc = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(0xC006U, 0xE8EU));
    data_seg = mem_rd16(0xC006U, (uint16_t)(0xE8EU + 2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = ui_fmt_format_label_text_init(acc, stack_seg, mem_rd16(data_seg, dst_off), acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0x2497U);
    acc = sprintf_b(mem_rd16(0xC006U, 0xEAEU), mem_rd16(0xC006U, 0xEB0U), acc, 0xC006U, acc, stack_seg);
    goto L_0940;
L_086C:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    dst_off = (uint16_t)(mem_rd16(0xC006U, 0xE8EU));
    data_seg = mem_rd16(0xC006U, (uint16_t)(0xE8EU + 2U));
    acc = (uint16_t)(0x16U);
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((int16_t)(cur_val) < (int16_t)(0U)) goto L_08AF;
    if ((int16_t)(cur_val) > (int16_t)(7U)) goto L_08AF;
    acc = (uint16_t)(0x14U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = ui_fmt_format_label_text_init(acc, stack_seg, cur_val, acc, acc);
    goto L_090A;
L_08AF:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xAU);
    acc = trampoline_b1_aae8_0009(acc, acc, cur_val, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0xAU);
    acc = trampoline_b1_aae8_0009(acc, acc, cur_val, acc, stack_seg);
    if ((uint16_t)(state_val) != (uint16_t)(0U)) goto L_08F1;
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(0x24AFU);
    goto L_08FB;
L_08F1:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(0x24B7U);
L_08FB:
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = sprintf_b(acc, stack_seg, acc, 0xC006U, acc, stack_seg);
L_090A:
    acc = (uint16_t)(0x24C1U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = sprintf_b(acc, stack_seg, acc, 0xC006U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(0x24D2U);
    acc = sprintf_b(mem_rd16(0xC006U, 0xEAEU), mem_rd16(0xC006U, 0xEB0U), acc, 0xC006U, acc, stack_seg, acc, stack_seg);
L_0940:
    return acc;
}

/**
 * @brief Measurement/acq mode menu: handle 'Trace %2d'
 * @address C006:0946 (phys 0xC09A6, 355 bytes)
 * @strings "Trace %2d", "Main", "Window"
 */
uint16_t acq_menu_trace(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC006U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(1U);
    acc = trampoline_b1_aae8_0009(acc, acc, mode_arg, acc, stack_seg);
    if ((uint16_t)(flags_arg) != (uint16_t)(4U)) goto L_09AC;
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_0992;
L_0973:
    acc = ui_fmt_trace(mem_rd16(0xC006U, 0xEAEU));
    acc = (uint16_t)(mem_rd16(0xC006U, 0xEAEU));
    hi_word = (uint16_t)(mem_rd16(0xC006U, 0xEB0U));
    goto L_0AA3;
L_0992:
    acc = (uint16_t)(0x24DDU);
    acc = sprintf_b(mem_rd16(0xC006U, 0xEAEU), mem_rd16(0xC006U, 0xEB0U), acc, 0xC006U);
    goto L_0AA3;
L_09AC:
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC006U, 0xE92U)));
    data_seg = (uint16_t)(mem_rd16(0xC006U, 0xE94U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((int16_t)(acc) < (int16_t)(1U)) goto L_09E3;
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC006U, 0xE92U)));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((int16_t)(acc) > (int16_t)(8U)) goto L_09E3;
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC006U, 0xE92U)));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    goto L_0973;
L_09E3:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC006U, 0xE92U)));
    data_seg = (uint16_t)(mem_rd16(0xC006U, 0xE94U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xAU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC006U, 0xE92U)));
    data_seg = (uint16_t)(mem_rd16(0xC006U, 0xE94U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0xAU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC006U, 0xE92U)));
    data_seg = (uint16_t)(mem_rd16(0xC006U, 0xE94U));
    acc = (uint16_t)(0x24DEU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = sprintf_b(acc, stack_seg, acc, 0xC006U, mem_rd16(data_seg, dst_off));
    if ((uint16_t)(entry_off) != (uint16_t)(0U)) goto L_0A64;
    acc = (uint16_t)(0x24E8U);
    goto L_0A68;
L_0A64:
    acc = (uint16_t)(0x24EDU);
L_0A68:
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = sprintf_b(acc, stack_seg, acc, 0xC006U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0x24F4U);
    acc = sprintf_b(mem_rd16(0xC006U, 0xEAEU), mem_rd16(0xC006U, 0xEB0U), acc, 0xC006U, acc, stack_seg, acc, acc, acc, stack_seg, acc, stack_seg);
L_0AA3:
    (void)hi_word;
    return acc;
}

/**
 * @brief Measurement/acq mode menu: Dispatch operation via switch jump table (reset)
 * @address C006:0AA9 (phys 0xC0B09, 664 bytes)
 */
uint16_t acq_menu_dispatch_state_reset(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC006U;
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

    cur_val = (uint16_t)(1U);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(9U));
    if ((uint16_t)(acc) <= (uint16_t)(0x24U)) goto L_0AC4;
    goto L_0D23;
L_0AC4:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 4U: goto L_0B31;
        case 20U: goto L_0D1C;
        case 21U: goto L_0D1C;
        case 23U: goto L_0D1C;
        case 25U: goto L_0CF4;
        case 26U: goto L_0CF4;
        case 28U: goto L_0CBF;
        case 29U: goto L_0B68;
        case 30U: goto L_0C13;
        case 31U: goto L_0C13;
        case 32U: goto L_0B68;
        case 33U: goto L_0C13;
        default: break;
    }
    stack_seg = (uint16_t)(0U);
    hi_word = (uint16_t)((uint16_t)(hi_word) | (uint16_t)(mem_rd16(data_seg, base)));
    hi_word = (uint16_t)((uint16_t)(hi_word) | (uint16_t)(mem_rd16(data_seg, base)));
    hi_word = (uint16_t)((uint16_t)(hi_word) | (uint16_t)(mem_rd16(data_seg, base)));
    src_off = (uint16_t)((uint16_t)(src_off) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + dst_off))));
    hi_word = (uint16_t)((uint16_t)(hi_word) | (uint16_t)(mem_rd16(data_seg, base)));
    hi_word = (uint16_t)((uint16_t)(hi_word) | (uint16_t)(mem_rd16(data_seg, base)));
    hi_word = (uint16_t)((uint16_t)(hi_word) | (uint16_t)(mem_rd16(data_seg, base)));
    hi_word = (uint16_t)((uint16_t)(hi_word) | (uint16_t)(mem_rd16(data_seg, base)));
    hi_word = (uint16_t)((uint16_t)(hi_word) | (uint16_t)(mem_rd16(data_seg, base)));
    hi_word = (uint16_t)((uint16_t)(hi_word) | (uint16_t)(mem_rd16(data_seg, base)));
    hi_word = (uint16_t)((uint16_t)(hi_word) | (uint16_t)(mem_rd16(data_seg, base)));
    hi_word = (uint16_t)((uint16_t)(hi_word) | (uint16_t)(mem_rd16(data_seg, base)));
    hi_word = (uint16_t)((uint16_t)(hi_word) | (uint16_t)(mem_rd16(data_seg, base)));
    hi_word = (uint16_t)((uint16_t)(hi_word) | (uint16_t)(mem_rd16(data_seg, base)));
    hi_word = (uint16_t)((uint16_t)(hi_word) | (uint16_t)(mem_rd16(data_seg, base)));
    hi_word = (uint16_t)((uint16_t)(hi_word) | (uint16_t)(mem_rd16(data_seg, base)));
    hi_word = (uint16_t)((uint16_t)(hi_word) | (uint16_t)(mem_rd16(data_seg, base)));
    hi_word = (uint16_t)((uint16_t)(hi_word) | (uint16_t)(mem_rd16(data_seg, base)));
    hi_word = (uint16_t)((uint16_t)(hi_word) | (uint16_t)(mem_rd16(data_seg, base)));
    base = (uint16_t)((uint16_t)(base) | (uint16_t)(mem_rd16(data_seg, src_off)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(0xD1CU));
    stack_seg = (uint16_t)(0U);
    base = (uint16_t)((uint16_t)(base) | (uint16_t)(mem_rd16(data_seg, src_off)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(0xB17U));
    /* hlt  */
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(0xF4U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(0x17U));
    dst_off = (uint16_t)((uint16_t)(dst_off) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + 0x680CU))));
    hi_word = (uint16_t)((uint16_t)(hi_word) | (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off))));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(0x13U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(0x68U));
    hi_word = (uint16_t)((uint16_t)(hi_word) | (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off))));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(0x17U));
    hi_word = (uint16_t)((uint16_t)(hi_word) | (uint16_t)(mem_rd16(data_seg, base)));
    hi_word = (uint16_t)((uint16_t)(hi_word) | (uint16_t)(mem_rd16(data_seg, base)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(dst_off));
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    /* salc  */
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) ^ (uint8_t)(0U));
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, 0xEA8U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(dst_off + 0xFEEU)));
    work_word = (uint16_t)(acc);
    goto L_0D28;
L_0B31:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    dst_off = (uint16_t)(mem_rd16(0xC006U, 0xE8EU));
    data_seg = mem_rd16(0xC006U, (uint16_t)(0xE8EU + 2U));
    acc = (uint16_t)(0xEU);
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    match_flag = (uint16_t)(0x47U);
    work_word = (uint16_t)(0xC8U);
    if ((uint16_t)(state_val) == (uint16_t)(1U)) goto L_0B60;
    goto L_0CEE;
L_0B60:
    acc = (uint16_t)(0U);
L_0B62:
    saved_val = (uint16_t)(acc);
    goto L_0D28;
L_0B68:
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    dst_off = (uint16_t)(mem_rd16(0xC006U, 0xE8EU));
    data_seg = mem_rd16(0xC006U, (uint16_t)(0xE8EU + 2U));
    acc = (uint16_t)(7U);
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    match_flag = (uint16_t)(0x47U);
    work_word = (uint16_t)(0xC9U);
    if ((uint16_t)(loop_idx) != (uint16_t)(0U)) goto L_0B99;
    acc = (uint16_t)(1U);
    goto L_0B9B;
L_0B99:
    acc = (uint16_t)(0U);
L_0B9B:
    saved_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1AU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(entry_seg) == (uint16_t)(0x21U)) goto L_0BCB;
    if ((uint16_t)(entry_seg) == (uint16_t)(0x43U)) goto L_0BC2;
    goto L_0D28;
L_0BC2:
    if ((uint16_t)(loop_idx) == (uint16_t)(1U)) goto L_0BCB;
    goto L_0D28;
L_0BCB:
    acc = (uint16_t)((uint16_t)(uintptr_t)&field_seg);
    dst_off = (uint16_t)(mem_rd16(0xC006U, 0xE8EU));
    data_seg = mem_rd16(0xC006U, (uint16_t)(0xE8EU + 2U));
    acc = (uint16_t)(0x11U);
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((uint16_t)(field_seg) == (uint16_t)(1U)) goto L_0BF0;
    goto L_0CA9;
L_0BF0:
    if ((uint16_t)(entry_seg) == (uint16_t)(0x43U)) goto L_0BF9;
    goto L_0CA1;
L_0BF9:
    active_id = (uint16_t)(0x46U);
L_0BFE:
    res_code = (uint16_t)(0x34U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&field_off);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    goto L_0D28;
L_0C13:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    dst_off = (uint16_t)(mem_rd16(0xC006U, 0xE8EU));
    data_seg = mem_rd16(0xC006U, (uint16_t)(0xE8EU + 2U));
    acc = (uint16_t)(0x15U);
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    match_flag = (uint16_t)(0x47U);
    work_word = (uint16_t)(0xE0U);
    if ((uint16_t)(entry_off) != (uint16_t)(0U)) goto L_0C44;
    acc = (uint16_t)(1U);
    goto L_0C46;
L_0C44:
    acc = (uint16_t)(0U);
L_0C46:
    saved_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1AU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(entry_seg) == (uint16_t)(0x21U)) goto L_0C6D;
    if ((uint16_t)(entry_seg) == (uint16_t)(0x43U)) goto L_0C6D;
    goto L_0D28;
L_0C6D:
    if ((uint16_t)(entry_off) == (uint16_t)(0U)) goto L_0C76;
    goto L_0D28;
L_0C76:
    acc = (uint16_t)((uint16_t)(uintptr_t)&field_seg);
    dst_off = (uint16_t)(mem_rd16(0xC006U, 0xE8EU));
    data_seg = mem_rd16(0xC006U, (uint16_t)(0xE8EU + 2U));
    acc = (uint16_t)(0x11U);
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((uint16_t)(field_seg) != (uint16_t)(1U)) goto L_0CA9;
    if ((uint16_t)(entry_seg) != (uint16_t)(0x43U)) goto L_0CA1;
    goto L_0BF9;
L_0CA1:
    active_id = (uint16_t)(0x3DU);
    goto L_0BFE;
L_0CA9:
    if ((uint16_t)(entry_seg) != (uint16_t)(0x43U)) goto L_0CB7;
    active_id = (uint16_t)(0x40U);
    goto L_0BFE;
L_0CB7:
    active_id = (uint16_t)(0x1AU);
    goto L_0BFE;
L_0CBF:
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    dst_off = (uint16_t)(mem_rd16(0xC006U, 0xE8EU));
    data_seg = mem_rd16(0xC006U, (uint16_t)(0xE8EU + 2U));
    acc = (uint16_t)(0x21U);
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    match_flag = (uint16_t)(0x47U);
    work_word = (uint16_t)(0xDAU);
L_0CE5:
    if ((uint16_t)(tmp_word) == (uint16_t)(0U)) goto L_0CEE;
    goto L_0B60;
L_0CEE:
    acc = (uint16_t)(1U);
    goto L_0B62;
L_0CF4:
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    dst_off = (uint16_t)(mem_rd16(0xC006U, 0xE8EU));
    data_seg = mem_rd16(0xC006U, (uint16_t)(0xE8EU + 2U));
    acc = (uint16_t)(0xCU);
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    match_flag = (uint16_t)(0x47U);
    work_word = (uint16_t)(0xCAU);
    goto L_0CE5;
L_0D1C:
    match_flag = (uint16_t)(0x4BU);
    goto L_0D28;
L_0D23:
    cur_val = (uint16_t)(0U);
L_0D28:
    if ((uint16_t)(cur_val) == (uint16_t)(0U)) goto L_0D3B;
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
L_0D3B:
    (void)saved_val;
    (void)work_word;
    (void)match_flag;
    (void)active_id;
    (void)res_code;
    return acc;
}

/**
 * @brief Measurement/acq mode menu: Update touchscreen/softkey menu field
 * @address C006:0D41 (phys 0xC0DA1, 69 bytes)
 */
uint16_t acq_menu_update_touch_field(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC006U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    tmp_word = (uint16_t)(0x47U);
    state_val = (uint16_t)(0xD4U);
    if ((uint16_t)(flags_arg) != (uint16_t)(4U)) goto L_0D5F;
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    goto L_0D70;
L_0D5F:
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC006U, 0xE92U)));
    data_seg = (uint16_t)(mem_rd16(0xC006U, 0xE94U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
L_0D70:
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    return acc;
}

/**
 * @brief Measurement/acq mode menu: Process subsystem entry/record (config)
 * @address C006:0D86 (phys 0xC0DE6, 70 bytes)
 */
uint16_t acq_menu_process_entry_config(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    cur_val = (uint16_t)(0U);
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, 0xEA8U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(dst_off + 0xFF2U)));
    state_val = (uint16_t)(acc);
    if ((uint16_t)(state_val) == (uint16_t)(0U)) goto L_0DC3;
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0xEU);
    acc = trampoline_b1_aae8_0009(acc, acc, state_val, acc, stack_seg);
L_0DC3:
    acc = (uint16_t)(cur_val);
    (void)hi_word;
    return acc;
}

/**
 * @brief Measurement/acq mode menu: Dispatch operation via switch jump table (setup)
 * @address C006:0DCC (phys 0xC0E2C, 130 bytes)
 */
uint16_t acq_menu_dispatch_state_setup(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC006U;
    uint16_t frame_bp = 0U;
    uint16_t carry_bit = 0U;

    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(9U));
    if ((uint16_t)(acc) > (uint16_t)(0x10U)) goto L_0E47;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_0E0C;
        case 1U: goto L_0E15;
        case 2U: goto L_0E07;
        case 3U: goto L_0E10;
        case 4U: goto L_0E47;
        case 5U: goto L_0E1A;
        case 6U: goto L_0E1A;
        case 7U: goto L_0E1F;
        case 8U: goto L_0E24;
        case 9U: goto L_0E2E;
        case 10U: goto L_0E38;
        case 11U: goto L_0E29;
        case 12U: goto L_0E33;
        case 13U: goto L_0E42;
        case 14U: goto L_0E42;
        case 15U: goto L_0E3D;
        case 16U: goto L_0E3D;
        default: break;
    }
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(0xEU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x70EU) + carry_bit);
    mem_wr8(data_seg, 0xE47U, (uint8_t)((uint8_t)(mem_rd8(data_seg, 0xE47U)) + (uint8_t)(LO_BYTE(count)) + carry_bit));
    SET_LO(count, (uint8_t)(LO_BYTE(count)) - (uint8_t)(mem_rd8(data_seg, 0xE1AU)) - carry_bit);
    data_seg = (uint16_t)(0xC006U);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) & (uint8_t)(0xEU));
    count = (uint16_t)((uint16_t)(count) ^ (uint16_t)(mem_rd16(data_seg, 0xE42U)));
    hi_word = (uint16_t)((uint16_t)(hi_word) + 1U);
L_0E07:
    acc = (uint16_t)(0x35U);
    goto L_0E4A;
L_0E0C:
    acc = (uint16_t)(0U);
    goto L_0E4A;
L_0E10:
    acc = (uint16_t)(0x36U);
    goto L_0E4A;
L_0E15:
    acc = (uint16_t)(1U);
    goto L_0E4A;
L_0E1A:
    acc = (uint16_t)(9U);
    goto L_0E4A;
L_0E1F:
    acc = (uint16_t)(5U);
    goto L_0E4A;
L_0E24:
    acc = (uint16_t)(6U);
    goto L_0E4A;
L_0E29:
    acc = (uint16_t)(0x38U);
    goto L_0E4A;
L_0E2E:
    acc = (uint16_t)(4U);
    goto L_0E4A;
L_0E33:
    acc = (uint16_t)(0x37U);
    goto L_0E4A;
L_0E38:
    acc = (uint16_t)(3U);
    goto L_0E4A;
L_0E3D:
    acc = (uint16_t)(0x39U);
    goto L_0E4A;
L_0E42:
    acc = (uint16_t)(7U);
    goto L_0E4A;
L_0E47:
    acc = (uint16_t)(0xFFFFU);
L_0E4A:
    frame_bp = (uint16_t)(0xC006U);
    dst_off = (uint16_t)(0xC006U);
    src_off = (uint16_t)(0xC006U);
    (void)base;
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Measurement/acq mode menu: Process subsystem entry/record (open)
 * @address C006:0E4E (phys 0xC0EAE, 56 bytes)
 */
uint16_t acq_menu_process_entry_open(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t cur_val = 0U;

    cur_val = (uint16_t)(0U);
L_0E59:
    if ((int16_t)(cur_val) >= (int16_t)(0x2EU)) goto L_0E7D;
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, 0xEA8U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(dst_off + 0xFF0U)));
    if ((uint16_t)(acc) != (uint16_t)(mode_arg)) goto L_0E78;
    acc = (uint16_t)(cur_val);
    goto L_0E80;
L_0E78:
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_0E59;
L_0E7D:
    acc = (uint16_t)(0xFFFFU);
L_0E80:
    (void)hi_word;
    return acc;
}

/**
 * @brief Measurement/acq mode menu: Update touchscreen/softkey menu field (init)
 * @address C006:2530 (phys 0xC2590, 37 bytes)
 */
uint16_t acq_menu_update_touch_field_init(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    state_val = (uint16_t)(0x92U);
    cur_val = (uint16_t)(1U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Measurement/acq mode menu: Update compact parameter/status word (init)
 * @address C006:2555 (phys 0xC25B5, 22 bytes)
 */
uint16_t acq_menu_set_param_word_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    if ((uint16_t)(mode_arg) != (uint16_t)(1U)) goto L_2565;
    acc = (uint16_t)(1U);
    goto L_2567;
L_2565:
    acc = (uint16_t)(0U);
L_2567:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Measurement/acq mode menu: Execute subsystem operation (init)
 * @address C006:256B (phys 0xC25CB, 88 bytes)
 */
uint16_t acq_menu_handle_operation_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC006U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x3E7U);
    acc = (uint16_t)(0x11U);
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, mem_rd16(0xC006U, 0x40EU), mem_rd16(0xC006U, 0x410U));
    dst_off = (uint16_t)(mem_rd16(0xC006U, 0x40EU));
    data_seg = mem_rd16(0xC006U, (uint16_t)(0x40EU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_25AE;
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    if ((uint16_t)(mem_rd16(0xC006U, (uint16_t)(dst_off + 0x42EU))) == (uint16_t)(0U)) goto L_25BD;
L_25A9:
    acc = (uint16_t)(1U);
    goto L_25BF;
L_25AE:
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    if ((uint16_t)(mem_rd16(0xC006U, (uint16_t)(dst_off + 0x42CU))) != (uint16_t)(0U)) goto L_25A9;
L_25BD:
    acc = (uint16_t)(0U);
L_25BF:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Measurement/acq mode menu: Execute extended subsystem routine (reset)
 * @address C006:25C3 (phys 0xC2623, 243 bytes)
 */
uint16_t acq_menu_exec_routine_reset(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC006U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    loop_idx = (uint16_t)(0U);
    acc = (uint16_t)(0x3E7U);
    acc = (uint16_t)(0x11U);
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, mem_rd16(0xC006U, 0x412U), mem_rd16(0xC006U, 0x414U));
    dst_off = (uint16_t)(mem_rd16(0xC006U, 0x412U));
    data_seg = mem_rd16(0xC006U, (uint16_t)(0x412U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_2608;
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(dst_off + 0x42EU)));
    goto L_2614;
L_2608:
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(dst_off + 0x42CU)));
L_2614:
    cur_val = (uint16_t)(acc);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, 0x41AU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC006U, 0x416U)));
    data_seg = (uint16_t)(mem_rd16(0xC006U, 0x418U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x18U)));
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) goto L_26AD;
    dst_off = (uint16_t)(mem_rd16(0xC006U, 0x41CU));
    data_seg = mem_rd16(0xC006U, (uint16_t)(0x41CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0x3E7U)) goto L_2643;
    loop_idx = (uint16_t)(0U);
    goto L_26AD;
L_2643:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1AU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1AU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, 0x41AU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC006U, 0x416U)));
    data_seg = (uint16_t)(mem_rd16(0xC006U, 0x418U));
    acc = (uint16_t)(state_val);
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x18U)))) goto L_26A3;
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, 0x41AU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC006U, 0x416U)));
    acc = (uint16_t)(tmp_word);
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x18U)))) goto L_26A8;
L_26A3:
    acc = (uint16_t)(1U);
    goto L_26AA;
L_26A8:
    acc = (uint16_t)(0U);
L_26AA:
    loop_idx = (uint16_t)(acc);
L_26AD:
    acc = (uint16_t)(loop_idx);
    (void)hi_word;
    return acc;
}

/**
 * @brief Measurement/acq mode menu: Read/return compact state flag or constant (reset)
 * @address C006:26B6 (phys 0xC2716, 12 bytes)
 */
uint16_t acq_menu_get_state_flag_reset(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0xCU);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Measurement/acq mode menu: Format display/output text string (reset)
 * @address C006:26C2 (phys 0xC2722, 188 bytes)
 */
uint16_t acq_menu_format_label_text_reset(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC006U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    acc = (uint16_t)(0x3E7U);
    acc = (uint16_t)(0x11U);
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, mem_rd16(0xC006U, 0x420U), mem_rd16(0xC006U, 0x422U));
    dst_off = (uint16_t)(mem_rd16(0xC006U, 0x420U));
    data_seg = mem_rd16(0xC006U, (uint16_t)(0x420U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_2702;
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(dst_off + 0x42EU)));
    goto L_270E;
L_2702:
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(dst_off + 0x42CU)));
L_270E:
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(0x3E7U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = meas_menu_one_period(acc, stack_seg, acc, acc);
    if ((uint16_t)(cur_val) != (uint16_t)(0x21U)) goto L_273E;
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0x693U);
    acc = (uint16_t)(0x688U);
    acc = (uint16_t)(0x678U);
    goto L_2765;
L_273E:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, 0x41AU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC006U, 0x416U)));
    data_seg = (uint16_t)(mem_rd16(0xC006U, 0x418U));
    acc = (uint16_t)(0x69AU);
L_2765:
    acc = sprintf_b(mem_rd16(0xC006U, 0x424U), mem_rd16(0xC006U, 0x426U), acc, 0xC006U, mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)), mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)), acc, acc, acc, stack_seg);
    (void)hi_word;
    return acc;
}

/**
 * @brief Measurement/acq mode menu: Dispatch operation via switch jump table (config)
 * @address C006:277E (phys 0xC27DE, 416 bytes)
 */
uint16_t acq_menu_dispatch_state_config(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC006U;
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

    entry_off = (uint16_t)(1U);
    acc = (uint16_t)(0x3E7U);
    acc = (uint16_t)(0x11U);
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, mem_rd16(0xC006U, 0x428U), mem_rd16(0xC006U, 0x42AU));
    dst_off = (uint16_t)(mem_rd16(0xC006U, 0x428U));
    data_seg = mem_rd16(0xC006U, (uint16_t)(0x428U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_27C3;
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(dst_off + 0x42EU)));
    goto L_27CF;
L_27C3:
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xC006U, (uint16_t)(dst_off + 0x42CU)));
L_27CF:
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(9U));
    if ((uint16_t)(acc) <= (uint16_t)(0x22U)) goto L_27DD;
    goto L_2900;
L_27DD:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        default: break;
    }
    SET_HI(base, (uint8_t)(HI_BYTE(base)) + (uint8_t)(HI_BYTE(acc)));
    SET_LO(hi_word, (uint8_t)(LO_BYTE(hi_word)) + (uint8_t)(LO_BYTE(acc)));
    hi_word = (uint16_t)((uint16_t)(hi_word) + (uint16_t)(acc));
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(mem_rd16(data_seg, 0xFC03U)));
    SET_LO(hi_word, (uint8_t)(LO_BYTE(hi_word)) + (uint8_t)(LO_BYTE(acc)));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(stack_sp));
    SET_HI(base, (uint8_t)(HI_BYTE(base)) + (uint8_t)(HI_BYTE(acc)));
    SET_HI(base, (uint8_t)(HI_BYTE(base)) + (uint8_t)(HI_BYTE(acc)));
    SET_HI(base, (uint8_t)(HI_BYTE(base)) + (uint8_t)(HI_BYTE(acc)));
    SET_LO(hi_word, (uint8_t)(LO_BYTE(hi_word)) + (uint8_t)(LO_BYTE(acc)));
    hi_word = (uint16_t)((uint16_t)(hi_word) + (uint16_t)(acc));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(stack_sp));
    SET_LO(hi_word, (uint8_t)(LO_BYTE(hi_word)) + (uint8_t)(LO_BYTE(acc)));
    hi_word = (uint16_t)((uint16_t)(hi_word) + (uint16_t)(acc));
    hi_word = (uint16_t)((uint16_t)(hi_word) + (uint16_t)(acc));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(stack_sp));
    SET_LO(hi_word, (uint8_t)(LO_BYTE(hi_word)) + (uint8_t)(LO_BYTE(acc)));
    hi_word = (uint16_t)((uint16_t)(hi_word) + (uint16_t)(acc));
    hi_word = (uint16_t)((uint16_t)(hi_word) + (uint16_t)(acc));
    hi_word = (uint16_t)((uint16_t)(hi_word) + (uint16_t)(acc));
    hi_word = (uint16_t)((uint16_t)(hi_word) + (uint16_t)(acc));
    hi_word = (uint16_t)((uint16_t)(hi_word) + (uint16_t)(acc));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(stack_sp));
    SET_HI(acc, (uint8_t)(HI_BYTE(acc)) + (uint8_t)(LO_BYTE(active_id)));
    hi_word = (uint16_t)((uint16_t)(hi_word) + (uint16_t)(acc));
    hi_word = (uint16_t)((uint16_t)(hi_word) + (uint16_t)(acc));
    hi_word = (uint16_t)((uint16_t)(hi_word) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off + 0x3U))));
    if ((int16_t)(hi_word) >= (int16_t)(0U)) return acc;
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off), (uint8_t)(rotl8((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off))), (uint8_t)(1U))));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off), (uint8_t)(rotl8((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off))), (uint8_t)(1U))));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off), (uint8_t)(rotl8((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off))), (uint8_t)(1U))));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(HI_BYTE(base)));
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    /* salc  */
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) ^ (uint8_t)(0U));
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC006U, 0x41AU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC006U, 0x416U)));
    data_seg = (uint16_t)(mem_rd16(0xC006U, 0x418U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x18U)));
    work_word = (uint16_t)(acc);
    goto L_2905;
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0x3E7U);
    acc = (uint16_t)(0xEU);
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    match_flag = (uint16_t)(0x47U);
    work_word = (uint16_t)(0xC8U);
L_2875:
    if ((uint16_t)(state_val) != (uint16_t)(0U)) goto L_28A9;
L_2877:
    acc = (uint16_t)(1U);
L_287A:
    saved_val = (uint16_t)(acc);
    goto L_2905;
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0x3E7U);
    acc = (uint16_t)(7U);
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    match_flag = (uint16_t)(0x47U);
    work_word = (uint16_t)(0xC9U);
    if ((uint16_t)(tmp_word) == (uint16_t)(0U)) goto L_2877;
L_28A9:
    acc = (uint16_t)(0U);
    goto L_287A;
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0x3E7U);
    acc = (uint16_t)(0x15U);
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    match_flag = (uint16_t)(0x47U);
    work_word = (uint16_t)(0xE0U);
    goto L_2875;
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(0x3E7U);
    acc = (uint16_t)(0xCU);
    acc = (uint16_t)(0xFU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    match_flag = (uint16_t)(0x47U);
    work_word = (uint16_t)(0xCAU);
    goto L_2875;
L_2900:
    entry_off = (uint16_t)(0U);
L_2905:
    if ((uint16_t)(entry_off) == (uint16_t)(0U)) goto L_2918;
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
L_2918:
    (void)saved_val;
    (void)work_word;
    (void)match_flag;
    return acc;
}

/**
 * @brief Measurement/acq mode menu: Update touchscreen/softkey menu field (reset)
 * @address C006:291E (phys 0xC297E, 32 bytes)
 */
uint16_t acq_menu_update_touch_field_reset(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    cur_val = (uint16_t)(0x4CU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    return acc;
}

/**
 * @brief Measurement/acq mode menu: Dispatch operation via switch jump table (open)
 * @address C006:2C30 (phys 0xC2C90, 238 bytes)
 */
uint16_t acq_menu_dispatch_state_open(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t data_seg = 0xC006U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;

    cur_val = (uint16_t)(1U);
    acc = (uint16_t)(mode_arg);
    if ((uint16_t)(acc) <= (uint16_t)(7U)) goto L_2C48;
    (void)cur_val;
    return rom_far_call(0xC006U, 0x2D15U);
L_2C48:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        default: break;
    }
    mem_wr16(data_seg, (uint16_t)(base + src_off), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off))) ^ (uint16_t)(acc)));
    count = (uint16_t)((uint16_t)(count) - 1U);
    mem_wr8(stack_seg, (uint16_t)(frame_bp + src_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off))) + (uint8_t)(LO_BYTE(base))));
    acc = (uint16_t)(inw(IO_MMU_BANK_CTRL));
    SET_HI(count, 0U);
    acc = (uint16_t)(inw(IO_MMU_BANK_CTRL));
    (void)cur_val;
    return acc;
    mem_wr8(data_seg, 0x468DU, (uint8_t)((uint8_t)(mem_rd8(data_seg, 0x468DU)) + (uint8_t)(LO_BYTE(hi_word))));
    (void)cur_val;
    return acc;
}

/**
 * @brief Measurement/acq mode menu: Dispatch operation via switch jump table (close)
 * @address C006:2D1E (phys 0xC2D7E, 236 bytes)
 */
uint16_t acq_menu_dispatch_state_close(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC006U;
    uint16_t extra_seg = 0xC006U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    entry_off = (uint16_t)(1U);
    tmp_word = (uint16_t)(0xA0U);
    acc = (uint16_t)(mode_arg);
    if ((uint16_t)(acc) <= (uint16_t)(8U)) goto L_2D3B;
    goto L_2DEC;
L_2D3B:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        default: break;
    }
    mem_wr16(extra_seg, 0x3601U, (uint16_t)((uint16_t)(mem_rd16(extra_seg, 0x3601U)) + (uint16_t)(frame_bp)));
    mem_wr16(data_seg, 0x4501U, (uint16_t)((uint16_t)(mem_rd16(data_seg, 0x4501U)) + (uint16_t)(dst_off)));
    mem_wr16(data_seg, (uint16_t)(src_off + 0x1U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(src_off + 0x1U))) + (uint16_t)(count)));
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(src_off + 0x1U))) < 0) return acc;
    SET_LO(acc, 1U);
    cur_val = (uint16_t)(3U);
    goto L_2DF1;
    cur_val = (uint16_t)(0U);
    goto L_2DF1;
    cur_val = (uint16_t)(2U);
    goto L_2DF1;
    cur_val = (uint16_t)(1U);
    goto L_2DF1;
    cur_val = (uint16_t)(4U);
    goto L_2DF1;
    dst_off = (uint16_t)(mem_rd16(0xC006U, 0x314U));
    data_seg = mem_rd16(0xC006U, (uint16_t)(0x314U + 2U));
    acc = common_rom_fad2_045b_fn(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_2D9C;
    acc = (uint16_t)(4U);
    acc = menu_free_dynamic_panel(acc);
L_2D9C:
    tmp_word = (uint16_t)(0xB6U);
    state_val = (uint16_t)(0U);
    goto L_2DF1;
    tmp_word = (uint16_t)(0x34U);
    state_val = (uint16_t)(0x28U);
    goto L_2DF1;
    dst_off = (uint16_t)(mem_rd16(0xC006U, 0x314U));
    data_seg = mem_rd16(0xC006U, (uint16_t)(0x314U + 2U));
    acc = common_rom_fad2_03b0_fn(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_2DD4;
    acc = (uint16_t)(4U);
    acc = menu_free_dynamic_panel(acc);
L_2DD4:
    tmp_word = (uint16_t)(0xB6U);
    state_val = (uint16_t)(1U);
    goto L_2DF1;
    tmp_word = (uint16_t)(0x34U);
    state_val = (uint16_t)(0x29U);
    goto L_2DF1;
L_2DEC:
    entry_off = (uint16_t)(0U);
L_2DF1:
    if ((uint16_t)(entry_off) == (uint16_t)(0U)) goto L_2E04;
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
L_2E04:
    (void)base;
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    return acc;
}

/**
 * @brief Measurement/acq mode menu: Format mode/state string via switch table
 * @address C006:2E0A (phys 0xC2E6A, 313 bytes)
 */
uint16_t acq_menu_format_mode_switch(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC006U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    SET_LO(cur_val, 0U);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(5U));
    if ((uint16_t)(acc) <= (uint16_t)(3U)) goto L_2E24;
    goto L_2EF0;
L_2E24:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        default: break;
    }
    /* pushaw  */
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(mem_rd8(data_seg, dst_off)));
    SET_LO(hi_word, (uint8_t)(LO_BYTE(hi_word)) + (uint8_t)(mem_rd8(data_seg, (uint16_t)(base + 0x3A02U))));
    SET_LO(hi_word, (uint8_t)(LO_BYTE(hi_word)) + (uint8_t)(mem_rd8(data_seg, 0x468DU)));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xBU);
    acc = (uint16_t)(9U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc);
    tmp_word = (uint16_t)(0U);
    acc = (uint16_t)(0x607U);
L_2E59:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_b(acc, stack_seg, acc, 0xC006U, state_val);
    goto L_2F02;
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xCU);
    acc = (uint16_t)(9U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    tmp_word = (uint16_t)(1U);
    acc = (uint16_t)(0x60AU);
    goto L_2E59;
    tmp_word = (uint16_t)(2U);
    dst_off = (uint16_t)(mem_rd16(0xC006U, 0x314U));
    data_seg = mem_rd16(0xC006U, (uint16_t)(0x314U + 2U));
    acc = common_rom_fad2_045b_fn(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_2EAE;
    acc = (uint16_t)(0x610U);
    goto L_2EB2;
L_2EAE:
    acc = (uint16_t)(0x613U);
L_2EB2:
    acc = (uint16_t)(0x60DU);
L_2EB7:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_b(acc, stack_seg, acc, 0xC006U, acc, 0xC006U);
    goto L_2F02;
    tmp_word = (uint16_t)(3U);
    dst_off = (uint16_t)(mem_rd16(0xC006U, 0x314U));
    data_seg = mem_rd16(0xC006U, (uint16_t)(0x314U + 2U));
    acc = common_rom_fad2_03b0_fn(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_2EE5;
    acc = (uint16_t)(0x61AU);
    goto L_2EE9;
L_2EE5:
    acc = (uint16_t)(0x61DU);
L_2EE9:
    acc = (uint16_t)(0x617U);
    goto L_2EB7;
L_2EF0:
    acc = (uint16_t)(0x621U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_b(acc, stack_seg, acc, 0xC006U);
L_2F02:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    dst_off = (uint16_t)(tmp_word);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(0x623U);
    acc = sprintf_b(mem_rd16(0xC006U, 0x318U), mem_rd16(0xC006U, 0x31AU), acc, 0xC006U, mem_rd16(0xC006U, (uint16_t)(dst_off + 0x31CU)), mem_rd16(0xC006U, (uint16_t)(dst_off + 0x31EU)), acc, acc, acc, stack_seg);
    acc = (uint16_t)(mem_rd16(0xC006U, 0x318U));
    hi_word = (uint16_t)(mem_rd16(0xC006U, 0x31AU));
    return acc;
}

/**
 * @brief Tdr/tdt step generator menu: Invoke subsystem helper action
 * @address C337:0000 (phys 0xC3370, 21 bytes)
 */
uint16_t tdr_menu_call_sub_action(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x6EU);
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
 * @brief Tdr/tdt step generator menu: Update touchscreen/softkey menu field
 * @address C337:0015 (phys 0xC3385, 92 bytes)
 */
uint16_t tdr_menu_update_touch_field(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x18U);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x17U);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)(entry_off);
    state_val = (uint16_t)(acc);
    acc = (uint16_t)(entry_seg);
    cur_val = (uint16_t)(acc);
    tmp_word = (uint16_t)(0x15AU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    return acc;
}

/**
 * @brief Tdr/tdt step generator menu: Update touchscreen/softkey menu field (init)
 * @address C337:0071 (phys 0xC33E1, 92 bytes)
 */
uint16_t tdr_menu_update_touch_field_init(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x18U);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x17U);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)(entry_off);
    state_val = (uint16_t)(acc);
    acc = (uint16_t)(entry_seg);
    cur_val = (uint16_t)(acc);
    tmp_word = (uint16_t)(0x15BU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    return acc;
}

/**
 * @brief Tdr/tdt step generator menu: Update touchscreen/softkey menu field (reset)
 * @address C337:00CD (phys 0xC343D, 92 bytes)
 */
uint16_t tdr_menu_update_touch_field_reset(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x18U);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x17U);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)(entry_off);
    state_val = (uint16_t)(acc);
    acc = (uint16_t)(entry_seg);
    cur_val = (uint16_t)(acc);
    tmp_word = (uint16_t)(0x15CU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    return acc;
}

/**
 * @brief Tdr/tdt step generator menu: Update touchscreen/softkey menu field (setup)
 * @address C337:0129 (phys 0xC3499, 138 bytes)
 */
uint16_t tdr_menu_update_touch_field_setup(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    uint16_t saved_val = 0U;
    uint16_t work_word = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x18U);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x17U);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)(entry_seg);
    state_val = (uint16_t)(acc);
    acc = (uint16_t)(saved_val);
    cur_val = (uint16_t)(acc);
    loop_idx = (uint16_t)(0xCAU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = (uint16_t)(saved_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(entry_seg));
    acc = (uint16_t)(7U);
    acc = (uint16_t)(0x1DU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(work_word) != (uint16_t)(0U)) goto L_019B;
    tmp_word = (uint16_t)(1U);
    goto L_01A0;
L_019B:
    tmp_word = (uint16_t)(0U);
L_01A0:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    return acc;
}

/**
 * @brief Format TDR/TDT step generator mode label
 * @address C337:01B3 (phys 0xC3523, 155 bytes)
 * @strings "Off", "TDR/TDT", "%^10s%^10s%^10s"
 */
uint16_t tdr_menu_format_step_mode(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    acc = chan_ui_handle_operation();
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(7U);
    acc = common_dsy_send_packet(cur_val, acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0222;
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(7U);
    acc = (uint16_t)(0x1DU);
    acc = trampoline_b1_aae8_0009(acc, acc, cur_val, acc, stack_seg);
    if ((uint16_t)(state_val) != (uint16_t)(0U)) goto L_01FA;
    acc = (uint16_t)(0xE18U);
    goto L_01FE;
L_01FA:
    acc = (uint16_t)(0xE1BU);
L_01FE:
    acc = (uint16_t)(0xE16U);
    acc = (uint16_t)(0xE0EU);
    acc = (uint16_t)(0xDFEU);
    acc = sprintf_b(mem_rd16(0xC337U, 0xA14U), mem_rd16(0xC337U, 0xA16U), acc, 0xC337U, acc, 0xC337U, acc, 0xC337U, acc, 0xC337U);
    goto L_023E;
L_0222:
    acc = (uint16_t)(0xE25U);
    acc = (uint16_t)(0xE1FU);
    acc = sprintf_b(mem_rd16(0xC337U, 0xA14U), mem_rd16(0xC337U, 0xA16U), acc, 0xC337U, acc, 0xC337U);
L_023E:
    acc = (uint16_t)(mem_rd16(0xC337U, 0xA14U));
    hi_word = (uint16_t)(mem_rd16(0xC337U, 0xA16U));
    (void)hi_word;
    return acc;
}

/**
 * @brief Tdr/tdt step generator menu: Update touchscreen/softkey menu field (config)
 * @address C337:024E (phys 0xC35BE, 138 bytes)
 */
uint16_t tdr_menu_update_touch_field_config(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    uint16_t saved_val = 0U;
    uint16_t work_word = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x18U);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x17U);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)(entry_seg);
    state_val = (uint16_t)(acc);
    acc = (uint16_t)(saved_val);
    cur_val = (uint16_t)(acc);
    loop_idx = (uint16_t)(0xCCU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = (uint16_t)(saved_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(entry_seg));
    acc = (uint16_t)(8U);
    acc = (uint16_t)(0x1DU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(work_word) != (uint16_t)(0U)) goto L_02C0;
    tmp_word = (uint16_t)(1U);
    goto L_02C5;
L_02C0:
    tmp_word = (uint16_t)(0U);
L_02C5:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    return acc;
}

/**
 * @brief Tdr/tdt step generator menu: handle 'Polarity'
 * @address C337:02D8 (phys 0xC3648, 160 bytes)
 * @strings "Polarity", "TDR", "%^10s%^10s%^10s"
 */
uint16_t tdr_menu_polarity(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    acc = chan_ui_handle_operation();
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(8U);
    acc = common_dsy_send_packet(cur_val, acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0347;
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(8U);
    acc = (uint16_t)(0x1DU);
    acc = trampoline_b1_aae8_0009(acc, acc, cur_val, acc, stack_seg);
    if ((uint16_t)(state_val) != (uint16_t)(0U)) goto L_031F;
    acc = (uint16_t)(0xE4AU);
    goto L_0323;
L_031F:
    acc = (uint16_t)(0xE4CU);
L_0323:
    acc = (uint16_t)(0xE41U);
    acc = (uint16_t)(0xE3DU);
    acc = (uint16_t)(0xE2DU);
    acc = sprintf_b(mem_rd16(0xC337U, 0xA14U), mem_rd16(0xC337U, 0xA16U), acc, 0xC337U, acc, 0xC337U, acc, 0xC337U, acc, 0xC337U);
    goto L_0368;
L_0347:
    acc = (uint16_t)(0xE5DU);
    acc = (uint16_t)(0xE59U);
    acc = (uint16_t)(0xE4EU);
    acc = sprintf_b(mem_rd16(0xC337U, 0xA14U), mem_rd16(0xC337U, 0xA16U), acc, 0xC337U, acc, 0xC337U, acc, 0xC337U);
L_0368:
    acc = (uint16_t)(mem_rd16(0xC337U, 0xA14U));
    hi_word = (uint16_t)(mem_rd16(0xC337U, 0xA16U));
    (void)hi_word;
    return acc;
}

/**
 * @brief Tdr/tdt step generator menu: Update touchscreen/softkey menu field (open)
 * @address C337:0378 (phys 0xC36E8, 138 bytes)
 */
uint16_t tdr_menu_update_touch_field_open(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    uint16_t saved_val = 0U;
    uint16_t work_word = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x18U);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x17U);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)(entry_seg);
    state_val = (uint16_t)(acc);
    acc = (uint16_t)(saved_val);
    cur_val = (uint16_t)(acc);
    loop_idx = (uint16_t)(0xD0U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = (uint16_t)(saved_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(entry_seg));
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)(0x1DU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(work_word) != (uint16_t)(0U)) goto L_03EA;
    tmp_word = (uint16_t)(1U);
    goto L_03EF;
L_03EA:
    tmp_word = (uint16_t)(0U);
L_03EF:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    return acc;
}

/**
 * @brief Tdr/tdt step generator menu: handle 'Off'
 * @address C337:0402 (phys 0xC3772, 155 bytes)
 * @strings "Off", "Smoothing", "%^25s%^25s%^25s"
 */
uint16_t tdr_menu_off(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    acc = chan_ui_handle_operation();
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(0xAU);
    acc = common_dsy_send_packet(cur_val, acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0471;
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)(0x1DU);
    acc = trampoline_b1_aae8_0009(acc, acc, cur_val, acc, stack_seg);
    if ((uint16_t)(state_val) != (uint16_t)(0U)) goto L_0449;
    acc = (uint16_t)(0xE82U);
    goto L_044D;
L_0449:
    acc = (uint16_t)(0xE85U);
L_044D:
    acc = (uint16_t)(0xE80U);
    acc = (uint16_t)(0xE76U);
    acc = (uint16_t)(0xE66U);
    acc = sprintf_b(mem_rd16(0xC337U, 0xA14U), mem_rd16(0xC337U, 0xA16U), acc, 0xC337U, acc, 0xC337U, acc, 0xC337U, acc, 0xC337U);
    goto L_048D;
L_0471:
    acc = (uint16_t)(0xE8FU);
    acc = (uint16_t)(0xE89U);
    acc = sprintf_b(mem_rd16(0xC337U, 0xA14U), mem_rd16(0xC337U, 0xA16U), acc, 0xC337U, acc, 0xC337U);
L_048D:
    acc = (uint16_t)(mem_rd16(0xC337U, 0xA14U));
    hi_word = (uint16_t)(mem_rd16(0xC337U, 0xA16U));
    (void)hi_word;
    return acc;
}

/**
 * @brief Tdr/tdt step generator menu: handle 'Termination Offset'
 * @address C337:049D (phys 0xC380D, 136 bytes)
 * @strings "Termination Offset", "%^25s%^25s%^25s", "%^25s"
 */
uint16_t tdr_menu_termination_offset(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    acc = chan_ui_handle_operation();
    state_val = (uint16_t)(acc);
    acc = (uint16_t)(0x2CU);
    acc = common_dsy_send_packet(state_val, acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_04F9;
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0xBU);
    acc = ui_fmt_format_float_val_reset(state_val, acc, acc, stack_seg);
    acc = (uint16_t)(0xEBCU);
    acc = (uint16_t)(0xEA9U);
    acc = (uint16_t)(0xE99U);
    acc = sprintf_b(mem_rd16(0xC337U, 0xA14U), mem_rd16(0xC337U, 0xA16U), acc, 0xC337U, acc, 0xC337U, acc, 0xC337U, acc, hi_word);
    goto L_0515;
L_04F9:
    acc = (uint16_t)(0xEC3U);
    acc = (uint16_t)(0xEBDU);
    acc = sprintf_b(mem_rd16(0xC337U, 0xA14U), mem_rd16(0xC337U, 0xA16U), acc, 0xC337U, acc, 0xC337U);
L_0515:
    acc = (uint16_t)(mem_rd16(0xC337U, 0xA14U));
    hi_word = (uint16_t)(mem_rd16(0xC337U, 0xA16U));
    return acc;
}

/**
 * @brief Tdr/tdt step generator menu: Update touchscreen/softkey menu field (close)
 * @address C337:0525 (phys 0xC3895, 26 bytes)
 */
uint16_t tdr_menu_update_touch_field_close(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;

    acc = chan_ui_handle_operation();
    acc = common_dsy_send_packet(acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Tdr/tdt step generator menu: Update touchscreen/softkey menu field (start)
 * @address C337:053F (phys 0xC38AF, 84 bytes)
 */
uint16_t tdr_menu_update_touch_field_start(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    acc = chan_ui_handle_operation();
    cur_val = (uint16_t)(acc);
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(0xC337U, 0xA18U)); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    cur_val = (uint16_t)(acc);
    cur_val = (uint16_t)((uint16_t)(cur_val) << ((1U) & 0x1FU));
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    state_val = (uint16_t)(acc);
    acc = common_dsy_send_packet(cur_val, mode_arg);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_058B;
    acc = common_dsy_send_packet(state_val, mode_arg);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_058B;
    acc = (uint16_t)(1U);
    goto L_058D;
L_058B:
    acc = (uint16_t)(0U);
L_058D:
    return acc;
}

/**
 * @brief Tdr/tdt step generator menu: handle 'TDR Head'
 * @address C337:0593 (phys 0xC3903, 138 bytes)
 * @strings "TDR Head", "%^10s%^10s%^10s", "TDR"
 */
uint16_t tdr_menu_tdr_head(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    acc = chan_ui_handle_operation();
    state_val = (uint16_t)(acc);
    acc = (uint16_t)(0x2BU);
    acc = tdr_menu_update_touch_field_start(acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_05EC;
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(9U);
    acc = ui_fmt_format_float_val_reset(state_val, acc, acc, stack_seg);
    acc = (uint16_t)(0xEEFU);
    acc = (uint16_t)(0xEE6U);
    acc = (uint16_t)(0xED6U);
    acc = sprintf_b(mem_rd16(0xC337U, 0xA14U), mem_rd16(0xC337U, 0xA16U), acc, 0xC337U, acc, 0xC337U, acc, 0xC337U, acc, hi_word);
    goto L_060D;
L_05EC:
    acc = (uint16_t)(0xF06U);
    acc = (uint16_t)(0xF02U);
    acc = (uint16_t)(0xEF7U);
    acc = sprintf_b(mem_rd16(0xC337U, 0xA14U), mem_rd16(0xC337U, 0xA16U), acc, 0xC337U, acc, 0xC337U, acc, 0xC337U);
L_060D:
    acc = (uint16_t)(mem_rd16(0xC337U, 0xA14U));
    hi_word = (uint16_t)(mem_rd16(0xC337U, 0xA16U));
    return acc;
}

/**
 * @brief Tdr/tdt step generator menu: Update touchscreen/softkey menu field (stop)
 * @address C337:061D (phys 0xC398D, 21 bytes)
 */
uint16_t tdr_menu_update_touch_field_stop(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x6EU);
    acc = chan_ui_update_touch_field_refresh(acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Tdr/tdt step generator menu: Update touchscreen/softkey menu field (update)
 * @address C337:0632 (phys 0xC39A2, 71 bytes)
 */
uint16_t tdr_menu_update_touch_field_update(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    if ((uint16_t)(mode_arg) != (uint16_t)(0x2BU)) goto L_065B;
    acc = (uint16_t)(0x4DU);
    acc = chan_ui_handle_operation();
    acc = common_dsy_send_packet(acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_065B;
    mode_arg = (uint16_t)(0x4DU);
L_065B:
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
 * @brief Tdr/tdt step generator menu: handle 'Head Type: %s'
 * @address C337:0679 (phys 0xC39E9, 78 bytes)
 * @strings "Head Type: %s"
 */
uint16_t tdr_menu_head_type(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = chan_ui_handle_menu_item();
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2DU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0xF0EU);
    acc = sprintf_b(mem_rd16(0xC337U, 0xA14U), mem_rd16(0xC337U, 0xA16U), acc, 0xC337U, acc, stack_seg);
    acc = (uint16_t)(mem_rd16(0xC337U, 0xA14U));
    hi_word = (uint16_t)(mem_rd16(0xC337U, 0xA16U));
    (void)hi_word;
    return acc;
}

/**
 * @brief Tdr/tdt step generator menu: Update touchscreen/softkey menu field (refresh)
 * @address C337:06C7 (phys 0xC3A37, 86 bytes)
 */
uint16_t tdr_menu_update_touch_field_refresh(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    acc = chan_ui_handle_operation();
    cur_val = (uint16_t)(acc);
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(0xC337U, 0xA18U)); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    cur_val = (uint16_t)(acc);
    cur_val = (uint16_t)((uint16_t)(cur_val) << ((1U) & 0x1FU));
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    state_val = (uint16_t)(acc);
    acc = (uint16_t)(7U);
    acc = common_dsy_send_packet(cur_val, acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0715;
    acc = (uint16_t)(7U);
    acc = common_dsy_send_packet(state_val, acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0715;
    acc = (uint16_t)(1U);
    goto L_0717;
L_0715:
    acc = (uint16_t)(0U);
L_0717:
    return acc;
}

/**
 * @brief Tdr/tdt step generator menu: Update touchscreen/softkey menu field (apply)
 * @address C337:071D (phys 0xC3A8D, 124 bytes)
 */
uint16_t tdr_menu_update_touch_field_apply(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    acc = chan_ui_handle_operation();
    cur_val = (uint16_t)(acc);
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(0xC337U, 0xA18U)); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    cur_val = (uint16_t)(acc);
    cur_val = (uint16_t)((uint16_t)(cur_val) << ((1U) & 0x1FU));
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    state_val = (uint16_t)(acc);
    acc = (uint16_t)(0x4DU);
    acc = common_dsy_send_packet(cur_val, acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0766;
    acc = (uint16_t)(0x4DU);
    acc = common_dsy_send_packet(state_val, acc);
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_078C;
L_0766:
    acc = (uint16_t)(0x2BU);
    acc = common_dsy_send_packet(cur_val, acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0791;
    acc = (uint16_t)(0x2BU);
    acc = common_dsy_send_packet(state_val, acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0791;
L_078C:
    acc = (uint16_t)(1U);
    goto L_0793;
L_0791:
    acc = (uint16_t)(0U);
L_0793:
    return acc;
}

/**
 * @brief Tdr/tdt step generator menu: Format display text (%^10s%^10s%^10s)
 * @address C337:0799 (phys 0xC3B09, 167 bytes)
 * @strings "%^10s%^10s%^10s", "%^10s%^10s"
 */
uint16_t tdr_menu_format_display_text(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    acc = chan_ui_handle_operation();
    loop_idx = (uint16_t)(acc);
    acc = (uint16_t)(0x4DU);
    acc = common_dsy_send_packet(loop_idx, acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_07C3;
    tmp_word = (uint16_t)(0xF1CU);
    goto L_07C8;
L_07C3:
    tmp_word = (uint16_t)(0xF24U);
L_07C8:
    state_val = (uint16_t)(0xC337U);
    acc = tdr_menu_update_touch_field_apply();
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_080E;
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(9U);
    acc = ui_fmt_format_float_val_reset(loop_idx, acc, acc, stack_seg);
    acc = (uint16_t)(0xF38U);
    acc = (uint16_t)(0xF28U);
    acc = sprintf_b(mem_rd16(0xC337U, 0xA14U), mem_rd16(0xC337U, 0xA16U), acc, 0xC337U, tmp_word, state_val, acc, 0xC337U, acc, hi_word);
    goto L_0830;
L_080E:
    acc = (uint16_t)(0xF4BU);
    acc = (uint16_t)(0xF40U);
    acc = sprintf_b(mem_rd16(0xC337U, 0xA14U), mem_rd16(0xC337U, 0xA16U), acc, 0xC337U, tmp_word, state_val, acc, 0xC337U);
L_0830:
    acc = (uint16_t)(mem_rd16(0xC337U, 0xA14U));
    hi_word = (uint16_t)(mem_rd16(0xC337U, 0xA16U));
    return acc;
}

/**
 * @brief Tdr/tdt step generator menu: Update touchscreen/softkey menu field (commit)
 * @address C337:0840 (phys 0xC3BB0, 20 bytes)
 */
uint16_t tdr_menu_update_touch_field_commit(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = ui_fmt_process_entry_reset(mode_arg);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Tdr/tdt step generator menu: handle 'Attenuation'
 * @address C337:0854 (phys 0xC3BC4, 195 bytes)
 * @strings "x%4E", "%4EdB", "Attenuation"
 */
uint16_t tdr_menu_attenuation(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    acc = chan_ui_process_entry_open();
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_08D3;
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = chan_ui_handle_operation();
    acc = (uint16_t)(0x1CU);
    acc = (uint16_t)(0x1DU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc);
    fpu_wait();
    fpu_push(fpu_rd_f32(stack_seg, (uint16_t)(frame_bp - 0x18U)));
    acc = fpu_push_double();
    acc = (uint16_t)(0xF53U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_b(acc, stack_seg, acc, 0xC337U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = chan_ui_handle_operation();
    acc = (uint16_t)(0x22U);
    acc = (uint16_t)(0x1DU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc);
    fpu_wait();
    fpu_push(fpu_rd_f32(stack_seg, (uint16_t)(frame_bp - 0x18U)));
    acc = fpu_push_double();
    acc = (uint16_t)(0xF58U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = sprintf_b(acc, stack_seg, acc, 0xC337U);
    goto L_08DC;
L_08D3:
    acc = (uint16_t)(0U);
    SET_LO(state_val, LO_BYTE(acc));
    /* cwde  */
    SET_LO(cur_val, LO_BYTE(acc));
L_08DC:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0xF84U);
    acc = (uint16_t)(0xF73U);
    acc = (uint16_t)(0xF5EU);
    acc = sprintf_b(mem_rd16(0xC337U, 0xA14U), mem_rd16(0xC337U, 0xA16U), acc, 0xC337U, acc, 0xC337U, acc, 0xC337U, acc, stack_seg, acc, stack_seg);
    acc = (uint16_t)(mem_rd16(0xC337U, 0xA14U));
    hi_word = (uint16_t)(mem_rd16(0xC337U, 0xA16U));
    (void)hi_word;
    return acc;
}

/**
 * @brief Tdr/tdt step generator menu: Update touchscreen/softkey menu field (sync)
 * @address C337:0917 (phys 0xC3C87, 21 bytes)
 */
uint16_t tdr_menu_update_touch_field_sync(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x6EU);
    acc = chan_ui_update_touch_field_refresh(acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Tdr/tdt step generator menu: handle 'Data'
 * @address C337:092C (phys 0xC3C9C, 94 bytes)
 * @strings "Data", "Random", "Repetetive"
 */
uint16_t tdr_menu_data(void)
{
    uint16_t acc = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = chan_ui_handle_operation();
    acc = (uint16_t)(0x23U);
    acc = (uint16_t)(0x1DU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc);
    acc = (uint16_t)(0xFC1U);
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_095E;
    acc = (uint16_t)(0xFAFU);
    goto L_0962;
L_095E:
    acc = (uint16_t)(0xFB6U);
L_0962:
    acc = (uint16_t)(0xFAAU);
    acc = (uint16_t)(0xFA5U);
    acc = (uint16_t)(0xF90U);
    acc = sprintf_b(mem_rd16(0xC337U, 0xA14U), mem_rd16(0xC337U, 0xA16U), acc, 0xC337U, acc, 0xC337U, acc, 0xC337U, acc, 0xC337U, 0xC337U, acc);
    return acc;
}

/**
 * @brief Tdr/tdt step generator menu: Update touchscreen/softkey menu field (flush)
 * @address C337:098A (phys 0xC3CFA, 138 bytes)
 */
uint16_t tdr_menu_update_touch_field_flush(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    uint16_t saved_val = 0U;
    uint16_t work_word = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x18U);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x17U);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)(entry_seg);
    state_val = (uint16_t)(acc);
    acc = (uint16_t)(saved_val);
    cur_val = (uint16_t)(acc);
    loop_idx = (uint16_t)(0x16CU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = (uint16_t)(saved_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(entry_seg));
    acc = (uint16_t)(0x23U);
    acc = (uint16_t)(0x1DU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(work_word) != (uint16_t)(0U)) goto L_09FC;
    tmp_word = (uint16_t)(1U);
    goto L_0A01;
L_09FC:
    tmp_word = (uint16_t)(0U);
L_0A01:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    return acc;
}

/**
 * @brief Tdr/tdt step generator menu: Process subsystem entry/record
 * @address C337:1060 (phys 0xC43D0, 60 bytes)
 */
uint16_t tdr_menu_process_entry(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC337U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    dst_off = (uint16_t)(mem_rd16(0xC337U, 0x58EU));
    data_seg = mem_rd16(0xC337U, (uint16_t)(0x58EU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) goto L_1094;
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0xAU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((uint16_t)(cur_val) != (uint16_t)(1U)) goto L_1094;
    acc = (uint16_t)(1U);
    goto L_1096;
L_1094:
    acc = (uint16_t)(0U);
L_1096:
    return acc;
}

/**
 * @brief Tdr/tdt step generator menu: Dispatch operation via switch jump table
 * @address C337:109C (phys 0xC440C, 59 bytes)
 */
uint16_t tdr_menu_dispatch_state(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC337U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(7U));
    if ((uint16_t)(acc) > (uint16_t)(3U)) goto L_10D3;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        default: break;
    }
    frame_bp = (uint16_t)(0U);
    mem_wr8(stack_seg, (uint16_t)(frame_bp + src_off), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off))) + (uint8_t)(HI_BYTE(acc))));
    if (1) goto L_10BB;
L_10BB:
    mem_wr8(data_seg, (uint16_t)(0U + 0x8EB0039U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(0U + 0x8EB0039U))) + (uint8_t)(HI_BYTE(base))));
    acc = (uint16_t)(0x3AU);
    goto L_10CA;
    acc = (uint16_t)(0x3BU);
L_10CA:
    acc = ui_fmt_process_entry_reset(acc);
L_10D3:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)dst_off;
    return acc;
}

/**
 * @brief Tdr/tdt step generator menu: Dispatch operation via switch jump table (init)
 * @address C337:10D7 (phys 0xC4447, 349 bytes)
 */
uint16_t tdr_menu_dispatch_state_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC337U;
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

    dst_off = (uint16_t)(mem_rd16(0xC337U, 0x58EU));
    data_seg = mem_rd16(0xC337U, (uint16_t)(0x58EU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    entry_seg = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = (uint16_t)(0x10U);
    acc = (uint16_t)(0x23U);
    acc = trampoline_b1_aae8_0009(acc, acc, entry_seg, acc, stack_seg);
    acc = (uint16_t)(saved_val);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(2U));
    if ((uint16_t)(acc) <= (uint16_t)(8U)) goto L_1116;
    goto L_1221;
L_1116:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        default: break;
    }
    mem_wr16(data_seg, (uint16_t)(base + src_off), (uint16_t)(rotl16((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off))), (uint8_t)(1U))));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + dst_off))));
    acc = (uint16_t)((uint16_t)(acc) ^ (uint16_t)(0x3D01U));
    count = (uint16_t)((uint16_t)(count) + (uint16_t)(acc));
    mem_wr16(stack_seg, (uint16_t)(frame_bp + 0x1U), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1U))) + (uint16_t)(frame_bp)));
    /* jp 0x112e */
    { uint16_t swap_tmp = (uint16_t)(mem_rd8(data_seg, (uint16_t)(base + dst_off))); mem_wr8(data_seg, (uint16_t)(base + dst_off), (uint8_t)(LO_BYTE(acc))); SET_LO(acc, swap_tmp); }
    SET_HI(base, 1U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = (uint16_t)(2U);
    acc = (uint16_t)(0x21U);
    acc = trampoline_b1_aae8_0009(acc, acc, saved_val, acc, stack_seg);
    if ((uint16_t)(work_word) != (uint16_t)(1U)) goto L_1156;
    state_val = (uint16_t)(0U);
    goto L_115B;
L_1156:
    state_val = (uint16_t)(1U);
L_115B:
    loop_idx = (uint16_t)(0x10CU);
    goto L_1221;
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = (uint16_t)(7U);
    acc = (uint16_t)(0x21U);
    acc = trampoline_b1_aae8_0009(acc, acc, saved_val, acc, stack_seg);
    if ((uint16_t)(work_word) != (uint16_t)(1U)) goto L_1188;
    state_val = (uint16_t)(0U);
    goto L_118D;
L_1188:
    state_val = (uint16_t)(1U);
L_118D:
    loop_idx = (uint16_t)(0x10EU);
    goto L_1221;
    loop_idx = (uint16_t)(0x11AU);
    goto L_1221;
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = (uint16_t)(6U);
    acc = (uint16_t)(0x21U);
    acc = trampoline_b1_aae8_0009(acc, acc, saved_val, acc, stack_seg);
    if ((uint16_t)(work_word) != (uint16_t)(0U)) goto L_11C2;
    state_val = (uint16_t)(1U);
    goto L_11C7;
L_11C2:
    state_val = (uint16_t)(0U);
L_11C7:
    loop_idx = (uint16_t)(0x110U);
    goto L_1221;
    loop_idx = (uint16_t)(0x34U);
    tmp_word = (uint16_t)(0x39U);
    goto L_1221;
    loop_idx = (uint16_t)(0x34U);
    tmp_word = (uint16_t)(0x3AU);
    goto L_1221;
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0x21U);
    acc = trampoline_b1_aae8_0009(acc, acc, saved_val, acc, stack_seg);
    if ((uint16_t)(work_word) != (uint16_t)(0U)) goto L_120B;
    state_val = (uint16_t)(1U);
    goto L_1210;
L_120B:
    state_val = (uint16_t)(0U);
L_1210:
    loop_idx = (uint16_t)(0x118U);
    goto L_1221;
    loop_idx = (uint16_t)(0x34U);
    tmp_word = (uint16_t)(0x3BU);
L_1221:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    return acc;
}

/**
 * @brief Tdr/tdt step generator menu: Format mode/state string via switch table
 * @address C337:1234 (phys 0xC45A4, 738 bytes)
 */
uint16_t tdr_menu_format_mode_switch(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC337U;
    uint16_t extra_seg = 0xC337U;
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

    dst_off = (uint16_t)(mem_rd16(0xC337U, 0x58EU));
    data_seg = mem_rd16(0xC337U, (uint16_t)(0x58EU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    tmp_word = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0x10U);
    acc = (uint16_t)(0x23U);
    acc = trampoline_b1_aae8_0009(acc, acc, tmp_word, acc, stack_seg);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(2U));
    if ((uint16_t)(acc) <= (uint16_t)(8U)) goto L_1270;
    goto L_1506;
L_1270:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        default: break;
    }
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + src_off))));
    mem_wr16(stack_seg, (uint16_t)(frame_bp + src_off), (uint16_t)(extra_seg));
    acc = (uint16_t)mem_cmp8(data_seg, src_off, extra_seg, dst_off, count);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xD9U));
    SET_HI(acc, (uint8_t)(HI_BYTE(acc)) + (uint8_t)(LO_BYTE(flags_arg)));
    frame_bp = (uint16_t)((uint16_t)(frame_bp) + (uint16_t)(stack_sp));
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + src_off))));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x68U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x16U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(2U);
    acc = (uint16_t)(0x21U);
    acc = trampoline_b1_aae8_0009(acc, acc, loop_idx, acc);
    if ((uint16_t)(entry_seg) != (uint16_t)(0U)) goto L_12B2;
    acc = (uint16_t)(0x7F6U);
    goto L_12B6;
L_12B2:
    acc = (uint16_t)(0x800U);
L_12B6:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_b(acc, stack_seg, acc, 0xC337U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x817U);
    acc = (uint16_t)(0x807U);
L_12D6:
    acc = sprintf_b(mem_rd16(0xC337U, 0x592U), mem_rd16(0xC337U, 0x594U), acc, 0xC337U, acc, 0xC337U, acc, acc, acc, stack_seg);
    goto L_1506;
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(7U);
    acc = (uint16_t)(0x21U);
    acc = trampoline_b1_aae8_0009(acc, acc, loop_idx, acc, stack_seg);
    if ((uint16_t)(entry_seg) != (uint16_t)(1U)) goto L_1313;
    acc = (uint16_t)(0x825U);
    goto L_1317;
L_1313:
    acc = (uint16_t)(0x829U);
L_1317:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_b(acc, stack_seg, acc, 0xC337U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x83CU);
    acc = (uint16_t)(0x82CU);
    goto L_12D6;
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(6U);
    acc = (uint16_t)(0x21U);
    acc = trampoline_b1_aae8_0009(acc, acc, loop_idx, acc, stack_seg);
    if ((uint16_t)(entry_seg) != (uint16_t)(0U)) goto L_1360;
    acc = (uint16_t)(0x845U);
    goto L_1364;
L_1360:
    acc = (uint16_t)(0x84EU);
L_1364:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_b(acc, stack_seg, acc, 0xC337U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x86DU);
    acc = (uint16_t)(0x867U);
    acc = (uint16_t)(0x857U);
    goto L_12D6;
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(6U);
    acc = (uint16_t)(0x21U);
    acc = trampoline_b1_aae8_0009(acc, acc, loop_idx, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = (uint16_t)(0x15U);
    acc = (uint16_t)(0x21U);
    acc = trampoline_b1_aae8_0009(acc, acc, loop_idx, acc, stack_seg);
    if ((uint16_t)(entry_seg) != (uint16_t)(0U)) goto L_13E1;
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0xECU)));
    acc = fpu_push_double(0xC337U, acc, 0xC337U, acc, 0xC337U, acc, stack_seg, 0xC337U, 0xC337U, acc, 0xC337U, acc, acc, acc, stack_seg, 0xC337U, 0xC337U);
    acc = (uint16_t)(0x872U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_b(acc, stack_seg, acc, 0xC337U);
    goto L_1437;
L_13E1:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(0x1CU);
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, loop_idx, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0x15U);
    acc = trampoline_b1_aae8_0009(acc, acc, entry_off, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0xECU)));
    acc = fpu_push_double(acc, stack_seg);
    acc = (uint16_t)(0x878U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_b(acc, stack_seg, acc, 0xC337U);
L_1437:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x88EU);
    acc = (uint16_t)(0x87DU);
    goto L_12D6;
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(5U);
    acc = (uint16_t)(0x21U);
    acc = trampoline_b1_aae8_0009(acc, acc, loop_idx, acc, stack_seg);
    acc = (uint16_t)(0x8AFU);
    acc = (uint16_t)(0x8A4U);
    acc = (uint16_t)(0x894U);
    goto L_14F3;
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0x21U);
    acc = trampoline_b1_aae8_0009(acc, acc, loop_idx, acc, stack_seg);
    if ((uint16_t)(entry_seg) != (uint16_t)(0U)) goto L_14A1;
    acc = (uint16_t)(0x8B6U);
    goto L_14A5;
L_14A1:
    acc = (uint16_t)(0x8B8U);
L_14A5:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_b(acc, stack_seg, acc, 0xC337U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x8CAU);
    acc = (uint16_t)(0x8BAU);
    goto L_12D6;
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(8U);
    acc = (uint16_t)(0x21U);
    acc = trampoline_b1_aae8_0009(acc, acc, loop_idx, acc, stack_seg);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x8E0U);
    acc = (uint16_t)(0x8D0U);
L_14F3:
    acc = sprintf_b(mem_rd16(0xC337U, 0x592U), mem_rd16(0xC337U, 0x594U), acc, 0xC337U, acc, 0xC337U, acc, acc, entry_seg);
L_1506:
    acc = (uint16_t)(mem_rd16(0xC337U, 0x592U));
    hi_word = (uint16_t)(mem_rd16(0xC337U, 0x594U));
    (void)hi_word;
    return acc;
}

/**
 * @brief Tdr/tdt step generator menu: Format display/output text string
 * @address C337:1516 (phys 0xC4886, 101 bytes)
 */
uint16_t tdr_menu_format_label_text(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2CU);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_154F;
    acc = (uint16_t)(0x90CU);
    acc = (uint16_t)(0x905U);
    acc = (uint16_t)(0x8FAU);
    acc = (uint16_t)(0x8EAU);
    goto L_1562;
L_154F:
    acc = (uint16_t)(0x933U);
    acc = (uint16_t)(0x92CU);
    acc = (uint16_t)(0x921U);
    acc = (uint16_t)(0x911U);
L_1562:
    acc = sprintf_b(mem_rd16(0xC337U, 0x592U), mem_rd16(0xC337U, 0x594U), acc, 0xC337U, acc, 0xC337U, acc, 0xC337U, acc, 0xC337U);
    return acc;
}

/**
 * @brief Tdr/tdt step generator menu: Execute subsystem operation
 * @address C337:157B (phys 0xC48EB, 115 bytes)
 */
uint16_t tdr_menu_handle_operation(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC337U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    dst_off = (uint16_t)(mem_rd16(0xC337U, 0x58EU));
    data_seg = mem_rd16(0xC337U, (uint16_t)(0x58EU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0x10U);
    acc = (uint16_t)(0x23U);
    acc = trampoline_b1_aae8_0009(acc, acc, cur_val, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(2U);
    acc = (uint16_t)(0x21U);
    acc = trampoline_b1_aae8_0009(acc, acc, state_val, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(7U);
    acc = (uint16_t)(0x21U);
    acc = trampoline_b1_aae8_0009(acc, acc, state_val, acc, stack_seg);
    if ((uint16_t)(tmp_word) != (uint16_t)(0U)) goto L_15E6;
    if ((uint16_t)(loop_idx) != (uint16_t)(1U)) goto L_15E6;
    acc = (uint16_t)(1U);
    goto L_15E8;
L_15E6:
    acc = (uint16_t)(0U);
L_15E8:
    return acc;
}

/**
 * @brief Main/window trace menu: Handle menu softkey/panel action
 * @address C4D5:0000 (phys 0xC4D50, 113 bytes)
 */
uint16_t win_menu_handle_menu_item(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC4D5U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    entry_off = (uint16_t)(0U);
    acc = win_menu_set_param_word_init();
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(8U));
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(8U);
L_001D:
    acc = (uint16_t)(state_val);
    if ((int16_t)(acc) >= (int16_t)(tmp_word)) goto L_004E;
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xAU);
    acc = trampoline_b1_aae8_0009(acc, acc, state_val, acc, stack_seg);
    if ((uint8_t)(LO_BYTE(loop_idx)) == (uint8_t)(0U)) goto L_0049;
    entry_off = (uint16_t)(1U);
    goto L_004E;
L_0049:
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
    goto L_001D;
L_004E:
    dst_off = (uint16_t)(mem_rd16(0xC4D5U, 0x7C0U));
    data_seg = mem_rd16(0xC4D5U, (uint16_t)(0x7C0U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    cur_val = (uint16_t)(acc);
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_0068;
    if ((uint16_t)(entry_off) != (uint16_t)(0U)) goto L_0068;
    acc = (uint16_t)(0U);
    goto L_006B;
L_0068:
    acc = (uint16_t)(1U);
L_006B:
    return acc;
}

/**
 * @brief Main/window trace menu: Dispatch operation via switch jump table
 * @address C4D5:0071 (phys 0xC4DC1, 448 bytes)
 */
uint16_t win_menu_dispatch_state(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC4D5U;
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

    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(4U));
    if ((uint16_t)(acc) <= (uint16_t)(4U)) goto L_0087;
    goto L_0228;
L_0087:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 1U: goto L_00C6;
        case 2U: goto L_0109;
        case 3U: goto L_0188;
        case 4U: goto L_01E4;
        default: break;
    }
    acc = rom_far_call(0x0900U, 0xC600U);
    mem_wr16(data_seg, (uint16_t)(base + src_off - 0x1BFFU), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off - 0x1BFFU))) + (uint16_t)(count)));
    mem_wr16(data_seg, 0x3EC5U, (uint16_t)((uint16_t)(mem_rd16(data_seg, 0x3EC5U)) + (uint16_t)(frame_bp)));
    mem_wr8(data_seg, base, (uint8_t)(rotl8((uint8_t)(mem_rd8(data_seg, base)), (uint8_t)(0x8BU))));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x4689U));
    if ((uint16_t)(state_val) == (uint16_t)(0U)) goto L_00B6;
    dst_off = (uint16_t)(mem_rd16(0xC4D5U, 0x7C4U));
    data_seg = mem_rd16(0xC4D5U, (uint16_t)(0x7C4U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(0xFFFFU)) goto L_00BE;
L_00B6:
    cur_val = (uint16_t)(0U);
    goto L_0228;
L_00BE:
    cur_val = (uint16_t)(1U);
    goto L_0228;
L_00C6:
    dst_off = (uint16_t)(mem_rd16(0xC4D5U, 0x7C0U));
    data_seg = mem_rd16(0xC4D5U, (uint16_t)(0x7C0U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    state_val = (uint16_t)(acc);
    if ((uint16_t)(state_val) == (uint16_t)(0U)) goto L_00B6;
    dst_off = (uint16_t)(mem_rd16(0xC4D5U, 0x7C4U));
    data_seg = mem_rd16(0xC4D5U, (uint16_t)(0x7C4U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) goto L_00B6;
    acc = (uint16_t)(0U);
    acc = ui_fmt_process_entry_init(acc);
    loop_idx = (uint16_t)(acc);
    acc = win_menu_set_param_word_init();
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(8U));
    tmp_word = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0xC4D5U, 0x7C4U));
    data_seg = mem_rd16(0xC4D5U, (uint16_t)(0x7C4U + 2U));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(loop_idx));
    if ((int16_t)(acc) >= (int16_t)(mem_rd16(data_seg, dst_off))) goto L_00BE;
    goto L_00B6;
L_0109:
    acc = (uint16_t)(0U);
    acc = ui_fmt_process_entry_init(acc);
    state_val = (uint16_t)(acc);
    tmp_word = (uint16_t)(0U);
    acc = win_menu_set_param_word_init();
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(0U);
L_0129:
    acc = (uint16_t)(loop_idx);
    if ((int16_t)(acc) >= (int16_t)(entry_off)) goto L_016E;
    dst_off = (uint16_t)(loop_idx);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC4D5U, 0x7C8U)));
    data_seg = (uint16_t)(mem_rd16(0xC4D5U, 0x7CAU));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_0169;
    acc = (uint16_t)((uint16_t)(uintptr_t)&match_flag);
    acc = (uint16_t)(loop_idx);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(8U));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xAU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint8_t)(LO_BYTE(match_flag)) == (uint8_t)(0U)) goto L_0169;
    tmp_word = (uint16_t)((uint16_t)(tmp_word) + 1U);
L_0169:
    loop_idx = (uint16_t)((uint16_t)(loop_idx) + 1U);
    goto L_0129;
L_016E:
    acc = (uint16_t)(8U);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(state_val));
    if ((int16_t)(acc) >= (int16_t)(tmp_word)) goto L_017C;
    goto L_00B6;
L_017C:
    if ((int16_t)(tmp_word) > (int16_t)(0U)) goto L_0185;
    goto L_00B6;
L_0185:
    goto L_00BE;
L_0188:
    cur_val = (uint16_t)(0U);
    acc = win_menu_set_param_word_init();
    work_word = (uint16_t)(acc);
    saved_val = (uint16_t)(0U);
L_019A:
    acc = (uint16_t)(saved_val);
    if ((int16_t)(acc) < (int16_t)(work_word)) goto L_01A5;
    goto L_0228;
L_01A5:
    dst_off = (uint16_t)(saved_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC4D5U, 0x7C8U)));
    data_seg = (uint16_t)(mem_rd16(0xC4D5U, 0x7CAU));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_01DF;
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(saved_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(8U));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xAU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint8_t)(LO_BYTE(entry_seg)) == (uint8_t)(0U)) goto L_01DF;
    cur_val = (uint16_t)(1U);
L_01DF:
    saved_val = (uint16_t)((uint16_t)(saved_val) + 1U);
    goto L_019A;
L_01E4:
    cur_val = (uint16_t)(0U);
    acc = win_menu_set_param_word_init();
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(8U));
    work_word = (uint16_t)(acc);
    saved_val = (uint16_t)(8U);
L_01F9:
    acc = (uint16_t)(saved_val);
    if ((int16_t)(acc) >= (int16_t)(work_word)) goto L_0228;
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xAU);
    acc = trampoline_b1_aae8_0009(acc, acc, saved_val, acc, stack_seg);
    if ((uint8_t)(LO_BYTE(entry_seg)) == (uint8_t)(0U)) goto L_0223;
    cur_val = (uint16_t)(1U);
L_0223:
    saved_val = (uint16_t)((uint16_t)(saved_val) + 1U);
    goto L_01F9;
L_0228:
    acc = (uint16_t)(cur_val);
    return acc;
}

/**
 * @brief Main/window trace menu: Process subsystem entry/record
 * @address C4D5:0231 (phys 0xC4F81, 66 bytes)
 */
uint16_t win_menu_process_entry(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC4D5U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    dst_off = (uint16_t)(mem_rd16(0xC4D5U, 0x7CCU));
    data_seg = mem_rd16(0xC4D5U, (uint16_t)(0x7CCU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((int16_t)(acc) <= (int16_t)(1U)) goto L_026A;
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(8U));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xAU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint8_t)(LO_BYTE(cur_val)) != (uint8_t)(0U)) goto L_026A;
    acc = (uint16_t)(0U);
    goto L_026D;
L_026A:
    acc = (uint16_t)(1U);
L_026D:
    return acc;
}

/**
 * @brief Main/window trace menu: Update compact parameter/status word
 * @address C4D5:0273 (phys 0xC4FC3, 26 bytes)
 */
uint16_t win_menu_set_param_word(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC4D5U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC4D5U, 0x7C8U)));
    data_seg = (uint16_t)(mem_rd16(0xC4D5U, 0x7CAU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Main/window trace menu: Update compact parameter/status word (init)
 * @address C4D5:028D (phys 0xC4FDD, 19 bytes)
 */
uint16_t win_menu_set_param_word_init(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC4D5U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xC4D5U, 0x7D0U));
    data_seg = mem_rd16(0xC4D5U, (uint16_t)(0x7D0U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(8U));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Main/window trace menu: handle 'Main'
 * @address C4D5:02A0 (phys 0xC4FF0, 260 bytes)
 * @strings "Main", "Window", "Trace Desc"
 */
uint16_t win_menu_main(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    mode_arg = (uint16_t)((uint16_t)(mode_arg) + (uint16_t)(8U));
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)(0x976U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_b(acc, stack_seg, acc, 0xC4D5U, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xAU);
    acc = trampoline_b1_aae8_0009(acc, acc, mode_arg, acc, stack_seg);
    if ((uint8_t)(LO_BYTE(loop_idx)) != (uint8_t)(0U)) goto L_030B;
    acc = (uint16_t)(0x979U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = sprintf_b(acc, stack_seg, acc, 0xC4D5U);
    acc = (uint16_t)(0x984U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = sprintf_b(acc, stack_seg, acc, 0xC4D5U);
    goto L_0367;
L_030B:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0xAU);
    acc = trampoline_b1_aae8_0009(acc, acc, mode_arg, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0x98FU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = sprintf_b(acc, stack_seg, acc, 0xC4D5U, acc, stack_seg);
    if ((uint16_t)(entry_off) != (uint16_t)(0U)) goto L_034F;
    acc = (uint16_t)(0x995U);
    acc = (uint16_t)(0x992U);
    goto L_0358;
L_034F:
    acc = (uint16_t)(0x99DU);
    acc = (uint16_t)(0x99AU);
L_0358:
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = sprintf_b(acc, stack_seg, acc, 0xC4D5U, acc, 0xC4D5U);
L_0367:
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x9BEU);
    acc = (uint16_t)(0x9A4U);
    acc = sprintf_b(mem_rd16(0xC4D5U, 0x7D4U), mem_rd16(0xC4D5U, 0x7D6U), acc, 0xC4D5U, acc, 0xC4D5U, acc, stack_seg, acc, stack_seg, acc, stack_seg);
    acc = (uint16_t)(mem_rd16(0xC4D5U, 0x7D4U));
    hi_word = (uint16_t)(mem_rd16(0xC4D5U, 0x7D6U));
    (void)hi_word;
    return acc;
}

/**
 * @brief Main/window trace menu: handle 'Tra'
 * @address C4D5:03A4 (phys 0xC50F4, 259 bytes)
 * @strings "Tra", "%4s%d%3s", "%4s%d"
 */
uint16_t win_menu_tra(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC4D5U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    acc = (uint16_t)(mode_arg);
    if ((uint16_t)(acc) == (uint16_t)(4U)) goto L_03C0;
    if ((uint16_t)(acc) != (uint16_t)(5U)) goto L_03BD;
    goto L_0476;
L_03BD:
    goto L_0497;
L_03C0:
    dst_off = (uint16_t)(mem_rd16(0xC4D5U, 0x7C0U));
    data_seg = mem_rd16(0xC4D5U, (uint16_t)(0x7C0U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    tmp_word = (uint16_t)(acc);
    if ((uint16_t)(tmp_word) == (uint16_t)(0U)) goto L_03DE;
    dst_off = (uint16_t)(mem_rd16(0xC4D5U, 0x7C4U));
    data_seg = mem_rd16(0xC4D5U, (uint16_t)(0x7C4U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(0xFFFFU)) goto L_0405;
L_03DE:
    acc = (uint16_t)(0x9C9U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_b(acc, stack_seg, acc, 0xC4D5U);
    acc = (uint16_t)(0x9D4U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = sprintf_b(acc, stack_seg, acc, 0xC4D5U);
    goto L_0448;
L_0405:
    acc = (uint16_t)(0x9EDU);
    acc = (uint16_t)(tmp_word);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)(0x9E8U);
    acc = (uint16_t)(0x9DFU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_b(acc, stack_seg, acc, 0xC4D5U, acc, 0xC4D5U, acc, acc, 0xC4D5U);
    dst_off = (uint16_t)(mem_rd16(0xC4D5U, 0x7C4U));
    data_seg = mem_rd16(0xC4D5U, (uint16_t)(0x7C4U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)(0x9F7U);
    acc = (uint16_t)(0x9F1U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = sprintf_b(acc, stack_seg, acc, 0xC4D5U, acc, 0xC4D5U, acc);
L_0448:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0xA1BU);
    acc = (uint16_t)(0xA10U);
    acc = (uint16_t)(0x9FCU);
    acc = sprintf_b(mem_rd16(0xC4D5U, 0x7D4U), mem_rd16(0xC4D5U, 0x7D6U), acc, 0xC4D5U, acc, 0xC4D5U, acc, 0xC4D5U, acc, stack_seg, acc, stack_seg);
    goto L_0497;
L_0476:
    acc = (uint16_t)(0xA33U);
    acc = (uint16_t)(0xA2AU);
    acc = (uint16_t)(0xA20U);
    acc = sprintf_b(mem_rd16(0xC4D5U, 0x7D4U), mem_rd16(0xC4D5U, 0x7D6U), acc, 0xC4D5U, acc, 0xC4D5U, acc, 0xC4D5U);
L_0497:
    acc = (uint16_t)(mem_rd16(0xC4D5U, 0x7D4U));
    hi_word = (uint16_t)(mem_rd16(0xC4D5U, 0x7D6U));
    (void)hi_word;
    return acc;
}

/**
 * @brief Main/window trace menu: Update touchscreen/softkey menu field
 * @address C4D5:04A7 (phys 0xC51F7, 116 bytes)
 */
uint16_t win_menu_update_touch_field(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC4D5U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    dst_off = (uint16_t)(mem_rd16(0xC4D5U, 0x7CCU));
    data_seg = mem_rd16(0xC4D5U, (uint16_t)(0x7CCU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    acc = win_menu_set_param_word_init();
    cur_val = (uint16_t)(acc);
    src_off = (uint16_t)(0U);
L_04C2:
    if ((int16_t)(src_off) >= (int16_t)(cur_val)) goto L_04E7;
    dst_off = (uint16_t)(src_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC4D5U, 0x7C8U)));
    data_seg = (uint16_t)(mem_rd16(0xC4D5U, 0x7CAU));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_04E4;
    dst_off = (uint16_t)(mem_rd16(0xC4D5U, 0x7CCU));
    data_seg = mem_rd16(0xC4D5U, (uint16_t)(0x7CCU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
    state_val = (uint16_t)(src_off);
L_04E4:
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_04C2;
L_04E7:
    loop_idx = (uint16_t)(0x12BU);
    dst_off = (uint16_t)(mem_rd16(0xC4D5U, 0x7CCU));
    data_seg = mem_rd16(0xC4D5U, (uint16_t)(0x7CCU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(1U)) goto L_04FF;
    tmp_word = (uint16_t)(0xFFFFU);
    goto L_0508;
L_04FF:
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(8U));
    tmp_word = (uint16_t)(acc);
L_0508:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)tmp_word;
    (void)loop_idx;
    return acc;
}

/**
 * @brief Main/window trace menu: Handle menu softkey/panel action (init)
 * @address C4D5:051B (phys 0xC526B, 122 bytes)
 */
uint16_t win_menu_handle_menu_item_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC4D5U;
    uint16_t cur_val = 0U;

    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC4D5U, 0x7C8U)));
    data_seg = (uint16_t)(mem_rd16(0xC4D5U, 0x7CAU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0547;
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC4D5U, 0x7C8U)));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    goto L_058A;
L_0547:
    dst_off = (uint16_t)(mem_rd16(0xC4D5U, 0x7CCU));
    data_seg = mem_rd16(0xC4D5U, (uint16_t)(0x7CCU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((int16_t)(acc) > (int16_t)(1U)) goto L_0577;
    acc = win_menu_set_param_word_init();
    cur_val = (uint16_t)(acc);
    src_off = (uint16_t)(0U);
L_055D:
    if ((int16_t)(src_off) >= (int16_t)(cur_val)) goto L_0577;
    dst_off = (uint16_t)(src_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC4D5U, 0x7C8U)));
    data_seg = (uint16_t)(mem_rd16(0xC4D5U, 0x7CAU));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_055D;
L_0577:
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC4D5U, 0x7C8U)));
    data_seg = (uint16_t)(mem_rd16(0xC4D5U, 0x7CAU));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
L_058A:
    acc = win_menu_update_touch_field();
    return acc;
}

/**
 * @brief Main/window trace menu: Update touchscreen/softkey menu field (init)
 * @address C4D5:0595 (phys 0xC52E5, 84 bytes)
 */
uint16_t win_menu_update_touch_field_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC4D5U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    acc = (uint16_t)(mode_arg);
    if ((uint16_t)(acc) == (uint16_t)(4U)) goto L_05AC;
    if ((uint16_t)(acc) == (uint16_t)(5U)) goto L_05C7;
    goto L_05D6;
L_05AC:
    dst_off = (uint16_t)(mem_rd16(0xC4D5U, 0x7C4U));
    data_seg = mem_rd16(0xC4D5U, (uint16_t)(0x7C4U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    cur_val = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0xC4D5U, 0x7C0U));
    data_seg = mem_rd16(0xC4D5U, (uint16_t)(0x7C0U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    state_val = (uint16_t)(acc);
    tmp_word = (uint16_t)(0x12FU);
    goto L_05D6;
L_05C7:
    dst_off = (uint16_t)(mem_rd16(0xC4D5U, 0x7C4U));
    data_seg = mem_rd16(0xC4D5U, (uint16_t)(0x7C4U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    state_val = (uint16_t)(acc);
    tmp_word = (uint16_t)(0x12DU);
L_05D6:
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    return acc;
}

/**
 * @brief Main/window trace menu: Handle menu softkey/panel action (reset)
 * @address C4D5:05E9 (phys 0xC5339, 123 bytes)
 */
uint16_t win_menu_handle_menu_item_reset(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC4D5U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    acc = win_menu_set_param_word_init();
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(8U));
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(8U);
L_0601:
    acc = (uint16_t)(state_val);
    if ((int16_t)(acc) >= (int16_t)(tmp_word)) goto L_0659;
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xAU);
    acc = trampoline_b1_aae8_0009(acc, acc, state_val, acc, stack_seg);
    if ((uint8_t)(LO_BYTE(cur_val)) == (uint8_t)(0U)) goto L_063E;
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) - (uint16_t)(8U));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC4D5U, 0x7C8U)));
    data_seg = (uint16_t)(mem_rd16(0xC4D5U, 0x7CAU));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    goto L_0654;
L_063E:
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) - (uint16_t)(8U));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC4D5U, 0x7C8U)));
    data_seg = (uint16_t)(mem_rd16(0xC4D5U, 0x7CAU));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
L_0654:
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
    goto L_0601;
L_0659:
    acc = win_menu_update_touch_field();
    return acc;
}

/**
 * @brief Main/window trace menu: Update touchscreen/softkey menu field (reset)
 * @address C4D5:0664 (phys 0xC53B4, 124 bytes)
 */
uint16_t win_menu_update_touch_field_reset(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC4D5U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;

    entry_off = (uint16_t)(0x132U);
    acc = win_menu_set_param_word_init();
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(0U);
L_0680:
    acc = (uint16_t)(state_val);
    if ((int16_t)(acc) >= (int16_t)(tmp_word)) goto L_06DA;
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC4D5U, 0x7C8U)));
    data_seg = (uint16_t)(mem_rd16(0xC4D5U, 0x7CAU));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_06D5;
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(8U));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xAU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint8_t)(LO_BYTE(cur_val)) == (uint8_t)(0U)) goto L_06D5;
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(8U));
    loop_idx = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
L_06D5:
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
    goto L_0680;
L_06DA:
    (void)loop_idx;
    (void)entry_off;
    return acc;
}

/**
 * @brief Main/window trace menu: Update touchscreen/softkey menu field (setup)
 * @address C4D5:06E0 (phys 0xC5430, 124 bytes)
 */
uint16_t win_menu_update_touch_field_setup(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC4D5U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;

    entry_off = (uint16_t)(0x130U);
    acc = win_menu_set_param_word_init();
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(0U);
L_06FC:
    acc = (uint16_t)(state_val);
    if ((int16_t)(acc) >= (int16_t)(tmp_word)) goto L_0756;
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC4D5U, 0x7C8U)));
    data_seg = (uint16_t)(mem_rd16(0xC4D5U, 0x7CAU));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_0751;
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(8U));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xAU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint8_t)(LO_BYTE(cur_val)) == (uint8_t)(0U)) goto L_0751;
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(8U));
    loop_idx = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
L_0751:
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
    goto L_06FC;
L_0756:
    (void)loop_idx;
    (void)entry_off;
    return acc;
}

/**
 * @brief Main/window trace menu: Handle menu softkey/panel action (setup)
 * @address C4D5:075C (phys 0xC54AC, 100 bytes)
 */
uint16_t win_menu_handle_menu_item_setup(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC4D5U;
    uint16_t cur_val = 0U;

    acc = win_menu_set_param_word_init();
    cur_val = (uint16_t)(acc);
    src_off = (uint16_t)(0U);
L_076C:
    if ((int16_t)(src_off) >= (int16_t)(cur_val)) goto L_0786;
    dst_off = (uint16_t)(src_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC4D5U, 0x7C8U)));
    data_seg = (uint16_t)(mem_rd16(0xC4D5U, 0x7CAU));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_076C;
L_0786:
    dst_off = (uint16_t)(mem_rd16(0xC4D5U, 0x7CCU));
    data_seg = mem_rd16(0xC4D5U, (uint16_t)(0x7CCU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0xC4D5U, 0x7C4U));
    data_seg = mem_rd16(0xC4D5U, (uint16_t)(0x7C4U + 2U));
    if ((int16_t)(mem_rd16(data_seg, dst_off)) >= (int16_t)(0U)) goto L_07A0;
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((int16_t)(acc) >= (int16_t)(cur_val)) goto L_07BA;
L_07A0:
    base = (uint16_t)(mem_rd16(0xC4D5U, 0x7C4U));
    data_seg = mem_rd16(0xC4D5U, (uint16_t)(0x7C4U + 2U));
    dst_off = (uint16_t)(mem_rd16(data_seg, base));
    dst_off = (uint16_t)((uint16_t)(dst_off) - (uint16_t)(8U));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC4D5U, 0x7C8U)));
    data_seg = (uint16_t)(mem_rd16(0xC4D5U, 0x7CAU));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
L_07BA:
    return acc;
}

/**
 * @brief Main/window trace menu: Update touchscreen/softkey menu field (config)
 * @address C4D5:0AA0 (phys 0xC57F0, 32 bytes)
 */
uint16_t win_menu_update_touch_field_config(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0U);
    acc = ui_fmt_process_entry_init(acc);
    if ((int16_t)(acc) < (int16_t)(2U)) goto L_0ABA;
    acc = (uint16_t)(1U);
    goto L_0ABC;
L_0ABA:
    acc = (uint16_t)(0U);
L_0ABC:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Main/window trace menu: Execute subsystem operation
 * @address C4D5:0AC0 (phys 0xC5810, 164 bytes)
 */
uint16_t win_menu_handle_operation(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC4D5U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    dst_off = (uint16_t)(mem_rd16(0xC4D5U, 0x89CU));
    data_seg = mem_rd16(0xC4D5U, (uint16_t)(0x89CU + 2U));
    if ((int16_t)(mem_rd16(data_seg, dst_off)) >= (int16_t)(0U)) goto L_0AD5;
    goto L_0B5C;
L_0AD5:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x12U);
    acc = (uint16_t)(0x23U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((uint16_t)(cur_val) != (uint16_t)(1U)) goto L_0B5C;
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x29U);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(tmp_word) != (uint16_t)(3U)) goto L_0B21;
    dst_off = (uint16_t)(mem_rd16(0xC4D5U, 0x89CU));
    data_seg = mem_rd16(0xC4D5U, (uint16_t)(0x89CU + 2U));
    acc = common_rom_fad2_00d3_fn(mem_rd16(data_seg, dst_off));
    goto L_0B5E;
L_0B21:
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0xEU);
    acc = (uint16_t)(1U);
    acc = trampoline_b1_aae8_0009(acc, acc, mode_arg, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, loop_idx, acc, stack_seg);
    if ((uint16_t)(state_val) == (uint16_t)(1U)) goto L_0B5C;
    acc = (uint16_t)(1U);
    goto L_0B5E;
L_0B5C:
    acc = (uint16_t)(0U);
L_0B5E:
    return acc;
}

/**
 * @brief Main/window trace menu: Process subsystem entry/record (init)
 * @address C4D5:0B64 (phys 0xC58B4, 60 bytes)
 */
uint16_t win_menu_process_entry_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC4D5U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    dst_off = (uint16_t)(mem_rd16(0xC4D5U, 0x89CU));
    data_seg = mem_rd16(0xC4D5U, (uint16_t)(0x89CU + 2U));
    if ((int16_t)(mem_rd16(data_seg, dst_off)) < (int16_t)(0U)) goto L_0B98;
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0x12U);
    acc = (uint16_t)(0x23U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    acc = (uint16_t)(mode_arg);
    if ((uint16_t)(acc) != (uint16_t)(cur_val)) goto L_0B98;
    acc = (uint16_t)(1U);
    goto L_0B9A;
L_0B98:
    acc = (uint16_t)(0U);
L_0B9A:
    return acc;
}

/**
 * @brief Main/window trace menu: Execute subsystem operation (init)
 * @address C4D5:0BA0 (phys 0xC58F0, 97 bytes)
 */
uint16_t win_menu_handle_operation_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC4D5U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    dst_off = (uint16_t)(mem_rd16(0xC4D5U, 0x89CU));
    data_seg = mem_rd16(0xC4D5U, (uint16_t)(0x89CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    cur_val = (uint16_t)(acc);
    if ((int16_t)(acc) < (int16_t)(0U)) goto L_0BF9;
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0xEU);
    acc = (uint16_t)(1U);
    acc = trampoline_b1_aae8_0009(acc, acc, mode_arg, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(5U);
    acc = (uint16_t)(0x23U);
    acc = trampoline_b1_aae8_0009(acc, acc, cur_val, acc, stack_seg);
    acc = (uint16_t)(state_val);
    if ((uint16_t)(acc) != (uint16_t)(tmp_word)) goto L_0BF9;
    if ((int16_t)(state_val) < (int16_t)(0U)) goto L_0BF9;
    acc = (uint16_t)(1U);
    goto L_0BFB;
L_0BF9:
    acc = (uint16_t)(0U);
L_0BFB:
    return acc;
}

/**
 * @brief Main/window trace menu: Update touchscreen/softkey menu field (open)
 * @address C4D5:0C01 (phys 0xC5951, 38 bytes)
 */
uint16_t win_menu_update_touch_field_open(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    if ((uint16_t)(mode_arg) != (uint16_t)(1U)) goto L_0C20;
    acc = (uint16_t)(0U);
    acc = ui_fmt_process_entry_init(acc);
    if ((int16_t)(acc) >= (int16_t)(2U)) goto L_0C20;
    acc = (uint16_t)(0U);
    goto L_0C23;
L_0C20:
    acc = (uint16_t)(1U);
L_0C23:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Main/window trace menu: Update touchscreen/softkey menu field (close)
 * @address C4D5:0C27 (phys 0xC5977, 20 bytes)
 */
uint16_t win_menu_update_touch_field_close(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0U);
    acc = ui_fmt_process_entry_init(acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Main/window trace menu: Format display/output text string
 * @address C4D5:0C3B (phys 0xC598B, 113 bytes)
 */
uint16_t win_menu_format_label_text(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0xEU);
    acc = (uint16_t)(1U);
    acc = trampoline_b1_aae8_0009(acc, acc, mode_arg, acc, stack_seg);
    if ((int16_t)(cur_val) < (int16_t)(0U)) goto L_0C76;
    acc = ui_fmt_trace(mem_rd16(0xC4D5U, 0x8A0U));
    goto L_0C9C;
L_0C76:
    acc = (uint16_t)(0xF04U);
    acc = (uint16_t)(0xF02U);
    acc = (uint16_t)(0xEFCU);
    acc = (uint16_t)(0xEECU);
    acc = sprintf_b(mem_rd16(0xC4D5U, 0x8A0U), mem_rd16(0xC4D5U, 0x8A2U), acc, 0xC4D5U, acc, 0xC4D5U, acc, 0xC4D5U, acc, 0xC4D5U);
L_0C9C:
    acc = (uint16_t)(mem_rd16(0xC4D5U, 0x8A0U));
    hi_word = (uint16_t)(mem_rd16(0xC4D5U, 0x8A2U));
    (void)hi_word;
    return acc;
}

/**
 * @brief Main/window trace menu: Update touchscreen/softkey menu field (start)
 * @address C4D5:0CAC (phys 0xC59FC, 61 bytes)
 */
uint16_t win_menu_update_touch_field_start(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    tmp_word = (uint16_t)(0x5BU);
    acc = (uint16_t)(mode_arg);
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    tmp_word = (uint16_t)(0x34U);
    state_val = (uint16_t)(5U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    return acc;
}

/**
 * @brief Main/window trace menu: Update touchscreen/softkey menu field (stop)
 * @address C4D5:0CE9 (phys 0xC5A39, 92 bytes)
 */
uint16_t win_menu_update_touch_field_stop(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0xEU);
    acc = (uint16_t)(1U);
    acc = trampoline_b1_aae8_0009(acc, acc, mode_arg, acc, stack_seg);
    if ((int16_t)(cur_val) < (int16_t)(0U)) goto L_0D3F;
    loop_idx = (uint16_t)(0x6BU);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    state_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    loop_idx = (uint16_t)(0x5BU);
    tmp_word = (uint16_t)(1U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
L_0D3F:
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    return acc;
}

/**
 * @brief Main/window trace menu: Update touchscreen/softkey menu field (update)
 * @address C4D5:0D45 (phys 0xC5A95, 37 bytes)
 */
uint16_t win_menu_update_touch_field_update(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    state_val = (uint16_t)(0x59U);
    cur_val = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Main/window trace menu: Update touchscreen/softkey menu field (refresh)
 * @address C4D5:0D6A (phys 0xC5ABA, 37 bytes)
 */
uint16_t win_menu_update_touch_field_refresh(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    state_val = (uint16_t)(0x59U);
    cur_val = (uint16_t)(1U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Main/window trace menu: Execute extended subsystem routine
 * @address C4D5:0D8F (phys 0xC5ADF, 412 bytes)
 */
uint16_t win_menu_exec_routine(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC4D5U;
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

    loop_idx = (uint16_t)(3U);
    work_word = (uint16_t)(0x8E8U);
    saved_val = (uint16_t)(0xC4D5U);
    acc = common_dsy_sync_frame();
    if ((uint16_t)(acc) == (uint16_t)(7U)) goto L_0DB3;
    acc = (uint16_t)(0U);
    goto L_0F25;
L_0DB3:
    dst_off = (uint16_t)(mem_rd16(0xC4D5U, 0x8A4U));
    data_seg = mem_rd16(0xC4D5U, (uint16_t)(0x8A4U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_0DC9;
    dst_off = (uint16_t)(mem_rd16(0xC4D5U, 0x8A8U));
    data_seg = mem_rd16(0xC4D5U, (uint16_t)(0x8A8U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    entry_seg = (uint16_t)(acc);
    goto L_0DE1;
L_0DC9:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xDU);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
L_0DE1:
    dst_off = (uint16_t)(mem_rd16(0xC4D5U, 0x89CU));
    data_seg = mem_rd16(0xC4D5U, (uint16_t)(0x89CU + 2U));
    if ((int16_t)(mem_rd16(data_seg, dst_off)) >= (int16_t)(0U)) goto L_0DEE;
    goto L_0E75;
L_0DEE:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0x2DU);
    acc = (uint16_t)(0x23U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((uint16_t)(entry_seg) == (uint16_t)(0U)) goto L_0E7A;
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    dst_off = (uint16_t)(mem_rd16(0xC4D5U, 0x89CU));
    data_seg = mem_rd16(0xC4D5U, (uint16_t)(0x89CU + 2U));
    acc = (uint16_t)(0x12U);
    acc = (uint16_t)(0x23U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    dst_off = (uint16_t)(mem_rd16(0xC4D5U, 0x89CU));
    data_seg = mem_rd16(0xC4D5U, (uint16_t)(0x89CU + 2U));
    acc = (uint16_t)(1U);
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, dst_off), acc, stack_seg);
    if ((uint16_t)(entry_off) != (uint16_t)(1U)) goto L_0E62;
    dst_off = (uint16_t)(loop_idx);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xC4D5U, (uint16_t)(dst_off + 0x988U)));
    hi_word = (uint16_t)(mem_rd16(0xC4D5U, (uint16_t)(dst_off + 0x98AU)));
L_0E5A:
    work_word = (uint16_t)(acc);
    saved_val = (uint16_t)(hi_word);
    goto L_0E7A;
L_0E62:
    dst_off = (uint16_t)(loop_idx);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xC4D5U, (uint16_t)(dst_off + 0x998U)));
    hi_word = (uint16_t)(mem_rd16(0xC4D5U, (uint16_t)(dst_off + 0x99AU)));
    goto L_0E5A;
L_0E75:
    state_val = (uint16_t)(7U);
L_0E7A:
    cur_val = (uint16_t)(0U);
L_0E7F:
    if ((int16_t)(cur_val) >= (int16_t)(0x22U)) goto L_0E9D;
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC4D5U, 0x8ACU)));
    data_seg = (uint16_t)(mem_rd16(0xC4D5U, 0x8AEU));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_0E7F;
L_0E9D:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x10U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x10U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((int16_t)(acc) <= (int16_t)(0xFFFFU)) goto L_0EC2;
    src_off = (uint16_t)(work_word);
    work_word = (uint16_t)((uint16_t)(work_word) + (uint16_t)(2U));
    dst_off = (uint16_t)(mem_rd16(data_seg, src_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC4D5U, 0x8ACU)));
    data_seg = (uint16_t)(mem_rd16(0xC4D5U, 0x8AEU));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    goto L_0E9D;
L_0EC2:
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x29U);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(state_val) == (uint16_t)(7U)) goto L_0EEF;
    dst_off = (uint16_t)(mem_rd16(0xC4D5U, 0x8ACU));
    data_seg = mem_rd16(0xC4D5U, (uint16_t)(0x8ACU + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2AU), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x22U), (uint16_t)(0U));
L_0EEF:
    if ((uint16_t)(tmp_word) != (uint16_t)(2U)) goto L_0F22;
    dst_off = (uint16_t)(mem_rd16(0xC4D5U, 0x8ACU));
    data_seg = mem_rd16(0xC4D5U, (uint16_t)(0x8ACU + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x10U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x12U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x16U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x18U), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1AU), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x14U), (uint16_t)(0U));
L_0F22:
    acc = (uint16_t)(1U);
L_0F25:
    (void)saved_val;
    return acc;
}

/**
 * @brief Main/window trace menu: Update compact parameter/status word (reset)
 * @address C4D5:0F2B (phys 0xC5C7B, 26 bytes)
 */
uint16_t win_menu_set_param_word_reset(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC4D5U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC4D5U, 0x8ACU)));
    data_seg = (uint16_t)(mem_rd16(0xC4D5U, 0x8AEU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Main/window trace menu: Update compact parameter/status word (setup)
 * @address C4D5:0F45 (phys 0xC5C95, 26 bytes)
 */
uint16_t win_menu_set_param_word_setup(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC4D5U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xC4D5U, 0x89CU));
    data_seg = mem_rd16(0xC4D5U, (uint16_t)(0x89CU + 2U));
    if ((int16_t)(mem_rd16(data_seg, dst_off)) < (int16_t)(0U)) goto L_0F59;
    acc = (uint16_t)(1U);
    goto L_0F5B;
L_0F59:
    acc = (uint16_t)(0U);
L_0F5B:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Main/window trace menu: Process subsystem entry/record (reset)
 * @address C4D5:0F5F (phys 0xC5CAF, 41 bytes)
 */
uint16_t win_menu_process_entry_reset(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC4D5U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xC4D5U, 0x8B0U));
    data_seg = mem_rd16(0xC4D5U, (uint16_t)(0x8B0U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2AU)));
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(0xC4D5U, 0x8B6U))) goto L_0F82;
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(0xC4D5U, 0x8B4U))) goto L_0F82;
    acc = (uint16_t)(1U);
    goto L_0F84;
L_0F82:
    acc = (uint16_t)(0U);
L_0F84:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Main/window trace menu: Execute subsystem operation (reset)
 * @address C4D5:0F88 (phys 0xC5CD8, 130 bytes)
 */
uint16_t win_menu_handle_operation_reset(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC4D5U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    dst_off = (uint16_t)(mem_rd16(0xC4D5U, 0x89CU));
    data_seg = mem_rd16(0xC4D5U, (uint16_t)(0x89CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    cur_val = (uint16_t)(acc);
    state_val = (uint16_t)(4U);
    tmp_word = (uint16_t)(0U);
    if ((int16_t)(cur_val) < (int16_t)(0U)) goto L_0FDA;
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0x12U);
    acc = (uint16_t)(0x23U);
    acc = trampoline_b1_aae8_0009(acc, acc, cur_val, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0x2FU);
    acc = (uint16_t)(0x23U);
    acc = trampoline_b1_aae8_0009(acc, acc, cur_val, acc, stack_seg);
L_0FDA:
    if ((uint16_t)(tmp_word) != (uint16_t)(1U)) goto L_0FF3;
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xC4D5U, (uint16_t)(dst_off + 0x8D4U)));
    hi_word = (uint16_t)(mem_rd16(0xC4D5U, (uint16_t)(dst_off + 0x8D6U)));
    goto L_1004;
L_0FF3:
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xC4D5U, (uint16_t)(dst_off + 0x8C0U)));
    hi_word = (uint16_t)(mem_rd16(0xC4D5U, (uint16_t)(dst_off + 0x8C2U)));
L_1004:
    (void)hi_word;
    return acc;
}

/**
 * @brief Main/window trace menu: Format mode/state string via switch table
 * @address C4D5:100A (phys 0xC5D5A, 635 bytes)
 */
uint16_t win_menu_format_mode_switch(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC4D5U;
    uint16_t extra_seg = 0xC4D5U;
    uint16_t stack_seg = 0U;
    uint16_t carry_bit = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    dst_off = (uint16_t)(mem_rd16(0xC4D5U, 0x8A0U));
    data_seg = mem_rd16(0xC4D5U, (uint16_t)(0x8A0U + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x29U);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x28U);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)(mode_arg);
    if ((uint16_t)(acc) <= (uint16_t)(0x1EU)) goto L_1055;
    goto L_1270;
L_1055:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        default: break;
    }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x5FCU));
    base = (uint16_t)((uint16_t)(base) + 1U);
    mem_wr8(data_seg, base, (uint8_t)(rotl8((uint8_t)(mem_rd8(data_seg, base)), (uint8_t)(1U))));
    mem_wr8(data_seg, base, (uint8_t)(rotl8((uint8_t)(mem_rd8(data_seg, base)), (uint8_t)(1U))));
    mem_wr8(data_seg, base, (uint8_t)(rotl8((uint8_t)(mem_rd8(data_seg, base)), (uint8_t)(1U))));
    (void)hi_word;
    return acc;
    extra_seg = (uint16_t)(extra_seg);
    mem_wr8(data_seg, base, (uint8_t)(rotl8((uint8_t)(mem_rd8(data_seg, base)), (uint8_t)(1U))));
    mem_wr8(data_seg, base, (uint8_t)(rotl8((uint8_t)(mem_rd8(data_seg, base)), (uint8_t)(1U))));
    extra_seg = (uint16_t)(0U);
    mem_wr8(data_seg, base, (uint8_t)(rotl8((uint8_t)(mem_rd8(data_seg, base)), (uint8_t)(1U))));
    mem_wr8(data_seg, base, (uint8_t)(rotl8((uint8_t)(mem_rd8(data_seg, base)), (uint8_t)(1U))));
    mem_wr8(data_seg, base, (uint8_t)(rotl8((uint8_t)(mem_rd8(data_seg, base)), (uint8_t)(1U))));
    if (1) goto L_1082;
    if (1) goto L_1084;
    (void)hi_word;
    return acc;
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(mem_rd16(data_seg, base)));
L_1082:
    mem_wr8(data_seg, base, (uint8_t)(rotl8((uint8_t)(mem_rd8(data_seg, base)), (uint8_t)(1U))));
L_1084:
    mem_wr8(data_seg, base, (uint8_t)(rotl8((uint8_t)(mem_rd8(data_seg, base)), (uint8_t)(1U))));
    mem_wr8(data_seg, base, (uint8_t)(rotl8((uint8_t)(mem_rd8(data_seg, base)), (uint8_t)(1U))));
    mem_wr8(data_seg, base, (uint8_t)(rotl8((uint8_t)(mem_rd8(data_seg, base)), (uint8_t)(1U))));
    mem_wr8(data_seg, base, (uint8_t)(rotl8((uint8_t)(mem_rd8(data_seg, base)), (uint8_t)(1U))));
    mem_wr8(data_seg, base, (uint8_t)(rotl8((uint8_t)(mem_rd8(data_seg, base)), (uint8_t)(1U))));
    mem_wr8(data_seg, base, (uint8_t)(rotl8((uint8_t)(mem_rd8(data_seg, base)), (uint8_t)(1U))));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) - (uint8_t)(mem_rd8(data_seg, base)));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) - (uint8_t)(mem_rd8(data_seg, base)));
    { uint16_t swap_tmp = (uint16_t)(mem_rd8(data_seg, base)); mem_wr8(data_seg, base, (uint8_t)(LO_BYTE(acc))); SET_LO(acc, swap_tmp); }
    extra_seg = (uint16_t)(0xC4D5U);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x1C07U) + carry_bit);
    extra_seg = (uint16_t)(extra_seg);
    if ((uint16_t)(mode_arg) != (uint16_t)(1U)) goto L_10A7;
    acc = (uint16_t)(2U);
    goto L_10AA;
L_10A7:
    acc = (uint16_t)(1U);
L_10AA:
    tmp_word = (uint16_t)(acc);
    acc = (uint16_t)(state_val);
    if ((uint16_t)(acc) == (uint16_t)(2U)) goto L_10BD;
    if ((uint16_t)(acc) == (uint16_t)(3U)) goto L_10DA;
    goto L_1270;
L_10BD:
    acc = (uint16_t)(0x105EU);
L_10C4:
    acc = sprintf_b(mem_rd16(0xC4D5U, 0x8A0U), mem_rd16(0xC4D5U, 0x8A2U), acc, 0xC4D5U, tmp_word);
    goto L_1275;
L_10DA:
    acc = (uint16_t)(0x1062U);
    goto L_10C4;
    acc = (uint16_t)(state_val);
    if ((uint16_t)(acc) == (uint16_t)(2U)) goto L_10F3;
    if ((uint16_t)(acc) == (uint16_t)(3U)) goto L_110D;
    goto L_1270;
L_10F3:
    acc = (uint16_t)(0x1066U);
L_10F7:
    acc = sprintf_b(mem_rd16(0xC4D5U, 0x8A0U), mem_rd16(0xC4D5U, 0x8A2U), acc, 0xC4D5U);
    goto L_1275;
L_110D:
    acc = (uint16_t)(0x1069U);
    goto L_10F7;
    if ((uint16_t)(mode_arg) != (uint16_t)(0xFU)) goto L_111E;
    acc = (uint16_t)(2U);
    goto L_1121;
L_111E:
    acc = (uint16_t)(1U);
L_1121:
    tmp_word = (uint16_t)(acc);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(4U));
    if ((uint16_t)(acc) <= (uint16_t)(5U)) goto L_1132;
    goto L_1270;
L_1132:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        default: break;
    }
    base = (uint16_t)(0xB106U);
    mem_wr8(data_seg, base, (uint8_t)(rotl8((uint8_t)(mem_rd8(data_seg, base)), (uint8_t)(1U))));
    /* cmpsw word ptr [si], word ptr es:[di] */
    mem_wr8(data_seg, base, (uint8_t)(rotl8((uint8_t)(mem_rd8(data_seg, base)), (uint8_t)(1U))));
    acc = (uint16_t)(mem_rd16(data_seg, 0x76FFU));
    data_seg = mem_rd16(data_seg, (uint16_t)(0x76FFU + 2U));
    (void)int_disable();
    acc = (uint16_t)(0x106CU);
    goto L_10C4;
    acc = (uint16_t)(0x1070U);
    goto L_10C4;
    acc = (uint16_t)(0x1074U);
    goto L_10C4;
    acc = (uint16_t)(0x1078U);
    goto L_10C4;
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(4U));
    if ((uint16_t)(acc) <= (uint16_t)(5U)) goto L_117D;
    goto L_1270;
L_117D:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        default: break;
    }
    mem_wr8(data_seg, base, (uint8_t)((uint8_t)(mem_rd8(data_seg, base)) + (uint8_t)(LO_BYTE(acc))));
    carry_bit = 1U;
    mem_wr8(data_seg, base, (uint8_t)(rotl8((uint8_t)(mem_rd8(data_seg, base)), (uint8_t)(1U))));
    mem_wr8(data_seg, base, (uint8_t)(rotl8((uint8_t)(mem_rd8(data_seg, base)), (uint8_t)(1U))));
    extra_seg = (uint16_t)(extra_seg);
    extra_seg = (uint16_t)(extra_seg);
    acc = (uint16_t)(0x107CU);
    goto L_10F7;
    acc = (uint16_t)(0x107FU);
    goto L_10F7;
    acc = (uint16_t)(0x1082U);
    goto L_10F7;
    acc = (uint16_t)(0x1085U);
    goto L_10F7;
    acc = (uint16_t)(0x1088U);
    goto L_10F7;
    acc = (uint16_t)(0x108BU);
    goto L_10F7;
    acc = (uint16_t)(0x108EU);
    goto L_10F7;
    acc = (uint16_t)(0x1091U);
    goto L_10F7;
    if ((uint16_t)(mode_arg) != (uint16_t)(0x1AU)) goto L_11D5;
    acc = (uint16_t)(2U);
    goto L_11D8;
L_11D5:
    acc = (uint16_t)(1U);
L_11D8:
    tmp_word = (uint16_t)(acc);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(4U));
    if ((uint16_t)(acc) <= (uint16_t)(5U)) goto L_11E9;
    goto L_1270;
L_11E9:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        default: break;
    }
    if (0) return acc;
    extra_seg = (uint16_t)(0xD007U);
    src_off = (uint16_t)(0xC4D5U);
    extra_seg = (uint16_t)(0xC4D5U);
    mem_wr8(data_seg, base, (uint8_t)(rotl8((uint8_t)(mem_rd8(data_seg, base)), (uint8_t)(1U))));
    if ((int16_t)(acc) < (int16_t)(0U)) goto L_1205;
    acc = (uint16_t)(0x1096U);
L_1205:
    goto L_10C4;
    acc = (uint16_t)(0x109CU);
    goto L_10C4;
    acc = (uint16_t)(0x10A2U);
    goto L_10C4;
    acc = (uint16_t)(0x10A8U);
    goto L_10C4;
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(4U));
    if ((uint16_t)(acc) > (uint16_t)(5U)) goto L_1270;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        default: break;
    }
    SET_HI(acc, 7U);
    acc = mem_rd16(data_seg, src_off); src_off = (uint16_t)(src_off + 2U);
    extra_seg = (uint16_t)(0xC4D5U);
    mem_wr8(data_seg, base, (uint8_t)(rotl8((uint8_t)(mem_rd8(data_seg, base)), (uint8_t)(1U))));
    acc = (uint16_t)mem_cmp8(data_seg, src_off, extra_seg, dst_off, count);
    extra_seg = (uint16_t)(tmp_word);
    mem_wr8(data_seg, base, (uint8_t)(rotl8((uint8_t)(mem_rd8(data_seg, base)), (uint8_t)(1U))));
    base = (uint16_t)(0xE07U);
    acc = (uint16_t)(0x10AEU);
    goto L_10F7;
    acc = (uint16_t)(0x10B3U);
    goto L_10F7;
    acc = (uint16_t)(0x10B8U);
    goto L_10F7;
    acc = (uint16_t)(0x10BDU);
    goto L_10F7;
    acc = (uint16_t)(0x10C2U);
    goto L_10F7;
    acc = (uint16_t)(0x10C4U);
    goto L_10F7;
L_1270:
    acc = fatal_panic_vector(0xC4D5U, 0xC4D5U, 0xC4D5U, 0xC4D5U, 0xC4D5U, 0xC4D5U, tmp_word, 0xC4D5U, tmp_word, 0xC4D5U, tmp_word, 0xC4D5U, 0xC4D5U, 0xC4D5U, 0xC4D5U, 0xC4D5U, 0xC4D5U, 0xC4D5U, tmp_word, 0xC4D5U, tmp_word, 0xC4D5U, tmp_word, 0xC4D5U, extra_seg, extra_seg, 0xC4D5U, 0xC4D5U, tmp_word);
L_1275:
    acc = (uint16_t)(mem_rd16(0xC4D5U, 0x8A0U));
    hi_word = (uint16_t)(mem_rd16(0xC4D5U, 0x8A2U));
    (void)hi_word;
    return acc;
}

/**
 * @brief Main/window trace menu: Process subsystem entry/record (setup)
 * @address C4D5:1285 (phys 0xC5FD5, 46 bytes)
 */
uint16_t win_menu_process_entry_setup(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC4D5U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xC4D5U, 0x8B8U));
    data_seg = mem_rd16(0xC4D5U, (uint16_t)(0x8B8U + 2U));
    if ((int16_t)(mem_rd16(data_seg, dst_off)) < (int16_t)(0U)) goto L_129B;
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((int16_t)(acc) <= (int16_t)(5U)) goto L_12A0;
L_129B:
    acc = (uint16_t)(0U);
    goto L_12A7;
L_12A0:
    dst_off = (uint16_t)(mem_rd16(0xC4D5U, 0x8B8U));
    data_seg = mem_rd16(0xC4D5U, (uint16_t)(0x8B8U + 2U));
L_12A7:
    acc = vert_menu_dispatch_state_init(mem_rd16(data_seg, dst_off));
    frame_bp = (uint16_t)(acc);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Main/window trace menu: Process subsystem entry/record (config)
 * @address C4D5:12B3 (phys 0xC6003, 41 bytes)
 */
uint16_t win_menu_process_entry_config(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC4D5U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xC4D5U, 0x8B0U));
    data_seg = mem_rd16(0xC4D5U, (uint16_t)(0x8B0U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2AU)));
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(0xC4D5U, 0x8BEU))) goto L_12D6;
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(0xC4D5U, 0x8BCU))) goto L_12D6;
    acc = (uint16_t)(1U);
    goto L_12D8;
L_12D6:
    acc = (uint16_t)(0U);
L_12D8:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Main/window trace menu: Execute subsystem operation (setup)
 * @address C4D5:12DC (phys 0xC602C, 95 bytes)
 */
uint16_t win_menu_handle_operation_setup(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC4D5U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    dst_off = (uint16_t)(mem_rd16(0xC4D5U, 0x89CU));
    data_seg = mem_rd16(0xC4D5U, (uint16_t)(0x89CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    tmp_word = (uint16_t)(acc);
    if ((int16_t)(acc) < (int16_t)(0U)) goto L_1333;
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, tmp_word, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0x12U);
    acc = (uint16_t)(0x23U);
    acc = trampoline_b1_aae8_0009(acc, acc, tmp_word, acc, stack_seg);
    if ((uint16_t)(cur_val) == (uint16_t)(1U)) goto L_1333;
    if ((uint16_t)(state_val) == (uint16_t)(2U)) goto L_1333;
    acc = (uint16_t)(1U);
    goto L_1335;
L_1333:
    acc = (uint16_t)(0U);
L_1335:
    return acc;
}

/**
 * @brief Waveform storage slot menu: Process subsystem entry/record
 * @address C695:0000 (phys 0xC6950, 59 bytes)
 */
uint16_t sto_slot_process_entry(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(mem_rd16(0xC695U, 0xE92U));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(0xC695U, 0xE94U)));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0035;
    acc = (uint16_t)(0U);
    acc = common_rom_fad2_0182_fn(acc);
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0030;
    acc = (uint16_t)(3U);
    acc = common_rom_fad2_0182_fn(acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0035;
L_0030:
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
 * @brief Waveform storage slot menu: Process subsystem entry/record (init)
 * @address C695:003B (phys 0xC698B, 75 bytes)
 */
uint16_t sto_slot_process_entry_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0xEU);
    acc = (uint16_t)(1U);
    acc = trampoline_b1_aae8_0009(acc, acc, mode_arg, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, state_val, acc, stack_seg);
    if ((uint16_t)(cur_val) == (uint16_t)(1U)) goto L_007E;
    acc = (uint16_t)(1U);
    goto L_0080;
L_007E:
    acc = (uint16_t)(0U);
L_0080:
    return acc;
}

/**
 * @brief Waveform storage slot menu: Process subsystem entry/record (reset)
 * @address C695:0086 (phys 0xC69D6, 55 bytes)
 */
uint16_t sto_slot_process_entry_reset(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC695U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0xEU);
    acc = (uint16_t)(1U);
    acc = trampoline_b1_aae8_0009(acc, acc, mode_arg, acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(0xC695U, 0xE96U));
    data_seg = mem_rd16(0xC695U, (uint16_t)(0xE96U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(cur_val)) goto L_00B5;
    acc = (uint16_t)(1U);
    goto L_00B7;
L_00B5:
    acc = (uint16_t)(0U);
L_00B7:
    return acc;
}

/**
 * @brief Waveform storage slot menu: Update touchscreen/softkey menu field
 * @address C695:00BD (phys 0xC6A0D, 20 bytes)
 */
uint16_t sto_slot_update_touch_field(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0U);
    acc = ui_fmt_process_entry_init(acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform storage slot menu: Update touchscreen/softkey menu field (init)
 * @address C695:00D1 (phys 0xC6A21, 97 bytes)
 */
uint16_t sto_slot_update_touch_field_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    acc = (uint16_t)(mem_rd16(0xC695U, 0xE9AU));
    hi_word = (uint16_t)(mem_rd16(0xC695U, 0xE9CU));
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0xEU);
    acc = (uint16_t)(1U);
    acc = trampoline_b1_aae8_0009(acc, acc, mode_arg, acc, stack_seg);
    if ((int16_t)(cur_val) < (int16_t)(0U)) goto L_011E;
    acc = ui_fmt_trace(mem_rd16(0xC695U, 0xE9AU));
    goto L_0126;
L_011E:
    tmp_word = (uint16_t)(0x17A2U);
    state_val = (uint16_t)(0xC695U);
L_0126:
    acc = (uint16_t)(tmp_word);
    hi_word = (uint16_t)(state_val);
    return acc;
}

/**
 * @brief Format next available waveform storage slot label
 * @address C695:0132 (phys 0xC6A82, 87 bytes)
 * @strings "Next Storage: n/a", "Next Storage: %d"
 */
uint16_t sto_slot_format_next_slot(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t cur_val = 0U;

    acc = common_rom_fad2_0494_fn(acc);
    cur_val = (uint16_t)(acc);
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_015F;
    acc = (uint16_t)(0x17A3U);
    acc = sprintf_b(mem_rd16(0xC695U, 0xE9AU), mem_rd16(0xC695U, 0xE9CU), acc, 0xC695U);
    goto L_0179;
L_015F:
    acc = (uint16_t)(0x17B5U);
    acc = sprintf_b(mem_rd16(0xC695U, 0xE9AU), mem_rd16(0xC695U, 0xE9CU), acc, 0xC695U, cur_val);
L_0179:
    acc = (uint16_t)(mem_rd16(0xC695U, 0xE9AU));
    hi_word = (uint16_t)(mem_rd16(0xC695U, 0xE9CU));
    (void)hi_word;
    return acc;
}

/**
 * @brief Waveform storage slot menu: Update touchscreen/softkey menu field (reset)
 * @address C695:0189 (phys 0xC6AD9, 69 bytes)
 */
uint16_t sto_slot_update_touch_field_reset(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0xEU);
    acc = (uint16_t)(1U);
    acc = trampoline_b1_aae8_0009(acc, acc, mode_arg, acc, stack_seg);
    if ((int16_t)(cur_val) < (int16_t)(0U)) goto L_01C8;
    tmp_word = (uint16_t)(0x60U);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    state_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
L_01C8:
    (void)state_val;
    (void)tmp_word;
    return acc;
}

/**
 * @brief Waveform storage slot menu: Update touchscreen/softkey menu field (setup)
 * @address C695:01CE (phys 0xC6B1E, 32 bytes)
 */
uint16_t sto_slot_update_touch_field_setup(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    cur_val = (uint16_t)(0x61U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    return acc;
}

/**
 * @brief Waveform storage slot menu: Update touchscreen/softkey menu field (config)
 * @address C695:01EE (phys 0xC6B3E, 65 bytes)
 */
uint16_t sto_slot_update_touch_field_config(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(6U);
    acc = (uint16_t)(9U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((int16_t)(cur_val) < (int16_t)(1U)) goto L_0227;
    acc = (uint16_t)(0U);
    acc = ui_fmt_process_entry_init(acc);
    if ((int16_t)(acc) >= (int16_t)(8U)) goto L_0227;
    acc = (uint16_t)(1U);
    goto L_0229;
L_0227:
    acc = (uint16_t)(0U);
L_0229:
    return acc;
}

/**
 * @brief Waveform storage slot menu: Process subsystem entry/record (setup)
 * @address C695:022F (phys 0xC6B7F, 39 bytes)
 */
uint16_t sto_slot_process_entry_setup(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(6U);
    acc = (uint16_t)(9U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)(cur_val);
    return acc;
}

/**
 * @brief Waveform storage slot menu: handle 'STO %d'
 * @address C695:0256 (phys 0xC6BA6, 84 bytes)
 * @strings "STO %d"
 */
uint16_t sto_slot_sto(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    acc = (uint16_t)(mem_rd16(0xC695U, 0xE9AU));
    hi_word = (uint16_t)(mem_rd16(0xC695U, 0xE9CU));
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)(0xEU);
    acc = (uint16_t)(4U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)(0x17C6U);
    acc = sprintf_a(tmp_word, state_val, acc, 0xC695U, cur_val);
    acc = (uint16_t)(tmp_word);
    hi_word = (uint16_t)(state_val);
    return acc;
}

/**
 * @brief Waveform storage slot menu: Copy/measure string field
 * @address C695:02AA (phys 0xC6BFA, 134 bytes)
 * @strings "STO%d"
 */
uint16_t sto_slot_copy_text_field(uint16_t mode_arg)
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
    uint16_t match_flag = 0U;
    uint16_t retry_cnt = 0U;

    acc = ui_fmt_process_entry_setup();
    cur_val = (uint16_t)(acc);
    if ((int16_t)(acc) < (int16_t)(0U)) goto L_032A;
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)(0xEU);
    acc = (uint16_t)(4U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)(0x17CFU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    acc = sprintf_a(acc, stack_seg, acc, 0xC695U, state_val);
    work_word = (uint16_t)(0xBU);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    entry_seg = (uint16_t)(acc);
    saved_val = (uint16_t)(1U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    hi_word = (uint16_t)(stack_seg);
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    acc = str_len(acc, stack_seg);
    tmp_word = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&match_flag);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
L_032A:
    (void)tmp_word;
    (void)loop_idx;
    (void)entry_off;
    (void)entry_seg;
    (void)saved_val;
    (void)work_word;
    return acc;
}

/**
 * @brief Waveform storage slot menu: Update touchscreen/softkey menu field (open)
 * @address C695:0330 (phys 0xC6C80, 147 bytes)
 */
uint16_t sto_slot_update_touch_field_open(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC695U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    acc = (uint16_t)(0U);
    acc = ui_fmt_process_entry_init(acc);
    state_val = (uint16_t)(acc);
    acc = (uint16_t)(0U);
    src_off = (uint16_t)(acc);
    cur_val = (uint16_t)(acc);
L_034D:
    if ((int16_t)(src_off) >= (int16_t)(state_val)) goto L_03A6;
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0xEU);
    acc = (uint16_t)(1U);
    acc = trampoline_b1_aae8_0009(acc, acc, src_off, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0xFU);
    acc = (uint16_t)(1U);
    acc = trampoline_b1_aae8_0009(acc, acc, tmp_word, acc, stack_seg);
    if ((uint16_t)(loop_idx) == (uint16_t)(1U)) goto L_038C;
    if ((uint16_t)(loop_idx) != (uint16_t)(3U)) goto L_03A3;
L_038C:
    dst_off = (uint16_t)(cur_val);
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC695U, 0xE9EU)));
    data_seg = (uint16_t)(mem_rd16(0xC695U, 0xEA0U));
    acc = (uint16_t)(tmp_word);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
L_03A3:
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_034D;
L_03A6:
    if ((uint16_t)(cur_val) == (uint16_t)(0U)) goto L_03BB;
    dst_off = (uint16_t)(mem_rd16(0xC695U, 0xEA2U));
    data_seg = mem_rd16(0xC695U, (uint16_t)(0xEA2U + 2U));
    acc = (uint16_t)(cur_val);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    acc = (uint16_t)(1U);
    goto L_03BD;
L_03BB:
    acc = (uint16_t)(0U);
L_03BD:
    return acc;
}

/**
 * @brief Waveform storage slot menu: Process subsystem entry/record (config)
 * @address C695:03C3 (phys 0xC6D13, 43 bytes)
 */
uint16_t sto_slot_process_entry_config(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC695U;
    uint16_t extra_seg = 0xC695U;
    uint16_t frame_bp = 0U;

    src_off = (uint16_t)(mode_arg);
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(mem_rd16(0xC695U, 0xE9EU)));
    extra_seg = (uint16_t)(mem_rd16(0xC695U, 0xEA0U));
    dst_off = (uint16_t)(mem_rd16(0xC695U, 0xE96U));
    data_seg = mem_rd16(0xC695U, (uint16_t)(0xE96U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(extra_seg, src_off))) goto L_03E8;
    acc = (uint16_t)(1U);
    goto L_03EA;
L_03E8:
    acc = (uint16_t)(0U);
L_03EA:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform storage slot menu: Update touchscreen/softkey menu field (close)
 * @address C695:03EE (phys 0xC6D3E, 87 bytes)
 */
uint16_t sto_slot_update_touch_field_close(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    tmp_word = (uint16_t)(0U);
    acc = (uint16_t)(0U);
    acc = ui_fmt_process_entry_init(acc);
    cur_val = (uint16_t)(acc);
    state_val = (uint16_t)(0U);
L_040E:
    acc = (uint16_t)(state_val);
    if ((int16_t)(acc) >= (int16_t)(cur_val)) goto L_043C;
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0xFU);
    acc = (uint16_t)(1U);
    acc = trampoline_b1_aae8_0009(acc, acc, state_val, acc, stack_seg);
    if ((uint16_t)(loop_idx) == (uint16_t)(2U)) goto L_0437;
    tmp_word = (uint16_t)((uint16_t)(tmp_word) + 1U);
L_0437:
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
    goto L_040E;
L_043C:
    acc = (uint16_t)(tmp_word);
    return acc;
}

/**
 * @brief Waveform storage slot menu: Update touchscreen/softkey menu field (start)
 * @address C695:0445 (phys 0xC6D95, 54 bytes)
 */
uint16_t sto_slot_update_touch_field_start(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC695U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC695U, 0xE9EU)));
    data_seg = (uint16_t)(mem_rd16(0xC695U, 0xEA0U));
    acc = ui_fmt_trace(mem_rd16(0xC695U, 0xE9AU));
    acc = (uint16_t)(mem_rd16(0xC695U, 0xE9AU));
    hi_word = (uint16_t)(mem_rd16(0xC695U, 0xE9CU));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)hi_word;
    (void)src_off;
    (void)data_seg;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform storage slot menu: Update touchscreen/softkey menu field (stop)
 * @address C695:047B (phys 0xC6DCB, 53 bytes)
 */
uint16_t sto_slot_update_touch_field_stop(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC695U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    state_val = (uint16_t)(0x66U);
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC695U, 0xE9EU)));
    data_seg = (uint16_t)(mem_rd16(0xC695U, 0xEA0U));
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
 * @brief Waveform storage slot menu: Update touchscreen/softkey menu field (update)
 * @address C695:04B0 (phys 0xC6E00, 32 bytes)
 */
uint16_t sto_slot_update_touch_field_update(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    cur_val = (uint16_t)(0x67U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    return acc;
}

/**
 * @brief Waveform storage slot menu: Update touchscreen/softkey menu field (refresh)
 * @address C695:04D0 (phys 0xC6E20, 186 bytes)
 */
uint16_t sto_slot_update_touch_field_refresh(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC695U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    acc = (uint16_t)(0U);
    acc = ui_fmt_process_entry_init(acc);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(0U);
L_04EB:
    if ((int16_t)(cur_val) >= (int16_t)(8U)) goto L_0526;
    acc = (uint16_t)(cur_val);
    if ((int16_t)(acc) >= (int16_t)(state_val)) goto L_050E;
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC695U, 0xEA6U)));
    data_seg = (uint16_t)(mem_rd16(0xC695U, 0xEA8U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    goto L_0521;
L_050E:
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC695U, 0xEA6U)));
    data_seg = (uint16_t)(mem_rd16(0xC695U, 0xEA8U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
L_0521:
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_04EB;
L_0526:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(6U);
    acc = (uint16_t)(9U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    cur_val = (uint16_t)(0U);
L_0543:
    if ((int16_t)(cur_val) >= (int16_t)(0x100U)) goto L_057F;
    acc = (uint16_t)(cur_val);
    if ((int16_t)(acc) >= (int16_t)(state_val)) goto L_0567;
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC695U, 0xEAAU)));
    data_seg = (uint16_t)(mem_rd16(0xC695U, 0xEACU));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    goto L_057A;
L_0567:
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC695U, 0xEAAU)));
    data_seg = (uint16_t)(mem_rd16(0xC695U, 0xEACU));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
L_057A:
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_0543;
L_057F:
    acc = sto_slot_handle_menu_item_init();
    return acc;
}

/**
 * @brief Waveform storage slot menu: Update touchscreen/softkey menu field (apply)
 * @address C695:058A (phys 0xC6EDA, 64 bytes)
 */
uint16_t sto_slot_update_touch_field_apply(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(6U);
    acc = (uint16_t)(9U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((int16_t)(cur_val) >= (int16_t)(1U)) goto L_05BD;
    acc = (uint16_t)(0U);
    acc = ui_fmt_process_entry_init(acc);
    if ((int16_t)(acc) <= (int16_t)(0U)) goto L_05C2;
L_05BD:
    acc = (uint16_t)(1U);
    goto L_05C4;
L_05C2:
    acc = (uint16_t)(0U);
L_05C4:
    return acc;
}

/**
 * @brief Waveform storage slot menu: Update touchscreen/softkey menu field (commit)
 * @address C695:05CA (phys 0xC6F1A, 31 bytes)
 */
uint16_t sto_slot_update_touch_field_commit(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0U);
    acc = ui_fmt_process_entry_init(acc);
    if ((int16_t)(acc) <= (int16_t)(0U)) goto L_05E3;
    acc = (uint16_t)(1U);
    goto L_05E5;
L_05E3:
    acc = (uint16_t)(0U);
L_05E5:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform storage slot menu: Process subsystem entry/record (open)
 * @address C695:05E9 (phys 0xC6F39, 38 bytes)
 */
uint16_t sto_slot_process_entry_open(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC695U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC695U, 0xEA6U)));
    data_seg = (uint16_t)(mem_rd16(0xC695U, 0xEA8U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(2U)) goto L_0609;
    acc = (uint16_t)(1U);
    goto L_060B;
L_0609:
    acc = (uint16_t)(0U);
L_060B:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform storage slot menu: Handle menu softkey/panel action
 * @address C695:060F (phys 0xC6F5F, 88 bytes)
 */
uint16_t sto_slot_handle_menu_item(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC695U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC695U, 0xEA6U)));
    data_seg = (uint16_t)(mem_rd16(0xC695U, 0xEA8U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_063A;
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC695U, 0xEA6U)));
    mem_wr16(data_seg, dst_off, (uint16_t)(2U));
    goto L_065E;
L_063A:
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC695U, 0xEA6U)));
    data_seg = (uint16_t)(mem_rd16(0xC695U, 0xEA8U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(2U)) goto L_065E;
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC695U, 0xEA6U)));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
L_065E:
    acc = sto_slot_handle_menu_item_init();
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform storage slot menu: Process subsystem entry/record (close)
 * @address C695:0667 (phys 0xC6FB7, 49 bytes)
 */
uint16_t sto_slot_process_entry_close(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(6U);
    acc = (uint16_t)(9U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((int16_t)(cur_val) < (int16_t)(1U)) goto L_0690;
    acc = (uint16_t)(1U);
    goto L_0692;
L_0690:
    acc = (uint16_t)(0U);
L_0692:
    return acc;
}

/**
 * @brief Waveform storage slot menu: Update compact parameter/status word
 * @address C695:0698 (phys 0xC6FE8, 36 bytes)
 */
uint16_t sto_slot_set_param_word(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC695U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC695U, 0xEAAU)));
    data_seg = (uint16_t)(mem_rd16(0xC695U, 0xEACU));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_06B6;
    acc = (uint16_t)(1U);
    goto L_06B8;
L_06B6:
    acc = (uint16_t)(0U);
L_06B8:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform storage slot menu: Process subsystem entry/record (start)
 * @address C695:06BC (phys 0xC700C, 38 bytes)
 */
uint16_t sto_slot_process_entry_start(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC695U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC695U, 0xEAAU)));
    data_seg = (uint16_t)(mem_rd16(0xC695U, 0xEACU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(2U)) goto L_06DC;
    acc = (uint16_t)(1U);
    goto L_06DE;
L_06DC:
    acc = (uint16_t)(0U);
L_06DE:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform storage slot menu: Execute subsystem operation
 * @address C695:06E2 (phys 0xC7032, 83 bytes)
 */
uint16_t sto_slot_handle_operation(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC695U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC695U, 0xEAAU)));
    data_seg = (uint16_t)(mem_rd16(0xC695U, 0xEACU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_070D;
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC695U, 0xEAAU)));
    mem_wr16(data_seg, dst_off, (uint16_t)(2U));
    goto L_0731;
L_070D:
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC695U, 0xEAAU)));
    data_seg = (uint16_t)(mem_rd16(0xC695U, 0xEACU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(2U)) goto L_0731;
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC695U, 0xEAAU)));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
L_0731:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform storage slot menu: Update touchscreen/softkey menu field (sync)
 * @address C695:0735 (phys 0xC7085, 306 bytes)
 */
uint16_t sto_slot_update_touch_field_sync(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC695U;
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

    state_val = (uint16_t)(0U);
    cur_val = (uint16_t)(0U);
L_0748:
    if ((int16_t)(cur_val) >= (int16_t)(8U)) goto L_0795;
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC695U, 0xEA6U)));
    data_seg = (uint16_t)(mem_rd16(0xC695U, 0xEA8U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(2U)) goto L_0790;
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0xEU);
    acc = (uint16_t)(1U);
    acc = trampoline_b1_aae8_0009(acc, acc, cur_val, acc, stack_seg);
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(frame_bp));
    data_seg = (uint16_t)(stack_seg);
    acc = (uint16_t)(tmp_word);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    mem_wr16(data_seg, (uint16_t)(dst_off - 0x22AU), (uint16_t)(acc));
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
L_0790:
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_0748;
L_0795:
    if ((int16_t)(state_val) <= (int16_t)(0U)) goto L_07BF;
    work_word = (uint16_t)(0x6DU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    hi_word = (uint16_t)(stack_seg);
    saved_val = (uint16_t)(acc);
    entry_seg = (uint16_t)(hi_word);
    acc = (uint16_t)(state_val);
    entry_off = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&match_flag);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
L_07BF:
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(6U);
    acc = (uint16_t)(9U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    state_val = (uint16_t)(0U);
    cur_val = (uint16_t)(1U);
L_07E1:
    acc = (uint16_t)(state_val);
    if ((int16_t)(acc) >= (int16_t)(loop_idx)) goto L_0837;
    if ((int16_t)(cur_val) > (int16_t)(0x100U)) goto L_0837;
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) - 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC695U, 0xEAAU)));
    data_seg = (uint16_t)(mem_rd16(0xC695U, 0xEACU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(2U)) goto L_0832;
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0xEU);
    acc = (uint16_t)(4U);
    acc = trampoline_b1_aae8_0009(acc, acc, cur_val, acc, stack_seg);
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(frame_bp));
    data_seg = (uint16_t)(stack_seg);
    acc = (uint16_t)(tmp_word);
    mem_wr16(data_seg, (uint16_t)(dst_off - 0x22AU), (uint16_t)(acc));
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
L_0832:
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_07E1;
L_0837:
    if ((int16_t)(state_val) <= (int16_t)(0U)) goto L_0861;
    work_word = (uint16_t)(0x6EU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    hi_word = (uint16_t)(stack_seg);
    saved_val = (uint16_t)(acc);
    entry_seg = (uint16_t)(hi_word);
    acc = (uint16_t)(state_val);
    entry_off = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&match_flag);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
L_0861:
    (void)entry_off;
    (void)entry_seg;
    (void)saved_val;
    (void)work_word;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Update touchscreen/softkey menu field
 * @address C70A:0117 (phys 0xC71B7, 126 bytes)
 */
uint16_t sto_menu_update_touch_field(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC70AU;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    acc = (uint16_t)(0U);
    acc = ui_fmt_process_entry_init(acc);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(0U);
L_0132:
    acc = (uint16_t)(cur_val);
    if ((int16_t)(acc) >= (int16_t)(state_val)) goto L_0152;
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC70AU, 0xEA6U)));
    data_seg = (uint16_t)(mem_rd16(0xC70AU, 0xEA8U));
    mem_wr16(data_seg, dst_off, (uint16_t)(2U));
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_0132;
L_0152:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(6U);
    acc = (uint16_t)(9U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    cur_val = (uint16_t)(0U);
L_016F:
    acc = (uint16_t)(cur_val);
    if ((int16_t)(acc) >= (int16_t)(state_val)) goto L_018F;
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC70AU, 0xEAAU)));
    data_seg = (uint16_t)(mem_rd16(0xC70AU, 0xEACU));
    mem_wr16(data_seg, dst_off, (uint16_t)(2U));
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_016F;
L_018F:
    return acc;
}

/**
 * @brief Waveform storage slot menu: Handle menu softkey/panel action (init)
 * @address C695:08E5 (phys 0xC7235, 204 bytes)
 */
uint16_t sto_slot_handle_menu_item_init(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC695U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    state_val = (uint16_t)(1U);
L_08F2:
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0xEU);
    acc = (uint16_t)(4U);
    acc = trampoline_b1_aae8_0009(acc, acc, state_val, acc, stack_seg);
    if ((uint16_t)(loop_idx) != (uint16_t)(0U)) goto L_0913;
    goto L_09AB;
L_0913:
    cur_val = (uint16_t)(0U);
L_0918:
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0xEU);
    acc = (uint16_t)(1U);
    acc = trampoline_b1_aae8_0009(acc, acc, cur_val, acc, stack_seg);
    if ((uint16_t)(tmp_word) == (uint16_t)(0U)) goto L_0979;
    acc = sto_slot_handle_operation_init(loop_idx, tmp_word);
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0974;
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC695U, 0xEA6U)));
    data_seg = (uint16_t)(mem_rd16(0xC695U, 0xEA8U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(2U)) goto L_0974;
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) - 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC695U, 0xEAAU)));
    data_seg = (uint16_t)(mem_rd16(0xC695U, 0xEACU));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    goto L_0979;
L_0974:
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_0918;
L_0979:
    if ((uint16_t)(tmp_word) != (uint16_t)(0U)) goto L_09A5;
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) - 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC695U, 0xEAAU)));
    data_seg = (uint16_t)(mem_rd16(0xC695U, 0xEACU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(2U)) goto L_09A5;
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) - 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC695U, 0xEAAU)));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
L_09A5:
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
    goto L_08F2;
L_09AB:
    return acc;
}

/**
 * @brief Waveform storage slot menu: Execute subsystem operation (init)
 * @address C695:09B1 (phys 0xC7301, 121 bytes)
 */
uint16_t sto_slot_handle_operation_init(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    cur_val = (uint16_t)(0U);
L_09BE:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&flags_arg);
    acc = (uint16_t)(7U);
    acc = (uint16_t)(8U);
    acc = common_rom_eeb5_00ef_fn(acc, acc, acc, stack_seg, acc, stack_seg);
    state_val = (uint16_t)(acc);
    if ((int16_t)(acc) < (int16_t)(0U)) goto L_0A21;
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(8U);
    acc = trampoline_b1_aae8_0009(acc, acc, state_val, acc, stack_seg);
    if ((uint16_t)(loop_idx) != (uint16_t)(1U)) goto L_09BE;
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(2U);
    acc = (uint16_t)(8U);
    acc = trampoline_b1_aae8_0009(acc, acc, state_val, acc, stack_seg);
    acc = (uint16_t)(tmp_word);
    if ((uint16_t)(acc) != (uint16_t)(mode_arg)) goto L_09BE;
    acc = (uint16_t)(0U);
    goto L_0A24;
L_0A21:
    acc = (uint16_t)(1U);
L_0A24:
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Update compact parameter/status word
 * @address C70A:02DA (phys 0xC737A, 18 bytes)
 */
uint16_t sto_menu_set_param_word(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC70AU;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xC70AU, 0xEAEU));
    data_seg = mem_rd16(0xC70AU, (uint16_t)(0xEAEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Read/return compact state flag or constant
 * @address C70A:02EC (phys 0xC738C, 12 bytes)
 */
uint16_t sto_menu_get_state_flag(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0xAU);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Copy/measure string field
 * @address C70A:02F8 (phys 0xC7398, 155 bytes)
 */
uint16_t sto_menu_copy_text_field(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC70AU;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    acc = (uint16_t)(mem_rd16(0xC70AU, 0xE9AU));
    hi_word = (uint16_t)(mem_rd16(0xC70AU, 0xE9CU));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC70AU, 0xEB6U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC70AU, 0xEB2U)));
    data_seg = (uint16_t)(mem_rd16(0xC70AU, 0xEB4U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U))));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0374;
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC70AU, 0xEB6U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC70AU, 0xEB2U)));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC70AU, 0xEB6U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(0xC70AU, 0xEB2U)));
    hi_word = (uint16_t)(mem_rd16(0xC70AU, 0xEB4U));
    base = (uint16_t)(acc);
    count = (uint16_t)(hi_word);
    acc = (uint16_t)(base);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(1U));
    acc = (uint16_t)(0x17D5U);
    acc = sprintf_a(state_val, cur_val, acc, 0xC70AU, acc, count, acc);
    goto L_0387;
L_0374:
    acc = (uint16_t)(0x17E9U);
    acc = str_copy(state_val, cur_val, acc, 0xC70AU);
L_0387:
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Update touchscreen/softkey menu field (init)
 * @address C70A:0393 (phys 0xC7433, 49 bytes)
 */
uint16_t sto_menu_update_touch_field_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC70AU;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    tmp_word = (uint16_t)(0x84U);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    cur_val = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0xC70AU, 0xEAEU));
    data_seg = mem_rd16(0xC70AU, (uint16_t)(0xEAEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    state_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Dispatch operation via switch jump table
 * @address C70A:03C4 (phys 0xC7464, 148 bytes)
 */
uint16_t sto_menu_dispatch_state(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC70AU;
    uint16_t extra_seg = 0xC70AU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(mode_arg);
    if ((uint16_t)(acc) <= (uint16_t)(7U)) goto L_03D4;
    goto L_0454;
L_03D4:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        default: break;
    }
    base = (uint16_t)((uint16_t)(base) | (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + src_off + 0xBU))));
    (void)((uint16_t)(0U) | (uint16_t)(mem_rd32(stack_seg, (uint16_t)(frame_bp + src_off + 0xBU))));
    if ((int16_t)(0U) <= (int16_t)(0U)) goto L_03F4;
    SET_LO(count, mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off)));
    { uint16_t swap_tmp = (uint16_t)(src_off); src_off = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    frame_bp = (uint16_t)((uint16_t)(frame_bp) | (uint16_t)(mem_rd16(data_seg, 0x3EC5U)));
    dst_off = mem_scan8(extra_seg, dst_off, LO_BYTE(acc), count);
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
L_03F4:
L_03F7:
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0452;
L_03F9:
    acc = (uint16_t)(1U);
    goto L_0454;
    dst_off = (uint16_t)(mem_rd16(0xC70AU, 0xEAEU));
    data_seg = mem_rd16(0xC70AU, (uint16_t)(0xEAEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    goto L_03F7;
    dst_off = (uint16_t)(mem_rd16(0xC70AU, 0xEAEU));
    data_seg = mem_rd16(0xC70AU, (uint16_t)(0xEAEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    goto L_03F7;
    dst_off = (uint16_t)(mem_rd16(0xC70AU, 0xEAEU));
    data_seg = mem_rd16(0xC70AU, (uint16_t)(0xEAEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    goto L_03F7;
    dst_off = (uint16_t)(mem_rd16(0xC70AU, 0xEAEU));
    data_seg = mem_rd16(0xC70AU, (uint16_t)(0xEAEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    goto L_03F7;
    dst_off = (uint16_t)(mem_rd16(0xC70AU, 0xEAEU));
    data_seg = mem_rd16(0xC70AU, (uint16_t)(0xEAEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    goto L_03F7;
    dst_off = (uint16_t)(mem_rd16(0xC70AU, 0xEAEU));
    data_seg = mem_rd16(0xC70AU, (uint16_t)(0xEAEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    goto L_03F7;
    dst_off = (uint16_t)(mem_rd16(0xC70AU, 0xEAEU));
    data_seg = mem_rd16(0xC70AU, (uint16_t)(0xEAEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(8U)) goto L_03F9;
L_0452:
    acc = (uint16_t)(0U);
L_0454:
    frame_bp = (uint16_t)(0xC70AU);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Read/return compact state flag or constant (init)
 * @address C70A:0458 (phys 0xC74F8, 12 bytes)
 */
uint16_t sto_menu_get_state_flag_init(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(8U);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Copy/measure string field (init)
 * @address C70A:0464 (phys 0xC7504, 63 bytes)
 */
uint16_t sto_menu_copy_text_field_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    acc = (uint16_t)(mem_rd16(0xC70AU, 0xE9AU));
    hi_word = (uint16_t)(mem_rd16(0xC70AU, 0xE9CU));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = str_copy(acc, hi_word, mem_rd16(0xC70AU, (uint16_t)(dst_off + 0xEC0U)), mem_rd16(0xC70AU, (uint16_t)(dst_off + 0xEC2U)));
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Dispatch operation via switch jump table (init)
 * @address C70A:04A3 (phys 0xC7543, 128 bytes)
 */
uint16_t sto_menu_dispatch_state_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC70AU;
    uint16_t frame_bp = 0U;
    uint16_t carry_bit = 0U;

    acc = (uint16_t)(mode_arg);
    if ((uint16_t)(acc) > (uint16_t)(7U)) goto L_051F;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        default: break;
    }
    mem_wr16(data_seg, src_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, src_off)) - (uint16_t)(count) - carry_bit));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) & (uint8_t)(0xCU));
    /* das  */
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(0x3AU));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(0x45U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(0x50U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(0x5BU));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(0x66U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(0x2EU));
    dst_off = (uint16_t)(mem_rd16(data_seg, 0xEAEU));
    data_seg = mem_rd16(data_seg, (uint16_t)(0xEAEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    goto L_051F;
    dst_off = (uint16_t)(mem_rd16(0xC70AU, 0xEAEU));
    data_seg = mem_rd16(0xC70AU, (uint16_t)(0xEAEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(2U));
    goto L_051F;
    dst_off = (uint16_t)(mem_rd16(0xC70AU, 0xEAEU));
    data_seg = mem_rd16(0xC70AU, (uint16_t)(0xEAEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(3U));
    goto L_051F;
    dst_off = (uint16_t)(mem_rd16(0xC70AU, 0xEAEU));
    data_seg = mem_rd16(0xC70AU, (uint16_t)(0xEAEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(4U));
    goto L_051F;
    dst_off = (uint16_t)(mem_rd16(0xC70AU, 0xEAEU));
    data_seg = mem_rd16(0xC70AU, (uint16_t)(0xEAEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(5U));
    goto L_051F;
    dst_off = (uint16_t)(mem_rd16(0xC70AU, 0xEAEU));
    data_seg = mem_rd16(0xC70AU, (uint16_t)(0xEAEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(6U));
    goto L_051F;
    dst_off = (uint16_t)(mem_rd16(0xC70AU, 0xEAEU));
    data_seg = mem_rd16(0xC70AU, (uint16_t)(0xEAEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(7U));
    goto L_051F;
    dst_off = (uint16_t)(mem_rd16(0xC70AU, 0xEAEU));
    data_seg = mem_rd16(0xC70AU, (uint16_t)(0xEAEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(8U));
L_051F:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)base;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Process subsystem entry/record
 * @address C70A:0523 (phys 0xC75C3, 45 bytes)
 */
uint16_t sto_menu_process_entry(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC70AU;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC70AU, 0xEB6U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC70AU, 0xEB2U)));
    data_seg = (uint16_t)(mem_rd16(0xC70AU, 0xEB4U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U))));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_054A;
    acc = (uint16_t)(1U);
    goto L_054C;
L_054A:
    acc = (uint16_t)(0U);
L_054C:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)hi_word;
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Update touchscreen/softkey menu field (reset)
 * @address C70A:0550 (phys 0xC75F0, 39 bytes)
 */
uint16_t sto_menu_update_touch_field_reset(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    state_val = (uint16_t)(0x56U);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Update touchscreen/softkey menu field (setup)
 * @address C70A:0577 (phys 0xC7617, 74 bytes)
 */
uint16_t sto_menu_update_touch_field_setup(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x13U);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    state_val = (uint16_t)(0xAAU);
    if ((uint16_t)(loop_idx) != (uint16_t)(0U)) goto L_05A9;
    cur_val = (uint16_t)(1U);
    goto L_05AE;
L_05A9:
    cur_val = (uint16_t)(0U);
L_05AE:
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Update compact parameter/status word (init)
 * @address C70A:05C1 (phys 0xC7661, 26 bytes)
 */
uint16_t sto_menu_set_param_word_init(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC70AU;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xC70AU, 0xEB8U));
    data_seg = mem_rd16(0xC70AU, (uint16_t)(0xEB8U + 2U));
    if ((int16_t)(mem_rd16(data_seg, dst_off)) <= (int16_t)(0U)) goto L_05D5;
    acc = (uint16_t)(1U);
    goto L_05D7;
L_05D5:
    acc = (uint16_t)(0U);
L_05D7:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Execute subsystem operation
 * @address C70A:05DB (phys 0xC767B, 97 bytes)
 */
uint16_t sto_menu_handle_operation(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC70AU;
    uint16_t cur_val = 0U;

    cur_val = (uint16_t)(0U);
L_05E6:
    if ((int16_t)(cur_val) >= (int16_t)(0xAU)) goto L_0636;
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC70AU, 0xEB6U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC70AU, 0xEB2U)));
    data_seg = (uint16_t)(mem_rd16(0xC70AU, 0xEB4U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x10U))));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_061E;
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC70AU, 0xEBCU)));
    data_seg = (uint16_t)(mem_rd16(0xC70AU, 0xEBEU));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    goto L_0631;
L_061E:
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC70AU, 0xEBCU)));
    data_seg = (uint16_t)(mem_rd16(0xC70AU, 0xEBEU));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
L_0631:
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_05E6;
L_0636:
    (void)hi_word;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Process subsystem entry/record (init)
 * @address C70A:063C (phys 0xC76DC, 38 bytes)
 */
uint16_t sto_menu_process_entry_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC70AU;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC70AU, 0xEBCU)));
    data_seg = (uint16_t)(mem_rd16(0xC70AU, 0xEBEU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(2U)) goto L_065C;
    acc = (uint16_t)(1U);
    goto L_065E;
L_065C:
    acc = (uint16_t)(0U);
L_065E:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Execute subsystem operation (init)
 * @address C70A:0662 (phys 0xC7702, 83 bytes)
 */
uint16_t sto_menu_handle_operation_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC70AU;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC70AU, 0xEBCU)));
    data_seg = (uint16_t)(mem_rd16(0xC70AU, 0xEBEU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_068D;
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC70AU, 0xEBCU)));
    mem_wr16(data_seg, dst_off, (uint16_t)(2U));
    goto L_06B1;
L_068D:
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC70AU, 0xEBCU)));
    data_seg = (uint16_t)(mem_rd16(0xC70AU, 0xEBEU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(2U)) goto L_06B1;
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC70AU, 0xEBCU)));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
L_06B1:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Update touchscreen/softkey menu field (config)
 * @address C70A:06B5 (phys 0xC7755, 77 bytes)
 */
uint16_t sto_menu_update_touch_field_config(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC70AU;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    cur_val = (uint16_t)(0U);
L_06C2:
    if ((int16_t)(cur_val) >= (int16_t)(0xAU)) goto L_06FC;
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC70AU, 0xEBCU)));
    data_seg = (uint16_t)(mem_rd16(0xC70AU, 0xEBEU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(2U)) goto L_06F7;
    tmp_word = (uint16_t)(0x57U);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    state_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
L_06F7:
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_06C2;
L_06FC:
    (void)state_val;
    (void)tmp_word;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Process subsystem entry/record (reset)
 * @address C70A:0702 (phys 0xC77A2, 64 bytes)
 */
uint16_t sto_menu_process_entry_reset(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC70AU;
    uint16_t cur_val = 0U;

    cur_val = (uint16_t)(0U);
L_070D:
    if ((int16_t)(cur_val) >= (int16_t)(0xAU)) goto L_073C;
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC70AU, 0xEBCU)));
    data_seg = (uint16_t)(mem_rd16(0xC70AU, 0xEBEU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0737;
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC70AU, 0xEBCU)));
    mem_wr16(data_seg, dst_off, (uint16_t)(2U));
L_0737:
    cur_val = (uint16_t)((uint16_t)(cur_val) + 1U);
    goto L_070D;
L_073C:
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Update touchscreen/softkey menu field (open)
 * @address C70A:1300 (phys 0xC83A0, 31 bytes)
 */
uint16_t sto_menu_update_touch_field_open(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    if ((uint16_t)(mode_arg) != (uint16_t)(1U)) goto L_1319;
    acc = (uint16_t)(0xFU);
    acc = ui_fmt_process_entry_reset(acc);
    goto L_131B;
L_1319:
    acc = (uint16_t)(0U);
L_131B:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Read/return compact state flag or constant (reset)
 * @address C70A:131F (phys 0xC83BF, 12 bytes)
 */
uint16_t sto_menu_get_state_flag_reset(void)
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
 * @brief Waveform storage/trigger menu: Format mode/state string via switch table
 * @address C70A:132B (phys 0xC83CB, 310 bytes)
 */
uint16_t sto_menu_format_mode_switch(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC70AU;
    uint16_t extra_seg = 0xC70AU;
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

    dst_off = (uint16_t)(mode_arg);
    SET_LO(count, 3U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xC70AU, (uint16_t)(dst_off + 0x1C0U)));
    hi_word = (uint16_t)(mem_rd16(0xC70AU, (uint16_t)(dst_off + 0x1C2U)));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mode_arg);
    SET_LO(count, 3U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xC70AU, (uint16_t)(dst_off + 0x1C4U)));
    hi_word = (uint16_t)(mem_rd16(0xC70AU, (uint16_t)(dst_off + 0x1C6U)));
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    src_off = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    extra_seg = (uint16_t)(stack_seg);
    retry_cnt = (uint16_t)(src_off);
    match_flag = (uint16_t)(extra_seg);
    dst_off = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    data_seg = (uint16_t)(stack_seg);
    res_code = (uint16_t)(dst_off);
    active_id = (uint16_t)(data_seg);
    acc = (uint16_t)(0U);
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    /* cwde  */
    mem_wr8(extra_seg, src_off, (uint8_t)(LO_BYTE(acc)));
    acc = (uint16_t)(mode_arg);
    if ((uint16_t)(acc) <= (uint16_t)(3U)) goto L_138A;
    goto L_1422;
L_138A:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        default: break;
    }
    fpu_wait();
    mem_wr8(stack_seg, (uint16_t)(frame_bp + src_off - 0x4300U), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off - 0x4300U))) + (uint8_t)(HI_BYTE(acc))));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(HI_BYTE(count)));
    mem_wr8(stack_seg, (uint16_t)(frame_bp + src_off + 0x4BU), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off + 0x4BU))) + (uint8_t)(LO_BYTE(base))));
    /* jp 0x133d */
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) & (uint8_t)(0U));
    acc = (uint16_t)(0x2DDU);
    acc = sprintf_b(retry_cnt, match_flag, acc, 0xC70AU);
    goto L_1422;
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(2U);
    acc = (uint16_t)(0x24U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xC70AU, (uint16_t)(dst_off + 0x1E0U)));
    hi_word = (uint16_t)(mem_rd16(0xC70AU, (uint16_t)(dst_off + 0x1E2U)));
    goto L_141C;
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0x24U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(cur_val) != (uint16_t)(1U)) goto L_1412;
    acc = (uint16_t)(mem_rd16(0xC70AU, 0x1B4U));
    hi_word = (uint16_t)(mem_rd16(0xC70AU, 0x1B6U));
    goto L_141C;
L_1412:
    acc = (uint16_t)(mem_rd16(0xC70AU, 0x1B8U));
    hi_word = (uint16_t)(mem_rd16(0xC70AU, 0x1BAU));
L_141C:
    retry_cnt = (uint16_t)(acc);
    match_flag = (uint16_t)(hi_word);
L_1422:
    acc = (uint16_t)(0x2E1U);
    acc = sprintf_b(mem_rd16(0xC70AU, 0x1BCU), mem_rd16(0xC70AU, 0x1BEU), acc, 0xC70AU, loop_idx, tmp_word, entry_seg, entry_off, retry_cnt, match_flag, res_code, active_id);
    acc = (uint16_t)(mem_rd16(0xC70AU, 0x1BCU));
    hi_word = (uint16_t)(mem_rd16(0xC70AU, 0x1BEU));
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Dispatch operation via switch jump table (reset)
 * @address C70A:1461 (phys 0xC8501, 83 bytes)
 */
uint16_t sto_menu_dispatch_state_reset(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC70AU;
    uint16_t extra_seg = 0xC70AU;
    uint16_t carry_bit = 0U;

    acc = (uint16_t)(mode_arg);
    if ((uint16_t)(acc) > (uint16_t)(3U)) return acc;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        default: break;
    }
    extra_seg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + dst_off)));
    mem_wr8(data_seg, (uint16_t)(base + dst_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + dst_off))) + (uint8_t)(0x95U)));
    mem_wr16(data_seg, (uint16_t)(src_off - 0x38FFU), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(src_off - 0x38FFU))) + (uint16_t)(base)));
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    count = (uint16_t)(count - 1U);
    if (count != 0U) return acc;
    SET_HI(base, (uint8_t)(HI_BYTE(base)) + (uint8_t)(LO_BYTE(acc)));
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    SET_LO(acc, inb(0x000FU));
    SET_LO(base, (uint8_t)(LO_BYTE(base)) + (uint8_t)(HI_BYTE(count)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(dst_off) + carry_bit);
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    count = (uint16_t)(count - 1U);
    if (count != 0U) return acc;
    SET_LO(base, (uint8_t)(LO_BYTE(base)) + (uint8_t)(HI_BYTE(count)));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(0xC7U));
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    count = (uint16_t)(count - 1U);
    if (count != 0U) return acc;
    SET_LO(base, (uint8_t)(LO_BYTE(base)) + (uint8_t)(HI_BYTE(count)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x46C7U));
    count = (uint16_t)(count - 1U);
    if (count != 0U) return acc;
    mem_wr8(data_seg, 0x468DU, (uint8_t)((uint8_t)(mem_rd8(data_seg, 0x468DU)) + (uint8_t)(LO_BYTE(hi_word))));
    fpu_wait(); /* ficom word ptr [bx + si - 0x66] */
    /* aaa  */
    sw_interrupt(0x83U);
    acc = (uint16_t)(mem_rd16(data_seg, src_off));
    extra_seg = mem_rd16(data_seg, (uint16_t)(src_off + 2U));
    (void)extra_seg;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Update touchscreen/softkey menu field (close)
 * @address C70A:1630 (phys 0xC86D0, 51 bytes)
 */
uint16_t sto_menu_update_touch_field_close(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC70AU;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x6FU);
    acc = channel_selector_build_groups(acc);
    dst_off = (uint16_t)(mem_rd16(0xC70AU, 0x698U));
    data_seg = mem_rd16(0xC70AU, (uint16_t)(0x698U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    acc = common_rom_e93e_0af1_fn();
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_165F;
    acc = (uint16_t)(0x23CU);
    acc = ui_fmt_process_entry(acc);
L_165F:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Format mode/state string via switch table (init)
 * @address C70A:1663 (phys 0xC8703, 155 bytes)
 */
uint16_t sto_menu_format_mode_switch_init(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC70AU;
    uint16_t carry_bit = 0U;
    uint16_t cur_val = 0U;

    SET_LO(cur_val, 0U);
    dst_off = (uint16_t)(mem_rd16(0xC70AU, 0x698U));
    data_seg = mem_rd16(0xC70AU, (uint16_t)(0x698U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) > (uint16_t)(4U)) goto L_16EE;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        default: break;
    }
    src_off = (uint16_t)(0U);
    mem_wr8(data_seg, (uint16_t)(base + dst_off - 0x7400U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + dst_off - 0x7400U))) + (uint8_t)(LO_BYTE(acc))));
    mem_wr8(data_seg, (uint16_t)(base - 0x5E00U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base - 0x5E00U))) + (uint8_t)(LO_BYTE(hi_word))));
    mem_wr8(data_seg, 0x468DU, (uint8_t)((uint8_t)(mem_rd8(data_seg, 0x468DU)) + (uint8_t)(LO_BYTE(hi_word))));
    carry_bit ^= 1U;
    acc = (uint16_t)(0x44U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2BU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0xA02U);
    goto L_16DB;
    acc = (uint16_t)(0xA39U);
    acc = (uint16_t)(0xA30U);
    goto L_16DB;
    acc = (uint16_t)(0xA5AU);
    acc = (uint16_t)(0xA51U);
    goto L_16DB;
    acc = (uint16_t)(0xA7BU);
    acc = (uint16_t)(0xA72U);
    goto L_16DB;
    acc = (uint16_t)(0xA9CU);
    acc = (uint16_t)(0xA93U);
L_16DB:
    acc = sprintf_b(mem_rd16(0xC70AU, 0x69CU), mem_rd16(0xC70AU, 0x69EU), acc, 0xC70AU, acc, 0xC70AU);
L_16EE:
    acc = (uint16_t)(mem_rd16(0xC70AU, 0x69CU));
    hi_word = (uint16_t)(mem_rd16(0xC70AU, 0x69EU));
    (void)src_off;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Format mode/state string via switch table (reset)
 * @address C70A:16FE (phys 0xC879E, 471 bytes)
 */
uint16_t sto_menu_format_mode_switch_reset(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC70AU;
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

    dst_off = (uint16_t)(mem_rd16(0xC70AU, 0x698U));
    data_seg = mem_rd16(0xC70AU, (uint16_t)(0x698U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_1713;
    goto L_17F2;
L_1713:
    acc = (uint16_t)(mode_arg);
    if ((uint16_t)(acc) <= (uint16_t)(4U)) goto L_171E;
    goto L_18C5;
L_171E:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        default: break;
    }
    mem_wr16(data_seg, (uint16_t)(base + dst_off), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + dst_off))) + (uint16_t)(acc)));
    base = (uint16_t)(0U);
    mem_wr16(stack_seg, (uint16_t)(frame_bp + 0x1U), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x1U))) + (uint16_t)(dst_off)));
    mem_wr16(data_seg, 0x468DU, (uint16_t)((uint16_t)(mem_rd16(data_seg, 0x468DU)) + (uint16_t)(hi_word)));
    acc = (uint16_t)(0x24U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(0xAB4U);
L_1752:
    acc = sprintf_b(mem_rd16(0xC70AU, 0x69CU), mem_rd16(0xC70AU, 0x69EU), acc, 0xC70AU, acc, stack_seg);
    goto L_18C5;
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(0x23U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(0xAE4U);
    goto L_1752;
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(0x22U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(0xB14U);
    goto L_1752;
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(0xB44U);
    goto L_1752;
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(0xB74U);
    goto L_1752;
L_17F2:
    dst_off = (uint16_t)(mem_rd16(0xC70AU, 0x698U));
    data_seg = mem_rd16(0xC70AU, (uint16_t)(0x698U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    if ((uint16_t)(acc) > (uint16_t)(3U)) goto L_182D;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        default: break;
    }
    count = (uint16_t)(count - 1U);
    if (count != 0U) return acc;
    outw(0x0001U, (uint16_t)(acc));
    outb(hi_word, (uint8_t)(LO_BYTE(acc)));
    frame_bp = (uint16_t)((uint16_t)(frame_bp) + (uint16_t)(src_off));
    mem_wr16(data_seg, 0x68BU, (uint16_t)((uint16_t)(mem_rd16(data_seg, 0x68BU)) + (uint16_t)(frame_bp)));
    SET_LO(acc, mem_rd8(data_seg, 0xEB06U));
    frame_bp = (uint16_t)((uint16_t)(frame_bp) + (uint16_t)(mem_rd16(data_seg, 0x68BU)) + carry_bit);
    mem_wr8(data_seg, 0xEB06U, (uint8_t)(LO_BYTE(acc)));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(0x2EU));
    acc = (uint16_t)(mem_rd16(data_seg, 0x6A4U));
    goto L_182A;
    acc = (uint16_t)(mem_rd16(0xC70AU, 0x6A6U));
L_182A:
    cur_val = (uint16_t)(acc);
L_182D:
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    state_val = (uint16_t)(acc);
    if ((uint16_t)(mode_arg) != (uint16_t)(4U)) goto L_1853;
    acc = (uint16_t)(0xBA4U);
    acc = sprintf_b(mem_rd16(0xC70AU, 0x69CU), mem_rd16(0xC70AU, 0x69EU), acc, 0xC70AU);
    goto L_18C5;
L_1853:
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xC70AU, (uint16_t)(dst_off + 0x6A8U)));
    tmp_word = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    loop_idx = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(cur_val));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(state_val));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(0xBD7U);
    acc = sprintf_b(mem_rd16(0xC70AU, 0x69CU), mem_rd16(0xC70AU, 0x69EU), acc, 0xC70AU, tmp_word, acc, stack_seg, loop_idx, acc, stack_seg);
L_18C5:
    acc = (uint16_t)(mem_rd16(0xC70AU, 0x69CU));
    hi_word = (uint16_t)(mem_rd16(0xC70AU, 0x69EU));
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Format mode/state string via switch table (setup)
 * @address C70A:18D5 (phys 0xC8975, 122 bytes)
 */
uint16_t sto_menu_format_mode_switch_setup(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC70AU;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xC70AU, 0x698U));
    data_seg = mem_rd16(0xC70AU, (uint16_t)(0x698U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) > (uint16_t)(4U)) goto L_1941;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        default: break;
    }
    SET_LO(hi_word, (uint8_t)(LO_BYTE(hi_word)) + (uint8_t)(HI_BYTE(acc)));
    SET_LO(base, (uint8_t)(LO_BYTE(base)) + (uint8_t)(HI_BYTE(base)));
    SET_HI(count, (uint8_t)(HI_BYTE(count)) + (uint8_t)(LO_BYTE(hi_word)));
    SET_HI(hi_word, (uint8_t)(HI_BYTE(hi_word)) + (uint8_t)(HI_BYTE(count)));
    SET_LO(count, (uint8_t)(LO_BYTE(count)) + (uint8_t)(mem_rd8(data_seg, 0xFB8U)));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(0x50U));
    acc = (uint16_t)(0xC06U);
    goto L_192E;
    acc = (uint16_t)(0xC31U);
    acc = (uint16_t)(0xC28U);
    goto L_192E;
    acc = (uint16_t)(0xC61U);
    acc = (uint16_t)(0xC58U);
    goto L_192E;
    acc = (uint16_t)(0xC91U);
    acc = (uint16_t)(0xC88U);
    goto L_192E;
    acc = (uint16_t)(0xCC1U);
    acc = (uint16_t)(0xCB8U);
L_192E:
    acc = sprintf_b(mem_rd16(0xC70AU, 0x69CU), mem_rd16(0xC70AU, 0x69EU), acc, 0xC70AU, acc, 0xC70AU);
L_1941:
    acc = (uint16_t)(mem_rd16(0xC70AU, 0x69CU));
    hi_word = (uint16_t)(mem_rd16(0xC70AU, 0x69EU));
    frame_bp = (uint16_t)(0xC70AU);
    dst_off = (uint16_t)(acc);
    src_off = (uint16_t)(0xC70AU);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Format mode/state string via switch table (config)
 * @address C70A:194F (phys 0xC89EF, 889 bytes)
 */
uint16_t sto_menu_format_mode_switch_config(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC70AU;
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

    SET_LO(cur_val, 0U);
    SET_LO(state_val, 0U);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    work_word = (uint16_t)(acc);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    match_flag = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0xC70AU, 0x698U));
    data_seg = mem_rd16(0xC70AU, (uint16_t)(0x698U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) <= (uint16_t)(4U)) goto L_1981;
    goto L_1CB3;
L_1981:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        default: break;
    }
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xC7U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x5BU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x5EFU));
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    saved_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2EU);
    acc = trampoline_b1_aae8_0009(acc, acc, saved_val, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(saved_val);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2EU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2DU);
    acc = trampoline_b1_aae8_0009(acc, acc, mode_arg, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2BU);
    acc = trampoline_b1_aae8_0009(acc, acc, mode_arg, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0xCE8U);
    acc = sprintf_b(mem_rd16(0xC70AU, 0x69CU), mem_rd16(0xC70AU, 0x69EU), acc, 0xC70AU, work_word, loop_idx, tmp_word, match_flag, entry_seg, entry_off, acc, stack_seg, acc, stack_seg);
    if ((int16_t)(mode_arg) >= (int16_t)(4U)) goto L_1A36;
    goto L_1CB8;
L_1A36:
    acc = (uint16_t)(0xD12U);
    acc = sprintf_b(mem_rd16(0xC70AU, 0x69CU), mem_rd16(0xC70AU, 0x69EU), acc, 0xC70AU);
    goto L_1CB8;
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(8U));
    saved_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2EU);
    acc = trampoline_b1_aae8_0009(acc, acc, saved_val, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(saved_val);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2EU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(4U));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2DU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(4U));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2BU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0xD45U);
L_1AE1:
    acc = sprintf_b(mem_rd16(0xC70AU, 0x69CU), mem_rd16(0xC70AU, 0x69EU), acc, 0xC70AU, work_word, loop_idx, tmp_word, match_flag, entry_seg, entry_off, acc, stack_seg, acc, stack_seg);
    goto L_1CB8;
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x28U));
    saved_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2EU);
    acc = trampoline_b1_aae8_0009(acc, acc, saved_val, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(saved_val);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2EU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x14U));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2DU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x14U));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2BU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0xD6FU);
    goto L_1AE1;
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x48U));
    saved_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2EU);
    acc = trampoline_b1_aae8_0009(acc, acc, saved_val, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(saved_val);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2EU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x24U));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2DU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x24U));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2BU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0xD99U);
    goto L_1AE1;
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x68U));
    saved_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2EU);
    acc = trampoline_b1_aae8_0009(acc, acc, saved_val, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(saved_val);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2EU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x34U));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2DU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x34U));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x2BU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0xDC3U);
    goto L_1AE1;
L_1CB3:
    acc = fatal_panic_vector(0xC70AU, work_word, loop_idx, tmp_word, match_flag, entry_seg, entry_off, acc, stack_seg, acc, stack_seg, 0xC70AU, work_word, loop_idx, tmp_word, match_flag, entry_seg, entry_off, acc, stack_seg, acc, stack_seg, 0xC70AU, work_word, loop_idx, tmp_word, match_flag, entry_seg, entry_off, acc, stack_seg, acc, stack_seg);
L_1CB8:
    acc = (uint16_t)(mem_rd16(0xC70AU, 0x69CU));
    hi_word = (uint16_t)(mem_rd16(0xC70AU, 0x69EU));
    (void)base;
    (void)hi_word;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Update touchscreen/softkey menu field (start)
 * @address C70A:24A0 (phys 0xC9540, 74 bytes)
 */
uint16_t sto_menu_update_touch_field_start(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(6U);
    acc = (uint16_t)(0x25U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(loop_idx) != (uint16_t)(0U)) goto L_24CD;
    cur_val = (uint16_t)(1U);
    goto L_24D2;
L_24CD:
    cur_val = (uint16_t)(0U);
L_24D2:
    state_val = (uint16_t)(0x79U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Format display/output text string
 * @address C70A:24EA (phys 0xC958A, 95 bytes)
 */
uint16_t sto_menu_format_label_text(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(6U);
    acc = (uint16_t)(0x25U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(tmp_word) != (uint16_t)(0U)) goto L_2515;
    acc = (uint16_t)(0x4F4U);
    goto L_2518;
L_2515:
    acc = (uint16_t)(0x4F8U);
L_2518:
    hi_word = (uint16_t)(0xC70AU);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = (uint16_t)(0x8ADU);
    acc = (uint16_t)(0x8A4U);
    acc = (uint16_t)(0x894U);
    acc = sprintf_b(mem_rd16(0xC70AU, 0x4ECU), mem_rd16(0xC70AU, 0x4EEU), acc, 0xC70AU, acc, 0xC70AU, acc, 0xC70AU, acc, hi_word);
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Update touchscreen/softkey menu field (stop)
 * @address C70A:2549 (phys 0xC95E9, 74 bytes)
 */
uint16_t sto_menu_update_touch_field_stop(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(7U);
    acc = (uint16_t)(0x25U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(loop_idx) != (uint16_t)(0U)) goto L_2576;
    cur_val = (uint16_t)(1U);
    goto L_257B;
L_2576:
    cur_val = (uint16_t)(0U);
L_257B:
    state_val = (uint16_t)(0x7AU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Format display/output text string (init)
 * @address C70A:2593 (phys 0xC9633, 95 bytes)
 */
uint16_t sto_menu_format_label_text_init(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(7U);
    acc = (uint16_t)(0x25U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(tmp_word) != (uint16_t)(0U)) goto L_25BE;
    acc = (uint16_t)(0x4F4U);
    goto L_25C1;
L_25BE:
    acc = (uint16_t)(0x4F8U);
L_25C1:
    hi_word = (uint16_t)(0xC70AU);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = (uint16_t)(0x8D0U);
    acc = (uint16_t)(0x8C5U);
    acc = (uint16_t)(0x8B5U);
    acc = sprintf_b(mem_rd16(0xC70AU, 0x4ECU), mem_rd16(0xC70AU, 0x4EEU), acc, 0xC70AU, acc, 0xC70AU, acc, 0xC70AU, acc, hi_word);
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Update touchscreen/softkey menu field (update)
 * @address C70A:25F2 (phys 0xC9692, 74 bytes)
 */
uint16_t sto_menu_update_touch_field_update(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(5U);
    acc = (uint16_t)(0x25U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(loop_idx) != (uint16_t)(0U)) goto L_261F;
    cur_val = (uint16_t)(1U);
    goto L_2624;
L_261F:
    cur_val = (uint16_t)(0U);
L_2624:
    state_val = (uint16_t)(0x121U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Format display/output text string (reset)
 * @address C70A:263C (phys 0xC96DC, 95 bytes)
 */
uint16_t sto_menu_format_label_text_reset(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(5U);
    acc = (uint16_t)(0x25U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(tmp_word) != (uint16_t)(0U)) goto L_2667;
    acc = (uint16_t)(0x4F4U);
    goto L_266A;
L_2667:
    acc = (uint16_t)(0x4F8U);
L_266A:
    hi_word = (uint16_t)(0xC70AU);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = (uint16_t)(0x8F0U);
    acc = (uint16_t)(0x8E8U);
    acc = (uint16_t)(0x8D8U);
    acc = sprintf_b(mem_rd16(0xC70AU, 0x4ECU), mem_rd16(0xC70AU, 0x4EEU), acc, 0xC70AU, acc, 0xC70AU, acc, 0xC70AU, acc, hi_word);
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Update touchscreen/softkey menu field (refresh)
 * @address C70A:269B (phys 0xC973B, 83 bytes)
 */
uint16_t sto_menu_update_touch_field_refresh(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    state_val = (uint16_t)(0x79U);
    cur_val = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    state_val = (uint16_t)(0x7AU);
    cur_val = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    state_val = (uint16_t)(0x121U);
    cur_val = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Read/return compact state flag or constant (setup)
 * @address C70A:26EE (phys 0xC978E, 16 bytes)
 */
uint16_t sto_menu_get_state_flag_setup(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC70AU;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xC70AU, 0x4F0U));
    data_seg = mem_rd16(0xC70AU, (uint16_t)(0x4F0U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Update touchscreen/softkey menu field (apply)
 * @address C70A:26FE (phys 0xC979E, 32 bytes)
 */
uint16_t sto_menu_update_touch_field_apply(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    cur_val = (uint16_t)(0xAEU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Process subsystem entry/record (setup)
 * @address C70A:271E (phys 0xC97BE, 51 bytes)
 */
uint16_t sto_menu_process_entry_setup(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(4U);
    acc = (uint16_t)(0x25U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)(cur_val);
    if ((uint16_t)(acc) != (uint16_t)(mode_arg)) goto L_2749;
    acc = (uint16_t)(1U);
    goto L_274B;
L_2749:
    acc = (uint16_t)(0U);
L_274B:
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Update touchscreen/softkey menu field (commit)
 * @address C70A:2751 (phys 0xC97F1, 38 bytes)
 */
uint16_t sto_menu_update_touch_field_commit(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    state_val = (uint16_t)(0x122U);
    acc = (uint16_t)(mode_arg);
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Update touchscreen/softkey menu field (sync)
 * @address C70A:2777 (phys 0xC9817, 21 bytes)
 */
uint16_t sto_menu_update_touch_field_sync(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x13U);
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
 * @brief Waveform storage/trigger menu: Format mode/state string via switch table (open)
 * @address C70A:278C (phys 0xC982C, 309 bytes)
 */
uint16_t sto_menu_format_mode_switch_open(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC70AU;
    uint16_t extra_seg = 0xC70AU;
    uint16_t stack_seg = 0U;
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

    dst_off = (uint16_t)(mode_arg);
    SET_LO(count, 3U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xC70AU, (uint16_t)(dst_off + 0x4FCU)));
    hi_word = (uint16_t)(mem_rd16(0xC70AU, (uint16_t)(dst_off + 0x4FEU)));
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mode_arg);
    SET_LO(count, 3U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xC70AU, (uint16_t)(dst_off + 0x500U)));
    hi_word = (uint16_t)(mem_rd16(0xC70AU, (uint16_t)(dst_off + 0x502U)));
    saved_val = (uint16_t)(acc);
    entry_seg = (uint16_t)(hi_word);
    src_off = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    extra_seg = (uint16_t)(stack_seg);
    active_id = (uint16_t)(src_off);
    retry_cnt = (uint16_t)(extra_seg);
    dst_off = (uint16_t)((uint16_t)(uintptr_t)&match_flag);
    data_seg = (uint16_t)(stack_seg);
    field_off = (uint16_t)(dst_off);
    res_code = (uint16_t)(data_seg);
    acc = (uint16_t)(0U);
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    /* cwde  */
    mem_wr8(extra_seg, src_off, (uint8_t)(LO_BYTE(acc)));
    acc = (uint16_t)(mode_arg);
    if ((uint16_t)(acc) <= (uint16_t)(3U)) goto L_27EB;
    goto L_288C;
L_27EB:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        default: break;
    }
    stack_sp = (uint16_t)(0U);
    count = (uint16_t)((uint16_t)(count) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + dst_off - 0x4EFDU))));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(flags_arg));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x25U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc);
    acc = (uint16_t)(0x936U);
    acc = sprintf_b(active_id, retry_cnt, acc, 0xC70AU, tmp_word);
    goto L_288C;
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(2U);
L_2834:
    acc = (uint16_t)(0x25U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(cur_val) != (uint16_t)(0U)) goto L_284C;
    acc = (uint16_t)(0x4F4U);
    goto L_2884;
L_284C:
    acc = (uint16_t)(0x4F8U);
    goto L_2884;
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    goto L_2834;
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(2U);
    acc = (uint16_t)(9U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(state_val) != (uint16_t)(0U)) goto L_2881;
    acc = (uint16_t)(0x524U);
    goto L_2884;
L_2881:
    acc = (uint16_t)(0x51CU);
L_2884:
    hi_word = (uint16_t)(0xC70AU);
    active_id = (uint16_t)(acc);
    retry_cnt = (uint16_t)(hi_word);
L_288C:
    acc = (uint16_t)(0x93CU);
    acc = sprintf_b(mem_rd16(0xC70AU, 0x4ECU), mem_rd16(0xC70AU, 0x4EEU), acc, 0xC70AU, entry_off, loop_idx, saved_val, entry_seg, active_id, retry_cnt, field_off, res_code);
    (void)stack_sp;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Dispatch operation via switch jump table (setup)
 * @address C70A:28C1 (phys 0xC9961, 202 bytes)
 */
uint16_t sto_menu_dispatch_state_setup(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;

    cur_val = (uint16_t)(1U);
    acc = (uint16_t)(mode_arg);
    if ((uint16_t)(acc) <= (uint16_t)(3U)) goto L_28D9;
    goto L_296D;
L_28D9:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        default: break;
    }
    hi_word = (uint16_t)((uint16_t)(hi_word) - 1U);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x56U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x81U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xA8U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0xC7U));
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_2922;
    SET_HI(base, (uint8_t)(HI_BYTE(base)) + (uint8_t)(LO_BYTE(acc)));
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_2906;
    SET_LO(base, (uint8_t)(LO_BYTE(base)) + (uint8_t)(HI_BYTE(count)));
    if ((int8_t)(LO_BYTE(base)) < (int8_t)(0U)) return acc;
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(2U);
    acc = (uint16_t)(0x25U);
L_2906:
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc);
    tmp_word = (uint16_t)(0x77U);
    if ((uint16_t)(entry_off) != (uint16_t)(0U)) goto L_2944;
L_2919:
    acc = (uint16_t)(1U);
L_291C:
    state_val = (uint16_t)(acc);
    goto L_2972;
L_2922:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x25U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    tmp_word = (uint16_t)(0x76U);
    if ((uint16_t)(entry_off) == (uint16_t)(0U)) goto L_2919;
L_2944:
    acc = (uint16_t)(0U);
    goto L_291C;
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(2U);
    acc = (uint16_t)(9U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    tmp_word = (uint16_t)(0x7EU);
    if ((uint16_t)(entry_seg) != (uint16_t)(1U)) goto L_2919;
    goto L_2944;
L_296D:
    cur_val = (uint16_t)(0U);
L_2972:
    if ((uint16_t)(cur_val) != (uint16_t)(1U)) goto L_2985;
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
L_2985:
    (void)state_val;
    (void)tmp_word;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Update touchscreen/softkey menu field (flush)
 * @address C70A:2EA0 (phys 0xC9F40, 56 bytes)
 */
uint16_t sto_menu_update_touch_field_flush(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC70AU, 0x2DEU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0xC70AU, (uint16_t)(dst_off + 0x2ECU)));
    if ((uint16_t)(acc) != (uint16_t)(0x34U)) goto L_2ED2;
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC70AU, 0x2DEU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = ui_fmt_process_entry_reset(mem_rd16(0xC70AU, (uint16_t)(dst_off + 0x2F0U)));
    goto L_2ED4;
L_2ED2:
    acc = (uint16_t)(0U);
L_2ED4:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)hi_word;
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Read/return compact state flag or constant (config)
 * @address C70A:2ED8 (phys 0xC9F78, 12 bytes)
 */
uint16_t sto_menu_get_state_flag_config(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(9U);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Format mode/state string via switch table (close)
 * @address C70A:2EE4 (phys 0xC9F84, 536 bytes)
 */
uint16_t sto_menu_format_mode_switch_close(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC70AU;
    uint16_t extra_seg = 0xC70AU;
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

    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC70AU, 0x2DEU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0xC70AU, (uint16_t)(dst_off + 0x2E4U)));
    hi_word = (uint16_t)(mem_rd16(0xC70AU, (uint16_t)(dst_off + 0x2E6U)));
    work_word = (uint16_t)(acc);
    saved_val = (uint16_t)(hi_word);
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC70AU, 0x2DEU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0xC70AU, (uint16_t)(dst_off + 0x2E8U)));
    hi_word = (uint16_t)(mem_rd16(0xC70AU, (uint16_t)(dst_off + 0x2EAU)));
    retry_cnt = (uint16_t)(acc);
    match_flag = (uint16_t)(hi_word);
    src_off = (uint16_t)((uint16_t)(uintptr_t)&active_id);
    extra_seg = (uint16_t)(stack_seg);
    field_seg = (uint16_t)(src_off);
    field_off = (uint16_t)(extra_seg);
    dst_off = (uint16_t)((uint16_t)(uintptr_t)&res_code);
    data_seg = (uint16_t)(stack_seg);
    next_idx = (uint16_t)(dst_off);
    byte_val = (uint16_t)(data_seg);
    acc = (uint16_t)(0U);
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    /* cwde  */
    mem_wr8(extra_seg, src_off, (uint8_t)(LO_BYTE(acc)));
    acc = (uint16_t)(mode_arg);
    if ((uint16_t)(acc) <= (uint16_t)(8U)) goto L_2F49;
    goto L_30BD;
L_2F49:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        default: break;
    }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off)));
    extra_seg = mem_rd16(data_seg, (uint16_t)((uint16_t)(base + src_off) + 2U));
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_2F56;
L_2F56:
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) + 1U));
    acc = (uint16_t)((uint16_t)(acc) ^ (uint16_t)(0x6101U));
    mem_wr16(data_seg, (uint16_t)(dst_off - 0x4AFFU), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off - 0x4AFFU))) + (uint16_t)(count)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(stack_sp));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(frame_bp));
    mem_wr16(stack_seg, (uint16_t)(frame_bp + src_off), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + src_off))) + (uint16_t)(base)));
    acc = (uint16_t)(0x504U);
    acc = sprintf_b(field_seg, field_off, acc, 0xC70AU);
    goto L_30BD;
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
L_2F8B:
    acc = (uint16_t)(0x26U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    dst_off = (uint16_t)(cur_val);
    goto L_30A9;
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(2U);
    acc = (uint16_t)(0x26U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x12U)));
    acc = fpu_push_double();
    acc = (uint16_t)(0x50AU);
L_2FC3:
    acc = sprintf_len(field_seg, field_off, acc, 0xC70AU);
    goto L_30BD;
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0x26U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    dst_off = (uint16_t)(state_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xC70AU, (uint16_t)(dst_off + 0x362U)));
    hi_word = (uint16_t)(mem_rd16(0xC70AU, (uint16_t)(dst_off + 0x364U)));
    goto L_30B7;
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(6U);
    acc = (uint16_t)(0x26U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    dst_off = (uint16_t)(tmp_word);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xC70AU, (uint16_t)(dst_off + 0x36EU)));
    hi_word = (uint16_t)(mem_rd16(0xC70AU, (uint16_t)(dst_off + 0x370U)));
    goto L_30B7;
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(5U);
    acc = (uint16_t)(0x26U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x12U)));
    acc = fpu_push_double();
    acc = (uint16_t)(0x50EU);
    goto L_2FC3;
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(9U);
    acc = (uint16_t)(0x26U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    dst_off = (uint16_t)(entry_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xC70AU, (uint16_t)(dst_off + 0x382U)));
    hi_word = (uint16_t)(mem_rd16(0xC70AU, (uint16_t)(dst_off + 0x384U)));
    goto L_30B7;
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(4U);
    goto L_2F8B;
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(8U);
    acc = (uint16_t)(0x26U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    dst_off = (uint16_t)(loop_idx);
L_30A9:
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xC70AU, (uint16_t)(dst_off + 0x37AU)));
    hi_word = (uint16_t)(mem_rd16(0xC70AU, (uint16_t)(dst_off + 0x37CU)));
L_30B7:
    field_seg = (uint16_t)(acc);
    field_off = (uint16_t)(hi_word);
L_30BD:
    acc = (uint16_t)(0x514U);
    acc = sprintf_b(mem_rd16(0xC70AU, 0x2E0U), mem_rd16(0xC70AU, 0x2E2U), acc, 0xC70AU, work_word, saved_val, retry_cnt, match_flag, field_seg, field_off, next_idx, byte_val);
    acc = (uint16_t)(mem_rd16(0xC70AU, 0x2E0U));
    hi_word = (uint16_t)(mem_rd16(0xC70AU, 0x2E2U));
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Update touchscreen/softkey menu field (clear)
 * @address C70A:30FC (phys 0xCA19C, 130 bytes)
 */
uint16_t sto_menu_update_touch_field_clear(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC70AU, 0x2DEU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0xC70AU, (uint16_t)(dst_off + 0x2ECU)));
    tmp_word = (uint16_t)(acc);
    if ((uint16_t)(acc) != (uint16_t)(0x34U)) goto L_312F;
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC70AU, 0x2DEU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0xC70AU, (uint16_t)(dst_off + 0x2EEU)));
    state_val = (uint16_t)(acc);
    goto L_316B;
L_312F:
    if ((uint16_t)(mode_arg) != (uint16_t)(6U)) goto L_3159;
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(9U);
    acc = (uint16_t)(0x26U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    dst_off = (uint16_t)(entry_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xC70AU, (uint16_t)(dst_off + 0x392U)));
    goto L_3168;
L_3159:
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC70AU, 0x2DEU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0xC70AU, (uint16_t)(dst_off + 0x2EEU)));
L_3168:
    cur_val = (uint16_t)(acc);
L_316B:
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)hi_word;
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Read/return compact state flag or constant (open)
 * @address C70A:33F0 (phys 0xCA490, 9 bytes)
 */
uint16_t sto_menu_get_state_flag_open(void)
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
 * @brief Waveform storage/trigger menu: Invoke subsystem helper action
 * @address C70A:33F9 (phys 0xCA499, 32 bytes)
 */
uint16_t sto_menu_call_sub_action(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    cur_val = (uint16_t)(0x8FU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = common_rom_fad2_057b_fn(acc, stack_seg);
    (void)cur_val;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Update touchscreen/softkey menu field (drain)
 * @address C70A:3419 (phys 0xCA4B9, 32 bytes)
 */
uint16_t sto_menu_update_touch_field_drain(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC70AU, 0xD8U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = ui_fmt_process_entry_reset(mem_rd16(0xC70AU, (uint16_t)(dst_off + 0xE6U)));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)hi_word;
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Read/return compact state flag or constant (close)
 * @address C70A:3439 (phys 0xCA4D9, 12 bytes)
 */
uint16_t sto_menu_get_state_flag_close(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(1U);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Read/return compact state flag or constant (start)
 * @address C70A:3445 (phys 0xCA4E5, 12 bytes)
 */
uint16_t sto_menu_get_state_flag_start(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(6U);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Update compact parameter/status word (reset)
 * @address C70A:3451 (phys 0xCA4F1, 29 bytes)
 */
uint16_t sto_menu_set_param_word_reset(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC70AU, 0xD8U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0xC70AU, (uint16_t)(dst_off + 0xE2U)));
    hi_word = (uint16_t)(mem_rd16(0xC70AU, (uint16_t)(dst_off + 0xE4U)));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)hi_word;
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Format display/output text string (setup)
 * @address C70A:346E (phys 0xCA50E, 39 bytes)
 */
uint16_t sto_menu_format_label_text_setup(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC70AU;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xC70AU, 0xDEU));
    data_seg = mem_rd16(0xC70AU, (uint16_t)(0xDEU + 2U));
    acc = (uint16_t)(0x30EU);
    acc = sprintf_b(mem_rd16(0xC70AU, 0xDAU), mem_rd16(0xC70AU, 0xDCU), acc, 0xC70AU, mem_rd16(data_seg, dst_off));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Update touchscreen/softkey menu field (read)
 * @address C70A:3495 (phys 0xCA535, 50 bytes)
 */
uint16_t sto_menu_update_touch_field_read(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    state_val = (uint16_t)(0x34U);
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC70AU, 0xD8U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0xC70AU, (uint16_t)(dst_off + 0xE6U)));
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)hi_word;
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Invoke subsystem helper action (init)
 * @address C70A:3760 (phys 0xCA800, 26 bytes)
 */
uint16_t sto_menu_call_sub_action_init(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = common_dsy_sync_frame();
    if ((uint16_t)(acc) != (uint16_t)(8U)) goto L_3774;
    acc = (uint16_t)(1U);
    goto L_3776;
L_3774:
    acc = (uint16_t)(0U);
L_3776:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Dispatch operation via switch jump table (config)
 * @address C70A:377A (phys 0xCA81A, 239 bytes)
 */
uint16_t sto_menu_dispatch_state_config(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC70AU;
    uint16_t extra_seg = 0xC70AU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(mode_arg);
    if ((uint16_t)(acc) <= (uint16_t)(6U)) goto L_378A;
    goto L_3860;
L_378A:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        default: break;
    }
    count = (uint16_t)((uint16_t)(count) + 1U);
    mem_wr8(data_seg, dst_off, (uint8_t)((uint8_t)(mem_rd8(data_seg, dst_off)) + (uint8_t)(HI_BYTE(acc))));
    if ((int8_t)(mem_rd8(data_seg, dst_off)) <= (int8_t)(0U)) goto L_3799;
L_3799:
    { uint16_t swap_tmp = (uint16_t)(dst_off); dst_off = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    mem_wr8(data_seg, (uint16_t)(base + src_off - 0x3700U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off - 0x3700U))) + (uint8_t)(HI_BYTE(hi_word))));
    SET_LO(base, (uint8_t)(LO_BYTE(base)) + (uint8_t)(HI_BYTE(acc)));
    mem_wr8(data_seg, 0x3EC5U, (uint8_t)((uint8_t)(mem_rd8(data_seg, 0x3EC5U)) + (uint8_t)(HI_BYTE(count))));
    mem_fill8(extra_seg, dst_off, LO_BYTE(acc), 1U);
    count = (uint16_t)((uint16_t)(count) + (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off + 0x2845U))));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2AU)));
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(0xC70AU, 0x3B0U))) goto L_37C0;
L_37B8:
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(0xC70AU, 0x3AEU))) goto L_37C0;
    acc = (uint16_t)(1U);
    goto L_3865;
L_37C0:
    acc = (uint16_t)(0U);
    goto L_3865;
    dst_off = (uint16_t)(mem_rd16(0xC70AU, 0x3AAU));
    data_seg = mem_rd16(0xC70AU, (uint16_t)(0x3AAU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2AU)));
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(0xC70AU, 0x3B4U))) goto L_37C0;
    goto L_37B8;
    dst_off = (uint16_t)(mem_rd16(0xC70AU, 0x3AAU));
    data_seg = mem_rd16(0xC70AU, (uint16_t)(0x3AAU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2AU)));
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(0xC70AU, 0x3B8U))) goto L_37C0;
    goto L_37B8;
    dst_off = (uint16_t)(mem_rd16(0xC70AU, 0x3AAU));
    data_seg = mem_rd16(0xC70AU, (uint16_t)(0x3AAU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2AU)));
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(0xC70AU, 0x3BCU))) goto L_37C0;
    goto L_37B8;
    dst_off = (uint16_t)(mem_rd16(0xC70AU, 0x3AAU));
    data_seg = mem_rd16(0xC70AU, (uint16_t)(0x3AAU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2AU)));
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(0xC70AU, 0x3C0U))) goto L_37C0;
    goto L_37B8;
    dst_off = (uint16_t)(mem_rd16(0xC70AU, 0x3AAU));
    data_seg = mem_rd16(0xC70AU, (uint16_t)(0x3AAU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2AU)));
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(0xC70AU, 0x3C4U))) goto L_37C0;
    goto L_37B8;
    dst_off = (uint16_t)(mem_rd16(0xC70AU, 0x3AAU));
    data_seg = mem_rd16(0xC70AU, (uint16_t)(0x3AAU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x28U)));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2AU)));
    if ((uint16_t)(hi_word) == (uint16_t)(mem_rd16(0xC70AU, 0x3C8U))) goto L_3858;
    goto L_37C0;
L_3858:
    goto L_37B8;
L_3860:
    acc = fatal_panic_vector();
L_3865:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Dispatch operation via switch jump table (open)
 * @address C70A:3869 (phys 0xCA909, 354 bytes)
 */
uint16_t sto_menu_dispatch_state_open(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC70AU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;

    cur_val = (uint16_t)(0U);
    acc = (uint16_t)(mode_arg);
    if ((uint16_t)(acc) <= (uint16_t)(5U)) goto L_387F;
    goto L_39BD;
L_387F:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        default: break;
    }
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) ^ (uint8_t)(1U));
    hi_word = (uint16_t)((uint16_t)(hi_word) + (uint16_t)(count));
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(dst_off));
    mem_wr16(stack_seg, (uint16_t)(frame_bp + dst_off), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off))) + (uint16_t)(frame_bp)));
    SET_LO(count, (uint8_t)(LO_BYTE(count)) + (uint8_t)(LO_BYTE(hi_word)));
    mem_wr16(stack_seg, (uint16_t)(frame_bp + dst_off), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off))) + (uint16_t)(frame_bp)));
    if (((mem_rd8(data_seg, (uint16_t)(base + dst_off - 0x7702U))) & (0U)) != 0U) goto L_389F;
    goto L_39C2;
L_389F:
    acc = (uint16_t)(src_off);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC70AU, 0x3CEU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC70AU, 0x3CAU)));
    data_seg = (uint16_t)(mem_rd16(0xC70AU, 0x3CCU));
    if (((mem_rd16(data_seg, dst_off)) & (0x200U)) == 0U) goto L_38BD;
    acc = (uint16_t)(1U);
    goto L_38BF;
L_38BD:
    acc = (uint16_t)(0U);
L_38BF:
    cur_val = (uint16_t)((uint16_t)(cur_val) | (uint16_t)(acc));
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    return rom_far_call(0xC70AU, 0x3896U);
    src_off = (uint16_t)(0U);
L_38C7:
    if ((int16_t)(src_off) < (int16_t)(0x88U)) goto L_38D0;
    goto L_39C2;
L_38D0:
    acc = (uint16_t)(src_off);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC70AU, 0x3CEU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC70AU, 0x3CAU)));
    data_seg = (uint16_t)(mem_rd16(0xC70AU, 0x3CCU));
    if (((mem_rd16(data_seg, dst_off)) & (0x100U)) == 0U) goto L_3922;
    acc = (uint16_t)(src_off);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC70AU, 0x3CEU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC70AU, 0x3CAU)));
    if (((mem_rd16(data_seg, dst_off)) & (0x100U)) == 0U) goto L_3916;
    acc = (uint16_t)(src_off);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC70AU, 0x3CEU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC70AU, 0x3CAU)));
    if (((mem_rd16(data_seg, dst_off)) & (8U)) == 0U) goto L_3916;
    acc = (uint16_t)(1U);
    goto L_3918;
L_3916:
    acc = (uint16_t)(0U);
L_3918:
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_3922;
    acc = (uint16_t)(1U);
    goto L_3924;
L_3922:
    acc = (uint16_t)(0U);
L_3924:
    cur_val = (uint16_t)((uint16_t)(cur_val) | (uint16_t)(acc));
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_38C7;
    src_off = (uint16_t)(0U);
L_392C:
    if ((int16_t)(src_off) < (int16_t)(0x88U)) goto L_3935;
    goto L_39C2;
L_3935:
    acc = (uint16_t)(src_off);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC70AU, 0x3CEU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC70AU, 0x3CAU)));
    data_seg = (uint16_t)(mem_rd16(0xC70AU, 0x3CCU));
    if (((mem_rd16(data_seg, dst_off)) & (0x100U)) == 0U) goto L_3953;
    acc = (uint16_t)(1U);
    goto L_3955;
L_3953:
    acc = (uint16_t)(0U);
L_3955:
    cur_val = (uint16_t)((uint16_t)(cur_val) | (uint16_t)(acc));
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_392C;
    src_off = (uint16_t)(0U);
L_395D:
    if ((int16_t)(src_off) >= (int16_t)(0x88U)) goto L_39C2;
    acc = (uint16_t)(src_off);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC70AU, 0x3CEU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC70AU, 0x3CAU)));
    data_seg = (uint16_t)(mem_rd16(0xC70AU, 0x3CCU));
    if (((mem_rd16(data_seg, dst_off)) & (0x100U)) == 0U) goto L_3981;
    acc = (uint16_t)(1U);
    goto L_3983;
L_3981:
    acc = (uint16_t)(0U);
L_3983:
    cur_val = (uint16_t)((uint16_t)(cur_val) | (uint16_t)(acc));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(2U));
    goto L_395D;
    src_off = (uint16_t)(0U);
L_398D:
    if ((int16_t)(src_off) >= (int16_t)(0x88U)) goto L_39C2;
    acc = (uint16_t)(src_off);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC70AU, 0x3CEU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xC70AU, 0x3CAU)));
    data_seg = (uint16_t)(mem_rd16(0xC70AU, 0x3CCU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xC00U));
    if ((uint16_t)(acc) != (uint16_t)(0xC00U)) goto L_39B5;
    acc = (uint16_t)(1U);
    goto L_39B7;
L_39B5:
    acc = (uint16_t)(0U);
L_39B7:
    cur_val = (uint16_t)((uint16_t)(cur_val) | (uint16_t)(acc));
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_398D;
L_39BD:
    acc = fatal_panic_vector(acc);
L_39C2:
    acc = (uint16_t)(cur_val);
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Format mode/state string via switch table (start)
 * @address C70A:39CB (phys 0xCAA6B, 247 bytes)
 */
uint16_t sto_menu_format_mode_switch_start(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xC70AU;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    uint16_t saved_val = 0U;

    dst_off = (uint16_t)(mode_arg);
    SET_LO(count, 3U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xC70AU, (uint16_t)(dst_off + 0x3D4U)));
    hi_word = (uint16_t)(mem_rd16(0xC70AU, (uint16_t)(dst_off + 0x3D6U)));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mode_arg);
    SET_LO(count, 3U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xC70AU, (uint16_t)(dst_off + 0x3D8U)));
    hi_word = (uint16_t)(mem_rd16(0xC70AU, (uint16_t)(dst_off + 0x3DAU)));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    entry_seg = (uint16_t)(0x6D1U);
    entry_off = (uint16_t)(0xC70AU);
    if ((uint16_t)(mode_arg) != (uint16_t)(6U)) goto L_3A5F;
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1BU);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    acc = (uint16_t)(saved_val);
    if ((uint16_t)(acc) > (uint16_t)(3U)) goto L_3A93;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        default: break;
    }
    return rom_far_call(0xF102U, 0xE002U);
    SET_HI(base, (uint8_t)(HI_BYTE(base)) + (uint8_t)(LO_BYTE(acc)));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(HI_BYTE(base)));
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    /* hlt  */
    mem_wr16(data_seg, 0x4E8CU, (uint16_t)(rotl16((uint16_t)(mem_rd16(data_seg, 0x4E8CU)), (uint8_t)(LO_BYTE(count)))));
    acc = (uint16_t)((int16_t)(int8_t)LO_BYTE(acc) * (int16_t)(int8_t)(LO_BYTE(base)));
    count = (uint16_t)((uint16_t)(count) - 1U);
    entry_seg = (uint16_t)(0x6D8U);
    return rom_far_call(0xC70AU, 0x3A45U);
    entry_seg = (uint16_t)(0x6E0U);
    return rom_far_call(0xC70AU, 0x3A45U);
    entry_seg = (uint16_t)(0x6E4U);
    return rom_far_call(0xC70AU, 0x3A45U);
L_3A5F:
    if ((uint16_t)(mode_arg) != (uint16_t)(7U)) goto L_3A93;
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1EU);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(saved_val) != (uint16_t)(0U)) goto L_3A88;
    acc = (uint16_t)(0x6E9U);
    goto L_3A8B;
L_3A88:
    acc = (uint16_t)(0x6ECU);
L_3A8B:
    hi_word = (uint16_t)(0xC70AU);
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
L_3A93:
    acc = (uint16_t)(0x6F0U);
    acc = sprintf_b(mem_rd16(0xC70AU, 0x3D0U), mem_rd16(0xC70AU, 0x3D2U), acc, 0xC70AU, state_val, cur_val, loop_idx, tmp_word, entry_seg, entry_off);
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Update touchscreen/softkey menu field (write)
 * @address C70A:3AC2 (phys 0xCAB62, 72 bytes)
 */
uint16_t sto_menu_update_touch_field_write(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    tmp_word = (uint16_t)(0xE3U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1EU);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(cur_val) != (uint16_t)(1U)) goto L_3AF1;
    acc = (uint16_t)(0U);
    goto L_3AF4;
L_3AF1:
    acc = (uint16_t)(1U);
L_3AF4:
    state_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)state_val;
    (void)tmp_word;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Invoke subsystem helper action (reset)
 * @address C70A:3E70 (phys 0xCAF10, 21 bytes)
 */
uint16_t sto_menu_call_sub_action_reset(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x32U);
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
 * @brief Waveform storage/trigger menu: Invoke subsystem helper action (setup)
 * @address C70A:4260 (phys 0xCB300, 21 bytes)
 */
uint16_t sto_menu_call_sub_action_setup(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x69U);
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
 * @brief Waveform storage/trigger menu: Invoke subsystem helper action (config)
 * @address C70A:4690 (phys 0xCB730, 21 bytes)
 */
uint16_t sto_menu_call_sub_action_config(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x6AU);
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
 * @brief Waveform storage/trigger menu: Process subsystem entry/record (config)
 * @address C70A:4A90 (phys 0xCBB30, 50 bytes)
 */
uint16_t sto_menu_process_entry_config(void)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1DU);
    acc = (uint16_t)(0x1CU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
    if ((uint16_t)(cur_val) == (uint16_t)(0xC8U)) goto L_4ABA;
    acc = (uint16_t)(1U);
    goto L_4ABC;
L_4ABA:
    acc = (uint16_t)(0U);
L_4ABC:
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Update touchscreen/softkey menu field (load)
 * @address C70A:4AC2 (phys 0xCBB62, 21 bytes)
 */
uint16_t sto_menu_update_touch_field_load(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x36U);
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
 * @brief Waveform storage/trigger menu: Format display/output text string (config)
 * @address C70A:4AD7 (phys 0xCBB77, 85 bytes)
 */
uint16_t sto_menu_format_label_text_config(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = chan_ui_handle_operation();
    acc = (uint16_t)(6U);
    acc = (uint16_t)(0x1DU);
    acc = trampoline_b1_aae8_0009(acc, acc, acc);
    acc = (uint16_t)(0x41AU);
    acc = (uint16_t)(0x410U);
    acc = (uint16_t)(0x400U);
    acc = sprintf_b(mem_rd16(0xC70AU, 0x128U), mem_rd16(0xC70AU, 0x12AU), acc, 0xC70AU, acc, 0xC70AU, acc, 0xC70AU, cur_val);
    acc = (uint16_t)(mem_rd16(0xC70AU, 0x128U));
    hi_word = (uint16_t)(mem_rd16(0xC70AU, 0x12AU));
    (void)hi_word;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Compute and format 80287 floating-point value
 * @address C70A:4B2C (phys 0xCBBCC, 118 bytes)
 */
uint16_t sto_menu_format_float_val(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x20U);
    acc = trampoline_b1_aae8_0009(acc, acc, mode_arg, acc, stack_seg);
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    acc = fpu_push_double();
    acc = (uint16_t)(0x41BU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = sprintf_len(acc, stack_seg, acc, 0xC70AU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)(0x438U);
    acc = (uint16_t)(0x430U);
    acc = (uint16_t)(0x41FU);
    acc = sprintf_b(mem_rd16(0xC70AU, 0x128U), mem_rd16(0xC70AU, 0x12AU), acc, 0xC70AU, acc, 0xC70AU, acc, 0xC70AU, acc, acc, stack_seg);
    acc = (uint16_t)(mem_rd16(0xC70AU, 0x128U));
    hi_word = (uint16_t)(mem_rd16(0xC70AU, 0x12AU));
    (void)hi_word;
    return acc;
}

/**
 * @brief Waveform storage/trigger menu: Invoke subsystem helper action (open)
 * @address C70A:4BA2 (phys 0xCBC42, 21 bytes)
 */
uint16_t sto_menu_call_sub_action_open(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x35U);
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
 * @brief Waveform storage/trigger menu: Invoke subsystem helper action (close)
 * @address C70A:4F80 (phys 0xCC020, 21 bytes)
 */
uint16_t sto_menu_call_sub_action_close(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x68U);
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
 * @brief Waveform storage/trigger menu: Invoke subsystem helper action (start)
 * @address C70A:53C0 (phys 0xCC460, 21 bytes)
 */
uint16_t sto_menu_call_sub_action_start(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x37U);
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
 * @brief Hardcopy/plotter setup menu: Update touchscreen/softkey menu field
 * @address CC85:0000 (phys 0xCC850, 89 bytes)
 */
uint16_t hc_menu_update_touch_field(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCC85U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(1U);
    acc = (uint16_t)(0U);
    acc = menu_sk_dispatch_state(acc, acc, mem_rd16(0xCC85U, 0x6DEU));
    acc = (uint16_t)(0x2AU);
    acc = ui_fmt_process_entry_reset(acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0049;
    acc = (uint16_t)(0x15U);
    acc = (uint16_t)(0U);
    acc = menu_sk_dispatch_state(acc, acc, mem_rd16(0xCC85U, 0x6E2U));
    goto L_0052;
L_0049:
    dst_off = (uint16_t)(mem_rd16(0xCC85U, 0x6E2U));
    data_seg = mem_rd16(0xCC85U, (uint16_t)(0x6E2U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xFFFFU));
L_0052:
    acc = (uint16_t)(1U);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Hardcopy/plotter setup menu: Update compact parameter/status word
 * @address CC85:0059 (phys 0xCC8A9, 31 bytes)
 */
uint16_t hc_menu_set_param_word(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCC85U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xCC85U, 0x6DEU));
    data_seg = mem_rd16(0xCC85U, (uint16_t)(0x6DEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFU));
    if ((uint16_t)(acc) != (uint16_t)(mode_arg)) goto L_0072;
    acc = (uint16_t)(1U);
    goto L_0074;
L_0072:
    acc = (uint16_t)(0U);
L_0074:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Hardcopy/plotter setup menu: Read/return compact state flag or constant
 * @address CC85:0078 (phys 0xCC8C8, 12 bytes)
 */
uint16_t hc_menu_get_state_flag(void)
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
 * @brief Hardcopy/plotter setup menu: Process subsystem entry/record
 * @address CC85:0084 (phys 0xCC8D4, 49 bytes)
 */
uint16_t hc_menu_process_entry(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(4U);
    acc = (uint16_t)(0U);
    acc = menu_sk_dispatch_state(acc, acc, acc);
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xCC85U, (uint16_t)(dst_off + 0x6F2U)));
    hi_word = (uint16_t)(mem_rd16(0xCC85U, (uint16_t)(dst_off + 0x6F4U)));
    (void)hi_word;
    return acc;
}

/**
 * @brief Hardcopy/plotter setup menu: handle 'Unknown'
 * @address CC85:00B5 (phys 0xCC905, 39 bytes)
 * @strings "Unknown"
 */
uint16_t hc_menu_unknown(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    if ((int16_t)(mode_arg) >= (int16_t)(7U)) goto L_00D3;
    dst_off = (uint16_t)(mode_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xCC85U, (uint16_t)(dst_off + 0x6F2U)));
    hi_word = (uint16_t)(mem_rd16(0xCC85U, (uint16_t)(dst_off + 0x6F4U)));
    goto L_00D8;
L_00D3:
    acc = (uint16_t)(0xB5AU);
    hi_word = (uint16_t)(0xCC85U);
L_00D8:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)hi_word;
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Hardcopy/plotter setup menu: Dispatch operation via switch jump table
 * @address CC85:00DC (phys 0xCC92C, 53 bytes)
 */
uint16_t hc_menu_dispatch_state(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCC85U;
    uint16_t extra_seg = 0xCC85U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xCC85U, 0x6DEU));
    data_seg = mem_rd16(0xCC85U, (uint16_t)(0x6DEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFU));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(2U));
    if ((uint16_t)(acc) > (uint16_t)(4U)) goto L_010B;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 2U: goto L_010B;
        case 3U: goto L_010B;
        default: break;
    }
    mem_wr16(data_seg, 0xB01U, (uint16_t)((uint16_t)(mem_rd16(data_seg, 0xB01U)) + (uint16_t)(acc)));
    mem_wr16(stack_seg, (uint16_t)(frame_bp + dst_off), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off))) + (uint16_t)(count)));
    mem_wr16(data_seg, 0xB801U, (uint16_t)((uint16_t)(mem_rd16(data_seg, 0xB801U)) + (uint16_t)(acc)));
    mem_wr16(data_seg, (uint16_t)(base + src_off), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off))) + (uint16_t)(acc)));
    goto L_010D;
L_010B:
    acc = (uint16_t)(0U);
L_010D:
    frame_bp = (uint16_t)(extra_seg);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    return acc;
}

/**
 * @brief Hardcopy/plotter setup menu: Dispatch operation via switch jump table (init)
 * @address CC85:0111 (phys 0xCC961, 83 bytes)
 */
uint16_t hc_menu_dispatch_state_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCC85U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xCC85U, 0x6DEU));
    data_seg = mem_rd16(0xCC85U, (uint16_t)(0x6DEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFU));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(2U));
    if ((uint16_t)(acc) > (uint16_t)(4U)) goto L_014A;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 2U: goto L_014A;
        case 3U: goto L_014A;
        case 4U: goto L_0142;
        default: break;
    }
    hi_word = (uint16_t)((uint16_t)(hi_word) - 1U);
    mem_wr16(stack_seg, (uint16_t)(frame_bp + src_off + 0x1U), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + src_off + 0x1U))) + (uint16_t)(count)));
    hi_word = (uint16_t)((uint16_t)(hi_word) + 1U);
    mem_wr16(stack_seg, (uint16_t)(frame_bp + dst_off + 0xA46U), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off + 0xA46U))) + (uint16_t)(count)));
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    goto L_0147;
L_0142:
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
L_0147:
    mode_arg = (uint16_t)(acc);
L_014A:
    dst_off = (uint16_t)(mem_rd16(0xCC85U, 0x6E2U));
    data_seg = mem_rd16(0xCC85U, (uint16_t)(0x6E2U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(9U));
    if ((uint16_t)(acc) != (uint16_t)(mode_arg)) goto L_015E;
    acc = (uint16_t)(1U);
    goto L_0160;
L_015E:
    acc = (uint16_t)(0U);
L_0160:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)base;
    return acc;
}

/**
 * @brief Hardcopy/plotter setup menu: handle 'Pen %1d'
 * @address CC85:0164 (phys 0xCC9B4, 329 bytes)
 * @strings "Pen %1d", "No Pen", "rgb: %03xH"
 */
uint16_t hc_menu_pen(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCC85U;
    uint16_t stack_seg = 0U;
    uint16_t stack_sp = 0U;
    uint16_t carry_bit = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    loop_idx = (uint16_t)(0U);
    tmp_word = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0xCC85U, 0x6DEU));
    data_seg = mem_rd16(0xCC85U, (uint16_t)(0x6DEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFU));
    if ((uint16_t)(acc) == (uint16_t)(2U)) goto L_018F;
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFU));
    if ((uint16_t)(acc) != (uint16_t)(3U)) goto L_01AD;
L_018F:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(9U));
    acc = (uint16_t)(0U);
    acc = menu_sk_dispatch_state(acc, acc, acc);
    entry_off = (uint16_t)(0U);
L_01AD:
    dst_off = (uint16_t)(mem_rd16(0xCC85U, 0x6DEU));
    data_seg = mem_rd16(0xCC85U, (uint16_t)(0x6DEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFU));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(2U));
    if ((uint16_t)(acc) <= (uint16_t)(4U)) goto L_01C2;
    goto L_0254;
L_01C2:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_0215;
        case 1U: goto L_021E;
        case 2U: goto L_0254;
        case 3U: goto L_0254;
        default: break;
    }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x1E02U) + carry_bit);
    SET_LO(hi_word, (uint8_t)(LO_BYTE(hi_word)) + (uint8_t)(mem_rd8(data_seg, (uint16_t)(src_off + 0x2U))));
    SET_LO(hi_word, (uint8_t)(LO_BYTE(hi_word)) + (uint8_t)(HI_BYTE(count)));
    mem_wr16(data_seg, 0x468DU, (uint16_t)((uint16_t)(mem_rd16(data_seg, 0x468DU)) + (uint16_t)(hi_word)));
    src_off = (uint16_t)(0x8B50U);
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(mem_rd8(data_seg, dst_off)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off))));
    acc = (uint16_t)(0U);
    acc = menu_sk_dispatch_state(acc, acc, stack_sp);
    entry_off = (uint16_t)(1U);
    if ((uint16_t)(state_val) == (uint16_t)(0U)) goto L_020E;
    acc = (uint16_t)(0xCE6U);
L_01FE:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_a(acc, stack_seg, acc, 0xCC85U, state_val);
    goto L_026B;
L_020E:
    acc = (uint16_t)(0xCF5U);
    hi_word = (uint16_t)(0xCC85U);
    goto L_026B;
L_0215:
    acc = (uint16_t)(0xD05U);
    goto L_01FE;
L_021E:
    dst_off = (uint16_t)(state_val);
    SET_LO(count, 3U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    dst_off = (uint16_t)(state_val);
    SET_LO(count, 3U);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)(0xD15U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_a(acc, stack_seg, acc, 0xCC85U, mem_rd16(0xCC85U, (uint16_t)(dst_off + 0x73EU)), mem_rd16(0xCC85U, (uint16_t)(dst_off + 0x740U)), mem_rd16(0xCC85U, (uint16_t)(dst_off + 0x742U)), mem_rd16(0xCC85U, (uint16_t)(dst_off + 0x744U)));
    goto L_026B;
L_0254:
    entry_off = (uint16_t)(2U);
    acc = (uint16_t)(0xD20U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = sprintf_a(acc, stack_seg, acc, 0xCC85U);
L_026B:
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    src_off = (uint16_t)(entry_off);
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mode_arg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCC85U, 0x6EAU)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(src_off));
    acc = (uint16_t)(0xD21U);
    acc = sprintf_a(mem_rd16(0xCC85U, 0x6E6U), mem_rd16(0xCC85U, 0x6E8U), acc, 0xCC85U, mem_rd16(0xCC85U, (uint16_t)(dst_off + 0x70EU)), mem_rd16(0xCC85U, (uint16_t)(dst_off + 0x710U)), acc, hi_word);
    (void)tmp_word;
    (void)loop_idx;
    return acc;
}

/**
 * @brief Hardcopy/plotter setup menu: Process subsystem entry/record (init)
 * @address CC85:02AD (phys 0xCCAFD, 49 bytes)
 */
uint16_t hc_menu_process_entry_init(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0U);
    acc = menu_sk_dispatch_state(acc, acc, acc);
    dst_off = (uint16_t)(cur_val);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xCC85U, (uint16_t)(dst_off + 0x7A6U)));
    hi_word = (uint16_t)(mem_rd16(0xCC85U, (uint16_t)(dst_off + 0x7A8U)));
    (void)hi_word;
    return acc;
}

/**
 * @brief Hardcopy/plotter setup menu: handle 'Screen    Format  %^10s'
 * @address CC85:02DE (phys 0xCCB2E, 63 bytes)
 * @strings "Screen    Format  %^10s"
 */
uint16_t hc_menu_screen_format(void)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCC85U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xCC85U, 0x6DEU));
    data_seg = mem_rd16(0xCC85U, (uint16_t)(0x6DEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    SET_LO(count, 4U);
    acc = (uint16_t)((uint16_t)(acc) >> ((LO_BYTE(count)) & 0x1FU));
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) & (uint16_t)(7U));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(0xD4DU);
    acc = sprintf_a(mem_rd16(0xCC85U, 0x6E6U), mem_rd16(0xCC85U, 0x6E8U), acc, 0xCC85U, mem_rd16(0xCC85U, (uint16_t)(dst_off + 0x7A6U)), mem_rd16(0xCC85U, (uint16_t)(dst_off + 0x7A8U)));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Hardcopy/plotter setup menu: Dispatch operation via switch jump table (reset)
 * @address CC85:031D (phys 0xCCB6D, 54 bytes)
 */
uint16_t hc_menu_dispatch_state_reset(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCC85U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t stack_sp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xCC85U, 0x6DEU));
    data_seg = mem_rd16(0xCC85U, (uint16_t)(0x6DEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFU));
    if ((uint16_t)(acc) > (uint16_t)(6U)) goto L_034C;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 2U: goto L_034C;
        case 3U: goto L_034C;
        case 4U: goto L_034C;
        case 5U: goto L_034C;
        default: break;
    }
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    count = (uint16_t)((uint16_t)(count) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off + 0x3U))));
    stack_sp = (uint16_t)((uint16_t)(stack_sp) - 1U);
    count = (uint16_t)((uint16_t)(count) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_off + 0x3U))));
    stack_sp = (uint16_t)((uint16_t)(stack_sp) - 1U);
    count = (uint16_t)((uint16_t)(count) + (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_off + 0x3U))));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    frame_bp = (uint16_t)((uint16_t)(frame_bp) + (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off))));
    SET_LO(base, (uint8_t)(LO_BYTE(base)) >> ((3U) & 0x1FU));
L_034C:
    acc = (uint16_t)(1U);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    return acc;
}

/**
 * @brief Hardcopy/plotter setup menu: handle 'Direction %10s%10s'
 * @address CC85:0353 (phys 0xCCBA3, 123 bytes)
 * @strings "Direction %10s%10s", "Horizontal", "Vertical"
 */
uint16_t hc_menu_direction(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCC85U;
    uint16_t extra_seg = 0xCC85U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xCC85U, 0x6DEU));
    data_seg = mem_rd16(0xCC85U, (uint16_t)(0x6DEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFU));
    if ((uint16_t)(acc) > (uint16_t)(6U)) goto L_038E;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_037E;
        case 1U: goto L_037E;
        case 2U: goto L_038E;
        case 3U: goto L_038E;
        case 4U: goto L_038E;
        case 5U: goto L_038E;
        case 6U: goto L_037E;
        default: break;
    }
    if ((int16_t)(acc) <= (int16_t)(0U)) return acc;
    if ((int16_t)(acc) <= (int16_t)(0U)) return acc;
    extra_seg = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off)));
    extra_seg = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off)));
    extra_seg = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off)));
    extra_seg = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off)));
    if ((int16_t)(acc) <= (int16_t)(0U)) return acc;
L_037E:
    acc = (uint16_t)(0xD7BU);
    acc = (uint16_t)(0xD7AU);
    acc = (uint16_t)(0xD67U);
    goto L_03AD;
L_038E:
    dst_off = (uint16_t)(mem_rd16(0xCC85U, 0x6DEU));
    data_seg = mem_rd16(0xCC85U, (uint16_t)(0x6DEU + 2U));
    if (((mem_rd16(data_seg, dst_off)) & (0x80U)) != 0U) goto L_039F;
    acc = (uint16_t)(0xD91U);
    goto L_03A3;
L_039F:
    acc = (uint16_t)(0xD9CU);
L_03A3:
    acc = (uint16_t)(0xD90U);
    acc = (uint16_t)(0xD7CU);
L_03AD:
    acc = sprintf_a(mem_rd16(0xCC85U, 0x6E6U), mem_rd16(0xCC85U, 0x6E8U), acc, 0xCC85U, acc, 0xCC85U, acc, 0xCC85U);
    acc = (uint16_t)(mem_rd16(0xCC85U, 0x6E6U));
    hi_word = (uint16_t)(mem_rd16(0xCC85U, 0x6E8U));
    frame_bp = (uint16_t)(0xCC85U);
    dst_off = (uint16_t)(0xCC85U);
    src_off = (uint16_t)(acc);
    (void)base;
    (void)hi_word;
    (void)src_off;
    (void)extra_seg;
    return acc;
}

/**
 * @brief Hardcopy/plotter setup menu: Update compact parameter/status word (init)
 * @address CC85:03CE (phys 0xCCC1E, 31 bytes)
 */
uint16_t hc_menu_set_param_word_init(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCC85U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xCC85U, 0x6DEU));
    data_seg = mem_rd16(0xCC85U, (uint16_t)(0x6DEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFU));
    if ((uint16_t)(acc) != (uint16_t)(4U)) goto L_03E7;
    acc = (uint16_t)(1U);
    goto L_03E9;
L_03E7:
    acc = (uint16_t)(0U);
L_03E9:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Hardcopy/plotter setup menu: handle 'BinHex'
 * @address CC85:03ED (phys 0xCCC3D, 133 bytes)
 * @strings "BinHex", "Binary", "Compacted"
 */
uint16_t hc_menu_binhex(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCC85U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    dst_off = (uint16_t)(mem_rd16(0xCC85U, 0x6DEU));
    data_seg = mem_rd16(0xCC85U, (uint16_t)(0x6DEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFU));
    if ((uint16_t)(acc) != (uint16_t)(4U)) goto L_0439;
    if (((mem_rd16(data_seg, (uint16_t)(dst_off + 0x1U))) & (2U)) == 0U) goto L_0410;
    acc = (uint16_t)(0xDA5U);
    goto L_0413;
L_0410:
    acc = (uint16_t)(0xDACU);
L_0413:
    hi_word = (uint16_t)(0xCC85U);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(0xCC85U, 0x6DEU));
    data_seg = mem_rd16(0xCC85U, (uint16_t)(0x6DEU + 2U));
    if (((mem_rd16(data_seg, (uint16_t)(dst_off + 0x1U))) & (1U)) == 0U) goto L_042C;
    acc = (uint16_t)(0xDB3U);
    goto L_042F;
L_042C:
    acc = (uint16_t)(0xDBEU);
L_042F:
    hi_word = (uint16_t)(0xCC85U);
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    goto L_0449;
L_0439:
    acc = (uint16_t)(0U);
    hi_word = (uint16_t)(acc);
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(acc);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
L_0449:
    acc = (uint16_t)(0xDBFU);
    acc = sprintf_a(mem_rd16(0xCC85U, 0x6E6U), mem_rd16(0xCC85U, 0x6E8U), acc, 0xCC85U, state_val, cur_val, loop_idx, tmp_word);
    return acc;
}

/**
 * @brief Hardcopy/plotter setup menu: handle 'Output     Port   %^10s'
 * @address CC85:0472 (phys 0xCCCC2, 64 bytes)
 * @strings "Output     Port   %^10s"
 */
uint16_t hc_menu_output_port(void)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCC85U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xCC85U, 0x6DEU));
    data_seg = mem_rd16(0xCC85U, (uint16_t)(0x6DEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1U)));
    SET_LO(count, 5U);
    acc = (uint16_t)((uint16_t)(acc) >> ((LO_BYTE(count)) & 0x1FU));
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) & (uint16_t)(3U));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(0xDF2U);
    acc = sprintf_a(mem_rd16(0xCC85U, 0x6E6U), mem_rd16(0xCC85U, 0x6E8U), acc, 0xCC85U, mem_rd16(0xCC85U, (uint16_t)(dst_off + 0x7BAU)), mem_rd16(0xCC85U, (uint16_t)(dst_off + 0x7BCU)));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Hardcopy/plotter setup menu: Update compact parameter/status word (reset)
 * @address CC85:04B2 (phys 0xCCD02, 30 bytes)
 */
uint16_t hc_menu_set_param_word_reset(void)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCC85U;
    uint16_t cur_val = 0U;

    dst_off = (uint16_t)(mem_rd16(0xCC85U, 0x6DEU));
    data_seg = mem_rd16(0xCC85U, (uint16_t)(0x6DEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1U)));
    SET_LO(count, 7U);
    acc = (uint16_t)((uint16_t)(acc) >> ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(1U));
    cur_val = (uint16_t)(acc);
    (void)cur_val;
    return acc;
}

/**
 * @brief Hardcopy/plotter setup menu: Process subsystem entry/record (reset)
 * @address CC85:04D0 (phys 0xCCD20, 51 bytes)
 */
uint16_t hc_menu_process_entry_reset(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCC85U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0x14U);
    acc = (uint16_t)(0U);
    acc = menu_sk_dispatch_state(acc, acc, mem_rd16(0xCC85U, 0x6ECU));
    dst_off = (uint16_t)(mem_rd16(0xCC85U, 0x6ECU));
    data_seg = mem_rd16(0xCC85U, (uint16_t)(0x6ECU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_04FD;
    acc = (uint16_t)(1U);
    goto L_04FF;
L_04FD:
    acc = (uint16_t)(0U);
L_04FF:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Hardcopy/plotter setup menu: handle 'Default  Color Map'
 * @address CC85:0503 (phys 0xCCD53, 32 bytes)
 * @strings "Default  Color Map"
 */
uint16_t hc_menu_default_color_map(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0xE0CU);
    acc = sprintf_a(mem_rd16(0xCC85U, 0x6E6U), mem_rd16(0xCC85U, 0x6E8U), acc, 0xCC85U);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Hardcopy/plotter setup menu: Update touchscreen/softkey menu field (init)
 * @address CC85:0523 (phys 0xCCD73, 44 bytes)
 */
uint16_t hc_menu_update_touch_field_init(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    tmp_word = (uint16_t)(0x63U);
    acc = (uint16_t)(mode_arg);
    state_val = (uint16_t)(acc);
    acc = (uint16_t)(flags_arg);
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)cur_val;
    (void)state_val;
    (void)tmp_word;
    return acc;
}

/**
 * @brief Hardcopy/plotter setup menu: Update touchscreen/softkey menu field (reset)
 * @address CC85:054F (phys 0xCCD9F, 64 bytes)
 */
uint16_t hc_menu_update_touch_field_reset(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCC85U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    acc = (uint16_t)(4U);
    acc = hc_menu_update_touch_field_init(acc, mode_arg);
    dst_off = (uint16_t)(mem_rd16(0xCC85U, 0x6E2U));
    data_seg = mem_rd16(0xCC85U, (uint16_t)(0x6E2U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) goto L_0589;
    state_val = (uint16_t)(0x34U);
    cur_val = (uint16_t)(2U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
L_0589:
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Hardcopy/plotter setup menu: Dispatch operation via switch jump table (setup)
 * @address CC85:058F (phys 0xCCDDF, 118 bytes)
 */
uint16_t hc_menu_dispatch_state_setup(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCC85U;
    uint16_t stack_seg = 0U;
    uint16_t stack_sp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    dst_off = (uint16_t)(mem_rd16(0xCC85U, 0x6DEU));
    data_seg = mem_rd16(0xCC85U, (uint16_t)(0x6DEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFU));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(2U));
    if ((uint16_t)(acc) > (uint16_t)(4U)) goto L_05CB;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_05BC;
        case 1U: goto L_05BC;
        case 2U: goto L_05CB;
        case 3U: goto L_05CB;
        case 4U: goto L_05C3;
        default: break;
    }
    stack_sp = (uint16_t)(0xBC05U);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x5CBU));
    (void)base;
    (void)stack_sp;
    (void)cur_val;
    (void)state_val;
    return acc;
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x5C3U));
L_05BC:
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    goto L_05C8;
L_05C3:
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
L_05C8:
    mode_arg = (uint16_t)(acc);
L_05CB:
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(9U));
    mode_arg = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&mode_arg);
    acc = (uint16_t)(0x15U);
    acc = (uint16_t)(0U);
    acc = menu_sk_dispatch_state_init(acc, acc, acc);
    state_val = (uint16_t)(0x34U);
    cur_val = (uint16_t)(0x2AU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = ui_fmt_wait_queue_msg(acc, stack_seg);
    (void)base;
    (void)stack_sp;
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Hardcopy/plotter setup menu: Handle menu softkey/panel action
 * @address CC85:0605 (phys 0xCCE55, 25 bytes)
 */
uint16_t hc_menu_handle_menu_item(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0xFFFU);
    acc = (uint16_t)(3U);
    acc = hc_menu_update_touch_field_init(acc, acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Hardcopy/plotter setup menu: Handle menu softkey/panel action (init)
 * @address CC85:061E (phys 0xCCE6E, 46 bytes)
 */
uint16_t hc_menu_handle_menu_item_init(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCC85U;
    uint16_t cur_val = 0U;

    dst_off = (uint16_t)(mem_rd16(0xCC85U, 0x6DEU));
    data_seg = mem_rd16(0xCC85U, (uint16_t)(0x6DEU + 2U));
    if (((mem_rd16(data_seg, dst_off)) & (0x80U)) != 0U) goto L_0634;
    acc = (uint16_t)(1U);
    goto L_0636;
L_0634:
    acc = (uint16_t)(0U);
L_0636:
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(7U);
    acc = hc_menu_update_touch_field_init(acc, acc);
    (void)cur_val;
    return acc;
}

/**
 * @brief Hardcopy/plotter setup menu: Handle menu softkey/panel action (reset)
 * @address CC85:064C (phys 0xCCE9C, 43 bytes)
 */
uint16_t hc_menu_handle_menu_item_reset(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCC85U;
    uint16_t cur_val = 0U;

    dst_off = (uint16_t)(mem_rd16(0xCC85U, 0x6DEU));
    data_seg = mem_rd16(0xCC85U, (uint16_t)(0x6DEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1U)));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFU));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(3U));
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(6U);
    acc = hc_menu_update_touch_field_init(acc, acc);
    (void)cur_val;
    return acc;
}

/**
 * @brief Hardcopy/plotter setup menu: Handle menu softkey/panel action (setup)
 * @address CC85:0677 (phys 0xCCEC7, 51 bytes)
 */
uint16_t hc_menu_handle_menu_item_setup(void)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCC85U;
    uint16_t cur_val = 0U;

    dst_off = (uint16_t)(mem_rd16(0xCC85U, 0x6DEU));
    data_seg = mem_rd16(0xCC85U, (uint16_t)(0x6DEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1U)));
    SET_LO(count, 5U);
    acc = (uint16_t)((uint16_t)(acc) >> ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(3U));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    hi_word = (uint16_t)(0U);
    { uint16_t d = (uint16_t)(mem_rd16(0xCC85U, 0x6F0U)); if (d != 0U) { uint32_t num = ((uint32_t)hi_word << 16) | acc; acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    cur_val = (uint16_t)(hi_word);
    acc = (uint16_t)(5U);
    acc = hc_menu_update_touch_field_init(acc, hi_word);
    (void)cur_val;
    return acc;
}

/**
 * @brief Hardcopy/plotter setup menu: Handle menu softkey/panel action (config)
 * @address CC85:06AA (phys 0xCCEFA, 24 bytes)
 */
uint16_t hc_menu_handle_menu_item_config(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(3U);
    acc = (uint16_t)(0U);
    acc = hc_menu_update_touch_field_init(acc, acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Hardcopy/plotter setup menu: Handle menu softkey/panel action (open)
 * @address CC85:06C2 (phys 0xCCF12, 28 bytes)
 */
uint16_t hc_menu_handle_menu_item_open(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xCC85U;
    uint16_t frame_bp = 0U;

    dst_off = (uint16_t)(mem_rd16(0xCC85U, 0x6ECU));
    data_seg = mem_rd16(0xCC85U, (uint16_t)(0x6ECU + 2U));
    acc = (uint16_t)(0x14U);
    acc = hc_menu_update_touch_field_init(acc, mem_rd16(data_seg, dst_off));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}
