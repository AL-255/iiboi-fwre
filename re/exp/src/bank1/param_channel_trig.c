/**
 * @file param_channel_trig.c
 * @brief Tektronix 11801 Executive Processor — Bank 1: Channel, Trigger, Waveform Store & Math Expression Parameter Classes 2, 3, 4, 6, 8, 9 (A006..A4AA).
 *
 * Physical ROM Region : 0xA0060 .. 0xA49C6 (86 functions)
 * Architecture        : Intel 80286 Real Mode + Intel 80287 FPU
 * Compiler            : Intel iC-86 (large memory model)
 */

#include "bank1_internal.h"
/* ============================================================================
 * A006:0000 (phys 0xA0060..0xA0268, size=521B)
 * Parameter DB Class 2 (channel_cfg) GET handler
 * ============================================================================ */
uint16_t param_channel_cfg_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA006U, ext_seg = 0xA006U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)val_off; (void)val_seg;
    acc = channel_cfg_eval(attr_id, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_001f; }
    goto L_0203;
L_001f:;
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x31U)) { goto L_002a; }
    goto L_0203;
L_002a:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0097;
    case 1U: goto L_00a6;
    case 2U: goto L_00e2;
    case 3U: goto L_00bc;
    case 4U: goto L_00c8;
    case 5U: goto L_00d6;
    case 6U: goto L_00f6;
    case 7U: goto L_0112;
    case 8U: goto L_0104;
    case 9U: goto L_0147;
    case 10U: goto L_0154;
    case 11U: goto L_0203;
    case 12U: goto L_018d;
    case 13U: goto L_018d;
    case 14U: goto L_018d;
    case 15U: goto L_018d;
    case 16U: goto L_018d;
    case 17U: goto L_018d;
    case 18U: goto L_018d;
    case 19U: goto L_018d;
    case 20U: goto L_01a5;
    case 21U: goto L_01a5;
    case 22U: goto L_01a5;
    case 23U: goto L_01a5;
    case 24U: goto L_01a5;
    case 25U: goto L_01a5;
    case 26U: goto L_01a5;
    case 27U: goto L_01a5;
    case 28U: goto L_01bd;
    case 29U: goto L_01bd;
    case 30U: goto L_01bd;
    case 31U: goto L_01bd;
    case 32U: goto L_01bd;
    case 33U: goto L_01bd;
    case 34U: goto L_01bd;
    case 35U: goto L_01bd;
    case 36U: goto L_01d5;
    case 37U: goto L_00ea;
    case 38U: goto L_0120;
    case 39U: goto L_012d;
    case 40U: goto L_0203;
    case 41U: goto L_01db;
    case 42U: goto L_01e8;
    case 43U: goto L_01f0;
    case 44U: goto L_00b0;
    case 45U: goto L_013a;
    case 46U: goto L_0159;
    case 47U: goto L_0166;
    case 48U: goto L_0173;
    case 49U: goto L_0180;
    default: break;
    }
L_0097:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x4c)));
L_00a1:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_0203;
L_00a6:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 4)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg + 4) + 2U));
    goto L_01f6;
L_00b0:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
L_00b3:;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    goto L_01fb;
L_00bc:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x52)));
    goto L_00a1;
L_00c8:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    src_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    ext_seg = mem_rd16(data_seg, (uint16_t)((dst_reg) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 8)));
    goto L_00a1;
L_00d6:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x54)));
    goto L_00a1;
L_00e2:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    goto L_00b3;
L_00ea:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x56)));
    goto L_00a1;
L_00f6:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    src_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    ext_seg = mem_rd16(data_seg, (uint16_t)((dst_reg) + 2U));
L_00fb:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x10)));
    goto L_00a1;
L_0104:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    src_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    ext_seg = mem_rd16(data_seg, (uint16_t)((dst_reg) + 2U));
L_0109:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xc)));
    goto L_00a1;
L_0112:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    src_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    ext_seg = mem_rd16(data_seg, (uint16_t)((dst_reg) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xa)));
    goto L_00a1;
L_0120:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x4e)));
    goto L_00a1;
L_012d:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x50)));
    goto L_00a1;
L_013a:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x5a)));
    goto L_00a1;
L_0147:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xe)));
    goto L_00a1;
L_0154:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    goto L_00fb;
L_0159:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
L_015c:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x12)));
    goto L_00a1;
L_0166:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x14)));
    goto L_00a1;
L_0173:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x16)));
    goto L_00a1;
L_0180:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x18)));
    goto L_00a1;
L_018d:;
    src_reg = (uint16_t)(obj_id);
    src_reg = (uint16_t)((src_reg) - (0xCU));
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)((src_reg) + (slot_idx));
    ext_seg = (uint16_t)(status);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x1c)));
    goto L_00a1;
L_01a5:;
    src_reg = (uint16_t)(obj_id);
    src_reg = (uint16_t)((src_reg) - (0x14U));
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)((src_reg) + (slot_idx));
    ext_seg = (uint16_t)(status);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x2c)));
    goto L_00a1;
L_01bd:;
    src_reg = (uint16_t)(obj_id);
    src_reg = (uint16_t)((src_reg) - (0x1CU));
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)((src_reg) + (slot_idx));
    ext_seg = (uint16_t)(status);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x3c)));
    goto L_00a1;
L_01d5:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    goto L_0109;
L_01db:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x58)));
    goto L_00a1;
L_01e8:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    src_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    ext_seg = mem_rd16(data_seg, (uint16_t)((dst_reg) + 2U));
    goto L_015c;
L_01f0:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
L_01f6:;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
L_01fb:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
L_0203:;
    return acc;
}

/* ============================================================================
 * A006:0209 (phys 0xA0269..0xA02B4, size=76B)
 * Channel configuration class (Class 2): process
 * ============================================================================ */
uint16_t channel_cfg_process(uint16_t chan_id, uint16_t item_idx, uint16_t val_off, uint16_t val_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA006U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)val_off; (void)val_seg;
    acc = channel_cfg_eval(chan_id, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_024f; }
    acc = (uint16_t)(item_idx);
    if ((acc) == (0x1U)) { goto L_0234; }
    if ((acc) == (0x4U)) { goto L_023c; }
    goto L_024f;
L_0234:;
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    goto L_0244;
L_023c:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
L_0244:;
    acc = (uint16_t)((acc) + (0x8U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
L_024f:;
    return acc;
}

/* ============================================================================
 * A006:0255 (phys 0xA02B5..0xA0769, size=1205B)
 * Parameter DB Class 2 (channel_cfg) SET handler
 * ============================================================================ */
uint16_t param_channel_cfg_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t attr_val = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA006U, ext_seg = 0xA006U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)val_off; (void)val_seg; (void)chan_idx; (void)rec_off; (void)rec_seg; (void)step_cnt;
    src_reg = (uint16_t)(attr_id);
    acc = param_trace_desc_get(src_reg, 0x1U, frame_bp - 0x10, 0x1130U);
    acc = channel_cfg_eval(src_reg, frame_bp - 0xe, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0287; }
    goto L_0704;
L_0287:;
    acc = rom_display_lock_update(0U);
    flags = (uint16_t)(0x1U);
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x31U)) { goto L_029c; }
    goto L_0682;
L_029c:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0309;
    case 1U: goto L_0682;
    case 2U: goto L_0682;
    case 3U: goto L_031d;
    case 4U: goto L_03a3;
    case 5U: goto L_0452;
    case 6U: goto L_0682;
    case 7U: goto L_04ff;
    case 8U: goto L_0480;
    case 9U: goto L_0513;
    case 10U: goto L_0522;
    case 11U: goto L_0682;
    case 12U: goto L_056d;
    case 13U: goto L_056d;
    case 14U: goto L_056d;
    case 15U: goto L_056d;
    case 16U: goto L_056d;
    case 17U: goto L_056d;
    case 18U: goto L_056d;
    case 19U: goto L_056d;
    case 20U: goto L_0587;
    case 21U: goto L_0587;
    case 22U: goto L_0587;
    case 23U: goto L_0587;
    case 24U: goto L_0587;
    case 25U: goto L_0587;
    case 26U: goto L_0587;
    case 27U: goto L_0587;
    case 28U: goto L_05cc;
    case 29U: goto L_05cc;
    case 30U: goto L_05cc;
    case 31U: goto L_05cc;
    case 32U: goto L_05cc;
    case 33U: goto L_05cc;
    case 34U: goto L_05cc;
    case 35U: goto L_05cc;
    case 36U: goto L_05e6;
    case 37U: goto L_04bb;
    case 38U: goto L_04ac;
    case 39U: goto L_0682;
    case 40U: goto L_0634;
    case 41U: goto L_0676;
    case 42U: goto L_0617;
    case 43U: goto L_0682;
    case 44U: goto L_0376;
    case 45U: goto L_049d;
    case 46U: goto L_0531;
    case 47U: goto L_0540;
    case 48U: goto L_054f;
    case 49U: goto L_055e;
    default: break;
    }
L_0309:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x4c), (uint16_t)(acc));
L_0315:;
    flags = (uint16_t)(0x0U);
    goto L_0682;
L_031d:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x52), (uint16_t)(acc));
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x52))) < (int16_t)(0x0U)) { goto L_0315; }
    acc = rom_sub_F117_05CB(1U, acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(data_reg));
    acc = (uint16_t)(tmp_val);
    data_reg = (uint16_t)(cur_val);
    acc = (uint16_t)((acc) + (0x8U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(data_reg));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    rec_seg = (uint16_t)(acc);
    rec_off = (uint16_t)(data_reg);
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (mem_rd16(ext_seg, (uint16_t)(base_reg + 8))));
    data_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg + 0xa)));
L_036b:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x1a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x1a) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(data_reg));
    goto L_0315;
L_0376:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(data_reg));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    rec_seg = (uint16_t)(acc);
    rec_off = (uint16_t)(data_reg);
    base_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    ext_seg = mem_rd16(data_seg, (uint16_t)((dst_reg + 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (mem_rd16(ext_seg, (uint16_t)(base_reg))));
    data_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg + 2)));
    goto L_036b;
L_03a3:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    rec_seg = (uint16_t)(acc);
    rec_off = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x1a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x1a) + 2U));
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(acc));
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((base_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    { int16_t divisor = (int16_t)(mem_rd16(0xA006U, (uint16_t)(0x1032))); if (divisor != 0) { int32_t numer = ((int32_t)(int16_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    slot_idx = (uint16_t)(acc);
    flags = (uint16_t)((flags) | (0x2U));
    if ((limit_val) != (0x0U)) { goto L_03f9; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    rec_seg = (uint16_t)(acc);
    rec_off = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((base_reg) + 2U));
    acc = (uint16_t)(slot_idx);
L_03ee:;
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x1a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x1a) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xe), (uint16_t)(acc));
    goto L_042f;
L_03f9:;
    if ((limit_val) != (0x1U)) { goto L_0418; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    rec_seg = (uint16_t)(acc);
    rec_off = (uint16_t)(data_reg);
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((base_reg) + 2U));
    acc = (uint16_t)(0x1U);
    goto L_03ee;
L_0418:;
    if ((limit_val) != (0x3U)) { goto L_042f; }
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((base_reg) + 2U));
    acc = (uint16_t)(slot_idx);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xe), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(0x1U));
L_042f:;
    acc = param_wfm_attr_get(src_reg, 0x8U, frame_bp - 0x14, 0x1130U);
    if ((attr_val) == (0x2U)) { goto L_044a; }
    goto L_0682;
L_044a:;
    flags = (uint16_t)((flags) | (0x4U));
    goto L_0682;
L_0452:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x54), (uint16_t)(acc));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x54))) != (0x0U)) { goto L_0472; }
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((base_reg) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10))) | (0x1U)));
    goto L_0682;
L_0472:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((base_reg) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10))) & (0xFFFEU)));
    goto L_0682;
L_0480:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    rec_seg = (uint16_t)(acc);
    rec_off = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x1a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x1a) + 2U));
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(acc));
    goto L_0682;
L_049d:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x5a), (uint16_t)(acc));
    goto L_0682;
L_04ac:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x4e), (uint16_t)(acc));
    goto L_0682;
L_04bb:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x56), (uint16_t)(acc));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x56))) != (0x0U)) { goto L_04e9; }
    if ((limit_val) == (0x1U)) { goto L_04de; }
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((base_reg) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10))) | (0x2U)));
L_04de:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x50), (uint16_t)(0x1U));
    goto L_0682;
L_04e9:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((base_reg) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10))) & (0xFFFDU)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x50), (uint16_t)(0x0U));
    goto L_0682;
L_04ff:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    base_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    ext_seg = mem_rd16(data_seg, (uint16_t)((dst_reg) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)((acc) | (0x1U));
    mem_wr16(ext_seg, (uint16_t)(base_reg + 0xa), (uint16_t)(acc));
    goto L_0682;
L_0513:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xe), (uint16_t)(acc));
    goto L_0682;
L_0522:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(acc));
    goto L_0682;
L_0531:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x12), (uint16_t)(acc));
    goto L_0682;
L_0540:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x14), (uint16_t)(acc));
    goto L_0682;
L_054f:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x16), (uint16_t)(acc));
    goto L_0682;
L_055e:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x18), (uint16_t)(acc));
    goto L_0682;
L_056d:;
    dst_reg = (uint16_t)(obj_id);
    dst_reg = (uint16_t)((dst_reg) - (0xCU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (tmp_val));
    data_seg = (uint16_t)(cur_val);
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1c), (uint16_t)(acc));
    goto L_0682;
L_0587:;
    dst_reg = (uint16_t)(obj_id);
    dst_reg = (uint16_t)((dst_reg) - (0x14U));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (tmp_val));
    data_seg = (uint16_t)(cur_val);
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x2c), (uint16_t)(acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg))) <= (int16_t)(0x0U)) { goto L_05ba; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)));
    if ((int16_t)(acc) < (int16_t)(0x8U)) { goto L_05b4; }
    goto L_0682;
L_05b4:;
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1a), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a))) + 1U));
    goto L_0682;
L_05ba:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a))) > (int16_t)(0x0U)) { goto L_05c6; }
    goto L_0682;
L_05c6:;
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1a), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a))) - 1U));
    goto L_0682;
L_05cc:;
    dst_reg = (uint16_t)(obj_id);
    dst_reg = (uint16_t)((dst_reg) - (0x1CU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (tmp_val));
    data_seg = (uint16_t)(cur_val);
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x3c), (uint16_t)(acc));
    goto L_0682;
L_05e6:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    rec_seg = (uint16_t)(acc);
    rec_off = (uint16_t)(data_reg);
    base_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    ext_seg = mem_rd16(data_seg, (uint16_t)((dst_reg + 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (mem_rd16(ext_seg, (uint16_t)(base_reg))));
    data_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg + 2)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x1a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x1a) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(data_reg));
    goto L_0682;
L_0617:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    rec_seg = (uint16_t)(acc);
    rec_off = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x1a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x1a) + 2U));
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x12), (uint16_t)(acc));
    goto L_0315;
L_0634:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg + 4)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((base_reg + 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)((acc) | (mem_rd16(data_seg, (uint16_t)(dst_reg + 2))));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0682; }
    acc = param_trace_desc_get(src_reg, 0x27U, frame_bp - 4, 0x1130U);
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg + 4)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((base_reg + 4) + 2U));
    acc = rom_sub_F7DA_0028(4U, mem_rd16(data_seg, (uint16_t)(dst_reg)), mem_rd16(data_seg, (uint16_t)(dst_reg + 2)), status, 0x8000U);
    flags = (uint16_t)(0x2U);
    goto L_0682;
L_0676:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x58), (uint16_t)(acc));
L_0682:;
    if (((flags) & (0x2U)) != (0U)) { goto L_0696; }
    if ((limit_val) != (0x3U)) { goto L_06b7; }
    if (((flags) & (0x1U)) == (0U)) { goto L_06b7; }
L_0696:;
    chan_idx = (uint16_t)(0x13U);
    rec_off = (uint16_t)(src_reg);
    acc = rom_ipc_send(5U, 0xF004U, frame_bp - 0x20, 0x1130U, 0xAU, 0x1U);
L_06b7:;
    if (((flags) & (0x4U)) == (0U)) { goto L_06ec; }
    step_cnt = (uint16_t)(0x2U);
    acc = param_wfm_attr_set(src_reg, 0x4U, frame_bp - 0x12, 0x1130U);
    step_cnt = (uint16_t)(0x0U);
    acc = param_wfm_attr_set(src_reg, 0x2U, frame_bp - 0x12, 0x1130U);
L_06ec:;
    if (((flags) & (0x1U)) == (0U)) { goto L_06ff; }
    acc = channel_cfg_process_3(src_reg, 0U);
L_06ff:;
    acc = rom_display_unlock_update(0U);
L_0704:;
    return acc;
}

/* ============================================================================
 * A006:070A (phys 0xA076A..0xA07B3, size=74B)
 * Channel configuration class (Class 2): eval
 * ============================================================================ */
uint16_t channel_cfg_eval(uint16_t chan_id, uint16_t item_idx, uint16_t val_off)
{
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA006U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)item_idx; (void)val_off;
    src_reg = (uint16_t)(chan_id);
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_074e; }
    if ((int16_t)(src_reg) > (int16_t)(0x8U)) { goto L_074e; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA006U, (uint16_t)(0x1034))));
    data_seg = (uint16_t)(mem_rd16(0xA006U, (uint16_t)(0x1036)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0x1U)) { goto L_074e; }
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA006U, (uint16_t)(0x103c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xA006U, (uint16_t)(0x1038))));
    data_reg = (uint16_t)(mem_rd16(0xA006U, (uint16_t)(0x103a)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
    acc = (uint16_t)(0x1U);
    goto L_0750;
L_074e:;
    acc = (uint16_t)((acc) - (acc));
L_0750:;
    return acc;
}

/* ============================================================================
 * A006:0754 (phys 0xA07B4..0xA0811, size=94B)
 * Channel configuration class (Class 2): process
 * ============================================================================ */
uint16_t channel_cfg_process_2(uint16_t chan_id, uint16_t item_idx, uint16_t val_off, uint16_t val_seg, uint16_t mode)
{
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA006U, ext_seg = 0xA006U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)item_idx; (void)val_off; (void)val_seg; (void)mode;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    src_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)(chan_id);
    if ((acc) == (0x9U)) { goto L_076e; }
    src_reg = (uint16_t)(0xFFFFU);
    goto L_0791;
L_076e:;
    acc = channel_cfg_eval(src_reg, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_078e; }
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)));
    if ((acc) == (mem_rd16(ext_seg, (uint16_t)(base_reg)))) { goto L_0791; }
L_078e:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_076e;
L_0791:;
    if ((src_reg) != (0x8U)) { goto L_07a2; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    acc = (uint16_t)(0xFFFFU);
    goto L_07ac;
L_07a2:;
    acc = (uint16_t)(src_reg);
    acc = (uint16_t)((acc) + 1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = (uint16_t)(src_reg);
L_07ac:;
    return acc;
}

/* ============================================================================
 * A006:07B2 (phys 0xA0812..0xA09B1, size=416B)
 * Channel configuration class (Class 2): query_param
 * ============================================================================ */
uint16_t channel_cfg_query_param(uint16_t chan_id, uint16_t item_idx)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA006U, ext_seg = 0xA006U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)limit_val; (void)step_cnt;
    src_reg = (uint16_t)(chan_id);
    status = (uint16_t)(0xFFFFU);
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_07c9; }
    goto L_094c;
L_07c9:;
    if ((int16_t)(src_reg) < (int16_t)(0x8U)) { goto L_07d1; }
    goto L_094c;
L_07d1:;
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA006U, (uint16_t)(0x1034))));
    data_seg = (uint16_t)(mem_rd16(0xA006U, (uint16_t)(0x1036)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (item_idx)) { goto L_07e9; }
    goto L_0949;
L_07e9:;
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA006U, (uint16_t)(0x1034))));
    acc = (uint16_t)(item_idx);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    status = (uint16_t)(0x1U);
    if ((item_idx) == (0x1U)) { goto L_0805; }
    goto L_0949;
L_0805:;
    acc = channel_cfg_eval(src_reg, frame_bp - 8, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_081a; }
    goto L_0949;
L_081a:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x4c), (uint16_t)(src_reg));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x52), (uint16_t)(0xFFFFU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(0x0U));
    acc = (uint16_t)(tmp_val);
    data_reg = (uint16_t)(cur_val);
    acc = (uint16_t)((acc) + (0x8U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(data_reg));
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((base_reg) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(0x400U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    step_cnt = (uint16_t)(acc);
    limit_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((base_reg) + 2U));
    acc = (uint16_t)(0x2U);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xc) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xe), (uint16_t)(acc));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((base_reg) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x12), (uint16_t)(0x0U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x54), (uint16_t)(0x0U));
    acc = (uint16_t)(tmp_val);
    acc = (uint16_t)((acc) + (0x56U));
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x25U, 0x1U, 0U, acc); /* param_db_get */
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x56))) != (0x0U)) { goto L_08b6; }
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((base_reg) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(0x3U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x50), (uint16_t)(0x1U));
    goto L_08c9;
L_08b6:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((base_reg) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(0x1U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x50), (uint16_t)(0x0U));
L_08c9:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x5a), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x4e), (uint16_t)(0x1U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xe), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(0x8U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x12), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x14), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x16), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x18), (uint16_t)(0xFU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1a), (uint16_t)(0x0U));
    slot_idx = (uint16_t)(0x0U);
L_08fe:;
    if ((int16_t)(slot_idx) >= (int16_t)(0x8U)) { goto L_0933; }
    dst_reg = (uint16_t)(slot_idx);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (tmp_val));
    data_seg = (uint16_t)(cur_val);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1c), (uint16_t)(0x0U));
    dst_reg = (uint16_t)(slot_idx);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (tmp_val));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x2c), (uint16_t)(0x0U));
    dst_reg = (uint16_t)(slot_idx);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (tmp_val));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x3c), (uint16_t)(0xFU));
    slot_idx = (uint16_t)((slot_idx) + 1U);
    goto L_08fe;
L_0933:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x58), (uint16_t)(0x0U));
    acc = channel_cfg_copy_buf(src_reg);
L_0949:;
    acc = (uint16_t)(status);
L_094c:;
    return acc;
}

/* ============================================================================
 * A006:0952 (phys 0xA09B2..0xA0A09, size=88B)
 * Channel configuration class (Class 2): eval
 * ============================================================================ */
