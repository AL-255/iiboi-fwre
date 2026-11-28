/**
 * @file hardcopy_plotter_ext.c
 * @brief Tektronix 11801 Executive Processor (EXP Bank 0) — Hardcopy Spooler, Raster Printer & HPGL/PCL Plotter.
 *
 * Idiomatic C99 reconstruction of all Hardcopy Spooler (T09), Raster/Vector Formatter (T18),
 * 8/24-pin, Tek 4692/4696, HP PCL, and HPGL plotter routines in ROM 0xAF030..0xB400F.
 * Complements hardcopy_plotter.c.
 *
 * Functions reconstructed in this module: 71
 */

#include "bank0_internal.h"

/**
 * @brief VRTX Task 9 (prio 70, Bank 0, FPU): Front-panel & hardcopy dispatcher
 * @address AF03:0000 (phys 0xAF030, 823 bytes)
 */
uint16_t task09_fp_hardcopy_dispatch(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAF03U;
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

    acc = (uint16_t)(mem_rd16(0xAF03U, 0x3CAU));
    hi_word = (uint16_t)(mem_rd16(0xAF03U, 0x3CCU));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    next_idx = (uint16_t)(0U);
    delta_val = (uint16_t)(0U);
    acc = hc_init_page_buffer();
    dst_off = (uint16_t)(mem_rd16(0xAF03U, 0x3CEU));
    data_seg = mem_rd16(0xAF03U, (uint16_t)(0x3CEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
    dst_off = (uint16_t)(mem_rd16(0xAF03U, 0x3D2U));
    data_seg = mem_rd16(0xAF03U, (uint16_t)(0x3D2U + 2U));
    acc = vrtx_qwait(mem_rd16(data_seg, dst_off));
    dst_off = (uint16_t)(mem_rd16(0xAF03U, 0x3D6U));
    data_seg = mem_rd16(0xAF03U, (uint16_t)(0x3D6U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    acc = (uint16_t)(1U);
    acc = common_hc_set_spool_state(acc);
    acc = hc_page_send_ipc_msg_init(mem_rd16(0xAF03U, 0x3CAU), mem_rd16(0xAF03U, 0x3CCU));
L_0064:
    slot_val = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x172U);
    dst_off = (uint16_t)(mem_rd16(0xAF03U, 0x3DAU));
    data_seg = mem_rd16(0xAF03U, (uint16_t)(0x3DAU + 2U));
    acc = common_ipc_recv_msg(mem_rd16(data_seg, dst_off), mem_rd16(0xAF03U, 0x3CAU), mem_rd16(0xAF03U, 0x3CCU), acc, acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(0xF00AU)) goto L_0099;
    acc = (uint16_t)(1U);
    goto L_009B;
L_0099:
    acc = (uint16_t)(0U);
L_009B:
    chk_word = (uint16_t)(acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0106;
    next_idx = (uint16_t)((uint16_t)(next_idx) - 1U);
    dst_off = (uint16_t)(mem_rd16(0xAF03U, 0x3D6U));
    data_seg = mem_rd16(0xAF03U, (uint16_t)(0x3D6U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) <= (uint16_t)(2U)) goto L_00B4;
    goto L_013E;
L_00B4:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 1U: goto L_013E;
        case 2U: goto L_00F9;
        default: break;
    }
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
    (void)chk_word;
    (void)item_val;
    return acc;
    mem_wr8(data_seg, 0xF901U, (uint8_t)((uint8_t)(mem_rd8(data_seg, 0xF901U)) + (uint8_t)(HI_BYTE(base))));
L_00C2:
    SET_HI(count, (uint8_t)(HI_BYTE(count)) + (uint8_t)(LO_BYTE(acc)));
    if ((int8_t)(HI_BYTE(count)) <= (int8_t)(0U)) goto L_00C2;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x5U)));
    SET_LO(count, 4U);
    acc = (uint16_t)((uint16_t)(acc) >> ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFU));
    if ((uint16_t)(acc) != (uint16_t)(2U)) goto L_00DC;
    slot_val = (uint16_t)(4U);
    goto L_013E;
L_00DC:
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(4U));
    acc = (uint16_t)(4U);
    acc = hc_page_dispatch_ipc_event(acc, acc, cur_val);
    slot_val = (uint16_t)(2U);
    goto L_013E;
L_00F9:
    if ((uint16_t)(next_idx) != (uint16_t)(0U)) goto L_013E;
    slot_val = (uint16_t)(5U);
    goto L_013E;
L_0106:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    if ((uint16_t)(acc) != (uint16_t)(4U)) goto L_0127;
    dst_off = (uint16_t)(mem_rd16(0xAF03U, 0x3D6U));
    data_seg = mem_rd16(0xAF03U, (uint16_t)(0x3D6U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0122;
    slot_val = (uint16_t)(1U);
L_0122:
    delta_val = (uint16_t)((uint16_t)(delta_val) + 1U);
    goto L_013E;
L_0127:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    if ((uint16_t)(acc) != (uint16_t)(5U)) goto L_0139;
    slot_val = (uint16_t)(3U);
    goto L_013E;
L_0139:
    slot_val = (uint16_t)(7U);
L_013E:
    acc = (uint16_t)(slot_val);
    if ((uint16_t)(acc) <= (uint16_t)(7U)) goto L_0149;
    goto L_032B;
L_0149:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_032B;
        case 2U: goto L_02A0;
        case 3U: goto L_02BE;
        case 4U: goto L_026E;
        case 5U: goto L_0286;
        case 6U: goto L_0171;
        case 7U: goto L_02BE;
        default: break;
    }
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off))));
    /* bound ax, dword ptr [bx + di] */
    SET_LO(acc, mem_rd8(data_seg, 0xBE02U));
    SET_HI(count, (uint8_t)(HI_BYTE(count)) + (uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + 0x2U))));
    { uint16_t swap_tmp = (uint16_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off))); mem_wr8(stack_seg, (uint16_t)(frame_bp + src_off), (uint8_t)(LO_BYTE(acc))); SET_LO(acc, swap_tmp); }
    /* jno 0x161 */
    src_off = (uint16_t)(0xC502U);
    if ((int8_t)(HI_BYTE(count)) <= (int8_t)(0U)) return acc;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    bound_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)));
    byte_val = (uint16_t)(acc);
L_0171:
    dst_off = (uint16_t)(mem_rd16(0xAF03U, 0x3D6U));
    data_seg = mem_rd16(0xAF03U, (uint16_t)(0x3D6U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    delta_val = (uint16_t)((uint16_t)(delta_val) - 1U);
    acc = (uint16_t)(bound_val);
    mode_val = (uint16_t)(acc);
    acc = (uint16_t)(byte_val);
    item_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&mode_val);
    acc = (uint16_t)(0U);
    acc = hc_page_dispatch_ipc_event(acc, acc, stack_seg);
    res_code = (uint16_t)(0x16U);
    field_off = (uint16_t)(0xF00AU);
    field_seg = (uint16_t)(0xF00BU);
    work_word = (uint16_t)(1U);
    acc = (uint16_t)(byte_val);
    SET_LO(count, 7U);
    acc = (uint16_t)((uint16_t)(acc) >> ((LO_BYTE(count)) & 0x1FU));
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) & (uint16_t)(1U));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xAF03U, (uint16_t)(dst_off + 0x3F8U)));
    saved_val = (uint16_t)(acc);
    acc = (uint16_t)(byte_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFU));
    if ((uint16_t)(acc) != (uint16_t)(6U)) goto L_020B;
    match_flag = (uint16_t)(5U);
    active_id = (uint16_t)(2U);
    retry_cnt = (uint16_t)(0xFFFFU);
    work_word = (uint16_t)(3U);
    acc = (uint16_t)(byte_val);
    SET_LO(count, 4U);
    acc = (uint16_t)((uint16_t)(acc) >> ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(7U));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_01F9;
    entry_off = (uint16_t)(0x80U);
    goto L_01FE;
L_01F9:
    entry_off = (uint16_t)(0U);
L_01FE:
    acc = hpgl_wait_queue_msg(byte_val);
    goto L_0227;
L_020B:
    acc = (uint16_t)(byte_val);
    SET_LO(count, 4U);
    acc = (uint16_t)((uint16_t)(acc) >> ((LO_BYTE(count)) & 0x1FU));
    dst_off = (uint16_t)(acc);
    dst_off = (uint16_t)((uint16_t)(dst_off) & (uint16_t)(7U));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xAF03U, (uint16_t)(dst_off + 0x3EAU)));
    match_flag = (uint16_t)(acc);
    entry_off = (uint16_t)(0U);
L_0227:
    entry_seg = (uint16_t)(0U);
    loop_idx = (uint16_t)(0x228U);
    tmp_word = (uint16_t)(0x2C0U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x18U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&field_seg);
    acc = (uint16_t)(0xF00AU);
    acc = ipc_send_msg(acc, acc, stack_seg, acc, acc);
    res_code = (uint16_t)(0x19U);
    field_off = (uint16_t)(0xF00AU);
    dst_off = (uint16_t)(mem_rd16(0xAF03U, 0x3DAU));
    data_seg = mem_rd16(0xAF03U, (uint16_t)(0x3DAU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    match_flag = (uint16_t)(acc);
    field_seg = (uint16_t)(acc);
    slot_val = (uint16_t)(2U);
    goto L_032B;
L_026E:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(2U);
    acc = hc_page_dispatch_ipc_event(acc, acc, acc);
    slot_val = (uint16_t)(5U);
    goto L_032B;
L_0286:
    if ((uint16_t)(delta_val) == (uint16_t)(0U)) goto L_0294;
    slot_val = (uint16_t)(6U);
    goto L_032B;
L_0294:
    dst_off = (uint16_t)(mem_rd16(0xAF03U, 0x3D6U));
    data_seg = mem_rd16(0xAF03U, (uint16_t)(0x3D6U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    goto L_0326;
L_02A0:
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x18U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&field_seg);
    acc = (uint16_t)(0xF00AU);
    acc = ipc_send_msg(acc, acc, stack_seg, acc, acc);
    next_idx = (uint16_t)((uint16_t)(next_idx) + 1U);
    goto L_0326;
L_02BE:
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(6U));
    acc = (uint16_t)(5U);
    acc = hc_page_dispatch_ipc_event(acc, acc, cur_val);
    res_code = (uint16_t)(0x1AU);
    field_seg = (uint16_t)(0xF00BU);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x18U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&field_seg);
    acc = (uint16_t)(0xF00AU);
    acc = ipc_send_msg(acc, acc, stack_seg, acc, acc);
    if ((uint16_t)(slot_val) != (uint16_t)(3U)) goto L_030C;
    dst_off = (uint16_t)(mem_rd16(0xAF03U, 0x3DEU));
    data_seg = mem_rd16(0xAF03U, (uint16_t)(0x3DEU + 2U));
    acc = vrtx_qsignal(mem_rd16(data_seg, dst_off));
L_030C:
    delta_val = (uint16_t)(0U);
    if ((uint16_t)(next_idx) == (uint16_t)(0U)) goto L_031C;
    acc = (uint16_t)(2U);
    goto L_031F;
L_031C:
    acc = (uint16_t)(1U);
L_031F:
    dst_off = (uint16_t)(mem_rd16(0xAF03U, 0x3D6U));
    data_seg = mem_rd16(0xAF03U, (uint16_t)(0x3D6U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
L_0326:
    slot_val = (uint16_t)(0U);
L_032B:
    if ((uint16_t)(slot_val) == (uint16_t)(0U)) goto L_0334;
    goto L_013E;
L_0334:
    goto L_0064;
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
    (void)chk_word;
    (void)item_val;
    return acc;
}

/**
 * @brief Hardcopy spooler: Invoke subsystem helper action
 * @address AF03:0361 (phys 0xAF391, 36 bytes)
 */
uint16_t hc_spool_call_sub_action(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAF03U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(2U);
    acc = (uint16_t)(5U);
    acc = (uint16_t)(0x54U);
    acc = common_rom_f2eb_0549_fn(acc, acc, acc);
    dst_off = (uint16_t)(mem_rd16(0xAF03U, 0x3E2U));
    data_seg = mem_rd16(0xAF03U, (uint16_t)(0x3E2U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Hardcopy spooler: Invoke subsystem helper action (init)
 * @address AF03:0385 (phys 0xAF3B5, 36 bytes)
 */
uint16_t hc_spool_call_sub_action_init(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAF03U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(2U);
    acc = (uint16_t)(5U);
    acc = (uint16_t)(0x55U);
    acc = common_rom_f2eb_0549_fn(acc, acc, acc);
    dst_off = (uint16_t)(mem_rd16(0xAF03U, 0x3E6U));
    data_seg = mem_rd16(0xAF03U, (uint16_t)(0x3E6U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Hardcopy spooler: Invoke subsystem helper action (reset)
 * @address AF03:03A9 (phys 0xAF3D9, 32 bytes)
 */
uint16_t hc_spool_call_sub_action_reset(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAF03U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x53U);
    acc = common_rom_f2eb_0575_fn(acc, acc);
    dst_off = (uint16_t)(mem_rd16(0xAF03U, 0x3DEU));
    data_seg = mem_rd16(0xAF03U, (uint16_t)(0x3DEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Hardcopy raster/pcl formatter: Copy/measure string field
 * @address AF43:0093 (phys 0xAF4C3, 67 bytes)
 */
uint16_t hc_fmt_copy_text_field(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t extra_seg = 0xAF43U;
    uint16_t stack_seg = 0U;
    uint16_t cur_val = 0U;

    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = str_copy(acc, stack_seg, mode_arg, flags_arg);
    acc = (uint16_t)(1U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = str_len(acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    base = (uint16_t)(mem_rd16(0xAF43U, 0x184CU));
    extra_seg = mem_rd16(0xAF43U, (uint16_t)(0x184CU + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, base)), acc, stack_seg, acc, acc);
    return acc;
}

/**
 * @brief Hardcopy raster/pcl formatter: Dispatch operation via switch jump table
 * @address AF43:0166 (phys 0xAF596, 525 bytes)
 */
uint16_t hc_fmt_dispatch_state(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAF43U;
    uint16_t extra_seg = 0xAF43U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t stack_sp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    state_val = (uint16_t)(0x19B9U);
    cur_val = (uint16_t)(0xAF43U);
    acc = (uint16_t)(idx_arg);
    if ((uint16_t)(acc) <= (uint16_t)(4U)) goto L_0181;
    goto L_0320;
L_0181:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_0194;
        case 1U: goto L_0320;
        case 2U: goto L_0320;
        case 3U: goto L_0320;
        case 4U: goto L_0252;
        default: break;
    }
    { uint16_t swap_tmp = (uint16_t)(stack_sp); stack_sp = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    mem_wr16(data_seg, (uint16_t)(base + src_off), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off))) + (uint16_t)(stack_sp)));
    hi_word = (uint16_t)((uint16_t)(hi_word) + (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + src_off + 0x2U))));
L_0194:
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1854U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1854U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    SET_LO(count, 4U);
    acc = (uint16_t)((uint16_t)(acc) >> ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(7U));
    if ((uint16_t)(acc) != (uint16_t)(2U)) goto L_01AD;
    acc = (uint16_t)(0x19EEU);
    goto L_01B1;
L_01AD:
    acc = (uint16_t)(0x19F5U);
L_01B1:
    acc = hc_format_banner_timestamp(mode_arg, flags_arg, state_val, cur_val, acc, 0xAF43U);
    acc = (uint16_t)(0U);
    acc = str_len(mode_arg, flags_arg);
    tmp_word = (uint16_t)(acc);
    base = (uint16_t)(mem_rd16(0xAF43U, 0x184CU));
    extra_seg = mem_rd16(0xAF43U, (uint16_t)(0x184CU + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, base)), mode_arg, flags_arg, acc, acc);
    acc = (uint16_t)(tmp_word);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    mode_arg = (uint16_t)((uint16_t)(mode_arg) + (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1858U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1858U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x80U));
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1860U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1860U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x14U));
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x185CU));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x185CU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1864U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1864U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x185CU));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x185CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    tmp_word = (uint16_t)(acc);
    src_off = (uint16_t)(mem_rd16(0xAF43U, 0x185CU));
    extra_seg = mem_rd16(0xAF43U, (uint16_t)(0x185CU + 2U));
    acc = (uint16_t)(mode_arg);
    hi_word = (uint16_t)(flags_arg);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1870U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1870U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x186CU));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x186CU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, src_off)));
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1868U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1868U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(tmp_word));
    goto L_036D;
L_0252:
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1858U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1858U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(0x80U)) goto L_0291;
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x185CU));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x185CU + 2U));
    acc = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x186CU));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x186CU + 2U));
    acc = memset_bytes(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), acc, mem_rd16(data_seg, dst_off));
    acc = (uint16_t)(0x1940U);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x186CU));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x186CU + 2U));
    acc = str_copy(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), acc, 0xAF43U);
L_0291:
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(flags_arg));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_02BC;
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1858U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1858U + 2U));
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x186CU));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x186CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(4U));
    acc = hc_page_process_entry_reset(acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), mode_arg);
L_02BC:
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1858U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1858U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((int16_t)(mem_rd16(data_seg, dst_off)) >> ((1U) & 0x1FU)));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_02C8;
    goto L_0369;
L_02C8:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x1946U);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x186CU));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x186CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(4U));
    acc = hc_emit_raster_line(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), acc, 0xAF43U, acc, acc);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1858U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1858U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x80U));
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1864U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1864U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) ^ (uint16_t)(1U)));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_030A;
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1868U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1868U + 2U));
    goto L_030F;
L_030A:
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1870U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1870U + 2U));
L_030F:
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x186CU));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x186CU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    goto L_0369;
L_0320:
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1858U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1858U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0x80U)) goto L_035C;
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x1946U);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x186CU));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x186CU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(4U));
    acc = hc_emit_raster_line(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), acc, 0xAF43U, acc, acc);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1858U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1858U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x80U));
L_035C:
    acc = (uint16_t)(0x19FCU);
    acc = hc_fmt_copy_text_field(acc, 0xAF43U);
L_0369:
    acc = (uint16_t)(0U);
    hi_word = (uint16_t)(acc);
L_036D:
    return acc;
}

/**
 * @brief Hardcopy raster/pcl formatter: Dispatch operation via switch jump table (init)
 * @address AF43:0373 (phys 0xAF7A3, 583 bytes)
 */
uint16_t hc_fmt_dispatch_state_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAF43U;
    uint16_t extra_seg = 0xAF43U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    state_val = (uint16_t)(0x19FFU);
    cur_val = (uint16_t)(0xAF43U);
    loop_idx = (uint16_t)(0x1A34U);
    tmp_word = (uint16_t)(0xAF43U);
    acc = (uint16_t)(idx_arg);
    if ((uint16_t)(acc) <= (uint16_t)(4U)) goto L_0396;
    goto L_0542;
L_0396:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_03A9;
        case 1U: goto L_0542;
        case 2U: goto L_0542;
        case 3U: goto L_0542;
        case 4U: goto L_0438;
        default: break;
    }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x542U));
    hi_word = (uint16_t)((uint16_t)(hi_word) + 1U);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x438U));
L_03A9:
    acc = hc_format_banner_timestamp(mode_arg, flags_arg, state_val, cur_val, loop_idx, tmp_word);
    acc = (uint16_t)(1U);
    acc = str_len(mode_arg, flags_arg);
    base = (uint16_t)(mem_rd16(0xAF43U, 0x184CU));
    extra_seg = mem_rd16(0xAF43U, (uint16_t)(0x184CU + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, base)), mode_arg, flags_arg, acc, acc);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1860U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1860U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xAF43U, 0x1878U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x14U));
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1874U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1874U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x187AU));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x187AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x80U));
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1874U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1874U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    entry_off = (uint16_t)(acc);
    src_off = (uint16_t)(mem_rd16(0xAF43U, 0x1874U));
    extra_seg = mem_rd16(0xAF43U, (uint16_t)(0x1874U + 2U));
    acc = (uint16_t)(mode_arg);
    hi_word = (uint16_t)(flags_arg);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1868U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1868U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, src_off)));
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1870U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1870U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(entry_off));
    goto L_05B4;
L_0438:
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x187AU));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x187AU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(0x80U)) goto L_0491;
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1874U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1874U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1868U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1868U + 2U));
    acc = memset_bytes(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), acc, acc);
    acc = (uint16_t)(0x1948U);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1868U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1868U + 2U));
    acc = str_copy(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), acc, 0xAF43U);
    acc = (uint16_t)(0x194CU);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1870U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1870U + 2U));
    acc = str_copy(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), acc, 0xAF43U);
L_0491:
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(flags_arg));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_04DF;
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x187AU));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x187AU + 2U));
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1868U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1868U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(3U));
    acc = hc_page_dispatch_state_init(acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), mode_arg);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x187AU));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x187AU + 2U));
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1870U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1870U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(5U));
    acc = hc_page_dispatch_state_reset(acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), mode_arg);
L_04DF:
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x187AU));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x187AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((int16_t)(mem_rd16(data_seg, dst_off)) >> ((1U) & 0x1FU)));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_04EB;
    goto L_05B0;
L_04EB:
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x1952U);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1868U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1868U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(3U));
    acc = hc_emit_raster_line(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), acc, 0xAF43U, acc, acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x1952U);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1870U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1870U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(5U));
    acc = hc_emit_raster_line(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), acc, 0xAF43U, acc, acc);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x187AU));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x187AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x80U));
    goto L_05B0;
L_0542:
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x187AU));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x187AU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0x80U)) goto L_05A3;
    acc = (uint16_t)(0U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x1952U);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1868U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1868U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(3U));
    acc = hc_emit_raster_line(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), acc, 0xAF43U, acc, acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x1952U);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1870U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1870U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(5U));
    acc = hc_emit_raster_line(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), acc, 0xAF43U, acc, acc);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x187AU));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x187AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0x80U));
L_05A3:
    acc = (uint16_t)(0x1A3BU);
    acc = hc_fmt_copy_text_field(acc, 0xAF43U);
L_05B0:
    acc = (uint16_t)(0U);
    hi_word = (uint16_t)(acc);
L_05B4:
    return acc;
}

/**
 * @brief Emit HPGL plotter page initialization header
 * @address AF43:05BA (phys 0xAF9EA, 226 bytes)
 * @strings "SP%1d;DI0,1;SR0.70,1.90;SC0,800,", "SC;PA;PU0,0;SP0;"
 */
