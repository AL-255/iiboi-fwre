/**
 * @file param_meas_classes.c
 * @brief Tektronix 11801 Executive Processor — Bank 1: Parameter Database Measurement Classes 11..16, 18..20 (8006..828F) & Task T03 (8061).
 *
 * Physical ROM Region : 0x80060 .. 0x83A11 (64 functions)
 * Architecture        : Intel 80286 Real Mode + Intel 80287 FPU
 * Compiler            : Intel iC-86 (large memory model)
 */

#include "bank1_internal.h"
/* ============================================================================
 * 8006:0000 (phys 0x80060..0x80130, size=209B)
 * Measurement global config (Class 16): init_fields
 * ============================================================================ */
uint16_t meas_global_init_fields(void)
{
    uint16_t acc = 0U, data_reg = 0U;
    mem_wr16(0x3C00U, 0x2B5CU, (uint16_t)(0x0U));
    mem_wr16(0x3C00U, 0x2B5EU, (uint16_t)(0x0U));
    mem_wr16(0x3C00U, 0x2B60U, (uint16_t)(0x0U));
    mem_wr16(0x3C00U, 0x2B62U, (uint16_t)(0x20U));
    mem_wr16(0x3C00U, 0x2B66U, (uint16_t)(0x0U));
    mem_wr16(0x3C00U, 0x2B68U, (uint16_t)(0x0U));
    mem_wr16(0x3C00U, 0x2B6AU, (uint16_t)(0x0U));
    mem_wr16(0x3C00U, 0x2B6CU, (uint16_t)(0x0U));
    mem_wr16(0x3C00U, 0x2B6EU, (uint16_t)(0x0U));
    mem_wr16(0x3C00U, 0x2B70U, (uint16_t)(0x0U));
    mem_wr16(0x3C00U, 0x2B72U, (uint16_t)(0x0U));
    mem_wr16(0x3C00U, 0x2B74U, (uint16_t)(0xFFFFU));
    mem_wr16(0x3C00U, 0x2B76U, (uint16_t)(0xFFFFU));
    mem_wr16(0x3C00U, 0x2B78U, (uint16_t)(0xFFFFU));
    mem_wr16(0x3C00U, 0x2B7AU, (uint16_t)(0xFFFFU));
    mem_wr16(0x3C00U, 0x2B7CU, (uint16_t)(0xFFFFU));
    mem_wr16(0x3C00U, 0x2B7EU, (uint16_t)(0x0U));
    mem_wr16(0x3C00U, 0x2B80U, (uint16_t)(0x0U));
    mem_wr16(0x3C00U, 0x2B82U, (uint16_t)(0x0U));
    mem_wr16(0x3C00U, 0x2B84U, (uint16_t)(0x0U));
    acc = (uint16_t)(mem_rd16(0x8006U, (uint16_t)(0x662)));
    data_reg = (uint16_t)(mem_rd16(0x8006U, (uint16_t)(0x664)));
    mem_wr16(0x1E22U, 0x0000U, (uint16_t)(acc));
    mem_wr16(0x1E22U, 0x0002U, (uint16_t)(data_reg));
    return acc;
}

/* ============================================================================
 * 8006:00D1 (phys 0x80131..0x8020A, size=218B)
 * Parameter DB Class 16 (meas_global) GET handler
 * ============================================================================ */
uint16_t param_meas_global_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8006U, ext_seg = 0x8006U;
    (void)attr_id; (void)val_off; (void)val_seg;
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x14U)) { goto L_00e1; }
    goto L_01a7;
L_00e1:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0114;
    case 1U: goto L_011c;
    case 2U: goto L_0123;
    case 3U: goto L_012a;
    case 4U: goto L_0131;
    case 5U: goto L_0138;
    case 6U: goto L_013f;
    case 7U: goto L_0146;
    case 8U: goto L_014d;
    case 9U: goto L_0154;
    case 10U: goto L_015b;
    case 11U: goto L_0162;
    case 12U: goto L_0169;
    case 13U: goto L_0170;
    case 14U: goto L_0177;
    case 15U: goto L_017e;
    case 16U: goto L_0185;
    case 17U: goto L_018c;
    case 18U: goto L_0193;
    case 19U: goto L_01a7;
    case 20U: goto L_019a;
    default: break;
    }
L_0114:;
    src_reg = (uint16_t)(0x2B5CU);
    ext_seg = 0x3C00U;
    goto L_019f;
L_011c:;
    src_reg = (uint16_t)(0x2B5EU);
    ext_seg = 0x3C00U;
    goto L_019f;
L_0123:;
    src_reg = (uint16_t)(0x2B60U);
    ext_seg = 0x3C00U;
    goto L_019f;
L_012a:;
    src_reg = (uint16_t)(0x2B62U);
    ext_seg = 0x3C00U;
    goto L_019f;
L_0131:;
    src_reg = (uint16_t)(0x2B64U);
    ext_seg = 0x3C00U;
    goto L_019f;
L_0138:;
    src_reg = (uint16_t)(0x2B66U);
    ext_seg = 0x3C00U;
    goto L_019f;
L_013f:;
    src_reg = (uint16_t)(0x2B68U);
    ext_seg = 0x3C00U;
    goto L_019f;
L_0146:;
    src_reg = (uint16_t)(0x2B6AU);
    ext_seg = 0x3C00U;
    goto L_019f;
L_014d:;
    src_reg = (uint16_t)(0x2B6CU);
    ext_seg = 0x3C00U;
    goto L_019f;
L_0154:;
    src_reg = (uint16_t)(0x2B6EU);
    ext_seg = 0x3C00U;
    goto L_019f;
L_015b:;
    src_reg = (uint16_t)(0x2B70U);
    ext_seg = 0x3C00U;
    goto L_019f;
L_0162:;
    src_reg = (uint16_t)(0x2B72U);
    ext_seg = 0x3C00U;
    goto L_019f;
L_0169:;
    src_reg = (uint16_t)(0x2B74U);
    ext_seg = 0x3C00U;
    goto L_019f;
L_0170:;
    src_reg = (uint16_t)(0x2B76U);
    ext_seg = 0x3C00U;
    goto L_019f;
L_0177:;
    src_reg = (uint16_t)(0x2B78U);
    ext_seg = 0x3C00U;
    goto L_019f;
L_017e:;
    src_reg = (uint16_t)(0x2B7AU);
    ext_seg = 0x3C00U;
    goto L_019f;
L_0185:;
    src_reg = (uint16_t)(0x2B7CU);
    ext_seg = 0x3C00U;
    goto L_019f;
L_018c:;
    src_reg = (uint16_t)(0x2B7EU);
    ext_seg = 0x3C00U;
    goto L_019f;
L_0193:;
    src_reg = (uint16_t)(0x2B80U);
    ext_seg = 0x3C00U;
    goto L_019f;
L_019a:;
    src_reg = (uint16_t)(0x2B84U);
    ext_seg = 0x3C00U;
L_019f:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
L_01a7:;
    return acc;
}

/* ============================================================================
 * 8006:01AB (phys 0x8020B..0x803D7, size=461B)
 * Parameter DB Class 16 (meas_global) SET handler
 * ============================================================================ */
uint16_t param_meas_global_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8006U, ext_seg = 0x8006U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)attr_id; (void)fp_tmp;
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x14U)) { goto L_01bc; }
    goto L_0372;
L_01bc:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_01ef;
    case 1U: goto L_01fa;
    case 2U: goto L_0205;
    case 3U: goto L_0210;
    case 4U: goto L_0296;
    case 5U: goto L_02a1;
    case 6U: goto L_02d1;
    case 7U: goto L_02dc;
    case 8U: goto L_02e7;
    case 9U: goto L_02f7;
    case 10U: goto L_0301;
    case 11U: goto L_030b;
    case 12U: goto L_0315;
    case 13U: goto L_031f;
    case 14U: goto L_0329;
    case 15U: goto L_0333;
    case 16U: goto L_033d;
    case 17U: goto L_0347;
    case 18U: goto L_0351;
    case 19U: goto L_035b;
    case 20U: goto L_0365;
    default: break;
    }
L_01ef:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x2B5CU);
    data_seg = 0x3C00U;
    goto L_036d;
L_01fa:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x2B5EU);
    data_seg = 0x3C00U;
    goto L_036d;
L_0205:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x2B60U);
    data_seg = 0x3C00U;
    goto L_036d;
L_0210:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = (double)(int16_t)(mem_rd16(0x8006U, (uint16_t)(0x6ba)));
    cmp_lhs = (((double)(int16_t)(mem_rd16(0x8006U, (uint16_t)(0x6ba)))) < (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg))))) ? 0U : ((((double)(int16_t)(mem_rd16(0x8006U, (uint16_t)(0x6ba)))) > (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_0240; }
    acc = rom_report_instrument_error(5U, 0x13C5U, acc, 0U, acc, 0xFFFFU);
    fp_acc = (double)(int16_t)(mem_rd16(0x8006U, (uint16_t)(0x6ba)));
    goto L_026e;
L_0240:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = (double)(int16_t)(mem_rd16(0x8006U, (uint16_t)(0x6bc)));
    cmp_lhs = (((double)(int16_t)(mem_rd16(0x8006U, (uint16_t)(0x6bc)))) < (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg))))) ? 0U : ((((double)(int16_t)(mem_rd16(0x8006U, (uint16_t)(0x6bc)))) > (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_0274; }
    acc = rom_report_instrument_error(5U, 0x13C5U, acc, 0U, acc, 0xFFFFU);
    fp_acc = (double)(int16_t)(mem_rd16(0x8006U, (uint16_t)(0x6bc)));
L_026e:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg), (fp_acc));
L_0274:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F7CB_002F(0U);
    mem_wr16(0x3C00U, 0x2B62U, (uint16_t)(acc));
    acc = wfm_hist_process_2();
    goto L_0372;
L_0296:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x2B64U);
    data_seg = 0x3C00U;
    goto L_036d;
L_02a1:;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = param_meas_desc_get(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)), 0x15U, frame_bp - 2, 0x1130U);
    acc = meas_global_coord(val_off, val_seg, status);
    goto L_0372;
L_02d1:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x2B68U);
    data_seg = 0x3C00U;
    goto L_036d;
L_02dc:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x2B6AU);
    data_seg = 0x3C00U;
    goto L_036d;
L_02e7:;
    acc = meas_global_process(val_off, val_seg);
    goto L_0372;
L_02f7:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x2B6EU);
    data_seg = 0x3C00U;
    goto L_036d;
L_0301:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x2B70U);
    data_seg = 0x3C00U;
    goto L_036d;
L_030b:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x2B72U);
    data_seg = 0x3C00U;
    goto L_036d;
L_0315:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x2B74U);
    data_seg = 0x3C00U;
    goto L_036d;
L_031f:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x2B76U);
    data_seg = 0x3C00U;
    goto L_036d;
L_0329:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x2B78U);
    data_seg = 0x3C00U;
    goto L_036d;
L_0333:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x2B7AU);
    data_seg = 0x3C00U;
    goto L_036d;
L_033d:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x2B7CU);
    data_seg = 0x3C00U;
    goto L_036d;
L_0347:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x2B7EU);
    data_seg = 0x3C00U;
    goto L_036d;
L_0351:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x2B80U);
    data_seg = 0x3C00U;
    goto L_036d;
L_035b:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x2B82U);
    data_seg = 0x3C00U;
    goto L_036d;
L_0365:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(0x2B84U);
    data_seg = 0x3C00U;
L_036d:;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
L_0372:;
    return acc;
}

/* ============================================================================
 * 8006:0378 (phys 0x803D8..0x803F2, size=27B)
 * Measurement global config (Class 16): set_state
 * ============================================================================ */
uint16_t meas_global_set_state(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx)
{
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8006U;
    (void)meas_id; (void)chan_id; (void)slot_idx;
    acc = (uint16_t)(mem_rd16(0x8006U, (uint16_t)(0x662)));
    data_reg = (uint16_t)(mem_rd16(0x8006U, (uint16_t)(0x664)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
    return acc;
}

/* ============================================================================
 * 8006:0393 (phys 0x803F3..0x80475, size=131B)
 * Measurement global config (Class 16): process
 * ============================================================================ */
uint16_t meas_global_process(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t cur_val = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8006U, ext_seg = 0x8006U;
    (void)meas_id; (void)chan_id; (void)cur_val; (void)status; (void)tmp_val;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    dst_reg = (uint16_t)(0x2B6CU);
    data_seg = 0x3C00U;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(0x3C00U, 0x2B6CU, (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x2B76U));
    if ((acc) == (0xFFFFU)) { goto L_0410; }
    acc = meas_desc_get_record(mem_rd16(0x3C00U, 0x2B76U), frame_bp - 0x68, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x68);
    data_reg = (uint16_t)(0x1130U);
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x2B6CU));
    if ((acc) != (0x1U)) { goto L_03ec; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6c) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3e)));
    if ((acc) == (0xFFFFU)) { goto L_03ec; }
    status = (uint16_t)(0x1U);
    goto L_0400;
L_03ec:;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x2B66U));
    if ((acc) != (0x1U)) { goto L_0410; }
    status = (uint16_t)(0x0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6c) + 2U));
L_0400:;
    acc = meas_global_coord(frame_bp - 2, 0x1130U, mem_rd16(data_seg, (uint16_t)(dst_reg + 0x40)));
L_0410:;
    return acc;
}

/* ============================================================================
 * 8006:0416 (phys 0x80476..0x80592, size=285B)
 * Measurement global config (Class 16): coord
 * ============================================================================ */
uint16_t meas_global_coord(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8006U, ext_seg = 0x8006U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)meas_id; (void)chan_id; (void)attr_val; (void)status; (void)step_cnt;
    acc = meas_desc_get_record(mem_rd16(0x3C00U, 0x2B76U), frame_bp - 0x6e, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x6e);
    data_reg = (uint16_t)(0x1130U);
    attr_val = (uint16_t)(acc);
    step_cnt = (uint16_t)(data_reg);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x2B66U));
    if ((acc) != (mem_rd16(ext_seg, (uint16_t)(src_reg)))) { goto L_044f; }
    goto L_052d;
L_044f:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x72)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x72) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3e)));
    if ((acc) != (0xFFFFU)) { goto L_045d; }
    goto L_052d;
L_045d:;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x2B6CU));
    if ((acc) == (0x1U)) { goto L_046c; }
    goto L_052d;
L_046c:;
    dst_reg = (uint16_t)(0x2B66U);
    data_seg = 0x3C00U;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(0x3C00U, 0x2B66U, (uint16_t)(acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x72)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x72) + 2U));
    acc = meas_type_eval(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3e)), frame_bp - 8, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x72)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x72) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x38)));
    if ((acc) != (0x1U)) { goto L_049f; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)));
    goto L_04a8;