uint16_t channel_cfg_eval_2(void)
{
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0xA006U;
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_0959:;
    if ((int16_t)(src_reg) >= (int16_t)(0x8U)) { goto L_099c; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA006U, (uint16_t)(0x1034))));
    data_seg = (uint16_t)(mem_rd16(0xA006U, (uint16_t)(0x1036)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA006U, (uint16_t)(0x103c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA006U, (uint16_t)(0x1038))));
    data_seg = (uint16_t)(mem_rd16(0xA006U, (uint16_t)(0x103a)));
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA006U, (uint16_t)(0x1042))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xA006U, (uint16_t)(0x103e))));
    data_reg = (uint16_t)(mem_rd16(0xA006U, (uint16_t)(0x1040)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0959;
L_099c:;
    mem_wr16(0x200BU, 0x034CU, (uint16_t)(0x1U));
    return acc;
}

/* ============================================================================
 * A006:09AA (phys 0xA0A0A..0xA0A90, size=135B)
 * Channel configuration class (Class 2): eval
 * ============================================================================ */
uint16_t channel_cfg_eval_3(void)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA006U, ext_seg = 0xA006U;
    (void)cur_val; (void)slot_idx; (void)status; (void)tmp_val;
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_09b4:;
    if ((int16_t)(src_reg) >= (int16_t)(0x8U)) { goto L_0a2b; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA006U, (uint16_t)(0x1034))));
    data_seg = (uint16_t)(mem_rd16(0xA006U, (uint16_t)(0x1036)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0x1U)) { goto L_0a28; }
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA006U, (uint16_t)(0x103c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xA006U, (uint16_t)(0x1038))));
    data_reg = (uint16_t)(mem_rd16(0xA006U, (uint16_t)(0x103a)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x52))) < (int16_t)(0x0U)) { goto L_0a02; }
    acc = rom_sub_F117_05CB(1U, mem_rd16(data_seg, (uint16_t)(dst_reg + 0x52)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(data_reg));
L_0a02:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    base_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    ext_seg = mem_rd16(data_seg, (uint16_t)((dst_reg + 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (mem_rd16(ext_seg, (uint16_t)(base_reg))));
    data_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg + 2)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(data_reg));
L_0a28:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_09b4;
L_0a2b:;
    return acc;
}

/* ============================================================================
 * A006:0A31 (phys 0xA0A91..0xA0AB7, size=39B)
 * Channel configuration class (Class 2): process
 * ============================================================================ */
uint16_t channel_cfg_process_3(uint16_t chan_id, uint16_t item_idx)
{
    uint16_t acc = 0U, src_reg = 0U, frame_bp = 0U;
    (void)item_idx;
    acc = channel_cfg_copy_buf(chan_id);
    acc = param_wfm_attr_set(src_reg, 0x2U, frame_bp + 0xc, 0x1130U);
    return acc;
}

/* ============================================================================
 * A006:0A58 (phys 0xA0AB8..0xA0E2A, size=883B)
 * Channel configuration class (Class 2): copy_buf
 * ============================================================================ */
uint16_t channel_cfg_copy_buf(uint16_t chan_id)
{
    uint16_t attr_val = 0U;
    uint16_t cfg_word = 0U;
    uint16_t chan_idx = 0U;
    uint16_t col_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t dst_idx = 0U;
    uint16_t entry_id = 0U;
    uint16_t err_code = 0U;
    uint16_t flags = 0U;
    uint16_t hdr_word = 0U;
    uint16_t limit_val = 0U;
    uint16_t mask_bits = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t row_idx = 0U;
    uint16_t slot_idx = 0U;
    uint16_t src_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tag_val = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA006U, ext_seg = 0xA006U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)cfg_word; (void)col_idx; (void)dst_idx; (void)entry_id; (void)hdr_word; (void)limit_val; (void)range_hi; (void)row_idx; (void)src_idx; (void)step_cnt; (void)tag_val;
    acc = channel_cfg_eval(chan_id, frame_bp - 8, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0a77; }
    goto L_0dc5;
L_0a77:;
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x2887U, 0x0006U), 0x1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    step_cnt = (uint16_t)(acc);
    limit_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xc) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    flags = (uint16_t)(acc);
    acc = param_trace_desc_get(chan_id, 0x1U, frame_bp - 0xe, 0x1130U);
    acc = rom_fill_invalid_wfm(4U, frame_bp - 0x48, 0x1130U, 0U, 0x19U);
    acc = (uint16_t)(chan_id);
    src_idx = (uint16_t)((uint8_t)(acc & 0xFFU));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)));
    acc = (uint16_t)((acc) & (0xFU));
    mask_bits = (uint16_t)((mask_bits) & (0xFFF0U));
    mask_bits = (uint16_t)((mask_bits) | (acc));
    col_idx = (uint16_t)(0xF00BU);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xc) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)));
    entry_id = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)));
    cfg_word = (uint16_t)(acc);
    if ((attr_val) == (0x0U)) { goto L_0afd; }
    goto L_0d0b;
L_0afd:;
    acc = (uint16_t)(0xF004U);
    row_idx = (uint16_t)(acc);
    hdr_word = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    rec_off = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    chan_idx = (uint16_t)(acc);
    acc = (uint16_t)(flags);
    { int16_t divisor = (int16_t)(rec_off); if (divisor != 0) { int32_t numer = ((int32_t)(int16_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    rec_seg = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0xA006U, (uint16_t)(0x104c)));
    data_reg = (uint16_t)(mem_rd16(0xA006U, (uint16_t)(0x104e)));
    mem_wr16(0x200BU, 0x043CU, (uint16_t)(acc));
    mem_wr16(0x200BU, 0x043EU, (uint16_t)(data_reg));
    acc = (uint16_t)(mem_rd16(0xA006U, (uint16_t)(0x104c)));
    data_reg = (uint16_t)(mem_rd16(0xA006U, (uint16_t)(0x104e)));
    acc = (uint16_t)((acc) + (0xEU));
    mem_wr16(0x200BU, 0x0440U, (uint16_t)(acc));
    mem_wr16(0x200BU, 0x0442U, (uint16_t)(data_reg));
    mem_wr16(0x200BU, 0x0444U, (uint16_t)(0x2U));
    base_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    ext_seg = mem_rd16(data_seg, (uint16_t)((dst_reg) + 2U));
    acc = (uint16_t)(mem_rd16(0x200BU, 0x0440U));
    data_reg = (uint16_t)(mem_rd16(0x200BU, 0x0442U));
    mem_wr16(ext_seg, (uint16_t)(base_reg + 6), (uint16_t)(acc));
    mem_wr16(ext_seg, (uint16_t)(base_reg + 8), (uint16_t)(data_reg));
    base_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    ext_seg = mem_rd16(data_seg, (uint16_t)((dst_reg) + 2U));
    acc = (uint16_t)(mem_rd16(0x200BU, 0x043CU));
    data_reg = (uint16_t)(mem_rd16(0x200BU, 0x043EU));
    mem_wr16(ext_seg, (uint16_t)(base_reg + 0xa), (uint16_t)(acc));
    mem_wr16(ext_seg, (uint16_t)(base_reg + 0xc), (uint16_t)(data_reg));
    base_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    ext_seg = mem_rd16(data_seg, (uint16_t)((dst_reg) + 2U));
    acc = (uint16_t)(mem_rd16(0x200BU, 0x043CU));
    data_reg = (uint16_t)(mem_rd16(0x200BU, 0x043EU));
    mem_wr16(ext_seg, (uint16_t)(base_reg + 0xa), (uint16_t)(acc));
    mem_wr16(ext_seg, (uint16_t)(base_reg + 0xc), (uint16_t)(data_reg));
    base_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    ext_seg = mem_rd16(data_seg, (uint16_t)((dst_reg) + 2U));
    acc = (uint16_t)(mem_rd16(0x200BU, 0x0440U));
    data_reg = (uint16_t)(mem_rd16(0x200BU, 0x0442U));
    mem_wr16(ext_seg, (uint16_t)(base_reg + 6), (uint16_t)(acc));
    mem_wr16(ext_seg, (uint16_t)(base_reg + 8), (uint16_t)(data_reg));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x5a)));
    if ((acc) != (0x1U)) { goto L_0bdb; }
    acc = (uint16_t)(rec_off);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA006U, (uint16_t)(0x105a))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)(rec_off);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA006U, (uint16_t)(0x1058))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = channel_cfg_init_fields(rec_off, chan_idx, acc, acc, 0U);
L_0bdb:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x12)));
    if ((acc) != (0x1U)) { goto L_0bff; }
    acc = channel_cfg_init_fields(rec_off, chan_idx, mem_rd16(data_seg, (uint16_t)(dst_reg + 0x14)), mem_rd16(data_seg, (uint16_t)(dst_reg + 0x16)), mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    goto L_0c38;
L_0bff:;
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_0c01:;
    if ((int16_t)(src_reg) >= (int16_t)(0x8U)) { goto L_0c38; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (tmp_val));
    data_seg = (uint16_t)(cur_val);
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (tmp_val));
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (tmp_val));
    acc = channel_cfg_init_fields(rec_off, chan_idx, mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1c)), mem_rd16(data_seg, (uint16_t)(dst_reg + 0x2c)), mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3c)));
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0c01;
L_0c38:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = channel_cfg_init_fields(rec_off, acc, 0U, flags, mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10)));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((base_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    dst_idx = (uint16_t)(0x1FU);
    acc = (uint16_t)(rec_seg);
    err_code = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x56))) != (0x0U)) { goto L_0c84; }
    if ((int16_t)(flags) < (int16_t)(0x200U)) { goto L_0c84; }
    acc = (uint16_t)(0x1U);
    goto L_0c86;
L_0c84:;
    acc = (uint16_t)((acc) - (acc));
L_0c86:;
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x6U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    acc = (uint16_t)((acc) & (0xC0U));
    mask_bits = (uint16_t)((mask_bits) & (0xFF3FU));
    mask_bits = (uint16_t)((mask_bits) | (acc));
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_0c97:;
    dst_reg = (uint16_t)(0x0440U);
    data_seg = 0x200BU;
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    if ((data_reg) != (mem_rd16(0x200BU, 0x0442U))) { goto L_0cab; }
    if ((acc) == (mem_rd16(0x200BU, 0x0440U))) { goto L_0cf5; }
L_0cab:;
    acc = (uint16_t)(src_reg);
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    cnt_reg = (uint16_t)(acc);
    base_reg = (uint16_t)(frame_bp);
    ext_seg = (uint16_t)(0x1130U);
    base_reg = (uint16_t)((base_reg) + (cnt_reg));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    acc = (uint16_t)((acc) - 1U);
    acc = (uint16_t)((acc) & (0xFFFU));
    mem_wr16(ext_seg, (uint16_t)(base_reg - 0x34), (uint16_t)((mem_rd16(ext_seg, (uint16_t)(base_reg - 0x34))) & (0xF000U)));
    mem_wr16(ext_seg, (uint16_t)(base_reg - 0x34), (uint16_t)((mem_rd16(ext_seg, (uint16_t)(base_reg - 0x34))) | (acc)));
    base_reg = (uint16_t)(src_reg);
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x1U) & 15U)));
    base_reg = (uint16_t)((base_reg) + (frame_bp));
    ext_seg = (uint16_t)(0x1130U);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x4U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    acc = (uint16_t)((acc) & (0xF0U));
    mem_wr16(ext_seg, (uint16_t)(base_reg - 0x33), (uint16_t)((mem_rd16(ext_seg, (uint16_t)(base_reg - 0x33))) & (0xFF0FU)));
    mem_wr16(ext_seg, (uint16_t)(base_reg - 0x33), (uint16_t)((mem_rd16(ext_seg, (uint16_t)(base_reg - 0x33))) | (acc)));
    src_reg = (uint16_t)((src_reg) + 1U);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    goto L_0c97;
L_0cf5:;
    range_hi = (uint16_t)(src_reg);
    if ((int16_t)(src_reg) > (int16_t)(0x6U)) { goto L_0d00; }
    goto L_0d8e;
L_0d00:;
    acc = (uint16_t)(src_reg);
    acc = (uint16_t)((acc) - (0x6U));
    tag_val = (uint16_t)(acc);
    goto L_0d8e;
L_0d0b:;
    acc = (uint16_t)(0xF00AU);
    row_idx = (uint16_t)(acc);
    hdr_word = (uint16_t)(acc);
    acc = (uint16_t)(flags);
    err_code = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x4e)));
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x4U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    acc = (uint16_t)((acc) & (0x30U));
    mask_bits = (uint16_t)((mask_bits) & (0xFFCFU));
    mask_bits = (uint16_t)((mask_bits) | (acc));
    if ((attr_val) != (0x1U)) { goto L_0d51; }
    dst_idx = (uint16_t)(0x1EU);
    err_code = (uint16_t)(((uint16_t)(err_code) >> ((0x1U) & 15U)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x50)));
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x6U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    acc = (uint16_t)((acc) & (0xC0U));
    mask_bits = (uint16_t)((mask_bits) & (0xFF3FU));
    mask_bits = (uint16_t)((mask_bits) | (acc));
    goto L_0d66;
L_0d51:;
    if ((attr_val) != (0x3U)) { goto L_0d66; }
    dst_idx = (uint16_t)(0x1DU);
    mask_bits = (uint16_t)((mask_bits) & (0xFF3FU));
    mask_bits = (uint16_t)((mask_bits) | (0x0U));
L_0d66:;
    range_hi = (uint16_t)(0x1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10)));
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x4U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    acc = (uint16_t)((acc) & (0xF0U));
    mode_val = (uint16_t)((mode_val) & (0xFF0FU));
    mode_val = (uint16_t)((mode_val) | (acc));
    acc = (uint16_t)(err_code);
    acc = (uint16_t)((acc) & (0xFFFU));
    range_lo = (uint16_t)((range_lo) & (0xF000U));
    range_lo = (uint16_t)((range_lo) | (acc));
L_0d8e:;
    acc = rom_display_lock_update(0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xc) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    acc = (uint16_t)((acc) - (0x4U));
    acc = rom_memcpy_words(5U, acc, data_reg, frame_bp - 0x48, 0x1130U, 0x19U);
    acc = rom_display_unlock_update(0U);
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x2887U, 0x0006U));
L_0dc5:;
    return acc;
}

/* ============================================================================
 * A006:0DCB (phys 0xA0E2B..0xA1050, size=550B)
 * Channel configuration class (Class 2): init_fields
 * ============================================================================ */
uint16_t channel_cfg_init_fields(uint16_t chan_id, uint16_t item_idx, uint16_t val_off, uint16_t val_seg, uint16_t mode)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA006U, ext_seg = 0xA006U;
    acc = (uint16_t)(item_idx);
    val_off = (uint16_t)((val_off) - (acc));
    if ((int16_t)(chan_id) <= (int16_t)(0x1U)) { goto L_0e0e; }
    acc = (uint16_t)(chan_id);
    acc = (uint16_t)((acc) + (val_seg));
    acc = (uint16_t)((acc) - 1U);
    { int16_t divisor = (int16_t)(chan_id); if (divisor != 0) { int32_t numer = ((int32_t)(int16_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    val_seg = (uint16_t)(acc);
    if ((int16_t)(val_off) >= (int16_t)(0x0U)) { goto L_0e04; }
    acc = (uint16_t)(val_off);
    acc = (uint16_t)(0U - (acc));
    acc = (uint16_t)((acc) + (chan_id));
    acc = (uint16_t)((acc) - 1U);
    { int16_t divisor = (int16_t)(chan_id); if (divisor != 0) { int32_t numer = ((int32_t)(int16_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    acc = (uint16_t)(0U - (acc));
    goto L_0e0b;
L_0e04:;
    acc = (uint16_t)(val_off);
    { int16_t divisor = (int16_t)(chan_id); if (divisor != 0) { int32_t numer = ((int32_t)(int16_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
L_0e0b:;
    val_off = (uint16_t)(acc);
L_0e0e:;
    if ((int16_t)(val_off) >= (int16_t)(0x0U)) { goto L_0e1f; }
    acc = (uint16_t)(val_off);
    val_seg = (uint16_t)((val_seg) + (acc));
    val_off = (uint16_t)(0x0U);
L_0e1f:;
    if ((int16_t)(val_off) < (int16_t)(0x200U)) { goto L_0e29; }
    goto L_0feb;
L_0e29:;
    if ((int16_t)(val_seg) > (int16_t)(0x0U)) { goto L_0e32; }
    goto L_0feb;
L_0e32:;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
L_0e3a:;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    if ((data_reg) != (mem_rd16(0x200BU, 0x0442U))) { goto L_0e57; }
    if ((acc) != (mem_rd16(0x200BU, 0x0440U))) { goto L_0e57; }
    goto L_0f56;
L_0e57:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(val_off);
    if ((int16_t)(acc) < (int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)))) { goto L_0e65; }
    goto L_0f1e;
L_0e65:;
    acc = (uint16_t)(mem_rd16(0x200BU, 0x0444U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA006U, (uint16_t)(0x105c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xA006U, (uint16_t)(0x104c))));
    data_reg = (uint16_t)(mem_rd16(0xA006U, (uint16_t)(0x104e)));
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    mem_wr16(0x200BU, 0x0444U, (uint16_t)((mem_rd16(0x200BU, 0x0444U)) + 1U));
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(data_reg));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(data_reg));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xa)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg + 0xa) + 2U));
    acc = (uint16_t)(tmp_val);
    data_reg = (uint16_t)(cur_val);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(data_reg));
    acc = (uint16_t)(tmp_val);
    data_reg = (uint16_t)(cur_val);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(data_reg));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(val_off);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(acc));
    acc = (uint16_t)(mode);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = (uint16_t)(val_off);
    acc = (uint16_t)((acc) + (val_seg));
    if ((int16_t)(acc) <= (int16_t)(0x200U)) { goto L_0ee8; }
    acc = (uint16_t)(0x200U);
    acc = (uint16_t)((acc) - (val_off));
    val_seg = (uint16_t)(acc);
L_0ee8:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(val_off);
    acc = (uint16_t)((acc) + (val_seg));
    if ((int16_t)(acc) > (int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)))) { goto L_0f07; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(val_seg);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(acc));
    val_seg = (uint16_t)(0x0U);
    goto L_0feb;
L_0f07:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    acc = (uint16_t)((acc) - (val_off));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(acc));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    goto L_0f30;
L_0f1e:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    acc = (uint16_t)((acc) + (mem_rd16(ext_seg, (uint16_t)(src_reg + 4))));
    if ((int16_t)(acc) <= (int16_t)(val_off)) { goto L_0f50; }
L_0f30:;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    acc = (uint16_t)((acc) - (val_off));
    acc = (uint16_t)((acc) + (mem_rd16(ext_seg, (uint16_t)(src_reg + 2))));
    val_seg = (uint16_t)((val_seg) - (acc));
    if ((int16_t)(val_seg) > (int16_t)(0x0U)) { goto L_0f46; }
    goto L_0feb;
L_0f46:;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    acc = (uint16_t)((acc) + (mem_rd16(ext_seg, (uint16_t)(src_reg + 4))));
    val_off = (uint16_t)(acc);
L_0f50:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    goto L_0e3a;
L_0f56:;
    if ((int16_t)(val_seg) > (int16_t)(0x0U)) { goto L_0f5f; }
    goto L_0feb;
L_0f5f:;
    acc = (uint16_t)(mem_rd16(0x200BU, 0x0444U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA006U, (uint16_t)(0x105c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xA006U, (uint16_t)(0x104c))));
    data_reg = (uint16_t)(mem_rd16(0xA006U, (uint16_t)(0x104e)));
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    mem_wr16(0x200BU, 0x0444U, (uint16_t)((mem_rd16(0x200BU, 0x0444U)) + 1U));
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(data_reg));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(data_reg));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xa)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg + 0xa) + 2U));
    acc = (uint16_t)(tmp_val);
    data_reg = (uint16_t)(cur_val);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(data_reg));
    acc = (uint16_t)(tmp_val);
    data_reg = (uint16_t)(cur_val);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(data_reg));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(val_off);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(acc));
    acc = (uint16_t)(mode);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = (uint16_t)(val_off);
    acc = (uint16_t)((acc) + (val_seg));
    if ((int16_t)(acc) <= (int16_t)(0x200U)) { goto L_0fe2; }
    acc = (uint16_t)(0x200U);
    acc = (uint16_t)((acc) - (val_off));
    val_seg = (uint16_t)(acc);
L_0fe2:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(val_seg);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(acc));
L_0feb:;
    return acc;
}

/* ============================================================================
 * A006:0FF1 (phys 0xA1051..0xA1090, size=64B)
 * Channel configuration class (Class 2): process
 * ============================================================================ */
uint16_t channel_cfg_process_4(uint16_t chan_id)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, frame_bp = 0U;
    (void)status;
    src_reg = (uint16_t)(chan_id);
    acc = param_wfm_attr_get(src_reg, 0x8U, frame_bp - 4, 0x1130U);
    if ((slot_idx) == (0x2U)) { goto L_102b; }
    status = (uint16_t)(0x1U);
    acc = param_wfm_attr_set(src_reg, 0x2U, frame_bp - 2, 0x1130U);
L_102b:;
    return acc;
}

/* ============================================================================
 * A10C:0000 (phys 0xA10C0..0xA11FF, size=320B)
 * Parameter DB Class 6 (ro_info) GET handler
 * ============================================================================ */
uint16_t param_ro_info_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA10CU, ext_seg = 0xA10CU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    acc = math_fn_info_eval(attr_id, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_001f; }
    goto L_013a;
L_001f:;
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x10U)) { goto L_002a; }
    goto L_013a;
L_002a:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0055;
    case 1U: goto L_0061;
    case 2U: goto L_007c;
    case 3U: goto L_0089;
    case 4U: goto L_0096;
    case 5U: goto L_00a3;
    case 6U: goto L_00c2;
    case 7U: goto L_00e6;
    case 8U: goto L_00f2;
    case 9U: goto L_00fe;
    case 10U: goto L_00ce;
    case 11U: goto L_00da;
    case 12U: goto L_010a;
    case 13U: goto L_0122;
    case 14U: goto L_0116;
    case 15U: goto L_00b7;
    case 16U: goto L_012e;
    default: break;
    }
L_0055:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    goto L_0138;
L_0061:;
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)((acc) + (0x2U));
    acc = rom_str_copy(4U, val_off, val_seg, acc, status);
    goto L_013a;
L_007c:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x1e)));
    goto L_0138;
L_0089:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xc)));
    goto L_0138;
L_0096:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xe)));
    goto L_0138;
L_00a3:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x14)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x16)));
L_00ac:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
    goto L_013a;