uint16_t hpgl_emit_page_header(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAF43U;
    uint16_t extra_seg = 0xAF43U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(idx_arg);
    if ((uint16_t)(acc) <= (uint16_t)(4U)) goto L_05CA;
    goto L_068B;
L_05CA:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_05DD;
        case 1U: goto L_068B;
        case 2U: goto L_068B;
        case 3U: goto L_068B;
        case 4U: goto L_0671;
        default: break;
    }
    fpu_push(fpu_rd_f64(data_seg, dst_off));
    acc = (uint16_t)(mem_rd16(data_seg, 0x68BU));
    acc = (uint16_t)(mem_rd16(data_seg, 0x671U));
L_05DD:
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1854U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1854U + 2U));
    acc = hpgl_reset_plotter_state(mem_rd16(data_seg, dst_off));
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1882U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1882U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)));
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x187EU));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x187EU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    acc = (uint16_t)(0x1A3EU);
    acc = (uint16_t)(mode_arg);
    hi_word = (uint16_t)(flags_arg);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1868U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1868U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    acc = common_sprintf_fmt(acc, hi_word, acc, 0xAF43U, acc);
    mode_arg = (uint16_t)(acc);
    flags_arg = (uint16_t)(hi_word);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x1A68U);
    acc = hc_format_banner_timestamp(mode_arg, hi_word, acc, 0xAF43U, acc, acc);
    acc = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1868U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1868U + 2U));
    acc = str_len(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1868U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1868U + 2U));
    base = (uint16_t)(mem_rd16(0xAF43U, 0x184CU));
    extra_seg = mem_rd16(0xAF43U, (uint16_t)(0x184CU + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, base)), mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), acc, acc);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1868U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1868U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x5C8U));
    goto L_0698;
L_0671:
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1868U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1868U + 2U));
    acc = hpgl_dispatch_state_init(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), mode_arg, flags_arg);
    goto L_0698;
L_068B:
    acc = (uint16_t)(0x1AACU);
    acc = hc_fmt_copy_text_field(acc, 0xAF43U);
L_0698:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Hardcopy raster/pcl formatter: Dispatch operation via switch jump table (reset)
 * @address AF43:069C (phys 0xAFACC, 469 bytes)
 */
uint16_t hc_fmt_dispatch_state_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAF43U;
    uint16_t extra_seg = 0xAF43U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    uint16_t saved_val = 0U;

    state_val = (uint16_t)(0x1ABEU);
    cur_val = (uint16_t)(0xAF43U);
    acc = (uint16_t)(idx_arg);
    if ((uint16_t)(acc) <= (uint16_t)(4U)) goto L_06B7;
    goto L_0843;
L_06B7:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_06CA;
        case 1U: goto L_0843;
        case 2U: goto L_0843;
        case 3U: goto L_0843;
        case 4U: goto L_0752;
        default: break;
    }
    (void)saved_val;
    return acc;
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off + 0x8U), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off + 0x8U))) | (uint8_t)(LO_BYTE(acc))));
    base = (uint16_t)((uint16_t)(base) + 1U);
    mem_wr8(stack_seg, (uint16_t)(frame_bp + src_off + 0x7U), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off + 0x7U))) | (uint8_t)(LO_BYTE(hi_word))));
L_06CA:
    acc = (uint16_t)(0U);
    acc = hc_format_banner_timestamp(mode_arg, flags_arg, state_val, cur_val, acc, acc);
    acc = (uint16_t)(0U);
    acc = str_len(mode_arg, flags_arg);
    loop_idx = (uint16_t)(acc);
    base = (uint16_t)(mem_rd16(0xAF43U, 0x184CU));
    extra_seg = mem_rd16(0xAF43U, (uint16_t)(0x184CU + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, base)), mode_arg, flags_arg, acc, acc);
    acc = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1886U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1886U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1864U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1864U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1860U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1860U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(0xAF43U, 0x188AU)); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x14U));
    tmp_word = (uint16_t)(acc);
    acc = (uint16_t)(loop_idx);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mode_arg));
    hi_word = (uint16_t)(flags_arg);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1868U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1868U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(tmp_word));
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1870U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1870U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(tmp_word));
    goto L_086B;
L_0752:
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(flags_arg));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_075D;
    goto L_0829;
L_075D:
    entry_off = (uint16_t)(0U);
L_0762:
    if ((int16_t)(entry_off) < (int16_t)(4U)) goto L_076B;
    goto L_0829;
L_076B:
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1864U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1864U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_077C;
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1868U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1868U + 2U));
    goto L_0781;
L_077C:
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1870U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1870U + 2U));
L_0781:
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    saved_val = (uint16_t)(acc);
    entry_seg = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(4U));
    acc = hc_page_handle_operation_setup(acc, hi_word, mode_arg);
    loop_idx = (uint16_t)(acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0823;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xEU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x1BU));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x1U), (uint8_t)(0x49U));
    base = (uint16_t)(mem_rd16(0xAF43U, 0x1886U));
    extra_seg = mem_rd16(0xAF43U, (uint16_t)(0x1886U + 2U));
    src_off = (uint16_t)(entry_off);
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(mem_rd16(extra_seg, base)));
    SET_LO(acc, mem_rd8(0xAF43U, (uint16_t)(src_off + 0x1954U)));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x2U), (uint8_t)(LO_BYTE(acc)));
    acc = (uint16_t)(loop_idx);
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(0xAF43U, 0x188CU)); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x30U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x3U), (uint8_t)(LO_BYTE(acc)));
    acc = (uint16_t)(loop_idx);
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(0xAF43U, 0x188EU)); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(0xAF43U, 0x188CU)); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    acc = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x30U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x4U), (uint8_t)(LO_BYTE(acc)));
    acc = (uint16_t)(loop_idx);
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(0xAF43U, 0x188EU)); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    acc = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x30U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x5U), (uint8_t)(LO_BYTE(acc)));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(loop_idx);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(6U));
    base = (uint16_t)(mem_rd16(0xAF43U, 0x184CU));
    extra_seg = mem_rd16(0xAF43U, (uint16_t)(0x184CU + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, base)), dst_off, entry_seg, acc, acc);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1864U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1864U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) ^ (uint16_t)(1U)));
L_0823:
    entry_off = (uint16_t)((uint16_t)(entry_off) + 1U);
    goto L_0762;
L_0829:
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1886U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1886U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(0xAF43U, 0x1890U)); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    mem_wr16(data_seg, dst_off, (uint16_t)(hi_word));
    if ((uint16_t)(hi_word) != (uint16_t)(0U)) goto L_0867;
    acc = (uint16_t)(0x1964U);
    goto L_085E;
L_0843:
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1886U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1886U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_085A;
    acc = (uint16_t)(0x1964U);
    acc = hc_fmt_copy_text_field(acc, 0xAF43U);
L_085A:
    acc = (uint16_t)(0x1AE1U);
L_085E:
    acc = hc_fmt_copy_text_field(acc, 0xAF43U);
L_0867:
    acc = (uint16_t)(0U);
    hi_word = (uint16_t)(acc);
L_086B:
    (void)saved_val;
    return acc;
}

/**
 * @brief Hardcopy raster/pcl formatter: Dispatch operation via switch jump table (setup)
 * @address AF43:0871 (phys 0xAFCA1, 684 bytes)
 */
uint16_t hc_fmt_dispatch_state_setup(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAF43U;
    uint16_t extra_seg = 0xAF43U;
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

    acc = (uint16_t)(idx_arg);
    if ((uint16_t)(acc) <= (uint16_t)(4U)) goto L_0884;
    goto L_0B06;
L_0884:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 1U: goto L_0B06;
        case 2U: goto L_0B06;
        case 3U: goto L_0B06;
        case 4U: goto L_0A44;
        default: break;
    }
    { uint16_t swap_tmp = (uint16_t)(dst_off); dst_off = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    mem_wr8(data_seg, 0x60BU, (uint8_t)((uint8_t)(mem_rd8(data_seg, 0x60BU)) | (uint8_t)(LO_BYTE(acc))));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, 0x440BU)));
    SET_HI(count, (uint8_t)(HI_BYTE(count)) | (uint8_t)(mem_rd8(data_seg, 0x1EC4U)));
    /* pushaw  */
    mem_wr8(data_seg, 0x3EC5U, (uint8_t)((uint8_t)(mem_rd8(data_seg, 0x3EC5U)) - (uint8_t)(HI_BYTE(count)) - carry_bit));
    /* pushaw  */
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off + 0x2505U), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off + 0x2505U))) - (uint8_t)(LO_BYTE(count)) - carry_bit));
    extra_seg = (uint16_t)(0U);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(0x8080U));
    tmp_word = (uint16_t)(acc);
    base = (uint16_t)(mem_rd16(0xAF43U, 0x1892U));
    extra_seg = mem_rd16(0xAF43U, (uint16_t)(0x1892U + 2U));
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1892U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1892U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x7F80U));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, base)));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(0x8080U));
    loop_idx = (uint16_t)(acc);
    src_off = (uint16_t)(0U);
L_08C9:
    if ((int16_t)(src_off) >= (int16_t)(8U)) goto L_093D;
    base = (uint16_t)(src_off);
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(mem_rd16(0xAF43U, 0x1882U)));
    data_seg = (uint16_t)(mem_rd16(0xAF43U, 0x1884U));
    dst_off = (uint16_t)(mem_rd16(data_seg, base));
    acc = (uint16_t)(dst_off);
    SET_LO(count, 8U);
    acc = (uint16_t)((uint16_t)(acc) >> ((LO_BYTE(count)) & 0x1FU));
    base = (uint16_t)(acc);
    base = (uint16_t)((uint16_t)(base) & (uint16_t)(0xFU));
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xAF43U, (uint16_t)(base + 0x1968U)));
    field_seg = (uint16_t)(acc);
    acc = (uint16_t)(dst_off);
    SET_LO(count, 4U);
    acc = (uint16_t)((uint16_t)(acc) >> ((LO_BYTE(count)) & 0x1FU));
    base = (uint16_t)(acc);
    base = (uint16_t)((uint16_t)(base) & (uint16_t)(0xFU));
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xAF43U, (uint16_t)(base + 0x1968U)));
    byte_val = (uint16_t)(acc);
    base = (uint16_t)(dst_off);
    base = (uint16_t)((uint16_t)(base) & (uint16_t)(0xFU));
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xAF43U, (uint16_t)(base + 0x1968U)));
    next_idx = (uint16_t)(acc);
    base = (uint16_t)(src_off);
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(mem_rd16(0xAF43U, 0x1882U)));
    SET_LO(count, 4U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    count = (uint16_t)(acc);
    acc = (uint16_t)(byte_val);
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(field_seg));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(count));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(0xC080U));
    mem_wr16(data_seg, base, (uint16_t)(acc));
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_08C9;
L_093D:
    SET_LO(match_flag, 5U);
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x11U), (uint8_t)(4U));
    base = (uint16_t)(mem_rd16(0xAF43U, 0x1860U));
    extra_seg = mem_rd16(0xAF43U, (uint16_t)(0x1860U + 2U));
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1892U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1892U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((int16_t)(acc) <= (int16_t)(mem_rd16(extra_seg, base))) goto L_096E;
    acc = (uint16_t)(tmp_word);
    retry_cnt = (uint16_t)(acc);
    acc = (uint16_t)(loop_idx);
    tmp_word = (uint16_t)(acc);
    acc = (uint16_t)(retry_cnt);
    loop_idx = (uint16_t)(acc);
    SET_LO(work_word, 0xACU);
    goto L_0972;
L_096E:
    SET_LO(work_word, 0xA0U);
L_0972:
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0xFU), (uint8_t)(0x81U));
    SET_LO(acc, mem_rd8(stack_seg, (uint16_t)(frame_bp - 0x5U)));
    SET_LO(saved_val, LO_BYTE(acc));
    SET_LO(acc, LO_BYTE(tmp_word));
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0xDU), (uint8_t)(LO_BYTE(acc)));
    SET_LO(acc, mem_rd8(stack_seg, (uint16_t)(frame_bp - 0x7U)));
    SET_LO(entry_seg, LO_BYTE(acc));
    SET_LO(acc, LO_BYTE(loop_idx));
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0xBU), (uint8_t)(LO_BYTE(acc)));
    acc = (uint16_t)((uint16_t)(frame_bp - 0x11U));
    hi_word = (uint16_t)(stack_seg);
    field_off = (uint16_t)(acc);
    res_code = (uint16_t)(hi_word);
    retry_cnt = (uint16_t)(0U);
    src_off = (uint16_t)(7U);
L_09A1:
    if ((uint16_t)(src_off) == (uint16_t)(0U)) goto L_09BB;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x1AU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x1AU) + 2U));
    field_off = (uint16_t)((uint16_t)(field_off) + 1U);
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    SET_HI(acc, 0U);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(retry_cnt));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x7FU));
    retry_cnt = (uint16_t)(acc);
    src_off = (uint16_t)((uint16_t)(src_off) - 1U);
    goto L_09A1;
L_09BB:
    acc = (uint16_t)(retry_cnt);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(0x80U));
    SET_LO(entry_off, LO_BYTE(acc));
    mem_wr8(stack_seg, (uint16_t)(frame_bp - 0x9U), (uint8_t)(2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&match_flag);
    hi_word = (uint16_t)(stack_seg);
    field_off = (uint16_t)(acc);
    res_code = (uint16_t)(hi_word);
    active_id = (uint16_t)(0xAU);
L_09D8:
    acc = (uint16_t)(active_id);
    active_id = (uint16_t)((uint16_t)(active_id) - 1U);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_09FF;
    acc = (uint16_t)(1U);
    acc = (uint16_t)(field_off);
    hi_word = (uint16_t)(res_code);
    field_off = (uint16_t)((uint16_t)(field_off) + 1U);
    base = (uint16_t)(mem_rd16(0xAF43U, 0x184CU));
    extra_seg = mem_rd16(0xAF43U, (uint16_t)(0x184CU + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, base)), acc, hi_word, acc, acc);
    goto L_09D8;
L_09FF:
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1864U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1864U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1860U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1860U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x14U));
    src_off = (uint16_t)(acc);
    base = (uint16_t)(mode_arg);
    count = (uint16_t)(flags_arg);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1868U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1868U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(base));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(count));
    acc = (uint16_t)(src_off);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(base));
    hi_word = (uint16_t)(count);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1870U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1870U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    byte_val = (uint16_t)(acc);
    field_seg = (uint16_t)(hi_word);
    acc = (uint16_t)(src_off);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(byte_val));
    goto L_0B17;
L_0A44:
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(flags_arg));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0A4F;
    goto L_0B13;
L_0A4F:
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1864U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1864U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_0A60;
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1868U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1868U + 2U));
    goto L_0A65;
L_0A60:
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1870U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1870U + 2U));
L_0A65:
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFFFU));
    src_off = (uint16_t)(acc);
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0A8D;
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1882U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1882U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x2U), (uint8_t)(LO_BYTE(acc)));
    goto L_0AB8;
L_0A8D:
    acc = (uint16_t)(src_off);
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mode_arg));
    hi_word = (uint16_t)(flags_arg);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
L_0A9F:
    src_off = (uint16_t)((uint16_t)(src_off) - (uint16_t)(2U));
    if ((uint16_t)(src_off) == (uint16_t)(0U)) goto L_0AB8;
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base - 0x2U)))) goto L_0AB8;
    state_val = (uint16_t)((uint16_t)(state_val) - (uint16_t)(2U));
    goto L_0A9F;
L_0AB8:
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(2U));
    dst_off = (uint16_t)(src_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mode_arg));
    data_seg = (uint16_t)(flags_arg);
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x2U), (uint8_t)(2U));
    acc = (uint16_t)(src_off);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(2U));
    acc = memcpy_bytes(loop_idx, tmp_word, acc, flags_arg, acc);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(src_off);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    base = (uint16_t)(mem_rd16(0xAF43U, 0x184CU));
    extra_seg = mem_rd16(0xAF43U, (uint16_t)(0x184CU + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, base)), loop_idx, tmp_word, acc, acc);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1864U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1864U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) ^ (uint16_t)(1U)));
    goto L_0B13;
L_0B06:
    acc = (uint16_t)(0x1AE4U);
    acc = hc_fmt_copy_text_field(acc, 0xAF43U);
L_0B13:
    acc = (uint16_t)(0U);
    hi_word = (uint16_t)(acc);
L_0B17:
    (void)cur_val;
    (void)next_idx;
    return acc;
}

/**
 * @brief Emit HP PCL 100 DPI raster graphics header
 * @address AF43:0B1D (phys 0xAFF4D, 427 bytes)
 * @strings "*t100R*r1A", "*t100R*r1280s1A", "*rBE"
 */
uint16_t pcl_emit_raster_header(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAF43U;
    uint16_t extra_seg = 0xAF43U;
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

    state_val = (uint16_t)(0x1AE6U);
    cur_val = (uint16_t)(0xAF43U);
    acc = (uint16_t)(idx_arg);
    if ((uint16_t)(acc) <= (uint16_t)(4U)) goto L_0B38;
    goto L_0CB1;
L_0B38:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 1U: goto L_0CB1;
        case 2U: goto L_0CB1;
        case 3U: goto L_0CB1;
        case 4U: goto L_0BE7;
        default: break;
    }
    base = (uint16_t)((uint16_t)(base) - 1U);
    src_off = (uint16_t)((uint16_t)(src_off) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(base + dst_off - 0x4EF4U))));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(0xB1U));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) | (uint8_t)(0xE7U));
    frame_bp = (uint16_t)((uint16_t)(frame_bp) | (uint16_t)(mem_rd16(data_seg, 0x3EC5U)));
    { uint16_t swap_tmp = (uint16_t)(src_off); src_off = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    mem_wr8(stack_seg, (uint16_t)(frame_bp + dst_off + 0x3DU), (uint8_t)((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off + 0x3DU))) - (uint8_t)(LO_BYTE(acc)) - carry_bit));
    if ((uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off + 0x3DU))) == (uint8_t)(0U)) goto L_0B5B;
    acc = (uint16_t)(0x1B1BU);
    goto L_0B5F;
L_0B5B:
    acc = (uint16_t)(0x1B28U);
L_0B5F:
    acc = hc_format_banner_timestamp(mode_arg, flags_arg, state_val, cur_val, acc, 0xAF43U);
    acc = (uint16_t)(0U);
    acc = str_len(mode_arg, flags_arg);
    tmp_word = (uint16_t)(acc);
    base = (uint16_t)(mem_rd16(0xAF43U, 0x184CU));
    extra_seg = mem_rd16(0xAF43U, (uint16_t)(0x184CU + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, base)), mode_arg, flags_arg, acc, acc);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1860U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1860U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(0xAF43U, 0x1890U)); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x14U));
    loop_idx = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x189AU));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x189AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1864U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1864U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    src_off = (uint16_t)(loop_idx);
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(acc));
    acc = (uint16_t)(tmp_word);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mode_arg));
    hi_word = (uint16_t)(flags_arg);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1868U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1868U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(src_off));
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1870U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1870U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    goto L_0CC2;
L_0BE7:
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(flags_arg));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0BF2;
    goto L_0CBE;
L_0BF2:
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1864U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1864U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_0C03;
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1868U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1868U + 2U));
    goto L_0C08;
L_0C03:
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1870U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1870U + 2U));
L_0C08:
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x14U));
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    work_word = (uint16_t)(acc);
    saved_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1896U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1896U + 2U));
    acc = (uint16_t)(entry_seg);
    hi_word = (uint16_t)(entry_off);
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    acc = hc_page_handle_operation_config(acc, hi_word, mode_arg);
    tmp_word = (uint16_t)(acc);
    loop_idx = (uint16_t)(acc);
    entry_seg = (uint16_t)((uint16_t)(entry_seg) - 1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(0x57U));
L_0C4A:
    entry_seg = (uint16_t)((uint16_t)(entry_seg) - 1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xCU) + 2U));
    acc = (uint16_t)(tmp_word);
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(0xAF43U, 0x188EU)); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    acc = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x30U));
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    acc = (uint16_t)(tmp_word);
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(0xAF43U, 0x188EU)); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    tmp_word = (uint16_t)(acc);
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0C4A;
    entry_seg = (uint16_t)((uint16_t)(entry_seg) - 1U);
    dst_off = (uint16_t)(entry_seg);
    mem_wr8(data_seg, dst_off, (uint8_t)(0x62U));
    entry_seg = (uint16_t)((uint16_t)(entry_seg) - 1U);
    dst_off = (uint16_t)(entry_seg);
    mem_wr8(data_seg, dst_off, (uint8_t)(0x2AU));
    entry_seg = (uint16_t)((uint16_t)(entry_seg) - 1U);
    dst_off = (uint16_t)(entry_seg);
    mem_wr8(data_seg, dst_off, (uint8_t)(0x1BU));
    acc = (uint16_t)(0U);
    acc = (uint16_t)(work_word);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(dst_off));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(loop_idx));
    base = (uint16_t)(mem_rd16(0xAF43U, 0x184CU));
    extra_seg = mem_rd16(0xAF43U, (uint16_t)(0x184CU + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, base)), dst_off, entry_off, acc, acc);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1864U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1864U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) ^ (uint16_t)(1U)));
    goto L_0CBE;
L_0CB1:
    acc = (uint16_t)(0x1B3AU);
    acc = hc_fmt_copy_text_field(acc, 0xAF43U);
L_0CBE:
    acc = (uint16_t)(0U);
    hi_word = (uint16_t)(acc);
L_0CC2:
    (void)saved_val;
    return acc;
}

/**
 * @brief Hardcopy raster/pcl formatter: Dispatch operation via switch jump table (config)
 * @address AF43:0CC8 (phys 0xB00F8, 430 bytes)
 */
uint16_t hc_fmt_dispatch_state_config(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAF43U;
    uint16_t extra_seg = 0xAF43U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    state_val = (uint16_t)(0x1B41U);
    cur_val = (uint16_t)(0xAF43U);
    loop_idx = (uint16_t)(0x1B74U);
    tmp_word = (uint16_t)(0xAF43U);
    acc = (uint16_t)(idx_arg);
    if ((uint16_t)(acc) <= (uint16_t)(4U)) goto L_0CEB;
    goto L_0E22;
L_0CEB:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_0CFE;
        case 1U: goto L_0E22;
        case 2U: goto L_0E22;
        case 3U: goto L_0E22;
        case 4U: goto L_0D7C;
        default: break;
    }
    mem_wr8(data_seg, src_off, (uint8_t)((uint8_t)(mem_rd8(data_seg, src_off)) - 1U));
    SET_LO(count, (uint8_t)(LO_BYTE(count)) & (uint8_t)(mem_rd8(data_seg, 0xE22U)));
    SET_LO(count, (uint8_t)(LO_BYTE(count)) & (uint8_t)(mem_rd8(data_seg, 0xD7CU)));