L_049f:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)));
L_04a8:;
    cur_val = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = (uint16_t)((acc) | (data_reg));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_04eb; }
    acc = acq_ext_get_state();
L_04b7:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) == (0xFFFFU)) { goto L_04eb; }
    if ((slot_idx) == (0x0U)) { goto L_04d1; }
    if ((acc) == (0x12FU)) { goto L_04e5; }
    if ((acc) == (0x130U)) { goto L_04e5; }
L_04d1:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = acq_ext_process_2(mem_rd16(data_seg, (uint16_t)(dst_reg)), mem_rd16(0x3C00U, 0x2B66U));
L_04e5:;
    cur_val = (uint16_t)((cur_val) + (0x2U));
    goto L_04b7;
L_04eb:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x72)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x72) + 2U));
    acc = acq_ext_process_2(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3e)), mem_rd16(0x3C00U, 0x2B66U));
    acc = param_meas_global_get(0U, 0xDU, frame_bp - 0x74, 0x1130U);
    acc = param_channel_cfg_set(flags, 0x2EU, mem_rd16(0x8006U, (uint16_t)(0x672)), mem_rd16(0x8006U, (uint16_t)(0x674)));
L_052d:;
    return acc;
}

/* ============================================================================
 * 8006:0533 (phys 0x80593..0x8060B, size=121B)
 * Measurement global config (Class 16): process
 * ============================================================================ */
uint16_t meas_global_process_2(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)status;
    status = (uint16_t)(0x1U);
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x1EE2U, 0x0002U), 0x1U);
    if ((mem_rd16(0x3C00U, 0x2B5CU)) == (0x0U)) { goto L_0597; }
    if ((int16_t)(mem_rd16(0x3C00U, 0x2B76U)) < (int16_t)(0x0U)) { goto L_058e; }
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x2B76U));
    if ((int16_t)(acc) >= (int16_t)(0x8U)) { goto L_058e; }
    acc = meas_chan_coord(acc);
    acc = meas_chan_coord_3();
    acc = param_meas_global_set(0U, 0x13U, frame_bp - 2, 0x1130U);
L_058e:;
    mem_wr16(0x3C00U, 0x2B5CU, (uint16_t)(0x0U));
L_0597:;
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x1EE2U, 0x0002U));
    return acc;
}

/* ============================================================================
 * 8006:05AC (phys 0x8060C..0x8060F, size=4B)
 * Measurement global config (Class 16): get_state
 * ============================================================================ */
uint16_t meas_global_get_state(void)
{
    uint16_t acc = 0U;
    return acc;
}

/* ============================================================================
 * 8061:0000 (phys 0x80610..0x806C1, size=178B)
 * Bank 1 measurement diagnostic task entry point
 * ============================================================================ */
uint16_t meas_diag_task_entry(void)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8061U;
    (void)dst_reg; (void)data_seg;
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)inb(data_reg)) & 0xFFU));
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0xC483U, 0x8073U), 0x1U);
    acc = (uint16_t)(mem_rd16(0x7EC5U, 0x07A0U));
    if ((acc) == (0x1U)) { goto L_009d; }
    if ((int16_t)(mem_rd16(0xC483U, 0x8073U)) < (int16_t)(0x0U)) { goto L_0094; }
    acc = (uint16_t)(mem_rd16(0xC483U, 0x8073U));
    if ((int16_t)(acc) >= (int16_t)(0x8U)) { goto L_0094; }
    acc = param_wfm_attr_get(mem_rd16(0xC483U, 0x8073U), 0x1U, frame_bp - 2, 0x1130U);
    if ((status) != (0x1U)) { goto L_006b; }
    acc = param_inst_master_get(0U, 0xBU, frame_bp - 4, 0x1130U);
    dst_reg = (uint16_t)(0x8073U);
    data_seg = 0xC483U;
    acc = (uint16_t)(slot_idx);
    mem_wr16(0xC483U, 0x8073U, (uint16_t)(acc));
L_006b:;
    if ((int16_t)(mem_rd16(0xC483U, 0x8073U)) < (int16_t)(0x0U)) { goto L_0094; }
    acc = (uint16_t)(mem_rd16(0xC483U, 0x8073U));
    if ((int16_t)(acc) >= (int16_t)(0x8U)) { goto L_0094; }
    acc = meas_chan_process_2(acc);
    acc = meas_chan_coord_2(mem_rd16(0xC483U, 0x8073U));
L_0094:;
    mem_wr16(0x7EC5U, 0x07A0U, (uint16_t)(0x1U));
L_009d:;
    acc = rom_vrtx_sem_post(1U, mem_rd16(0xC483U, 0x8073U));
    return acc;
}

/* ============================================================================
 * 8073:0000 (phys 0x80730..0x809A4, size=629B)
 * Measurement auxiliary class 20: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t meas_aux3_fpu_calc(void)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8073U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_acc; (void)fp_tmp;
    acc = meas_aux3_eval(0U, frame_bp - 4, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x742)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 2), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x742)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x74a)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0xa), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x74a)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x74a)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x12), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x74a)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x752)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x22), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x752)))));
    acc = meas_aux3_eval(0x1U, frame_bp - 4, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x1U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x75a)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 2), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x75a)))));
    fp_acc = 0.0;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0xa), (0.0));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x74a)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x12), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x74a)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x752)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x1a), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x752)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x762)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x22), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x762)))));
    acc = meas_aux3_eval(0x2U, frame_bp - 4, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x75a)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 2), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x75a)))));
    fp_acc = 0.0;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0xa), (0.0));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x74a)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x12), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x74a)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x76a)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x1a), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x76a)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x752)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x22), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x752)))));
    acc = meas_aux3_eval(0x3U, frame_bp - 4, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x3U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x772)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 2), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x772)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x77a)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0xa), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x77a)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x752)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x12), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x752)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x762)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x22), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x762)))));
    acc = meas_aux3_eval(0x4U, frame_bp - 4, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x4U));
    fp_acc = (double)(int16_t)(mem_rd16(0x8073U, (uint16_t)(0x782)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 2), ((double)(int16_t)(mem_rd16(0x8073U, (uint16_t)(0x782)))));
    fp_acc = 1.0;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0xa), (1.0));
    fp_acc = 1.0;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x12), (1.0));
    acc = meas_aux3_eval(0x5U, frame_bp - 4, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x5U));
    fp_acc = (double)(int16_t)(mem_rd16(0x8073U, (uint16_t)(0x784)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 2), ((double)(int16_t)(mem_rd16(0x8073U, (uint16_t)(0x784)))));
    fp_acc = 1.0;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0xa), (1.0));
    fp_acc = 1.0;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x12), (1.0));
    acc = meas_aux3_eval(0x6U, frame_bp - 4, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x6U));
    fp_acc = (double)(int16_t)(mem_rd16(0x8073U, (uint16_t)(0x786)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 2), ((double)(int16_t)(mem_rd16(0x8073U, (uint16_t)(0x786)))));
    fp_acc = (double)(int16_t)(mem_rd16(0x8073U, (uint16_t)(0x788)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0xa), ((double)(int16_t)(mem_rd16(0x8073U, (uint16_t)(0x788)))));
    fp_acc = 1.0;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x12), (1.0));
    acc = meas_aux3_eval(0x7U, frame_bp - 4, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x7U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x78a)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 2), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x78a)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x792)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0xa), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x792)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x74a)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x12), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x74a)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x762)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x22), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x762)))));
    acc = meas_aux3_eval(0x8U, frame_bp - 4, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x8U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x75a)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 2), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x75a)))));
    fp_acc = 0.0;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0xa), (0.0));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x74a)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x12), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x74a)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x76a)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x1a), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x76a)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x752)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x22), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x752)))));
    acc = meas_aux3_eval(0x9U, frame_bp - 4, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x9U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x772)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 2), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x772)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x77a)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0xa), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x77a)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x752)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x12), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x752)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x762)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x22), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x762)))));
    return acc;
}

/* ============================================================================
 * 8073:0275 (phys 0x809A5..0x80BBA, size=534B)
 * Parameter DB Class 20 (meas_aux3) GET handler
 * ============================================================================ */
uint16_t param_meas_aux3_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8073U, ext_seg = 0x8073U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)val_off; (void)val_seg; (void)fp_tmp;
    acc = (uint16_t)(mem_rd16(0x2685U, 0x0000U));
    if ((acc) != (0x3E7U)) { goto L_02a1; }
    if ((attr_id) != (0x2U)) { goto L_0296; }
    attr_id = (uint16_t)(0x8U);
    goto L_02a1;
L_0296:;
    if ((attr_id) != (0x3U)) { goto L_02a1; }
    attr_id = (uint16_t)(0x9U);
L_02a1:;
    acc = meas_aux3_eval(attr_id, frame_bp - 4, 0x1130U);
    if ((acc) == (0x1U)) { goto L_02b9; }
    goto L_0485;
L_02b9:;
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0xDU)) { goto L_02c4; }
    goto L_0485;
L_02c4:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_02e9;
    case 1U: goto L_02f7;
    case 2U: goto L_0301;
    case 3U: goto L_030b;
    case 4U: goto L_0315;
    case 5U: goto L_031f;
    case 6U: goto L_0329;
    case 7U: goto L_0354;
    case 8U: goto L_036a;
    case 9U: goto L_0384;
    case 10U: goto L_038d;
    case 11U: goto L_03dd;
    case 12U: goto L_042c;
    case 13U: goto L_0445;
    default: break;
    }
L_02e9:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
L_02f2:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_0485;
L_02f7:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 2)));
    goto L_047f;
L_0301:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xa)));
    goto L_047f;
L_030b:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x12)));
    goto L_047f;
L_0315:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x1a)));
    goto L_047f;
L_031f:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x22)));
    goto L_047f;
L_0329:;
    acc = (uint16_t)(mem_rd16(0x2685U, 0x0000U));
    if ((acc) == (0x3E7U)) { goto L_02f7; }
    acc = (uint16_t)(0xCU);
L_033d:;
    acc = param_trace_desc_get(mem_rd16(0x2685U, 0x0000U), acc, 0U, 0U);
    fp_acc = (double)(int16_t)(slot_idx);
    goto L_047f;
L_0354:;
    acc = (uint16_t)(mem_rd16(0x2685U, 0x0000U));
    if ((acc) == (0x3E7U)) { goto L_0301; }
    acc = (uint16_t)(0xAU);
    goto L_033d;
L_036a:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 2)));
L_0371:;
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    goto L_02f2;
L_0384:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xa)));
    goto L_0371;
L_038d:;
    if ((attr_id) == (0x2U)) { goto L_0399; }
    if ((attr_id) != (0x8U)) { goto L_03d4; }
L_0399:;
    acc = param_meas_desc_get(mem_rd16(0x2685U, 0x0000U), 0x15U, frame_bp - 0xa, 0x1130U);
    acc = (uint16_t)(mem_rd16(0x2685U, 0x0000U));
    if ((acc) != (0x3E7U)) { goto L_03c0; }
    goto L_02f7;
L_03c0:;
    if ((cur_val) != (0x0U)) { goto L_03c9; }
    goto L_02f7;
L_03c9:;
L_03ca:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 2)));
    goto L_0472;
L_03d4:;
    goto L_03ca;
L_03dd:;
    if ((attr_id) == (0x2U)) { goto L_03e9; }
    if ((attr_id) != (0x8U)) { goto L_0423; }
L_03e9:;
    acc = param_meas_desc_get(mem_rd16(0x2685U, 0x0000U), 0x15U, frame_bp - 0xa, 0x1130U);
    acc = (uint16_t)(mem_rd16(0x2685U, 0x0000U));
    if ((acc) != (0x3E7U)) { goto L_0410; }
    goto L_0301;
L_0410:;
    if ((cur_val) != (0x0U)) { goto L_0419; }
    goto L_0301;
L_0419:;
L_041a:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xa)));
    goto L_0472;
L_0423:;
    goto L_041a;
L_042c:;
    acc = (uint16_t)(mem_rd16(0x2685U, 0x0000U));
    if ((acc) != (0x3E7U)) { goto L_043b; }
    goto L_02f7;
L_043b:;
    acc = (uint16_t)(0xCU);
    goto L_045c;
L_0445:;
    acc = (uint16_t)(mem_rd16(0x2685U, 0x0000U));
    if ((acc) != (0x3E7U)) { goto L_0454; }
    goto L_0301;
L_0454:;
    acc = (uint16_t)(0xAU);
L_045c:;
    acc = param_trace_desc_get(mem_rd16(data_seg, (uint16_t)(dst_reg)), acc, 0U, 0U);
    fp_acc = (double)(int16_t)(slot_idx);
L_0472:;
    acc = rom_fpu_check_exception(0U);
    acc = cal_scale_fpu_scale_10(0U, 0U, 0U, 0U, 0U);
L_047f:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg), (fp_acc));
L_0485:;
    return acc;
}

/* ============================================================================
 * 8073:048B (phys 0x80BBB..0x80C50, size=150B)
 * Parameter DB Class 20 (meas_aux3) SET handler
 * ============================================================================ */
uint16_t param_meas_aux3_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8073U, ext_seg = 0x8073U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)val_off; (void)val_seg; (void)fp_acc; (void)fp_tmp;
    acc = meas_aux3_eval(attr_id, frame_bp - 4, 0x1130U);
    if ((acc) != (0x1U)) { goto L_051b; }
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) > (uint16_t)(0x5U)) { goto L_051b; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_04c5;
    case 1U: goto L_04d2;
    case 2U: goto L_04e1;
    case 3U: goto L_04f0;
    case 4U: goto L_04ff;
    case 5U: goto L_050e;
    default: break;
    }
L_04c5:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_051b;
L_04d2:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 2), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    goto L_051b;
L_04e1:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0xa), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    goto L_051b;
L_04f0:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x12), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    goto L_051b;
L_04ff:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x1a), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    goto L_051b;
L_050e:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x22), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
L_051b:;
    return acc;
}

/* ============================================================================
 * 8073:0521 (phys 0x80C51..0x80C86, size=54B)
 * Measurement auxiliary class 20: eval
 * ============================================================================ */