L_00b7:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x12)));
    goto L_00ac;
L_00c2:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x18)));
    goto L_0138;
L_00ce:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x1a)));
    goto L_0138;
L_00da:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x1c)));
    goto L_0138;
L_00e6:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x20)));
    goto L_0138;
L_00f2:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x22)));
    goto L_0138;
L_00fe:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x24)));
    goto L_0138;
L_010a:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x26)));
    goto L_0138;
L_0116:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x2a)));
    goto L_0138;
L_0122:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x28)));
    goto L_0138;
L_012e:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x2c)));
L_0138:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
L_013a:;
    return acc;
}

/* ============================================================================
 * A10C:0140 (phys 0xA1200..0xA122F, size=48B)
 * Math function read-only info class (Class 6): eval
 * ============================================================================ */
uint16_t math_fn_info_eval(uint16_t chan_id, uint16_t item_idx, uint16_t val_off)
{
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA10CU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)item_idx; (void)val_off;
    src_reg = (uint16_t)(chan_id);
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_016a; }
    if ((int16_t)(src_reg) >= (int16_t)(0xEU)) { goto L_016a; }
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA10CU, (uint16_t)(0x2aa))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (0x2ACU));
    data_reg = (uint16_t)(0xA10CU);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
    acc = (uint16_t)(0x1U);
    goto L_016c;
L_016a:;
    acc = (uint16_t)((acc) - (acc));
L_016c:;
    return acc;
}

/* ============================================================================
 * A10C:0170 (phys 0xA1230..0xA135C, size=301B)
 * Math function read-only info class (Class 6): dispatch (jump-table dispatch)
 * ============================================================================ */
uint16_t math_fn_info_dispatch(uint16_t win_id, uint16_t elem_id, uint16_t pos_x, uint16_t pos_y, uint16_t attr_val)
{
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t rec_off = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA10CU, ext_seg = 0xA10CU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)pos_y; (void)attr_val; (void)flags; (void)limit_val;
    cur_val = (uint16_t)(0x0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    src_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)(win_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x7U)) { goto L_018d; }
    goto L_027b;
L_018d:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_01a6;
    case 1U: goto L_01d3;
    case 2U: goto L_027b;
    case 3U: goto L_027b;
    case 4U: goto L_027b;
    case 5U: goto L_027b;
    case 6U: goto L_027b;
    case 7U: goto L_0255;
    default: break;
    }
L_01a6:;
    acc = math_fn_info_eval(src_reg, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_01bb; }
    goto L_027b;
L_01bb:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (mem_rd16(ext_seg, (uint16_t)(base_reg)))) { goto L_01d0; }
L_01c8:;
    cur_val = (uint16_t)(0x1U);
    goto L_027b;
L_01d0:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_01a6;
L_01d3:;
    acc = math_fn_info_eval(src_reg, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_01e8; }
    goto L_027b;
L_01e8:;
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    acc = (uint16_t)((acc) + 1U);
    acc = (uint16_t)((acc) + 1U);
    step_cnt = (uint16_t)(acc);
    limit_val = (uint16_t)(data_reg);
    acc = (uint16_t)(frame_bp - 0x10);
    data_reg = (uint16_t)(0x1130U);
    rec_off = (uint16_t)(acc);
    flags = (uint16_t)(data_reg);
L_0201:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x14)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x14) + 2U));
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg))) == (0x0U)) { goto L_0231; }
    if ((int16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) < (int16_t)(0x61U)) { goto L_021e; }
    if ((int16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) > (int16_t)(0x7AU)) { goto L_021e; }
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) & 0xFFU));
    acc = (uint16_t)((acc) - (0x20U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x18)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x18) + 2U));
    goto L_0227;
L_021e:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x14)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x14) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x18)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x18) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(ext_seg, (uint16_t)(base_reg))) & 0xFFU));
L_0227:;
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)((uint8_t)(acc & 0xFFU)));
    rec_off = (uint16_t)((rec_off) + 1U);
    step_cnt = (uint16_t)((step_cnt) + 1U);
    goto L_0201;
L_0231:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x18)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x18) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    acc = rom_sub_F98B_0050(4U, frame_bp - 0x10, 0x1130U, elem_id, pos_x);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0251; }
    goto L_01c8;
L_0251:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_01d3;
L_0255:;
    acc = math_fn_info_eval(src_reg, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_027b; }
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x20)));
    if ((acc) != (mem_rd16(ext_seg, (uint16_t)(base_reg)))) { goto L_0278; }
    goto L_01c8;
L_0278:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0255;
L_027b:;
    if ((cur_val) != (0x0U)) { goto L_028d; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    acc = (uint16_t)(0xFFFFU);
    goto L_0297;
L_028d:;
    acc = (uint16_t)(src_reg);
    acc = (uint16_t)((acc) + 1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = (uint16_t)(src_reg);
L_0297:;
    return acc;
}

/* ============================================================================
 * A10C:029D (phys 0xA135D..0xA1368, size=12B)
 * Math function read-only info class (Class 6): get_state
 * ============================================================================ */
uint16_t math_fn_info_get_state(void)
{
    uint16_t acc = 0U;
    acc = (uint16_t)(0xCU);
    return acc;
}

/* ============================================================================
 * A15F:0000 (phys 0xA15F0..0xA16D8, size=233B)
 * Parameter DB Class 9 (math_expr) GET handler
 * ============================================================================ */
uint16_t param_math_expr_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA15FU, ext_seg = 0xA15FU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)val_off; (void)val_seg;
    acc = math_expr_eval(attr_id, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_001f; }
    goto L_00e3;
L_001f:;
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x12U)) { goto L_002a; }
    goto L_00e3;
L_002a:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0059;
    case 1U: goto L_00e3;
    case 2U: goto L_0065;
    case 3U: goto L_00e3;
    case 4U: goto L_0071;
    case 5U: goto L_007b;
    case 6U: goto L_0082;
    case 7U: goto L_0089;
    case 8U: goto L_0095;
    case 9U: goto L_00a1;
    case 10U: goto L_00ad;
    case 11U: goto L_00cb;
    case 12U: goto L_00d7;
    case 13U: goto L_00e3;
    case 14U: goto L_00e3;
    case 15U: goto L_00b9;
    case 16U: goto L_00c2;
    case 17U: goto L_00b9;
    case 18U: goto L_00c2;
    default: break;
    }
L_0059:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)));
    goto L_00e1;
L_0065:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 8)));
    goto L_00e1;
L_0071:;
    acc = math_fn_info_get_state();
L_0076:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    goto L_00e1;
L_007b:;
    acc = fpu_const_get_state_2();
    goto L_0076;
L_0082:;
    acc = wfm_store_get_state_2();
    goto L_0076;
L_0089:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xa)));
    goto L_00e1;
L_0095:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xc)));
    goto L_00e1;
L_00a1:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xe)));
    goto L_00e1;
L_00ad:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x10)));
    goto L_00e1;
L_00b9:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x2U));
    goto L_00e3;
L_00c2:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x1000U));
    goto L_00e3;
L_00cb:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x12)));
    goto L_00e1;
L_00d7:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x14)));
L_00e1:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
L_00e3:;
    return acc;
}

/* ============================================================================
 * A15F:00E9 (phys 0xA16D9..0xA18BC, size=484B)
 * Parameter DB Class 9 (math_expr) SET handler
 * ============================================================================ */
uint16_t param_math_expr_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA15FU, ext_seg = 0xA15FU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)val_off; (void)val_seg; (void)cur_val; (void)tmp_val;
    acc = math_expr_eval(attr_id, frame_bp - 6, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0108; }
    goto L_02c7;
L_0108:;
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0xCU)) { goto L_0113; }
    goto L_02c7;
L_0113:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0136;
    case 1U: goto L_02c7;
    case 2U: goto L_0145;
    case 3U: goto L_02c7;
    case 4U: goto L_02c7;
    case 5U: goto L_02c7;
    case 6U: goto L_02c7;
    case 7U: goto L_015e;
    case 8U: goto L_02c7;
    case 9U: goto L_02c7;
    case 10U: goto L_0299;
    case 11U: goto L_016d;
    case 12U: goto L_021f;
    default: break;
    }
L_0136:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(acc));
    goto L_02c7;
L_0145:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(acc));
    dst_reg = (uint16_t)(0x1F6CU);
    data_seg = 0x3C00U;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(0x3C00U, 0x1F6CU, (uint16_t)(acc));
    goto L_02c7;
L_015e:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(acc));
    goto L_02c7;
L_016d:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((int16_t)(acc) >= (int16_t)(0x2U)) { goto L_0181; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x12), (uint16_t)(0x2U));
    goto L_0193;
L_0181:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((int16_t)(acc) <= (int16_t)(0x1000U)) { goto L_0193; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x12), (uint16_t)(0x1000U));
L_0193:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x12), (uint16_t)(acc));
    cur_val = (uint16_t)(0x0U);
    tmp_val = (uint16_t)(0x1U);
L_01a9:;
    acc = timebase_process(0x6U, frame_bp - 0xa, 0x1130U, frame_bp - 8, 0x1130U);
    status = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_01dc; }
    acc = param_trace_desc_set(status, 0x2CU, frame_bp - 0xa, 0x1130U);
    goto L_01a9;
L_01dc:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x1F68U);
    data_seg = 0x3C00U;
L_01e4:;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = param_timebase_get(0U, 0xDU, frame_bp - 0xc, 0x1130U);
    if ((limit_val) != (0x1U)) { goto L_0208; }
    limit_val = (uint16_t)(0x2U);
L_0208:;
    acc = param_timebase_set(0U, 0xDU, frame_bp - 0xc, 0x1130U);
    goto L_02c7;
L_021f:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((int16_t)(acc) >= (int16_t)(0x2U)) { goto L_0233; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x12), (uint16_t)(0x2U));
    goto L_0245;
L_0233:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((int16_t)(acc) <= (int16_t)(0x1000U)) { goto L_0245; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x12), (uint16_t)(0x1000U));
L_0245:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x14), (uint16_t)(acc));
    cur_val = (uint16_t)(0x0U);
    tmp_val = (uint16_t)(0x1U);
L_025b:;
    acc = timebase_process(0xCU, frame_bp - 0xa, 0x1130U, frame_bp - 8, 0x1130U);
    status = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_028e; }
    acc = param_trace_desc_set(status, 0x2CU, frame_bp - 0xa, 0x1130U);
    goto L_025b;
L_028e:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x1F6AU);
    data_seg = 0x3C00U;
    goto L_01e4;
L_0299:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    acc = wfm_sched_ctl_copy_buf(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)), mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_02ba; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(0xFFFFU));
    goto L_02c7;
L_02ba:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(acc));
L_02c7:;
    return acc;
}

/* ============================================================================
 * A15F:02CD (phys 0xA18BD..0xA18EC, size=48B)
 * Math expression unary/binary class (Class 9): eval
 * ============================================================================ */
uint16_t math_expr_eval(uint16_t chan_id, uint16_t item_idx, uint16_t val_off)
{
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA15FU;
    (void)item_idx; (void)val_off;
    if ((chan_id) != (0x0U)) { goto L_02f7; }
    acc = (uint16_t)(chan_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA15FU, (uint16_t)(0x364))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xA15FU, (uint16_t)(0x360))));
    data_reg = (uint16_t)(mem_rd16(0xA15FU, (uint16_t)(0x362)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
    acc = (uint16_t)(0x1U);
    goto L_02f9;
L_02f7:;
    acc = (uint16_t)((acc) - (acc));
L_02f9:;
    return acc;
}

/* ============================================================================
 * A15F:02FD (phys 0xA18ED..0xA1943, size=87B)
 * Math expression unary/binary class (Class 9): init_fields
 * ============================================================================ */
uint16_t math_expr_init_fields(void)
{
    uint16_t acc = 0U;
    mem_wr16(0x2050U, 0x0002U, (uint16_t)(0xFFFFU));
    acc = (uint16_t)((acc) - (acc));
    mem_wr16(0x2050U, 0x0008U, (uint16_t)(acc));
    mem_wr16(0x3C00U, 0x1F6CU, (uint16_t)(acc));
    mem_wr16(0x2050U, 0x000AU, (uint16_t)(0x0U));
    mem_wr16(0x2050U, 0x000CU, (uint16_t)(0xFFFFU));
    mem_wr16(0x2050U, 0x000EU, (uint16_t)(0xFFFFU));
    mem_wr16(0x2050U, 0x0010U, (uint16_t)(0x0U));
    acc = (uint16_t)(0x20U);
    mem_wr16(0x2050U, 0x0012U, (uint16_t)(acc));
    mem_wr16(0x3C00U, 0x1F68U, (uint16_t)(acc));
    acc = (uint16_t)(0x20U);
    mem_wr16(0x2050U, 0x0014U, (uint16_t)(acc));
    mem_wr16(0x3C00U, 0x1F6AU, (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * A196:0000 (phys 0xA1960..0xA1A82, size=291B)
 * Parameter DB Class 3 (trig_source) GET handler
 * ============================================================================ */
uint16_t param_trig_source_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA196U, ext_seg = 0xA196U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)val_off; (void)val_seg;
    acc = trig_src_eval(attr_id, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_001f; }
    goto L_011d;
L_001f:;
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0xDU)) { goto L_002a; }
    goto L_011d;
L_002a:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_004f;
    case 1U: goto L_005d;
    case 2U: goto L_0069;
    case 3U: goto L_0075;
    case 4U: goto L_00a9;
    case 5U: goto L_009d;
    case 6U: goto L_00b4;
    case 7U: goto L_00c0;
    case 8U: goto L_00cc;
    case 9U: goto L_00d8;
    case 10U: goto L_00e5;
    case 11U: goto L_00ff;
    case 12U: goto L_00f2;
    case 13U: goto L_010c;
    default: break;
    }
L_004f:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
L_0058:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_011d;
L_005d:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x16)));
    goto L_0058;
L_0069:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)));
    goto L_0058;
L_0075:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18))) < (int16_t)(0x0U)) { goto L_0092; }
    acc = rom_sub_F117_05CB(1U, mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(data_reg));
L_0092:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    goto L_0115;
L_009d:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x18)));
    goto L_0058;
L_00a9:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)));
    goto L_0115;
L_00b4:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xc)));
    goto L_0058;
L_00c0:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x1a)));
    goto L_0058;
L_00cc:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xe)));
    goto L_0058;
L_00d8:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x1c)));
    goto L_0058;
L_00e5:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x10)));
    goto L_0058;
L_00f2:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x20)));
    goto L_0058;
L_00ff:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x1e)));
    goto L_0058;
L_010c:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x12)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x14)));
L_0115:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
L_011d:;
    return acc;
}

/* ============================================================================
 * A196:0123 (phys 0xA1A83..0xA1ACD, size=75B)
 * Trigger source class (Class 3): process
 * ============================================================================ */
uint16_t trig_src_process(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA196U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)chan_idx; (void)level_val;
    acc = trig_src_eval(trig_id, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0168; }
    acc = (uint16_t)(src_type);
    if ((acc) == (0x3U)) { goto L_0157; }
    if ((acc) != (0x5U)) { goto L_0168; }
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    acc = (uint16_t)((acc) + (0x18U));
    goto L_0160;
L_0157:;
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    acc = (uint16_t)((acc) + (0x4U));
L_0160:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
L_0168:;
    return acc;
}

/* ============================================================================
 * A196:016E (phys 0xA1ACE..0xA1BFE, size=305B)
 * Parameter DB Class 3 (trig_source) SET handler
 * ============================================================================ */
uint16_t param_trig_source_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA196U, ext_seg = 0xA196U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)val_off; (void)val_seg;
    acc = trig_src_eval(attr_id, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_018d; }
    goto L_0299;
L_018d:;
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0xDU)) { goto L_0198; }
    goto L_0299;
L_0198:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_01bd;
    case 1U: goto L_01cb;
    case 2U: goto L_01da;
    case 3U: goto L_0299;
    case 4U: goto L_0213;
    case 5U: goto L_01e9;
    case 6U: goto L_0226;
    case 7U: goto L_0234;
    case 8U: goto L_0242;
    case 9U: goto L_0250;
    case 10U: goto L_025e;
    case 11U: goto L_027a;
    case 12U: goto L_026c;
    case 13U: goto L_0288;
    default: break;
    }
L_01bd:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_0299;
L_01cb:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x16), (uint16_t)(acc));
    goto L_0299;
L_01da:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(acc));
    goto L_0299;
L_01e9:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x18), (uint16_t)(acc));
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18))) >= (int16_t)(0x0U)) { goto L_01fe; }
    goto L_0299;
L_01fe:;
    acc = rom_sub_F117_05CB(1U, acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(data_reg));
    goto L_0299;
L_0213:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(data_reg));
    goto L_0299;
L_0226:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(acc));
    goto L_0299;
L_0234:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1a), (uint16_t)(acc));
    goto L_0299;
L_0242:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xe), (uint16_t)(acc));
    goto L_0299;
L_0250:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1c), (uint16_t)(acc));
    goto L_0299;
L_025e:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(acc));
    goto L_0299;
L_026c:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x20), (uint16_t)(acc));
    goto L_0299;
L_027a:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1e), (uint16_t)(acc));
    goto L_0299;
L_0288:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x12), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x14), (uint16_t)(data_reg));
L_0299:;
    return acc;
}

/* ============================================================================
 * A196:029F (phys 0xA1BFF..0xA1C48, size=74B)
 * Trigger source class (Class 3): eval
 * ============================================================================ */
uint16_t trig_src_eval(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx)
{
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA196U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)src_type; (void)chan_idx;
    src_reg = (uint16_t)(trig_id);
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_02e3; }
    if ((int16_t)(src_reg) > (int16_t)(0x28U)) { goto L_02e3; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA196U, (uint16_t)(0x518))));
    data_seg = (uint16_t)(mem_rd16(0xA196U, (uint16_t)(0x51a)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0x1U)) { goto L_02e3; }
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA196U, (uint16_t)(0x520))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xA196U, (uint16_t)(0x51c))));
    data_reg = (uint16_t)(mem_rd16(0xA196U, (uint16_t)(0x51e)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
    acc = (uint16_t)(0x1U);
    goto L_02e5;
L_02e3:;
    acc = (uint16_t)((acc) - (acc));
L_02e5:;
    return acc;
}

/* ============================================================================
 * A196:02E9 (phys 0xA1C49..0xA1CE4, size=156B)
 * Trigger source class (Class 3): dispatch (jump-table dispatch)
 * ============================================================================ */
uint16_t trig_src_dispatch(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope)
{
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA196U, ext_seg = 0xA196U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)src_type; (void)chan_idx; (void)level_val; (void)slope;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    src_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
L_02f6:;
    if ((int16_t)(src_reg) >= (int16_t)(0x28U)) { goto L_0375; }
    acc = trig_src_eval(src_reg, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0337; }
    acc = (uint16_t)(trig_id);
    acc = (uint16_t)((acc) - 1U);
    if ((uint16_t)(acc) > (uint16_t)(0xBU)) { goto L_0375; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_033a;
    case 1U: goto L_0354;
    case 2U: goto L_0375;
    case 3U: goto L_0375;
    case 4U: goto L_0375;
    case 5U: goto L_0375;
    case 6U: goto L_0375;
    case 7U: goto L_0375;
    case 8U: goto L_0375;
    case 9U: goto L_035f;
    case 10U: goto L_0375;
    case 11U: goto L_036a;
    default: break;
    }
L_0337:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_02f6;
L_033a:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x16)));
L_0343:;
    if ((acc) != (mem_rd16(ext_seg, (uint16_t)(base_reg)))) { goto L_0337; }
    acc = (uint16_t)(src_reg);
    acc = (uint16_t)((acc) + 1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = (uint16_t)(src_reg);
    goto L_037f;
L_0354:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    goto L_0343;
L_035f:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10)));
    goto L_0343;
L_036a:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x20)));
    goto L_0343;
L_0375:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    acc = (uint16_t)(0xFFFFU);
L_037f:;
    return acc;
}

/* ============================================================================
 * A196:0385 (phys 0xA1CE5..0xA1D43, size=95B)
 * Trigger source class (Class 3): process
 * ============================================================================ */
uint16_t trig_src_process_2(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0xA196U;
    (void)data_reg;
    status = (uint16_t)(0xFFFFU);
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_0392:;
    if ((int16_t)(src_reg) >= (int16_t)(0x28U)) { goto L_03db; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA196U, (uint16_t)(0x518))));
    data_seg = (uint16_t)(mem_rd16(0xA196U, (uint16_t)(0x51a)));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg))) != (0x0U)) { goto L_03d8; }
    status = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA196U, (uint16_t)(0x518))));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x1U));
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA196U, (uint16_t)(0x520))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xA196U, (uint16_t)(0x51c))));
    acc = trig_src_init_fields(acc, mem_rd16(0xA196U, (uint16_t)(0x51e)), src_reg);
    goto L_03db;
L_03d8:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0392;
L_03db:;
    acc = (uint16_t)(status);
    return acc;
}

/* ============================================================================
 * A196:03E4 (phys 0xA1D44..0xA1D81, size=62B)
 * Trigger source class (Class 3): eval
 * ============================================================================ */
uint16_t trig_src_eval_2(uint16_t trig_id)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0xA196U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    src_reg = (uint16_t)(trig_id);
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_041b; }
    if ((int16_t)(src_reg) >= (int16_t)(0x28U)) { goto L_041b; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA196U, (uint16_t)(0x518))));
    data_seg = (uint16_t)(mem_rd16(0xA196U, (uint16_t)(0x51a)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0x1U)) { goto L_041b; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA196U, (uint16_t)(0x518))));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    acc = (uint16_t)(src_reg);
    goto L_041e;
L_041b:;
    acc = (uint16_t)(0xFFFFU);
L_041e:;
    return acc;
}

/* ============================================================================
 * A196:0422 (phys 0xA1D82..0xA1DCA, size=73B)
 * Trigger source class (Class 3): process
 * ============================================================================ */