L_0CFE:
    acc = hc_format_banner_timestamp(mode_arg, flags_arg, state_val, cur_val, loop_idx, tmp_word);
    acc = (uint16_t)(0U);
    acc = str_len(mode_arg, flags_arg);
    entry_off = (uint16_t)(acc);
    base = (uint16_t)(mem_rd16(0xAF43U, 0x184CU));
    extra_seg = mem_rd16(0xAF43U, (uint16_t)(0x184CU + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, base)), mode_arg, flags_arg, acc, acc);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1860U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1860U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xAF43U, 0x18A2U)); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x14U));
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x189EU));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x189EU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x18A4U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x18A4U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xCU));
    src_off = (uint16_t)(mem_rd16(0xAF43U, 0x189EU));
    extra_seg = mem_rd16(0xAF43U, (uint16_t)(0x189EU + 2U));
    acc = (uint16_t)(entry_off);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mode_arg));
    hi_word = (uint16_t)(flags_arg);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1868U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1868U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, src_off)));
    goto L_0E70;
L_0D7C:
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x18A4U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x18A4U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(0xCU)) goto L_0DBB;
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x189EU));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x189EU + 2U));
    acc = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1868U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1868U + 2U));
    acc = memset_bytes(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), acc, mem_rd16(data_seg, dst_off));
    acc = (uint16_t)(0x1988U);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1868U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1868U + 2U));
    acc = str_copy(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), acc, 0xAF43U);
L_0DBB:
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(flags_arg));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0DE6;
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x18A4U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x18A4U + 2U));
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1868U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1868U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(4U));
    acc = hc_page_dispatch_state(acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), mode_arg);
L_0DE6:
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x18A4U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x18A4U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) - 1U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_0E6C;
    acc = (uint16_t)(1U);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0x198EU);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1868U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1868U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(4U));
    acc = hc_emit_raster_line(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), acc, 0xAF43U, acc, acc);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x18A4U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x18A4U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xCU));
    goto L_0E6C;
L_0E22:
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x18A4U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x18A4U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(0xCU)) goto L_0E5F;
    acc = (uint16_t)(1U);
    acc = (uint16_t)(3U);
    acc = (uint16_t)(0x198EU);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1868U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1868U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(4U));
    acc = hc_emit_raster_line(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), acc, 0xAF43U, acc, acc);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x18A4U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x18A4U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0xCU));
L_0E5F:
    acc = (uint16_t)(0x1B7BU);
    acc = hc_fmt_copy_text_field(acc, 0xAF43U);
L_0E6C:
    acc = (uint16_t)(0U);
    hi_word = (uint16_t)(acc);
L_0E70:
    return acc;
}

/**
 * @brief Hardcopy raster/pcl formatter: Dispatch operation via switch jump table (open)
 * @address AF43:0E76 (phys 0xB02A6, 325 bytes)
 */
uint16_t hc_fmt_dispatch_state_open(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAF43U;
    uint16_t extra_seg = 0xAF43U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;

    state_val = (uint16_t)(0x1B7DU);
    cur_val = (uint16_t)(0xAF43U);
    acc = (uint16_t)(idx_arg);
    if ((uint16_t)(acc) <= (uint16_t)(4U)) goto L_0E91;
    goto L_0FA4;
L_0E91:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_0EA4;
        case 1U: goto L_0FA4;
        case 2U: goto L_0FA4;
        case 3U: goto L_0FA4;
        case 4U: goto L_0F46;
        default: break;
    }
    mem_copy8(extra_seg, dst_off, data_seg, src_off, 1U);
    mem_copy8(extra_seg, dst_off, data_seg, src_off, 1U);
    /* shld word ptr [bx], cx, 0xa4 */
    /* cmovbe cx, word ptr [bx] */
L_0EA4:
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1892U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1892U + 2U));
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1860U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1860U + 2U));
    acc = (uint16_t)(0x1B9BU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = sprintf_a(acc, stack_seg, acc, 0xAF43U, mem_rd16(data_seg, dst_off), mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = hc_format_banner_timestamp(mode_arg, flags_arg, state_val, cur_val, acc, stack_seg);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1854U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1854U + 2U));
    if (((mem_rd16(data_seg, (uint16_t)(dst_off + 0x1U))) & (2U)) == 0U) goto L_0F04;
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x18ACU));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x18ACU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x18A8U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x18A8U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    loop_idx = (uint16_t)(0U);
    goto L_0F17;
L_0F04:
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x18A8U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x18A8U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(0U));
    loop_idx = (uint16_t)(1U);
L_0F17:
    acc = (uint16_t)(1U);
    acc = str_len(mode_arg, flags_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(loop_idx));
    base = (uint16_t)(mem_rd16(0xAF43U, 0x184CU));
    extra_seg = mem_rd16(0xAF43U, (uint16_t)(0x184CU + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, base)), mode_arg, flags_arg, acc, acc);
    acc = (uint16_t)(mode_arg);
    hi_word = (uint16_t)(flags_arg);
    goto L_0FB5;
L_0F46:
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(flags_arg));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0F70;
    acc = (uint16_t)(1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFFFU));
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(2U));
    base = (uint16_t)(mem_rd16(0xAF43U, 0x184CU));
    extra_seg = mem_rd16(0xAF43U, (uint16_t)(0x184CU + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, base)), acc, flags_arg, acc, acc);
L_0F70:
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x18A8U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x18A8U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U))));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0FB1;
    acc = (uint16_t)(0U);
    acc = str_len(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x18A8U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x18A8U + 2U));
    base = (uint16_t)(mem_rd16(0xAF43U, 0x184CU));
    extra_seg = mem_rd16(0xAF43U, (uint16_t)(0x184CU + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, base)), mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), acc, acc);
    goto L_0FB1;
L_0FA4:
    acc = (uint16_t)(0x1BA2U);
    acc = hc_fmt_copy_text_field(acc, 0xAF43U);
L_0FB1:
    acc = (uint16_t)(0U);
    hi_word = (uint16_t)(acc);
L_0FB5:
    return acc;
}

/**
 * @brief Hardcopy raster/pcl formatter: Execute subsystem operation
 * @address AF43:0FBB (phys 0xB03EB, 124 bytes)
 */
uint16_t hc_fmt_handle_operation(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAF43U;
    uint16_t extra_seg = 0xAF43U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;

    if ((uint16_t)(idx_arg) != (uint16_t)(0U)) goto L_0FF1;
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1860U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1860U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x14U));
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x18B0U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x18B0U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    src_off = (uint16_t)(mem_rd16(0xAF43U, 0x18B0U));
    extra_seg = mem_rd16(0xAF43U, (uint16_t)(0x18B0U + 2U));
    acc = (uint16_t)(mode_arg);
    hi_word = (uint16_t)(flags_arg);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x18B4U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x18B4U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, src_off)));
    goto L_1033;
L_0FF1:
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(flags_arg));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_102D;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1U)));
    SET_LO(count, 4U);
    acc = (uint16_t)((uint16_t)(acc) >> ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFU));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_102D;
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1U))) & (uint16_t)(0xFF0FU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1U))) | (uint16_t)(0U)));
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x18B4U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x18B4U + 2U));
    acc = hc_page_handle_operation_open(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    goto L_1033;
L_102D:
    acc = (uint16_t)(mode_arg);
    hi_word = (uint16_t)(flags_arg);
L_1033:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    return acc;
}

/**
 * @brief Hardcopy raster/pcl formatter: Execute subsystem operation (init)
 * @address AF43:1037 (phys 0xB0467, 100 bytes)
 */
uint16_t hc_fmt_handle_operation_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAF43U;
    uint16_t extra_seg = 0xAF43U;
    uint16_t frame_bp = 0U;

    if ((uint16_t)(idx_arg) != (uint16_t)(0U)) goto L_1071;
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1860U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1860U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x14U));
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x18B8U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x18B8U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    src_off = (uint16_t)(mem_rd16(0xAF43U, 0x18B8U));
    extra_seg = mem_rd16(0xAF43U, (uint16_t)(0x18B8U + 2U));
    acc = (uint16_t)(mode_arg);
    hi_word = (uint16_t)(flags_arg);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x18BCU));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x18BCU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(mem_rd16(extra_seg, src_off)));
    goto L_1097;
L_1071:
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(flags_arg));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_1093;
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x18BCU));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x18BCU + 2U));
    acc = hc_page_process_entry_setup(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    goto L_1097;
L_1093:
    acc = (uint16_t)(0U);
    hi_word = (uint16_t)(acc);
L_1097:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)frame_bp;
    return acc;
}

/**
 * @brief Hardcopy raster/pcl formatter: Execute subsystem operation (reset)
 * @address AF43:109B (phys 0xB04CB, 130 bytes)
 */
uint16_t hc_fmt_handle_operation_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAF43U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;

    if ((uint16_t)(idx_arg) != (uint16_t)(0U)) goto L_10C3;
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1854U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1854U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFU));
    if ((uint16_t)(acc) != (uint16_t)(2U)) goto L_1113;
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1860U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1860U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    mode_arg = (uint16_t)((uint16_t)(mode_arg) + (uint16_t)(acc));
    goto L_1113;
L_10C3:
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(flags_arg));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_1113;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if (((mem_rd16(data_seg, (uint16_t)(dst_off + 0x1U))) & (0xF0U)) != 0U) goto L_1113;
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1854U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1854U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFU));
    if ((uint16_t)(acc) != (uint16_t)(2U)) goto L_10FB;
    acc = hc_page_process_entry_init(mode_arg, flags_arg);
    goto L_1110;
L_10FB:
    acc = hc_page_process_entry(mode_arg, flags_arg);
L_1110:
L_1113:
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
 * @brief Hardcopy raster/pcl formatter: Read/return compact state flag or constant
 * @address AF43:111D (phys 0xB054D, 13 bytes)
 */
uint16_t hc_fmt_get_state_flag(void)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0U);
    hi_word = (uint16_t)(acc);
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
 * @brief Hardcopy raster/pcl formatter: Poll/delay for hardware timing completion
 * @address AF43:112A (phys 0xB055A, 107 bytes)
 */
uint16_t hc_fmt_poll_hw_timing(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAF43U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(flags_arg));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_116F;
    if ((uint16_t)(idx_arg) == (uint16_t)(0U)) goto L_116F;
L_113D:
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x18C0U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x18C0U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_1150;
    acc = common_rom_f5d8_0130_fn();
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_115E;
L_1150:
    acc = (uint16_t)(0x50U);
    acc = vrtx_delay_ms(acc);
    goto L_113D;
L_115E:
    acc = common_rom_f5d8_004f_fn(mode_arg, flags_arg, idx_arg);
L_116F:
    if ((uint16_t)(val_arg) == (uint16_t)(0U)) goto L_118D;
L_1175:
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x18C0U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x18C0U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_118D;
    acc = (uint16_t)(0x50U);
    acc = vrtx_delay_ms(acc);
    goto L_1175;
L_118D:
    acc = (uint16_t)(0U);
    hi_word = (uint16_t)(acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)hi_word;
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Hardcopy raster/pcl formatter: Poll/delay for hardware timing completion (init)
 * @address AF43:1195 (phys 0xB05C5, 178 bytes)
 */
uint16_t hc_fmt_poll_hw_timing_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAF43U;
    uint16_t extra_seg = 0xAF43U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(flags_arg));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_1207;
    if ((uint16_t)(idx_arg) == (uint16_t)(0U)) goto L_1207;
L_11A8:
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x18C4U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x18C4U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_11DA;
    src_off = (uint16_t)(mem_rd16(0xAF43U, 0x18CCU));
    extra_seg = mem_rd16(0xAF43U, (uint16_t)(0x18CCU + 2U));
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x18C8U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x18C8U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x2U)))) goto L_11CC;
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(extra_seg, src_off))) goto L_11DA;
L_11CC:
    acc = (uint16_t)(0x50U);
    acc = vrtx_delay_ms(acc);
    goto L_11A8;
L_11DA:
    acc = (uint16_t)(1U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&mode_arg);
    acc = common_rom_efc9_0000_fn(idx_arg, acc, stack_seg, acc, mem_rd16(0xAF43U, 0x18D0U), mem_rd16(0xAF43U, 0x18D2U));
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x18C4U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x18C4U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_1207;
    acc = common_rom_f487_01b7_fn();
L_1207:
    if ((uint16_t)(val_arg) == (uint16_t)(0U)) goto L_123F;
L_120D:
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x18C4U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x18C4U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_123F;
    src_off = (uint16_t)(mem_rd16(0xAF43U, 0x18CCU));
    extra_seg = mem_rd16(0xAF43U, (uint16_t)(0x18CCU + 2U));
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x18C8U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x18C8U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x2U)))) goto L_1231;
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(extra_seg, src_off))) goto L_123F;
L_1231:
    acc = (uint16_t)(0x50U);
    acc = vrtx_delay_ms(acc);
    goto L_120D;
L_123F:
    acc = (uint16_t)(0U);
    hi_word = (uint16_t)(acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)frame_bp;
    return acc;
}

/**
 * @brief Hardcopy raster/pcl formatter: Poll/delay for hardware timing completion (reset)
 * @address AF43:1247 (phys 0xB0677, 178 bytes)
 */
uint16_t hc_fmt_poll_hw_timing_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAF43U;
    uint16_t extra_seg = 0xAF43U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(flags_arg));
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_12B9;
    if ((uint16_t)(idx_arg) == (uint16_t)(0U)) goto L_12B9;
L_125A:
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x18D4U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x18D4U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_128C;
    src_off = (uint16_t)(mem_rd16(0xAF43U, 0x18DCU));
    extra_seg = mem_rd16(0xAF43U, (uint16_t)(0x18DCU + 2U));
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x18D8U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x18D8U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x2U)))) goto L_127E;
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(extra_seg, src_off))) goto L_128C;
L_127E:
    acc = (uint16_t)(0x50U);
    acc = vrtx_delay_ms(acc);
    goto L_125A;
L_128C:
    acc = (uint16_t)(1U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&mode_arg);
    acc = comm_read_with_abort(idx_arg, acc, stack_seg, acc, mem_rd16(0xAF43U, 0x18E0U), mem_rd16(0xAF43U, 0x18E2U));
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x18D4U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x18D4U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_12B9;
    acc = common_rom_f576_01dc_fn();
L_12B9:
    if ((uint16_t)(val_arg) == (uint16_t)(0U)) goto L_12F1;
L_12BF:
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x18D4U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x18D4U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) != (uint16_t)(0U)) goto L_12F1;
    src_off = (uint16_t)(mem_rd16(0xAF43U, 0x18DCU));
    extra_seg = mem_rd16(0xAF43U, (uint16_t)(0x18DCU + 2U));
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x18D8U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x18D8U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x2U)))) goto L_12E3;
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(extra_seg, src_off))) goto L_12F1;
L_12E3:
    acc = (uint16_t)(0x50U);
    acc = vrtx_delay_ms(acc);
    goto L_12BF;
L_12F1:
    acc = (uint16_t)(0U);
    hi_word = (uint16_t)(acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)frame_bp;
    return acc;
}

/**
 * @brief VRTX Task 18 (prio 90, Bank 0, FPU): Hardcopy / HPGL plotter engine
 * @address AF43:137E (phys 0xB07AE, 65 bytes)
 */
uint16_t task18_hardcopy_plotter(void)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAF43U;

    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x18E4U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x18E4U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x18E8U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x18E8U + 2U));
    acc = vrtx_qwait(mem_rd16(data_seg, dst_off));
L_1396:
    acc = hc_page_dispatch_ipc_event_init(mem_rd16(0xAF43U, 0x18ECU), mem_rd16(0xAF43U, 0x18EEU));
    acc = (uint16_t)(0U);
    acc = hc_fmt_dispatch_state_close();
    goto L_1396;
    return acc;
}

/**
 * @brief Hardcopy raster/pcl formatter: Dispatch operation via switch jump table (close)
 * @address AF43:13C3 (phys 0xB07F3, 74 bytes)
 */
uint16_t hc_fmt_dispatch_state_close(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAF43U;
    uint16_t extra_seg = 0xAF43U;
    uint16_t stack_seg = 0U;
    uint16_t carry_bit = 0U;

L_13CB:
    base = (uint16_t)(mem_rd16(0xAF43U, 0x18ECU));
    extra_seg = mem_rd16(0xAF43U, (uint16_t)(0x18ECU + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, base));
    data_seg = mem_rd16(extra_seg, (uint16_t)(base + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    SET_HI(acc, 0U);
    if ((uint16_t)(acc) > (uint16_t)(4U)) return acc;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        default: break;
    }
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x6AU) + carry_bit);
    stack_seg = (uint16_t)(dst_off);
    mem_wr8(data_seg, base, (uint8_t)((uint8_t)(mem_rd8(data_seg, base)) + (uint8_t)(0xEFU) + carry_bit));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(data_seg, 0x2E17U)) + carry_bit);
    acc = hc_page_dispatch_ipc_event_init(mem_rd16(0xAF43U, 0x18ECU), mem_rd16(0xAF43U, 0x18EEU));
    goto L_13CB;
    (void)stack_seg;
    return acc;
}

/**
 * @brief Hardcopy raster/pcl formatter: Invoke subsystem helper action
 * @address AF43:180C (phys 0xB0C3C, 32 bytes)
 */
uint16_t hc_fmt_call_sub_action(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAF43U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x56U);
    acc = common_rom_f2eb_0575_fn(acc, acc);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x18FCU));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x18FCU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Hardcopy raster/pcl formatter: Invoke subsystem helper action (init)
 * @address AF43:182C (phys 0xB0C5C, 32 bytes)
 */
uint16_t hc_fmt_call_sub_action_init(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xAF43U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x57U);
    acc = common_rom_f2eb_0575_fn(acc, acc);
    dst_off = (uint16_t)(mem_rd16(0xAF43U, 0x1908U));
    data_seg = mem_rd16(0xAF43U, (uint16_t)(0x1908U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Hardcopy page buffer: Invoke subsystem helper action
 * @address B0FE:0000 (phys 0xB0FE0, 32 bytes)
 */
uint16_t hc_page_call_sub_action(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB0FEU;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(1U);
    acc = (uint16_t)(0xEU);
    acc = common_rom_f2eb_0575_fn(acc, acc);
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xD9AU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xD9AU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Hardcopy page buffer: Invoke subsystem helper action (init)
 * @address B0FE:0020 (phys 0xB1000, 32 bytes)
 */
uint16_t hc_page_call_sub_action_init(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB0FEU;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(1U);
    acc = (uint16_t)(0xFU);
    acc = common_rom_f2eb_0575_fn(acc, acc);
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xD9EU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xD9EU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Hardcopy page buffer: Invoke subsystem helper action (reset)
 * @address B0FE:0040 (phys 0xB1020, 32 bytes)
 */
uint16_t hc_page_call_sub_action_reset(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB0FEU;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x10U);
    acc = common_rom_f2eb_0575_fn(acc, acc);
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDA2U));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDA2U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Hardcopy page buffer: Invoke subsystem helper action (setup)
 * @address B0FE:0060 (phys 0xB1040, 32 bytes)
 */
uint16_t hc_page_call_sub_action_setup(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB0FEU;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x11U);
    acc = common_rom_f2eb_0575_fn(acc, acc);
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDA6U));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDA6U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Hardcopy page buffer: Send IPC/VRTX notification message
 * @address B0FE:0080 (phys 0xB1060, 34 bytes)
 */
uint16_t hc_page_send_ipc_msg(void)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x32U);
    acc = (uint16_t)(0xE1AU);
    acc = (uint16_t)(0xF00CU);
    acc = ipc_send_msg(acc, acc, 0xB0FEU, acc, acc);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Hardcopy page buffer: Send IPC/VRTX notification message (init)
 * @address B0FE:0152 (phys 0xB1132, 148 bytes)
 */
uint16_t hc_page_send_ipc_msg_init(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB0FEU;
    uint16_t extra_seg = 0xB0FEU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;

    acc = (uint16_t)(mode_arg);
    hi_word = (uint16_t)(flags_arg);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDDEU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDDEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(0xF00AU);
    loop_idx = (uint16_t)(0x14U);
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    tmp_word = (uint16_t)(acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0xCU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    acc = (uint16_t)(0xF00AU);
    acc = ipc_send_msg(acc, acc, stack_seg, acc, acc);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x172U);
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDDEU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDDEU + 2U));
    acc = common_ipc_recv_msg(mem_rd16(data_seg, dst_off), state_val, cur_val, acc, acc);
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDE2U));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDE2U + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x8U)));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDE6U));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDE6U + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x6U)));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    src_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDD6U));
    extra_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDD6U + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1U))) & (uint16_t)(0xFF7FU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1U))) | (uint16_t)(0U)));
    (void)tmp_word;
    (void)loop_idx;
    (void)entry_off;
    return acc;
}

/**
 * @brief Hardcopy page buffer: Execute subsystem operation
 * @address B0FE:01E6 (phys 0xB11C6, 102 bytes)
 */
uint16_t hc_page_handle_operation(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB0FEU;
    uint16_t extra_seg = 0xB0FEU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    (void)idx_arg;

    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint8_t)(mem_rd8(extra_seg, src_off)) != (uint8_t)(4U)) goto L_0205;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFFFU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(4U));
    goto L_0208;
L_0205:
    acc = (uint16_t)(0x14U);
L_0208:
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFFFEU));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(0xB0FEU, 0xDC6U));
    hi_word = (uint16_t)(mem_rd16(0xB0FEU, 0xDC8U));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x7754U));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    mode_arg = (uint16_t)((uint16_t)(mode_arg) + (uint16_t)(acc));
    base = (uint16_t)(mode_arg);
    count = (uint16_t)(flags_arg);
    if ((uint16_t)(base) <= (uint16_t)(state_val)) goto L_0240;
    acc = (uint16_t)(mem_rd16(0xB0FEU, 0xDC6U));
    hi_word = (uint16_t)(mem_rd16(0xB0FEU, 0xDC8U));
    goto L_0246;
L_0240:
    acc = (uint16_t)(mode_arg);
    hi_word = (uint16_t)(flags_arg);
L_0246:
    (void)count;
    (void)cur_val;
    return acc;
}

/**
 * @brief Hardcopy page buffer: Dispatch IPC/queue event via jump table
 * @address B0FE:024C (phys 0xB122C, 550 bytes)
 */
uint16_t hc_page_dispatch_ipc_event(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB0FEU;
    uint16_t extra_seg = 0xB0FEU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;
    uint16_t saved_val = 0U;
    (void)flags_arg;

    src_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDC2U));
    extra_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDC2U + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(mode_arg);
    mem_wr8(data_seg, dst_off, (uint8_t)(LO_BYTE(acc)));
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDC2U));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDC2U + 2U));
    src_off = (uint16_t)(mem_rd16(data_seg, dst_off));
    extra_seg = mem_rd16(data_seg, (uint16_t)(dst_off + 2U));
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDAEU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDAEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    mem_wr8(extra_seg, (uint16_t)(src_off + 0x1U), (uint8_t)(LO_BYTE(acc)));
    acc = (uint16_t)(mode_arg);
    if ((uint16_t)(acc) <= (uint16_t)(5U)) goto L_027E;
    goto L_046C;