uint16_t meas_aux3_eval(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx)
{
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8073U;
    (void)chan_id; (void)slot_idx;
    if ((int16_t)(meas_id) < (int16_t)(0x0U)) { goto L_0551; }
    if ((int16_t)(meas_id) >= (int16_t)(0xAU)) { goto L_0551; }
    acc = (uint16_t)(meas_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8073U, (uint16_t)(0x7a2))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0x8073U, (uint16_t)(0x79e))));
    data_reg = (uint16_t)(mem_rd16(0x8073U, (uint16_t)(0x7a0)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
    acc = (uint16_t)(0x1U);
    goto L_0553;
L_0551:;
    acc = (uint16_t)((acc) - (acc));
L_0553:;
    return acc;
}

/* ============================================================================
 * 8073:0557 (phys 0x80C87..0x80E70, size=490B)
 * Measurement auxiliary class 20: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t meas_aux3_fpu_scale(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx)
{
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8073U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp;
    if ((meas_id) != (0x3E7U)) { goto L_0581; }
    acc = meas_aux3_eval(0x8U, frame_bp - 4, 0x1130U);
    acc = (uint16_t)(0x9U);
    goto L_059a;
L_0581:;
    acc = meas_aux3_eval(0x2U, frame_bp - 4, 0x1130U);
    acc = (uint16_t)(0x3U);
L_059a:;
    acc = meas_aux3_eval(acc, 0U, 0U);
    if ((chan_id) == (0x0U)) { goto L_05ac; }
    goto L_064c;
L_05ac:;
    if ((slot_idx) != (0x0U)) { goto L_060e; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x75a)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 2), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x75a)))));
    fp_acc = 0.0;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0xa), (0.0));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x74a)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x12), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x74a)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x76a)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x1a), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x76a)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x752)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x22), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x752)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x772)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 2), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x772)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x77a)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0xa), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x77a)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x74a)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x12), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x74a)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x752)));
    goto L_0737;
L_060e:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x75a)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 2), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x75a)))));
    fp_acc = 0.0;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0xa), (0.0));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x74a)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x12), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x74a)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x752)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x22), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x752)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x7a4)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 2), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x7a4)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x7ac)));
    goto L_0723;
L_064c:;
    if ((slot_idx) != (0x0U)) { goto L_069d; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x772)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 2), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x772)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x77a)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0xa), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x77a)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x74a)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x12), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x74a)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x76a)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x1a), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x76a)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x752)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x22), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x752)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x772)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 2), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x772)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x77a)));
    goto L_0723;
L_069d:;
    if ((meas_id) != (0x3E7U)) { goto L_06b4; }
    fp_acc = 1.0;
    tmp_val = (uint16_t)(int16_t)(1.0);
    fp_acc = 0.0;
    limit_val = (uint16_t)(int16_t)(0.0);
    goto L_06c9;
L_06b4:;
    acc = vertical_cfg_fpu_calc(meas_id, frame_bp - 0xc, 0x1130U, frame_bp - 0x10, 0x1130U);
L_06c9:;
    fp_acc = (double)(int16_t)(tmp_val);
    fp_acc = ((double)(int16_t)(tmp_val) * mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x7a4))));
    fp_acc = (fp_acc + (double)(int16_t)(limit_val));
    fp_scale = (fp_acc);
    fp_acc = (double)(int16_t)(tmp_val);
    fp_acc = ((double)(int16_t)(tmp_val) * mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x7ac))));
    fp_acc = (fp_acc + (double)(int16_t)(limit_val));
    fp_val = (fp_acc);
    fp_acc = fp_scale;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 2), (fp_scale));
    fp_acc = fp_val;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0xa), (fp_val));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x752)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x12), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x752)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x762)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x22), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x762)))));
    fp_acc = fp_scale;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 2), (fp_scale));
    fp_acc = fp_val;
L_0723:;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0xa), (fp_acc));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x752)));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x12), (mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x752)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8073U, (uint16_t)(0x762)));
L_0737:;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x22), (fp_acc));
    return acc;
}

/* ============================================================================
 * 80EF:0000 (phys 0x80EF0..0x80F3D, size=78B)
 * Measurement auxiliary class 18: process
 * ============================================================================ */
uint16_t meas_aux1_process(void)
{
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x80EFU;
    acc = meas_aux1_eval(0U, frame_bp - 4, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    acc = (uint16_t)(mem_rd16(0x80EFU, (uint16_t)(0x222)));
    data_reg = (uint16_t)(mem_rd16(0x80EFU, (uint16_t)(0x224)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(data_reg));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xe), (uint16_t)(0x0U));
    return acc;
}

/* ============================================================================
 * 80EF:004E (phys 0x80F3E..0x81028, size=235B)
 * Parameter DB Class 18 (meas_aux1) GET handler
 * ============================================================================ */
uint16_t param_meas_aux1_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x80EFU, ext_seg = 0x80EFU;
    (void)cur_val; (void)slot_idx;
    acc = meas_aux1_eval(attr_id, frame_bp - 4, 0x1130U);
    if ((acc) == (0x1U)) { goto L_006e; }
    goto L_0133;
L_006e:;
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x6U)) { goto L_0079; }
    goto L_0133;
L_0079:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0090;
    case 1U: goto L_00a8;
    case 2U: goto L_00bb;
    case 3U: goto L_00d3;
    case 4U: goto L_00eb;
    case 5U: goto L_0103;
    case 6U: goto L_011b;
    default: break;
    }
L_0090:;
    acc = (uint16_t)(val_off);
    data_reg = (uint16_t)(val_seg);
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(data_reg);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    goto L_0131;
L_00a8:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
    goto L_0133;
L_00bb:;
    acc = (uint16_t)(val_off);
    data_reg = (uint16_t)(val_seg);
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(data_reg);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 6)));
    goto L_0131;
L_00d3:;
    acc = (uint16_t)(val_off);
    data_reg = (uint16_t)(val_seg);
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(data_reg);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 8)));
    goto L_0131;
L_00eb:;
    acc = (uint16_t)(val_off);
    data_reg = (uint16_t)(val_seg);
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(data_reg);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xa)));
    goto L_0131;
L_0103:;
    acc = (uint16_t)(val_off);
    data_reg = (uint16_t)(val_seg);
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(data_reg);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xc)));
    goto L_0131;
L_011b:;
    acc = (uint16_t)(val_off);
    data_reg = (uint16_t)(val_seg);
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(data_reg);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xe)));
L_0131:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
L_0133:;
    return acc;
}

/* ============================================================================
 * 80EF:0139 (phys 0x81029..0x810DB, size=179B)
 * Parameter DB Class 18 (meas_aux1) SET handler
 * ============================================================================ */
uint16_t param_meas_aux1_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x80EFU, ext_seg = 0x80EFU;
    (void)cur_val; (void)slot_idx;
    acc = meas_aux1_eval(attr_id, frame_bp - 4, 0x1130U);
    if ((acc) == (0x1U)) { goto L_0159; }
    goto L_01e6;
L_0159:;
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x6U)) { goto L_0164; }
    goto L_01e6;
L_0164:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_017b;
    case 1U: goto L_0188;
    case 2U: goto L_01a2;
    case 3U: goto L_01b0;
    case 4U: goto L_01be;
    case 5U: goto L_01cc;
    case 6U: goto L_01da;
    default: break;
    }
L_017b:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
L_0184:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_01e6;
L_0188:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(val_off);
    ext_seg = (uint16_t)(val_seg);
    goto L_0184;
L_01a2:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(acc));
    goto L_01e6;
L_01b0:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(acc));
    goto L_01e6;
L_01be:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(acc));
    goto L_01e6;
L_01cc:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(acc));
    goto L_01e6;
L_01da:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xe), (uint16_t)(acc));
L_01e6:;
    return acc;
}

/* ============================================================================
 * 80EF:01EC (phys 0x810DC..0x81110, size=53B)
 * Measurement auxiliary class 18: eval
 * ============================================================================ */
uint16_t meas_aux1_eval(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx)
{
    uint16_t acc = 0U, cnt_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x80EFU;
    (void)chan_id; (void)slot_idx;
    if ((int16_t)(meas_id) < (int16_t)(0x0U)) { goto L_021b; }
    if ((int16_t)(meas_id) >= (int16_t)(0x1U)) { goto L_021b; }
    acc = (uint16_t)(meas_id);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x4U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    acc = (uint16_t)((acc) + (mem_rd16(0x80EFU, (uint16_t)(0x226))));
    data_reg = (uint16_t)(mem_rd16(0x80EFU, (uint16_t)(0x228)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
    acc = (uint16_t)(0x1U);
    goto L_021d;
L_021b:;
    acc = (uint16_t)((acc) - (acc));
L_021d:;
    return acc;
}

/* ============================================================================
 * 8112:0000 (phys 0x81120..0x81146, size=39B)
 * Measurement slot config (Class 11): set_state
 * ============================================================================ */
uint16_t meas_slot_set_state(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U;
    status = (uint16_t)(0x0U);
L_000b:;
    if ((int16_t)(status) >= (int16_t)(0x8U)) { goto L_0021; }
    acc = meas_slot_eval(status);
    status = (uint16_t)((status) + 1U);
    goto L_000b;
L_0021:;
    return acc;
}

/* ============================================================================
 * 8112:0027 (phys 0x81147..0x8118D, size=71B)
 * Measurement slot config (Class 11): eval
 * ============================================================================ */
uint16_t meas_slot_eval(uint16_t meas_id)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8112U;
    (void)slot_idx;
    acc = (uint16_t)(meas_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8112U, (uint16_t)(0x396))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0x8112U, (uint16_t)(0x392))));
    data_reg = (uint16_t)(mem_rd16(0x8112U, (uint16_t)(0x394)));
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(data_reg);
    status = (uint16_t)(0x0U);
L_004c:;
    if ((int16_t)(status) >= (int16_t)(0x6U)) { goto L_0068; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    acc = (uint16_t)(status);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0xFFFFU));
    cur_val = (uint16_t)((cur_val) + (0x4U));
    status = (uint16_t)((status) + 1U);
    goto L_004c;
L_0068:;
    return acc;
}

/* ============================================================================
 * 8112:006E (phys 0x8118E..0x811C1, size=52B)
 * Parameter DB Class 11 (meas_slot) GET handler
 * ============================================================================ */
uint16_t param_meas_slot_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0x8112U, ext_seg = 0x8112U;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a))) < (int16_t)(0x0U)) { goto L_009e; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)));
    if ((int16_t)(acc) >= (int16_t)(0x8U)) { goto L_009e; }
    acc = meas_slot_process(acc, attr_id, obj_id, val_off, val_seg);
L_009e:;
    return acc;
}

/* ============================================================================
 * 8112:00A2 (phys 0x811C2..0x81217, size=86B)
 * Measurement slot config (Class 11): process
 * ============================================================================ */
uint16_t meas_slot_process(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off, uint16_t out_seg)
{
    uint16_t cur_val = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8112U, ext_seg = 0x8112U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)out_off; (void)out_seg; (void)cur_val; (void)tmp_val;
    acc = meas_slot_copy_buf(meas_id, chan_id, frame_bp - 4, 0x1130U);
    if ((acc) != (0x1U)) { goto L_00f2; }
    acc = (uint16_t)(frame_bp - 4);
    data_reg = (uint16_t)(0x1130U);
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_00db; }
    if ((acc) == (0x1U)) { goto L_00e6; }
    goto L_00f2;
L_00db:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    goto L_00f0;
L_00e6:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)));
L_00f0:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
L_00f2:;
    return acc;
}

/* ============================================================================
 * 8112:00F8 (phys 0x81218..0x8124B, size=52B)
 * Parameter DB Class 11 (meas_slot) SET handler
 * ============================================================================ */
uint16_t param_meas_slot_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0x8112U, ext_seg = 0x8112U;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a))) < (int16_t)(0x0U)) { goto L_0128; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)));
    if ((int16_t)(acc) >= (int16_t)(0x8U)) { goto L_0128; }
    acc = meas_slot_process_2(acc, attr_id, obj_id, val_off, val_seg);
L_0128:;
    return acc;
}

/* ============================================================================
 * 8112:012C (phys 0x8124C..0x812B6, size=107B)
 * Measurement slot config (Class 11): process
 * ============================================================================ */
uint16_t meas_slot_process_2(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off, uint16_t out_seg)
{
    uint16_t cur_val = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8112U, ext_seg = 0x8112U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)out_off; (void)out_seg; (void)cur_val; (void)tmp_val;
    acc = meas_slot_copy_buf(meas_id, chan_id, frame_bp - 4, 0x1130U);
    if ((acc) != (0x1U)) { goto L_0191; }
    acc = (uint16_t)(frame_bp - 4);
    data_reg = (uint16_t)(0x1130U);
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0165; }
    if ((acc) == (0x1U)) { goto L_0172; }
    goto L_017e;
L_0165:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_017e;
L_0172:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(acc));
L_017e:;
    acc = meas_slot_copy_buf_2(meas_id, chan_id, frame_bp - 4, 0x1130U);
L_0191:;
    return acc;
}

/* ============================================================================
 * 8112:0197 (phys 0x812B7..0x81348, size=146B)
 * Measurement slot config (Class 11): copy_buf
 * ============================================================================ */
uint16_t meas_slot_copy_buf(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off)
{
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8112U, ext_seg = 0x8112U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    if ((int16_t)(meas_id) < (int16_t)(0x0U)) { goto L_01ed; }
    if ((int16_t)(meas_id) >= (int16_t)(0x8U)) { goto L_01ed; }
    if ((int16_t)(chan_id) < (int16_t)(0x0U)) { goto L_01e9; }
    if ((int16_t)(chan_id) >= (int16_t)(0x6U)) { goto L_01e9; }
    dst_reg = (uint16_t)(chan_id);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(meas_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8112U, (uint16_t)(0x396))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0x8112U, (uint16_t)(0x392))));
    data_reg = (uint16_t)(mem_rd16(0x8112U, (uint16_t)(0x394)));
    acc = (uint16_t)((acc) + (dst_reg));
    acc = rom_memcpy_ds(5U, slot_idx, out_off, acc, data_reg, 0x4U);
    goto L_0220;
L_01e9:;
    acc = (uint16_t)((acc) - (acc));
    goto L_0223;
L_01ed:;
    if ((int16_t)(meas_id) < (int16_t)(0x8U)) { goto L_01e9; }
    acc = acq_main_copy_buf(meas_id, frame_bp - 0xb6, 0x1130U, 0x1U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_01e9; }
    src_reg = (uint16_t)(chan_id);
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)((src_reg) + (frame_bp));
    ext_seg = (uint16_t)(0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg - 0x84)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(acc));
L_0220:;
    acc = (uint16_t)(0x1U);
L_0223:;
    return acc;
}

/* ============================================================================
 * 8112:0229 (phys 0x81349..0x813E7, size=159B)
 * Measurement slot config (Class 11): copy_buf
 * ============================================================================ */
uint16_t meas_slot_copy_buf_2(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off)
{
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8112U, ext_seg = 0x8112U;
    if ((int16_t)(meas_id) < (int16_t)(0x0U)) { goto L_027f; }
    if ((int16_t)(meas_id) >= (int16_t)(0x8U)) { goto L_027f; }
    if ((int16_t)(chan_id) < (int16_t)(0x0U)) { goto L_027b; }
    if ((int16_t)(chan_id) >= (int16_t)(0x6U)) { goto L_027b; }
    dst_reg = (uint16_t)(chan_id);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(meas_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8112U, (uint16_t)(0x396))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0x8112U, (uint16_t)(0x392))));
    data_reg = (uint16_t)(mem_rd16(0x8112U, (uint16_t)(0x394)));
    acc = (uint16_t)((acc) + (dst_reg));
    acc = rom_memcpy_ds(5U, acc, data_reg, slot_idx, out_off, 0x4U);
    goto L_02bf;