uint16_t trig_src_process_3(void)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0xA196U;
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_0429:;
    if ((int16_t)(src_reg) >= (int16_t)(0x28U)) { goto L_0443; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA196U, (uint16_t)(0x518))));
    data_seg = (uint16_t)(mem_rd16(0xA196U, (uint16_t)(0x51a)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0429;
L_0443:;
    mem_wr16(0x2052U, 0x0050U, (uint16_t)(0x1U));
    acc = (uint16_t)(mem_rd16(0xA196U, (uint16_t)(0x51c)));
    acc = (uint16_t)((acc) + (0x550U));
    acc = trig_src_init_fields(acc, mem_rd16(0xA196U, (uint16_t)(0x51e)), 0x28U);
    return acc;
}

/* ============================================================================
 * A196:046B (phys 0xA1DCB..0xA1E2B, size=97B)
 * Trigger source class (Class 3): eval
 * ============================================================================ */
uint16_t trig_src_eval_3(void)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA196U;
    (void)slot_idx; (void)status;
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_0475:;
    if ((int16_t)(src_reg) >= (int16_t)(0x28U)) { goto L_04c6; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA196U, (uint16_t)(0x518))));
    data_seg = (uint16_t)(mem_rd16(0xA196U, (uint16_t)(0x51a)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0x1U)) { goto L_04c3; }
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA196U, (uint16_t)(0x520))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xA196U, (uint16_t)(0x51c))));
    data_reg = (uint16_t)(mem_rd16(0xA196U, (uint16_t)(0x51e)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18))) < (int16_t)(0x0U)) { goto L_04c3; }
    acc = rom_sub_F117_05CB(1U, mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(data_reg));
L_04c3:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0475;
L_04c6:;
    return acc;
}

/* ============================================================================
 * A196:04CC (phys 0xA1E2C..0xA1E76, size=75B)
 * Trigger source class (Class 3): init_fields
 * ============================================================================ */
uint16_t trig_src_init_fields(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx)
{
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA196U;
    (void)trig_id; (void)src_type;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(chan_idx);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = (uint16_t)((acc) - (acc));
    data_reg = (uint16_t)(acc);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(data_reg));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x16), (uint16_t)(0x1U));
    acc = (uint16_t)(0xFFFFU);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xe), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x18), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(acc));
    acc = (uint16_t)(0x2U);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1c), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1a), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x20), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1e), (uint16_t)(0x3U));
    return acc;
}

/* ============================================================================
 * A1E9:0000 (phys 0xA1E90..0xA1F64, size=213B)
 * Parameter DB Class 8 (math_dep) GET handler
 * ============================================================================ */
uint16_t param_math_dep_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA1E9U, ext_seg = 0xA1E9U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)val_off; (void)val_seg; (void)fp_acc; (void)fp_tmp;
    acc = math_dep_eval(attr_id, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_001f; }
    goto L_00cf;
L_001f:;
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0xAU)) { goto L_002a; }
    goto L_00cf;
L_002a:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0049;
    case 1U: goto L_0054;
    case 2U: goto L_0060;
    case 3U: goto L_007b;
    case 4U: goto L_006c;
    case 5U: goto L_0093;
    case 6U: goto L_009f;
    case 7U: goto L_00ab;
    case 8U: goto L_0087;
    case 9U: goto L_00b7;
    case 10U: goto L_00c3;
    default: break;
    }
L_0049:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    goto L_00cd;
L_0054:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x12)));
    goto L_00cd;
L_0060:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)));
    goto L_00cd;
L_006c:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xc)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xc)))));
    goto L_00cf;
L_007b:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 4)));
    goto L_00cd;
L_0087:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x10)));
    goto L_00cd;
L_0093:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 6)));
    goto L_00cd;
L_009f:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 8)));
    goto L_00cd;
L_00ab:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xa)));
    goto L_00cd;
L_00b7:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x14)));
    goto L_00cd;
L_00c3:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x16)));
L_00cd:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
L_00cf:;
    return acc;
}

/* ============================================================================
 * A1E9:00D5 (phys 0xA1F65..0xA1FC7, size=99B)
 * Math expression dependency graph (Class 8): dispatch (jump-table dispatch)
 * ============================================================================ */
uint16_t math_dep_dispatch(uint16_t win_id, uint16_t elem_id, uint16_t pos_x, uint16_t pos_y)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA1E9U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)pos_x; (void)pos_y;
    acc = math_dep_eval(win_id, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0132; }
    acc = (uint16_t)(elem_id);
    acc = (uint16_t)((acc) - (0x3U));
    if ((uint16_t)(acc) > (uint16_t)(0x2U)) { goto L_0132; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0116;
    case 1U: goto L_010b;
    case 2U: goto L_0121;
    default: break;
    }
L_010b:;
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    acc = (uint16_t)((acc) + (0xCU));
    goto L_012a;
L_0116:;
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    acc = (uint16_t)((acc) + (0x4U));
    goto L_012a;
L_0121:;
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    acc = (uint16_t)((acc) + (0x6U));
L_012a:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
L_0132:;
    return acc;
}

/* ============================================================================
 * A1E9:0138 (phys 0xA1FC8..0xA20AF, size=232B)
 * Parameter DB Class 8 (math_dep) SET handler
 * ============================================================================ */
uint16_t param_math_dep_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA1E9U, ext_seg = 0xA1E9U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)val_off; (void)val_seg; (void)fp_acc; (void)fp_tmp;
    acc = math_dep_eval(attr_id, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0157; }
    goto L_021a;
L_0157:;
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0xAU)) { goto L_0162; }
    goto L_021a;
L_0162:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0181;
    case 1U: goto L_018f;
    case 2U: goto L_019d;
    case 3U: goto L_01ba;
    case 4U: goto L_01ab;
    case 5U: goto L_01d6;
    case 6U: goto L_01e4;
    case 7U: goto L_01f2;
    case 8U: goto L_01c8;
    case 9U: goto L_0200;
    case 10U: goto L_020e;
    default: break;
    }
L_0181:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_021a;
L_018f:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x12), (uint16_t)(acc));
    goto L_021a;
L_019d:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(acc));
    goto L_021a;
L_01ab:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0xc), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
    goto L_021a;
L_01ba:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(acc));
    goto L_021a;
L_01c8:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(acc));
    goto L_021a;
L_01d6:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(acc));
    goto L_021a;
L_01e4:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(acc));
    goto L_021a;
L_01f2:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(acc));
    goto L_021a;
L_0200:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x14), (uint16_t)(acc));
    goto L_021a;
L_020e:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x16), (uint16_t)(acc));
L_021a:;
    return acc;
}

/* ============================================================================
 * A1E9:0220 (phys 0xA20B0..0xA20F9, size=74B)
 * Math expression dependency graph (Class 8): eval
 * ============================================================================ */
uint16_t math_dep_eval(uint16_t chan_id, uint16_t item_idx, uint16_t val_off)
{
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA1E9U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)item_idx; (void)val_off;
    src_reg = (uint16_t)(chan_id);
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_0264; }
    if ((int16_t)(src_reg) > (int16_t)(0x40U)) { goto L_0264; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA1E9U, (uint16_t)(0x760))));
    data_seg = (uint16_t)(mem_rd16(0xA1E9U, (uint16_t)(0x762)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0x1U)) { goto L_0264; }
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA1E9U, (uint16_t)(0x768))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xA1E9U, (uint16_t)(0x764))));
    data_reg = (uint16_t)(mem_rd16(0xA1E9U, (uint16_t)(0x766)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
    acc = (uint16_t)(0x1U);
    goto L_0266;
L_0264:;
    acc = (uint16_t)((acc) - (acc));
L_0266:;
    return acc;
}

/* ============================================================================
 * A1E9:026A (phys 0xA20FA..0xA2162, size=105B)
 * Find math expression dependency for waveform ID
 * ============================================================================ */
uint16_t math_dep_find_stream(uint16_t chan_id, uint16_t item_idx, uint16_t val_off, uint16_t val_seg, uint16_t mode)
{
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA1E9U, ext_seg = 0xA1E9U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)item_idx; (void)val_off; (void)val_seg; (void)mode;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    src_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
L_0277:;
    if ((int16_t)(src_reg) >= (int16_t)(0x40U)) { goto L_029b; }
    acc = math_dep_eval(src_reg, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_02a7; }
    acc = (uint16_t)(chan_id);
    if ((acc) == (0x1U)) { goto L_02aa; }
    if ((acc) == (0x7U)) { goto L_02b5; }
L_029b:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    acc = (uint16_t)(0xFFFFU);
    goto L_02cd;
L_02a7:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0277;
L_02aa:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x12)));
    goto L_02be;
L_02b5:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)));
L_02be:;
    if ((acc) != (mem_rd16(ext_seg, (uint16_t)(base_reg)))) { goto L_02a7; }
    acc = (uint16_t)(src_reg);
    acc = (uint16_t)((acc) + 1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = (uint16_t)(src_reg);
L_02cd:;
    return acc;
}

/* ============================================================================
 * A1E9:02D3 (phys 0xA2163..0xA224F, size=237B)
 * Math expression dependency graph (Class 8): eval
 * ============================================================================ */
uint16_t math_dep_eval_2(uint16_t chan_id, uint16_t item_idx, uint16_t val_off)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0xA1E9U;
    (void)data_reg;
    slot_idx = (uint16_t)(0x0U);
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_02e2:;
    if ((int16_t)(src_reg) < (int16_t)(0x40U)) { goto L_02ea; }
    goto L_03b7;
L_02ea:;
    base_reg = (uint16_t)(src_reg);
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x1U) & 15U)));
    base_reg = (uint16_t)((base_reg) + (mem_rd16(0xA1E9U, (uint16_t)(0x760))));
    data_seg = (uint16_t)(mem_rd16(0xA1E9U, (uint16_t)(0x762)));
    if ((mem_rd16(data_seg, (uint16_t)(base_reg))) != (0x0U)) { goto L_0300; }
    goto L_03b3;
L_0300:;
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA1E9U, (uint16_t)(0x768))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    base_reg = (uint16_t)((base_reg) + (mem_rd16(0xA1E9U, (uint16_t)(0x764))));
    data_seg = (uint16_t)(mem_rd16(0xA1E9U, (uint16_t)(0x766)));
    if ((mem_rd16(data_seg, (uint16_t)(base_reg + 0x12))) == (0x0U)) { goto L_031c; }
    goto L_03b3;
L_031c:;
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA1E9U, (uint16_t)(0x768))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    base_reg = (uint16_t)((base_reg) + (mem_rd16(0xA1E9U, (uint16_t)(0x764))));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + 2)));
    cur_val = (uint16_t)(acc);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA1E9U, (uint16_t)(0x76e))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    base_reg = (uint16_t)((base_reg) + (mem_rd16(0xA1E9U, (uint16_t)(0x76a))));
    data_seg = (uint16_t)(mem_rd16(0xA1E9U, (uint16_t)(0x76c)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + 4)));
    tmp_val = (uint16_t)(acc);
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA1E9U, (uint16_t)(0x76e))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    base_reg = (uint16_t)((base_reg) + (mem_rd16(0xA1E9U, (uint16_t)(0x76a))));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + 2)));
    acc = (uint16_t)((acc) + (tmp_val));
    if ((acc) != (chan_id)) { goto L_03b3; }
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA1E9U, (uint16_t)(0x768))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    base_reg = (uint16_t)((base_reg) + (mem_rd16(0xA1E9U, (uint16_t)(0x764))));
    data_seg = (uint16_t)(mem_rd16(0xA1E9U, (uint16_t)(0x766)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + 0xa)));
    status = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) - (dst_reg));
L_037c:;
    if ((int16_t)(dst_reg) >= (int16_t)(slot_idx)) { goto L_0395; }
    base_reg = (uint16_t)(dst_reg);
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x1U) & 15U)));
    base_reg = (uint16_t)((base_reg) + (item_idx));
    data_seg = (uint16_t)(val_off);
    acc = (uint16_t)(status);
    if ((acc) == (mem_rd16(data_seg, (uint16_t)(base_reg)))) { goto L_03b3; }
    dst_reg = (uint16_t)((dst_reg) + 1U);
    goto L_037c;
L_0395:;
    base_reg = (uint16_t)(slot_idx);
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x1U) & 15U)));
    base_reg = (uint16_t)((base_reg) + (item_idx));
    data_seg = (uint16_t)(val_off);
    acc = (uint16_t)(status);
    mem_wr16(data_seg, (uint16_t)(base_reg), (uint16_t)(acc));
    slot_idx = (uint16_t)((slot_idx) + 1U);
    if ((int16_t)(slot_idx) <= (int16_t)(0x8U)) { goto L_03b3; }
    acc = rom_fatal_trap(0U);
L_03b3:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_02e2;
L_03b7:;
    acc = (uint16_t)(slot_idx);
    return acc;
}

/* ============================================================================
 * A1E9:03C0 (phys 0xA2250..0xA23B3, size=356B)
 * Math expression dependency graph (Class 8): process
 * ============================================================================ */
uint16_t math_dep_process(uint16_t chan_id, uint16_t item_idx, uint16_t val_off)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA1E9U;
    (void)data_reg;
    acc = param_wfm_attr_get(chan_id, 0x8U, frame_bp - 8, 0x1130U);
    if ((tmp_val) != (0x1U)) { goto L_0444; }
    acc = (uint16_t)(chan_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA1E9U, (uint16_t)(0x774))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    base_reg = (uint16_t)((base_reg) + (mem_rd16(0xA1E9U, (uint16_t)(0x770))));
    data_seg = (uint16_t)(mem_rd16(0xA1E9U, (uint16_t)(0x772)));
    acc = param_math_dep_get(mem_rd16(data_seg, (uint16_t)(base_reg + 2)), 0x2U, frame_bp - 6, 0x1130U);
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA1E9U, (uint16_t)(0x76e))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    base_reg = (uint16_t)((base_reg) + (mem_rd16(0xA1E9U, (uint16_t)(0x76a))));
    data_seg = (uint16_t)(mem_rd16(0xA1E9U, (uint16_t)(0x76c)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + 4)));
    limit_val = (uint16_t)(acc);
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA1E9U, (uint16_t)(0x76e))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    base_reg = (uint16_t)((base_reg) + (mem_rd16(0xA1E9U, (uint16_t)(0x76a))));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + 2)));
    acc = (uint16_t)((acc) + (limit_val));
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr16(data_seg, (uint16_t)(base_reg), (uint16_t)(acc));
    acc = (uint16_t)(0x1U);
    goto L_051e;
L_0444:;
    slot_idx = (uint16_t)(0x0U);
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_044b:;
    if ((int16_t)(src_reg) < (int16_t)(0x40U)) { goto L_0453; }
    goto L_051b;
L_0453:;
    base_reg = (uint16_t)(src_reg);
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x1U) & 15U)));
    base_reg = (uint16_t)((base_reg) + (mem_rd16(0xA1E9U, (uint16_t)(0x760))));
    data_seg = (uint16_t)(mem_rd16(0xA1E9U, (uint16_t)(0x762)));
    if ((mem_rd16(data_seg, (uint16_t)(base_reg))) != (0x0U)) { goto L_0469; }
    goto L_0517;
L_0469:;
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA1E9U, (uint16_t)(0x768))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    base_reg = (uint16_t)((base_reg) + (mem_rd16(0xA1E9U, (uint16_t)(0x764))));
    data_seg = (uint16_t)(mem_rd16(0xA1E9U, (uint16_t)(0x766)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + 0xa)));
    if ((acc) == (chan_id)) { goto L_0487; }
    goto L_0517;
L_0487:;
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA1E9U, (uint16_t)(0x768))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    base_reg = (uint16_t)((base_reg) + (mem_rd16(0xA1E9U, (uint16_t)(0x764))));
    if ((mem_rd16(data_seg, (uint16_t)(base_reg + 0x12))) != (0x0U)) { goto L_0517; }
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA1E9U, (uint16_t)(0x768))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    base_reg = (uint16_t)((base_reg) + (mem_rd16(0xA1E9U, (uint16_t)(0x764))));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + 2)));
    cur_val = (uint16_t)(acc);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA1E9U, (uint16_t)(0x76e))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    base_reg = (uint16_t)((base_reg) + (mem_rd16(0xA1E9U, (uint16_t)(0x76a))));
    data_seg = (uint16_t)(mem_rd16(0xA1E9U, (uint16_t)(0x76c)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + 4)));
    limit_val = (uint16_t)(acc);
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA1E9U, (uint16_t)(0x76e))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    base_reg = (uint16_t)((base_reg) + (mem_rd16(0xA1E9U, (uint16_t)(0x76a))));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + 2)));
    acc = (uint16_t)((acc) + (limit_val));
    status = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) - (dst_reg));
L_04e0:;
    if ((int16_t)(dst_reg) >= (int16_t)(slot_idx)) { goto L_04f9; }
    base_reg = (uint16_t)(dst_reg);
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x1U) & 15U)));
    base_reg = (uint16_t)((base_reg) + (item_idx));
    data_seg = (uint16_t)(val_off);
    acc = (uint16_t)(status);
    if ((acc) == (mem_rd16(data_seg, (uint16_t)(base_reg)))) { goto L_0517; }
    dst_reg = (uint16_t)((dst_reg) + 1U);
    goto L_04e0;
L_04f9:;
    base_reg = (uint16_t)(slot_idx);
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x1U) & 15U)));
    base_reg = (uint16_t)((base_reg) + (item_idx));
    data_seg = (uint16_t)(val_off);
    acc = (uint16_t)(status);
    mem_wr16(data_seg, (uint16_t)(base_reg), (uint16_t)(acc));
    slot_idx = (uint16_t)((slot_idx) + 1U);
    if ((int16_t)(slot_idx) <= (int16_t)(0xCU)) { goto L_0517; }
    acc = rom_fatal_trap(0U);
L_0517:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_044b;
L_051b:;
    acc = (uint16_t)(slot_idx);
L_051e:;
    return acc;
}

/* ============================================================================
 * A1E9:0524 (phys 0xA23B4..0xA2453, size=160B)
 * Math expression dependency graph (Class 8): eval
 * ============================================================================ */
uint16_t math_dep_eval_3(uint16_t chan_id, uint16_t item_idx)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0xA1E9U;
    (void)data_reg;
    slot_idx = (uint16_t)(0x0U);
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_0533:;
    if ((int16_t)(src_reg) < (int16_t)(0xCU)) { goto L_053b; }
    goto L_05bb;
L_053b:;
    base_reg = (uint16_t)(src_reg);
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x1U) & 15U)));
    base_reg = (uint16_t)((base_reg) + (mem_rd16(0xA1E9U, (uint16_t)(0x776))));
    data_seg = (uint16_t)(mem_rd16(0xA1E9U, (uint16_t)(0x778)));
    if ((mem_rd16(data_seg, (uint16_t)(base_reg))) == (0x0U)) { goto L_05b7; }
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA1E9U, (uint16_t)(0x76e))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    base_reg = (uint16_t)((base_reg) + (mem_rd16(0xA1E9U, (uint16_t)(0x76a))));
    data_seg = (uint16_t)(mem_rd16(0xA1E9U, (uint16_t)(0x76c)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + 4)));
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA1E9U, (uint16_t)(0x76e))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    base_reg = (uint16_t)((base_reg) + (mem_rd16(0xA1E9U, (uint16_t)(0x76a))));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + 2)));
    acc = (uint16_t)((acc) + (cur_val));
    status = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) - (dst_reg));
L_0580:;
    if ((int16_t)(dst_reg) >= (int16_t)(slot_idx)) { goto L_0599; }
    base_reg = (uint16_t)(dst_reg);
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x1U) & 15U)));
    base_reg = (uint16_t)((base_reg) + (chan_id));
    data_seg = (uint16_t)(item_idx);
    acc = (uint16_t)(status);
    if ((acc) == (mem_rd16(data_seg, (uint16_t)(base_reg)))) { goto L_05b7; }
    dst_reg = (uint16_t)((dst_reg) + 1U);
    goto L_0580;
L_0599:;
    base_reg = (uint16_t)(slot_idx);
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x1U) & 15U)));
    base_reg = (uint16_t)((base_reg) + (chan_id));
    data_seg = (uint16_t)(item_idx);
    acc = (uint16_t)(status);
    mem_wr16(data_seg, (uint16_t)(base_reg), (uint16_t)(acc));
    slot_idx = (uint16_t)((slot_idx) + 1U);
    if ((int16_t)(slot_idx) <= (int16_t)(0xCU)) { goto L_05b7; }
    acc = rom_fatal_trap(0U);
L_05b7:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0533;
L_05bb:;
    acc = (uint16_t)(slot_idx);
    return acc;
}

/* ============================================================================
 * A1E9:05C4 (phys 0xA2454..0xA24B2, size=95B)
 * Math expression dependency graph (Class 8): process
 * ============================================================================ */
uint16_t math_dep_process_2(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0xA1E9U;
    (void)data_reg;
    status = (uint16_t)(0xFFFFU);
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_05d1:;
    if ((int16_t)(src_reg) >= (int16_t)(0x40U)) { goto L_061a; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA1E9U, (uint16_t)(0x760))));
    data_seg = (uint16_t)(mem_rd16(0xA1E9U, (uint16_t)(0x762)));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg))) != (0x0U)) { goto L_0617; }
    status = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA1E9U, (uint16_t)(0x760))));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x1U));
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA1E9U, (uint16_t)(0x768))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xA1E9U, (uint16_t)(0x764))));
    acc = math_dep_fpu_calc(acc, mem_rd16(0xA1E9U, (uint16_t)(0x766)), src_reg);
    goto L_061a;
L_0617:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_05d1;
L_061a:;
    acc = (uint16_t)(status);
    return acc;
}

/* ============================================================================
 * A1E9:0623 (phys 0xA24B3..0xA24F0, size=62B)
 * Math expression dependency graph (Class 8): eval
 * ============================================================================ */
uint16_t math_dep_eval_4(uint16_t chan_id)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0xA1E9U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    src_reg = (uint16_t)(chan_id);
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_065a; }
    if ((int16_t)(src_reg) >= (int16_t)(0x40U)) { goto L_065a; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA1E9U, (uint16_t)(0x760))));
    data_seg = (uint16_t)(mem_rd16(0xA1E9U, (uint16_t)(0x762)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0x1U)) { goto L_065a; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA1E9U, (uint16_t)(0x760))));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    acc = (uint16_t)(src_reg);
    goto L_065d;
L_065a:;
    acc = (uint16_t)(0xFFFFU);
L_065d:;
    return acc;
}

/* ============================================================================
 * A1E9:0661 (phys 0xA24F1..0xA253A, size=74B)
 * Math expression dependency graph (Class 8): process
 * ============================================================================ */