L_027E:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_03C3;
        case 3U: goto L_046C;
        case 4U: goto L_0431;
        case 5U: goto L_045F;
        default: break;
    }
    (void)base;
    (void)entry_seg;
    (void)saved_val;
    return acc;
    hi_word = (uint16_t)((uint16_t)(hi_word) + (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + dst_off - 0x6CFEU))));
    SET_HI(count, (uint8_t)(HI_BYTE(count)) + (uint8_t)(mem_rd8(data_seg, (uint16_t)(src_off + 0x4U))));
    mem_wr16(data_seg, src_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, src_off)) ^ (uint16_t)(acc)));
    dst_off = (uint16_t)(0U);
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + (uint8_t)(0x2EU));
    dst_off = (uint16_t)(mem_rd16(data_seg, 0xDA2U));
    data_seg = mem_rd16(data_seg, (uint16_t)(0xDA2U + 2U));
    acc = hc_page_call_sub_action_apply(mem_rd16(0xB0FEU, 0xDD2U), mem_rd16(0xB0FEU, 0xDD4U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDC2U));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDC2U + 2U));
    acc = hc_page_handle_operation(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), acc);
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDC2U));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDC2U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    acc = (uint16_t)(tmp_word);
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDB2U));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDB2U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + (uint16_t)(acc)));
    src_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDC2U));
    extra_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDC2U + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(3U));
L_02E2:
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDB2U));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDB2U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) >= (uint16_t)(0x75D8U)) goto L_0344;
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDCAU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDCAU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    state_val = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDCEU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDCEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_030D;
    acc = (uint16_t)(1U);
    goto L_030F;
L_030D:
    acc = (uint16_t)(0U);
L_030F:
    cur_val = (uint16_t)(acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_031F;
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDCEU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDCEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(2U));
L_031F:
    if ((uint16_t)(mode_arg) != (uint16_t)(4U)) goto L_0357;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFFFU));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = memcpy_bytes(entry_off, loop_idx, dst_off, idx_arg, acc);
    goto L_0357;
L_0344:
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDCAU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDCAU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    state_val = (uint16_t)(1U);
    cur_val = (uint16_t)(0U);
L_0357:
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDA2U));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDA2U + 2U));
    acc = hc_page_send_ipc_msg_setup(mem_rd16(0xB0FEU, 0xDD2U), mem_rd16(0xB0FEU, 0xDD4U));
    if ((uint16_t)(cur_val) == (uint16_t)(0U)) goto L_0385;
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xD9EU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xD9EU + 2U));
    acc = vrtx_qsignal(mem_rd16(data_seg, dst_off));
L_0385:
    if ((uint16_t)(state_val) == (uint16_t)(0U)) goto L_03B3;
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xD9AU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xD9AU + 2U));
    acc = vrtx_qwait(mem_rd16(data_seg, dst_off));
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDA2U));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDA2U + 2U));
    acc = hc_page_call_sub_action_apply(mem_rd16(0xB0FEU, 0xDD2U), mem_rd16(0xB0FEU, 0xDD4U));
L_03B3:
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDCAU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDCAU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_03C0;
    goto L_02E2;
L_03C0:
    goto L_046C;
L_03C3:
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDAEU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDAEU + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDC2U));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDC2U + 2U));
    src_off = (uint16_t)(mem_rd16(data_seg, dst_off));
    extra_seg = mem_rd16(data_seg, (uint16_t)(dst_off + 2U));
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDAEU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDAEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    mem_wr8(extra_seg, (uint16_t)(src_off + 0x1U), (uint8_t)(LO_BYTE(acc)));
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDC2U));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDC2U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    saved_val = (uint16_t)(acc);
    entry_seg = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xEU) + 2U));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x2U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDC2U));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDC2U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(4U));
    acc = (uint16_t)(0x13U);
    acc = (uint16_t)(0U);
    acc = menu_sk_dispatch_state(acc, acc, acc);
    src_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDD6U));
    extra_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDD6U + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1U))) & (uint16_t)(0xFF7FU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1U))) | (uint16_t)(0x80U)));
    (void)base;
    (void)entry_seg;
    (void)saved_val;
    return rom_far_call(0xB0FEU, 0x0293U);
L_0431:
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDC2U));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDC2U + 2U));
    src_off = (uint16_t)(mem_rd16(data_seg, dst_off));
    extra_seg = mem_rd16(data_seg, (uint16_t)(dst_off + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFFFU));
    mem_wr16(extra_seg, (uint16_t)(src_off + 0x2U), (uint16_t)((uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x2U))) & (uint16_t)(0xF000U)));
    mem_wr16(extra_seg, (uint16_t)(src_off + 0x2U), (uint16_t)((uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x2U))) | (uint16_t)(acc)));
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDC2U));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDC2U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
    (void)base;
    (void)entry_seg;
    (void)saved_val;
    return rom_far_call(0xB0FEU, 0x0293U);
L_045F:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    acc = hc_page_send_ipc_msg_reset(mem_rd16(data_seg, dst_off));
L_046C:
    (void)base;
    (void)entry_seg;
    (void)saved_val;
    return acc;
}

/**
 * @brief Hardcopy page buffer: Dispatch IPC/queue event via jump table (init)
 * @address B0FE:0472 (phys 0xB1452, 408 bytes)
 */
uint16_t hc_page_dispatch_ipc_event_init(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB0FEU;
    uint16_t extra_seg = 0xB0FEU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    (void)mode_arg;
    (void)flags_arg;

L_047A:
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDA2U));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDA2U + 2U));
    acc = hc_page_call_sub_action_apply(mem_rd16(0xB0FEU, 0xDD2U), mem_rd16(0xB0FEU, 0xDD4U));
    src_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDC2U));
    extra_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDC2U + 2U));
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDBEU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDBEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x2U)))) goto L_04B0;
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(extra_seg, src_off))) goto L_04B0;
    goto L_0549;
L_04B0:
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDCEU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDCEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    state_val = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDCAU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDCAU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_04CF;
    acc = (uint16_t)(1U);
    goto L_04D1;
L_04CF:
    acc = (uint16_t)(0U);
L_04D1:
    cur_val = (uint16_t)(acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_04E1;
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDCAU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDCAU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(2U));
L_04E1:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDBEU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDBEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    acc = hc_page_handle_operation(acc, hi_word, acc);
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDBEU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDBEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    acc = (uint16_t)(entry_off);
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDB2U));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDB2U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) - (uint16_t)(acc)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    SET_HI(acc, 0U);
    if ((uint16_t)(acc) > (uint16_t)(4U)) goto L_0587;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_0533;
        case 1U: goto L_053E;
        case 2U: goto L_053E;
        case 3U: goto L_0587;
        case 4U: goto L_0533;
        default: break;
    }
    acc = (uint16_t)((uint16_t)(acc) ^ (uint16_t)(mem_rd16(data_seg, dst_off)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x53EU));
    { uint16_t swap_tmp = (uint16_t)(mem_rd16(data_seg, dst_off)); mem_wr16(data_seg, dst_off, (uint16_t)(acc)); acc = (uint16_t)(swap_tmp); }
    acc = (uint16_t)((uint16_t)(acc) ^ (uint16_t)(mem_rd16(data_seg, dst_off)));
L_0533:
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDB6U));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDB6U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    goto L_0587;
L_053E:
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDB6U));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDB6U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    goto L_0587;
L_0549:
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDCEU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDCEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(1U));
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDD6U));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDD6U + 2U));
    src_off = (uint16_t)(mem_rd16(data_seg, dst_off));
    extra_seg = mem_rd16(data_seg, (uint16_t)(dst_off + 2U));
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDEAU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDEAU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(1U)) goto L_056A;
    acc = (uint16_t)(1U);
    goto L_056C;
L_056A:
    acc = (uint16_t)(0U);
L_056C:
    SET_LO(count, 7U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x80U));
    mem_wr16(extra_seg, (uint16_t)(src_off + 0x1U), (uint16_t)((uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x1U))) & (uint16_t)(0xFF7FU)));
    mem_wr16(extra_seg, (uint16_t)(src_off + 0x1U), (uint16_t)((uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x1U))) | (uint16_t)(acc)));
    state_val = (uint16_t)(1U);
    cur_val = (uint16_t)(0U);
L_0587:
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDA2U));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDA2U + 2U));
    acc = hc_page_send_ipc_msg_setup(mem_rd16(0xB0FEU, 0xDD2U), mem_rd16(0xB0FEU, 0xDD4U));
    if ((uint16_t)(cur_val) == (uint16_t)(0U)) goto L_05B5;
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xD9AU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xD9AU + 2U));
    acc = vrtx_qsignal(mem_rd16(data_seg, dst_off));
L_05B5:
    if ((uint16_t)(state_val) == (uint16_t)(0U)) goto L_05CA;
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xD9EU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xD9EU + 2U));
    acc = vrtx_qwait(mem_rd16(data_seg, dst_off));
L_05CA:
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDCEU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDCEU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_05D7;
    goto L_047A;
L_05D7:
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    if ((uint8_t)(mem_rd8(extra_seg, src_off)) != (uint8_t)(4U)) goto L_05EA;
    acc = (uint16_t)(loop_idx);
    hi_word = (uint16_t)(tmp_word);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    goto L_05EE;
L_05EA:
    acc = (uint16_t)(0U);
    hi_word = (uint16_t)(acc);
L_05EE:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    acc = (uint16_t)(loop_idx);
    hi_word = (uint16_t)(tmp_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    (void)base;
    return acc;
}

/**
 * @brief Hardcopy page buffer: Send IPC/VRTX notification message (reset)
 * @address B0FE:060A (phys 0xB15EA, 734 bytes)
 */
uint16_t hc_page_send_ipc_msg_reset(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB0FEU;
    uint16_t extra_seg = 0xB0FEU;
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

    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDC2U));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDC2U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDA2U));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDA2U + 2U));
    acc = hc_page_call_sub_action_apply(mem_rd16(0xB0FEU, 0xDD2U), mem_rd16(0xB0FEU, 0xDD4U));
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDB2U));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDB2U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDBEU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDBEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    if ((int16_t)(mode_arg) < (int16_t)(0U)) goto L_068A;
L_065A:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x1U)));
    SET_HI(acc, 0U);
    if ((uint16_t)(acc) == (uint16_t)(mode_arg)) goto L_068A;
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = hc_page_handle_operation(dst_off, cur_val, acc);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = (uint16_t)(saved_val);
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDB2U));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDB2U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + (uint16_t)(acc)));
    goto L_065A;
L_068A:
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
L_0690:
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDC2U));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDC2U + 2U));
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)))) goto L_06A4;
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(data_seg, dst_off))) goto L_06F4;
L_06A4:
    if ((uint16_t)(mode_arg) == (uint16_t)(0U)) goto L_06B6;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x1U)));
    /* cwde  */
    if ((uint16_t)(acc) != (uint16_t)(mode_arg)) goto L_06F4;
L_06B6:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x8U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x8U) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(4U)) goto L_06DF;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x3U)));
    SET_LO(count, 4U);
    acc = (uint16_t)((uint16_t)(acc) >> ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFU));
    if ((uint16_t)(acc) < (uint16_t)(7U)) goto L_06DF;
    acc = (uint16_t)(loop_idx);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(2U));
    acc = hpgl_process_entry(acc);
L_06DF:
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = hc_page_handle_operation(loop_idx, tmp_word, acc);
    goto L_0690;
L_06F4:
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDB6U));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDB6U + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_0701;
    goto L_07BA;
L_0701:
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDBEU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDBEU + 2U));
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
    if ((uint16_t)(hi_word) == (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)))) goto L_0714;
    goto L_07BA;
L_0714:
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(data_seg, dst_off))) goto L_071B;
    goto L_07BA;
L_071B:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr8(data_seg, dst_off, (uint8_t)(1U));
    if ((int16_t)(mode_arg) >= (int16_t)(0U)) goto L_072B;
    acc = (uint16_t)(0U);
    goto L_072E;
L_072B:
    acc = (uint16_t)(mode_arg);
L_072E:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x1U), (uint8_t)(LO_BYTE(acc)));
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDD6U));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDD6U + 2U));
    src_off = (uint16_t)(mem_rd16(data_seg, dst_off));
    extra_seg = mem_rd16(data_seg, (uint16_t)(dst_off + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDEEU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDEEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x4U), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x6U), (uint16_t)(hi_word));
    acc = (uint16_t)(mem_rd16(0xB0FEU, 0xDF2U));
    hi_word = (uint16_t)(mem_rd16(0xB0FEU, 0xDF4U));
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDEEU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDEEU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = hc_page_handle_operation(state_val, cur_val, acc);
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDC2U));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDC2U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    acc = (uint16_t)(saved_val);
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDB2U));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDB2U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + (uint16_t)(acc)));
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
    if ((uint16_t)(hi_word) != (uint16_t)(tmp_word)) goto L_07CA;
    if ((uint16_t)(acc) != (uint16_t)(loop_idx)) goto L_07CA;
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDC2U));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDC2U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    goto L_07CA;
L_07BA:
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDC2U));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDC2U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
L_07CA:
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDD6U));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDD6U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    retry_cnt = (uint16_t)(acc);
    match_flag = (uint16_t)(hi_word);
    src_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDBEU));
    extra_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDBEU + 2U));
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDC2U));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDC2U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x2U)))) goto L_07F4;
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(extra_seg, src_off))) goto L_07F9;
L_07F4:
    acc = (uint16_t)(1U);
    goto L_07FB;
L_07F9:
    acc = (uint16_t)(0U);
L_07FB:
    SET_LO(count, 7U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x80U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x14U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x14U) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1U))) & (uint16_t)(0xFF7FU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x1U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1U))) | (uint16_t)(acc)));
L_080D:
    acc = (uint16_t)(loop_idx);
    hi_word = (uint16_t)(tmp_word);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    if ((uint16_t)(hi_word) != (uint16_t)(entry_off)) goto L_0823;
    if ((uint16_t)(acc) == (uint16_t)(entry_seg)) goto L_0884;
L_0823:
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    acc = hc_page_handle_operation(state_val, cur_val, acc);
    loop_idx = (uint16_t)(acc);
    tmp_word = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDC2U));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDC2U + 2U));
    acc = memcpy_bytes(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), state_val, cur_val, saved_val);
    acc = (uint16_t)((uint16_t)(uintptr_t)&saved_val);
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDC2U));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDC2U + 2U));
    acc = hc_page_handle_operation(mem_rd16(data_seg, dst_off), mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)), acc);
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDC2U));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDC2U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(hi_word));
    acc = (uint16_t)(saved_val);
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDB2U));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDB2U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + (uint16_t)(acc)));
    goto L_080D;
L_0884:
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDCEU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDCEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_08AF;
    src_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDC2U));
    extra_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDC2U + 2U));
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDBEU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDBEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    hi_word = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    if ((uint16_t)(hi_word) != (uint16_t)(mem_rd16(extra_seg, (uint16_t)(src_off + 0x2U)))) goto L_08AA;
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(extra_seg, src_off))) goto L_08AF;
L_08AA:
    acc = (uint16_t)(1U);
    goto L_08B1;
L_08AF:
    acc = (uint16_t)(0U);
L_08B1:
    work_word = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDA2U));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDA2U + 2U));
    acc = hc_page_send_ipc_msg_setup(mem_rd16(0xB0FEU, 0xDD2U), mem_rd16(0xB0FEU, 0xDD4U));
    if ((uint16_t)(work_word) == (uint16_t)(0U)) goto L_08E2;
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xD9EU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xD9EU + 2U));
    acc = vrtx_qsignal(mem_rd16(data_seg, dst_off));
L_08E2:
    (void)match_flag;
    (void)retry_cnt;
    return acc;
}

/**
 * @brief Hardcopy page buffer: Wait for and process VRTX queue message
 * @address B0FE:08E8 (phys 0xB18C8, 462 bytes)
 */
uint16_t hc_page_wait_queue_msg(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB0FEU;
    uint16_t extra_seg = 0xB0FEU;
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
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)));
    entry_seg = (uint16_t)(acc);
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U))) == (uint16_t)(0U)) goto L_0902;
    goto L_0A81;
L_0902:
    if ((uint16_t)(entry_seg) != (uint16_t)(0U)) goto L_091F;
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDEAU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDEAU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) != (uint16_t)(1U)) goto L_0919;
    acc = (uint16_t)(1U);
    goto L_091C;
L_0919:
    acc = (uint16_t)(2U);
L_091C:
    entry_seg = (uint16_t)(acc);
L_091F:
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDF6U));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDF6U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    entry_off = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDDEU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDDEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    loop_idx = (uint16_t)(acc);
    if ((uint16_t)(entry_seg) == (uint16_t)(1U)) goto L_093C;
    goto L_09E9;
L_093C:
    src_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDD6U));
    extra_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDD6U + 2U));
    dst_off = (uint16_t)(mem_rd16(extra_seg, src_off));
    data_seg = mem_rd16(extra_seg, (uint16_t)(src_off + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    saved_val = (uint16_t)(acc);
    if (((mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x1FU))) & (0x60U)) != 0U) goto L_0973;
    acc = common_rom_f5d8_00ca_fn();
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0973;
    acc = (uint16_t)(saved_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFU));
    if ((uint16_t)(acc) == (uint16_t)(5U)) goto L_0973;
    acc = (uint16_t)(0xFFFFU);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x11FU);
    goto L_0AA7;
L_0973:
    tmp_word = (uint16_t)(4U);
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDAEU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDAEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x7FU));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDAAU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDAAU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDBAU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDBAU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    state_val = (uint16_t)(acc);
    acc = (uint16_t)(saved_val);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0x7FFFU));
    cur_val = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDFAU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDFAU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(cur_val)) goto L_09C3;
L_09A9:
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDEAU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDEAU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((uint16_t)(acc) == (uint16_t)(1U)) goto L_09C3;
    acc = (uint16_t)(0x50U);
    acc = vrtx_delay_ms(acc);
    goto L_09A9;
L_09C3:
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDFAU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDFAU + 2U));
    acc = (uint16_t)(cur_val);
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x1CU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDDEU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDDEU + 2U));
    acc = ipc_send_msg(mem_rd16(data_seg, dst_off), acc, stack_seg, acc, acc, acc, acc, acc, acc);
    goto L_0AAD;
L_09E9:
    src_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDAEU));
    extra_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDAEU + 2U));
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDAAU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDAAU + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    tmp_word = (uint16_t)(5U);
    if ((uint16_t)(entry_seg) != (uint16_t)(3U)) goto L_0A2B;
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDBAU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDBAU + 2U));
    if ((int16_t)(mem_rd16(data_seg, dst_off)) >= (int16_t)(0U)) goto L_0A1C;
    acc = (uint16_t)(0xFFFFU);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x23BU);
    goto L_0AA7;
L_0A1C:
    acc = (uint16_t)(0xFFFFU);
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDBAU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDBAU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    state_val = (uint16_t)(acc);
    goto L_0A48;
L_0A2B:
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDBAU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDBAU + 2U));
    if ((int16_t)(mem_rd16(data_seg, dst_off)) <= (int16_t)(0U)) goto L_0AB0;
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDAEU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDAEU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    state_val = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDBAU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDBAU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
L_0A48:
    acc = (uint16_t)(1U);
    acc = (uint16_t)(0x1CU);
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDDEU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDDEU + 2U));
    acc = ipc_send_msg(mem_rd16(data_seg, dst_off), acc, stack_seg, acc, acc);
    dst_off = (uint16_t)(mem_rd16(0xB0FEU, 0xDFEU));
    data_seg = mem_rd16(0xB0FEU, (uint16_t)(0xDFEU + 2U));
    acc = vrtx_qwait(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)(0xFFFFU);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x22DU);
    goto L_0AA7;
L_0A81:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_seg);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(0U);
    acc = menu_sk_dispatch_state_init(acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)), acc);
    if ((int16_t)(acc) >= (int16_t)(0U)) goto L_0AB0;
    acc = (uint16_t)(0xFFFFU);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xD8U);
L_0AA7:
    acc = report_instrument_error(acc, acc, acc, acc, acc, acc, acc, acc, acc, acc, acc, acc, acc);
L_0AAD:
L_0AB0:
    (void)state_val;
    (void)tmp_word;
    (void)loop_idx;
    return acc;
}

/**
 * @brief Hardcopy page buffer: Execute subsystem operation (init)
 * @address B0FE:0AB6 (phys 0xB1A96, 163 bytes)
 */
uint16_t hc_page_handle_operation_init(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB0FEU;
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
    acc = (uint16_t)(4U);
    acc = (uint16_t)(0x1AU);
    acc = trampoline_b1_aae8_0009(acc, acc, mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)), acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(0U);
    acc = menu_sk_dispatch_state(acc, state_val, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&tmp_word);
    acc = (uint16_t)(0x11U);
    acc = (uint16_t)(0U);
    acc = menu_sk_dispatch_state(acc, acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = (uint16_t)(0x12U);
    acc = (uint16_t)(0U);
    acc = menu_sk_dispatch_state(acc, acc, acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)));
    cur_val = (uint16_t)((uint16_t)(cur_val) + (uint16_t)(acc));
    acc = (uint16_t)(cur_val);
    if ((int16_t)(acc) >= (int16_t)(tmp_word)) goto L_0B2A;
    acc = (uint16_t)(tmp_word);
    goto L_0B35;
L_0B2A:
    acc = (uint16_t)(cur_val);
    if ((int16_t)(acc) <= (int16_t)(loop_idx)) goto L_0B38;
    acc = (uint16_t)(loop_idx);
L_0B35:
    cur_val = (uint16_t)(acc);
L_0B38:
    fpu_wait();
    fpu_push((double)(int16_t)(cur_val));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x10U), fpu_pop());
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)(0U);
    acc = menu_sk_dispatch_state_init(acc, state_val, acc);
    return acc;
}

/**
 * @brief Hardcopy page buffer: Execute subsystem operation (reset)
 * @address B0FE:0B59 (phys 0xB1B39, 91 bytes)
 */
uint16_t hc_page_handle_operation_reset(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB0FEU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)flags_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(9U));
    src_off = (uint16_t)(acc);
    if ((int16_t)(src_off) < (int16_t)(9U)) goto L_0B73;
    if ((int16_t)(src_off) <= (int16_t)(0x10U)) goto L_0B81;
L_0B73:
    acc = (uint16_t)(0xFFFFU);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xD7U);
    goto L_0BA7;