L_027b:;
    acc = (uint16_t)((acc) - (acc));
    goto L_02c2;
L_027f:;
    if ((int16_t)(meas_id) < (int16_t)(0x8U)) { goto L_027b; }
    acc = acq_main_copy_buf(meas_id, frame_bp - 0xb6, 0x1130U, 0x1U);
    dst_reg = (uint16_t)(chan_id);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (frame_bp));
    data_seg = (uint16_t)(0x1130U);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)));
    mem_wr16(data_seg, (uint16_t)(dst_reg - 0x84), (uint16_t)(acc));
    acc = acq_main_copy_buf_2(meas_id, frame_bp - 0xb6, 0x1130U);
L_02bf:;
    acc = (uint16_t)(0x1U);
L_02c2:;
    return acc;
}

/* ============================================================================
 * 8112:02C8 (phys 0x813E8..0x81424, size=61B)
 * Measurement slot config (Class 11): process
 * ============================================================================ */
uint16_t meas_slot_process_3(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0x8112U, ext_seg = 0x8112U;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a))) < (int16_t)(0x0U)) { goto L_02fc; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)));
    if ((int16_t)(acc) >= (int16_t)(0x8U)) { goto L_02fc; }
    acc = meas_slot_process_4(acc, meas_id, chan_id, slot_idx, out_off, acc);
    status = (uint16_t)(acc);
L_02fc:;
    acc = (uint16_t)(status);
    return acc;
}

/* ============================================================================
 * 8112:0305 (phys 0x81425..0x814B0, size=140B)
 * Measurement slot config (Class 11): process
 * ============================================================================ */
uint16_t meas_slot_process_4(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off, uint16_t out_seg, uint16_t mode)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8112U, ext_seg = 0x8112U;
    (void)slot_idx; (void)out_off; (void)out_seg; (void)mode; (void)cur_val; (void)tmp_val;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    limit_val = (uint16_t)(acc);
    step_cnt = (uint16_t)(0x0U);
    if ((chan_id) != (0x1U)) { goto L_0383; }
L_0320:;
    if ((step_cnt) != (0x0U)) { goto L_0362; }
    if ((int16_t)(limit_val) >= (int16_t)(0x6U)) { goto L_0362; }
    acc = meas_slot_copy_buf(meas_id, limit_val, frame_bp - 4, 0x1130U);
    acc = (uint16_t)(frame_bp - 4);
    data_reg = (uint16_t)(0x1130U);
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    if ((acc) != (mem_rd16(ext_seg, (uint16_t)(src_reg)))) { goto L_035d; }
    step_cnt = (uint16_t)(0x1U);
L_035d:;
    limit_val = (uint16_t)((limit_val) + 1U);
    goto L_0320;
L_0362:;
    if ((step_cnt) != (0x0U)) { goto L_0376; }
    limit_val = (uint16_t)(0xFFFFU);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    goto L_0388;
L_0376:;
    limit_val = (uint16_t)((limit_val) - 1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    acc = (uint16_t)(limit_val);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_0388;
L_0383:;
    limit_val = (uint16_t)(0xFFFEU);
L_0388:;
    acc = (uint16_t)(limit_val);
    return acc;
}

/* ============================================================================
 * 814C:0000 (phys 0x814C0..0x81565, size=166B)
 * Measurement auxiliary class 19: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t meas_aux2_fpu_calc(void)
{
    uint16_t slot_idx = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x814CU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_acc; (void)fp_tmp;
    slot_idx = (uint16_t)(0x0U);
    acc = meas_aux2_eval(slot_idx, frame_bp - 4, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    fp_acc = 0.0;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 2), (0.0));
    fp_acc = 0.0;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0xa), (0.0));
    fp_acc = 0.0;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x12), (0.0));
    fp_acc = 0.0;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x1a), (0.0));
    fp_acc = 0.0;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x22), (0.0));
    fp_acc = 0.0;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x2a), (0.0));
    fp_acc = 0.0;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x3a), (0.0));
    fp_acc = 0.0;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x42), (0.0));
    fp_acc = 0.0;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x32), (0.0));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x4a), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x4c), (uint16_t)(0x0U));
    fp_acc = 0.0;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x4e), (0.0));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x56), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x58), (uint16_t)(0x0U));
    fp_acc = 0.0;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x5a), (0.0));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x62), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x64), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x66), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x68), (uint16_t)(0x0U));
    fp_acc = 0.0;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x6a), (0.0));
    return acc;
}

/* ============================================================================
 * 814C:00A6 (phys 0x81566..0x816B5, size=336B)
 * Parameter DB Class 19 (meas_aux2) GET handler
 * ============================================================================ */
uint16_t param_meas_aux2_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x814CU, ext_seg = 0x814CU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)val_off; (void)val_seg; (void)fp_tmp;
    acc = meas_aux2_eval(attr_id, frame_bp - 4, 0x1130U);
    if ((acc) == (0x1U)) { goto L_00c6; }
    goto L_01f0;
L_00c6:;
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x14U)) { goto L_00d1; }
    goto L_01f0;
L_00d1:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0104;
    case 1U: goto L_0112;
    case 2U: goto L_011c;
    case 3U: goto L_0126;
    case 4U: goto L_0130;
    case 5U: goto L_013a;
    case 6U: goto L_0144;
    case 7U: goto L_014e;
    case 8U: goto L_0158;
    case 9U: goto L_0162;
    case 10U: goto L_016b;
    case 11U: goto L_0177;
    case 12U: goto L_0183;
    case 13U: goto L_018c;
    case 14U: goto L_0199;
    case 15U: goto L_01a6;
    case 16U: goto L_01af;
    case 17U: goto L_01bc;
    case 18U: goto L_01c9;
    case 19U: goto L_01d6;
    case 20U: goto L_01e3;
    default: break;
    }
L_0104:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
L_010d:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_01f0;
L_0112:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 2)));
    goto L_01ea;
L_011c:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xa)));
    goto L_01ea;
L_0126:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x12)));
    goto L_01ea;
L_0130:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x1a)));
    goto L_01ea;
L_013a:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x22)));
    goto L_01ea;
L_0144:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x2a)));
    goto L_01ea;
L_014e:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x3a)));
    goto L_01ea;
L_0158:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x42)));
    goto L_01ea;
L_0162:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x32)));
    goto L_01ea;
L_016b:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x4a)));
    goto L_010d;
L_0177:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x4c)));
    goto L_010d;
L_0183:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x4e)));
    goto L_01ea;
L_018c:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x56)));
    goto L_010d;
L_0199:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x58)));
    goto L_010d;
L_01a6:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x5a)));
    goto L_01ea;
L_01af:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x62)));
    goto L_010d;
L_01bc:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x64)));
    goto L_010d;
L_01c9:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x66)));
    goto L_010d;
L_01d6:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x68)));
    goto L_010d;
L_01e3:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x6a)));
L_01ea:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg), (fp_acc));
L_01f0:;
    return acc;
}

/* ============================================================================
 * 814C:01F6 (phys 0x816B6..0x81853, size=414B)
 * Parameter DB Class 19 (meas_aux2) SET handler
 * ============================================================================ */
uint16_t param_meas_aux2_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x814CU, ext_seg = 0x814CU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)val_off; (void)val_seg; (void)fp_acc; (void)fp_tmp;
    acc = meas_aux2_eval(attr_id, frame_bp - 4, 0x1130U);
    if ((acc) == (0x1U)) { goto L_0216; }
    goto L_038e;
L_0216:;
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x14U)) { goto L_0221; }
    goto L_038e;
L_0221:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0254;
    case 1U: goto L_0262;
    case 2U: goto L_0272;
    case 3U: goto L_0282;
    case 4U: goto L_0292;
    case 5U: goto L_02a2;
    case 6U: goto L_02b2;
    case 7U: goto L_02c2;
    case 8U: goto L_02d2;
    case 9U: goto L_02e2;
    case 10U: goto L_02f2;
    case 11U: goto L_0301;
    case 12U: goto L_030f;
    case 13U: goto L_031e;
    case 14U: goto L_032c;
    case 15U: goto L_033a;
    case 16U: goto L_0349;
    case 17U: goto L_0357;
    case 18U: goto L_0365;
    case 19U: goto L_0373;
    case 20U: goto L_0381;
    default: break;
    }
L_0254:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_038e;
L_0262:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 2), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    goto L_038e;
L_0272:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0xa), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    goto L_038e;
L_0282:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x12), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    goto L_038e;
L_0292:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x1a), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    goto L_038e;
L_02a2:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x22), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    goto L_038e;
L_02b2:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x2a), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    goto L_038e;
L_02c2:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x3a), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    goto L_038e;
L_02d2:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x42), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    goto L_038e;
L_02e2:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x32), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    goto L_038e;
L_02f2:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x4a), (uint16_t)(acc));
    goto L_038e;
L_0301:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x4c), (uint16_t)(acc));
    goto L_038e;
L_030f:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x4e), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    goto L_038e;
L_031e:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x56), (uint16_t)(acc));
    goto L_038e;
L_032c:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x58), (uint16_t)(acc));
    goto L_038e;
L_033a:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x5a), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    goto L_038e;
L_0349:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x62), (uint16_t)(acc));
    goto L_038e;
L_0357:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x64), (uint16_t)(acc));
    goto L_038e;
L_0365:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x66), (uint16_t)(acc));
    goto L_038e;
L_0373:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x68), (uint16_t)(acc));
    goto L_038e;
L_0381:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x6a), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
L_038e:;
    return acc;
}

/* ============================================================================
 * 814C:0394 (phys 0x81854..0x81889, size=54B)
 * Measurement auxiliary class 19: eval
 * ============================================================================ */
uint16_t meas_aux2_eval(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx)
{
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x814CU;
    (void)chan_id; (void)slot_idx;
    if ((int16_t)(meas_id) < (int16_t)(0x0U)) { goto L_03c4; }
    if ((int16_t)(meas_id) >= (int16_t)(0x1U)) { goto L_03c4; }
    acc = (uint16_t)(meas_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x814CU, (uint16_t)(0x3ce))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0x814CU, (uint16_t)(0x3ca))));
    data_reg = (uint16_t)(mem_rd16(0x814CU, (uint16_t)(0x3cc)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
    acc = (uint16_t)(0x1U);
    goto L_03c6;
L_03c4:;
    acc = (uint16_t)((acc) - (acc));
L_03c6:;
    return acc;
}

/* ============================================================================
 * 8189:0000 (phys 0x81890..0x81898, size=9B)
 * Measurement type selector (Class 14): get_state
 * ============================================================================ */
uint16_t meas_type_get_state(void)
{
    uint16_t acc = 0U;
    return acc;
}

/* ============================================================================
 * 8189:0009 (phys 0x81899..0x81944, size=172B)
 * Parameter DB Class 14 (meas_type) GET handler
 * ============================================================================ */
uint16_t param_meas_type_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8189U, ext_seg = 0x8189U;
    (void)val_off; (void)val_seg;
    acc = meas_type_eval(attr_id, frame_bp - 4, 0x1130U);
    if ((acc) == (0x1U)) { goto L_0029; }
    goto L_00af;
L_0029:;
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) > (uint16_t)(0x8U)) { goto L_00af; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_004c;
    case 1U: goto L_0057;
    case 2U: goto L_0063;
    case 3U: goto L_0076;
    case 4U: goto L_00af;
    case 5U: goto L_0081;
    case 6U: goto L_008c;
    case 7U: goto L_0098;
    case 8U: goto L_00a3;
    default: break;
    }
L_004c:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    goto L_00ad;
L_0057:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)));
    goto L_00ad;
L_0063:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
L_006c:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
    goto L_00af;
L_0076:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)));
    goto L_006c;
L_0081:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x12)));
    goto L_006c;
L_008c:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x14)));
    goto L_00ad;
L_0098:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x16)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    goto L_006c;
L_00a3:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x1a)));
L_00ad:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
L_00af:;
    return acc;
}

/* ============================================================================
 * 8189:00B5 (phys 0x81945..0x8194D, size=9B)
 * Parameter DB Class 14 (meas_type) SET handler
 * ============================================================================ */
uint16_t param_meas_type_set(void)
{
    uint16_t acc = 0U;
    return acc;
}

/* ============================================================================
 * 8189:00BE (phys 0x8194E..0x81983, size=54B)
 * Measurement type selector (Class 14): eval
 * ============================================================================ */
uint16_t meas_type_eval(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx)
{
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8189U;
    (void)chan_id; (void)slot_idx;
    meas_id = (uint16_t)((meas_id) - (0x12CU));
    if ((int16_t)(meas_id) < (int16_t)(0x0U)) { goto L_00ee; }
    if ((int16_t)(meas_id) >= (int16_t)(0x25U)) { goto L_00ee; }
    acc = (uint16_t)(meas_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8189U, (uint16_t)(0xf4))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (0x2B8U));
    data_reg = (uint16_t)(0x8189U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
    acc = (uint16_t)(0x1U);
    goto L_00f0;
L_00ee:;
    acc = (uint16_t)((acc) - (acc));
L_00f0:;
    return acc;
}

/* ============================================================================
 * 81F6:0000 (phys 0x81F60..0x81FB0, size=81B)
 * Measurement limits/thresholds (Class 13): fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t meas_limit_fpu_calc(uint16_t meas_id)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x81F6U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)cur_val; (void)fp_acc; (void)fp_tmp;
    slot_idx = (uint16_t)(0x13DU);
    acc = (uint16_t)(meas_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x81F6U, (uint16_t)(0x31e))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0x81F6U, (uint16_t)(0x31a))));
    data_reg = (uint16_t)(mem_rd16(0x81F6U, (uint16_t)(0x31c)));
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    status = (uint16_t)(0x0U);
L_002a:;
    if ((int16_t)(status) >= (int16_t)(0x10U)) { goto L_004b; }
    acc = (uint16_t)(slot_idx);
    slot_idx = (uint16_t)((slot_idx) + 1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    fp_acc = 0.0;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 2), (0.0));
    tmp_val = (uint16_t)((tmp_val) + (0xAU));
    status = (uint16_t)((status) + 1U);
    goto L_002a;
L_004b:;
    return acc;
}

/* ============================================================================
 * 81F6:0051 (phys 0x81FB1..0x81FD7, size=39B)
 * Measurement limits/thresholds (Class 13): set_state
 * ============================================================================ */
uint16_t meas_limit_set_state(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U;
    status = (uint16_t)(0x0U);
L_005c:;
    if ((int16_t)(status) >= (int16_t)(0x8U)) { goto L_0072; }
    acc = meas_limit_fpu_calc(status);
    status = (uint16_t)((status) + 1U);
    goto L_005c;
L_0072:;
    return acc;
}