uint16_t math_dep_process_3(void)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0xA1E9U;
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_0668:;
    if ((int16_t)(src_reg) >= (int16_t)(0x40U)) { goto L_0682; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA1E9U, (uint16_t)(0x760))));
    data_seg = (uint16_t)(mem_rd16(0xA1E9U, (uint16_t)(0x762)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0668;
L_0682:;
    mem_wr16(0x20AFU, 0x0080U, (uint16_t)(0x1U));
    acc = (uint16_t)(mem_rd16(0xA1E9U, (uint16_t)(0x764)));
    acc = (uint16_t)((acc) + (0x600U));
    acc = math_dep_fpu_calc(acc, mem_rd16(0xA1E9U, (uint16_t)(0x766)), 0x40U);
    return acc;
}

/* ============================================================================
 * A1E9:06AB (phys 0xA253B..0xA257A, size=64B)
 * Math expression dependency graph (Class 8): fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t math_dep_fpu_calc(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA1E9U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)wfm_id; (void)buf_off; (void)fp_acc; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(buf_seg);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = (uint16_t)(0xFFFFU);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(0x1U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x12), (uint16_t)(0x3U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(0x1U));
    acc = (uint16_t)((acc) - (acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x16), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x14), (uint16_t)(acc));
    fp_acc = 0.0;
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0xc), (0.0));
    return acc;
}

/* ============================================================================
 * A1E9:06EB (phys 0xA257B..0xA25EF, size=117B)
 * Math expression dependency graph (Class 8): process
 * ============================================================================ */
uint16_t math_dep_process_4(uint16_t chan_id, uint16_t item_idx, uint16_t val_off)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA1E9U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_06f5:;
    if ((int16_t)(src_reg) >= (int16_t)(0x40U)) { goto L_072a; }
    acc = math_dep_eval(src_reg, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0727; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)));
    if ((acc) != (chan_id)) { goto L_0727; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x12)));
    if ((acc) != (item_idx)) { goto L_0727; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    if ((acc) == (val_off)) { goto L_0758; }
L_0727:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_06f5;
L_072a:;
    acc = math_dep_process_2();
    src_reg = (uint16_t)(acc);
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_0758; }
    acc = math_dep_eval(src_reg, frame_bp - 4, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(chan_id);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(acc));
    acc = (uint16_t)(item_idx);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x12), (uint16_t)(acc));
    acc = (uint16_t)(val_off);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(acc));
L_0758:;
    acc = (uint16_t)(src_reg);
    return acc;
}

/* ============================================================================
 * A261:0000 (phys 0xA2610..0xA281A, size=523B)
 * Parameter DB Class 4 (wfm_store) GET handler
 * ============================================================================ */
uint16_t param_wfm_store_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA261U, ext_seg = 0xA261U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)val_off; (void)val_seg; (void)fp_tmp;
    if ((obj_id) != (0xEU)) { goto L_0077; }
    dst_reg = (uint16_t)(0x52F4U);
    data_seg = 0x2119U;
    acc = (uint16_t)(attr_id);
    if ((int16_t)(acc) <= (int16_t)(mem_rd16(0x2119U, 0x52F4U))) { goto L_0024; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0xFFFFU));
    goto L_0205;
L_0024:;
    if ((attr_id) != (0x1U)) { goto L_0038; }
    src_reg = (uint16_t)(0x52F2U);
    ext_seg = 0x2119U;
L_002f:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    goto L_0203;
L_0038:;
    acc = (uint16_t)(mem_rd16(0x2119U, 0x52F2U));
    slot_idx = (uint16_t)(acc);
    cur_val = (uint16_t)(0x1U);
L_0047:;
    acc = (uint16_t)(cur_val);
    if ((acc) == (attr_id)) { goto L_006e; }
    src_reg = (uint16_t)(slot_idx);
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)((src_reg) + (mem_rd16(0xA261U, (uint16_t)(0xb34))));
    ext_seg = (uint16_t)(mem_rd16(0xA261U, (uint16_t)(0xb36)));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x28)));
    slot_idx = (uint16_t)(acc);
    cur_val = (uint16_t)((cur_val) + 1U);
    goto L_0047;
L_006e:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(slot_idx);
    goto L_0203;
L_0077:;
    if ((obj_id) != (0xDU)) { goto L_00af; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    acc = wfm_store_eval(attr_id, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_009b; }
    goto L_0205;
L_009b:;
    if ((attr_id) != (0x101U)) { goto L_00a5; }
    goto L_0205;
L_00a5:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x1U));
    goto L_0205;
L_00af:;
    acc = wfm_store_eval(attr_id, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_00c6; }
    goto L_0205;
L_00c6:;
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x15U)) { goto L_00d1; }
    goto L_0205;
L_00d1:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0106;
    case 1U: goto L_010c;
    case 2U: goto L_0119;
    case 3U: goto L_014a;
    case 4U: goto L_0157;
    case 5U: goto L_0167;
    case 6U: goto L_0170;
    case 7U: goto L_0179;
    case 8U: goto L_0185;
    case 9U: goto L_018e;
    case 10U: goto L_0197;
    case 11U: goto L_01a0;
    case 12U: goto L_01ac;
    case 13U: goto L_0205;
    case 14U: goto L_0205;
    case 15U: goto L_01b8;
    case 16U: goto L_01c7;
    case 17U: goto L_01d0;
    case 18U: goto L_01d9;
    case 19U: goto L_01e5;
    case 20U: goto L_01ef;
    case 21U: goto L_01f9;
    default: break;
    }
L_0106:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    goto L_002f;
L_010c:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)));
    goto L_0203;
L_0119:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x22))) < (int16_t)(0x0U)) { goto L_0136; }
    acc = rom_sub_F117_05CB(1U, mem_rd16(data_seg, (uint16_t)(dst_reg + 0x22)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x24), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x26), (uint16_t)(data_reg));
L_0136:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x24)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x26)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
    goto L_0205;
L_014a:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x22)));
    goto L_0203;
L_0157:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xa)));
L_015e:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (fp_acc));
    goto L_0205;
L_0167:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xe)));
    goto L_015e;
L_0170:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x12)));
    goto L_015e;
L_0179:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 4)));
    goto L_0203;
L_0185:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x16)));
    goto L_015e;
L_018e:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x1a)));
    goto L_015e;
L_0197:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x1e)));
    goto L_015e;
L_01a0:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 6)));
    goto L_0203;
L_01ac:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 8)));
    goto L_0203;
L_01b8:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x2a)));
L_01bf:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg), (fp_acc));
    goto L_0205;
L_01c7:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x32)));
    goto L_01bf;
L_01d0:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x3a)));
    goto L_01bf;
L_01d9:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x42)));
    goto L_0203;
L_01e5:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x44)));
    goto L_015e;
L_01ef:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x48)));
    goto L_015e;
L_01f9:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x4c)));
L_0203:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
L_0205:;
    return acc;
}

/* ============================================================================
 * A261:020B (phys 0xA281B..0xA28EF, size=213B)
 * Waveform storage class (Class 4): dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t wfm_store_dispatch(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA261U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)buf_seg; (void)sample_cnt;
    acc = wfm_store_eval(wfm_id, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_022a; }
    goto L_02da;
L_022a:;
    acc = (uint16_t)(buf_off);
    acc = (uint16_t)((acc) - 1U);
    if ((uint16_t)(acc) <= (uint16_t)(0x13U)) { goto L_0236; }
    goto L_02da;
L_0236:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_02ca;
    case 1U: goto L_02a9;
    case 2U: goto L_029e;
    case 3U: goto L_0267;
    case 4U: goto L_0272;
    case 5U: goto L_02da;
    case 6U: goto L_02da;
    case 7U: goto L_027d;
    case 8U: goto L_0288;
    case 9U: goto L_0293;
    case 10U: goto L_02da;
    case 11U: goto L_02da;
    case 12U: goto L_02da;
    case 13U: goto L_02da;
    case 14U: goto L_02da;
    case 15U: goto L_02da;
    case 16U: goto L_02da;
    case 17U: goto L_02da;
    case 18U: goto L_02b4;
    case 19U: goto L_02bf;
    default: break;
    }
L_0267:;
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    acc = (uint16_t)((acc) + (0xAU));
    goto L_02d2;
L_0272:;
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    acc = (uint16_t)((acc) + (0xEU));
    goto L_02d2;
L_027d:;
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    acc = (uint16_t)((acc) + (0x16U));
    goto L_02d2;
L_0288:;
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    acc = (uint16_t)((acc) + (0x1AU));
    goto L_02d2;
L_0293:;
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    acc = (uint16_t)((acc) + (0x1EU));
    goto L_02d2;
L_029e:;
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    acc = (uint16_t)((acc) + (0x22U));
    goto L_02d2;
L_02a9:;
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    acc = (uint16_t)((acc) + (0x24U));
    goto L_02d2;
L_02b4:;
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    acc = (uint16_t)((acc) + (0x44U));
    goto L_02d2;
L_02bf:;
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    acc = (uint16_t)((acc) + (0x48U));
    goto L_02d2;
L_02ca:;
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    acc = (uint16_t)((acc) + 1U);
    acc = (uint16_t)((acc) + 1U);
L_02d2:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
L_02da:;
    return acc;
}

/* ============================================================================
 * A261:02E0 (phys 0xA28F0..0xA2A96, size=423B)
 * Parameter DB Class 4 (wfm_store) SET handler
 * ============================================================================ */
uint16_t param_wfm_store_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA261U, ext_seg = 0xA261U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)val_off; (void)val_seg; (void)fp_acc; (void)fp_tmp;
    acc = wfm_store_eval(attr_id, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_02ff; }
    goto L_0481;
L_02ff:;
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x15U)) { goto L_030a; }
    goto L_0481;
L_030a:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_033f;
    case 1U: goto L_034d;
    case 2U: goto L_0481;
    case 3U: goto L_035c;
    case 4U: goto L_0386;
    case 5U: goto L_03a2;
    case 6U: goto L_03b1;
    case 7U: goto L_03c1;
    case 8U: goto L_03d0;
    case 9U: goto L_03e0;
    case 10U: goto L_03f0;
    case 11U: goto L_0400;
    case 12U: goto L_040e;
    case 13U: goto L_0481;
    case 14U: goto L_0481;
    case 15U: goto L_041c;
    case 16U: goto L_042b;
    case 17U: goto L_043a;
    case 18U: goto L_0449;
    case 19U: goto L_0457;
    case 20U: goto L_0466;
    case 21U: goto L_0475;
    default: break;
    }
L_033f:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_0481;
L_034d:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(acc));
    goto L_0481;
L_035c:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x22), (uint16_t)(acc));
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x22))) >= (int16_t)(0x0U)) { goto L_0371; }
    goto L_0481;
L_0371:;
    acc = rom_sub_F117_05CB(1U, acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x24), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x26), (uint16_t)(data_reg));
    goto L_0481;
L_0386:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0xa), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
L_0393:;
    acc = wfm_store_fpu_scale(dst_reg, status);
    goto L_0481;
L_03a2:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0xe), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
    goto L_0393;
L_03b1:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x12), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
    goto L_0481;
L_03c1:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(acc));
    goto L_0481;
L_03d0:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x16), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
    goto L_0481;
L_03e0:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x1a), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
    goto L_0481;
L_03f0:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x1e), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
    goto L_0481;
L_0400:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(acc));
    goto L_0481;
L_040e:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(acc));
    goto L_0481;
L_041c:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x2a), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    goto L_0481;
L_042b:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x32), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    goto L_0481;
L_043a:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x3a), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    goto L_0481;
L_0449:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x42), (uint16_t)(acc));
    goto L_0481;
L_0457:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x44), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
    goto L_0481;
L_0466:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x48), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
    goto L_0481;
L_0475:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x4c), (uint16_t)(acc));
L_0481:;
    return acc;
}

/* ============================================================================
 * A261:0487 (phys 0xA2A97..0xA2AE4, size=78B)
 * Waveform storage class (Class 4): eval
 * ============================================================================ */
uint16_t wfm_store_eval(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA261U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)buf_off; (void)buf_seg;
    if ((int16_t)(wfm_id) < (int16_t)(0x0U)) { goto L_04cf; }
    if ((int16_t)(wfm_id) > (int16_t)(0x101U)) { goto L_04cf; }
    dst_reg = (uint16_t)(wfm_id);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA261U, (uint16_t)(0xb34))));
    data_seg = (uint16_t)(mem_rd16(0xA261U, (uint16_t)(0xb36)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)((acc) | (mem_rd16(data_seg, (uint16_t)(dst_reg + 2))));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_04cf; }
    dst_reg = (uint16_t)(wfm_id);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA261U, (uint16_t)(0xb34))));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
    acc = (uint16_t)(0x1U);
    goto L_04d1;
L_04cf:;
    acc = (uint16_t)((acc) - (acc));
L_04d1:;
    return acc;
}

/* ============================================================================
 * A261:04D5 (phys 0xA2AE5..0xA2BD1, size=237B)
 * Waveform storage class (Class 4): process
 * ============================================================================ */
uint16_t wfm_store_process(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA261U, ext_seg = 0xA261U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)sample_cnt; (void)scale_idx;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    status = (uint16_t)(acc);
    acc = param_wfm_store_set(0x101U, wfm_id, buf_off, buf_seg);
    acc = (uint16_t)(wfm_id);
    base_reg = (uint16_t)(0x511U);
    cnt_reg = (uint16_t)(0x3U);
L_0503:;
    base_reg = (uint16_t)((base_reg) + 1U);
    base_reg = (uint16_t)((base_reg) + 1U);
    cmp_lhs = (uint16_t)(acc); cmp_rhs = (uint16_t)(mem_rd16(0xA261U, (uint16_t)(base_reg)));
    if (--cnt_reg != 0U) { goto L_0503; }
    if ((cmp_lhs) == (cmp_rhs)) { goto L_050f; }
    goto L_0595;
L_050f:;
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg))) + ((uint8_t)(acc & 0xFFU))));
    mem_wr16(data_seg, (uint16_t)(base_reg + src_reg), (uint16_t)((mem_rd16(data_seg, (uint16_t)(base_reg + src_reg))) + (acc)));
    acc = (uint16_t)((acc) | (0x1F00U));
    acc = (uint16_t)((acc) + (0x54DU));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_0524; }
L_051f:;
L_0524:;
    acc = wfm_store_eval(status, 0U, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0548; }
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) == (mem_rd16(ext_seg, (uint16_t)(src_reg)))) { goto L_059a; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x28)));
    status = (uint16_t)(acc);
    goto L_051f;
L_0548:;
    status = (uint16_t)((status) + 1U);
    goto L_051f;
L_054d:;
    acc = wfm_store_eval(status, frame_bp - 6, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0577; }
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    if ((acc) == (mem_rd16(ext_seg, (uint16_t)(src_reg)))) { goto L_059a; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x28)));
    status = (uint16_t)(acc);
    goto L_054d;
L_0577:;
    status = (uint16_t)((status) + 1U);
    goto L_054d;
L_057c:;
    acc = wfm_store_eval(status, frame_bp - 6, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_059a; }
    status = (uint16_t)((status) + 1U);
    goto L_057c;
L_0595:;
    status = (uint16_t)(0xFFFFU);
L_059a:;
    if ((status) != (0x101U)) { goto L_05ad; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    acc = (uint16_t)(0xFFFFU);
    goto L_05bc;
L_05ad:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x28)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = (uint16_t)(status);
L_05bc:;
    return acc;
}

/* ============================================================================
 * A261:05C2 (phys 0xA2BD2..0xA2BDD, size=12B)
 * Waveform storage class (Class 4): get_state
 * ============================================================================ */
uint16_t wfm_store_get_state(void)
{
    uint16_t acc = 0U;
    acc = (uint16_t)(0xFFFFU);
    return acc;
}

/* ============================================================================
 * A261:05CE (phys 0xA2BDE..0xA2D2E, size=337B)
 * Waveform storage class (Class 4): process
 * ============================================================================ */
uint16_t wfm_store_process_2(uint16_t wfm_id)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA261U, ext_seg = 0xA261U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)cur_val; (void)slot_idx;
    if ((wfm_id) == (0x0U)) { goto L_05df; }
    goto L_06d6;
L_05df:;
    acc = (uint16_t)(0xFFFEU);
    goto L_0719;
L_05e5:;
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA261U, (uint16_t)(0xb34))));
    data_seg = (uint16_t)(mem_rd16(0xA261U, (uint16_t)(0xb36)));
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA261U, (uint16_t)(0xb3c))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xA261U, (uint16_t)(0xb38))));
    data_reg = (uint16_t)(mem_rd16(0xA261U, (uint16_t)(0xb3a)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
    acc = wfm_store_fpu_calc(acc, data_reg, src_reg);
    if ((int16_t)(src_reg) <= (int16_t)(mem_rd16(0x2119U, 0x52F2U))) { goto L_069b; }
    acc = (uint16_t)(mem_rd16(0x2119U, 0x52F2U));
    if ((acc) == (0xFFFFU)) { goto L_069b; }
    acc = (uint16_t)(src_reg);
    acc = (uint16_t)((acc) - 1U);
    status = (uint16_t)(acc);
L_062c:;
    if ((int16_t)(status) < (int16_t)(0x1U)) { goto L_064f; }
    dst_reg = (uint16_t)(status);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA261U, (uint16_t)(0xb34))));
    data_seg = (uint16_t)(mem_rd16(0xA261U, (uint16_t)(0xb36)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)((acc) | (mem_rd16(data_seg, (uint16_t)(dst_reg + 2))));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_064f; }
    status = (uint16_t)((status) - 1U);
    goto L_062c;
L_064f:;
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA261U, (uint16_t)(0xb34))));
    data_seg = (uint16_t)(mem_rd16(0xA261U, (uint16_t)(0xb36)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(status);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA261U, (uint16_t)(0xb34))));
    base_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    ext_seg = mem_rd16(data_seg, (uint16_t)((dst_reg) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg + 0x28)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x28), (uint16_t)(acc));
    base_reg = (uint16_t)(status);
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x1U) & 15U)));
    base_reg = (uint16_t)((base_reg) + (mem_rd16(0xA261U, (uint16_t)(0xb34))));
    ext_seg = (uint16_t)(mem_rd16(0xA261U, (uint16_t)(0xb36)));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((base_reg) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x28), (uint16_t)(src_reg));
    goto L_06cb;
L_069b:;
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA261U, (uint16_t)(0xb34))));
    data_seg = (uint16_t)(mem_rd16(0xA261U, (uint16_t)(0xb36)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    acc = (uint16_t)(mem_rd16(0x2119U, 0x52F2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x28), (uint16_t)(acc));
    mem_wr16(0x2119U, 0x52F2U, (uint16_t)(src_reg));
L_06cb:;
    mem_wr16(0x2119U, 0x52F4U, (uint16_t)((mem_rd16(0x2119U, 0x52F4U)) + 1U));
    acc = (uint16_t)(src_reg);
    goto L_0719;
L_06d6:;
    if ((int16_t)(wfm_id) < (int16_t)(0x0U)) { goto L_0707; }
    if ((wfm_id) != (0x101U)) { goto L_06e6; }
    goto L_05df;
L_06e6:;
    dst_reg = (uint16_t)(wfm_id);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA261U, (uint16_t)(0xb34))));
    data_seg = (uint16_t)(mem_rd16(0xA261U, (uint16_t)(0xb36)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)((acc) | (mem_rd16(data_seg, (uint16_t)(dst_reg + 2))));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0701; }
    goto L_05df;
L_0701:;
    src_reg = (uint16_t)(wfm_id);
    goto L_05e5;
L_0707:;
    acc = wfm_store_eval_2();
    src_reg = (uint16_t)(acc);
    if ((acc) == (0xFFFFU)) { goto L_0716; }
    goto L_05e5;
L_0716:;
    acc = (uint16_t)(0xFFFFU);
L_0719:;
    return acc;
}

/* ============================================================================
 * A261:071F (phys 0xA2D2F..0xA2D61, size=51B)
 * Waveform storage class (Class 4): eval
 * ============================================================================ */
uint16_t wfm_store_eval_2(void)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0xA261U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    src_reg = (uint16_t)(0x1U);
L_0727:;
    if ((int16_t)(src_reg) >= (int16_t)(0x101U)) { goto L_074b; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA261U, (uint16_t)(0xb34))));
    data_seg = (uint16_t)(mem_rd16(0xA261U, (uint16_t)(0xb36)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)((acc) | (mem_rd16(data_seg, (uint16_t)(dst_reg + 2))));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0748; }
    acc = (uint16_t)(src_reg);
    goto L_074e;
L_0748:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0727;
L_074b:;
    acc = (uint16_t)(0xFFFFU);
L_074e:;
    return acc;
}

/* ============================================================================
 * A261:0752 (phys 0xA2D62..0xA2DC4, size=99B)
 * Waveform storage class (Class 4): coord
 * ============================================================================ */
uint16_t wfm_store_coord(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    acc = wfm_store_process_2(wfm_id);
    slot_idx = (uint16_t)(acc);
    if ((slot_idx) != (0xFFFFU)) { goto L_0773; }
L_076e:;
    acc = (uint16_t)(0xFFFFU);
    goto L_07af;
L_0773:;
    acc = wfm_sched_q_process(buf_off, 0xFFFFU);
    status = (uint16_t)(acc);
    if ((int16_t)(status) >= (int16_t)(0x0U)) { goto L_0798; }
    acc = wfm_store_eval_3(wfm_id);
    goto L_076e;
L_0798:;
    acc = param_wfm_store_set(wfm_id, 0x3U, frame_bp - 2, 0x1130U);
    acc = (uint16_t)(wfm_id);
L_07af:;
    return acc;
}

/* ============================================================================
 * A261:07B5 (phys 0xA2DC5..0xA2E51, size=141B)
 * Waveform storage class (Class 4): fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t wfm_store_fpu_calc(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA261U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)wfm_id; (void)fp_acc; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(buf_seg);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x400U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x22), (uint16_t)(0xFFFFU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x24), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x26), (uint16_t)(0x0U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA261U, (uint16_t)(0xb3e)));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0xa), (mem_fpu_rd64_bits(mem_rd64(0xA261U, (uint16_t)(0xb3e)))));
    fp_acc = 0.0;
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0xe), (0.0));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA261U, (uint16_t)(0xb3e)));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x12), (mem_fpu_rd64_bits(mem_rd64(0xA261U, (uint16_t)(0xb3e)))));
    fp_acc = 0.0;
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(0x7U));
    fp_acc = 0.0;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x2a), (0.0));
    fp_acc = 0.0;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x32), (0.0));
    fp_acc = 0.0;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x3a), (0.0));
    fp_acc = 0.0;
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x44), (0.0));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x4c), (uint16_t)(0x0U));
    acc = wfm_store_fpu_scale(dst_reg, buf_off);
    return acc;
}

/* ============================================================================
 * A261:0842 (phys 0xA2E52..0xA2F90, size=319B)
 * Waveform storage class (Class 4): eval
 * ============================================================================ */