L_0B81:
    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x10U));
    acc = (uint16_t)(0U);
    acc = menu_sk_dispatch_state_init(acc, src_off, acc);
    if ((int16_t)(acc) >= (int16_t)(0U)) goto L_0BB0;
    acc = (uint16_t)(0xFFFFU);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0x13CAU);
L_0BA7:
    acc = report_instrument_error(acc, acc, acc, acc, acc);
L_0BB0:
    frame_bp = (uint16_t)(acc);
    dst_off = (uint16_t)(acc);
    src_off = (uint16_t)(acc);
    return acc;
}

/**
 * @brief Hardcopy page buffer: Execute extended subsystem routine
 * @address B0FE:0BB4 (phys 0xB1B94, 297 bytes)
 */
uint16_t hc_page_exec_routine(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB0FEU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;
    uint16_t entry_seg = 0U;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x6U)));
    entry_seg = (uint16_t)(acc);
    acc = vrtx_lock();
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(4U);
    acc = (uint16_t)(0U);
    acc = menu_sk_dispatch_state(acc, acc, acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&mode_arg);
    acc = (uint16_t)(4U);
    acc = (uint16_t)(0U);
    acc = menu_sk_dispatch_state_init(acc, acc, acc);
    acc = (uint16_t)(entry_seg);
    if ((uint16_t)(acc) == (uint16_t)(6U)) goto L_0C6B;
    if ((uint16_t)(acc) == (uint16_t)(9U)) goto L_0C0B;
    acc = (uint16_t)(flags_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(8U));
    goto L_0CAF;
L_0C0B:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    entry_off = (uint16_t)(acc);
    if ((int16_t)(entry_off) < (int16_t)(0U)) goto L_0C20;
    if ((int16_t)(entry_off) <= (int16_t)(3U)) goto L_0C38;
L_0C20:
    acc = (uint16_t)(0xFFFFU);
    acc = (uint16_t)(0U);
    acc = (uint16_t)(0xD7U);
    acc = report_instrument_error(acc, acc, acc, acc, acc);
    goto L_0CBE;
L_0C38:
    if ((uint16_t)(mode_arg) != (uint16_t)(6U)) goto L_0C43;
    acc = (uint16_t)(1U);
    goto L_0C45;
L_0C43:
    acc = (uint16_t)(0U);
L_0C45:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    count = (uint16_t)(acc);
    src_off = (uint16_t)(entry_off);
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(count));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    acc = (uint16_t)(mem_rd16(0xB0FEU, (uint16_t)(src_off + 0xE0AU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xCU), (uint16_t)(acc));
    acc = hc_page_handle_operation_reset(dst_off, idx_arg);
    goto L_0CBE;
L_0C6B:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    acc = (uint16_t)(0U);
    acc = menu_sk_dispatch_state(acc, entry_seg, acc);
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xCU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xCU) + 2U));
    dst_off = (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_off + 0x8U)));
    tmp_word = (uint16_t)(dst_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xB0FEU, (uint16_t)(dst_off + 0xE02U)));
    loop_idx = (uint16_t)(acc);
    if ((uint16_t)(tmp_word) == (uint16_t)(0U)) goto L_0C9D;
    if ((uint16_t)(tmp_word) != (uint16_t)(3U)) goto L_0CA5;
L_0C9D:
    acc = (uint16_t)(loop_idx);
    state_val = (uint16_t)((uint16_t)(state_val) | (uint16_t)(acc));
    goto L_0CAB;
L_0CA5:
    acc = (uint16_t)(loop_idx);
    state_val = (uint16_t)((uint16_t)(state_val) & (uint16_t)(acc));
L_0CAB:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
L_0CAF:
    acc = (uint16_t)(0U);
    acc = menu_sk_dispatch_state_init(acc, entry_seg, acc);
L_0CBE:
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    acc = (uint16_t)(4U);
    acc = (uint16_t)(0U);
    acc = menu_sk_dispatch_state_init(acc, acc, acc);
    acc = vrtx_unlock(idx_arg);
    return acc;
}

/**
 * @brief Hardcopy page buffer: Invoke subsystem helper action (config)
 * @address B0FE:0CDD (phys 0xB1CBD, 27 bytes)
 */
uint16_t hc_page_call_sub_action_config(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(2U);
    acc = hc_page_exec_routine(acc, mode_arg, flags_arg);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Hardcopy page buffer: Invoke subsystem helper action (open)
 * @address B0FE:0CF8 (phys 0xB1CD8, 27 bytes)
 */
uint16_t hc_page_call_sub_action_open(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(3U);
    acc = hc_page_exec_routine(acc, mode_arg, flags_arg);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Hardcopy page buffer: Invoke subsystem helper action (close)
 * @address B0FE:0D13 (phys 0xB1CF3, 27 bytes)
 */
uint16_t hc_page_call_sub_action_close(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(6U);
    acc = hc_page_exec_routine(acc, mode_arg, flags_arg);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Hardcopy page buffer: Invoke subsystem helper action (start)
 * @address B0FE:0D2E (phys 0xB1D0E, 26 bytes)
 */
uint16_t hc_page_call_sub_action_start(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(0U);
    acc = hc_page_exec_routine(acc, mode_arg, flags_arg);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Hardcopy page buffer: Invoke subsystem helper action (stop)
 * @address B0FE:0D48 (phys 0xB1D28, 27 bytes)
 */
uint16_t hc_page_call_sub_action_stop(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(1U);
    acc = hc_page_exec_routine(acc, mode_arg, flags_arg);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Hardcopy page buffer: Invoke subsystem helper action (update)
 * @address B0FE:0D63 (phys 0xB1D43, 27 bytes)
 */
uint16_t hc_page_call_sub_action_update(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(5U);
    acc = hc_page_exec_routine(acc, mode_arg, flags_arg);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Hardcopy page buffer: Invoke subsystem helper action (refresh)
 * @address B0FE:0D7E (phys 0xB1D5E, 27 bytes)
 */
uint16_t hc_page_call_sub_action_refresh(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(4U);
    acc = hc_page_exec_routine(acc, mode_arg, flags_arg);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    (void)dst_off;
    (void)frame_bp;
    return acc;
}

/**
 * @brief Hardcopy page buffer: Invoke subsystem helper action (apply)
 * @address B0FE:0E50 (phys 0xB1E30, 34 bytes)
 */
uint16_t hc_page_call_sub_action_apply(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t data_seg = 0xB0FEU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;

    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    /* lock inc word ptr [si] */
    if (acc == 0U) goto L_0E6C;
    acc = (uint16_t)(1U);
    acc = vrtx_qaccept_or_pend(flags_arg, acc);
L_0E6C:
    (void)src_off;
    (void)data_seg;
    return acc;
}

/**
 * @brief Hardcopy page buffer: Send IPC/VRTX notification message (setup)
 * @address B0FE:0E72 (phys 0xB1E52, 39 bytes)
 */
uint16_t hc_page_send_ipc_msg_setup(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB0FEU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t stack_sp = 0U;
    (void)mode_arg;

    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    (void)int_disable();
    /* lock dec word ptr [si] */
    if (acc != 0U) goto L_0E8B;
    mem_wr16(data_seg, src_off, (uint16_t)(0xFFFFU));
    int_enable();
L_0E85:
    stack_sp = (uint16_t)(frame_bp);
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)dst_off;
    (void)stack_sp;
    return acc;
L_0E8B:
    int_enable();
    acc = vrtx_qsignal(flags_arg);
    goto L_0E85;
    (void)dst_off;
    (void)stack_sp;
    return acc;
}

/**
 * @brief Hardcopy page buffer: Update compact parameter/status word
 * @address B0FE:0E99 (phys 0xB1E79, 35 bytes)
 */
uint16_t hc_page_set_param_word(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t dst_off = 0U;
    uint16_t extra_seg = 0xB0FEU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    base = (uint16_t)(dst_off);
    acc = (uint16_t)(0U);
    count = (uint16_t)(mem_rd16(extra_seg, dst_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(count));
    dst_off = (uint16_t)((uint16_t)(dst_off) + 1U);
    dst_off = mem_scan8(extra_seg, dst_off, LO_BYTE(acc), count);
    if ((uint16_t)(dst_off) == (uint16_t)(0U)) goto L_0EB3;
    acc = (uint16_t)(count);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
L_0EB3:
    mem_wr16(extra_seg, base, (uint16_t)(acc));
    return acc;
}

/**
 * @brief Hardcopy page buffer: Process subsystem entry/record
 * @address B0FE:0EBC (phys 0xB1E9C, 41 bytes)
 */
uint16_t hc_page_process_entry(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB0FEU;
    uint16_t extra_seg = 0xB0FEU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;
    (void)flags_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    count = (uint16_t)(mem_rd16(extra_seg, dst_off));
    if (count == 0U) goto L_0EDA;
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(2U));
L_0ED0:
    SET_LO(acc, mem_rd8(extra_seg, dst_off));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) << ((1U) & 0x1FU));
    /* xlatb  */
    mem_fill8(extra_seg, dst_off, LO_BYTE(acc), 1U);
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_0ED0;
L_0EDA:
    acc = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    hi_word = (uint16_t)(data_seg);
    (void)base;
    (void)hi_word;
    return acc;
}

/**
 * @brief Hardcopy page buffer: Process subsystem entry/record (init)
 * @address B0FE:0EE5 (phys 0xB1EC5, 79 bytes)
 */
uint16_t hc_page_process_entry_init(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB0FEU;
    uint16_t extra_seg = 0xB0FEU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;
    (void)flags_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    count = (uint16_t)(mem_rd16(extra_seg, dst_off));
    if (count == 0U) goto L_0F29;
    mem_wr16(extra_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(extra_seg, dst_off)) << ((1U) & 0x1FU)));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(2U));
    src_off = (uint16_t)(dst_off);
    acc = (uint16_t)(extra_seg);
    data_seg = (uint16_t)(acc);
    hi_word = (uint16_t)(count);
    hi_word = (uint16_t)((uint16_t)(hi_word) - 1U);
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(hi_word));
    hi_word = (uint16_t)((uint16_t)(hi_word) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(hi_word));
    acc = (uint16_t)(0U);
L_0F0C:
    SET_LO(acc, mem_rd8(data_seg, src_off)); src_off = (uint16_t)(src_off + 1U);
    mem_fill16(extra_seg, dst_off, acc, 1U);
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_0F0C;
    dst_off = (uint16_t)(dst_off);
    count = (uint16_t)(count);
    base = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
L_0F16:
    SET_LO(acc, mem_rd8(extra_seg, dst_off));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) << ((1U) & 0x1FU));
    SET_HI(acc, LO_BYTE(acc));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) + 1U);
    /* xlatb  */
    mem_fill8(extra_seg, dst_off, LO_BYTE(acc), 1U);
    SET_LO(acc, HI_BYTE(acc));
    /* xlatb  */
    mem_fill8(extra_seg, dst_off, LO_BYTE(acc), 1U);
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_0F16;
L_0F29:
    acc = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    hi_word = (uint16_t)(data_seg);
    (void)base;
    return acc;
}

/**
 * @brief Hardcopy page buffer: Execute subsystem operation (setup)
 * @address B0FE:0F34 (phys 0xB1F14, 90 bytes)
 */
uint16_t hc_page_handle_operation_setup(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB0FEU;
    uint16_t extra_seg = 0xB0FEU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;
    (void)flags_arg;

    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    count = (uint16_t)(mem_rd16(data_seg, src_off));
    if (count == 0U) goto L_0F81;
    hi_word = (uint16_t)(count);
    base = (uint16_t)(count);
    count = (uint16_t)(idx_arg);
    count = (uint16_t)((uint16_t)(count) + 1U);
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(2U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(2U));
    SET_HI(acc, 1U);
    goto L_0F5F;
L_0F57:
    SET_LO(acc, HI_BYTE(acc));
    mem_fill8(extra_seg, dst_off, LO_BYTE(acc), 1U);
    hi_word = (uint16_t)((uint16_t)(hi_word) - 1U);
    if ((int16_t)(hi_word) <= (int16_t)(0U)) goto L_0F70;
    SET_HI(acc, 1U);
L_0F5F:
    SET_LO(acc, mem_rd8(data_seg, src_off)); src_off = (uint16_t)(src_off + 1U);
    SET_LO(acc, rotr8((uint8_t)(LO_BYTE(acc)), (uint8_t)(LO_BYTE(count))));
    SET_HI(acc, rotl8((uint8_t)(HI_BYTE(acc)), (uint8_t)(1U)));
    if (0) goto L_0F57;
    hi_word = (uint16_t)((uint16_t)(hi_word) - 1U);
    if ((int16_t)(hi_word) > (int16_t)(0U)) goto L_0F5F;
L_0F69:
    SET_HI(acc, rotl8((uint8_t)(HI_BYTE(acc)), (uint8_t)(1U)));
    if (1) goto L_0F69;
    SET_LO(acc, HI_BYTE(acc));
    mem_fill8(extra_seg, dst_off, LO_BYTE(acc), 1U);
L_0F70:
    dst_off = (uint16_t)((uint16_t)(dst_off) - 1U);
    SET_LO(acc, 0U);
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(7U));
    base = (uint16_t)((uint16_t)(base) >> ((3U) & 0x1FU));
    count = (uint16_t)(base);
    dst_off = mem_scan8(extra_seg, dst_off, LO_BYTE(acc), count);
    if ((uint16_t)(base) == (uint16_t)(0U)) goto L_0F81;
    count = (uint16_t)((uint16_t)(count) + 1U);
L_0F81:
    acc = (uint16_t)(count);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    return acc;
}

/**
 * @brief Hardcopy page buffer: Execute subsystem operation (config)
 * @address B0FE:0F8E (phys 0xB1F6E, 115 bytes)
 */
uint16_t hc_page_handle_operation_config(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB0FEU;
    uint16_t extra_seg = 0xB0FEU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;
    (void)flags_arg;

    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    count = (uint16_t)(mem_rd16(data_seg, src_off));
    if (count == 0U) goto L_0FF4;
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(2U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(2U));
    base = (uint16_t)(dst_off);
    acc = (uint16_t)(0x100U);
    hi_word = (uint16_t)(0x500U);
    if ((uint16_t)(idx_arg) != (uint16_t)(0U)) goto L_0FD7;
    goto L_0FBE;
L_0FB5:
    SET_LO(acc, HI_BYTE(acc));
    mem_fill8(extra_seg, dst_off, LO_BYTE(acc), 1U);
    count = (uint16_t)((uint16_t)(count) - 1U);
    if (count == 0U) goto L_0FE7;
    acc = (uint16_t)(0x100U);
L_0FBE:
    SET_LO(acc, mem_rd8(data_seg, src_off)); src_off = (uint16_t)(src_off + 1U);
    SET_HI(acc, rotl8((uint8_t)(HI_BYTE(acc)), (uint8_t)(1U)));
    SET_HI(acc, rotl8((uint8_t)(HI_BYTE(acc)), (uint8_t)(1U)));
    if ((uint8_t)(HI_BYTE(hi_word)) < (uint8_t)(LO_BYTE(acc))) goto L_0FB5;
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_0FBE;
    goto L_0FE0;
L_0FCE:
    SET_LO(acc, HI_BYTE(acc));
    mem_fill8(extra_seg, dst_off, LO_BYTE(acc), 1U);
    count = (uint16_t)((uint16_t)(count) - 1U);
    if (count == 0U) goto L_0FE7;
    acc = (uint16_t)(0x100U);
L_0FD7:
    SET_LO(acc, mem_rd8(data_seg, src_off)); src_off = (uint16_t)(src_off + 1U);
    SET_HI(acc, rotl8((uint8_t)(HI_BYTE(acc)), (uint8_t)(1U)));
    if ((uint8_t)(LO_BYTE(hi_word)) < (uint8_t)(LO_BYTE(acc))) goto L_0FCE;
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_0FD7;
L_0FE0:
    SET_HI(acc, (uint8_t)(HI_BYTE(acc)) << ((1U) & 0x1FU));
    if (1) goto L_0FE0;
    SET_LO(acc, HI_BYTE(acc));
    mem_fill8(extra_seg, dst_off, LO_BYTE(acc), 1U);
L_0FE7:
    acc = (uint16_t)(0U);
    count = (uint16_t)(dst_off);
    count = (uint16_t)((uint16_t)(count) - (uint16_t)(base));
    dst_off = (uint16_t)((uint16_t)(dst_off) - 1U);
    dst_off = mem_scan8(extra_seg, dst_off, LO_BYTE(acc), count);
    if ((uint16_t)(dst_off) == (uint16_t)(0U)) goto L_0FF4;
    count = (uint16_t)((uint16_t)(count) + 1U);
L_0FF4:
    acc = (uint16_t)(count);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    return acc;
}

/**
 * @brief Hardcopy page buffer: Dispatch operation via switch jump table
 * @address B0FE:1001 (phys 0xB1FE1, 97 bytes)
 */
uint16_t hc_page_dispatch_state(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB0FEU;
    uint16_t extra_seg = 0xB0FEU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;
    (void)flags_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(extra_seg, src_off));
    count = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(acc));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(count));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(acc));
    if ((uint16_t)(acc) <= (uint16_t)(mem_rd16(data_seg, dst_off))) goto L_101D;
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
L_101D:
    if (count == 0U) goto L_105C;
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(2U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(4U));
    base = (uint16_t)(idx_arg);
    base = (uint16_t)((uint16_t)(base) - 1U);
    hi_word = (uint16_t)(base);
    hi_word = (uint16_t)((uint16_t)(hi_word) >> ((2U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) - (uint16_t)(hi_word));
    base = (uint16_t)((uint16_t)(base) & (uint16_t)(3U));
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    acc = (uint16_t)(mem_rd16(0xB0FEU, (uint16_t)(base + 0x1072U)));
    goto L_1042;
L_103E:
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(6U));
L_1042:
    SET_LO(base, mem_rd8(extra_seg, src_off));
    base = (uint16_t)((uint16_t)(base) & (uint16_t)(7U));
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    return indirect_call_near(0xB0FEU, mem_rd16(0xB0FEU, (uint16_t)(base + 0x1062U)));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x3U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x3U))) | (uint8_t)(LO_BYTE(acc))));
    mem_wr8(data_seg, dst_off, (uint8_t)((uint8_t)(mem_rd8(data_seg, dst_off)) | (uint8_t)(HI_BYTE(acc))));
    mem_wr8(data_seg, (uint16_t)(dst_off + 0x3U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0x3U))) | (uint8_t)(HI_BYTE(acc))));
    mem_wr8(data_seg, dst_off, (uint8_t)((uint8_t)(mem_rd8(data_seg, dst_off)) | (uint8_t)(LO_BYTE(acc))));
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_103E;
L_105C:
    return acc;
}

/**
 * @brief Hardcopy page buffer: Dispatch operation via switch jump table (init)
 * @address B0FE:107A (phys 0xB205A, 85 bytes)
 */
uint16_t hc_page_dispatch_state_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB0FEU;
    uint16_t extra_seg = 0xB0FEU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;
    (void)flags_arg;

    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    count = (uint16_t)(mem_rd16(extra_seg, dst_off));
    if (count == 0U) goto L_10C9;
    acc = (uint16_t)(count);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(acc));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(count));
    if ((uint16_t)(acc) <= (uint16_t)(mem_rd16(data_seg, src_off))) goto L_1096;
    mem_wr16(data_seg, src_off, (uint16_t)(acc));
L_1096:
    SET_LO(acc, LO_BYTE(idx_arg));
    base = (uint16_t)(0U);
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(2U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(2U));
    goto L_10A8;
L_10A4:
    dst_off = (uint16_t)((uint16_t)(dst_off) + 1U);
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(3U));
L_10A8:
    SET_LO(base, (uint8_t)(LO_BYTE(base)) + (uint8_t)(mem_rd8(extra_seg, dst_off)));
    SET_LO(base, (uint8_t)(LO_BYTE(base)) & (uint8_t)(0xFU));
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    return indirect_call_near(0xB0FEU, mem_rd16(0xB0FEU, (uint16_t)(base + 0x10CFU)));
    mem_wr8(data_seg, (uint16_t)(src_off + 0x1U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(src_off + 0x1U))) | (uint8_t)(LO_BYTE(acc))));
    base = (uint16_t)(0U);
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_10A4;
    goto L_10C9;
    base = (uint16_t)(8U);
    mem_wr8(data_seg, src_off, (uint8_t)((uint8_t)(mem_rd8(data_seg, src_off)) | (uint8_t)(LO_BYTE(acc))));
    mem_wr8(data_seg, (uint16_t)(src_off + 0x2U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(src_off + 0x2U))) | (uint8_t)(LO_BYTE(acc))));
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_10A4;
L_10C9:
    return acc;
}

/**
 * @brief Hardcopy page buffer: Dispatch operation via switch jump table (reset)
 * @address B0FE:10EF (phys 0xB20CF, 95 bytes)
 */
uint16_t hc_page_dispatch_state_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB0FEU;
    uint16_t extra_seg = 0xB0FEU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;
    (void)flags_arg;

    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    count = (uint16_t)(mem_rd16(extra_seg, dst_off));
    if (count == 0U) goto L_1148;
    acc = (uint16_t)(count);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(acc));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(count));
    if ((uint16_t)(acc) <= (uint16_t)(mem_rd16(data_seg, src_off))) goto L_110B;
    mem_wr16(data_seg, src_off, (uint16_t)(acc));
L_110B:
    SET_LO(acc, LO_BYTE(idx_arg));
    base = (uint16_t)(0U);
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(2U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(2U));
    goto L_111D;
L_1119:
    dst_off = (uint16_t)((uint16_t)(dst_off) + 1U);
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(3U));
L_111D:
    SET_LO(base, (uint8_t)(LO_BYTE(base)) + (uint8_t)(mem_rd8(extra_seg, dst_off)));
    SET_LO(base, (uint8_t)(LO_BYTE(base)) & (uint8_t)(0xFU));
    base = (uint16_t)((uint16_t)(base) << ((1U) & 0x1FU));
    return indirect_call_near(0xB0FEU, mem_rd16(0xB0FEU, (uint16_t)(base + 0x114EU)));
    mem_wr8(data_seg, (uint16_t)(src_off + 0x2U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(src_off + 0x2U))) | (uint8_t)(LO_BYTE(acc))));
    base = (uint16_t)(0U);
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_1119;
    goto L_1148;
    base = (uint16_t)(8U);
    mem_wr8(data_seg, (uint16_t)(src_off + 0x1U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(src_off + 0x1U))) | (uint8_t)(LO_BYTE(acc))));
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_1119;
    goto L_1148;
    base = (uint16_t)(0U);
    mem_wr8(data_seg, src_off, (uint8_t)((uint8_t)(mem_rd8(data_seg, src_off)) | (uint8_t)(LO_BYTE(acc))));
    mem_wr8(data_seg, (uint16_t)(src_off + 0x2U), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(src_off + 0x2U))) | (uint8_t)(LO_BYTE(acc))));
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_1119;
L_1148:
    return acc;
}