/* ============================================================================
 * 81F6:0078 (phys 0x81FD8..0x8200B, size=52B)
 * Parameter DB Class 13 (meas_limit) GET handler
 * ============================================================================ */
uint16_t param_meas_limit_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0x81F6U, ext_seg = 0x81F6U;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a))) < (int16_t)(0x0U)) { goto L_00a8; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)));
    if ((int16_t)(acc) >= (int16_t)(0x8U)) { goto L_00a8; }
    acc = meas_limit_dispatch(acc, attr_id, obj_id, val_off, val_seg);
L_00a8:;
    return acc;
}

/* ============================================================================
 * 81F6:00AC (phys 0x8200C..0x8206D, size=98B)
 * Measurement limits/thresholds (Class 13): dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t meas_limit_dispatch(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off, uint16_t out_seg)
{
    uint16_t cur_val = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x81F6U, ext_seg = 0x81F6U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)out_off; (void)out_seg; (void)cur_val; (void)tmp_val; (void)fp_acc; (void)fp_tmp;
    acc = meas_limit_copy_buf(meas_id, chan_id, frame_bp - 0xa, 0x1130U);
    if ((acc) != (0x1U)) { goto L_0108; }
    acc = (uint16_t)(frame_bp - 0xa);
    data_reg = (uint16_t)(0x1130U);
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    acc = (uint16_t)(slot_idx);
    if ((uint16_t)(acc) > (uint16_t)(0x2U)) { goto L_0108; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_00ee;
    case 1U: goto L_00fb;
    case 2U: goto L_00fb;
    default: break;
    }
L_00ee:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_0108;
L_00fb:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 2)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 2)))));
L_0108:;
    return acc;
}

/* ============================================================================
 * 81F6:010E (phys 0x8206E..0x820A1, size=52B)
 * Parameter DB Class 13 (meas_limit) SET handler
 * ============================================================================ */
uint16_t param_meas_limit_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0x81F6U, ext_seg = 0x81F6U;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a))) < (int16_t)(0x0U)) { goto L_013e; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)));
    if ((int16_t)(acc) >= (int16_t)(0x8U)) { goto L_013e; }
    acc = meas_limit_dispatch_2(acc, attr_id, obj_id, val_off, val_seg);
L_013e:;
    return acc;
}

/* ============================================================================
 * 81F6:0142 (phys 0x820A2..0x82111, size=112B)
 * Measurement limits/thresholds (Class 13): dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t meas_limit_dispatch_2(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off, uint16_t out_seg)
{
    uint16_t cur_val = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x81F6U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)out_off; (void)out_seg; (void)cur_val; (void)tmp_val; (void)fp_tmp;
    acc = meas_limit_copy_buf(meas_id, chan_id, frame_bp - 0xa, 0x1130U);
    if ((acc) != (0x1U)) { goto L_01ac; }
    acc = (uint16_t)(frame_bp - 0xa);
    data_reg = (uint16_t)(0x1130U);
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    acc = (uint16_t)(slot_idx);
    if ((uint16_t)(acc) > (uint16_t)(0x2U)) { goto L_0199; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0184;
    case 1U: goto L_018c;
    case 2U: goto L_018c;
    default: break;
    }
L_0184:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    fp_acc = (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    goto L_0192;
L_018c:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
L_0192:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 2), (fp_acc));
L_0199:;
    acc = meas_limit_copy_buf_2(meas_id, chan_id, frame_bp - 0xa, 0x1130U);
L_01ac:;
    return acc;
}

/* ============================================================================
 * 81F6:01B2 (phys 0x82112..0x821B1, size=160B)
 * Measurement limits/thresholds (Class 13): copy_buf
 * ============================================================================ */
uint16_t meas_limit_copy_buf(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off)
{
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U;
    chan_id = (uint16_t)((chan_id) - (0x13DU));
    if ((int16_t)(meas_id) < (int16_t)(0x0U)) { goto L_0200; }
    if ((int16_t)(meas_id) >= (int16_t)(0x8U)) { goto L_0200; }
    if ((int16_t)(chan_id) < (int16_t)(0x0U)) { goto L_01fc; }
    if ((int16_t)(chan_id) >= (int16_t)(0x10U)) { goto L_01fc; }
    acc = (uint16_t)(chan_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x81F6U, (uint16_t)(0x324))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    acc = (uint16_t)(meas_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x81F6U, (uint16_t)(0x31e))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0x81F6U, (uint16_t)(0x31a))));
    data_reg = (uint16_t)(mem_rd16(0x81F6U, (uint16_t)(0x31c)));
    acc = (uint16_t)((acc) + (dst_reg));
    goto L_0239;
L_01fc:;
    acc = (uint16_t)((acc) - (acc));
    goto L_024c;
L_0200:;
    if ((int16_t)(meas_id) < (int16_t)(0x8U)) { goto L_01fc; }
    acc = acq_main_copy_buf(meas_id, frame_bp - 0xb6, 0x1130U, 0x1U);
    src_reg = (uint16_t)(chan_id);
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(mem_rd16(0x81F6U, (uint16_t)(src_reg + 0x326)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x81F6U, (uint16_t)(0x324))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    acc = (uint16_t)(frame_bp);
    data_reg = (uint16_t)(0x1130U);
    acc = (uint16_t)((acc) + (dst_reg));
    acc = (uint16_t)((acc) - (0x78U));
L_0239:;
    acc = rom_memcpy_ds(4U, slot_idx, out_off, acc, data_reg);
    acc = (uint16_t)(0x1U);
L_024c:;
    return acc;
}

/* ============================================================================
 * 81F6:0252 (phys 0x821B2..0x82278, size=199B)
 * Measurement limits/thresholds (Class 13): copy_buf
 * ============================================================================ */
uint16_t meas_limit_copy_buf_2(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off)
{
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U;
    chan_id = (uint16_t)((chan_id) - (0x13DU));
    if ((int16_t)(meas_id) < (int16_t)(0x0U)) { goto L_02b5; }
    if ((int16_t)(meas_id) >= (int16_t)(0x8U)) { goto L_02b5; }
    if ((int16_t)(chan_id) >= (int16_t)(0x0U)) { goto L_0275; }
    goto L_0313;
L_0275:;
    if ((int16_t)(chan_id) < (int16_t)(0x10U)) { goto L_027e; }
    goto L_0313;
L_027e:;
    acc = (uint16_t)(chan_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x81F6U, (uint16_t)(0x324))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    acc = (uint16_t)(meas_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x81F6U, (uint16_t)(0x31e))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0x81F6U, (uint16_t)(0x31a))));
    data_reg = (uint16_t)(mem_rd16(0x81F6U, (uint16_t)(0x31c)));
    acc = (uint16_t)((acc) + (dst_reg));
    acc = rom_memcpy_ds(5U, acc, data_reg, slot_idx, out_off, 0xAU);
L_02b0:;
    acc = (uint16_t)(0x1U);
    goto L_0313;
L_02b5:;
    if ((int16_t)(meas_id) < (int16_t)(0x8U)) { goto L_0311; }
    acc = acq_main_copy_buf(meas_id, frame_bp - 0xb6, 0x1130U, 0x1U);
    src_reg = (uint16_t)(chan_id);
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(mem_rd16(0x81F6U, (uint16_t)(src_reg + 0x326)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x81F6U, (uint16_t)(0x324))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    acc = (uint16_t)(frame_bp);
    data_reg = (uint16_t)(0x1130U);
    acc = (uint16_t)((acc) + (dst_reg));
    acc = (uint16_t)((acc) - (0x78U));
    acc = rom_memcpy_ds(5U, acc, data_reg, slot_idx, out_off, 0xAU);
    acc = acq_main_copy_buf_2(meas_id, frame_bp - 0xb6, 0x1130U);
    goto L_02b0;
L_0311:;
    acc = (uint16_t)((acc) - (acc));
L_0313:;
    return acc;
}

/* ============================================================================
 * 822B:0000 (phys 0x822B0..0x8231F, size=112B)
 * Measurement value & scaling (Class 12): fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t meas_val_fpu_calc(void)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x822BU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_acc; (void)fp_tmp;
    cur_val = (uint16_t)(0x151U);
    slot_idx = (uint16_t)(0x12CU);
L_0012:;
    acc = (uint16_t)(slot_idx);
    if ((int16_t)(acc) >= (int16_t)(cur_val)) { goto L_006a; }
    acc = meas_val_eval(slot_idx, frame_bp - 4, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(slot_idx);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(0x1U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(0x0U));
    fp_acc = 0.0;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0xa), (0.0));
    fp_acc = 0.0;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x12), (0.0));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1a), (uint16_t)(0xFFFFU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1c), (uint16_t)(0xFFFFU));
    fp_acc = 0.0;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x1e), (0.0));
    slot_idx = (uint16_t)((slot_idx) + 1U);
    goto L_0012;
L_006a:;
    return acc;
}

/* ============================================================================
 * 822B:0070 (phys 0x82320..0x823E3, size=196B)
 * Parameter DB Class 12 (meas_val) GET handler
 * ============================================================================ */
uint16_t param_meas_val_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x822BU, ext_seg = 0x822BU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)val_off; (void)val_seg; (void)fp_tmp;
    acc = meas_val_eval(attr_id, frame_bp - 4, 0x1130U);
    if ((acc) == (0x1U)) { goto L_0090; }
    goto L_012e;
L_0090:;
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0xAU)) { goto L_009b; }
    goto L_012e;
L_009b:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_00ba;
    case 1U: goto L_00c7;
    case 2U: goto L_00d3;
    case 3U: goto L_00df;
    case 4U: goto L_00eb;
    case 5U: goto L_00f7;
    case 6U: goto L_0100;
    case 7U: goto L_0109;
    case 8U: goto L_0115;
    case 9U: goto L_0121;
    case 10U: goto L_0100;
    default: break;
    }
L_00ba:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
L_00c3:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_012e;
L_00c7:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)));
    goto L_00c3;
L_00d3:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 4)));
    goto L_00c3;
L_00df:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 6)));
    goto L_00c3;
L_00eb:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 8)));
    goto L_00c3;
L_00f7:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xa)));
    goto L_0128;
L_0100:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x12)));
    goto L_0128;
L_0109:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x1a)));
    goto L_00c3;
L_0115:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x1c)));
    goto L_00c3;
L_0121:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x1e)));
L_0128:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg), (fp_acc));
L_012e:;
    return acc;
}

/* ============================================================================
 * 822B:0134 (phys 0x823E4..0x82554, size=369B)
 * Parameter DB Class 12 (meas_val) SET handler
 * ============================================================================ */
uint16_t param_meas_val_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t limit_val = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x822BU, ext_seg = 0x822BU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)val_off; (void)val_seg; (void)limit_val; (void)step_cnt; (void)tmp_val; (void)fp_tmp;
    acc = meas_val_eval(attr_id, frame_bp - 4, 0x1130U);
    if ((acc) == (0x1U)) { goto L_0154; }
    goto L_029f;
L_0154:;
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0xAU)) { goto L_015f; }
    goto L_029f;
L_015f:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_017e;
    case 1U: goto L_018c;
    case 2U: goto L_019b;
    case 3U: goto L_01aa;
    case 4U: goto L_01b9;
    case 5U: goto L_0200;
    case 6U: goto L_0292;
    case 7U: goto L_029f;
    case 8U: goto L_029f;
    case 9U: goto L_029f;
    case 10U: goto L_0292;
    default: break;
    }
L_017e:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_029f;
L_018c:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(acc));
    goto L_029f;
L_019b:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(acc));
    goto L_029f;
L_01aa:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(acc));
    goto L_029f;
L_01b9:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0x1U)) { goto L_01e3; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(0x1U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(0x9U));
    acc = meas_val_coord(attr_id);
L_01dd:;
    goto L_029f;
L_01e3:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    if ((acc) == (0x1U)) { goto L_01f1; }
    goto L_029f;
L_01f1:;
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(0x0U));
    acc = meas_val_coord_2(attr_id);
    goto L_01dd;
L_0200:;
    step_cnt = (uint16_t)(0x1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0xa), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    acc = meas_val_dispatch(attr_id, dst_reg, status);
    if ((int16_t)(attr_id) < (int16_t)(0x13DU)) { goto L_0264; }
    if ((int16_t)(attr_id) > (int16_t)(0x14CU)) { goto L_0264; }
    acc = meas_limit_copy_buf(mem_rd16(0x1EE5U, 0x0018U), attr_id, frame_bp - 0xe, 0x1130U);
    acc = (uint16_t)(frame_bp - 0xe);
    data_reg = (uint16_t)(0x1130U);
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(data_reg);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x12)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x12) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x1e)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x1e))) - mem_fpu_rd64_bits(mem_rd64(ext_seg, (uint16_t)(src_reg + 2))));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x12), (fp_acc));
L_0264:;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)));
    if ((acc) != (0x1U)) { goto L_029f; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10)));
    if ((acc) != (0x1U)) { goto L_029f; }
    acc = param_acq_ext_set(attr_id, 0x4U, frame_bp - 0x14, 0x1130U);
    goto L_029f;
L_0292:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x12), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
L_029f:;
    return acc;
}

/* ============================================================================
 * 822B:02A5 (phys 0x82555..0x8258F, size=59B)
 * Measurement value & scaling (Class 12): eval
 * ============================================================================ */