uint16_t wfm_store_eval_3(uint16_t wfm_id)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA261U, ext_seg = 0xA261U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)cur_val; (void)slot_idx;
    if ((int16_t)(wfm_id) >= (int16_t)(0x0U)) { goto L_0853; }
    goto L_097b;
L_0853:;
    if ((int16_t)(wfm_id) < (int16_t)(0x101U)) { goto L_085d; }
    goto L_097b;
L_085d:;
    dst_reg = (uint16_t)(wfm_id);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA261U, (uint16_t)(0xb34))));
    data_seg = (uint16_t)(mem_rd16(0xA261U, (uint16_t)(0xb36)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)((acc) | (mem_rd16(data_seg, (uint16_t)(dst_reg + 2))));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0878; }
    goto L_097b;
L_0878:;
    src_reg = (uint16_t)(wfm_id);
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)((src_reg) + (mem_rd16(0xA261U, (uint16_t)(0xb34))));
    ext_seg = (uint16_t)(mem_rd16(0xA261U, (uint16_t)(0xb36)));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x22))) < (int16_t)(0x0U)) { goto L_08ac; }
    src_reg = (uint16_t)(wfm_id);
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)((src_reg) + (mem_rd16(0xA261U, (uint16_t)(0xb34))));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = rom_sub_F117_04C8(1U, mem_rd16(data_seg, (uint16_t)(dst_reg + 0x22)));
L_08ac:;
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) - 1U);
    status = (uint16_t)(acc);
L_08b3:;
    if ((int16_t)(status) < (int16_t)(0x1U)) { goto L_08d6; }
    dst_reg = (uint16_t)(status);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA261U, (uint16_t)(0xb34))));
    data_seg = (uint16_t)(mem_rd16(0xA261U, (uint16_t)(0xb36)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)((acc) | (mem_rd16(data_seg, (uint16_t)(dst_reg + 2))));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_08d6; }
    status = (uint16_t)((status) - 1U);
    goto L_08b3;
L_08d6:;
    if ((int16_t)(status) < (int16_t)(0x1U)) { goto L_0912; }
    dst_reg = (uint16_t)(status);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA261U, (uint16_t)(0xb34))));
    data_seg = (uint16_t)(mem_rd16(0xA261U, (uint16_t)(0xb36)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(wfm_id);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA261U, (uint16_t)(0xb34))));
    src_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    ext_seg = mem_rd16(data_seg, (uint16_t)((dst_reg) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x28)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x28), (uint16_t)(acc));
    goto L_0957;
L_0912:;
    src_reg = (uint16_t)(wfm_id);
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)((src_reg) + (mem_rd16(0xA261U, (uint16_t)(0xb34))));
    ext_seg = (uint16_t)(mem_rd16(0xA261U, (uint16_t)(0xb36)));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x28)));
    if ((acc) != (0xFFFFU)) { goto L_0939; }
    mem_wr16(0x2119U, 0x52F2U, (uint16_t)(0xFFFFU));
    goto L_0957;
L_0939:;
    dst_reg = (uint16_t)(wfm_id);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA261U, (uint16_t)(0xb34))));
    data_seg = (uint16_t)(mem_rd16(0xA261U, (uint16_t)(0xb36)));
    src_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    ext_seg = mem_rd16(data_seg, (uint16_t)((dst_reg) + 2U));
    dst_reg = (uint16_t)(0x52F2U);
    data_seg = 0x2119U;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x28)));
    mem_wr16(0x2119U, 0x52F2U, (uint16_t)(acc));
L_0957:;
    dst_reg = (uint16_t)(wfm_id);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA261U, (uint16_t)(0xb34))));
    data_seg = (uint16_t)(mem_rd16(0xA261U, (uint16_t)(0xb36)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x0U));
    mem_wr16(0x2119U, 0x52F4U, (uint16_t)((mem_rd16(0x2119U, 0x52F4U)) - 1U));
    acc = (uint16_t)(wfm_id);
L_097b:;
    return acc;
}

/* ============================================================================
 * A261:0981 (phys 0xA2F91..0xA3010, size=128B)
 * Waveform storage class (Class 4): process
 * ============================================================================ */
uint16_t wfm_store_process_3(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0xA261U, ext_seg = 0xA261U;
    status = (uint16_t)(0x0U);
L_098c:;
    if ((int16_t)(status) >= (int16_t)(0x101U)) { goto L_09b2; }
    dst_reg = (uint16_t)(status);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA261U, (uint16_t)(0xb34))));
    data_seg = (uint16_t)(mem_rd16(0xA261U, (uint16_t)(0xb36)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x0U));
    status = (uint16_t)((status) + 1U);
    goto L_098c;
L_09b2:;
    acc = (uint16_t)(mem_rd16(0xA261U, (uint16_t)(0xb46)));
    data_reg = (uint16_t)(mem_rd16(0xA261U, (uint16_t)(0xb48)));
    mem_wr16(0x2119U, 0x0404U, (uint16_t)(acc));
    mem_wr16(0x2119U, 0x0406U, (uint16_t)(data_reg));
    acc = wfm_store_fpu_calc(mem_rd16(0x2119U, 0x0404U), data_reg, 0x101U);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x404)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg + 0x404) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x28), (uint16_t)(0xFFFFU));
    mem_wr16(0x2119U, 0x52F2U, (uint16_t)(0x101U));
    mem_wr16(0x2119U, 0x52F4U, (uint16_t)(0x0U));
    return acc;
}

/* ============================================================================
 * A261:0A01 (phys 0xA3011..0xA306C, size=92B)
 * Waveform storage class (Class 4): eval
 * ============================================================================ */
uint16_t wfm_store_eval_4(void)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA261U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)cur_val; (void)slot_idx;
    status = (uint16_t)(0x0U);
L_0a0e:;
    if ((int16_t)(status) >= (int16_t)(0x101U)) { goto L_0a57; }
    dst_reg = (uint16_t)(status);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA261U, (uint16_t)(0xb34))));
    data_seg = (uint16_t)(mem_rd16(0xA261U, (uint16_t)(0xb36)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(data_reg);
    acc = (uint16_t)((acc) | (data_reg));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0a52; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x22))) < (int16_t)(0x0U)) { goto L_0a52; }
    acc = rom_sub_F117_05CB(1U, mem_rd16(data_seg, (uint16_t)(dst_reg + 0x22)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x24), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x26), (uint16_t)(data_reg));
L_0a52:;
    status = (uint16_t)((status) + 1U);
    goto L_0a0e;
L_0a57:;
    return acc;
}

/* ============================================================================
 * A261:0A5D (phys 0xA306D..0xA312B, size=191B)
 * Waveform storage class (Class 4): fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t wfm_store_fpu_scale(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t cur_val = 0U;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA261U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)cur_val; (void)slot_idx; (void)tmp_val; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    status = (uint16_t)(acc);
    fp_acc = (double)(int16_t)(mem_rd16(0xA261U, (uint16_t)(0xb4a)));
    fp_val = ((double)(int16_t)(mem_rd16(0xA261U, (uint16_t)(0xb4a))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xa)));
    cmp_lhs = ((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xa)))) < (fp_val)) ? 0U : (((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xa)))) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0a8b; }
    fp_acc = 1.0;
    goto L_0a92;
L_0a8b:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xa)));
L_0a92:;
    fp_acc = (fp_acc / mem_fpu_rd64_bits(mem_rd64(0xA261U, (uint16_t)(0xb4c))));
    tmp_val = (uint16_t)(int16_t)(fp_acc);
    acc = param_wfm_store_set(status, 0x8U, frame_bp - 0xe, 0x1130U);
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0xEU));
    acc = boxcar_fpu_scale(0x7FFEU, acc, buf_off, frame_bp - 0xe, 0x1130U);
    slot_idx = (uint16_t)(int16_t)(fp_acc);
    acc = param_wfm_store_set(status, 0xAU, frame_bp - 6, 0x1130U);
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0xEU));
    acc = boxcar_fpu_scale(0x8002U, acc, buf_off, frame_bp - 0xe, 0x1130U);
    cur_val = (uint16_t)(int16_t)(fp_acc);
    acc = param_wfm_store_set(status, 0x9U, frame_bp - 0xa, 0x1130U);
    return acc;
}

/* ============================================================================
 * A261:0B1C (phys 0xA312C..0xA313B, size=16B)
 * Waveform storage class (Class 4): get_state
 * ============================================================================ */
uint16_t wfm_store_get_state_2(void)
{
    uint16_t acc = 0U;
    acc = (uint16_t)(mem_rd16(0x2119U, 0x52F4U));
    return acc;
}

/* ============================================================================
 * A317:0000 (phys 0xA3170..0xA3178, size=9B)
 * Executive command opcode 5,14,16,59... handler: Measurement database & recalc engine (get_state)
 * ============================================================================ */
uint16_t exec_cmd_005_meas_db_get_state(void)
{
    uint16_t acc = 0U;
    return acc;
}

/* ============================================================================
 * A317:0009 (phys 0xA3179..0xA3181, size=9B)
 * Executive command opcode 6 handler: Measurement database & recalc engine (get_state)
 * ============================================================================ */
uint16_t exec_cmd_006_meas_db_get_state(void)
{
    uint16_t acc = 0U;
    return acc;
}

/* ============================================================================
 * A317:0012 (phys 0xA3182..0xA318A, size=9B)
 * Executive command opcode 7 handler: Measurement database & recalc engine (get_state)
 * ============================================================================ */
uint16_t exec_cmd_007_meas_db_get_state(void)
{
    uint16_t acc = 0U;
    return acc;
}

/* ============================================================================
 * A317:001B (phys 0xA318B..0xA31E3, size=89B)
 * Measurement database & recalc engine: process
 * ============================================================================ */
uint16_t meas_db_process(void)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    status = (uint16_t)(0x0U);
L_0028:;
    if ((int16_t)(status) >= (int16_t)(0x8U)) { goto L_006c; }
    acc = param_wfm_attr_get(status, 0x8U, frame_bp - 4, 0x1130U);
    if ((slot_idx) != (0x3U)) { goto L_0067; }
    acc = param_trace_desc_get(status, 0x1U, frame_bp - 6, 0x1130U);
    if ((cur_val) != (0x1U)) { goto L_0067; }
    acc = (uint16_t)(0x1U);
    goto L_006e;
L_0067:;
    status = (uint16_t)((status) + 1U);
    goto L_0028;
L_006c:;
    acc = (uint16_t)((acc) - (acc));
L_006e:;
    return acc;
}

/* ============================================================================
 * A317:0074 (phys 0xA31E4..0xA3316, size=307B)
 * Initialize measurement database records and locks
 * ============================================================================ */
void meas_db_init(void)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA317U;
    (void)attr_val; (void)cur_val; (void)step_cnt; (void)tmp_val;
    acc = (uint16_t)(mem_rd16(0xA317U, (uint16_t)(0x1858)));
    data_reg = (uint16_t)(mem_rd16(0xA317U, (uint16_t)(0x185a)));
    acc = (uint16_t)((acc) + (0x18U));
    attr_val = (uint16_t)(acc);
    step_cnt = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x3U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x3U));
    acc = (uint16_t)(mem_rd16(0xA317U, (uint16_t)(0x1858)));
    data_reg = (uint16_t)(mem_rd16(0xA317U, (uint16_t)(0x185a)));
    attr_val = (uint16_t)(acc);
    step_cnt = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x2U));
    mem_wr16(0x3C00U, 0x0142U, (uint16_t)(0x1U));
    mem_wr16(0x3C00U, 0x0144U, (uint16_t)(0x1U));
    mem_wr16(0x3C00U, 0x0158U, (uint16_t)(0xFFFFU));
    mem_wr16(0x265EU, 0x0000U, (uint16_t)(0xFFFFU));
    mem_wr16(0x265EU, 0x0036U, (uint16_t)(0xFFFFU));
    acc = (uint16_t)(mem_rd16(0xA317U, (uint16_t)(0x186c)));
    data_reg = (uint16_t)(mem_rd16(0xA317U, (uint16_t)(0x186e)));
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(data_reg);
    status = (uint16_t)(0x0U);
L_00f5:;
    if ((int16_t)(status) >= (int16_t)(0x4EU)) { goto L_0110; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    limit_val = (uint16_t)((limit_val) + (0x4U));
    status = (uint16_t)((status) + 1U);
    goto L_00f5;
L_0110:;
    mem_wr16(0x265EU, 0x00A4U, (uint16_t)(0x0U));
    mem_wr16(0x265EU, 0x00A8U, (uint16_t)(0x3U));
    status = (uint16_t)(0x0U);
L_0124:;
    if ((int16_t)(status) >= (int16_t)(0x8U)) { goto L_015f; }
    slot_idx = (uint16_t)(0x0U);
L_012f:;
    if ((int16_t)(slot_idx) >= (int16_t)(0x8U)) { goto L_015a; }
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA317U, (uint16_t)(0x1874))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    src_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(slot_idx);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA317U, (uint16_t)(0x1870))));
    data_seg = (uint16_t)(mem_rd16(0xA317U, (uint16_t)(0x1872)));
    dst_reg = (uint16_t)((dst_reg) + (src_reg));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(0x0U));
    slot_idx = (uint16_t)((slot_idx) + 1U);
    goto L_012f;
L_015a:;
    status = (uint16_t)((status) + 1U);
    goto L_0124;
L_015f:;
    acc = disp_panel_ipc_send();
    cur_val = (uint16_t)(0x2U);
    acc = param_timebase_set(0U, 0xDU, frame_bp - 6, 0x1130U);
    mem_wr16(0x3C00U, 0x015CU, (uint16_t)(0x0U));
    mem_wr16(0x3C00U, 0x0162U, (uint16_t)(0x0U));
    mem_wr16(0x3C00U, 0x0164U, (uint16_t)(0x0U));
    mem_wr16(0x3C00U, 0x0166U, (uint16_t)(0x0U));
    return;
}

/* ============================================================================
 * A317:01A7 (phys 0xA3317..0xA332D, size=23B)
 * Executive command opcode 57 handler: Measurement database & recalc engine (set_state)
 * ============================================================================ */
uint16_t exec_cmd_057_meas_db_set_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA317U, ext_seg = 0xA317U;
    (void)msg_off; (void)msg_seg; (void)dst_reg; (void)data_seg;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    dst_reg = (uint16_t)(0x0142U);
    data_seg = 0x3C00U;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 8)));
    mem_wr16(0x3C00U, 0x0142U, (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * A317:01BE (phys 0xA332E..0xA338E, size=97B)
 * Measurement database & recalc engine: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t meas_db_fpu_calc(uint16_t meas_id)
{
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, data_seg = 0xA317U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_acc; (void)fp_tmp; (void)data_reg;
    acc = (uint16_t)(meas_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA317U, (uint16_t)(0x188a))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA317U, (uint16_t)(0x1886))));
    data_seg = (uint16_t)(mem_rd16(0xA317U, (uint16_t)(0x1888)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    acc = (uint16_t)(meas_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA317U, (uint16_t)(0x188a))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA317U, (uint16_t)(0x1886))));
    fp_acc = 0.0;
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 2), (0.0));
    acc = (uint16_t)(meas_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA317U, (uint16_t)(0x188a))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA317U, (uint16_t)(0x1886))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(0x0U));
    acc = (uint16_t)(meas_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA317U, (uint16_t)(0x188a))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA317U, (uint16_t)(0x1886))));
    fp_acc = 0.0;
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 8), (0.0));
    return acc;
}

/* ============================================================================
 * A317:021F (phys 0xA338F..0xA3420, size=146B)
 * Measurement database & recalc engine: coord
 * ============================================================================ */
uint16_t meas_db_coord(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off, uint16_t out_seg, uint16_t mode)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA317U;
    (void)meas_id; (void)chan_id; (void)slot_idx; (void)out_off; (void)out_seg; (void)mode;
    if ((mem_rd16(0x3C00U, 0x015CU)) == (0x0U)) { goto L_023d; }
    acc = wfm_fpu_ipc_send();
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x1U));
    goto L_0244;
L_023d:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
L_0244:;
    acc = param_meas_global_get(acc, 0U, frame_bp - 2, 0x1130U);
    if ((status) != (0x1U)) { goto L_0269; }
    acc = meas_global_process_2();
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x1U));
    goto L_0270;
L_0269:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
L_0270:;
    if ((mem_rd16(0x264BU, 0x0022U)) != (0x0U)) { goto L_029f; }
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x26BDU, 0x0002U), 0x1U);
    mem_wr16(0x264BU, 0x0022U, (uint16_t)(0x1U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x1U));
    goto L_02a6;
L_029f:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
L_02a6:;
    acc = wfm_attr_ipc_send_2();
    return acc;
}

/* ============================================================================
 * A317:02B1 (phys 0xA3421..0xA3462, size=66B)
 * Measurement database & recalc engine: process
 * ============================================================================ */
uint16_t meas_db_process_2(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx)
{
    uint16_t acc = 0U;
    acc = wfm_attr_eval_3();
    if ((slot_idx) == (0x0U)) { goto L_02d9; }
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x26BDU, 0x0002U));
    mem_wr16(0x264BU, 0x0022U, (uint16_t)(0x0U));
L_02d9:;
    if ((chan_id) == (0x0U)) { goto L_02e4; }
    acc = meas_global_get_state();
L_02e4:;
    if ((meas_id) == (0x0U)) { goto L_02ef; }
    acc = wfm_fpu_dispatch();
L_02ef:;
    return acc;
}

/* ============================================================================
 * A317:02F3 (phys 0xA3463..0xA393D, size=1243B)
 * Measurement database & recalc engine: coord
 * ============================================================================ */
uint16_t meas_db_coord_2(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx)
{
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t dst_idx = 0U;
    uint16_t err_code = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t row_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA317U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)cur_val; (void)dst_idx; (void)row_idx; (void)step_cnt; (void)data_reg;
    src_reg = (uint16_t)(slot_idx);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = (uint16_t)((acc) + (0xFFFFU));
    status = (uint16_t)(acc);
    if ((int16_t)(status) < (int16_t)(0x0U)) { goto L_032c; }
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0321; }
    acc = (uint16_t)(mem_rd16(0x2B2EU, 0x0000U));
    acc = (uint16_t)((acc) - 1U);
    if ((int16_t)(acc) < (int16_t)(status)) { goto L_032c; }
L_0321:;
    if ((src_reg) != (0x1U)) { goto L_0344; }
    if ((int16_t)(status) <= (int16_t)(0x7U)) { goto L_0344; }
L_032c:;
    acc = (uint16_t)(0xFBU);
L_0338:;
    acc = rom_report_instrument_error(1U, acc);
    goto L_07c8;
L_0344:;
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_035f; }
    if ((int16_t)(status) <= (int16_t)(0x7U)) { goto L_035f; }
    acc = acq_main_fpu_calc(meas_id, chan_id);
    goto L_07c8;
L_035f:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = rom_str_len(2U, mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1c)), mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1e)));
    if ((int16_t)(acc) <= (int16_t)(0x37U)) { goto L_0383; }
    acc = (uint16_t)(0xE4U);
    goto L_0338;
L_0383:;
    acc = meas_db_coord(frame_bp - 0x16, 0x1130U, frame_bp - 0x18, 0x1130U, frame_bp - 0x1a, 0x1130U);
    mem_wr16(0x264BU, 0x001EU, (uint16_t)(0x0U));
    mem_wr16(0x264BU, 0x0020U, (uint16_t)(0x0U));
    acc = param_wfm_attr_get(status, 0x1U, frame_bp - 0x14, 0x1130U);
    if ((chan_idx) != (0x0U)) { goto L_03cb; }
    acc = (uint16_t)(0x1U);
    goto L_03cd;
L_03cb:;
    acc = (uint16_t)((acc) - (acc));
L_03cd:;
    limit_val = (uint16_t)(acc);
    if ((limit_val) != (0x0U)) { goto L_03d9; }
    goto L_0487;
L_03d9:;
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA317U, (uint16_t)(0x18a4))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA317U, (uint16_t)(0x18a0))));
    data_seg = (uint16_t)(mem_rd16(0xA317U, (uint16_t)(0x18a2)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    acc = meas_db_fpu_calc_2();
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA317U, (uint16_t)(0x1874))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA317U, (uint16_t)(0x1870))));
    data_seg = (uint16_t)(mem_rd16(0xA317U, (uint16_t)(0x1872)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    flags = (uint16_t)(acc);
    acc = param_trace_state_get(status, 0x5U, frame_bp - 0x7e, 0x1130U);
    acc = param_trace_desc_get(status, 0x1U, frame_bp - 6, 0x1130U);
    acc = param_trace_state_get(status, 0x3U, frame_bp - 0x10, 0x1130U);
    acc = param_trace_desc_get(status, 0x1FU, frame_bp - 0x1e, 0x1130U);
    acc = param_trace_desc_get(status, 0xFU, frame_bp - 0x24, 0x1130U);
    acc = param_channel_cfg_get(status, 0x7U, frame_bp - 0xc, 0x1130U);
L_0487:;
    acc = rom_display_lock_update(0U);
    acc = meas_db_fpu_calc(status);
    if ((limit_val) == (0x0U)) { goto L_04b5; }
    if ((rec_off) != (0x1U)) { goto L_04b5; }
    acc = meas_db_commit(status, 0U, 0x1U);
L_04b5:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = param_trace_state_set(status, 0U, mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1c)), mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1e)));
    if ((mem_rd16(0x264BU, 0x0034U)) != (0x0U)) { goto L_04d9; }
    goto L_06bf;
L_04d9:;
    if ((limit_val) != (0x0U)) { goto L_04e2; }
    goto L_069b;
L_04e2:;
    acc = param_math_expr_get(0U, 0x2U, frame_bp - 0x22, 0x1130U);
    acc = param_math_expr_set(0U, 0x2U, frame_bp - 0x24, 0x1130U);
    acc = param_trace_state_set(status, 0U, frame_bp - 0x7e, 0x1130U);
    acc = param_math_expr_set(0U, 0x2U, frame_bp - 0x22, 0x1130U);
    cur_val = (uint16_t)(0x0U);
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0144U));
    if ((acc) != (0x2U)) { goto L_0553; }
    if ((flags) != (0x0U)) { goto L_054d; }
    acc = (uint16_t)(0x1U);
    goto L_0550;
L_054d:;
    acc = (uint16_t)(0x2U);
L_0550:;
    cur_val = (uint16_t)(acc);