/**
 * @brief Hardcopy page buffer: Process subsystem entry/record (reset)
 * @address B0FE:116E (phys 0xB214E, 51 bytes)
 */
uint16_t hc_page_process_entry_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB0FEU;
    uint16_t extra_seg = 0xB0FEU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;
    (void)flags_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    base = (uint16_t)(mem_rd16(data_seg, src_off));
    if ((uint16_t)(base) <= (uint16_t)(mem_rd16(extra_seg, dst_off))) goto L_1183;
    mem_wr16(extra_seg, dst_off, (uint16_t)(base));
L_1183:
    src_off = (uint16_t)((uint16_t)(src_off) + (uint16_t)(2U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(2U));
    SET_LO(acc, LO_BYTE(idx_arg));
L_118C:
    if ((uint16_t)(base) == (uint16_t)(0U)) goto L_119B;
    base = (uint16_t)((uint16_t)(base) - 1U);
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off))) == (uint8_t)(0U)) goto L_118C;
    mem_wr8(extra_seg, (uint16_t)(base + dst_off), (uint8_t)((uint8_t)(mem_rd8(extra_seg, (uint16_t)(base + dst_off))) | (uint8_t)(LO_BYTE(acc))));
    goto L_118C;
L_119B:
    return acc;
}

/**
 * @brief Hardcopy page buffer: Execute subsystem operation (open)
 * @address B0FE:11A1 (phys 0xB2181, 86 bytes)
 */
uint16_t hc_page_handle_operation_open(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB0FEU;
    uint16_t extra_seg = 0xB0FEU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;
    (void)flags_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(2U));
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = mem_rd16(data_seg, src_off); src_off = (uint16_t)(src_off + 2U);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFFFU));
    base = (uint16_t)(acc);
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(src_off));
    if ((uint16_t)(base) <= (uint16_t)(src_off)) goto L_11E3;
    count = (uint16_t)(0U);
L_11BE:
    SET_LO(acc, mem_rd8(data_seg, src_off)); src_off = (uint16_t)(src_off + 1U);
    SET_HI(acc, LO_BYTE(acc));
    SET_LO(acc, (uint8_t)(LO_BYTE(acc)) & (uint8_t)(7U));
    SET_HI(acc, (uint8_t)(HI_BYTE(acc)) >> ((3U) & 0x1FU));
    SET_LO(count, HI_BYTE(acc));
    SET_HI(acc, (uint8_t)(HI_BYTE(acc)) & (uint8_t)(7U));
    SET_LO(count, (uint8_t)(LO_BYTE(count)) >> ((3U) & 0x1FU));
    if ((uint8_t)(LO_BYTE(count)) != (uint8_t)(0U)) goto L_11DD;
    SET_LO(count, mem_rd8(data_seg, src_off));
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    if ((uint8_t)(LO_BYTE(count)) >= (uint8_t)(4U)) goto L_11DD;
    SET_HI(count, mem_rd8(data_seg, src_off));
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    { uint16_t swap_tmp = (uint16_t)(HI_BYTE(count)); SET_HI(count, LO_BYTE(count)); SET_LO(count, swap_tmp); }
L_11DD:
    mem_fill16(extra_seg, dst_off, acc, count);
    if ((uint16_t)(base) > (uint16_t)(src_off)) goto L_11BE;
L_11E3:
    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(src_off);
    hi_word = (uint16_t)(data_seg);
    dst_off = (uint16_t)((uint16_t)(dst_off) - (uint16_t)(src_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) - (uint16_t)(2U));
    mem_wr16(data_seg, src_off, (uint16_t)(dst_off));
    (void)hi_word;
    return acc;
}

/**
 * @brief Hardcopy page buffer: Process subsystem entry/record (setup)
 * @address B0FE:1207 (phys 0xB21E7, 64 bytes)
 */
uint16_t hc_page_process_entry_setup(uint16_t mode_arg, uint16_t flags_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB0FEU;
    uint16_t extra_seg = 0xB0FEU;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;
    (void)flags_arg;

    src_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = mem_rd16(data_seg, src_off); src_off = (uint16_t)(src_off + 2U);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFFFU));
    count = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    mem_fill16(extra_seg, dst_off, acc, 1U);
    SET_LO(hi_word, 0xFU);
    base = (uint16_t)(0U);
L_1220:
    SET_LO(acc, mem_rd8(data_seg, src_off)); src_off = (uint16_t)(src_off + 1U);
    SET_HI(acc, LO_BYTE(acc));
    SET_LO(base, LO_BYTE(acc));
    SET_LO(base, (uint8_t)(LO_BYTE(base)) >> ((4U) & 0x1FU));
    SET_LO(acc, mem_rd8(0xB0FEU, (uint16_t)(base + 0x11F7U)));
    mem_fill8(extra_seg, dst_off, LO_BYTE(acc), 1U);
    SET_LO(base, HI_BYTE(acc));
    SET_LO(base, (uint8_t)(LO_BYTE(base)) & (uint8_t)(LO_BYTE(hi_word)));
    SET_LO(acc, mem_rd8(0xB0FEU, (uint16_t)(base + 0x11F7U)));
    mem_fill8(extra_seg, dst_off, LO_BYTE(acc), 1U);
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_1220;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    extra_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(dst_off);
    hi_word = (uint16_t)(extra_seg);
    return acc;
}

/**
 * @brief Hpgl vector plotter: Process subsystem entry/record
 * @address B223:0000 (phys 0xB2230, 62 bytes)
 */
uint16_t hpgl_process_entry(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB223U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    (void)mode_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1U)));
    SET_LO(count, 4U);
    acc = (uint16_t)((uint16_t)(acc) >> ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFU));
    if ((uint16_t)(acc) == (uint16_t)(8U)) goto L_0026;
    if ((uint16_t)(acc) != (uint16_t)(9U)) goto L_003A;
    acc = common_rom_eeb5_00be_fn(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    goto L_0037;
L_0026:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xAU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U))) == (uint16_t)(0U)) goto L_003A;
    acc = common_rom_f117_04c8_fn(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
L_0037:
L_003A:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    (void)src_off;
    return acc;
}

/**
 * @brief Emit HPGL select pen command
 * @address B223:003E (phys 0xB226E, 289 bytes)
 * @strings "SP%1d;", "LT%s;"
 */
uint16_t hpgl_select_pen_cmd(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB223U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;

    acc = (uint16_t)(mode_arg);
    hi_word = (uint16_t)(flags_arg);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    state_val = (uint16_t)((uint16_t)(state_val) + 1U);
    mem_wr8(data_seg, dst_off, (uint8_t)(0xAU));
    acc = (uint16_t)(val_arg);
    acc = (uint16_t)((int16_t)(acc) >> ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(7U));
    val_arg = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(3U));
    if ((uint16_t)(acc) > (uint16_t)(4U)) goto L_008D;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_0081;
        case 1U: goto L_008D;
        case 2U: goto L_008D;
        case 3U: goto L_0088;
        case 4U: goto L_0088;
        default: break;
    }
    mem_wr16(data_seg, (uint16_t)(base + src_off), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + src_off))) + (uint16_t)(0x8DU)));
    acc = (uint16_t)((uint16_t)(base + src_off));
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)(LO_BYTE(acc)));
    mem_wr8(data_seg, (uint16_t)(base + src_off), (uint8_t)(LO_BYTE(acc)));
L_0081:
    val_arg = (uint16_t)(5U);
    goto L_008D;
L_0088:
    val_arg = (uint16_t)(3U);
L_008D:
    dst_off = (uint16_t)(val_arg);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mem_rd16(0xB223U, 0x14E8U)));
    data_seg = (uint16_t)(mem_rd16(0xB223U, 0x14EAU));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    tmp_word = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0xB223U, 0x14ECU));
    data_seg = mem_rd16(0xB223U, (uint16_t)(0x14ECU + 2U));
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(data_seg, dst_off))) goto L_00C6;
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    acc = (uint16_t)(0x1719U);
    acc = common_sprintf_fmt(state_val, cur_val, acc, 0xB223U, acc);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
L_00C6:
    dst_off = (uint16_t)(mem_rd16(0xB223U, 0x14F0U));
    data_seg = mem_rd16(0xB223U, (uint16_t)(0x14F0U + 2U));
    acc = (uint16_t)(idx_arg);
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(data_seg, dst_off))) goto L_00FE;
    dst_off = (uint16_t)(idx_arg);
    src_off = (uint16_t)(mem_rd16(0xB223U, 0x14F0U));
    mem_wr16(data_seg, src_off, (uint16_t)(dst_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = common_sprintf_fmt(state_val, cur_val, mem_rd16(0xB223U, (uint16_t)(dst_off + 0x1522U)), mem_rd16(0xB223U, (uint16_t)(dst_off + 0x1524U)));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
L_00FE:
    dst_off = (uint16_t)(mem_rd16(0xB223U, 0x14F4U));
    data_seg = mem_rd16(0xB223U, (uint16_t)(0x14F4U + 2U));
    acc = (uint16_t)(cmd_arg);
    if ((uint16_t)(acc) == (uint16_t)(mem_rd16(data_seg, dst_off))) goto L_013B;
    dst_off = (uint16_t)(cmd_arg);
    src_off = (uint16_t)(mem_rd16(0xB223U, 0x14F4U));
    mem_wr16(data_seg, src_off, (uint16_t)(dst_off));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = (uint16_t)(0x1720U);
    acc = common_sprintf_fmt(state_val, cur_val, acc, 0xB223U, mem_rd16(0xB223U, (uint16_t)(dst_off + 0x1536U)), mem_rd16(0xB223U, (uint16_t)(dst_off + 0x1538U)));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
L_013B:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off - 0x1U))) != (uint8_t)(0xAU)) goto L_014C;
    acc = (uint16_t)(mode_arg);
    hi_word = (uint16_t)(flags_arg);
    goto L_0159;
L_014C:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_off - 0x1U), (uint8_t)(0xAU));
    acc = (uint16_t)(state_val);
    hi_word = (uint16_t)(cur_val);
L_0159:
    (void)tmp_word;
    return acc;
}

/**
 * @brief Hpgl vector plotter: Compute and format 80287 floating-point value
 * @address B223:015F (phys 0xB238F, 275 bytes)
 */
uint16_t hpgl_format_float_val(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg, uint16_t slot_arg)
{
    uint16_t acc = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB223U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    (void)idx_arg;
    (void)val_arg;
    (void)slot_arg;

    src_off = (uint16_t)(chan_arg);
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x22U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x22U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    SET_LO(count, 3U);
    acc = (uint16_t)((uint16_t)(acc) << ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(src_off));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x15AAU));
    hi_word = (uint16_t)(0xB223U);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x4U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x4U) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x1U)));
    /* cwde  */
    tmp_word = (uint16_t)(acc);
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    /* cwde  */
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x22U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x22U) + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    acc = (uint16_t)(cmd_arg);
    SET_LO(count, 4U);
    acc = (uint16_t)((int16_t)(acc) >> ((LO_BYTE(count)) & 0x1FU));
    dst_off = (uint16_t)(acc);
    acc = (uint16_t)(0x800U);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(dst_off));
    cmd_arg = (uint16_t)(acc);
    if ((int16_t)(tmp_word) < (int16_t)(0xDU)) goto L_0205;
    fpu_wait();
    fpu_push((double)(int16_t)(mem_rd16(0xB223U, 0x14FAU)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x16U), fpu_pop());
    fpu_wait();
    fpu_push((double)(int16_t)(mem_rd16(0xB223U, 0x14F8U)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0xEU), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp + 0x16U)));
    fpu_wait();
    fpu_set_top(fpu_top() / fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0xEU)));
    fpu_wait();
    fpu_set_top(fpu_top() + fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x16U)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp + 0x16U), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp + 0x16U)));
    acc = fpu_push_double();
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp + 0x16U)));
    acc = fpu_push_double(cmd_arg);
    dst_off = (uint16_t)(tmp_word);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = sprintf_len(mode_arg, flags_arg, mem_rd16(0xB223U, (uint16_t)(dst_off + 0x1556U)), mem_rd16(0xB223U, (uint16_t)(dst_off + 0x1558U)));
    goto L_026C;
L_0205:
    if ((int16_t)(tmp_word) < (int16_t)(0xBU)) goto L_0225;
    fpu_wait();
    fpu_push((double)(int16_t)(mem_rd16(0xB223U, 0x14FAU)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x16U), fpu_pop());
    fpu_wait();
    fpu_push((double)(int16_t)(mem_rd16(0xB223U, 0x14F8U)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0xEU), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    goto L_023D;
L_0225:
    fpu_wait();
    fpu_push((double)(int16_t)(mem_rd16(0xB223U, 0x14FAU)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x16U), fpu_pop());
    fpu_wait();
    fpu_push((double)(int16_t)(mem_rd16(0xB223U, 0x14F8U)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0xEU), fpu_pop());
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp + 0x16U)));
L_023D:
    fpu_wait();
    fpu_set_top(fpu_top() / fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0xEU)));
    fpu_wait();
    fpu_set_top(fpu_top() + fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x16U)));
    acc = fpu_push_double();
    dst_off = (uint16_t)(tmp_word);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    acc = sprintf_len(mode_arg, flags_arg, mem_rd16(0xB223U, (uint16_t)(dst_off + 0x1556U)), mem_rd16(0xB223U, (uint16_t)(dst_off + 0x1558U)), cmd_arg);
L_026C:
    (void)cur_val;
    (void)state_val;
    return acc;
}

/**
 * @brief Emit HPGL absolute pen-up command
 * @address B223:0272 (phys 0xB24A2, 833 bytes)
 * @strings "PA;PU;"
 */
uint16_t hpgl_pen_up_abs_cmd(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg, uint16_t slot_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB223U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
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

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x8U)));
    state_val = (uint16_t)(acc);
    if (((mem_rd16(data_seg, (uint16_t)(dst_off + 0x7U))) & (0xC0U)) != 0U) goto L_0295;
    acc = (uint16_t)(3U);
    goto L_0298;
L_0295:
    acc = (uint16_t)(7U);
L_0298:
    tmp_word = (uint16_t)(acc);
    fpu_wait();
    fpu_push((double)(int16_t)(mem_rd16(0xB223U, 0x14FCU)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0xEU), fpu_pop());
    acc = (uint16_t)(cmd_arg);
    hi_word = (uint16_t)(chan_arg);
    match_flag = (uint16_t)(acc);
    work_word = (uint16_t)(hi_word);
    if ((int16_t)(cur_val) <= (int16_t)(0U)) goto L_02C5;
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0xEU)));
    fpu_wait();
    fpu_wait(); /* fidiv word ptr [bp - 2] */
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0xEU), fpu_pop());
    goto L_02E0;
L_02C5:
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)(0U - (uint16_t)(acc));
    acc = fpu_load_i16(acc);
    fpu_wait();
    fpu_set_top(fpu_top() * fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0xEU)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0xEU), fpu_pop());
    cur_val = (uint16_t)(1U);
L_02E0:
    acc = (uint16_t)(0x1842U);
    acc = common_sprintf_fmt(mode_arg, flags_arg, acc, 0xB223U);
    field_off = (uint16_t)(acc);
    res_code = (uint16_t)(hi_word);
    if ((int16_t)(cur_val) <= (int16_t)(2U)) goto L_030E;
    dst_off = (uint16_t)(mem_rd16(0xB223U, 0x14FEU));
    data_seg = mem_rd16(0xB223U, (uint16_t)(0x14FEU + 2U));
    if ((uint16_t)(mem_rd16(data_seg, dst_off)) == (uint16_t)(0U)) goto L_030E;
    acc = (uint16_t)(1U);
    goto L_0310;
L_030E:
    acc = (uint16_t)(0U);
L_0310:
    retry_cnt = (uint16_t)(acc);
    fpu_wait();
    fpu_push((double)(int16_t)(mem_rd16(0xB223U, 0x1502U)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x1EU), fpu_top());
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x16U), fpu_top());
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x26U), fpu_pop());
    active_id = (uint16_t)(0U);
    acc = (uint16_t)(idx_arg);
    hi_word = (uint16_t)(val_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0x10U));
    next_idx = (uint16_t)(acc);
    byte_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0xEU), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xEU))) - 1U));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_0349;
    (void)state_val;
    (void)field_seg;
    (void)byte_val;
    (void)next_idx;
    (void)chk_word;
    (void)slot_val;
    return rom_far_call(0xB223U, 0x0597U);
L_0349:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x3EU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x3EU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1U)));
    SET_LO(count, 4U);
    acc = (uint16_t)((uint16_t)(acc) >> ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFU));
    delta_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFFFU));
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    bound_val = (uint16_t)(acc);
    acc = (uint16_t)(0U);
    acc = hpgl_select_pen_cmd(field_off, res_code, slot_arg, delta_val, acc);
    field_off = (uint16_t)(acc);
    res_code = (uint16_t)(hi_word);
    tmp_word = (uint16_t)((uint16_t)(tmp_word) | (uint16_t)(1U));
    acc = (uint16_t)(bound_val);
    { uint32_t prod = (uint32_t)acc * (uint32_t)(cur_val); acc = (uint16_t)prod; hi_word = (uint16_t)(prod >> 16); }
    bound_val = (uint16_t)(acc);
    if ((uint16_t)(bound_val) != (uint16_t)(0U)) goto L_0396;
    (void)state_val;
    (void)field_seg;
    (void)byte_val;
    (void)next_idx;
    (void)chk_word;
    (void)slot_val;
    return rom_far_call(0xB223U, 0x0590U);
L_0396:
    if ((uint16_t)(retry_cnt) != (uint16_t)(0U)) goto L_039F;
    goto L_044D;
L_039F:
    if ((uint16_t)(active_id) != (uint16_t)(0U)) goto L_041A;
    item_val = (uint16_t)(0x7FFFU);
    mode_val = (uint16_t)(0x8001U);
    acc = (uint16_t)(match_flag);
    hi_word = (uint16_t)(work_word);
    cmd_arg = (uint16_t)(acc);
    chan_arg = (uint16_t)(hi_word);
    row_val = (uint16_t)(0U);
L_03C0:
    acc = (uint16_t)(row_val);
    if ((int16_t)(acc) >= (int16_t)(cur_val)) goto L_03FB;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x12U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((int16_t)(acc) >= (int16_t)(item_val)) goto L_03DD;
    acc = (uint16_t)(row_val);
    flag_bits = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    item_val = (uint16_t)(acc);
L_03DD:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x12U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    if ((int16_t)(acc) <= (int16_t)(mode_val)) goto L_03F2;
    acc = (uint16_t)(row_val);
    mask_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    mode_val = (uint16_t)(acc);
L_03F2:
    row_val = (uint16_t)((uint16_t)(row_val) + 1U);
    cmd_arg = (uint16_t)((uint16_t)(cmd_arg) + (uint16_t)(2U));
    goto L_03C0;
L_03FB:
    acc = (uint16_t)(mask_val);
    if ((int16_t)(acc) <= (int16_t)(flag_bits)) goto L_040E;
    acc = (uint16_t)(flag_bits);
    slot_val = (uint16_t)(acc);
    acc = (uint16_t)(mask_val);
    goto L_0417;
L_040E:
    acc = (uint16_t)(mask_val);
    slot_val = (uint16_t)(acc);
    acc = (uint16_t)(flag_bits);
L_0417:
    chk_word = (uint16_t)(acc);
L_041A:
    dst_off = (uint16_t)(active_id);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(frame_bp));
    data_seg = (uint16_t)(stack_seg);
    fpu_wait();
    fpu_push((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_off - 0x46U))));
    fpu_wait();
    fpu_set_top(fpu_top() * fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0xEU)));
    fpu_wait();
    fpu_set_top(fpu_top() + fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x26U)));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x1EU), fpu_pop());
    dst_off = (uint16_t)(active_id);
    dst_off = (uint16_t)((uint16_t)(dst_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(frame_bp));
    data_seg = (uint16_t)(stack_seg);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off - 0x46U)));
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(match_flag));
    hi_word = (uint16_t)(work_word);
    cmd_arg = (uint16_t)(acc);
    chan_arg = (uint16_t)(hi_word);
L_044D:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x12U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    field_seg = (uint16_t)(acc);
    base = (uint16_t)(0x466U);
    count = (uint16_t)(3U);
L_045B:
    base = (uint16_t)((uint16_t)(base) + 1U);
    base = (uint16_t)((uint16_t)(base) + 1U);
    count = (uint16_t)(count - 1U);
    if (count != 0U) goto L_045B;
    if ((uint16_t)(acc) != (uint16_t)(mem_rd16(0xB223U, base))) return acc;
    (void)state_val;
    (void)field_seg;
    (void)byte_val;
    (void)next_idx;
    (void)chk_word;
    (void)slot_val;
    return indirect_call_near(0xB223U, mem_rd16(0xB223U, (uint16_t)(base + 0x6U)));
    mem_wr8(data_seg, (uint16_t)(base + src_off - 0x7FFFU), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off - 0x7FFFU))) + (uint8_t)(LO_BYTE(acc))));
    (void)state_val;
    (void)field_seg;
    (void)byte_val;
    (void)next_idx;
    (void)chk_word;
    (void)slot_val;
    return acc;
}

/**
 * @brief Hpgl vector plotter: Compute 80287 floating-point parameter value
 * @address B223:05B3 (phys 0xB27E3, 327 bytes)
 * @strings "PA;PU;", "PU;"
 */
uint16_t hpgl_calc_fpu_value(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB223U;
    uint16_t extra_seg = 0xB223U;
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
    (void)idx_arg;

    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    if (((mem_rd16(data_seg, (uint16_t)(dst_off + 0x7U))) & (0xC0U)) != 0U) goto L_05CA;
    acc = (uint16_t)(3U);
    goto L_05CD;
L_05CA:
    acc = (uint16_t)(7U);
L_05CD:
    cur_val = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xCU)));
    state_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x11U)));
    SET_LO(count, 4U);
    acc = (uint16_t)((uint16_t)(acc) >> ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFU));
    tmp_word = (uint16_t)(acc);
    acc = (uint16_t)(0x184EU);
    acc = (uint16_t)(0U);
    acc = hpgl_select_pen_cmd(mode_arg, flags_arg, cmd_arg, tmp_word, acc);
    acc = common_sprintf_fmt(acc, hi_word, acc, 0xB223U);
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
L_0612:
    acc = (uint16_t)(state_val);
    state_val = (uint16_t)((uint16_t)(state_val) - 1U);
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_061F;
    goto L_06DE;