uint16_t meas_val_eval(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx)
{
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x822BU;
    (void)chan_id; (void)slot_idx;
    meas_id = (uint16_t)((meas_id) - (0x12CU));
    if ((int16_t)(meas_id) < (int16_t)(0x0U)) { goto L_02da; }
    if ((int16_t)(meas_id) >= (int16_t)(0x25U)) { goto L_02da; }
    acc = (uint16_t)(meas_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x822BU, (uint16_t)(0x63e))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0x822BU, (uint16_t)(0x63a))));
    data_reg = (uint16_t)(mem_rd16(0x822BU, (uint16_t)(0x63c)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
    acc = (uint16_t)(0x1U);
    goto L_02dc;
L_02da:;
    acc = (uint16_t)((acc) - (acc));
L_02dc:;
    return acc;
}

/* ============================================================================
 * 822B:02E0 (phys 0x82590..0x82614, size=133B)
 * Measurement value & scaling (Class 12): process
 * ============================================================================ */
uint16_t meas_val_process(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off, uint16_t out_seg)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x822BU, ext_seg = 0x822BU;
    (void)chan_id; (void)slot_idx; (void)out_off; (void)out_seg;
    limit_val = (uint16_t)(0x151U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    cur_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(0x0U);
    if ((meas_id) != (0x4U)) { goto L_0357; }
L_0300:;
    if ((tmp_val) != (0x0U)) { goto L_0336; }
    acc = (uint16_t)(cur_val);
    if ((int16_t)(acc) >= (int16_t)(limit_val)) { goto L_0336; }
    acc = meas_val_eval(cur_val, frame_bp - 4, 0x1130U);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    if ((acc) != (mem_rd16(ext_seg, (uint16_t)(src_reg)))) { goto L_0331; }
    tmp_val = (uint16_t)(0x1U);
L_0331:;
    cur_val = (uint16_t)((cur_val) + 1U);
    goto L_0300;
L_0336:;
    if ((tmp_val) != (0x0U)) { goto L_034a; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x12CU));
    cur_val = (uint16_t)(0xFFFFU);
    goto L_035c;
L_034a:;
    cur_val = (uint16_t)((cur_val) - 1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    acc = (uint16_t)(cur_val);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_035c;
L_0357:;
    cur_val = (uint16_t)(0xFFFEU);
L_035c:;
    acc = (uint16_t)(cur_val);
    return acc;
}

/* ============================================================================
 * 822B:0365 (phys 0x82615..0x82690, size=124B)
 * Measurement value & scaling (Class 12): coord
 * ============================================================================ */
uint16_t meas_val_coord(uint16_t meas_id)
{
    uint16_t limit_val = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x822BU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)status; (void)tmp_val;
    acc = meas_val_eval(meas_id, frame_bp - 6, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    acc = (uint16_t)((acc) + 1U);
    status = (uint16_t)(acc);
    acc = param_meas_val_set(meas_id, 0x1U, frame_bp - 2, 0x1130U);
    acc = meas_type_eval(meas_id, frame_bp - 0xa, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10)));
    acc = (uint16_t)((acc) | (mem_rd16(data_seg, (uint16_t)(dst_reg + 0x12))));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_03db; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x12)));
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(data_reg);
L_03c2:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) == (0xFFFFU)) { goto L_03db; }
    acc = meas_val_coord(acc);
    limit_val = (uint16_t)((limit_val) + (0x2U));
    goto L_03c2;
L_03db:;
    return acc;
}

/* ============================================================================
 * 822B:03E1 (phys 0x82691..0x8270C, size=124B)
 * Measurement value & scaling (Class 12): coord
 * ============================================================================ */
uint16_t meas_val_coord_2(uint16_t meas_id)
{
    uint16_t limit_val = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x822BU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)status; (void)tmp_val;
    acc = meas_val_eval(meas_id, frame_bp - 6, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    acc = (uint16_t)((acc) - 1U);
    status = (uint16_t)(acc);
    acc = param_meas_val_set(meas_id, 0x1U, frame_bp - 2, 0x1130U);
    acc = meas_type_eval(meas_id, frame_bp - 0xa, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10)));
    acc = (uint16_t)((acc) | (mem_rd16(data_seg, (uint16_t)(dst_reg + 0x12))));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0457; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x12)));
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(data_reg);
L_043e:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) == (0xFFFFU)) { goto L_0457; }
    acc = meas_val_coord_2(acc);
    limit_val = (uint16_t)((limit_val) + (0x2U));
    goto L_043e;
L_0457:;
    return acc;
}

/* ============================================================================
 * 822B:045D (phys 0x8270D..0x82828, size=284B)
 * Measurement value & scaling (Class 12): dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t meas_val_dispatch(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx)
{
    uint16_t acc = 0U, base_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x822BU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)chan_id; (void)slot_idx; (void)fp_tmp;
    acc = (uint16_t)(meas_id);
    acc = (uint16_t)((acc) - (0x12CU));
    if ((uint16_t)(acc) <= (uint16_t)(0x23U)) { goto L_0471; }
    goto L_0568;
L_0471:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_04c2;
    case 1U: goto L_04c2;
    case 2U: goto L_0568;
    case 3U: goto L_0500;
    case 4U: goto L_0500;
    case 5U: goto L_0500;
    case 6U: goto L_0500;
    case 7U: goto L_0500;
    case 8U: goto L_0568;
    case 9U: goto L_0500;
    case 10U: goto L_0568;
    case 11U: goto L_0568;
    case 12U: goto L_051a;
    case 13U: goto L_051a;
    case 14U: goto L_04e3;
    case 15U: goto L_04e3;
    case 16U: goto L_051a;
    case 17U: goto L_04c2;
    case 18U: goto L_0568;
    case 19U: goto L_0500;
    case 20U: goto L_0500;
    case 21U: goto L_0537;
    case 22U: goto L_0500;
    case 23U: goto L_0500;
    case 24U: goto L_0500;
    case 25U: goto L_04c2;
    case 26U: goto L_04c2;
    case 27U: goto L_04c2;
    case 28U: goto L_04c2;
    case 29U: goto L_0568;
    case 30U: goto L_0568;
    case 31U: goto L_0568;
    case 32U: goto L_04c2;
    case 33U: goto L_0568;
    case 34U: goto L_0551;
    case 35U: goto L_0551;
    default: break;
    }
L_04c2:;
L_04c9:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xa)));
    acc = rom_fpu_check_exception(0U);
    acc = cal_scale_fpu_calc_4(0U, 0U, 0U, 0U);
L_04da:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    goto L_056f;
L_04e3:;
    acc = param_meas_desc_get(mem_rd16(0x1EE5U, 0x0018U), 0x16U, frame_bp - 2, 0x1130U);
    goto L_04c9;
L_0500:;
L_0507:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xa)));
    acc = rom_fpu_check_exception(0U);
    acc = cal_scale_fpu_scale_10(0U, 0U, 0U, 0U, 0U);
    goto L_04da;
L_051a:;
    acc = param_meas_desc_get(mem_rd16(0x1EE5U, 0x0018U), 0x16U, frame_bp - 2, 0x1130U);
    goto L_0507;
L_0537:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xa)));
    acc = rom_fpu_check_exception(1U, mem_rd16(0x1EE5U, 0x0018U));
    acc = cal_scale_get_state(0U, 0U, 0U, 0U, 0U);
    goto L_04da;
L_0551:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xa)));
    acc = rom_fpu_check_exception(1U, meas_id);
    acc = meas_val_dispatch_2(0U, 0U, 0U, 0U, 0U);
    goto L_04da;
L_0568:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xa)));
L_056f:;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x1e), (fp_acc));
    return acc;
}

/* ============================================================================
 * 822B:0579 (phys 0x82829..0x828E0, size=184B)
 * Measurement value & scaling (Class 12): dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t meas_val_dispatch_2(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off, uint16_t out_seg)
{
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)chan_id; (void)slot_idx; (void)out_off; (void)fp_tmp;
    acc = param_meas_desc_get(mem_rd16(0x1EE5U, 0x0018U), 0x14U, frame_bp - 2, 0x1130U);
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) - (0x13DU));
    if ((uint16_t)(acc) <= (uint16_t)(0xFU)) { goto L_05a7; }
    goto L_0627;
L_05a7:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_05d0;
    case 1U: goto L_061f;
    case 2U: goto L_05ea;
    case 3U: goto L_05ea;
    case 4U: goto L_0608;
    case 5U: goto L_05ea;
    case 6U: goto L_05ea;
    case 7U: goto L_05ea;
    case 8U: goto L_05d0;
    case 9U: goto L_05d0;
    case 10U: goto L_05d0;
    case 11U: goto L_05d0;
    case 12U: goto L_061f;
    case 13U: goto L_061f;
    case 14U: goto L_061f;
    case 15U: goto L_05d0;
    default: break;
    }
L_05d0:;
    fp_acc = (double)(int16_t)(meas_id);
    acc = rom_fpu_check_exception(1U, mem_rd16(0x1EE5U, 0x0018U));
    acc = cal_scale_fpu_calc_4(0U, 0U, 0U, 0U);
L_05e5:;
    goto L_0623;
L_05ea:;
    if ((out_seg) != (0x14EU)) { goto L_0608; }
    fp_acc = (double)(int16_t)(meas_id);
    acc = rom_fpu_check_exception(1U, mem_rd16(0x1EE5U, 0x0018U));
    acc = cal_scale_fpu_scale_10(0U, 0U, 0U, 0U, 0U);
    goto L_05e5;
L_0608:;
    fp_acc = (double)(int16_t)(meas_id);
    acc = rom_fpu_check_exception(1U, mem_rd16(0x1EE5U, 0x0018U));
    acc = cal_scale_get_state(0U, 0U, 0U, 0U, 0U);
    goto L_05e5;
L_061f:;
    fp_acc = (double)(int16_t)(meas_id);
L_0623:;
    fp_val = (fp_acc);
L_0627:;
    fp_acc = fp_val;
    return acc;
}

/* ============================================================================
 * 828F:0000 (phys 0x828F0..0x829D7, size=232B)
 * Measurement descriptor engine (Class 15): fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t meas_desc_fpu_calc(void)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x828FU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)slot_idx; (void)status; (void)fp_acc; (void)fp_tmp; (void)dst_reg; (void)data_seg;
    acc = meas_desc_fpu_calc_2(0U, frame_bp - 0x66, 0x1130U);
    cur_val = (uint16_t)(0x0U);
L_001d:;
    if ((int16_t)(cur_val) >= (int16_t)(0x8U)) { goto L_0044; }
    acc = (uint16_t)(cur_val);
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(cur_val);
    status = (uint16_t)(acc);
    acc = meas_desc_copy_buf(cur_val, frame_bp - 0x66, 0x1130U);
    cur_val = (uint16_t)((cur_val) + 1U);
    goto L_001d;
L_0044:;
    slot_idx = (uint16_t)(0x3E7U);
    status = (uint16_t)(0x3E7U);
    acc = meas_desc_copy_buf(0x3E7U, frame_bp - 0x66, 0x1130U);
    fp_acc = 0.0;
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1EC2U;
    mem_fpu_wr32(0x1EC2U, 0x0000U, (0.0));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x112a)));
    dst_reg = (uint16_t)(0x0004U);
    data_seg = 0x1EC2U;
    mem_fpu_wr32(0x1EC2U, 0x0004U, (mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x112a)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x1136)));
    dst_reg = (uint16_t)(0x0008U);
    data_seg = 0x1EC2U;
    mem_fpu_wr32(0x1EC2U, 0x0008U, (mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x1136)))));
    fp_acc = 0.0;
    dst_reg = (uint16_t)(0x000CU);
    data_seg = 0x1EC2U;
    mem_fpu_wr32(0x1EC2U, 0x000CU, (0.0));
    fp_acc = 0.0;
    dst_reg = (uint16_t)(0x0010U);
    data_seg = 0x1EC2U;
    mem_fpu_wr32(0x1EC2U, 0x0010U, (0.0));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x114a)));
    dst_reg = (uint16_t)(0x0014U);
    data_seg = 0x1EC2U;
    mem_fpu_wr32(0x1EC2U, 0x0014U, (mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x114a)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x1156)));
    dst_reg = (uint16_t)(0x0018U);
    data_seg = 0x1EC2U;
    mem_fpu_wr32(0x1EC2U, 0x0018U, (mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x1156)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x1162)));
    dst_reg = (uint16_t)(0x001CU);
    data_seg = 0x1EC2U;
    mem_fpu_wr32(0x1EC2U, 0x001CU, (mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x1162)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x114a)));
    dst_reg = (uint16_t)(0x0020U);
    data_seg = 0x1EC2U;
    mem_fpu_wr32(0x1EC2U, 0x0020U, (mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x114a)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x114a)));
    dst_reg = (uint16_t)(0x0024U);
    data_seg = 0x1EC2U;
    mem_fpu_wr32(0x1EC2U, 0x0024U, (mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x114a)))));
    return acc;
}

/* ============================================================================
 * 828F:00E8 (phys 0x829D8..0x82ADD, size=262B)
 * Measurement descriptor engine (Class 15): fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t meas_desc_fpu_calc_2(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x828FU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)chan_id; (void)slot_idx; (void)fp_acc; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = (uint16_t)(meas_id);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(0x1U));
    fp_acc = 0.0;
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 6), (0.0));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x1172)));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0xa), (mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x1172)))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xe), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(0x1FFU));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x117a)));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x12), (mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x117a)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x1182)));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x16), (mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x1182)))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1a), (uint16_t)(0x0U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x1156)));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x1c), (mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x1156)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x114a)));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x20), (mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x114a)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x1162)));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x24), (mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x1162)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x114a)));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x28), (mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x114a)))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x2c), (uint16_t)(0x0U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x1156)));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x2e), (mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x1156)))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x32), (uint16_t)(0x1U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x34), (uint16_t)(0x1U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x36), (uint16_t)(0x3U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x38), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x3a), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x3c), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x3e), (uint16_t)(0xFFFFU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x40), (uint16_t)(0x0U));
    acc = (uint16_t)(meas_id);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x42), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x44), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x46), (uint16_t)(0x1U));
    fp_acc = 0.0;
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x48), (0.0));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x1172)));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x4c), (mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x1172)))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x50), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x52), (uint16_t)(0x1FFU));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x117a)));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x54), (mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x117a)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x1182)));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x58), (mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x1182)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x114a)));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x5c), (mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x114a)))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x60), (uint16_t)(0x1U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x62), (uint16_t)(0x3U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x64), (uint16_t)(0x0U));
    return acc;
}

/* ============================================================================
 * 828F:01EE (phys 0x82ADE..0x82E4F, size=882B)
 * Parameter DB Class 15 (meas_desc) GET handler
 * ============================================================================ */
uint16_t param_meas_desc_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x828FU, ext_seg = 0x828FU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)val_off; (void)val_seg; (void)cur_val; (void)slot_idx; (void)fp_tmp;
    acc = meas_desc_get_record(attr_id, frame_bp - 0x66, 0x1130U);
    if ((acc) == (0x1U)) { goto L_020e; }
    goto L_055a;
L_020e:;
    acc = (uint16_t)(frame_bp - 0x66);
    data_reg = (uint16_t)(0x1130U);
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(data_reg);
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x2FU)) { goto L_0224; }
    goto L_055a;
L_0224:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_028d;
    case 1U: goto L_02b3;
    case 2U: goto L_02bd;
    case 3U: goto L_02c7;
    case 4U: goto L_02d3;
    case 5U: goto L_02df;
    case 6U: goto L_02e9;
    case 7U: goto L_02f3;
    case 8U: goto L_02ff;
    case 9U: goto L_0309;
    case 10U: goto L_0313;
    case 11U: goto L_031d;
    case 12U: goto L_0327;
    case 13U: goto L_0334;
    case 14U: goto L_033e;
    case 15U: goto L_034b;
    case 16U: goto L_0365;
    case 17U: goto L_0372;
    case 18U: goto L_037f;
    case 19U: goto L_038c;
    case 20U: goto L_0399;
    case 21U: goto L_0358;
    case 22U: goto L_03a6;
    case 23U: goto L_03c0;
    case 24U: goto L_03cd;
    case 25U: goto L_03d7;
    case 26U: goto L_03e1;
    case 27U: goto L_03ee;
    case 28U: goto L_03fb;
    case 29U: goto L_0405;
    case 30U: goto L_040f;
    case 31U: goto L_0419;
    case 32U: goto L_0426;
    case 33U: goto L_0433;
    case 34U: goto L_029b;
    case 35U: goto L_02a7;
    case 36U: goto L_03b3;
    case 37U: goto L_0440;
    case 38U: goto L_0457;
    case 39U: goto L_047b;
    case 40U: goto L_049c;
    case 41U: goto L_04bd;
    case 42U: goto L_04df;
    case 43U: goto L_0463;
    case 44U: goto L_046f;
    case 45U: goto L_0501;
    case 46U: goto L_0523;
    case 47U: goto L_0536;
    default: break;
    }