L_0553:;
    acc = param_channel_cfg_set(status, 0x9U, frame_bp - 4, 0x1130U);
    acc = param_trace_desc_set(status, 0x1U, frame_bp - 6, 0x1130U);
    acc = param_trace_desc_set(status, 0x1FU, frame_bp - 0x1e, 0x1130U);
    acc = param_channel_cfg_set(status, 0x7U, frame_bp - 0xc, 0x1130U);
    acc = tbc_sync_fpu_scale(status, 0U);
    if ((tmp_val) != (0x1U)) { goto L_05c6; }
    acc = tbc_sync_fpu_scale(status, 0x1U);
L_05c6:;
    acc = param_trace_desc_get(status, 0x29U, frame_bp - 0x20, 0x1130U);
    acc = param_trace_desc_set(status, 0x1EU, frame_bp - 0x20, 0x1130U);
    acc = (uint16_t)(mem_rd16(0x265EU, 0x006CU));
    row_idx = (uint16_t)(acc);
    ui_notify_change();
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA317U, (uint16_t)(0x1874))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA317U, (uint16_t)(0x1870))));
    data_seg = (uint16_t)(mem_rd16(0xA317U, (uint16_t)(0x1872)));
    acc = (uint16_t)(rec_off);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x22), (uint16_t)(acc));
    acc = param_trace_state_get(status, 0x3U, frame_bp - 0x12, 0x1130U);
    if ((rec_seg) != (0x1U)) { goto L_064b; }
    acc = meas_db_commit(status, 0x1U, 0U);
L_064b:;
    acc = param_wfm_attr_get(status, 0x8U, frame_bp - 0x1c, 0x1130U);
    if ((err_code) != (0x3U)) { goto L_067e; }
    step_cnt = (uint16_t)(0x0U);
    acc = param_wfm_attr_set(status, 0x4U, frame_bp - 0xa, 0x1130U);
L_067e:;
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA317U, (uint16_t)(0x18a4))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA317U, (uint16_t)(0x18a0))));
    data_seg = (uint16_t)(mem_rd16(0xA317U, (uint16_t)(0x18a2)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x1U));
    acc = meas_db_fpu_calc_3();
L_069b:;
    mem_wr16(0x264BU, 0x001EU, (uint16_t)(0x1U));
    mem_wr16(0x264BU, 0x0020U, (uint16_t)(0x1U));
    acc = ui_refresh_all_primary();
    acc = ui_refresh_all_secondary();
    acc = rom_display_unlock_update(0U);
    goto L_07b7;
L_06bf:;
    acc = param_trace_state_get(status, 0x3U, frame_bp - 0x12, 0x1130U);
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA317U, (uint16_t)(0x1874))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA317U, (uint16_t)(0x1870))));
    data_seg = (uint16_t)(mem_rd16(0xA317U, (uint16_t)(0x1872)));
    acc = (uint16_t)(rec_seg);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x22), (uint16_t)(acc));
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0706; }
    if ((limit_val) != (0x0U)) { goto L_070f; }
    if ((rec_seg) != (0x1U)) { goto L_0701; }
    acc = (uint16_t)((acc) - (acc));
    goto L_070c;
L_0701:;
    acc = (uint16_t)(0x1U);
    goto L_070c;
L_0706:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
L_070c:;
    flags = (uint16_t)(acc);
L_070f:;
    acc = meas_db_ipc_send(status, flags);
    if ((limit_val) == (0x0U)) { goto L_075d; }
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA317U, (uint16_t)(0x1874))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA317U, (uint16_t)(0x1870))));
    data_seg = (uint16_t)(mem_rd16(0xA317U, (uint16_t)(0x1872)));
    acc = (uint16_t)(flags);
    if ((acc) == (mem_rd16(data_seg, (uint16_t)(dst_reg)))) { goto L_0758; }
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) + 1U);
    row_idx = (uint16_t)(acc);
    acc = (uint16_t)(flags);
    dst_idx = (uint16_t)(acc);
    acc = exec_cmd_065_disp_panel_get_state(frame_bp - 0x46, 0x1130U);
L_0758:;
    acc = meas_db_fpu_calc_3();
L_075d:;
    acc = param_wfm_attr_get(status, 0x8U, frame_bp - 0x1c, 0x1130U);
    if ((err_code) != (0x3U)) { goto L_0790; }
    step_cnt = (uint16_t)(0x0U);
    acc = param_wfm_attr_set(status, 0x4U, frame_bp - 0xa, 0x1130U);
L_0790:;
    mem_wr16(0x264BU, 0x001EU, (uint16_t)(0x1U));
    mem_wr16(0x264BU, 0x0020U, (uint16_t)(0x1U));
    acc = ui_refresh_all_primary();
    acc = ui_refresh_all_secondary();
    acc = wfm_fpu_fpu_calc(status);
L_07b7:;
    acc = meas_db_process_2(mode_val, range_lo, range_hi);
L_07c8:;
    return acc;
}

/* ============================================================================
 * A317:07CE (phys 0xA393E..0xA3957, size=26B)
 * Executive command opcode 10 handler: Measurement database & recalc engine (get_state)
 * ============================================================================ */
uint16_t exec_cmd_010_meas_db_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U;
    acc = meas_db_coord_2(msg_off, msg_seg, 0U);
    return acc;
}

/* ============================================================================
 * A317:07E8 (phys 0xA3958..0xA3972, size=27B)
 * Executive command opcode 11 handler: Measurement database & recalc engine (get_state)
 * ============================================================================ */
uint16_t exec_cmd_011_meas_db_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U;
    acc = meas_db_coord_2(msg_off, msg_seg, 0x1U);
    return acc;
}

/* ============================================================================
 * A317:0803 (phys 0xA3973..0xA3D7C, size=1034B)
 * Measurement database & recalc engine: ipc_send (80287 FPU)
 * ============================================================================ */
uint16_t meas_db_ipc_send(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t attr_val = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t err_code = 0U;
    uint16_t flags = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA317U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)attr_val; (void)err_code; (void)tmp_val; (void)fp_acc; (void)fp_tmp;
    acc = (uint16_t)(meas_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA317U, (uint16_t)(0x1874))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xA317U, (uint16_t)(0x1870))));
    data_reg = (uint16_t)(mem_rd16(0xA317U, (uint16_t)(0x1872)));
    range_hi = (uint16_t)(acc);
    range_lo = (uint16_t)(data_reg);
    acc = meas_chan_process_10(meas_id);
    acc = meas_chan_process_12(meas_id);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x20)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x20) + 2U));
    acc = (uint16_t)(chan_id);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    cur_val = (uint16_t)(0x0U);
L_0846:;
    if ((int16_t)(cur_val) >= (int16_t)(0x8U)) { goto L_0861; }
    dst_reg = (uint16_t)(cur_val);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (range_hi));
    data_seg = (uint16_t)(range_lo);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(0x0U));
    cur_val = (uint16_t)((cur_val) + 1U);
    goto L_0846;
L_0861:;
    acc = param_trace_desc_get(meas_id, 0x1U, frame_bp - 0x16, 0x1130U);
    acc = param_channel_cfg_get(meas_id, 0x4U, frame_bp - 2, 0x1130U);
    if ((status) != (0x1400U)) { goto L_08af; }
    acc = param_channel_cfg_get(meas_id, 0x2DU, frame_bp - 4, 0x1130U);
    if ((slot_idx) == (0x0U)) { goto L_08af; }
    status = (uint16_t)(0x1000U);
L_08af:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x20)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x20) + 2U));
    acc = (uint16_t)(status);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x28), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x4c), (uint16_t)(0x0U));
    fp_acc = 0.0;
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x50), (0.0));
    fp_acc = 0.0;
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x54), (0.0));
    fp_acc = 1.0;
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x58), (1.0));
    acc = (uint16_t)(rec_off);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_08e4; }
    if ((acc) != (0x1U)) { goto L_08e1; }
    goto L_0aa8;
L_08e1:;
    goto L_0bb1;
L_08e4:;
    acc = param_wfm_attr_get(meas_id, 0xFU, frame_bp - 0x1c, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x20)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x20) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x30), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x26), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x2c), (uint16_t)(0x0U));
    if ((mode_val) != (0x2U)) { goto L_0917; }
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x2a), (uint16_t)(0x1U));
    goto L_091f;
L_0917:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x20)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x20) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x2a), (uint16_t)(0x0U));
L_091f:;
    acc = tbc_sync_fpu_scale(meas_id, 0U);
    acc = param_trace_desc_get(meas_id, 0x29U, frame_bp - 0xa, 0x1130U);
    acc = param_trace_desc_set(meas_id, 0x1EU, frame_bp - 0xa, 0x1130U);
    acc = param_trace_state_get(meas_id, 0x3U, frame_bp - 0x14, 0x1130U);
    if ((flags) != (0x0U)) { goto L_098f; }
    dst_reg = (uint16_t)(0x16DAU);
    data_seg = 0x3C00U;
    fp_acc = mem_fpu_rd64(0x3C00U, 0x16F4U);
    acc = rom_fpu_check_exception(0U);
    acc = trig_lvl_dispatch_2(0U, 0U, 0U, 0U, 0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x20)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x20) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x42), (mem_fpu_rd64(0x3C00U, 0x16F4U)));
L_098f:;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    step_cnt = (uint16_t)(acc);
    acc = param_inst_master_set(0U, 0xBU, frame_bp + 0xa, 0x1130U);
    acc = cal_disp_coord(meas_id);
    acc = meas_db_process();
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_09ee; }
    mem_wr16(0x3C00U, 0x0162U, (uint16_t)(0x0U));
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0144U));
    if ((acc) != (0x1U)) { goto L_09ee; }
    acc = rom_ipc_send(5U, 0xF004U, 0x1910U, 0xA317U, 0x10U, 0U);
L_09ee:;
    if ((flags) != (0x1U)) { goto L_0a65; }
    acc = meas_db_commit(meas_id, 0x1U, 0U);
    acc = meas_db_process_3(0x1U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0a70; }
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0144U));
    if ((acc) != (0x1U)) { goto L_0a70; }
    acc = exec_cmd_009_disp_panel_ipc_send(frame_bp - 0x42, 0x1130U);
    acc = (uint16_t)(step_cnt);
    if ((acc) == (meas_id)) { goto L_0a70; }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA317U, (uint16_t)(0x1874))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA317U, (uint16_t)(0x1870))));
    data_seg = (uint16_t)(mem_rd16(0xA317U, (uint16_t)(0x1872)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0x1U)) { goto L_0a70; }
    acc = param_scale_a_set(0x1U, 0U, frame_bp - 0x10, 0x1130U);
    goto L_0a70;
L_0a65:;
    acc = meas_db_coord_3(meas_id);
L_0a70:;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0144U));
    if ((acc) == (0x2U)) { goto L_0a7f; }
    goto L_0bb1;
L_0a7f:;
    if ((chan_id) != (0x0U)) { goto L_0a8c; }
    tmp_val = (uint16_t)(0x1U);
    goto L_0a91;
L_0a8c:;
    tmp_val = (uint16_t)(0x2U);
L_0a91:;
    acc = param_channel_cfg_set(meas_id, 0x9U, frame_bp - 8, 0x1130U);
    goto L_0bb1;
L_0aa8:;
    acc = tbc_sync_fpu_scale(meas_id, 0U);
    acc = tbc_sync_fpu_scale(meas_id, 0x1U);
    acc = param_trace_desc_get(meas_id, 0x29U, frame_bp - 0xa, 0x1130U);
    acc = param_trace_desc_set(meas_id, 0x1EU, frame_bp - 0xa, 0x1130U);
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0144U));
    if ((acc) != (0x2U)) { goto L_0b06; }
    acc = call_bank1_api(0x8AADU, 0x0000U, frame_bp - 0x42, 0x1130U, 0U, 0U); /* display_panel_reconfigure */
L_0b06:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x20)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x20) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x30), (uint16_t)(0x1U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x2a), (uint16_t)(0x0U));
    acc = param_wfm_attr_get(meas_id, 0xFU, frame_bp - 0x18, 0x1130U);
    acc = param_wfm_attr_get(meas_id, 0x10U, frame_bp - 0x1a, 0x1130U);
    if ((rec_seg) == (0x1U)) { goto L_0b53; }
    if ((rec_seg) == (0x3U)) { goto L_0b53; }
    if ((chan_idx) == (0x1U)) { goto L_0b53; }
    if ((chan_idx) != (0x3U)) { goto L_0b71; }
L_0b53:;
    acc = meas_db_ipc_send_2();
    attr_val = (uint16_t)(0x1U);
    acc = param_inst_master_set(0U, 0x10U, frame_bp - 0x12, 0x1130U);
L_0b71:;
    acc = param_inst_master_set(0U, 0xBU, frame_bp + 0xa, 0x1130U);
    acc = param_trace_state_get(meas_id, 0x3U, frame_bp - 0x14, 0x1130U);
    if ((flags) != (0x1U)) { goto L_0bb1; }
    acc = meas_db_commit(meas_id, 0x1U, 0U);
L_0bb1:;
    acc = (uint16_t)(mem_rd16(0x265EU, 0x006CU));
    err_code = (uint16_t)(acc);
    ui_notify_change();
    acc = rom_display_unlock_update(0U);
    acc = meas_db_needs_recalc_impl(meas_id);
    if ((acc) != (0x1U)) { goto L_0be8; }
    meas_db_recalc();
L_0be8:;
    display_sync_state();
    slot_idx = (uint16_t)(0x1U);
    acc = param_acq_display_set(0x23U, 0x3U, frame_bp - 4, 0x1130U);
    return acc;
}

/* ============================================================================
 * A317:0C0D (phys 0xA3D7D..0xA3F48, size=460B)
 * Executive command opcode 165 handler: Measurement database & recalc engine (coord)
 * ============================================================================ */
uint16_t exec_cmd_165_meas_db_coord(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA317U, ext_seg = 0xA317U;
    (void)limit_val; (void)data_reg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = (uint16_t)((acc) + (0xFFFFU));
    status = (uint16_t)(acc);
    if ((int16_t)(status) < (int16_t)(0x0U)) { goto L_0c2d; }
    if ((int16_t)(status) <= (int16_t)(0x7U)) { goto L_0c45; }
L_0c2d:;
    acc = (uint16_t)(0xFBU);
L_0c39:;
    acc = rom_report_instrument_error(1U, acc);
    goto L_0dd3;
L_0c45:;
    acc = param_cursor_cfg_get(status, 0x19U, frame_bp - 4, 0x1130U);
    if ((slot_idx) == (0x0U)) { goto L_0c81; }
    if ((slot_idx) == (0x3U)) { goto L_0c81; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    if ((acc) == (0x3U)) { goto L_0c73; }
    goto L_0dd3;
L_0c73:;
    acc = (uint16_t)(0x128U);
    goto L_0c39;
L_0c81:;
    acc = param_wfm_attr_get(status, 0xFU, frame_bp - 0xe, 0x1130U);
    if ((attr_val) != (0x2U)) { goto L_0cb7; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    if ((acc) == (0x3U)) { goto L_0ca9; }
    goto L_0dd3;
L_0ca9:;
    acc = (uint16_t)(0xF0U);
    goto L_0c39;
L_0cb7:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    if ((acc) == (0x3U)) { goto L_0cc5; }
    goto L_0d8c;
L_0cc5:;
    step_cnt = (uint16_t)(0x1U);
    acc = param_wfm_attr_get(status, 0x1U, frame_bp - 0xc, 0x1130U);
    if ((step_cnt) == (0x0U)) { goto L_0cf3; }
    acc = (uint16_t)(0x10DU);
    goto L_0c39;
L_0cf3:;
    acc = param_trace_state_get(status, 0x3U, frame_bp - 8, 0x1130U);
    acc = (uint16_t)(tmp_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA317U, (uint16_t)(0x18ae))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA317U, (uint16_t)(0x18aa))));
    data_seg = (uint16_t)(mem_rd16(0xA317U, (uint16_t)(0x18ac)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((int16_t)(acc) <= (int16_t)(0x800U)) { goto L_0d31; }
    acc = (uint16_t)(0x127U);
    goto L_0c39;
L_0d31:;
    acc = meas_db_process_3(0x1U);
    if ((acc) != (0x1U)) { goto L_0d45; }
    goto L_0c73;
L_0d45:;
    limit_val = (uint16_t)(0x0U);
    cur_val = (uint16_t)(0x0U);
L_0d4f:;
    if ((int16_t)(cur_val) >= (int16_t)(0x8U)) { goto L_0d71; }
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_cursor_cfg_set(status, acc, frame_bp - 0xa, 0x1130U);
    cur_val = (uint16_t)((cur_val) + 1U);
    goto L_0d4f;
L_0d71:;
    acc = (uint16_t)(msg_off);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_trace_desc_set(status, 0x1U, acc, msg_seg);
    goto L_0db5;
L_0d8c:;
    acc = meas_db_coord_3(status);
    acc = (uint16_t)(msg_off);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_trace_desc_set(status, 0x1U, acc, msg_seg);
    display_sync_state();
L_0db5:;
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA317U, (uint16_t)(0x1874))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA317U, (uint16_t)(0x1870))));
    data_seg = (uint16_t)(mem_rd16(0xA317U, (uint16_t)(0x1872)));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 8)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x30), (uint16_t)(acc));
L_0dd3:;
    return acc;
}

/* ============================================================================
 * A317:0DD9 (phys 0xA3F49..0xA41B3, size=619B)
 * Recalculate active measurement database entries
 * ============================================================================ */
void meas_db_recalc(void)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA317U;
    acc = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA317U, (uint16_t)(0x18a4))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA317U, (uint16_t)(0x18a0))));
    data_seg = (uint16_t)(mem_rd16(0xA317U, (uint16_t)(0x18a2)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x1U));
    acc = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA317U, (uint16_t)(0x18a4))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xA317U, (uint16_t)(0x18a0))));
    data_reg = (uint16_t)(mem_rd16(0xA317U, (uint16_t)(0x18a2)));
    base_reg = (uint16_t)(acc);
    acc = (uint16_t)(base_reg);
    acc = (uint16_t)((acc) + (0x2U));
    acc = param_trace_desc_get(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)), 0x1U, acc, data_reg);
    acc = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA317U, (uint16_t)(0x18a4))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xA317U, (uint16_t)(0x18a0))));
    data_reg = (uint16_t)(mem_rd16(0xA317U, (uint16_t)(0x18a2)));
    base_reg = (uint16_t)(acc);
    acc = (uint16_t)(base_reg);
    acc = (uint16_t)((acc) + (0x4U));
    acc = param_trace_desc_get(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)), 0x4U, acc, data_reg);
    acc = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA317U, (uint16_t)(0x18a4))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xA317U, (uint16_t)(0x18a0))));
    data_reg = (uint16_t)(mem_rd16(0xA317U, (uint16_t)(0x18a2)));
    base_reg = (uint16_t)(acc);
    acc = (uint16_t)(base_reg);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_trace_desc_get(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)), 0x6U, acc, data_reg);
    acc = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA317U, (uint16_t)(0x18a4))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA317U, (uint16_t)(0x18a0))));
    data_seg = (uint16_t)(mem_rd16(0xA317U, (uint16_t)(0x18a2)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    if ((acc) != (0x1U)) { goto L_0ef1; }
    acc = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA317U, (uint16_t)(0x18a4))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xA317U, (uint16_t)(0x18a0))));
    data_reg = (uint16_t)(mem_rd16(0xA317U, (uint16_t)(0x18a2)));
    base_reg = (uint16_t)(acc);
    acc = (uint16_t)(base_reg);
    acc = (uint16_t)((acc) + (0xCU));
    acc = param_trace_desc_get(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)), 0x16U, acc, data_reg);
    acc = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA317U, (uint16_t)(0x18a4))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xA317U, (uint16_t)(0x18a0))));
    data_reg = (uint16_t)(mem_rd16(0xA317U, (uint16_t)(0x18a2)));
    base_reg = (uint16_t)(acc);
    acc = (uint16_t)(base_reg);
    acc = (uint16_t)((acc) + (0x10U));
    acc = param_trace_desc_get(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)), 0x17U, acc, data_reg);
L_0ef1:;
    acc = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA317U, (uint16_t)(0x18a4))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xA317U, (uint16_t)(0x18a0))));
    data_reg = (uint16_t)(mem_rd16(0xA317U, (uint16_t)(0x18a2)));
    base_reg = (uint16_t)(acc);
    acc = (uint16_t)(base_reg);
    acc = (uint16_t)((acc) + (0x14U));
    acc = param_trace_desc_get(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)), 0xFU, acc, data_reg);
    acc = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA317U, (uint16_t)(0x18a4))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xA317U, (uint16_t)(0x18a0))));
    data_reg = (uint16_t)(mem_rd16(0xA317U, (uint16_t)(0x18a2)));
    acc = (uint16_t)((acc) + (0x16U));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = param_trace_state_get(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)), 0U, acc, data_reg);
L_0f48:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg))) == (0x0U)) { goto L_0f55; }
    slot_idx = (uint16_t)((slot_idx) + 1U);
    goto L_0f48;
L_0f55:;
    acc = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA317U, (uint16_t)(0x18a4))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA317U, (uint16_t)(0x18a0))));
    data_seg = (uint16_t)(mem_rd16(0xA317U, (uint16_t)(0x18a2)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    if ((acc) != (0x1U)) { goto L_0fae; }
    acc = rom_str_ncopy(5U, slot_idx, status, 0x192AU, 0xA317U, 0x4U);
    slot_idx = (uint16_t)((slot_idx) + (0x4U));
    acc = param_trace_state_get(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)), 0x1U, slot_idx, status);
L_0fa1:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg))) == (0x0U)) { goto L_0fae; }
    slot_idx = (uint16_t)((slot_idx) + 1U);
    goto L_0fa1;
L_0fae:;
    acc = rom_str_ncopy(5U, slot_idx, status, 0x192FU, 0xA317U, 0x4U);
    slot_idx = (uint16_t)((slot_idx) + (0x4U));
    acc = param_trace_state_get(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)), 0x4U, frame_bp - 6, 0x1130U);
    acc = (uint16_t)(cur_val);
    if ((uint16_t)(acc) > (uint16_t)(0x8U)) { goto L_1038; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_1000;
    case 1U: goto L_101d;
    case 2U: goto L_101d;
    case 3U: goto L_101d;
    case 4U: goto L_101d;
    case 5U: goto L_101d;
    case 6U: goto L_101d;
    case 7U: goto L_101d;
    case 8U: goto L_101d;
    default: break;
    }
L_1000:;
    acc = rom_str_ncopy(5U, slot_idx, status, 0x1934U, 0xA317U, 0x4U);
    slot_idx = (uint16_t)((slot_idx) + (0x4U));
    goto L_1038;