L_061F:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0x12U) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    saved_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    work_word = (uint16_t)(acc);
    fpu_wait();
    fpu_push((double)(int16_t)(saved_val));
    fpu_wait();
    fpu_wr_f64(stack_seg, (uint16_t)(frame_bp - 0x18U), fpu_pop());
    if ((uint16_t)(saved_val) == (uint16_t)(0x7FFFU)) goto L_0664;
    if ((uint16_t)(saved_val) == (uint16_t)(0x8000U)) goto L_0664;
    if ((uint16_t)(saved_val) == (uint16_t)(0x8001U)) goto L_0664;
    if ((uint16_t)(work_word) == (uint16_t)(0x7FFFU)) goto L_0664;
    if ((uint16_t)(work_word) == (uint16_t)(0x8000U)) goto L_0664;
    if ((uint16_t)(work_word) == (uint16_t)(0x8001U)) goto L_0664;
    acc = (uint16_t)(1U);
    goto L_0666;
L_0664:
    acc = (uint16_t)(0U);
L_0666:
    entry_seg = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&cur_val);
    fpu_wait();
    fpu_push(fpu_rd_f64(stack_seg, (uint16_t)(frame_bp - 0x18U)));
    acc = fpu_push_double(work_word, entry_seg, acc, stack_seg);
    fpu_wait();
    fpu_push(0.0);
    acc = fpu_push_double();
    acc = hpgl_format_float_val(entry_off, loop_idx, 0U, 0U, 0U, 0U, 0U);
    entry_off = (uint16_t)((uint16_t)(entry_off) + (uint16_t)(acc));
    acc = (uint16_t)(entry_off);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mode_arg));
    if ((int16_t)(acc) <= (int16_t)(0x2E4U)) goto L_06D7;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xAU) + 2U));
    entry_off = (uint16_t)((uint16_t)(entry_off) + 1U);
    mem_wr8(data_seg, dst_off, (uint8_t)(0xAU));
    acc = (uint16_t)(1U);
    acc = (uint16_t)(entry_off);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mode_arg));
    base = (uint16_t)(mem_rd16(0xB223U, 0x1504U));
    extra_seg = mem_rd16(0xB223U, (uint16_t)(0x1504U + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, base)), mode_arg, flags_arg, acc, acc);
    acc = (uint16_t)(mode_arg);
    hi_word = (uint16_t)(flags_arg);
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
    cur_val = (uint16_t)((uint16_t)(cur_val) | (uint16_t)(1U));
L_06D7:
    val_arg = (uint16_t)((uint16_t)(val_arg) + (uint16_t)(4U));
    goto L_0612;
L_06DE:
    acc = (uint16_t)(0x1855U);
    acc = common_sprintf_fmt(entry_off, loop_idx, acc, 0xB223U);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mode_arg));
    return acc;
}

/**
 * @brief Hpgl vector plotter: Execute extended subsystem routine
 * @address B223:06FA (phys 0xB292A, 721 bytes)
 * @strings "PA;", "PU%1d,%1d;PD;"
 */
uint16_t hpgl_exec_routine(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB223U;
    uint16_t extra_seg = 0xB223U;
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
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(flags_arg));
    if ((uint16_t)(acc) != (uint16_t)(0U)) goto L_072D;
    acc = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0xB223U, 0x150CU));
    data_seg = mem_rd16(0xB223U, (uint16_t)(0x150CU + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(0xB223U, 0x1508U));
    data_seg = mem_rd16(0xB223U, (uint16_t)(0x1508U + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(0xB223U, 0x150CU));
    data_seg = mem_rd16(0xB223U, (uint16_t)(0x150CU + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    dst_off = (uint16_t)(mem_rd16(0xB223U, 0x1508U));
    data_seg = mem_rd16(0xB223U, (uint16_t)(0x1508U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
    goto L_09C5;
L_072D:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1U)));
    SET_LO(count, 4U);
    acc = (uint16_t)((uint16_t)(acc) >> ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFU));
    if ((uint16_t)(acc) != (uint16_t)(4U)) goto L_0796;
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)(idx_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(4U));
    acc = memcpy_ds(mem_rd16(0xB223U, 0x1508U), mem_rd16(0xB223U, 0x150AU), acc, val_arg, acc);
    acc = (uint16_t)(0x185AU);
    acc = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0xB223U, 0x1510U));
    data_seg = mem_rd16(0xB223U, (uint16_t)(0x1510U + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    SET_HI(acc, 0U);
    acc = (uint16_t)(1U);
    acc = hpgl_select_pen_cmd(mode_arg, flags_arg, acc, acc, acc);
    acc = common_sprintf_fmt(acc, hi_word, acc, 0xB223U);
    match_flag = (uint16_t)(acc);
    work_word = (uint16_t)(hi_word);
    goto L_09C2;
L_0796:
    acc = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(0xB223U, 0x1510U));
    data_seg = mem_rd16(0xB223U, (uint16_t)(0x1510U + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    SET_HI(acc, 0U);
    acc = (uint16_t)(1U);
    acc = hpgl_select_pen_cmd(mode_arg, flags_arg, acc, acc, acc);
    match_flag = (uint16_t)(acc);
    work_word = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(0xB223U, 0x1514U));
    data_seg = mem_rd16(0xB223U, (uint16_t)(0x1514U + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0xFFU)) goto L_07FF;
    base = (uint16_t)(mem_rd16(0xB223U, 0x150CU));
    extra_seg = mem_rd16(0xB223U, (uint16_t)(0x150CU + 2U));
    dst_off = (uint16_t)(mem_rd16(0xB223U, 0x1508U));
    data_seg = mem_rd16(0xB223U, (uint16_t)(0x1508U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    mem_wr16(data_seg, dst_off, (uint16_t)((uint16_t)(mem_rd16(data_seg, dst_off)) + 1U));
    state_val = (uint16_t)(acc);
    if ((int16_t)(acc) <= (int16_t)(mem_rd16(extra_seg, base))) goto L_07E5;
    acc = (uint16_t)(mem_rd16(extra_seg, base));
    mem_wr16(data_seg, dst_off, (uint16_t)(acc));
L_07E0:
    acc = (uint16_t)(0U);
    goto L_09C5;
L_07E5:
    dst_off = (uint16_t)(mem_rd16(0xB223U, 0x1508U));
    data_seg = mem_rd16(0xB223U, (uint16_t)(0x1508U + 2U));
    acc = (uint16_t)(0x2FCU);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U))));
    cur_val = (uint16_t)(acc);
    tmp_word = (uint16_t)(0xFFFFU);
    loop_idx = (uint16_t)(0U);
    goto L_0840;
L_07FF:
    base = (uint16_t)(mem_rd16(0xB223U, 0x1508U));
    extra_seg = mem_rd16(0xB223U, (uint16_t)(0x1508U + 2U));
    dst_off = (uint16_t)(mem_rd16(0xB223U, 0x150CU));
    data_seg = mem_rd16(0xB223U, (uint16_t)(0x150CU + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U))) - 1U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
    if ((int16_t)(acc) >= (int16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x2U)))) goto L_081E;
    acc = (uint16_t)(mem_rd16(extra_seg, (uint16_t)(base + 0x2U)));
    mem_wr16(data_seg, (uint16_t)(dst_off + 0x2U), (uint16_t)(acc));
    goto L_07E0;
L_081E:
    dst_off = (uint16_t)(mem_rd16(0xB223U, 0x150CU));
    data_seg = mem_rd16(0xB223U, (uint16_t)(0x150CU + 2U));
    acc = (uint16_t)(0x2FCU);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U))));
    cur_val = (uint16_t)(acc);
    dst_off = (uint16_t)(mem_rd16(0xB223U, 0x1508U));
    data_seg = mem_rd16(0xB223U, (uint16_t)(0x1508U + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    state_val = (uint16_t)(acc);
    tmp_word = (uint16_t)(0U);
    loop_idx = (uint16_t)(1U);
L_0840:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1U)));
    SET_LO(count, 4U);
    acc = (uint16_t)((uint16_t)(acc) >> ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFU));
    if ((uint16_t)(acc) == (uint16_t)(5U)) goto L_0855;
    goto L_0902;
L_0855:
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFFFU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xFFFEU));
    entry_off = (uint16_t)(acc);
    acc = (uint16_t)(idx_arg);
    hi_word = (uint16_t)(val_arg);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    saved_val = (uint16_t)(acc);
    entry_seg = (uint16_t)(hi_word);
L_086E:
    acc = (uint16_t)(entry_off);
    entry_off = (uint16_t)((uint16_t)(entry_off) - 1U);
    if ((int16_t)(acc) >= (int16_t)(0U)) goto L_087B;
    goto L_09BF;
L_087B:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xEU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    SET_HI(acc, 0U);
    acc = (uint16_t)((uint16_t)(acc) | (uint16_t)(0x100U));
    src_off = (uint16_t)(acc);
L_0887:
    if ((uint16_t)(src_off) == (uint16_t)(1U)) goto L_08FC;
    if (((src_off) & (1U)) != 0U) goto L_08A2;
L_0892:
    src_off = (uint16_t)((int16_t)(src_off) >> ((1U) & 0x1FU));
    acc = (uint16_t)(tmp_word);
    cur_val = (uint16_t)((uint16_t)(cur_val) + (uint16_t)(acc));
    acc = (uint16_t)(loop_idx);
    state_val = (uint16_t)((uint16_t)(state_val) + (uint16_t)(acc));
    goto L_0887;
L_08A2:
    acc = (uint16_t)(0x185EU);
    acc = common_sprintf_fmt(match_flag, work_word, acc, 0xB223U, cur_val, state_val);
    match_flag = (uint16_t)(acc);
    work_word = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mode_arg));
    if ((int16_t)(acc) <= (int16_t)(0x2E4U)) goto L_0892;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x12U) + 2U));
    match_flag = (uint16_t)((uint16_t)(match_flag) + 1U);
    mem_wr8(data_seg, dst_off, (uint8_t)(0xAU));
    acc = (uint16_t)(1U);
    acc = (uint16_t)(match_flag);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mode_arg));
    base = (uint16_t)(mem_rd16(0xB223U, 0x1504U));
    extra_seg = mem_rd16(0xB223U, (uint16_t)(0x1504U + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, base)), mode_arg, flags_arg, acc, acc);
    acc = (uint16_t)(mode_arg);
    hi_word = (uint16_t)(flags_arg);
    match_flag = (uint16_t)(acc);
    work_word = (uint16_t)(hi_word);
    goto L_0892;
L_08FC:
    saved_val = (uint16_t)((uint16_t)(saved_val) + 1U);
    goto L_086E;
L_0902:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFFFU));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xFFFEU));
    entry_off = (uint16_t)(acc);
    acc = (uint16_t)(idx_arg);
    hi_word = (uint16_t)(val_arg);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    saved_val = (uint16_t)(acc);
    entry_seg = (uint16_t)(hi_word);
L_091E:
    if ((int16_t)(entry_off) > (int16_t)(1U)) goto L_0927;
    goto L_09BF;
L_0927:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xEU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, dst_off));
    SET_HI(acc, 0U);
    retry_cnt = (uint16_t)(acc);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(tmp_word); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    cur_val = (uint16_t)((uint16_t)(cur_val) + (uint16_t)(acc));
    acc = (uint16_t)(retry_cnt);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(loop_idx); acc = (uint16_t)prod; hi_word = (uint16_t)((uint32_t)prod >> 16); }
    state_val = (uint16_t)((uint16_t)(state_val) + (uint16_t)(acc));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0x1U)));
    SET_HI(acc, 0U);
    src_off = (uint16_t)(acc);
L_0947:
    acc = (uint16_t)(src_off);
    src_off = (uint16_t)((uint16_t)(src_off) - 1U);
    if ((int16_t)(acc) <= (int16_t)(0U)) goto L_09B4;
    acc = (uint16_t)(0x186CU);
    acc = common_sprintf_fmt(match_flag, work_word, acc, 0xB223U, cur_val, state_val);
    match_flag = (uint16_t)(acc);
    work_word = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mode_arg));
    if ((int16_t)(acc) <= (int16_t)(0x2E4U)) goto L_09A6;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x12U) + 2U));
    match_flag = (uint16_t)((uint16_t)(match_flag) + 1U);
    mem_wr8(data_seg, dst_off, (uint8_t)(0xAU));
    acc = (uint16_t)(1U);
    acc = (uint16_t)(match_flag);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mode_arg));
    base = (uint16_t)(mem_rd16(0xB223U, 0x1504U));
    extra_seg = mem_rd16(0xB223U, (uint16_t)(0x1504U + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, base)), mode_arg, flags_arg, acc, acc);
    acc = (uint16_t)(mode_arg);
    hi_word = (uint16_t)(flags_arg);
    match_flag = (uint16_t)(acc);
    work_word = (uint16_t)(hi_word);
L_09A6:
    acc = (uint16_t)(tmp_word);
    cur_val = (uint16_t)((uint16_t)(cur_val) + (uint16_t)(acc));
    acc = (uint16_t)(loop_idx);
    state_val = (uint16_t)((uint16_t)(state_val) + (uint16_t)(acc));
    goto L_0947;
L_09B4:
    entry_off = (uint16_t)((uint16_t)(entry_off) - (uint16_t)(2U));
    saved_val = (uint16_t)((uint16_t)(saved_val) + (uint16_t)(2U));
    goto L_091E;
L_09BF:
    acc = (uint16_t)(match_flag);
L_09C2:
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mode_arg));
L_09C5:
    (void)entry_seg;
    return acc;
}

/**
 * @brief Hpgl vector plotter: Execute subsystem operation
 * @address B223:09CB (phys 0xB2BFB, 178 bytes)
 * @strings "PU%1d,%1d;PD%1d,%1d;"
 */
uint16_t hpgl_handle_operation(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB223U;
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

    acc = (uint16_t)(0xAU);
    acc = (uint16_t)(idx_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = memcpy_ds(acc, stack_seg, acc, val_arg, acc);
    tmp_word = (uint16_t)((uint16_t)(tmp_word) - 1U);
    state_val = (uint16_t)((uint16_t)(state_val) - 1U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    if (((mem_rd8(data_seg, (uint16_t)(dst_off + 0xCU))) & (1U)) == 0U) goto L_0A0F;
    acc = (uint16_t)(entry_off);
    work_word = (uint16_t)(acc);
    acc = (uint16_t)(tmp_word);
    entry_off = (uint16_t)(acc);
    acc = (uint16_t)(work_word);
    tmp_word = (uint16_t)(acc);
L_0A0F:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    if (((mem_rd8(data_seg, (uint16_t)(dst_off + 0xCU))) & (2U)) == 0U) goto L_0A2A;
    acc = (uint16_t)(loop_idx);
    work_word = (uint16_t)(acc);
    acc = (uint16_t)(state_val);
    loop_idx = (uint16_t)(acc);
    acc = (uint16_t)(work_word);
    state_val = (uint16_t)(acc);
L_0A2A:
    acc = (uint16_t)(0x2FCU);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(state_val));
    acc = (uint16_t)(0x2FCU);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(loop_idx));
    acc = (uint16_t)(0x187AU);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0xDU)));
    SET_HI(acc, 0U);
    SET_LO(acc, LO_BYTE(cur_val));
    SET_HI(acc, 0U);
    acc = (uint16_t)(1U);
    acc = hpgl_select_pen_cmd(mode_arg, flags_arg, acc, acc, acc);
    acc = common_sprintf_fmt(acc, hi_word, acc, 0xB223U, acc, entry_off, acc, tmp_word);
    saved_val = (uint16_t)(acc);
    entry_seg = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mode_arg));
    (void)entry_seg;
    (void)saved_val;
    return acc;
}

/**
 * @brief Hpgl vector plotter: Dispatch operation via switch jump table
 * @address B223:0A7D (phys 0xB2CAD, 50 bytes)
 */
uint16_t hpgl_dispatch_state(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB223U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;

    acc = (uint16_t)(mode_arg);
    if ((uint16_t)(acc) > (uint16_t)(2U)) goto L_0AA8;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 1U: goto L_0AA3;
        case 2U: goto L_0A9E;
        default: break;
    }
    /* cdq  */
    SET_HI(acc, (uint8_t)(HI_BYTE(acc)) | (uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + dst_off - 0x61F6U))));
    SET_HI(base, (uint8_t)(HI_BYTE(base)) | (uint8_t)(mem_rd8(data_seg, (uint16_t)(base + src_off + 0x2U))));
    goto L_0AAB;
L_0A9E:
    acc = (uint16_t)(3U);
    goto L_0AAB;
L_0AA3:
    acc = (uint16_t)(4U);
    goto L_0AAB;
L_0AA8:
    acc = (uint16_t)(1U);
L_0AAB:
    frame_bp = (uint16_t)(0U);
    dst_off = (uint16_t)(0U);
    src_off = (uint16_t)(0U);
    return acc;
}

/**
 * @brief Hpgl vector plotter: handle 'PU48,48;PR0,4000,4000,0,0,-4000,-400'
 * @address B223:0AAF (phys 0xB2CDF, 624 bytes)
 * @strings "PU48,48;PR0,4000,4000,0,0,-4000,", "PU4048,48;TL0.5,0;PR;", "PD-400,0;XT;"
 */
uint16_t hpgl_pu48_pr0(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB223U;
    uint16_t extra_seg = 0xB223U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    (void)idx_arg;

    acc = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0xAU)));
    SET_HI(acc, 0U);
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0xDU)));
    SET_HI(acc, 0U);
    acc = hpgl_dispatch_state(acc);
    acc = hpgl_select_pen_cmd(mode_arg, flags_arg, acc, acc, acc);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0xCU)));
    SET_HI(acc, 0U);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0B06;
    acc = (uint16_t)(0x19D5U);
    acc = common_sprintf_fmt(state_val, hi_word, acc, 0xB223U);
    goto L_0D10;
L_0B06:
    acc = (uint16_t)(0x1905U);
    acc = common_sprintf_fmt(state_val, cur_val, acc, 0xB223U);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    src_off = (uint16_t)(0U);
L_0B21:
    if ((int16_t)(src_off) >= (int16_t)(9U)) goto L_0B42;
    acc = (uint16_t)(0x191CU);
    acc = common_sprintf_fmt(state_val, cur_val, acc, 0xB223U);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_0B21;
L_0B42:
    acc = (uint16_t)(0x1929U);
    acc = common_sprintf_fmt(state_val, cur_val, acc, 0xB223U);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    src_off = (uint16_t)(0U);
L_0B5D:
    if ((int16_t)(src_off) >= (int16_t)(9U)) goto L_0B7E;
    acc = (uint16_t)(0x1934U);
    acc = common_sprintf_fmt(state_val, cur_val, acc, 0xB223U);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_0B5D;
L_0B7E:
    acc = (uint16_t)(0x1940U);
    acc = common_sprintf_fmt(state_val, cur_val, acc, 0xB223U);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = (uint16_t)(0x194AU);
    acc = common_sprintf_fmt(state_val, hi_word, acc, 0xB223U);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    src_off = (uint16_t)(0U);
L_0BB0:
    if ((int16_t)(src_off) >= (int16_t)(9U)) goto L_0BD1;
    acc = (uint16_t)(0x1957U);
    acc = common_sprintf_fmt(state_val, cur_val, acc, 0xB223U);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_0BB0;
L_0BD1:
    acc = (uint16_t)(0x1963U);
    acc = common_sprintf_fmt(state_val, cur_val, acc, 0xB223U);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    src_off = (uint16_t)(0U);
L_0BEC:
    if ((int16_t)(src_off) >= (int16_t)(9U)) goto L_0C0D;
    acc = (uint16_t)(0x196DU);
    acc = common_sprintf_fmt(state_val, cur_val, acc, 0xB223U);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_0BEC;
L_0C0D:
    acc = (uint16_t)(0x197AU);
    acc = common_sprintf_fmt(state_val, cur_val, acc, 0xB223U);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mode_arg));
    base = (uint16_t)(mem_rd16(0xB223U, 0x1504U));
    extra_seg = mem_rd16(0xB223U, (uint16_t)(0x1504U + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, base)), mode_arg, flags_arg, acc, acc);
    acc = (uint16_t)(mode_arg);
    hi_word = (uint16_t)(flags_arg);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    src_off = (uint16_t)(0U);
L_0C50:
    if ((int16_t)(src_off) >= (int16_t)(9U)) goto L_0C7B;
    acc = (uint16_t)(0x1995U);
    acc = common_sprintf_fmt(state_val, cur_val, acc, 0xB223U, mem_rd16(0xB223U, 0x160AU), mem_rd16(0xB223U, 0x160CU));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_0C50;
L_0C7B:
    acc = (uint16_t)(0x19A7U);
    acc = common_sprintf_fmt(state_val, cur_val, acc, 0xB223U, mem_rd16(0xB223U, 0x160AU), mem_rd16(0xB223U, 0x160CU));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mode_arg));
    base = (uint16_t)(mem_rd16(0xB223U, 0x1504U));
    extra_seg = mem_rd16(0xB223U, (uint16_t)(0x1504U + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, base)), mode_arg, flags_arg, acc, acc);
    acc = (uint16_t)(mode_arg);
    hi_word = (uint16_t)(flags_arg);
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    src_off = (uint16_t)(0U);
L_0CC8:
    if ((int16_t)(src_off) >= (int16_t)(9U)) goto L_0CF3;
    acc = (uint16_t)(0x19BCU);
    acc = common_sprintf_fmt(state_val, cur_val, acc, 0xB223U, mem_rd16(0xB223U, 0x160EU), mem_rd16(0xB223U, 0x1610U));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    goto L_0CC8;
L_0CF3:
    acc = (uint16_t)(0x19CEU);
    acc = common_sprintf_fmt(state_val, cur_val, acc, 0xB223U, mem_rd16(0xB223U, 0x160EU), mem_rd16(0xB223U, 0x1610U));
L_0D10:
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mode_arg));
    return acc;
}

/**
 * @brief Hpgl vector plotter: Execute extended subsystem routine (init)
 * @address B223:0E43 (phys 0xB3073, 393 bytes)
 * @strings "PU%1d,%1d;"
 */
uint16_t hpgl_exec_routine_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB223U;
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

    acc = (uint16_t)(idx_arg);
    hi_word = (uint16_t)(val_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(0xEU));
    match_flag = (uint16_t)(acc);
    work_word = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0xCU))) != (uint8_t)(0xFFU)) goto L_0E68;
    acc = (uint16_t)(1U);
    goto L_0E6A;
L_0E68:
    acc = (uint16_t)(0U);