L_028d:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
L_0296:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_055a;
L_029b:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)));
    goto L_0296;
L_02a7:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 4)));
    goto L_0296;
L_02b3:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 6)));
    goto L_0554;
L_02bd:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xa)));
    goto L_0554;
L_02c7:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xe)));
    goto L_0296;
L_02d3:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x10)));
    goto L_0296;
L_02df:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x12)));
    goto L_0554;
L_02e9:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x16)));
    goto L_0554;
L_02f3:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x1a)));
    goto L_0296;
L_02ff:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x1c)));
    goto L_0554;
L_0309:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x20)));
    goto L_0554;
L_0313:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x24)));
    goto L_0554;
L_031d:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x28)));
    goto L_0554;
L_0327:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x2c)));
    goto L_0296;
L_0334:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x2e)));
    goto L_0554;
L_033e:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x32)));
    goto L_0296;
L_034b:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x34)));
    goto L_0296;
L_0358:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x40)));
    goto L_0296;
L_0365:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x36)));
    goto L_0296;
L_0372:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x38)));
    goto L_0296;
L_037f:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x3a)));
    goto L_0296;
L_038c:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x3c)));
    goto L_0296;
L_0399:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x3e)));
    goto L_0296;
L_03a6:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x42)));
    goto L_0296;
L_03b3:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x44)));
    goto L_0296;
L_03c0:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x46)));
    goto L_0296;
L_03cd:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x48)));
    goto L_0554;
L_03d7:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x4c)));
    goto L_0554;
L_03e1:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x50)));
    goto L_0296;
L_03ee:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x52)));
    goto L_0296;
L_03fb:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x54)));
    goto L_0554;
L_0405:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x58)));
    goto L_0554;
L_040f:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x5c)));
    goto L_0554;
L_0419:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x60)));
    goto L_0296;
L_0426:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x62)));
    goto L_0296;
L_0433:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x64)));
    goto L_0296;
L_0440:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x12)));
L_044a:;
    acc = rom_fpu_check_exception(0U);
    acc = cal_scale_fpu_scale_10(0U, 0U, 0U, 0U, 0U);
    goto L_0551;
L_0457:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x16)));
    goto L_044a;
L_0463:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x54)));
    goto L_044a;
L_046f:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x58)));
    goto L_044a;
L_047b:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x40)));
    if ((acc) == (0x1U)) { goto L_0489; }
    goto L_02ff;
L_0489:;
    if ((attr_id) != (0x3E7U)) { goto L_0493; }
    goto L_02ff;
L_0493:;
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x1c)));
    goto L_044a;
L_049c:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x40)));
    if ((acc) == (0x1U)) { goto L_04aa; }
    goto L_0309;
L_04aa:;
    if ((attr_id) != (0x3E7U)) { goto L_04b4; }
    goto L_0309;
L_04b4:;
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x20)));
    goto L_044a;
L_04bd:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x40)));
    if ((acc) == (0x1U)) { goto L_04cb; }
    goto L_0313;
L_04cb:;
    if ((attr_id) != (0x3E7U)) { goto L_04d5; }
    goto L_0313;
L_04d5:;
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x24)));
    goto L_044a;
L_04df:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x40)));
    if ((acc) == (0x1U)) { goto L_04ed; }
    goto L_031d;
L_04ed:;
    if ((attr_id) != (0x3E7U)) { goto L_04f7; }
    goto L_031d;
L_04f7:;
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x28)));
    goto L_044a;
L_0501:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x40)));
    if ((acc) == (0x1U)) { goto L_050f; }
    goto L_040f;
L_050f:;
    if ((attr_id) != (0x3E7U)) { goto L_0519; }
    goto L_040f;
L_0519:;
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x5c)));
    goto L_044a;
L_0523:;
    if ((attr_id) == (0x3E7U)) { goto L_055a; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x48)));
    goto L_0547;
L_0536:;
    if ((attr_id) == (0x3E7U)) { goto L_055a; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x4c)));
L_0547:;
    acc = rom_fpu_check_exception(0U);
    acc = cal_scale_fpu_calc_4(0U, 0U, 0U, 0U);
L_0551:;
L_0554:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg), (fp_acc));
L_055a:;
    return acc;
}

/* ============================================================================
 * 828F:0560 (phys 0x82E50..0x832C9, size=1146B)
 * Parameter DB Class 15 (meas_desc) SET handler
 * ============================================================================ */
uint16_t param_meas_desc_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x828FU, ext_seg = 0x828FU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)limit_val; (void)tmp_val; (void)fp_acc; (void)fp_tmp;
    acc = meas_desc_get_record(attr_id, frame_bp - 0x66, 0x1130U);
    if ((acc) == (0x1U)) { goto L_0580; }
    goto L_09d4;
L_0580:;
    acc = (uint16_t)(frame_bp - 0x66);
    data_reg = (uint16_t)(0x1130U);
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(data_reg);
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x24U)) { goto L_0596; }
    goto L_09c3;
L_0596:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_09c3;
    case 1U: goto L_0607;
    case 2U: goto L_062e;
    case 3U: goto L_0651;
    case 4U: goto L_0660;
    case 5U: goto L_066f;
    case 6U: goto L_06a0;
    case 7U: goto L_06d1;
    case 8U: goto L_06e0;
    case 9U: goto L_06f0;
    case 10U: goto L_0700;
    case 11U: goto L_0710;
    case 12U: goto L_0720;
    case 13U: goto L_072f;
    case 14U: goto L_073f;
    case 15U: goto L_074e;
    case 16U: goto L_076a;
    case 17U: goto L_0786;
    case 18U: goto L_0795;
    case 19U: goto L_07a4;
    case 20U: goto L_07b3;
    case 21U: goto L_07d0;
    case 22U: goto L_07df;
    case 23U: goto L_08ae;
    case 24U: goto L_08bd;
    case 25U: goto L_08da;
    case 26U: goto L_08f7;
    case 27U: goto L_0906;
    case 28U: goto L_0915;
    case 29U: goto L_0945;
    case 30U: goto L_0972;
    case 31U: goto L_0981;
    case 32U: goto L_099c;
    case 33U: goto L_09b7;
    case 34U: goto L_05e9;
    case 35U: goto L_05f8;
    case 36U: goto L_089f;
    default: break;
    }
L_05e9:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(acc));
    goto L_09c3;
L_05f8:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(acc));
    goto L_09c3;
L_0607:;
    if ((int16_t)(attr_id) < (int16_t)(0x8U)) { goto L_0617; }
    if ((attr_id) == (0x3E7U)) { goto L_0617; }
    goto L_09c3;
L_0617:;
    acc = meas_desc_fpu_scale(cur_val, slot_idx, val_off, val_seg);
L_0628:;
    goto L_09c3;
L_062e:;
    if ((int16_t)(attr_id) < (int16_t)(0x8U)) { goto L_063e; }
    if ((attr_id) == (0x3E7U)) { goto L_063e; }
    goto L_09c3;
L_063e:;
    acc = meas_desc_fpu_scale_2(cur_val, slot_idx, val_off, val_seg);
    goto L_0628;
L_0651:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xe), (uint16_t)(acc));
    goto L_09c3;
L_0660:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(acc));
    goto L_09c3;
L_066f:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x12), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x12)));
    cmp_lhs = ((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x12)))) < (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x16))))) ? 0U : (((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x12)))) > (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x16))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) < (uint16_t)(cmp_rhs)) { goto L_0692; }
    goto L_09c3;
L_0692:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x12)));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x16), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x12)))));
    goto L_09c3;
L_06a0:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x16), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x16)));
    cmp_lhs = ((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x16)))) < (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x12))))) ? 0U : (((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x16)))) > (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x12))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) > (uint16_t)(cmp_rhs)) { goto L_06c3; }
    goto L_09c3;
L_06c3:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x16)));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x12), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x16)))));
    goto L_09c3;
L_06d1:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1a), (uint16_t)(acc));
    goto L_09c3;
L_06e0:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x1c), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    goto L_09c3;
L_06f0:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x20), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    goto L_09c3;
L_0700:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x24), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    goto L_09c3;
L_0710:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x28), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    goto L_09c3;
L_0720:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x2c), (uint16_t)(acc));
    goto L_09c3;
L_072f:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x2e), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    goto L_09c3;
L_073f:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x32), (uint16_t)(acc));
    goto L_09c3;
L_074e:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x34), (uint16_t)(acc));
    goto L_09c3;
L_076a:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x36), (uint16_t)(acc));
    goto L_09c3;
L_0786:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x38), (uint16_t)(acc));
    goto L_09c3;
L_0795:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x3a), (uint16_t)(acc));
    goto L_09c3;
L_07a4:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x3c), (uint16_t)(acc));
    goto L_09c3;
L_07b3:;
    if ((int16_t)(attr_id) < (int16_t)(0x8U)) { goto L_07bc; }
    goto L_09c3;
L_07bc:;
    acc = meas_desc_process(cur_val, slot_idx, val_off, val_seg);
    goto L_0628;
L_07d0:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x40), (uint16_t)(acc));
    goto L_09c3;
L_07df:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x42)));
    if ((acc) == (0xFFFFU)) { goto L_0845; }
    if ((acc) == (attr_id)) { goto L_0845; }
    if ((int16_t)(acc) >= (int16_t)(0x8U)) { goto L_0845; }
    tmp_val = (uint16_t)(0x8U);
    limit_val = (uint16_t)(0x0U);
    step_cnt = (uint16_t)(0x0U);
    acc = param_channel_cfg_set(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x42)), 0x31U, frame_bp - 0x6c, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    acc = param_channel_cfg_set(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x42)), 0x30U, frame_bp - 0x6e, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    acc = param_channel_cfg_set(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x42)), 0x2EU, frame_bp - 0x70, 0x1130U);
L_0845:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3e)));
    if ((acc) != (0x14CU)) { goto L_0864; }
    step_cnt = (uint16_t)(0x0U);
    acc = acq_ext_process_2(0x14CU, step_cnt);
L_0864:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x42), (uint16_t)(acc));
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1EECU;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(0x1EECU, 0x0000U, (uint16_t)(acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3e)));
    if ((acc) == (0x14CU)) { goto L_0888; }
    goto L_09c3;
L_0888:;
    step_cnt = (uint16_t)(0x1U);
    acc = acq_ext_process_2(0x14CU, step_cnt);
    goto L_09c3;
L_089f:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x44), (uint16_t)(acc));
    goto L_09c3;
L_08ae:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x46), (uint16_t)(acc));
    goto L_09c3;
L_08bd:;
    if ((int16_t)(attr_id) < (int16_t)(0x8U)) { goto L_08c6; }
    goto L_09c3;
L_08c6:;
    acc = meas_desc_fpu_scale_3(cur_val, slot_idx, val_off, val_seg);
    goto L_0628;
L_08da:;
    if ((int16_t)(attr_id) < (int16_t)(0x8U)) { goto L_08e3; }
    goto L_09c3;
L_08e3:;
    acc = meas_desc_fpu_scale_4(cur_val, slot_idx, val_off, val_seg);
    goto L_0628;
L_08f7:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x50), (uint16_t)(acc));
    goto L_09c3;
L_0906:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x52), (uint16_t)(acc));
    goto L_09c3;
L_0915:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x54), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x54)));
    cmp_lhs = ((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x54)))) < (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x58))))) ? 0U : (((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x54)))) > (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x58))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) < (uint16_t)(cmp_rhs)) { goto L_0938; }
    goto L_09c3;
L_0938:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x54)));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x58), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x54)))));
    goto L_09c3;
L_0945:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x58), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x58)));
    cmp_lhs = ((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x58)))) < (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x54))))) ? 0U : (((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x58)))) > (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x54))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_09c3; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x58)));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x54), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x58)))));
    goto L_09c3;
L_0972:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x5c), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    goto L_09c3;
L_0981:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x60), (uint16_t)(acc));
    goto L_09c3;
L_099c:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x62), (uint16_t)(acc));
    goto L_09c3;
L_09b7:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x64), (uint16_t)(acc));
L_09c3:;
    acc = meas_desc_copy_buf(attr_id, cur_val, slot_idx);
L_09d4:;
    return acc;
}

/* ============================================================================
 * 828F:09DA (phys 0x832CA..0x8348B, size=450B)
 * Retrieve measurement descriptor record by measurement ID
 * ============================================================================ */
uint16_t meas_desc_get_record(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx)
{
    uint16_t attr_val = 0U;
    uint16_t cfg_word = 0U;
    uint16_t chan_idx = 0U;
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
    uint16_t src_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tag_val = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x828FU, ext_seg = 0x828FU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_acc; (void)fp_tmp; (void)data_reg;
    tag_val = (uint16_t)(0x1U);
    hdr_word = (uint16_t)(0x1U);
    if ((int16_t)(meas_id) < (int16_t)(0x0U)) { goto L_0a24; }
    if ((int16_t)(meas_id) >= (int16_t)(0x8U)) { goto L_0a24; }
    acc = (uint16_t)(meas_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x828FU, (uint16_t)(0x1192))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0x828FU, (uint16_t)(0x118e))));
L_0a12:;
    acc = rom_memcpy_ds(3U, chan_id, slot_idx, acc);
    goto L_0b92;
L_0a24:;
    if ((meas_id) != (0x3E7U)) { goto L_0a3e; }
    acc = (uint16_t)(mem_rd16(0x828FU, (uint16_t)(0x118e)));
    acc = (uint16_t)((acc) + (0x330U));
    goto L_0a12;
L_0a3e:;
    if ((int16_t)(meas_id) >= (int16_t)(0x8U)) { goto L_0a47; }
    goto L_0b8c;