L_101d:;
    acc = rom_str_ncopy(5U, slot_idx, status, 0x1939U, 0xA317U, 0x3U);
    slot_idx = (uint16_t)((slot_idx) + (0x3U));
L_1038:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    return;
}

/* ============================================================================
 * A317:1044 (phys 0xA41B4..0xA4205, size=82B)
 * Check whether measurement database requires recalculation
 * ============================================================================ */
uint16_t meas_db_needs_recalc_impl(uint16_t meas_id)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)meas_id; (void)status;
    status = (uint16_t)(0x0U);
L_1051:;
    acc = math_dep_find_stream(0x7U, frame_bp + 0xa, 0x1130U, frame_bp - 2, 0x1130U);
    slot_idx = (uint16_t)(acc);
    if ((acc) == (0xFFFFU)) { goto L_108d; }
    acc = param_math_dep_get(slot_idx, 0x1U, frame_bp - 6, 0x1130U);
    if ((cur_val) != (0x1U)) { goto L_1051; }
    acc = (uint16_t)((acc) - (acc));
    goto L_1090;
L_108d:;
    acc = (uint16_t)(0x1U);
L_1090:;
    return acc;
}

/* ============================================================================
 * A317:1096 (phys 0xA4206..0xA4239, size=52B)
 * Initialize measurement readout slot pool
 * ============================================================================ */
void meas_slots_init(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, data_seg = 0xA317U;
    (void)data_reg;
    status = (uint16_t)(0x0U);
L_10a1:;
    if ((int16_t)(status) >= (int16_t)(0x8U)) { goto L_10c4; }
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA317U, (uint16_t)(0x18a4))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA317U, (uint16_t)(0x18a0))));
    data_seg = (uint16_t)(mem_rd16(0xA317U, (uint16_t)(0x18a2)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    status = (uint16_t)((status) + 1U);
    goto L_10a1;
L_10c4:;
    return;
}

/* ============================================================================
 * A317:10CA (phys 0xA423A..0xA4329, size=240B)
 * Executive command opcode 56 handler: Measurement database & recalc engine (coord)
 * ============================================================================ */
uint16_t exec_cmd_056_meas_db_coord(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA317U, ext_seg = 0xA317U;
    (void)msg_off; (void)msg_seg; (void)tmp_val; (void)src_reg; (void)ext_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = (uint16_t)((acc) + (0xFFFFU));
    status = (uint16_t)(acc);
    if ((status) != (0xFFFFU)) { goto L_10e7; }
    goto L_11b4;
L_10e7:;
    if ((int16_t)(status) < (int16_t)(0xFFFEU)) { goto L_10f3; }
    if ((int16_t)(status) <= (int16_t)(0x7U)) { goto L_110b; }
L_10f3:;
    acc = (uint16_t)(0xFBU);
L_10ff:;
    acc = rom_report_instrument_error(1U, acc);
    goto L_11b4;
L_110b:;
    if ((status) == (0xFFFEU)) { goto L_113e; }
    slot_idx = (uint16_t)(0x1U);
    acc = param_wfm_attr_get(status, 0x1U, frame_bp - 4, 0x1130U);
    if ((slot_idx) == (0x0U)) { goto L_1143; }
    acc = (uint16_t)(0x10DU);
    goto L_10ff;
L_113e:;
    status = (uint16_t)(0xFFFFU);
L_1143:;
    cur_val = (uint16_t)(0x0U);
    if ((mem_rd16(0x3C00U, 0x015CU)) == (0x0U)) { goto L_115c; }
    acc = wfm_fpu_ipc_send();
    cur_val = (uint16_t)(0x1U);
L_115c:;
    acc = param_inst_master_set(0U, 0xBU, frame_bp - 2, 0x1130U);
    src_reg = (uint16_t)(0x006CU);
    ext_seg = 0x265EU;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(0x265EU, 0x006CU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(acc));
    ui_notify_change();
    if ((cur_val) == (0x0U)) { goto L_1195; }
    acc = wfm_fpu_dispatch();
L_1195:;
    display_sync_state();
    tmp_val = (uint16_t)(0x1U);
    acc = param_acq_display_set(0x23U, 0x3U, frame_bp - 8, 0x1130U);
L_11b4:;
    return acc;
}

/* ============================================================================
 * A317:11BA (phys 0xA432A..0xA436F, size=70B)
 * Executive command opcode 54 handler: Measurement database & recalc engine (process)
 * ============================================================================ */
uint16_t exec_cmd_054_meas_db_process(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)status;
    acc = timebase_process_4();
    if ((acc) != (0x1U)) { goto L_11e5; }
    status = (uint16_t)(0x2U);
    acc = param_timebase_set(0U, 0xDU, frame_bp - 2, 0x1130U);
    goto L_11fa;
L_11e5:;
    acc = rom_report_instrument_error(5U, 0x22CU, acc, 0U, acc, 0xFFFFU);
L_11fa:;
    return acc;
}

/* ============================================================================
 * A317:1200 (phys 0xA4370..0xA4394, size=37B)
 * Executive command opcode 53 handler: Measurement database & recalc engine (process)
 * ============================================================================ */
uint16_t exec_cmd_053_meas_db_process(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)status;
    status = (uint16_t)(0x1U);
    acc = param_timebase_set(0U, 0xDU, frame_bp - 2, 0x1130U);
    return acc;
}

/* ============================================================================
 * A317:1225 (phys 0xA4395..0xA43CF, size=59B)
 * Executive command opcode 100 handler: Measurement database & recalc engine (process)
 * ============================================================================ */
uint16_t exec_cmd_100_meas_db_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA317U;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = param_scale_b_get(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)), 0U, frame_bp - 2, 0x1130U);
    acc = (uint16_t)(msg_off);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_scale_c_set(status, 0x1U, acc, msg_seg);
    return acc;
}

/* ============================================================================
 * A317:1260 (phys 0xA43D0..0xA4731, size=866B)
 * Commit pending measurement database modifications
 * ============================================================================ */
uint16_t meas_db_commit(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx)
{
    uint16_t attr_val = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t entry_id = 0U;
    uint16_t err_code = 0U;
    uint16_t flags = 0U;
    double fp_delta = 0.0;
    double fp_max = 0.0;
    double fp_min = 0.0;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_sum = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA317U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)slot_idx; (void)chan_idx; (void)entry_id; (void)fp_delta; (void)fp_min; (void)fp_offset; (void)limit_val; (void)step_cnt; (void)fp_tmp; (void)data_reg;
    chan_idx = (uint16_t)(0xFFFFU);
    acc = param_trace_state_get(meas_id, 0x4U, frame_bp - 0x26, 0x1130U);
    if ((mode_val) != (0x0U)) { goto L_128b; }
    goto L_15bc;
L_128b:;
    mode_val = (uint16_t)((mode_val) - 1U);
    flags = (uint16_t)(0xFFFFU);
    rec_seg = (uint16_t)(0xFFFFU);
    acc = param_trace_desc_get(meas_id, 0x1U, frame_bp - 0x2a, 0x1130U);
    if ((range_hi) == (0x0U)) { goto L_12b5; }
    goto L_1356;
L_12b5:;
    status = (uint16_t)(0x0U);
L_12ba:;
    if ((int16_t)(status) >= (int16_t)(0x8U)) { goto L_12d3; }
    dst_reg = (uint16_t)(status);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (frame_bp));
    data_seg = (uint16_t)(0x1130U);
    mem_wr16(data_seg, (uint16_t)(dst_reg - 0x24), (uint16_t)(0xFFFFU));
    status = (uint16_t)((status) + 1U);
    goto L_12ba;
L_12d3:;
    err_code = (uint16_t)(0x0U);
    limit_val = (uint16_t)(0x0U);
    acc = param_trace_state_get(meas_id, 0U, frame_bp - 0xb2, 0x1130U);
L_12f1:;
    acc = trace_state_dispatch(0U, frame_bp - 0xb2, 0x1130U, frame_bp - 8, 0x1130U);
    status = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_1356; }
    acc = param_trace_desc_get(status, 0x1U, frame_bp - 0x2a, 0x1130U);
    if ((range_hi) != (0x0U)) { goto L_12f1; }
    acc = param_trace_state_get(status, 0x4U, frame_bp - 0x28, 0x1130U);
    if ((range_lo) != (0x0U)) { goto L_12f1; }
    rec_seg = (uint16_t)((rec_seg) + 1U);
    dst_reg = (uint16_t)(rec_seg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (frame_bp));
    data_seg = (uint16_t)(0x1130U);
    acc = (uint16_t)(status);
    mem_wr16(data_seg, (uint16_t)(dst_reg - 0x24), (uint16_t)(acc));
    goto L_12f1;
L_1356:;
    if ((chan_id) == (0x1U)) { goto L_135f; }
    goto L_1502;
L_135f:;
    acc = param_scale_engine_set(mode_val, 0x1U, frame_bp + 0xa, 0x1130U);
    dst_reg = (uint16_t)(0x16DAU);
    data_seg = 0x3C00U;
    fp_acc = mem_fpu_rd64(0x3C00U, 0x16DCU);
    fp_val = (mem_fpu_rd64(0x3C00U, 0x16DCU));
    fp_acc = mem_fpu_rd64(0x3C00U, 0x16ECU);
    fp_offset = (mem_fpu_rd64(0x3C00U, 0x16ECU));
    fp_acc = mem_fpu_rd64(0x3C00U, 0x16F4U);
    fp_scale = (mem_fpu_rd64(0x3C00U, 0x16F4U));
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x015AU));
    if ((uint16_t)(acc) > (uint16_t)(0x2U)) { goto L_13df; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_13ab;
    case 1U: goto L_13bb;
    case 2U: goto L_13c3;
    default: break;
    }
L_13ab:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA317U, (uint16_t)(0x18b4)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xA317U, (uint16_t)(0x18b4))) * fp_val);
    fp_acc = (fp_acc + fp_scale);
    goto L_13db;
L_13bb:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA317U, (uint16_t)(0x18bc)));
    goto L_13c9;
L_13c3:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xA317U, (uint16_t)(0x18c4)));
L_13c9:;
    fp_acc = (fp_acc * fp_val);
    fp_sum = (fp_acc);
    fp_acc = fp_scale;
    fp_acc = (fp_scale - fp_sum);
L_13db:;
    fp_min = (fp_acc);
L_13df:;
    cur_val = (uint16_t)(0x0U);
L_13e4:;
    if ((int16_t)(cur_val) >= (int16_t)(0x8U)) { goto L_1405; }
    dst_reg = (uint16_t)(cur_val);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA317U, (uint16_t)(0x18cc))));
    data_seg = (uint16_t)(mem_rd16(0xA317U, (uint16_t)(0x18ce)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) == (0x1U)) { goto L_1405; }
    cur_val = (uint16_t)((cur_val) + 1U);
    goto L_13e4;
L_1405:;
    if ((int16_t)(cur_val) < (int16_t)(0x8U)) { goto L_1417; }
    fp_acc = fp_val;
    fp_acc = (fp_val / mem_fpu_rd64_bits(mem_rd64(0xA317U, (uint16_t)(0x18d0))));
    goto L_1420;
L_1417:;
    dst_reg = (uint16_t)(0x16DAU);
    data_seg = 0x3C00U;
    fp_acc = mem_fpu_rd64(0x3C00U, 0x16FEU);
L_1420:;
    fp_max = (fp_acc);
    fp_acc = fp_max;
    acc = rom_fpu_check_exception(0U);
    acc = cal_scale_fpu_calc_4(0U, 0U, 0U, 0U);
    fp_max = (fp_max);
    if ((int16_t)(rec_seg) <= (int16_t)(0xFFFFU)) { goto L_1447; }
    acc = (uint16_t)(rec_seg);
    tmp_val = (uint16_t)(acc);
    goto L_144c;
L_1447:;
    tmp_val = (uint16_t)(0x0U);
L_144c:;
    rec_off = (uint16_t)(0x0U);
L_1451:;
    acc = (uint16_t)(rec_off);
    if ((int16_t)(acc) <= (int16_t)(tmp_val)) { goto L_145c; }
    goto L_15bc;
L_145c:;
    if ((int16_t)(rec_seg) <= (int16_t)(0xFFFFU)) { goto L_14a6; }
    dst_reg = (uint16_t)(rec_off);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (frame_bp));
    data_seg = (uint16_t)(0x1130U);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg - 0x24)));
    flags = (uint16_t)(acc);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA317U, (uint16_t)(0x1874))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    src_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mode_val);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA317U, (uint16_t)(0x1870))));
    data_seg = (uint16_t)(mem_rd16(0xA317U, (uint16_t)(0x1872)));
    dst_reg = (uint16_t)((dst_reg) + (src_reg));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10))) != (0x0U)) { goto L_14a6; }
    acc = (uint16_t)(mode_val);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_cursor_cfg_set(flags, acc, frame_bp + 0xc, 0x1130U);
L_14a6:;
    dst_reg = (uint16_t)(mode_val);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA317U, (uint16_t)(0x18cc))));
    data_seg = (uint16_t)(mem_rd16(0xA317U, (uint16_t)(0x18ce)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    err_code = (uint16_t)(acc);
    if ((err_code) != (0x0U)) { goto L_14fc; }
    dst_reg = (uint16_t)(mode_val);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA317U, (uint16_t)(0x18cc))));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x1U));
    acc = param_scale_engine_set(mode_val, 0x13U, frame_bp - 0x4c, 0x1130U);
    entry_id = (uint16_t)(0xCU);
    fp_acc = fp_max;
    fp_delta = (fp_max);
    acc = exec_cmd_012_trig_step_copy_buf(frame_bp - 0x76, 0x1130U);
L_14fc:;
    rec_off = (uint16_t)((rec_off) + 1U);
    goto L_1451;
L_1502:;
    acc = (uint16_t)(meas_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA317U, (uint16_t)(0x1874))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA317U, (uint16_t)(0x1870))));
    data_seg = (uint16_t)(mem_rd16(0xA317U, (uint16_t)(0x1872)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x20), (uint16_t)(0xFFFFU));
    if ((int16_t)(rec_seg) <= (int16_t)(0xFFFFU)) { goto L_1586; }
    rec_off = (uint16_t)(0x0U);
L_1526:;
    acc = (uint16_t)(rec_off);
    if ((int16_t)(acc) > (int16_t)(rec_seg)) { goto L_1586; }
    dst_reg = (uint16_t)(rec_off);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (frame_bp));
    data_seg = (uint16_t)(0x1130U);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg - 0x24)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA317U, (uint16_t)(0x1874))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    src_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mode_val);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA317U, (uint16_t)(0x1870))));
    data_seg = (uint16_t)(mem_rd16(0xA317U, (uint16_t)(0x1872)));
    dst_reg = (uint16_t)((dst_reg) + (src_reg));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(0x0U));
    acc = (uint16_t)(mode_val);
    acc = (uint16_t)((acc) + (0x14U));
    attr_val = (uint16_t)(acc);
    step_cnt = (uint16_t)(0x0U);
    dst_reg = (uint16_t)(rec_off);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (frame_bp));
    data_seg = (uint16_t)(0x1130U);
    acc = param_channel_cfg_set(mem_rd16(data_seg, (uint16_t)(dst_reg - 0x24)), attr_val, frame_bp - 0xa, 0x1130U);
    rec_off = (uint16_t)((rec_off) + 1U);
    goto L_1526;
L_1586:;
    acc = (uint16_t)(mode_val);
    acc = (uint16_t)((acc) + (0x3U));
    acc = param_inst_master_set(0U, acc, frame_bp + 0xc, 0x1130U);
    acc = param_scale_engine_set(mode_val, 0x1U, frame_bp - 0x14, 0x1130U);
    acc = scale_engine_commit_impl(mode_val);
L_15bc:;
    return acc;
}

/* ============================================================================
 * A317:15C2 (phys 0xA4732..0xA4810, size=223B)
 * Measurement database & recalc engine: coord
 * ============================================================================ */
uint16_t meas_db_coord_3(uint16_t meas_id)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)attr_val; (void)tmp_val;
    acc = param_trace_state_get(meas_id, 0x3U, frame_bp - 4, 0x1130U);
    if ((slot_idx) != (0x1U)) { goto L_15e7; }
    goto L_169b;
L_15e7:;
    tmp_val = (uint16_t)(0x1U);
    attr_val = (uint16_t)(0x0U);
    acc = param_trace_state_get(meas_id, 0U, frame_bp - 0x78, 0x1130U);
L_1601:;
L_1604:;
    acc = trace_state_dispatch(0U, frame_bp - 0x78, 0x1130U, frame_bp - 0x7c, 0x1130U);
    step_cnt = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_169b; }
    acc = param_trace_desc_get(step_cnt, 0x1U, frame_bp - 6, 0x1130U);
    if ((cur_val) == (0x0U)) { goto L_1640; }
    if ((cur_val) != (0x3U)) { goto L_1604; }
L_1640:;
    acc = param_trace_state_get(step_cnt, 0x3U, frame_bp - 4, 0x1130U);
    if ((slot_idx) != (0x1U)) { goto L_1604; }
    acc = param_trace_state_get(step_cnt, 0x4U, frame_bp - 2, 0x1130U);
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) + (0x7U));
    acc = param_cursor_cfg_set(meas_id, acc, frame_bp - 8, 0x1130U);
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) + 1U);
    acc = (uint16_t)((acc) + 1U);
    acc = param_inst_master_set(0U, acc, frame_bp - 8, 0x1130U);
    goto L_1601;
L_169b:;
    return acc;
}

/* ============================================================================
 * A317:16A1 (phys 0xA4811..0xA4861, size=81B)
 * Measurement database & recalc engine: ipc_send
 * ============================================================================ */
uint16_t meas_db_ipc_send_2(void)
{
    uint16_t acc = 0U;
    acc = rom_ipc_send(5U, 0xF004U, 0x1920U, 0xA317U, 0xAU, 0U);
    acc = rom_ipc_send(5U, 0xF004U, 0x18FAU, 0xA317U, 0x16U, 0U);
    acc = rom_ipc_send(5U, 0xF004U, 0x18E4U, 0xA317U, 0x16U, 0U);
    return acc;
}

/* ============================================================================
 * A317:16F2 (phys 0xA4862..0xA48CA, size=105B)
 * Measurement database & recalc engine: ipc_send
 * ============================================================================ */
uint16_t meas_db_ipc_send_3(void)
{
    uint16_t acc = 0U;
    acc = rom_ipc_send(5U, 0xF004U, 0x1920U, 0xA317U, 0xAU, 0U);
    acc = rom_ipc_send(5U, 0xF004U, 0x1910U, 0xA317U, 0x10U, 0U);
    acc = rom_ipc_send(5U, 0xF004U, 0x18FAU, 0xA317U, 0x16U, 0U);
    acc = rom_ipc_send(5U, 0xF004U, 0x18E4U, 0xA317U, 0x16U, 0U);
    return acc;
}

/* ============================================================================
 * A317:175B (phys 0xA48CB..0xA4925, size=91B)
 * Measurement database & recalc engine: process
 * ============================================================================ */
uint16_t meas_db_process_3(uint16_t meas_id)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    status = (uint16_t)(0x0U);
L_1768:;
    if ((int16_t)(status) >= (int16_t)(0x8U)) { goto L_17ae; }
    acc = param_wfm_attr_get(status, 0x1U, frame_bp - 4, 0x1130U);
    if ((slot_idx) != (0x0U)) { goto L_17a9; }
    acc = param_trace_desc_get(status, 0x1U, frame_bp - 6, 0x1130U);
    acc = (uint16_t)(cur_val);
    if ((acc) != (meas_id)) { goto L_17a9; }
    acc = (uint16_t)(0x1U);
    goto L_17b0;
L_17a9:;
    status = (uint16_t)((status) + 1U);
    goto L_1768;
L_17ae:;
    acc = (uint16_t)((acc) - (acc));
L_17b0:;
    return acc;
}

/* ============================================================================
 * A317:17B6 (phys 0xA4926..0xA497D, size=88B)
 * Measurement database & recalc engine: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t meas_db_fpu_calc_2(void)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0xA317U, ext_seg = 0xA317U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_acc; (void)fp_tmp; (void)src_reg; (void)dst_reg; (void)data_seg; (void)ext_seg;
    src_reg = (uint16_t)(0x0158U);
    ext_seg = 0x3C00U;
    dst_reg = (uint16_t)(0x0004U);
    data_seg = 0x2649U;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0158U));
    mem_wr16(0x2649U, 0x0004U, (uint16_t)(acc));
    acc = param_scale_engine_get(mem_rd16(0x2649U, 0x0004U), 0U, mem_rd16(0xA317U, (uint16_t)(0x18dc)), mem_rd16(0xA317U, (uint16_t)(0x18de)));
    dst_reg = (uint16_t)(0x16DAU);
    data_seg = 0x3C00U;
    fp_acc = mem_fpu_rd64(0x3C00U, 0x16FEU);
    dst_reg = (uint16_t)(0x000EU);
    data_seg = 0x2649U;
    mem_fpu_wr64(0x2649U, 0x000EU, (mem_fpu_rd64(0x3C00U, 0x16FEU)));
    fp_acc = mem_fpu_rd64(0x2649U, 0x000EU);
    acc = rom_fpu_check_exception(0U);
    acc = cal_scale_fpu_calc_4(0U, 0U, 0U, 0U);
    dst_reg = (uint16_t)(0x000EU);
    data_seg = 0x2649U;
    mem_fpu_wr64(0x2649U, 0x000EU, (mem_fpu_rd64(0x2649U, 0x000EU)));
    return acc;
}

/* ============================================================================
 * A317:180E (phys 0xA497E..0xA49C6, size=73B)
 * Measurement database & recalc engine: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t meas_db_fpu_calc_3(void)
{
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA317U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_val; (void)status; (void)fp_acc; (void)fp_tmp; (void)dst_reg; (void)data_seg;
    acc = param_scale_engine_set(mem_rd16(0x2649U, 0x0004U), 0x13U, mem_rd16(0xA317U, (uint16_t)(0x18dc)), mem_rd16(0xA317U, (uint16_t)(0x18de)));
    status = (uint16_t)(0xCU);
    dst_reg = (uint16_t)(0x000EU);
    data_seg = 0x2649U;
    fp_acc = mem_fpu_rd64(0x2649U, 0x000EU);
    fp_val = (mem_fpu_rd64(0x2649U, 0x000EU));
    acc = exec_cmd_012_trig_step_copy_buf(frame_bp - 0x22, 0x1130U);
    return acc;
}