L_0E6A:
    retry_cnt = (uint16_t)(acc);
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)(idx_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = memcpy_ds(acc, stack_seg, acc, val_arg, acc);
    if ((int16_t)(entry_off) >= (int16_t)(0x28U)) goto L_0EA4;
    if ((int16_t)(loop_idx) < (int16_t)(0x80U)) goto L_0EA4;
    if ((uint16_t)(loop_idx) == (uint16_t)(0x1A0U)) goto L_0EA4;
    entry_off = (uint16_t)((uint16_t)(entry_off) - (uint16_t)(0x16U));
    tmp_word = (uint16_t)((uint16_t)(tmp_word) - (uint16_t)(0x16U));
L_0EA4:
    if ((uint16_t)(retry_cnt) == (uint16_t)(0U)) goto L_0EAD;
    goto L_0F38;
L_0EAD:
    acc = (uint16_t)(tmp_word);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(entry_off));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(9U));
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(0xB223U, 0x1518U)); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    src_off = (uint16_t)(acc);
L_0EBE:
    if ((uint16_t)(src_off) == (uint16_t)(0U)) goto L_0ED4;
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x12U) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x20U)) goto L_0ED4;
    entry_off = (uint16_t)((uint16_t)(entry_off) + (uint16_t)(0xAU));
    src_off = (uint16_t)((uint16_t)(src_off) - 1U);
    match_flag = (uint16_t)((uint16_t)(match_flag) + 1U);
    goto L_0EBE;
L_0ED4:
    if ((uint16_t)(src_off) != (uint16_t)(0U)) goto L_0EDD;
    acc = (uint16_t)(src_off);
    goto L_0FC6;
L_0EDD:
    acc = (uint16_t)(entry_off);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)(0x2FAU);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(loop_idx));
    acc = (uint16_t)(0x1BBFU);
    dst_off = (uint16_t)(mem_rd16(0xB223U, 0x14F4U));
    data_seg = mem_rd16(0xB223U, (uint16_t)(0x14F4U + 2U));
    SET_LO(acc, LO_BYTE(cur_val));
    SET_HI(acc, 0U);
    acc = (uint16_t)(1U);
    acc = hpgl_select_pen_cmd(mode_arg, flags_arg, acc, acc, mem_rd16(data_seg, dst_off));
    acc = common_sprintf_fmt(acc, hi_word, acc, 0xB223U, acc, acc);
    saved_val = (uint16_t)(acc);
    entry_seg = (uint16_t)(hi_word);
    acc = hpgl_emit_label_string(acc, hi_word, match_flag, work_word, src_off);
    saved_val = (uint16_t)(acc);
    entry_seg = (uint16_t)(hi_word);
    goto L_0FC0;
L_0F38:
    dst_off = (uint16_t)(mem_rd16(0xB223U, 0x14F4U));
    data_seg = mem_rd16(0xB223U, (uint16_t)(0x14F4U + 2U));
    SET_LO(acc, LO_BYTE(cur_val));
    SET_HI(acc, 0U);
    acc = (uint16_t)(1U);
    acc = hpgl_select_pen_cmd(mode_arg, flags_arg, acc, acc, mem_rd16(data_seg, dst_off));
    saved_val = (uint16_t)(acc);
    entry_seg = (uint16_t)(hi_word);
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(loop_idx));
    /* cdq  */
    { int16_t d = (int16_t)(mem_rd16(0xB223U, 0x14F8U)); if (d != 0) { int32_t num = (int32_t)(((uint32_t)hi_word << 16) | acc); acc = (uint16_t)(num / d); hi_word = (uint16_t)(num % d); } }
    src_off = (uint16_t)(acc);
    acc = (uint16_t)(state_val);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(0x10U));
    loop_idx = (uint16_t)(acc);
L_0F74:
    acc = (uint16_t)(src_off);
    src_off = (uint16_t)((uint16_t)(src_off) - 1U);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_0FC0;
    acc = (uint16_t)(entry_off);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)(0x2FAU);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(loop_idx));
    acc = (uint16_t)(0x1BCAU);
    acc = common_sprintf_fmt(acc, 0xB223U, acc, acc);
    saved_val = (uint16_t)(acc);
    entry_seg = (uint16_t)(hi_word);
    acc = (uint16_t)(1U);
    acc = hpgl_emit_label_string(saved_val, hi_word, match_flag, work_word, acc);
    saved_val = (uint16_t)(acc);
    entry_seg = (uint16_t)(hi_word);
    match_flag = (uint16_t)((uint16_t)(match_flag) + 1U);
    loop_idx = (uint16_t)((uint16_t)(loop_idx) - (uint16_t)(0x10U));
    goto L_0F74;
L_0FC0:
    acc = (uint16_t)(saved_val);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mode_arg));
L_0FC6:
    (void)entry_seg;
    return acc;
}

/**
 * @brief Hpgl vector plotter: Execute extended subsystem routine (reset)
 * @address B223:0FCC (phys 0xB31FC, 299 bytes)
 * @strings "PU%1d,%1d;", "PU%1d,%1d;%s;PA;"
 */
uint16_t hpgl_exec_routine_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB223U;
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

    acc = (uint16_t)(mode_arg);
    hi_word = (uint16_t)(flags_arg);
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0xDU))) != (uint8_t)(1U)) goto L_0FEE;
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(0xCU));
    goto L_1001;
L_0FEE:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0xCU)));
    SET_HI(acc, 0U);
    src_off = (uint16_t)(acc);
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    src_off = (uint16_t)((uint16_t)(src_off) << ((1U) & 0x1FU));
    dst_off = (uint16_t)(mem_rd16(0xB223U, (uint16_t)(src_off + 0x1612U)));
    data_seg = mem_rd16(0xB223U, (uint16_t)((uint16_t)(src_off + 0x1612U) + 2U));
L_1001:
    work_word = (uint16_t)(dst_off);
    saved_val = (uint16_t)(data_seg);
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0U)) goto L_1011;
    acc = (uint16_t)(0U);
    goto L_10F1;
L_1011:
    acc = (uint16_t)(0xAU);
    acc = (uint16_t)(idx_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(2U));
    acc = (uint16_t)((uint16_t)(uintptr_t)&loop_idx);
    acc = memcpy_ds(acc, stack_seg, acc, val_arg, acc);
    dst_off = (uint16_t)(mem_rd16(0xB223U, 0x14F4U));
    data_seg = mem_rd16(0xB223U, (uint16_t)(0x14F4U + 2U));
    SET_LO(acc, LO_BYTE(cur_val));
    SET_HI(acc, 0U);
    acc = (uint16_t)(1U);
    acc = hpgl_select_pen_cmd(mode_arg, flags_arg, acc, acc, mem_rd16(data_seg, dst_off));
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    if ((int16_t)(loop_idx) >= (int16_t)(0x16U)) goto L_1069;
    if ((int16_t)(tmp_word) <= (int16_t)(0x80U)) goto L_1069;
    if ((int16_t)(state_val) >= (int16_t)(0x2A0U)) goto L_1069;
    loop_idx = (uint16_t)((uint16_t)(loop_idx) - (uint16_t)(0x16U));
L_1069:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, (uint16_t)(dst_off + 0xDU))) != (uint8_t)(1U)) goto L_10B1;
    acc = (uint16_t)(1U);
    acc = (uint16_t)(loop_idx);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)(0x2FCU);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(tmp_word));
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(4U));
    acc = (uint16_t)(0x1DBFU);
    acc = common_sprintf_fmt(entry_seg, entry_off, acc, 0xB223U, acc, acc);
    acc = hpgl_emit_label_string(acc, hi_word, work_word, saved_val, acc);
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    goto L_10EB;
L_10B1:
    acc = (uint16_t)(0x2FCU);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(tmp_word));
    acc = (uint16_t)(0x1DCAU);
    acc = common_sprintf_fmt(entry_seg, entry_off, acc, 0xB223U, acc, loop_idx, work_word, saved_val);
    entry_seg = (uint16_t)(acc);
    entry_off = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x12U)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0x12U) + 2U));
    if ((uint8_t)(mem_rd8(data_seg, dst_off)) != (uint8_t)(0x53U)) goto L_10EB;
    dst_off = (uint16_t)(mem_rd16(0xB223U, 0x14F0U));
    data_seg = mem_rd16(0xB223U, (uint16_t)(0x14F0U + 2U));
    mem_wr16(data_seg, dst_off, (uint16_t)(0U));
L_10EB:
    acc = (uint16_t)(entry_seg);
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(mode_arg));
L_10F1:
    return acc;
}

/**
 * @brief Hpgl vector plotter: Dispatch operation via switch jump table (init)
 * @address B223:10F7 (phys 0xB3327, 484 bytes)
 */
uint16_t hpgl_dispatch_state_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t count = 0U;
    uint16_t hi_word = 0U;
    uint16_t src_off = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB223U;
    uint16_t extra_seg = 0xB223U;
    uint16_t stack_seg = 0U;
    uint16_t frame_bp = 0U;
    uint16_t carry_bit = 0U;
    uint16_t cur_val = 0U;
    uint16_t state_val = 0U;
    uint16_t tmp_word = 0U;
    uint16_t loop_idx = 0U;
    uint16_t entry_off = 0U;

    src_off = (uint16_t)(0U);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x1U)));
    SET_LO(count, 4U);
    acc = (uint16_t)((uint16_t)(acc) >> ((LO_BYTE(count)) & 0x1FU));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFU));
    acc = (uint16_t)((uint16_t)(acc) - (uint16_t)(3U));
    if ((uint16_t)(acc) <= (uint16_t)(6U)) goto L_1119;
    goto L_129F;
L_1119:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 1U: goto L_11C3;
        case 2U: goto L_11C3;
        case 3U: goto L_11C3;
        case 4U: goto L_129F;
        case 5U: goto L_11D6;
        case 6U: goto L_1291;
        default: break;
    }
    mem_wr8(data_seg, (uint16_t)(base + dst_off), (uint8_t)((uint8_t)(mem_rd8(data_seg, (uint16_t)(base + dst_off))) ^ (uint8_t)(LO_BYTE(hi_word))));
    return acc;
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(acc) + carry_bit);
    base = (uint16_t)((uint16_t)(base) + (uint16_t)(acc) + carry_bit);
    mem_wr16(data_seg, (uint16_t)(base - 0x29EEU), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base - 0x29EEU))) + (uint16_t)(base) + carry_bit));
    mem_wr16(data_seg, (uint16_t)(base + dst_off - 0x74EEU), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(base + dst_off - 0x74EEU))) + (uint16_t)(hi_word) + carry_bit));
    src_off = (uint16_t)((uint16_t)(src_off) + 1U);
    hi_word = (uint16_t)(val_arg);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    entry_off = (uint16_t)(acc);
    loop_idx = (uint16_t)(hi_word);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0xAU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp - 0xAU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    acc = (uint16_t)((uint16_t)(acc) - 1U);
    if ((uint16_t)(acc) <= (uint16_t)(0xDU)) goto L_114C;
    goto L_129F;
L_114C:
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 3U: goto L_129F;
        case 4U: goto L_129F;
        case 5U: goto L_129F;
        case 6U: goto L_129F;
        case 7U: goto L_129F;
        case 8U: goto L_129F;
        case 9U: goto L_129F;
        case 10U: goto L_129F;
        case 11U: goto L_11B0;
        case 12U: goto L_119D;
        case 13U: goto L_118A;
        default: break;
    }
    /* jno 0x1168 */
    /* jno 0x116a */
    /* jno 0x116c */
    SET_LO(base, (uint8_t)(LO_BYTE(base)) + (uint8_t)(mem_rd8(data_seg, (uint16_t)(base - 0x60EEU))) + carry_bit);
    SET_LO(base, (uint8_t)(LO_BYTE(base)) + (uint8_t)(mem_rd8(data_seg, (uint16_t)(base - 0x60EEU))) + carry_bit);
    SET_LO(base, (uint8_t)(LO_BYTE(base)) + (uint8_t)(mem_rd8(data_seg, (uint16_t)(base - 0x60EEU))) + carry_bit);
    SET_LO(base, (uint8_t)(LO_BYTE(base)) + (uint8_t)(mem_rd8(data_seg, (uint16_t)(base - 0x4FEEU))) + carry_bit);
L_116C:
    mem_wr16(data_seg, (uint16_t)(dst_off - 0x75EFU), (uint16_t)((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off - 0x75EFU))) + (uint16_t)(base) + carry_bit));
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(dst_off) + carry_bit);
    if ((uint16_t)(dst_off) == 0U) goto L_116C;
    acc = hpgl_handle_operation(mode_arg, flags_arg, entry_off, 0xB223U);
L_1182:
L_1185:
    src_off = (uint16_t)(acc);
    goto L_129F;
L_118A:
    acc = hpgl_exec_routine_init(mode_arg, flags_arg, entry_off, loop_idx);
    goto L_1182;
L_119D:
    acc = hpgl_exec_routine_reset(mode_arg, flags_arg, entry_off, loop_idx);
    goto L_1182;
L_11B0:
    acc = hpgl_pu48_pr0(mode_arg, flags_arg, entry_off);
    goto L_1182;
L_11C3:
    acc = hpgl_exec_routine(mode_arg, flags_arg, idx_arg, val_arg);
    goto L_1182;
L_11D6:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    if ((uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U))) == (uint16_t)(0U)) goto L_11F2;
    acc = common_rom_f117_05cb_fn(mem_rd16(data_seg, (uint16_t)(dst_off + 0x4U)));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(hi_word);
    goto L_120D;
L_11F2:
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    SET_LO(acc, mem_rd8(data_seg, (uint16_t)(dst_off + 0xCU)));
    SET_HI(acc, 0U);
    acc = (uint16_t)(2U);
    acc = trampoline_b1_aae8_0009(acc, acc, acc, acc, stack_seg);
L_120D:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xDU)));
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFU));
    if ((uint16_t)(acc) > (uint16_t)(2U)) goto L_1238;
    acc = (uint16_t)((uint16_t)(acc) << ((1U) & 0x1FU));
    base = (uint16_t)(acc);
    switch (acc >> 1U) {
        case 0U: goto L_1238;
        case 1U: goto L_1231;
        case 2U: goto L_122A;
        default: break;
    }
    mem_wr16(stack_seg, (uint16_t)(frame_bp + src_off), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + src_off))) ^ (uint16_t)(hi_word)));
    SET_LO(hi_word, (uint8_t)(LO_BYTE(hi_word)) - (uint8_t)(mem_rd8(stack_seg, (uint16_t)(frame_bp + src_off))));
L_122A:
    tmp_word = (uint16_t)(3U);
    goto L_123D;
L_1231:
    tmp_word = (uint16_t)(4U);
    goto L_123D;
L_1238:
    tmp_word = (uint16_t)(2U);
L_123D:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_off + 0xAU)));
    if ((uint16_t)(acc) == (uint16_t)(0x1EU)) goto L_1271;
    if ((uint16_t)(acc) != (uint16_t)(0x1FU)) goto L_129F;
    acc = (uint16_t)(idx_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(6U));
    acc = hpgl_pen_up_abs_cmd(mode_arg, flags_arg, acc, val_arg, state_val, cur_val, tmp_word);
L_126B:
    goto L_1185;
L_1271:
    acc = (uint16_t)(idx_arg);
    acc = (uint16_t)((uint16_t)(acc) + (uint16_t)(6U));
    acc = hpgl_calc_fpu_value(mode_arg, flags_arg, acc, val_arg, state_val);
    goto L_126B;
L_1291:
    dst_off = (uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp + 0xEU)));
    data_seg = mem_rd16(stack_seg, (uint16_t)((uint16_t)(frame_bp + 0xEU) + 2U));
    acc = common_rom_eeb5_00be_fn(mem_rd16(data_seg, (uint16_t)(dst_off + 0x2U)));
L_129F:
    acc = hpgl_process_entry(idx_arg);
    if ((uint16_t)(src_off) == (uint16_t)(0U)) goto L_12D5;
    dst_off = (uint16_t)(src_off);
    dst_off = (uint16_t)((uint16_t)(dst_off) + (uint16_t)(mode_arg));
    data_seg = (uint16_t)(flags_arg);
    mem_wr8(data_seg, dst_off, (uint8_t)(0xAU));
    acc = (uint16_t)(1U);
    acc = (uint16_t)(src_off);
    acc = (uint16_t)((uint16_t)(acc) + 1U);
    base = (uint16_t)(mem_rd16(0xB223U, 0x1504U));
    extra_seg = mem_rd16(0xB223U, (uint16_t)(0x1504U + 2U));
    acc = indirect_call_far((uint32_t)(mem_rd16(extra_seg, base)), mode_arg, flags_arg, acc, acc);
L_12D5:
    return acc;
}

/**
 * @brief Hpgl vector plotter: Wait for and process VRTX queue message
 * @address B223:12DB (phys 0xB350B, 457 bytes)
 */
uint16_t hpgl_wait_queue_msg(uint16_t mode_arg)
{
    uint16_t acc = 0U;
    uint16_t hi_word = 0U;
    uint16_t dst_off = 0U;
    uint16_t data_seg = 0xB223U;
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

    acc = (uint16_t)(mode_arg);
    acc = (uint16_t)((uint16_t)(acc) & (uint16_t)(0xFU));
    loop_idx = (uint16_t)(acc);
    if ((uint16_t)(loop_idx) != (uint16_t)(6U)) goto L_131D;
    dst_off = (uint16_t)(mem_rd16(0xB223U, 0x151AU));
    data_seg = mem_rd16(0xB223U, (uint16_t)(0x151AU + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, dst_off));
    state_val = (uint16_t)(acc);
    cur_val = (uint16_t)(4U);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(6U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&state_val);
    dst_off = (uint16_t)(mem_rd16(0xB223U, 0x151EU));
    data_seg = mem_rd16(0xB223U, (uint16_t)(0x151EU + 2U));
    acc = ipc_send_msg(mem_rd16(data_seg, dst_off), acc, stack_seg, acc, acc);
L_131D:
    acc = common_rom_eeb5_008b_fn();
    tmp_word = (uint16_t)(acc);
    acc = common_rom_f1d1_0046_fn();
    field_off = (uint16_t)((uint16_t)(field_off) & (uint16_t)(0xF000U));
    field_off = (uint16_t)((uint16_t)(field_off) | (uint16_t)(0x34U));
    mem_wr16(stack_seg, (uint16_t)(frame_bp - 0x47U), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x47U))) & (uint16_t)(0xFF0FU)));
    mem_wr16(stack_seg, (uint16_t)(frame_bp - 0x47U), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x47U))) | (uint16_t)(0x80U)));
    entry_off = (uint16_t)(0U);
    work_word = (uint16_t)(0U);
    saved_val = (uint16_t)(1U);
L_134D:
    acc = (uint16_t)((uint16_t)(uintptr_t)&entry_off);
    acc = (uint16_t)((uint16_t)(uintptr_t)&work_word);
    acc = (uint16_t)(1U);
    acc = common_rom_eeb5_00ef_fn(acc, acc, acc, stack_seg, acc, stack_seg);
    entry_seg = (uint16_t)(acc);
    if ((uint16_t)(acc) != (uint16_t)(0xFFFFU)) goto L_136F;
    goto L_1446;
L_136F:
    acc = (uint16_t)((uint16_t)(uintptr_t)&match_flag);
    acc = (uint16_t)(1U);
    acc = (uint16_t)(5U);
    acc = trampoline_b1_aae8_0009(acc, acc, entry_seg, acc, stack_seg);
    if ((uint16_t)(match_flag) == (uint16_t)(3U)) goto L_134D;
    acc = (uint16_t)((uint16_t)(uintptr_t)&next_idx);
    acc = (uint16_t)(4U);
    acc = (uint16_t)(2U);
    acc = trampoline_b1_aae8_0009(acc, acc, entry_seg, acc, stack_seg);
    acc = (uint16_t)((uint16_t)(uintptr_t)&byte_val);
    acc = (uint16_t)(0x2BU);
    acc = (uint16_t)(2U);
    acc = trampoline_b1_aae8_0009(acc, acc, entry_seg, acc, stack_seg);
    acc = (uint16_t)(0x17U);
    acc = (uint16_t)((uint16_t)(uintptr_t)&retry_cnt);
    acc = memcpy_words(acc, stack_seg, byte_val, field_seg, acc);
    acc = (uint16_t)(0xFFFFU);
    acc = common_rom_f117_0367_fn(next_idx, acc);
    active_id = (uint16_t)(acc);
    if ((int16_t)(acc) < (int16_t)(0U)) goto L_13EF;
    acc = (uint16_t)(1U);
    goto L_13F1;
L_13EF:
    acc = (uint16_t)(0U);
L_13F1:
    res_code = (uint16_t)(acc);
    if ((uint16_t)(acc) == (uint16_t)(0U)) goto L_142D;
    acc = (uint16_t)((uint16_t)(uintptr_t)&bound_val);
    acc = (uint16_t)(2U);
    acc = trampoline_b1_aae8_0009(acc, acc, entry_seg, acc, stack_seg);
    acc = common_rom_f117_05cb_fn(active_id);
    acc = memcpy_words(acc, hi_word, bound_val, delta_val, next_idx);
    goto L_1432;
L_142D:
    saved_val = (uint16_t)(0U);
L_1432:
    acc = (uint16_t)((uint16_t)(uintptr_t)&field_off);
    acc = (uint16_t)(4U);
    acc = hc_page_dispatch_ipc_event(acc, acc, stack_seg);
    goto L_134D;
L_1446:
    if ((uint16_t)(saved_val) == (uint16_t)(0U)) goto L_1459;
    acc = common_rom_eeb5_00be_fn(tmp_word);
    goto L_1484;
L_1459:
    mem_wr16(stack_seg, (uint16_t)(frame_bp - 0x51U), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x51U))) & (uint16_t)(0xFF0FU)));
    mem_wr16(stack_seg, (uint16_t)(frame_bp - 0x51U), (uint16_t)((uint16_t)(mem_rd16(stack_seg, (uint16_t)(frame_bp - 0x51U))) | (uint16_t)(0x90U)));
    bound_val = (uint16_t)((uint16_t)(bound_val) & (uint16_t)(0xF000U));
    bound_val = (uint16_t)((uint16_t)(bound_val) | (uint16_t)(4U));
    acc = (uint16_t)(tmp_word);
    delta_val = (uint16_t)(acc);
    acc = (uint16_t)((uint16_t)(uintptr_t)&bound_val);
    acc = (uint16_t)(4U);
    acc = hc_page_dispatch_ipc_event(acc, acc, stack_seg);
L_1484:
    acc = common_rom_f1d1_006c_fn();
    if ((uint16_t)(loop_idx) != (uint16_t)(6U)) goto L_149E;
    dst_off = (uint16_t)(mem_rd16(0xB223U, 0x151AU));
    data_seg = mem_rd16(0xB223U, (uint16_t)(0x151AU + 2U));
    acc = vrtx_qwait(mem_rd16(data_seg, dst_off));
L_149E:
    (void)cur_val;
    (void)res_code;
    return acc;
}