L_0a47:;
    acc = acq_main_copy_buf(meas_id, frame_bp - 0xb6, 0x1130U, 0x1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = (uint16_t)(meas_id);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    if ((hdr_word) == (0x0U)) { goto L_0a73; }
    acc = (uint16_t)(meas_id);
    acc = (uint16_t)((acc) + (0x4U));
    goto L_0a76;
L_0a73:;
    acc = (uint16_t)(meas_id);
L_0a76:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(0x270FU));
    fp_acc = 0.0;
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 6), (0.0));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x1172)));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0xa), (mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x1172)))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xe), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(0x1FFU));
    fp_acc = (double)(int16_t)(range_lo);
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x12), ((double)(int16_t)(range_lo)));
    fp_acc = (double)(int16_t)(mode_val);
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x16), ((double)(int16_t)(mode_val)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(range_hi) & 0xFFU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1a), (uint16_t)(acc));
    fp_acc = (double)(int16_t)(src_idx);
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x1c), ((double)(int16_t)(src_idx)));
    fp_acc = (double)(int16_t)(dst_idx);
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x20), ((double)(int16_t)(dst_idx)));
    fp_acc = (double)(int16_t)(mask_bits);
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x24), ((double)(int16_t)(mask_bits)));
    fp_acc = (double)(int16_t)(chan_idx);
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x28), ((double)(int16_t)(chan_idx)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(err_code) & 0xFFU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x2c), (uint16_t)(acc));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(cfg_word) & 0xFFU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x34), (uint16_t)(acc));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x1156)));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x2e), (mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x1156)))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x32), (uint16_t)(0x0U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(entry_id) & 0xFFU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x36), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x38), (uint16_t)(0x1U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(row_idx) & 0xFFU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x3a), (uint16_t)(acc));
    acc = (uint16_t)(status);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x3c), (uint16_t)(acc));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(limit_val) & 0xFFU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x40), (uint16_t)(acc));
    acc = (uint16_t)(cur_val);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x42), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x46), (uint16_t)(0x270FU));
    fp_acc = 0.0;
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x48), (0.0));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x1172)));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x4c), (mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x1172)))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x50), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x52), (uint16_t)(0x1FFU));
    fp_acc = (double)(int16_t)(rec_seg);
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x54), ((double)(int16_t)(rec_seg)));
    fp_acc = (double)(int16_t)(rec_off);
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x58), ((double)(int16_t)(rec_off)));
    fp_acc = (double)(int16_t)(flags);
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x5c), ((double)(int16_t)(flags)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(attr_val) & 0xFFU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x60), (uint16_t)(acc));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(step_cnt) & 0xFFU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x62), (uint16_t)(acc));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(tmp_val) & 0xFFU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x64), (uint16_t)(acc));
    if ((int16_t)(cur_val) >= (int16_t)(0x8U)) { goto L_0b75; }
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x42)));
L_0b70:;
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x44), (uint16_t)(acc));
    goto L_0b92;
L_0b75:;
    if ((hdr_word) == (0x0U)) { goto L_0b84; }
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((acc) + (0x4U));
    goto L_0b87;
L_0b84:;
    acc = (uint16_t)(cur_val);
L_0b87:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    goto L_0b70;
L_0b8c:;
    tag_val = (uint16_t)(0x0U);
L_0b92:;
    acc = (uint16_t)(tag_val);
    return acc;
}

/* ============================================================================
 * 828F:0B9C (phys 0x8348C..0x835E0, size=341B)
 * Measurement descriptor engine (Class 15): copy_buf (80287 FPU)
 * ============================================================================ */
uint16_t meas_desc_copy_buf(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx)
{
    uint16_t attr_val = 0U;
    uint16_t cfg_word = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t dst_idx = 0U;
    uint16_t entry_id = 0U;
    uint16_t err_code = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t mask_bits = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t row_idx = 0U;
    uint16_t src_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, cnt_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x828FU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)chan_id; (void)slot_idx; (void)attr_val; (void)cfg_word; (void)chan_idx; (void)cur_val; (void)dst_idx; (void)entry_id; (void)err_code; (void)flags; (void)limit_val; (void)mask_bits; (void)mode_val; (void)range_hi; (void)range_lo; (void)rec_off; (void)rec_seg; (void)row_idx; (void)src_idx; (void)status; (void)step_cnt; (void)tmp_val; (void)fp_acc; (void)fp_tmp; (void)data_reg;
    if ((int16_t)(meas_id) < (int16_t)(0x0U)) { goto L_0bdd; }
    if ((int16_t)(meas_id) >= (int16_t)(0x8U)) { goto L_0bdd; }
    acc = (uint16_t)(meas_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x828FU, (uint16_t)(0x1192))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0x828FU, (uint16_t)(0x118e))));
L_0bce:;
    acc = rom_memcpy_ds(1U, acc);
L_0bd7:;
    acc = (uint16_t)(0x1U);
    goto L_0ceb;
L_0bdd:;
    if ((meas_id) != (0x3E7U)) { goto L_0bfd; }
    acc = (uint16_t)(mem_rd16(0x828FU, (uint16_t)(0x118e)));
    acc = (uint16_t)((acc) + (0x330U));
    goto L_0bce;
L_0bfd:;
    if ((int16_t)(meas_id) >= (int16_t)(0x8U)) { goto L_0c06; }
    goto L_0ce9;
L_0c06:;
    acc = acq_main_copy_buf(meas_id, frame_bp - 0xb6, 0x1130U, 0x1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x12)));
    range_lo = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x12))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x16)));
    mode_val = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x16))));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x1a))) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    range_hi = (uint16_t)((uint8_t)(acc & 0xFFU));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x1c)));
    src_idx = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x1c))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x20)));
    dst_idx = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x20))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x24)));
    mask_bits = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x24))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x28)));
    chan_idx = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x28))));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x2c))) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    err_code = (uint16_t)((uint8_t)(acc & 0xFFU));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x34))) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    cfg_word = (uint16_t)((uint8_t)(acc & 0xFFU));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x36))) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    entry_id = (uint16_t)((uint8_t)(acc & 0xFFU));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x3a))) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    row_idx = (uint16_t)((uint8_t)(acc & 0xFFU));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x40))) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    limit_val = (uint16_t)((uint8_t)(acc & 0xFFU));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3c)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x42)));
    cur_val = (uint16_t)(acc);
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x54)));
    rec_seg = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x54))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x58)));
    rec_off = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x58))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x5c)));
    flags = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x5c))));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x60))) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    attr_val = (uint16_t)((uint8_t)(acc & 0xFFU));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x62))) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    step_cnt = (uint16_t)((uint8_t)(acc & 0xFFU));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg + 0x64))) & 0xFFU));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)((uint8_t)(cnt_reg & 0xFFU)) & 0xFFU));
    tmp_val = (uint16_t)((uint8_t)(acc & 0xFFU));
    acc = acq_main_copy_buf_2(meas_id, frame_bp - 0xb6, 0x1130U);
    goto L_0bd7;
L_0ce9:;
    acc = (uint16_t)((acc) - (acc));
L_0ceb:;
    return acc;
}

/* ============================================================================
 * 828F:0CF1 (phys 0x835E1..0x836C1, size=225B)
 * Measurement descriptor engine (Class 15): fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t meas_desc_fpu_scale(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off)
{
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x828FU, ext_seg = 0x828FU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)meas_id; (void)slot_idx; (void)out_off; (void)fp_val; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 6), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 6)));
    cmp_lhs = ((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 6)))) < (mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x1194))))) ? 0U : (((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 6)))) > (mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x1194))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_0d21; }
    fp_acc = 0.0;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 6), (0.0));
L_0d21:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) == (0x3E7U)) { goto L_0d9a; }
    status = (uint16_t)(0xFFFFU);
    acc = param_trace_desc_get(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0x27U, frame_bp - 2, 0x1130U);
    if ((status) == (0xFFFFU)) { goto L_0d9a; }
    status = (uint16_t)((status) - 1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 6)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 6))) / mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x1172))));
    fp_scale = (fp_acc);
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) * fp_scale);
    fp_acc = (fp_acc + mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x119c))));
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xe), (uint16_t)(acc));
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe))) >= (int16_t)(0x0U)) { goto L_0d89; }
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xe), (uint16_t)(0x0U));
L_0d89:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)));
    if ((int16_t)(acc) <= (int16_t)(status)) { goto L_0d9a; }
    acc = (uint16_t)(status);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xe), (uint16_t)(acc));
L_0d9a:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 6)));
    cmp_lhs = ((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 6)))) < (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0xa))))) ? 0U : (((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 6)))) > (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0xa))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_0dcc; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 6)));
    fp_val = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 6))));
    acc = meas_desc_fpu_scale_2(dst_reg, chan_id, frame_bp - 0xa, 0x1130U);
L_0dcc:;
    return acc;
}

/* ============================================================================
 * 828F:0DD2 (phys 0x836C2..0x837A2, size=225B)
 * Measurement descriptor engine (Class 15): fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t meas_desc_fpu_scale_2(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off)
{
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x828FU, ext_seg = 0x828FU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)meas_id; (void)slot_idx; (void)out_off; (void)fp_val; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0xa), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xa)));
    cmp_lhs = ((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xa)))) < (mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x1172))))) ? 0U : (((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xa)))) > (mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x1172))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_0e05; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x1172)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0xa), (mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x1172)))));
L_0e05:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) == (0x3E7U)) { goto L_0e7b; }
    status = (uint16_t)(0xFFFFU);
    acc = param_trace_desc_get(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0x27U, frame_bp - 2, 0x1130U);
    if ((status) == (0xFFFFU)) { goto L_0e7b; }
    status = (uint16_t)((status) - 1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xa)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xa))) / mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x1172))));
    fp_scale = (fp_acc);
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) * fp_scale);
    fp_acc = (fp_acc + mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x119c))));
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(acc));
    if ((int16_t)(acc) <= (int16_t)(status)) { goto L_0e6d; }
    acc = (uint16_t)(status);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(acc));
L_0e6d:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10))) >= (int16_t)(0x0U)) { goto L_0e7b; }
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(0x0U));
L_0e7b:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 6)));
    cmp_lhs = ((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 6)))) < (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0xa))))) ? 0U : (((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 6)))) > (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0xa))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_0ead; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xa)));
    fp_val = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xa))));
    acc = meas_desc_fpu_scale(dst_reg, chan_id, frame_bp - 0xa, 0x1130U);
L_0ead:;
    return acc;
}

/* ============================================================================
 * 828F:0EB3 (phys 0x837A3..0x83884, size=226B)
 * Measurement descriptor engine (Class 15): fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t meas_desc_fpu_scale_3(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off)
{
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x828FU, ext_seg = 0x828FU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)meas_id; (void)slot_idx; (void)out_off; (void)fp_val; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x48), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x48)));
    cmp_lhs = ((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x48)))) < (mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x1194))))) ? 0U : (((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x48)))) > (mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x1194))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_0ee3; }
    fp_acc = 0.0;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x48), (0.0));
L_0ee3:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) == (0x3E7U)) { goto L_0f5d; }
    status = (uint16_t)(0xFFFFU);
    acc = param_trace_desc_get(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x42)), 0x27U, frame_bp - 2, 0x1130U);
    if ((status) == (0xFFFFU)) { goto L_0f5d; }
    status = (uint16_t)((status) - 1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x48)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x48))) / mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x1172))));
    fp_scale = (fp_acc);
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) * fp_scale);
    fp_acc = (fp_acc + mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x119c))));
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x50), (uint16_t)(acc));
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x50))) >= (int16_t)(0x0U)) { goto L_0f4c; }
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x50), (uint16_t)(0x0U));
L_0f4c:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x50)));
    if ((int16_t)(acc) <= (int16_t)(status)) { goto L_0f5d; }
    acc = (uint16_t)(status);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x50), (uint16_t)(acc));
L_0f5d:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x48)));
    cmp_lhs = ((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x48)))) < (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x4c))))) ? 0U : (((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x48)))) > (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x4c))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_0f8f; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x48)));
    fp_val = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x48))));
    acc = meas_desc_fpu_scale_4(dst_reg, chan_id, frame_bp - 0xa, 0x1130U);
L_0f8f:;
    return acc;
}

/* ============================================================================
 * 828F:0F95 (phys 0x83885..0x83966, size=226B)
 * Measurement descriptor engine (Class 15): fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t meas_desc_fpu_scale_4(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off)
{
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x828FU, ext_seg = 0x828FU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)meas_id; (void)slot_idx; (void)out_off; (void)fp_val; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x4c), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x4c)));
    cmp_lhs = ((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x4c)))) < (mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x1172))))) ? 0U : (((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x4c)))) > (mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x1172))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_0fc8; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x1172)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x4c), (mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x1172)))));
L_0fc8:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) == (0x3E7U)) { goto L_103f; }
    status = (uint16_t)(0xFFFFU);
    acc = param_trace_desc_get(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x42)), 0x27U, frame_bp - 2, 0x1130U);
    if ((status) == (0xFFFFU)) { goto L_103f; }
    status = (uint16_t)((status) - 1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x4c)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x4c))) / mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x1172))));
    fp_scale = (fp_acc);
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) * fp_scale);
    fp_acc = (fp_acc + mem_fpu_rd64_bits(mem_rd64(0x828FU, (uint16_t)(0x119c))));
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x52), (uint16_t)(acc));
    if ((int16_t)(acc) <= (int16_t)(status)) { goto L_1031; }
    acc = (uint16_t)(status);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x52), (uint16_t)(acc));
L_1031:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x52))) >= (int16_t)(0x0U)) { goto L_103f; }
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x52), (uint16_t)(0x0U));
L_103f:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x48)));
    cmp_lhs = ((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x48)))) < (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x4c))))) ? 0U : (((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x48)))) > (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x4c))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_1071; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x4c)));
    fp_val = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x4c))));
    acc = meas_desc_fpu_scale_3(dst_reg, chan_id, frame_bp - 0xa, 0x1130U);
L_1071:;
    return acc;
}

/* ============================================================================
 * 828F:1077 (phys 0x83967..0x83A11, size=171B)
 * Measurement descriptor engine (Class 15): process
 * ============================================================================ */
uint16_t meas_desc_process(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x828FU, ext_seg = 0x828FU;
    (void)meas_id; (void)slot_idx; (void)out_off; (void)status;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3e)));
    if ((acc) == (0xFFFFU)) { goto L_10b1; }
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)));
    if ((acc) != (0x1U)) { goto L_10b1; }
    status = (uint16_t)(0x0U);
    acc = param_meas_global_set(0U, 0x5U, frame_bp - 2, 0x1130U);
L_10b1:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x3e), (uint16_t)(acc));
    acc = meas_desc_copy_buf(mem_rd16(data_seg, (uint16_t)(dst_reg)), dst_reg, chan_id);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3e)));
    if ((acc) == (0xFFFFU)) { goto L_1103; }
    if ((acc) == (0x14CU)) { goto L_10f4; }
    status = (uint16_t)(0x0U);
    acc = param_meas_global_set(0U, 0x14U, frame_bp - 2, 0x1130U);
L_10f4:;
    status = (uint16_t)(0x1U);
    acc = (uint16_t)(0x5U);
    goto L_1110;
L_1103:;
    status = (uint16_t)(0x0U);
    acc = (uint16_t)(0x14U);
L_1110:;
    acc = param_meas_global_set(0U, acc, 0U, 0U);
    return acc;
}
