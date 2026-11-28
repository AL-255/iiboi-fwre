/**
 * @file trace_param_classes.c
 * @brief Tektronix 11801 Executive Processor — Bank 1: VRTX Tasks T12/T14 & Trace/Window/Averaging Parameter Classes 0, 1, 5, 10 (9983..9F5C).
 *
 * Physical ROM Region : 0x99830 .. 0x9F58A (112 functions)
 * Architecture        : Intel 80286 Real Mode + Intel 80287 FPU
 * Compiler            : Intel iC-86 (large memory model)
 */

#include "bank1_internal.h"
/* ============================================================================
 * 9983:0000 (phys 0x99830..0x99934, size=261B)
 * Trace configuration & allocation: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t trace_cfg_fpu_scale(void)
{
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0x9983U, ext_seg = 0x9983U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp; (void)src_reg; (void)dst_reg; (void)data_seg; (void)ext_seg;
    src_reg = (uint16_t)(0x0170U);
    ext_seg = 0x3C00U;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0172U));
    acc = (uint16_t)((acc) + (mem_rd16(0x3C00U, 0x0170U)));
    mem_wr16(0x1F60U, 0x0030U, (uint16_t)(acc));
    acc = param_hw_table_get(mem_rd16(0x1F60U, 0x0030U), 0x18U, mem_rd16(0x9983U, (uint16_t)(0xd3c)), mem_rd16(0x9983U, (uint16_t)(0xd3e)));
    acc = param_hw_table_get(mem_rd16(0x1F60U, 0x0030U), 0x19U, mem_rd16(0x9983U, (uint16_t)(0xd40)), mem_rd16(0x9983U, (uint16_t)(0xd42)));
    fp_acc = (double)(int16_t)(mem_rd16(0x9983U, (uint16_t)(0xd44)));
    fp_val = ((double)(int16_t)(mem_rd16(0x9983U, (uint16_t)(0xd44))));
    src_reg = (uint16_t)(0x0018U);
    ext_seg = 0x1F60U;
    dst_reg = (uint16_t)(0x001CU);
    data_seg = 0x1F60U;
    fp_acc = mem_fpu_rd32(0x1F60U, 0x001CU);
    fp_acc = (mem_fpu_rd32(0x1F60U, 0x001CU) - mem_fpu_rd32(0x1F60U, 0x0018U));
    fp_acc = (fp_acc / fp_val);
    status = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(status);
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1F60U;
    mem_fpu_wr32(0x1F60U, 0x0008U, ((double)(int16_t)(status)));
    mem_fpu_wr32(0x1F60U, 0x0014U, ((double)(int16_t)(status)));
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) * mem_fpu_rd64_bits(mem_rd64(0x9983U, (uint16_t)(0xd4a))));
    mem_fpu_wr32(0x1F60U, 0x0000U, (fp_acc));
    mem_fpu_wr32(0x1F60U, 0x000CU, (fp_acc));
    acc = ui_notify_init_fields(0x2BU, 0xCEU, 0x1DU, 0x9U, mem_rd16(0x1F60U, 0x0030U), 0x2EU, mem_rd16(0x1F60U, 0x0030U), 0x18U);
    return acc;
}

/* ============================================================================
 * 9983:0105 (phys 0x99935..0x99A39, size=261B)
 * Trace configuration & allocation: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t trace_cfg_fpu_scale_2(void)
{
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0x9983U, ext_seg = 0x9983U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp; (void)src_reg; (void)dst_reg; (void)data_seg; (void)ext_seg;
    src_reg = (uint16_t)(0x0170U);
    ext_seg = 0x3C00U;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0172U));
    acc = (uint16_t)((acc) + (mem_rd16(0x3C00U, 0x0170U)));
    mem_wr16(0x1F60U, 0x0030U, (uint16_t)(acc));
    acc = param_hw_table_get(mem_rd16(0x1F60U, 0x0030U), 0x18U, mem_rd16(0x9983U, (uint16_t)(0xd3c)), mem_rd16(0x9983U, (uint16_t)(0xd3e)));
    acc = param_hw_table_get(mem_rd16(0x1F60U, 0x0030U), 0x19U, mem_rd16(0x9983U, (uint16_t)(0xd40)), mem_rd16(0x9983U, (uint16_t)(0xd42)));
    fp_acc = (double)(int16_t)(mem_rd16(0x9983U, (uint16_t)(0xd44)));
    fp_val = ((double)(int16_t)(mem_rd16(0x9983U, (uint16_t)(0xd44))));
    src_reg = (uint16_t)(0x0018U);
    ext_seg = 0x1F60U;
    dst_reg = (uint16_t)(0x001CU);
    data_seg = 0x1F60U;
    fp_acc = mem_fpu_rd32(0x1F60U, 0x001CU);
    fp_acc = (mem_fpu_rd32(0x1F60U, 0x001CU) - mem_fpu_rd32(0x1F60U, 0x0018U));
    fp_acc = (fp_acc / fp_val);
    status = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(status);
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1F60U;
    mem_fpu_wr32(0x1F60U, 0x0008U, ((double)(int16_t)(status)));
    mem_fpu_wr32(0x1F60U, 0x0014U, ((double)(int16_t)(status)));
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) * mem_fpu_rd64_bits(mem_rd64(0x9983U, (uint16_t)(0xd4a))));
    mem_fpu_wr32(0x1F60U, 0x0000U, (fp_acc));
    mem_fpu_wr32(0x1F60U, 0x000CU, (fp_acc));
    acc = ui_notify_init_fields(0x4DU, 0xCEU, 0x1DU, 0x9U, mem_rd16(0x1F60U, 0x0030U), 0x2EU, mem_rd16(0x1F60U, 0x0030U), 0x18U);
    return acc;
}

/* ============================================================================
 * 9983:020A (phys 0x99A3A..0x99B3E, size=261B)
 * Trace configuration & allocation: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t trace_cfg_fpu_scale_3(void)
{
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0x9983U, ext_seg = 0x9983U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp; (void)src_reg; (void)dst_reg; (void)data_seg; (void)ext_seg;
    src_reg = (uint16_t)(0x0170U);
    ext_seg = 0x3C00U;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0172U));
    acc = (uint16_t)((acc) + (mem_rd16(0x3C00U, 0x0170U)));
    mem_wr16(0x1F60U, 0x0030U, (uint16_t)(acc));
    acc = param_hw_table_get(mem_rd16(0x1F60U, 0x0030U), 0x1CU, mem_rd16(0x9983U, (uint16_t)(0xd3c)), mem_rd16(0x9983U, (uint16_t)(0xd3e)));
    acc = param_hw_table_get(mem_rd16(0x1F60U, 0x0030U), 0x1DU, mem_rd16(0x9983U, (uint16_t)(0xd40)), mem_rd16(0x9983U, (uint16_t)(0xd42)));
    fp_acc = (double)(int16_t)(mem_rd16(0x9983U, (uint16_t)(0xd44)));
    fp_val = ((double)(int16_t)(mem_rd16(0x9983U, (uint16_t)(0xd44))));
    src_reg = (uint16_t)(0x0018U);
    ext_seg = 0x1F60U;
    dst_reg = (uint16_t)(0x001CU);
    data_seg = 0x1F60U;
    fp_acc = mem_fpu_rd32(0x1F60U, 0x001CU);
    fp_acc = (mem_fpu_rd32(0x1F60U, 0x001CU) - mem_fpu_rd32(0x1F60U, 0x0018U));
    fp_acc = (fp_acc / fp_val);
    status = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(status);
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1F60U;
    mem_fpu_wr32(0x1F60U, 0x0008U, ((double)(int16_t)(status)));
    mem_fpu_wr32(0x1F60U, 0x0014U, ((double)(int16_t)(status)));
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) * mem_fpu_rd64_bits(mem_rd64(0x9983U, (uint16_t)(0xd4a))));
    mem_fpu_wr32(0x1F60U, 0x0000U, (fp_acc));
    mem_fpu_wr32(0x1F60U, 0x000CU, (fp_acc));
    acc = ui_notify_init_fields(0x2CU, 0xD2U, 0x1DU, 0xBU, mem_rd16(0x1F60U, 0x0030U), 0x2EU, mem_rd16(0x1F60U, 0x0030U), 0x1CU);
    return acc;
}

/* ============================================================================
 * 9983:030F (phys 0x99B3F..0x99CAF, size=369B)
 * Trace configuration & allocation: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t trace_cfg_fpu_scale_4(void)
{
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0x9983U, ext_seg = 0x9983U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp; (void)dst_reg; (void)data_seg; (void)ext_seg;
    src_reg = (uint16_t)(0x0170U);
    ext_seg = 0x3C00U;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0172U));
    acc = (uint16_t)((acc) + (mem_rd16(0x3C00U, 0x0170U)));
    mem_wr16(0x1F60U, 0x0030U, (uint16_t)(acc));
    acc = param_hw_table_get(mem_rd16(0x1F60U, 0x0030U), 0x16U, mem_rd16(0x9983U, (uint16_t)(0xd3c)), mem_rd16(0x9983U, (uint16_t)(0xd3e)));
    acc = param_hw_table_get(mem_rd16(0x1F60U, 0x0030U), 0x17U, mem_rd16(0x9983U, (uint16_t)(0xd40)), mem_rd16(0x9983U, (uint16_t)(0xd42)));
    fp_acc = (double)(int16_t)(mem_rd16(0x9983U, (uint16_t)(0xd44)));
    fp_val = ((double)(int16_t)(mem_rd16(0x9983U, (uint16_t)(0xd44))));
    src_reg = (uint16_t)(0x0018U);
    ext_seg = 0x1F60U;
    dst_reg = (uint16_t)(0x001CU);
    data_seg = 0x1F60U;
    fp_acc = mem_fpu_rd32(0x1F60U, 0x001CU);
    fp_acc = (mem_fpu_rd32(0x1F60U, 0x001CU) - mem_fpu_rd32(0x1F60U, 0x0018U));
    fp_acc = (fp_acc / fp_val);
    status = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(status);
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1F60U;
    mem_fpu_wr32(0x1F60U, 0x0008U, ((double)(int16_t)(status)));
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) * mem_fpu_rd64_bits(mem_rd64(0x9983U, (uint16_t)(0xd4a))));
    mem_fpu_wr32(0x1F60U, 0x0000U, (fp_acc));
    acc = param_hw_table_get(mem_rd16(0x1F60U, 0x0030U), 0x12U, src_reg, mem_rd16(0x9983U, (uint16_t)(0xd3e)));
    acc = param_hw_table_get(mem_rd16(0x1F60U, 0x0030U), 0x13U, mem_rd16(0x9983U, (uint16_t)(0xd40)), mem_rd16(0x9983U, (uint16_t)(0xd42)));
    fp_acc = (double)(int16_t)(mem_rd16(0x9983U, (uint16_t)(0xd44)));
    fp_val = ((double)(int16_t)(mem_rd16(0x9983U, (uint16_t)(0xd44))));
    src_reg = (uint16_t)(0x0018U);
    ext_seg = 0x1F60U;
    dst_reg = (uint16_t)(0x001CU);
    data_seg = 0x1F60U;
    fp_acc = mem_fpu_rd32(0x1F60U, 0x001CU);
    fp_acc = (mem_fpu_rd32(0x1F60U, 0x001CU) - mem_fpu_rd32(0x1F60U, 0x0018U));
    fp_acc = (fp_acc / fp_val);
    status = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(status);
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1F60U;
    mem_fpu_wr32(0x1F60U, 0x0014U, ((double)(int16_t)(status)));
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) * mem_fpu_rd64_bits(mem_rd64(0x9983U, (uint16_t)(0xd4a))));
    mem_fpu_wr32(0x1F60U, 0x000CU, (fp_acc));
    acc = ui_notify_init_fields(0x2DU, 0xD4U, 0x1DU, 0x10U, mem_rd16(0x1F60U, 0x0030U), 0x2EU, mem_rd16(0x1F60U, 0x0030U), 0x16U);
    return acc;
}

/* ============================================================================
 * 9983:0480 (phys 0x99CB0..0x99CBD, size=14B)
 * Trace configuration & allocation: get_state
 * ============================================================================ */
uint16_t trace_cfg_get_state(void)
{
    uint16_t acc = 0U;
    acc = trace_cfg_fpu_scale_4();
    return acc;
}

/* ============================================================================
 * 9983:048E (phys 0x99CBE..0x99DC2, size=261B)
 * Trace configuration & allocation: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t trace_cfg_fpu_scale_5(void)
{
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0x9983U, ext_seg = 0x9983U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp; (void)src_reg; (void)dst_reg; (void)data_seg; (void)ext_seg;
    src_reg = (uint16_t)(0x0170U);
    ext_seg = 0x3C00U;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0172U));
    acc = (uint16_t)((acc) + (mem_rd16(0x3C00U, 0x0170U)));
    mem_wr16(0x1F60U, 0x0030U, (uint16_t)(acc));
    acc = param_hw_table_get(mem_rd16(0x1F60U, 0x0030U), 0x10U, mem_rd16(0x9983U, (uint16_t)(0xd3c)), mem_rd16(0x9983U, (uint16_t)(0xd3e)));
    acc = param_hw_table_get(mem_rd16(0x1F60U, 0x0030U), 0x11U, mem_rd16(0x9983U, (uint16_t)(0xd40)), mem_rd16(0x9983U, (uint16_t)(0xd42)));
    fp_acc = (double)(int16_t)(mem_rd16(0x9983U, (uint16_t)(0xd44)));
    fp_val = ((double)(int16_t)(mem_rd16(0x9983U, (uint16_t)(0xd44))));
    src_reg = (uint16_t)(0x0018U);
    ext_seg = 0x1F60U;
    dst_reg = (uint16_t)(0x001CU);
    data_seg = 0x1F60U;
    fp_acc = mem_fpu_rd32(0x1F60U, 0x001CU);
    fp_acc = (mem_fpu_rd32(0x1F60U, 0x001CU) - mem_fpu_rd32(0x1F60U, 0x0018U));
    fp_acc = (fp_acc / fp_val);
    status = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(status);
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1F60U;
    mem_fpu_wr32(0x1F60U, 0x0008U, ((double)(int16_t)(status)));
    mem_fpu_wr32(0x1F60U, 0x0014U, ((double)(int16_t)(status)));
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) * mem_fpu_rd64_bits(mem_rd64(0x9983U, (uint16_t)(0xd4a))));
    mem_fpu_wr32(0x1F60U, 0x0000U, (fp_acc));
    mem_fpu_wr32(0x1F60U, 0x000CU, (fp_acc));
    acc = ui_notify_init_fields(0x2FU, 0xD8U, 0x1DU, 0xFU, mem_rd16(0x1F60U, 0x0030U), 0x2EU, mem_rd16(0x1F60U, 0x0030U), 0x10U);
    return acc;
}

/* ============================================================================
 * 9983:0593 (phys 0x99DC3..0x99F33, size=369B)
 * Trace configuration & allocation: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t trace_cfg_fpu_scale_6(void)
{
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0x9983U, ext_seg = 0x9983U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp; (void)dst_reg; (void)data_seg; (void)ext_seg;
    src_reg = (uint16_t)(0x0170U);
    ext_seg = 0x3C00U;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0172U));
    acc = (uint16_t)((acc) + (mem_rd16(0x3C00U, 0x0170U)));
    mem_wr16(0x1F60U, 0x0030U, (uint16_t)(acc));
    acc = param_hw_table_get(mem_rd16(0x1F60U, 0x0030U), 0xEU, mem_rd16(0x9983U, (uint16_t)(0xd3c)), mem_rd16(0x9983U, (uint16_t)(0xd3e)));
    acc = param_hw_table_get(mem_rd16(0x1F60U, 0x0030U), 0xFU, mem_rd16(0x9983U, (uint16_t)(0xd40)), mem_rd16(0x9983U, (uint16_t)(0xd42)));
    fp_acc = (double)(int16_t)(mem_rd16(0x9983U, (uint16_t)(0xd44)));
    fp_val = ((double)(int16_t)(mem_rd16(0x9983U, (uint16_t)(0xd44))));
    src_reg = (uint16_t)(0x0018U);
    ext_seg = 0x1F60U;
    dst_reg = (uint16_t)(0x001CU);
    data_seg = 0x1F60U;
    fp_acc = mem_fpu_rd32(0x1F60U, 0x001CU);
    fp_acc = (mem_fpu_rd32(0x1F60U, 0x001CU) - mem_fpu_rd32(0x1F60U, 0x0018U));
    fp_acc = (fp_acc / fp_val);
    status = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(status);
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1F60U;
    mem_fpu_wr32(0x1F60U, 0x0008U, ((double)(int16_t)(status)));
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) * mem_fpu_rd64_bits(mem_rd64(0x9983U, (uint16_t)(0xd4a))));
    mem_fpu_wr32(0x1F60U, 0x0000U, (fp_acc));
    acc = param_hw_table_get(mem_rd16(0x1F60U, 0x0030U), 0x14U, src_reg, mem_rd16(0x9983U, (uint16_t)(0xd3e)));
    acc = param_hw_table_get(mem_rd16(0x1F60U, 0x0030U), 0x15U, mem_rd16(0x9983U, (uint16_t)(0xd40)), mem_rd16(0x9983U, (uint16_t)(0xd42)));
    fp_acc = (double)(int16_t)(mem_rd16(0x9983U, (uint16_t)(0xd5a)));
    fp_val = ((double)(int16_t)(mem_rd16(0x9983U, (uint16_t)(0xd5a))));
    src_reg = (uint16_t)(0x0018U);
    ext_seg = 0x1F60U;
    dst_reg = (uint16_t)(0x001CU);
    data_seg = 0x1F60U;
    fp_acc = mem_fpu_rd32(0x1F60U, 0x001CU);
    fp_acc = (mem_fpu_rd32(0x1F60U, 0x001CU) - mem_fpu_rd32(0x1F60U, 0x0018U));
    fp_acc = (fp_acc / fp_val);
    status = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(status);
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1F60U;
    mem_fpu_wr32(0x1F60U, 0x0014U, ((double)(int16_t)(status)));
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) * mem_fpu_rd64_bits(mem_rd64(0x9983U, (uint16_t)(0xd4a))));
    mem_fpu_wr32(0x1F60U, 0x000CU, (fp_acc));
    acc = ui_notify_init_fields(0x30U, 0xDAU, 0x1DU, 0xEU, mem_rd16(0x1F60U, 0x0030U), 0x2EU, mem_rd16(0x1F60U, 0x0030U), 0xEU);
    return acc;
}

/* ============================================================================
 * 9983:0704 (phys 0x99F34..0x99F41, size=14B)
 * Trace configuration & allocation: get_state
 * ============================================================================ */
uint16_t trace_cfg_get_state_2(void)
{
    uint16_t acc = 0U;
    acc = trace_cfg_fpu_scale_6();
    return acc;
}

/* ============================================================================
 * 9983:0712 (phys 0x99F42..0x9A046, size=261B)
 * Trace configuration & allocation: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t trace_cfg_fpu_scale_7(void)
{
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0x9983U, ext_seg = 0x9983U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp; (void)src_reg; (void)dst_reg; (void)data_seg; (void)ext_seg;
    src_reg = (uint16_t)(0x0170U);
    ext_seg = 0x3C00U;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0172U));
    acc = (uint16_t)((acc) + (mem_rd16(0x3C00U, 0x0170U)));
    mem_wr16(0x1F60U, 0x0030U, (uint16_t)(acc));
    acc = param_hw_table_get(mem_rd16(0x1F60U, 0x0030U), 0x8U, mem_rd16(0x9983U, (uint16_t)(0xd3c)), mem_rd16(0x9983U, (uint16_t)(0xd3e)));
    acc = param_hw_table_get(mem_rd16(0x1F60U, 0x0030U), 0x9U, mem_rd16(0x9983U, (uint16_t)(0xd40)), mem_rd16(0x9983U, (uint16_t)(0xd42)));
    fp_acc = (double)(int16_t)(mem_rd16(0x9983U, (uint16_t)(0xd44)));
    fp_val = ((double)(int16_t)(mem_rd16(0x9983U, (uint16_t)(0xd44))));
    src_reg = (uint16_t)(0x0018U);
    ext_seg = 0x1F60U;
    dst_reg = (uint16_t)(0x001CU);
    data_seg = 0x1F60U;
    fp_acc = mem_fpu_rd32(0x1F60U, 0x001CU);
    fp_acc = (mem_fpu_rd32(0x1F60U, 0x001CU) - mem_fpu_rd32(0x1F60U, 0x0018U));
    fp_acc = (fp_acc / fp_val);
    status = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(status);
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1F60U;
    mem_fpu_wr32(0x1F60U, 0x0008U, ((double)(int16_t)(status)));
    mem_fpu_wr32(0x1F60U, 0x0014U, ((double)(int16_t)(status)));
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) * mem_fpu_rd64_bits(mem_rd64(0x9983U, (uint16_t)(0xd4a))));
    mem_fpu_wr32(0x1F60U, 0x0000U, (fp_acc));
    mem_fpu_wr32(0x1F60U, 0x000CU, (fp_acc));
    acc = ui_notify_init_fields(0x32U, 0xE5U, 0x2EU, 0x2U, mem_rd16(0x1F60U, 0x0030U), 0x2EU, mem_rd16(0x1F60U, 0x0030U), 0x8U);
    return acc;
}

/* ============================================================================
 * 9983:0817 (phys 0x9A047..0x9A14B, size=261B)
 * Trace configuration & allocation: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t trace_cfg_fpu_scale_8(void)
{
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0x9983U, ext_seg = 0x9983U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp; (void)src_reg; (void)dst_reg; (void)data_seg; (void)ext_seg;
    src_reg = (uint16_t)(0x0170U);
    ext_seg = 0x3C00U;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0172U));
    acc = (uint16_t)((acc) + (mem_rd16(0x3C00U, 0x0170U)));
    mem_wr16(0x1F60U, 0x0030U, (uint16_t)(acc));
    acc = param_hw_table_get(mem_rd16(0x1F60U, 0x0030U), 0xAU, mem_rd16(0x9983U, (uint16_t)(0xd3c)), mem_rd16(0x9983U, (uint16_t)(0xd3e)));
    acc = param_hw_table_get(mem_rd16(0x1F60U, 0x0030U), 0xBU, mem_rd16(0x9983U, (uint16_t)(0xd40)), mem_rd16(0x9983U, (uint16_t)(0xd42)));
    fp_acc = (double)(int16_t)(mem_rd16(0x9983U, (uint16_t)(0xd44)));
    fp_val = ((double)(int16_t)(mem_rd16(0x9983U, (uint16_t)(0xd44))));
    src_reg = (uint16_t)(0x0018U);
    ext_seg = 0x1F60U;
    dst_reg = (uint16_t)(0x001CU);
    data_seg = 0x1F60U;
    fp_acc = mem_fpu_rd32(0x1F60U, 0x001CU);
    fp_acc = (mem_fpu_rd32(0x1F60U, 0x001CU) - mem_fpu_rd32(0x1F60U, 0x0018U));
    fp_acc = (fp_acc / fp_val);
    status = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(status);
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1F60U;
    mem_fpu_wr32(0x1F60U, 0x0008U, ((double)(int16_t)(status)));
    mem_fpu_wr32(0x1F60U, 0x0014U, ((double)(int16_t)(status)));
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) * mem_fpu_rd64_bits(mem_rd64(0x9983U, (uint16_t)(0xd4a))));
    mem_fpu_wr32(0x1F60U, 0x0000U, (fp_acc));
    mem_fpu_wr32(0x1F60U, 0x000CU, (fp_acc));
    acc = ui_notify_init_fields(0x33U, 0xEAU, 0x2EU, 0x3U, mem_rd16(0x1F60U, 0x0030U), 0x2EU, mem_rd16(0x1F60U, 0x0030U), 0xAU);
    return acc;
}

/* ============================================================================
 * 9983:091C (phys 0x9A14C..0x9A295, size=330B)
 * Trace configuration & allocation: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t trace_cfg_fpu_scale_9(void)
{
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9983U, ext_seg = 0x9983U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp; (void)src_reg; (void)dst_reg; (void)data_seg; (void)ext_seg;
    src_reg = (uint16_t)(0x0170U);
    ext_seg = 0x3C00U;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0172U));
    acc = (uint16_t)((acc) + (mem_rd16(0x3C00U, 0x0170U)));
    mem_wr16(0x1F60U, 0x0030U, (uint16_t)(acc));
    acc = param_hw_table_get(mem_rd16(0x1F60U, 0x0030U), 0xCU, mem_rd16(0x9983U, (uint16_t)(0xd3c)), mem_rd16(0x9983U, (uint16_t)(0xd3e)));
    acc = param_hw_table_get(mem_rd16(0x1F60U, 0x0030U), 0xDU, mem_rd16(0x9983U, (uint16_t)(0xd40)), mem_rd16(0x9983U, (uint16_t)(0xd42)));
    acc = param_vertical_cfg_get(mem_rd16(0x1F60U, 0x0030U), 0xAU, frame_bp - 6, 0x1130U);
    fp_acc = (double)(int16_t)(mem_rd16(0x9983U, (uint16_t)(0xd5a)));
    fp_val = ((double)(int16_t)(mem_rd16(0x9983U, (uint16_t)(0xd5a))));
    src_reg = (uint16_t)(0x0018U);
    ext_seg = 0x1F60U;
    dst_reg = (uint16_t)(0x001CU);
    data_seg = 0x1F60U;
    fp_acc = mem_fpu_rd32(0x1F60U, 0x001CU);
    fp_acc = (mem_fpu_rd32(0x1F60U, 0x001CU) - mem_fpu_rd32(0x1F60U, 0x0018U));
    fp_acc = (fp_acc / fp_val);
    status = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(status);
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1F60U;
    mem_fpu_wr32(0x1F60U, 0x0008U, ((double)(int16_t)(status)));
    mem_fpu_wr32(0x1F60U, 0x0014U, ((double)(int16_t)(status)));
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) * mem_fpu_rd64_bits(mem_rd64(0x9983U, (uint16_t)(0xd5c))));
    mem_fpu_wr32(0x1F60U, 0x0004U, (fp_acc));
    mem_fpu_wr32(0x1F60U, 0x0010U, (fp_acc));
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) * mem_fpu_rd64_bits(mem_rd64(0x9983U, (uint16_t)(0xd64))));
    mem_fpu_wr32(0x1F60U, 0x0000U, (fp_acc));
    mem_fpu_wr32(0x1F60U, 0x000CU, (fp_acc));
    if ((slot_idx) != (0x0U)) { goto L_0a0b; }
    acc = (uint16_t)(0x4U);
    goto L_0a0e;
L_0a0b:;
    acc = (uint16_t)(0x5U);
L_0a0e:;
    if ((slot_idx) != (0x0U)) { goto L_0a48; }
    acc = (uint16_t)(0x4U);
    goto L_0a4b;
L_0a48:;
    acc = (uint16_t)(0x5U);
L_0a4b:;
    acc = ui_notify_init_fields(0x34U, 0xEFU, 0x2EU, acc, 0U, 0U, 0U, 0U);
    return acc;
}

/* ============================================================================
 * 9983:0A66 (phys 0x9A296..0x9A394, size=255B)
 * Trace configuration & allocation: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t trace_cfg_fpu_scale_10(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0x9983U, ext_seg = 0x9983U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp; (void)src_reg; (void)dst_reg; (void)data_seg; (void)ext_seg;
    src_reg = (uint16_t)(0x0170U);
    ext_seg = 0x3C00U;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0172U));
    acc = (uint16_t)((acc) + (mem_rd16(0x3C00U, 0x0170U)));
    mem_wr16(0x1F60U, 0x0030U, (uint16_t)(acc));
    mem_wr16(0x1F60U, 0x0020U, (uint16_t)(0xFFF1U));
    mem_wr16(0x1F60U, 0x0022U, (uint16_t)(0xFFFFU));
    mem_wr16(0x1F60U, 0x0024U, (uint16_t)(0xFFFFU));
    mem_wr16(0x1F60U, 0x0026U, (uint16_t)(0xFFFFU));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x9983U, (uint16_t)(0xd74)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0x9983U, (uint16_t)(0xd74))) - mem_fpu_rd64_bits(mem_rd64(0x9983U, (uint16_t)(0xd7c))));
    fp_acc = (fp_acc / mem_fpu_rd64_bits(mem_rd64(0x9983U, (uint16_t)(0xd84))));
    status = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(status);
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1F60U;
    mem_fpu_wr32(0x1F60U, 0x0008U, ((double)(int16_t)(status)));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x9983U, (uint16_t)(0xd8c)));
    mem_fpu_wr32(0x1F60U, 0x0004U, (mem_fpu_rd64_bits(mem_rd64(0x9983U, (uint16_t)(0xd8c)))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x9983U, (uint16_t)(0xd94)));
    mem_fpu_wr32(0x1F60U, 0x0000U, (mem_fpu_rd64_bits(mem_rd64(0x9983U, (uint16_t)(0xd94)))));
    fp_acc = 1.0;
    dst_reg = (uint16_t)(0x0020U);
    data_seg = 0x1F60U;
    mem_fpu_wr32(0x1F60U, 0x0028U, (1.0));
    fp_acc = (double)(int16_t)(mem_rd16(0x9983U, (uint16_t)(0xd9c)));
    mem_fpu_wr32(0x1F60U, 0x002CU, ((double)(int16_t)(mem_rd16(0x9983U, (uint16_t)(0xd9c)))));
    fp_acc = 1.0;
    status = (uint16_t)(int16_t)(1.0);
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1F60U;
    mem_fpu_wr32(0x1F60U, 0x000CU, (1.0));
    acc = ui_notify_init_fields(0x35U, 0xF4U, 0x1DU, 0x5U, mem_rd16(0x1F60U, 0x0030U), 0x28U, acc, 0U);
    return acc;
}

/* ============================================================================
 * 9A35:0045 (phys 0x9A395..0x9A3A2, size=14B)
 * Trace vertical gain & offset: get_state
 * ============================================================================ */
uint16_t trace_gain_get_state(void)
{
    uint16_t acc = 0U;
    acc = trace_cfg_fpu_scale_10();
    return acc;
}

/* ============================================================================
 * 9A35:0053 (phys 0x9A3A3..0x9A4DA, size=312B)
 * Trace vertical gain & offset: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t trace_gain_fpu_scale(void)
{
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9A35U, ext_seg = 0x9A35U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp; (void)src_reg; (void)dst_reg; (void)data_seg; (void)ext_seg;
    src_reg = (uint16_t)(0xC02BU);
    ext_seg = 0x9A50U;
    acc = (uint16_t)(mem_rd16(0x5000U, 0x04B8U));
    acc = (uint16_t)((acc) + (mem_rd16(0x9A50U, 0xC02BU)));
    mem_wr16(0x50F8U, 0x468DU, (uint16_t)(acc));
    acc = param_hw_table_get(mem_rd16(0x50F8U, 0x468DU), 0x1AU, mem_rd16(0x9A35U, (uint16_t)(0xd3c)), mem_rd16(0x9A35U, (uint16_t)(0xd3e)));
    acc = param_hw_table_get(mem_rd16(0x50F8U, 0x468DU), 0x1BU, mem_rd16(0x9A35U, (uint16_t)(0xd40)), mem_rd16(0x9A35U, (uint16_t)(0xd42)));
    acc = param_vertical_cfg_get(mem_rd16(0x50F8U, 0x468DU), 0x8U, frame_bp - 6, 0x1130U);
    fp_acc = (double)(int16_t)(mem_rd16(0x9A35U, (uint16_t)(0xda6)));
    fp_val = ((double)(int16_t)(mem_rd16(0x9A35U, (uint16_t)(0xda6))));
    src_reg = (uint16_t)(0x0077U);
    ext_seg = 0xAAA6U;
    dst_reg = (uint16_t)(0xC483U);
    data_seg = 0x8B08U;
    fp_acc = mem_fpu_rd32(0x8B08U, 0xC483U);
    fp_acc = (mem_fpu_rd32(0x8B08U, 0xC483U) - mem_fpu_rd32(0xAAA6U, 0x0077U));
    fp_acc = (fp_acc / fp_val);
    status = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(status);
    dst_reg = (uint16_t)(0x5E5FU);
    data_seg = 0x56CBU;
    mem_fpu_wr32(0x56CBU, 0x5E67U, ((double)(int16_t)(status)));
    mem_fpu_wr32(0x56CBU, 0x5E73U, ((double)(int16_t)(status)));
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) * mem_fpu_rd64_bits(mem_rd64(0x9A35U, (uint16_t)(0xd4a))));
    mem_fpu_wr32(0x56CBU, 0x5E5FU, (fp_acc));
    mem_fpu_wr32(0x56CBU, 0x5E6BU, (fp_acc));
    if ((slot_idx) != (0x0U)) { goto L_0130; }
    acc = (uint16_t)(0x7U);
    goto L_0133;
L_0130:;
    acc = (uint16_t)(0x6U);
L_0133:;
    if ((slot_idx) != (0x0U)) { goto L_016d; }
    acc = (uint16_t)(0x7U);
    goto L_0170;
L_016d:;
    acc = (uint16_t)(0x6U);
L_0170:;
    acc = ui_notify_init_fields(0x37U, 0xFCU, 0x2EU, acc, 0U, 0U, 0U, 0U);
    return acc;
}

/* ============================================================================
 * 9A35:018B (phys 0x9A4DB..0x9A55E, size=132B)
 * Trace vertical gain & offset: process
 * ============================================================================ */
uint16_t trace_gain_process(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, ext_seg = 0x9A35U;
    (void)src_reg; (void)ext_seg;
    src_reg = (uint16_t)(0xC02BU);
    ext_seg = 0x9A50U;
    acc = (uint16_t)(mem_rd16(0x5000U, 0x04B8U));
    acc = (uint16_t)((acc) + (mem_rd16(0x9A50U, 0xC02BU)));
    status = (uint16_t)(acc);
    acc = ui_notify_init_fields(0x4BU, 0x168U, 0x1DU, 0x1CU, status, 0x1DU, status, 0x1EU);
    return acc;
}

/* ============================================================================
 * 9A5E:0000 (phys 0x9A5E0..0x9A834, size=597B)
 * Trace window & delayed sweep config: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t trace_win_dispatch(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t attr_val = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t mode_val = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9A5EU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)chan_idx; (void)mode_val; (void)rec_off; (void)rec_seg; (void)fp_tmp; (void)data_reg;
    dst_reg = (uint16_t)(wfm_id);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(mem_rd16(0x9A5EU, (uint16_t)(dst_reg + 0x854)));
    step_cnt = (uint16_t)(acc);
    dst_reg = (uint16_t)(wfm_id);
    dst_reg = (uint16_t)((dst_reg) + 1U);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(mem_rd16(0x9A5EU, (uint16_t)(dst_reg + 0x854)));
    attr_val = (uint16_t)(acc);
    if ((int16_t)(wfm_id) >= (int16_t)(0xEU)) { goto L_003f; }
    acc = param_vertical_cfg_get(mem_rd16(0x1F60U, 0x0030U), step_cnt, frame_bp - 0xa, 0x1130U);
    goto L_0053;
L_003f:;
    acc = param_hw_table_get(mem_rd16(0x1F60U, 0x0030U), step_cnt, frame_bp - 0xa, 0x1130U);
L_0053:;
    dst_reg = (uint16_t)(0x0018U);
    data_seg = 0x1F60U;
    fp_acc = (double)(int16_t)(cur_val);
    cmp_lhs = (((double)(int16_t)(cur_val)) < (mem_fpu_rd32(0x1F60U, 0x0018U))) ? 0U : ((((double)(int16_t)(cur_val)) > (mem_fpu_rd32(0x1F60U, 0x0018U))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) > (uint16_t)(cmp_rhs)) { goto L_0072; }
    if ((int16_t)(buf_seg) >= (int16_t)(0x0U)) { goto L_0072; }
    goto L_024f;
L_0072:;
    dst_reg = (uint16_t)(0x001CU);
    data_seg = 0x1F60U;
    fp_acc = (double)(int16_t)(cur_val);
    cmp_lhs = (((double)(int16_t)(cur_val)) < (mem_fpu_rd32(0x1F60U, 0x001CU))) ? 0U : ((((double)(int16_t)(cur_val)) > (mem_fpu_rd32(0x1F60U, 0x001CU))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) < (uint16_t)(cmp_rhs)) { goto L_008e; }
    if ((int16_t)(buf_seg) <= (int16_t)(0x0U)) { goto L_008e; }
    goto L_024f;
L_008e:;
    acc = scale_b_eval(buf_off, frame_bp - 4, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = param_scale_c_get(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0x1U, frame_bp - 6, 0x1130U);
    src_reg = (uint16_t)(slot_idx);
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(buf_off);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9A5EU, (uint16_t)(0x828))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9A5EU, (uint16_t)(0x824))));
    data_seg = (uint16_t)(mem_rd16(0x9A5EU, (uint16_t)(0x826)));
    dst_reg = (uint16_t)((dst_reg) + (src_reg));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    limit_val = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))));
    fp_acc = (double)(int16_t)(buf_seg);
    fp_acc = ((double)(int16_t)(buf_seg) * (double)(int16_t)(limit_val));
    fp_acc = (fp_acc + (double)(int16_t)(cur_val));
    cur_val = (uint16_t)(int16_t)(fp_acc);
    dst_reg = (uint16_t)(0x0018U);
    data_seg = 0x1F60U;
    fp_acc = (double)(int16_t)(cur_val);
    cmp_lhs = (((double)(int16_t)(cur_val)) < (mem_fpu_rd32(0x1F60U, 0x0018U))) ? 0U : ((((double)(int16_t)(cur_val)) > (mem_fpu_rd32(0x1F60U, 0x0018U))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_0102; }
    dst_reg = (uint16_t)(0x0018U);
    data_seg = 0x1F60U;
    goto L_011a;
L_0102:;
    dst_reg = (uint16_t)(0x001CU);
    data_seg = 0x1F60U;
    fp_acc = (double)(int16_t)(cur_val);
    cmp_lhs = (((double)(int16_t)(cur_val)) < (mem_fpu_rd32(0x1F60U, 0x001CU))) ? 0U : ((((double)(int16_t)(cur_val)) > (mem_fpu_rd32(0x1F60U, 0x001CU))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_0121; }
    dst_reg = (uint16_t)(0x001CU);
    data_seg = 0x1F60U;
L_011a:;
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    cur_val = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))));
L_0121:;
    acc = (uint16_t)(buf_off);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9A5EU, (uint16_t)(0x828))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9A5EU, (uint16_t)(0x824))));
    data_seg = (uint16_t)(mem_rd16(0x9A5EU, (uint16_t)(0x826)));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 8)));
    tmp_val = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 8))));
    if ((wfm_id) != (0x18U)) { goto L_014c; }
    fp_acc = (double)(int16_t)(tmp_val);
    fp_acc = -((double)(int16_t)(tmp_val));
    goto L_0150;
L_014c:;
    fp_acc = (double)(int16_t)(tmp_val);
L_0150:;
    acc = rom_fpu_check_exception(0U);
    dst_reg = (uint16_t)(0x0018U);
    data_seg = 0x1F60U;
    fp_acc = mem_fpu_rd32(0x1F60U, 0x0018U);
    acc = rom_fpu_check_exception(1U, attr_val);
    fp_acc = (double)(int16_t)(cur_val);
    acc = rom_fpu_check_exception(0U);
    acc = step125_fpu_scale(0U, 0U, 0U, 0U, 0U);
    flags = (uint16_t)(acc);
    if ((int16_t)(wfm_id) >= (int16_t)(0xEU)) { goto L_0199; }
    acc = param_vertical_cfg_set(mem_rd16(0x1F60U, 0x0030U), step_cnt, frame_bp - 0x18, 0x1130U);
L_0193:;
    goto L_024f;
L_0199:;
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) - (0xEU));
    if ((uint16_t)(acc) <= (uint16_t)(0xAU)) { goto L_01a7; }
    goto L_024f;
L_01a7:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_01dc;
    case 1U: goto L_024f;
    case 2U: goto L_020c;
    case 3U: goto L_024f;
    case 4U: goto L_020c;
    case 5U: goto L_024f;
    case 6U: goto L_0213;
    case 7U: goto L_024f;
    case 8U: goto L_021a;
    case 9U: goto L_024f;
    case 10U: goto L_021a;
    default: break;
    }
L_01c6:;
    acc = param_hw_table_set(mem_rd16(0x1F60U, 0x0030U), step_cnt, frame_bp - 0x18, 0x1130U);
    goto L_0193;
L_01dc:;
    chan_idx = (uint16_t)(0x29U);
L_01e1:;
    acc = (uint16_t)(flags);
    rec_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x1F60U, 0x0030U));
    rec_seg = (uint16_t)(acc);
    acc = (uint16_t)(frame_bp - 0x1e);
L_01fd:;
    acc = rom_ipc_send(2U, 0xF00DU, acc);
    goto L_01c6;
L_020c:;
    chan_idx = (uint16_t)(0x25U);
    goto L_01e1;
L_0213:;
    chan_idx = (uint16_t)(0x23U);
    goto L_01e1;
L_021a:;
    mode_val = (uint16_t)(0x3CU);
    acc = (uint16_t)(flags);
    rec_seg = (uint16_t)(acc);
    if ((wfm_id) != (0x16U)) { goto L_0232; }
    rec_off = (uint16_t)(0x1U);
    goto L_0237;
L_0232:;
    rec_off = (uint16_t)(0xFFFFU);
L_0237:;
    acc = (uint16_t)(mem_rd16(0x1F60U, 0x0030U));
    chan_idx = (uint16_t)(acc);
    acc = (uint16_t)(frame_bp - 0x20);
    goto L_01fd;
L_024f:;
    return acc;
}

/* ============================================================================
 * 9A5E:0255 (phys 0x9A835..0x9A84F, size=27B)
 * Executive command opcode 206 handler: Trace window & delayed sweep config (get_state)
 * ============================================================================ */
uint16_t exec_cmd_206_trace_win_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9A5EU;
    (void)msg_off; (void)msg_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = trace_win_dispatch(acc, 0U, mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    return acc;
}

/* ============================================================================
 * 9A5E:0270 (phys 0x9A850..0x9A86D, size=30B)
 * Executive command opcode 210 handler: Trace window & delayed sweep config (get_state)
 * ============================================================================ */
uint16_t exec_cmd_210_trace_win_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9A5EU;
    (void)msg_off; (void)msg_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = trace_win_dispatch(0x2U, 0U, mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    return acc;
}

/* ============================================================================
 * 9A5E:028E (phys 0x9A86E..0x9A8C5, size=88B)
 * Executive command opcode 212 handler: Trace window & delayed sweep config (process)
 * ============================================================================ */
uint16_t exec_cmd_212_trace_win_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9A5EU;
    (void)msg_off; (void)msg_seg;
    acc = param_hw_table_get(mem_rd16(0x1F60U, 0x0030U), 0x16U, mem_rd16(0x9A5EU, (uint16_t)(0x81c)), mem_rd16(0x9A5EU, (uint16_t)(0x81e)));
    acc = param_hw_table_get(mem_rd16(0x1F60U, 0x0030U), 0x17U, mem_rd16(0x9A5EU, (uint16_t)(0x820)), mem_rd16(0x9A5EU, (uint16_t)(0x822)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = trace_win_dispatch(0x4U, 0U, mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    return acc;
}

/* ============================================================================
 * 9A5E:02E6 (phys 0x9A8C6..0x9A91E, size=89B)
 * Executive command opcode 214 handler: Trace window & delayed sweep config (process)
 * ============================================================================ */
uint16_t exec_cmd_214_trace_win_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9A5EU;
    (void)msg_off; (void)msg_seg;
    acc = param_hw_table_get(mem_rd16(0x1F60U, 0x0030U), 0x12U, mem_rd16(0x9A5EU, (uint16_t)(0x81c)), mem_rd16(0x9A5EU, (uint16_t)(0x81e)));
    acc = param_hw_table_get(mem_rd16(0x1F60U, 0x0030U), 0x13U, mem_rd16(0x9A5EU, (uint16_t)(0x820)), mem_rd16(0x9A5EU, (uint16_t)(0x822)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = trace_win_dispatch(0x6U, 0x1U, mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    return acc;
}

/* ============================================================================
 * 9A5E:033F (phys 0x9A91F..0x9A93C, size=30B)
 * Executive command opcode 216 handler: Trace window & delayed sweep config (get_state)
 * ============================================================================ */
uint16_t exec_cmd_216_trace_win_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9A5EU;
    (void)msg_off; (void)msg_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = trace_win_dispatch(0x8U, 0U, mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    return acc;
}

/* ============================================================================
 * 9A5E:035D (phys 0x9A93D..0x9A994, size=88B)
 * Executive command opcode 218 handler: Trace window & delayed sweep config (process)
 * ============================================================================ */
uint16_t exec_cmd_218_trace_win_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9A5EU;
    (void)msg_off; (void)msg_seg;
    acc = param_hw_table_get(mem_rd16(0x1F60U, 0x0030U), 0xEU, mem_rd16(0x9A5EU, (uint16_t)(0x81c)), mem_rd16(0x9A5EU, (uint16_t)(0x81e)));
    acc = param_hw_table_get(mem_rd16(0x1F60U, 0x0030U), 0xFU, mem_rd16(0x9A5EU, (uint16_t)(0x820)), mem_rd16(0x9A5EU, (uint16_t)(0x822)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = trace_win_dispatch(0xAU, 0U, mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    return acc;
}

/* ============================================================================
 * 9A5E:03B5 (phys 0x9A995..0x9A9ED, size=89B)
 * Executive command opcode 220 handler: Trace window & delayed sweep config (process)
 * ============================================================================ */
uint16_t exec_cmd_220_trace_win_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9A5EU;
    (void)msg_off; (void)msg_seg;
    acc = param_hw_table_get(mem_rd16(0x1F60U, 0x0030U), 0x14U, mem_rd16(0x9A5EU, (uint16_t)(0x81c)), mem_rd16(0x9A5EU, (uint16_t)(0x81e)));
    acc = param_hw_table_get(mem_rd16(0x1F60U, 0x0030U), 0x15U, mem_rd16(0x9A5EU, (uint16_t)(0x820)), mem_rd16(0x9A5EU, (uint16_t)(0x822)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = trace_win_dispatch(0xCU, 0x1U, mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    return acc;
}

/* ============================================================================
 * 9A5E:040E (phys 0x9A9EE..0x9AA0B, size=30B)
 * Executive command opcode 229 handler: Trace window & delayed sweep config (get_state)
 * ============================================================================ */
uint16_t exec_cmd_229_trace_win_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9A5EU;
    (void)msg_off; (void)msg_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = trace_win_dispatch(0x14U, 0U, mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    return acc;
}

/* ============================================================================
 * 9A5E:042C (phys 0x9AA0C..0x9AA29, size=30B)
 * Executive command opcode 234 handler: Trace window & delayed sweep config (get_state)
 * ============================================================================ */
uint16_t exec_cmd_234_trace_win_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9A5EU;
    (void)msg_off; (void)msg_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = trace_win_dispatch(0xEU, 0U, mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    return acc;
}

/* ============================================================================
 * 9A5E:044A (phys 0x9AA2A..0x9AA72, size=73B)
 * Executive command opcode 239 handler: Trace window & delayed sweep config (process)
 * ============================================================================ */
uint16_t exec_cmd_239_trace_win_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9A5EU;
    (void)msg_off; (void)msg_seg; (void)src_reg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    src_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    acc = param_vertical_cfg_get(mem_rd16(0x1F60U, 0x0030U), 0xAU, frame_bp - 2, 0x1130U);
    if ((status) != (0x0U)) { goto L_047d; }
    acc = (uint16_t)(0x10U);
    goto L_0484;
L_047d:;
    acc = (uint16_t)(0x12U);
L_0484:;
    acc = trace_win_dispatch(acc, 0U, 0U);
    return acc;
}

/* ============================================================================
 * 9A5E:0493 (phys 0x9AA73..0x9ABA6, size=308B)
 * Executive command opcode 244 handler: Trace window & delayed sweep config (ipc_send)
 * ============================================================================ */
uint16_t exec_cmd_244_trace_win_ipc_send(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t attr_val = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t mode_val = 0U;
    uint16_t rec_off = 0U;
    uint16_t slot_idx = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9A5EU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)attr_val; (void)cur_val; (void)limit_val; (void)step_cnt; (void)tmp_val; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    src_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    acc = param_vertical_cfg_get(mem_rd16(0x1F60U, 0x0030U), 0x5U, frame_bp - 0x22, 0x1130U);
    fp_acc = (double)(int16_t)(chan_idx);
    cmp_lhs = (((double)(int16_t)(chan_idx)) < (mem_fpu_rd64_bits(mem_rd64(0x9A5EU, (uint16_t)(0x82a))))) ? 0U : ((((double)(int16_t)(chan_idx)) > (mem_fpu_rd64_bits(mem_rd64(0x9A5EU, (uint16_t)(0x82a))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) > (uint16_t)(cmp_rhs)) { goto L_04d1; }
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_04d1; }
    goto L_05c1;
L_04d1:;
    fp_acc = (double)(int16_t)(chan_idx);
    cmp_lhs = (((double)(int16_t)(chan_idx)) < (mem_fpu_rd64_bits(mem_rd64(0x9A5EU, (uint16_t)(0x832))))) ? 0U : ((((double)(int16_t)(chan_idx)) > (mem_fpu_rd64_bits(mem_rd64(0x9A5EU, (uint16_t)(0x832))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) < (uint16_t)(cmp_rhs)) { goto L_04e9; }
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) <= (int16_t)(cmp_rhs)) { goto L_04e9; }
    goto L_05c1;
L_04e9:;
    acc = scale_b_eval(0U, frame_bp - 4, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = param_scale_c_get(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0x1U, frame_bp - 6, 0x1130U);
    dst_reg = (uint16_t)(slot_idx);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9A5EU, (uint16_t)(0x824))));
    data_seg = (uint16_t)(mem_rd16(0x9A5EU, (uint16_t)(0x826)));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    mode_val = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))));
    acc = rom_fpu_load_i16(1U, src_reg);
    fp_acc = (fp_acc * (double)(int16_t)(mode_val));
    fp_acc = (fp_acc + (double)(int16_t)(chan_idx));
    chan_idx = (uint16_t)(int16_t)(fp_acc);
    acc = (uint16_t)(mem_rd16(0x264BU, 0x0010U));
    step_cnt = (uint16_t)(acc);
    attr_val = (uint16_t)(0x2FU);
    acc = (uint16_t)(mem_rd16(0x1F60U, 0x0030U));
    limit_val = (uint16_t)(acc);
    fp_acc = (double)(int16_t)(chan_idx);
    acc = rom_fpu_check_exception(0U);
    acc = step125_fpu_scale_3(0U, 0U, 0U, 0U);
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x10, 0x1130U, 0xAU, 0x1U);
    acc = rom_ipc_recv(5U, mem_rd16(0x264BU, 0x0010U), frame_bp - 0x1e, 0x1130U, 0xEU, 0x1U);
    acc = (uint16_t)(rec_off);
    acc = (uint16_t)((acc) | (flags));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_05c1; }
    acc = param_vertical_cfg_set(mem_rd16(0x1F60U, 0x0030U), 0x5U, frame_bp - 0x18, 0x1130U);
L_05c1:;
    return acc;
}

/* ============================================================================
 * 9A5E:05C7 (phys 0x9ABA7..0x9AC5D, size=183B)
 * Executive command opcode 249 handler: Trace window & delayed sweep config (fpu_compare)
 * ============================================================================ */
uint16_t exec_cmd_249_trace_win_fpu_compare(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9A5EU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)fp_acc; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    src_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    fp_acc = 1.0;
    dst_reg = (uint16_t)(0x0018U);
    data_seg = 0x1F60U;
    mem_fpu_wr32(0x1F60U, 0x0018U, (1.0));
    fp_acc = (double)(int16_t)(mem_rd16(0x9A5EU, (uint16_t)(0x83e)));
    dst_reg = (uint16_t)(0x001CU);
    data_seg = 0x1F60U;
    mem_fpu_wr32(0x1F60U, 0x001CU, ((double)(int16_t)(mem_rd16(0x9A5EU, (uint16_t)(0x83e)))));
    acc = param_vertical_cfg_get(mem_rd16(0x1F60U, 0x0030U), 0x6U, frame_bp - 2, 0x1130U);
    if ((int16_t)(status) > (int16_t)(0x1U)) { goto L_060e; }
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_0678; }
L_060e:;
    if ((int16_t)(status) < (int16_t)(0x7U)) { goto L_0618; }
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) > (int16_t)(cmp_rhs)) { goto L_0678; }
L_0618:;
    status = (uint16_t)((status) + (src_reg));
    dst_reg = (uint16_t)(0x0018U);
    data_seg = 0x1F60U;
    fp_acc = (double)(int16_t)(status);
    cmp_lhs = (((double)(int16_t)(status)) < (mem_fpu_rd32(0x1F60U, 0x0018U))) ? 0U : ((((double)(int16_t)(status)) > (mem_fpu_rd32(0x1F60U, 0x0018U))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_0635; }
    dst_reg = (uint16_t)(0x0018U);
    data_seg = 0x1F60U;
    goto L_064d;
L_0635:;
    dst_reg = (uint16_t)(0x001CU);
    data_seg = 0x1F60U;
    fp_acc = (double)(int16_t)(status);
    cmp_lhs = (((double)(int16_t)(status)) < (mem_fpu_rd32(0x1F60U, 0x001CU))) ? 0U : ((((double)(int16_t)(status)) > (mem_fpu_rd32(0x1F60U, 0x001CU))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_0660; }
    dst_reg = (uint16_t)(0x001CU);
    data_seg = 0x1F60U;
L_064d:;
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    status = (uint16_t)(acc);
L_0660:;
    acc = param_vertical_cfg_set(mem_rd16(0x1F60U, 0x0030U), 0x6U, frame_bp - 2, 0x1130U);
L_0678:;
    return acc;
}

/* ============================================================================
 * 9A5E:067E (phys 0x9AC5E..0x9ACAA, size=77B)
 * Executive command opcode 252 handler: Trace window & delayed sweep config (process)
 * ============================================================================ */
uint16_t exec_cmd_252_trace_win_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9A5EU;
    (void)msg_off; (void)msg_seg; (void)dst_reg; (void)data_seg;
    acc = param_vertical_cfg_get(mem_rd16(0x1F60U, 0x0030U), 0x8U, frame_bp - 2, 0x1130U);
    if ((status) != (0x0U)) { goto L_06b0; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(0x16U);
    goto L_06bc;
L_06b0:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(0x18U);
L_06bc:;
    acc = trace_win_dispatch(acc, 0U, 0U);
    return acc;
}

/* ============================================================================
 * 9A5E:06CB (phys 0x9ACAB..0x9AD8F, size=229B)
 * Executive command opcode 360 handler: Trace window & delayed sweep config (fpu_compare)
 * ============================================================================ */
uint16_t exec_cmd_360_trace_win_fpu_compare(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9A5EU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)fp_tmp;
    cur_val = (uint16_t)(0x0U);
    acc = vertical_cfg_get_state();
    status = (uint16_t)(acc);
    acc = param_vertical_cfg_get(status, 0x1CU, frame_bp - 6, 0x1130U);
    if ((mem_rd16(0x265EU, 0x01CAU)) != (0x0U)) { goto L_0753; }
L_0700:;
    if ((int16_t)(cur_val) >= (int16_t)(0x24U)) { goto L_0723; }
    dst_reg = (uint16_t)(cur_val);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(0x9A5EU, (uint16_t)(dst_reg + 0x894)));
    cmp_lhs = ((mem_fpu_rd32_bits(mem_rd32(0x9A5EU, (uint16_t)(dst_reg + 0x894)))) < ((double)(int16_t)(slot_idx))) ? 0U : (((mem_fpu_rd32_bits(mem_rd32(0x9A5EU, (uint16_t)(dst_reg + 0x894)))) > ((double)(int16_t)(slot_idx))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_0723; }
    cur_val = (uint16_t)((cur_val) + 1U);
    goto L_0700;
L_0723:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    cur_val = (uint16_t)((cur_val) + (acc));
    if ((int16_t)(cur_val) <= (int16_t)(0x24U)) { goto L_0739; }
    cur_val = (uint16_t)(0x24U);
    goto L_0744;
L_0739:;
    if ((int16_t)(cur_val) >= (int16_t)(0x0U)) { goto L_0744; }
    cur_val = (uint16_t)(0x0U);
L_0744:;
    dst_reg = (uint16_t)(cur_val);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(0x9A5EU, (uint16_t)(dst_reg + 0x894)));
    goto L_0792;
L_0753:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    fp_acc = ((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8))) + (double)(int16_t)(slot_idx));
    slot_idx = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(slot_idx);
    cmp_lhs = (((double)(int16_t)(slot_idx)) < (mem_fpu_rd64_bits(mem_rd64(0x9A5EU, (uint16_t)(0x844))))) ? 0U : ((((double)(int16_t)(slot_idx)) > (mem_fpu_rd64_bits(mem_rd64(0x9A5EU, (uint16_t)(0x844))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_077b; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x9A5EU, (uint16_t)(0x844)));
    goto L_0792;
L_077b:;
    fp_acc = (double)(int16_t)(slot_idx);
    cmp_lhs = (((double)(int16_t)(slot_idx)) < (mem_fpu_rd64_bits(mem_rd64(0x9A5EU, (uint16_t)(0x84c))))) ? 0U : ((((double)(int16_t)(slot_idx)) > (mem_fpu_rd64_bits(mem_rd64(0x9A5EU, (uint16_t)(0x84c))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_0796; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x9A5EU, (uint16_t)(0x84c)));
L_0792:;
    slot_idx = (uint16_t)(int16_t)(fp_acc);
L_0796:;
    acc = param_vertical_cfg_set(status, 0x1CU, frame_bp - 6, 0x1130U);
    return acc;
}

/* ============================================================================
 * 9A5E:07B0 (phys 0x9AD90..0x9ADF6, size=103B)
 * Executive command opcode 361 handler: Trace window & delayed sweep config (fpu_scale)
 * ============================================================================ */
uint16_t exec_cmd_361_trace_win_fpu_scale(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9A5EU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)fp_tmp;
    acc = vertical_cfg_get_state();
    status = (uint16_t)(acc);
    acc = param_vertical_cfg_get(status, 0x22U, frame_bp - 6, 0x1130U);
    src_reg = (uint16_t)(mem_rd16(0x265EU, 0x01CEU));
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    fp_acc = ((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8))) * mem_fpu_rd32_bits(mem_rd32(0x9A5EU, (uint16_t)(src_reg + 0x888))));
    cur_val = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(cur_val);
    fp_acc = ((double)(int16_t)(cur_val) + (double)(int16_t)(slot_idx));
    slot_idx = (uint16_t)(int16_t)(fp_acc);
    acc = wfm_alu_fpu_compare(status, 0U, frame_bp - 6, 0x1130U);
    return acc;
}

/* ============================================================================
 * 9A5E:08F6 (phys 0x9AED6..0x9AF07, size=50B)
 * Trace window & delayed sweep config: eval
 * ============================================================================ */
uint16_t trace_win_eval(void)
{
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, stack_sp = 0U, data_seg = 0x9A5EU;
    acc = (uint16_t)((acc) - 1U);
    base_reg = (uint16_t)((base_reg) + 1U);
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg))) + ((uint8_t)(acc & 0xFFU))));
    (void)int_disable();
    base_reg = (uint16_t)((base_reg) + 1U);
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg))) + ((uint8_t)(acc & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg))) + ((uint8_t)(acc & 0xFFU))));
    (void)int_disable();
    stack_sp = (uint16_t)((stack_sp) + 1U);
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg - 0x64), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg - 0x64))) + ((uint8_t)(acc & 0xFFU))));
    frame_bp = (uint16_t)((frame_bp) + 1U);
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg + 0x1c), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg + 0x1c))) + ((uint8_t)(acc & 0xFFU))));
    src_reg = (uint16_t)((src_reg) + 1U);
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg - 0x64), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg - 0x64))) + ((uint8_t)(acc & 0xFFU))));
    src_reg = (uint16_t)((src_reg) + 1U);
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg + 0x43), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg + 0x43))) + ((uint8_t)(data_reg & 0xFFU))));
    dst_reg = (uint16_t)((dst_reg) + 1U);
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg - 0x3d), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg - 0x3d))) + ((uint8_t)(data_reg & 0xFFU))));
    dst_reg = (uint16_t)((dst_reg) + 1U);
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg + 0x43), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg + 0x43))) + ((uint8_t)(data_reg & 0xFFU))));
    acc = (uint16_t)((acc) - 1U);
    mem_wr8(data_seg, (uint16_t)(src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(src_reg))) + ((uint8_t)((acc >> 8) & 0xFFU))));
    acc = (uint16_t)((acc) - 1U);
    mem_wr8(data_seg, (uint16_t)(src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(src_reg))) + ((uint8_t)((acc >> 8) & 0xFFU))));
    return acc;
}

/* ============================================================================
 * 9AF1:0000 (phys 0x9AF10..0x9AFB3, size=164B)
 * Trace averaging & envelope config: init_fields
 * ============================================================================ */
uint16_t trace_avg_init_fields(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0x9AF1U, ext_seg = 0x9AF1U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)slot_idx;
    acc = (uint16_t)(wfm_id);
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_001a; }
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)(0U - (acc));
    wfm_id = (uint16_t)(acc);
L_001a:;
    status = (uint16_t)(0x0U);
L_001f:;
    dst_reg = (uint16_t)(status);
    status = (uint16_t)((status) + 1U);
    dst_reg = (uint16_t)((dst_reg) + (buf_off));
    data_seg = (uint16_t)(buf_seg);
    acc = (uint16_t)(wfm_id);
    { int16_t divisor = (int16_t)(mem_rd16(0x9AF1U, (uint16_t)(0x5c4))); if (divisor != 0) { int32_t numer = ((int32_t)(int16_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    acc = (uint16_t)(data_reg);
    acc = (uint16_t)((acc) + (0x30U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)((uint8_t)(acc & 0xFFU)));
    acc = (uint16_t)(wfm_id);
    { int16_t divisor = (int16_t)(mem_rd16(0x9AF1U, (uint16_t)(0x5c4))); if (divisor != 0) { int32_t numer = ((int32_t)(int16_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    wfm_id = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) > (int16_t)(cmp_rhs)) { goto L_001f; }
    dst_reg = (uint16_t)(status);
    dst_reg = (uint16_t)((dst_reg) + (buf_off));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    tmp_val = (uint16_t)(0x0U);
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) - 1U);
    limit_val = (uint16_t)(acc);
L_0060:;
    acc = (uint16_t)(tmp_val);
    if ((int16_t)(acc) >= (int16_t)(limit_val)) { goto L_009e; }
    dst_reg = (uint16_t)(tmp_val);
    dst_reg = (uint16_t)((dst_reg) + (buf_off));
    data_seg = (uint16_t)(buf_seg);
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) & 0xFFU));
    cur_val = (uint16_t)(acc);
    dst_reg = (uint16_t)(tmp_val);
    dst_reg = (uint16_t)((dst_reg) + (buf_off));
    src_reg = (uint16_t)(limit_val);
    src_reg = (uint16_t)((src_reg) + (buf_off));
    ext_seg = (uint16_t)(buf_seg);
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(ext_seg, (uint16_t)(src_reg))) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)((uint8_t)(acc & 0xFFU)));
    dst_reg = (uint16_t)(limit_val);
    dst_reg = (uint16_t)((dst_reg) + (buf_off));
    acc = (uint16_t)(cur_val);
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)((uint8_t)(acc & 0xFFU)));
    tmp_val = (uint16_t)((tmp_val) + 1U);
    limit_val = (uint16_t)((limit_val) - 1U);
    goto L_0060;
L_009e:;
    return acc;
}

/* ============================================================================
 * 9AF1:00A4 (phys 0x9AFB4..0x9B03B, size=136B)
 * Trace averaging & envelope config: get_state
 * ============================================================================ */
uint16_t trace_avg_get_state(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt)
{
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9AF1U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    acc = (uint16_t)(wfm_id);
    base_reg = (uint16_t)(0xC0U);
    cnt_reg = (uint16_t)(0x5U);
L_00b5:;
    base_reg = (uint16_t)((base_reg) + 1U);
    base_reg = (uint16_t)((base_reg) + 1U);
    cmp_lhs = (uint16_t)(acc); cmp_rhs = (uint16_t)(mem_rd16(0x9AF1U, (uint16_t)(base_reg)));
    if (--cnt_reg != 0U) { goto L_00b5; }
    if ((cmp_lhs) != (cmp_rhs)) { goto L_00fc; }
    mem_wr16(data_seg, (uint16_t)(base_reg), (uint16_t)((mem_rd16(data_seg, (uint16_t)(base_reg))) + 1U));
    mem_wr8(data_seg, (uint16_t)(base_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg))) + ((uint8_t)((acc >> 8) & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(base_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg))) + ((uint8_t)(acc & 0xFFU))));
    data_reg = (uint16_t)((data_reg & 0x00FFU) | (((uint16_t)(((uint8_t)((data_reg >> 8) & 0xFFU)) + ((uint8_t)(data_reg & 0xFFU))) & 0xFFU) << 8));
    data_reg = (uint16_t)((data_reg & 0x00FFU) | (((uint16_t)(((uint8_t)((data_reg >> 8) & 0xFFU)) + ((uint8_t)(base_reg & 0xFFU))) & 0xFFU) << 8));
    data_reg = (uint16_t)((data_reg & 0x00FFU) | (((uint16_t)(((uint8_t)((data_reg >> 8) & 0xFFU)) + ((uint8_t)((acc >> 8) & 0xFFU))) & 0xFFU) << 8));
    data_reg = (uint16_t)((data_reg & 0x00FFU) | (((uint16_t)(((uint8_t)((data_reg >> 8) & 0xFFU)) + ((uint8_t)((cnt_reg >> 8) & 0xFFU))) & 0xFFU) << 8));
    data_reg = (uint16_t)((data_reg & 0x00FFU) | (((uint16_t)(((uint8_t)((data_reg >> 8) & 0xFFU)) + ((uint8_t)((data_reg >> 8) & 0xFFU))) & 0xFFU) << 8));
    cnt_reg = (uint16_t)((cnt_reg & 0x00FFU) | (((uint16_t)(((uint8_t)((cnt_reg >> 8) & 0xFFU)) + ((uint8_t)(acc & 0xFFU))) & 0xFFU) << 8));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x4DU));
    goto L_00fc;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x41U));
    goto L_00fc;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x42U));
    goto L_00fc;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x43U));
    goto L_00fc;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x44U));
L_00fc:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 1), (uint8_t)(0x0U));
    acc = trace_avg_init_fields(buf_off, frame_bp - 4, 0x1130U);
    acc = rom_sub_F98B_0000(4U, buf_seg, sample_cnt, frame_bp - 4, 0x1130U);
    return acc;
}

/* ============================================================================
 * 9AF1:012C (phys 0x9B03C..0x9B098, size=93B)
 * Trace averaging & envelope config: process
 * ============================================================================ */
uint16_t trace_avg_process(void)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)cur_val;
    cur_val = (uint16_t)(0x0U);
    acc = param_tdr_units_get(0U, 0x4U, frame_bp - 8, 0x1130U);
    acc = param_tdr_units_set(0U, 0x4U, frame_bp - 6, 0x1130U);
    acc = exec_cmd_084_cursor_mgr_dispatch(slot_idx, status);
    acc = param_tdr_units_set(0U, 0x4U, frame_bp - 8, 0x1130U);
    return acc;
}

/* ============================================================================
 * 9AF1:0189 (phys 0x9B099..0x9B1E6, size=334B)
 * Trace averaging & envelope config: coord
 * ============================================================================ */
uint16_t trace_avg_coord(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t attr_val = 0U;
    uint16_t chan_idx = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)chan_idx; (void)mode_val; (void)range_hi; (void)range_lo; (void)rec_seg; (void)tmp_val;
    acc = (uint16_t)(buf_off);
    acc = (uint16_t)((acc) + (wfm_id));
    slot_idx = (uint16_t)(acc);
    acc = trace_avg_get_state(wfm_id, buf_off, frame_bp - 8, 0x1130U);
    flags = (uint16_t)(0x1U);
    tmp_val = (uint16_t)(0x0U);
    step_cnt = (uint16_t)(0x0U);
    rec_seg = (uint16_t)(0x0U);
    acc = call_bank1_api(0xA4ABU, 0x02BFU, 0U, 0U, 0U, 0U); /* exec_suppress_reply */
L_01c6:;
    if ((step_cnt) != (0x0U)) { goto L_0229; }
    acc = trace_state_dispatch(0U, frame_bp - 8, 0x1130U, frame_bp - 0xa, 0x1130U);
    limit_val = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_0229; }
    acc = param_trace_desc_get(limit_val, 0x1U, frame_bp - 0x10, 0x1130U);
    if ((attr_val) == (0x0U)) { goto L_0208; }
    if ((attr_val) != (0x3U)) { goto L_01c6; }
L_0208:;
    acc = param_trace_state_get(limit_val, 0x3U, frame_bp - 0x12, 0x1130U);
    if ((flags) != (0x0U)) { goto L_01c6; }
    step_cnt = (uint16_t)(0x1U);
    goto L_01c6;
L_0229:;
    if ((step_cnt) != (0x0U)) { goto L_02a9; }
    acc = (uint16_t)(frame_bp - 8);
    data_reg = (uint16_t)(0x1130U);
    mode_val = (uint16_t)(acc);
    chan_idx = (uint16_t)(data_reg);
    status = (uint16_t)(0x0U);
L_023f:;
    acc = param_wfm_attr_get(status, 0x1U, frame_bp - 0x14, 0x1130U);
    status = (uint16_t)((status) + 1U);
    if ((rec_off) == (0x1U)) { goto L_0279; }
    if ((status) != (0x8U)) { goto L_023f; }
    acc = rom_report_instrument_error(5U, 0x39U, acc, 0U, acc, 0xFFFFU);
    goto L_02d1;
L_0279:;
    acc = param_vertical_cfg_set(slot_idx, 0x7U, frame_bp - 0x16, 0x1130U);
    acc = call_bank1_api(0xA4ABU, 0x02BFU, 0U, 0U, 0U, 0U); /* exec_suppress_reply */
    acc = (uint16_t)(status);
    range_lo = (uint16_t)(acc);
    range_hi = (uint16_t)(0x1U);
    acc = exec_cmd_011_meas_db_get_state(frame_bp - 0x38, 0x1130U);
    goto L_02ce;
L_02a9:;
    acc = param_vertical_cfg_set(slot_idx, 0x7U, frame_bp - 0x16, 0x1130U);
    acc = (uint16_t)(limit_val);
    acc = (uint16_t)((acc) + 1U);
    range_lo = (uint16_t)(acc);
    acc = exec_cmd_056_meas_db_coord(frame_bp - 0x38, 0x1130U);
L_02ce:;
L_02d1:;
    return acc;
}

/* ============================================================================
 * 9AF1:02D7 (phys 0x9B1E7..0x9B1FF, size=25B)
 * Trace averaging & envelope config: get_state
 * ============================================================================ */
uint16_t trace_avg_get_state_2(void)
{
    uint16_t acc = 0U, frame_bp = 0U;
    acc = param_inst_master_get(0U, 0x29U, frame_bp - 4, 0x1130U);
    return acc;
}

/* ============================================================================
 * 9B20:0000 (phys 0x9B200..0x9B243, size=68B)
 * Trace remote serial state: process
 * ============================================================================ */
uint16_t trace_rs232_process(void)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)cur_val; (void)cmp_lhs; (void)cmp_rhs;
    if ((slot_idx) == (0x3U)) { goto L_001b; }
    cur_val = (uint16_t)(0x3U);
    acc = exec_cmd_327_dsp_env_coord(frame_bp - 0x26, 0x1130U);
L_001b:;
    acc = param_inst_master_get(0U, 0x2DU, frame_bp - 2, 0x1130U);
    cmp_lhs = (uint16_t)(status); cmp_rhs = (uint16_t)(0x0U);
    cur_val = (uint16_t)(0x0U);
    acc = exec_cmd_313_dsp_peak_coord(frame_bp - 0x26, 0x1130U);
    return acc;
}

/* ============================================================================
 * 9B20:0044 (phys 0x9B244..0x9B24C, size=9B)
 * Trace remote serial state: get_state
 * ============================================================================ */
uint16_t trace_rs232_get_state(void)
{
    uint16_t acc = 0U;
    return acc;
}

/* ============================================================================
 * 9AF1:033D (phys 0x9B24D..0x9B297, size=75B)
 * Executive command opcode 346 handler: Trace averaging & envelope config (coord)
 * ============================================================================ */
uint16_t exec_cmd_346_trace_avg_coord(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9AF1U;
    (void)msg_off; (void)msg_seg; (void)status;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    cur_val = (uint16_t)(acc);
    status = (uint16_t)(0x0U);
    acc = param_cursor_pos_set(acc, 0U, frame_bp - 2, 0x1130U);
    acc = trace_avg_coord(slot_idx, cur_val);
    acc = trace_avg_process();
    acc = trace_avg_get_state_2();
    return acc;
}

/* ============================================================================
 * 9AF1:0388 (phys 0x9B298..0x9B3B9, size=290B)
 * Executive command opcode 347 handler: Trace averaging & envelope config (fpu_compare)
 * ============================================================================ */
uint16_t exec_cmd_347_trace_avg_fpu_compare(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9AF1U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)attr_val; (void)limit_val; (void)fp_acc; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    step_cnt = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    cur_val = (uint16_t)(acc);
    if (((cur_val) & (0x1U)) == (0U)) { goto L_03ac; }
    acc = (uint16_t)((acc) + 1U);
    tmp_val = (uint16_t)(acc);
    goto L_03b5;
L_03ac:;
    acc = (uint16_t)(cur_val);
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)((cur_val) - 1U);
L_03b5:;
    limit_val = (uint16_t)(0x0U);
    acc = param_cursor_pos_set(acc, 0U, frame_bp - 0xe, 0x1130U);
    acc = trace_avg_coord(step_cnt, cur_val);
    attr_val = (uint16_t)(0x0U);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((acc) + (step_cnt));
    acc = param_vertical_cfg_set(acc, 0x8U, frame_bp - 0x12, 0x1130U);
    acc = trace_avg_process();
    acc = trace_avg_coord(step_cnt, tmp_val);
    attr_val = (uint16_t)(0x1U);
    acc = (uint16_t)(tmp_val);
    acc = (uint16_t)((acc) + (step_cnt));
    acc = param_vertical_cfg_set(acc, 0x8U, frame_bp - 0x12, 0x1130U);
    acc = trace_avg_process();
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((acc) + (step_cnt));
    acc = param_vertical_cfg_get(acc, 0x1U, frame_bp - 4, 0x1130U);
    acc = (uint16_t)(tmp_val);
    acc = (uint16_t)((acc) + (step_cnt));
    acc = param_vertical_cfg_get(acc, 0x1U, frame_bp - 8, 0x1130U);
    fp_acc = (double)(int16_t)(status);
    cmp_lhs = (((double)(int16_t)(status)) < ((double)(int16_t)(slot_idx))) ? 0U : ((((double)(int16_t)(status)) > ((double)(int16_t)(slot_idx))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_0478; }
    acc = (uint16_t)(tmp_val);
    goto L_0493;
L_0478:;
    fp_acc = (double)(int16_t)(status);
    cmp_lhs = (((double)(int16_t)(status)) < ((double)(int16_t)(slot_idx))) ? 0U : ((((double)(int16_t)(status)) > ((double)(int16_t)(slot_idx))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_049f; }
    acc = (uint16_t)(cur_val);
L_0493:;
    acc = (uint16_t)((acc) + (step_cnt));
    acc = param_vertical_cfg_set(acc, 0U, 0U, 0U);
L_049f:;
    acc = trace_avg_get_state_2();
    return acc;
}

/* ============================================================================
 * 9AF1:04AA (phys 0x9B3BA..0x9B4D3, size=282B)
 * Executive command opcode 348 handler: Trace averaging & envelope config (coord)
 * ============================================================================ */
uint16_t exec_cmd_348_trace_avg_coord(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9AF1U;
    (void)msg_off; (void)cur_val; (void)data_reg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    tmp_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    status = (uint16_t)(acc);
    limit_val = (uint16_t)(0x1U);
    acc = (uint16_t)(tmp_val);
    acc = (uint16_t)((acc) + (status));
    acc = param_vertical_cfg_set(acc, 0x7U, frame_bp - 0xa, 0x1130U);
    if (((status) & (0x1U)) == (0U)) { goto L_04ea; }
    status = (uint16_t)((status) + 1U);
    goto L_04ed;
L_04ea:;
    status = (uint16_t)((status) - 1U);
L_04ed:;
    acc = (uint16_t)(tmp_val);
    acc = (uint16_t)((acc) + (status));
    { uint32_t prod = (uint32_t)acc * (uint32_t)(mem_rd16(0x9AF1U, (uint16_t)(0x5ca))); acc = (uint16_t)prod; data_reg = (uint16_t)(prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9AF1U, (uint16_t)(0x5c6))));
    data_seg = (uint16_t)(mem_rd16(0x9AF1U, (uint16_t)(0x5c8)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0xC00U)) == (0U)) { goto L_0522; }
    acc = (uint16_t)(tmp_val);
    acc = (uint16_t)((acc) + (status));
    acc = param_vertical_cfg_set(acc, 0x7U, frame_bp - 0xa, 0x1130U);
L_0522:;
    slot_idx = (uint16_t)(0x0U);
L_0527:;
    if ((int16_t)(slot_idx) >= (int16_t)(0x88U)) { goto L_0567; }
    acc = (uint16_t)(slot_idx);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9AF1U, (uint16_t)(0x5ca))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9AF1U, (uint16_t)(0x5c6))));
    data_seg = (uint16_t)(mem_rd16(0x9AF1U, (uint16_t)(0x5c8)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0xC00U)) == (0U)) { goto L_0562; }
    acc = param_vertical_cfg_get(slot_idx, 0x7U, frame_bp - 0xa, 0x1130U);
    if ((limit_val) == (0x0U)) { goto L_05be; }
L_0562:;
    slot_idx = (uint16_t)((slot_idx) + 1U);
    goto L_0527;
L_0567:;
    cur_val = (uint16_t)(0x1U);
    acc = param_cursor_pos_set(acc, 0U, frame_bp - 6, 0x1130U);
    cur_val = (uint16_t)(0x0U);
    acc = param_cursor_pos_set(0U, 0x5U, frame_bp - 6, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(0x2U));
    acc = exec_cmd_327_dsp_env_coord(dst_reg, msg_seg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(0x1U));
    acc = exec_cmd_313_dsp_peak_coord(dst_reg, msg_seg);
L_05be:;
    return acc;
}

/* ============================================================================
 * 9B4E:0000 (phys 0x9B4E0..0x9B61A, size=315B)
 * Parameter DB Class 0 (trace_base) GET handler
 * ============================================================================ */
uint16_t param_trace_base_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9B4EU, ext_seg = 0x9B4EU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)val_off; (void)val_seg;
    acc = trace_base_eval(attr_id, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_001f; }
    goto L_0135;
L_001f:;
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x11U)) { goto L_002a; }
    goto L_0135;
L_002a:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0057;
    case 1U: goto L_0063;
    case 2U: goto L_0070;
    case 3U: goto L_007d;
    case 4U: goto L_0090;
    case 5U: goto L_009d;
    case 6U: goto L_00aa;
    case 7U: goto L_00bd;
    case 8U: goto L_00c9;
    case 9U: goto L_00d5;
    case 10U: goto L_00e1;
    case 11U: goto L_00ed;
    case 12U: goto L_0135;
    case 13U: goto L_00f9;
    case 14U: goto L_0105;
    case 15U: goto L_0111;
    case 16U: goto L_011d;
    case 17U: goto L_0129;
    default: break;
    }
L_0057:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    goto L_0133;
L_0063:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)));
    goto L_0133;
L_0070:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 4)));
    goto L_0133;
L_007d:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    acc = (uint16_t)((acc) + (mem_rd16(ext_seg, (uint16_t)(src_reg + 4))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    goto L_0133;
L_0090:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 6)));
    goto L_0133;
L_009d:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 8)));
    goto L_0133;
L_00aa:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x12)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
    goto L_0135;
L_00bd:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xe)));
    goto L_0133;
L_00c9:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xc)));
    goto L_0133;
L_00d5:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x14)));
    goto L_0133;
L_00e1:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x16)));
    goto L_0133;
L_00ed:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xa)));
    goto L_0133;
L_00f9:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x18)));
    goto L_0133;
L_0105:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x1a)));
    goto L_0133;
L_0111:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x1c)));
    goto L_0133;
L_011d:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x1e)));
    goto L_0133;
L_0129:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x20)));
L_0133:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
L_0135:;
    return acc;
}

/* ============================================================================
 * 9B4E:013B (phys 0x9B61B..0x9B67F, size=101B)
 * Trace base parameter class (Class 0): dispatch (jump-table dispatch)
 * ============================================================================ */
uint16_t trace_base_dispatch(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9B4EU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)buf_seg; (void)sample_cnt;
    acc = trace_base_eval(wfm_id, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_019a; }
    acc = (uint16_t)(buf_off);
    acc = (uint16_t)((acc) - (0x4U));
    if ((uint16_t)(acc) > (uint16_t)(0x3U)) { goto L_019a; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0189;
    case 1U: goto L_019a;
    case 2U: goto L_017e;
    case 3U: goto L_0173;
    default: break;
    }
L_0173:;
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    acc = (uint16_t)((acc) + (0xEU));
    goto L_0192;
L_017e:;
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    acc = (uint16_t)((acc) + (0x10U));
    goto L_0192;
L_0189:;
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    acc = (uint16_t)((acc) + (0x6U));
L_0192:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
L_019a:;
    return acc;
}

/* ============================================================================
 * 9B4E:01A0 (phys 0x9B680..0x9B7E7, size=360B)
 * Parameter DB Class 0 (trace_base) SET handler
 * ============================================================================ */
uint16_t param_trace_base_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9B4EU, ext_seg = 0x9B4EU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)val_off; (void)val_seg;
    acc = trace_base_eval(attr_id, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_01bf; }
    goto L_0302;
L_01bf:;
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x11U)) { goto L_01ca; }
    goto L_0302;
L_01ca:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_01f7;
    case 1U: goto L_0205;
    case 2U: goto L_0214;
    case 3U: goto L_0302;
    case 4U: goto L_0223;
    case 5U: goto L_0232;
    case 6U: goto L_0302;
    case 7U: goto L_0241;
    case 8U: goto L_026b;
    case 9U: goto L_027a;
    case 10U: goto L_0288;
    case 11U: goto L_0296;
    case 12U: goto L_02a4;
    case 13U: goto L_02be;
    case 14U: goto L_02cc;
    case 15U: goto L_02da;
    case 16U: goto L_02e8;
    case 17U: goto L_02f6;
    default: break;
    }
L_01f7:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_0302;
L_0205:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(acc));
    goto L_0302;
L_0214:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(acc));
    goto L_0302;
L_0223:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(acc));
    goto L_0302;
L_0232:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(acc));
    goto L_0302;
L_0241:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xe), (uint16_t)(acc));
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe))) >= (int16_t)(0x0U)) { goto L_0256; }
    goto L_0302;
L_0256:;
    acc = rom_sub_F117_05CB(1U, acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x12), (uint16_t)(data_reg));
    goto L_0302;
L_026b:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(acc));
    goto L_0302;
L_027a:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x14), (uint16_t)(acc));
    goto L_0302;
L_0288:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x16), (uint16_t)(acc));
    goto L_0302;
L_0296:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(acc));
    goto L_0302;
L_02a4:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = rom_sub_F7DA_0028(4U, mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10)), mem_rd16(data_seg, (uint16_t)(dst_reg + 0x12)), mem_rd16(data_seg, (uint16_t)(dst_reg + 6)), 0x8000U);
    goto L_0302;
L_02be:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x18), (uint16_t)(acc));
    goto L_0302;
L_02cc:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1a), (uint16_t)(acc));
    goto L_0302;
L_02da:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1c), (uint16_t)(acc));
    goto L_0302;
L_02e8:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1e), (uint16_t)(acc));
    goto L_0302;
L_02f6:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x20), (uint16_t)(acc));
L_0302:;
    return acc;
}

/* ============================================================================
 * 9B4E:0308 (phys 0x9B7E8..0x9B831, size=74B)
 * Trace base parameter class (Class 0): eval
 * ============================================================================ */
uint16_t trace_base_eval(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9B4EU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)buf_off; (void)buf_seg;
    src_reg = (uint16_t)(wfm_id);
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_034c; }
    if ((int16_t)(src_reg) > (int16_t)(0xCU)) { goto L_034c; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9B4EU, (uint16_t)(0x7e8))));
    data_seg = (uint16_t)(mem_rd16(0x9B4EU, (uint16_t)(0x7ea)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0x1U)) { goto L_034c; }
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9B4EU, (uint16_t)(0x7f0))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0x9B4EU, (uint16_t)(0x7ec))));
    data_reg = (uint16_t)(mem_rd16(0x9B4EU, (uint16_t)(0x7ee)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
    acc = (uint16_t)(0x1U);
    goto L_034e;
L_034c:;
    acc = (uint16_t)((acc) - (acc));
L_034e:;
    return acc;
}

/* ============================================================================
 * 9B4E:0352 (phys 0x9B832..0x9B8C9, size=152B)
 * Trace base parameter class (Class 0): process
 * ============================================================================ */
uint16_t trace_base_process(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9B4EU, ext_seg = 0x9B4EU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)scale_idx;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    src_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((int16_t)(src_reg) >= (int16_t)(0xCU)) { goto L_03da; }
    acc = trace_base_eval(src_reg, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    acc = (uint16_t)(wfm_id);
    base_reg = (uint16_t)(0x38AU);
    cnt_reg = (uint16_t)(0x3U);
L_037f:;
    base_reg = (uint16_t)((base_reg) + 1U);
    base_reg = (uint16_t)((base_reg) + 1U);
    cmp_lhs = (uint16_t)(acc); cmp_rhs = (uint16_t)(mem_rd16(0x9B4EU, (uint16_t)(base_reg)));
    if (--cnt_reg != 0U) { goto L_037f; }
    if ((cmp_lhs) != (cmp_rhs)) { goto L_03da; }
    acc = (uint16_t)((acc) + (mem_rd16(data_seg, (uint16_t)(base_reg + src_reg))));
    mem_wr16(data_seg, (uint16_t)(base_reg + src_reg), (uint16_t)((mem_rd16(data_seg, (uint16_t)(base_reg + src_reg))) | (acc)));
    acc = (uint16_t)((acc) | (0xC000U));
    base_reg = (uint16_t)((base_reg) + (mem_rd16(0x1130U, (uint16_t)(frame_bp + dst_reg - 0x4afd))));
    acc = (uint16_t)((acc) + (cur_val));
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x14)));
L_03a4:;
    cmp_lhs = (uint16_t)(acc); cmp_rhs = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
L_03a7:;
    acc = (uint16_t)(src_reg);
    acc = (uint16_t)((acc) + 1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = (uint16_t)(src_reg);
    goto L_03e4;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    goto L_03a4;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    slot_idx = (uint16_t)(acc);
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    acc = (uint16_t)((acc) + (mem_rd16(ext_seg, (uint16_t)(base_reg + 4))));
    cmp_lhs = (uint16_t)(acc); cmp_rhs = (uint16_t)(slot_idx);
    goto L_03a7;
L_03da:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    acc = (uint16_t)(0xFFFFU);
L_03e4:;
    return acc;
}

/* ============================================================================
 * 9B4E:03EA (phys 0x9B8CA..0x9B8F3, size=42B)
 * Trace base parameter class (Class 0): set_state
 * ============================================================================ */
uint16_t trace_base_set_state(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0x9B4EU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)status; (void)cmp_lhs; (void)cmp_rhs;
    status = (uint16_t)(0xFFFFU);
    src_reg = (uint16_t)((src_reg) - (src_reg));
    if ((int16_t)(src_reg) < (int16_t)(0xCU)) { goto L_0401; }
L_0401:;
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9B4EU, (uint16_t)(0x7e8))));
    data_seg = (uint16_t)(mem_rd16(0x9B4EU, (uint16_t)(0x7ea)));
    cmp_lhs = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg))); cmp_rhs = (uint16_t)(0x0U);
    return acc;
}

/* ============================================================================
 * 9B8B:0044 (phys 0x9B8F4..0x9B978, size=133B)
 * Trace remote GPIB state: process
 * ============================================================================ */
uint16_t trace_gpib_process(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9B8BU;
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9B8BU, (uint16_t)(0x7e8))));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x1U));
    status = (uint16_t)(src_reg);
    acc = trace_base_eval(src_reg, frame_bp - 6, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    acc = (uint16_t)(status);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0xFFFDU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(0xFFFFU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(0x400U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xe), (uint16_t)(0xFFFFU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x12), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x14), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x16), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(0x1U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x18), (uint16_t)(0x1U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1a), (uint16_t)(0xFFFFU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1c), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1e), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x20), (uint16_t)(0x0U));
    goto L_00c0;
    src_reg = (uint16_t)((src_reg) + 1U);
L_00c0:;
    acc = (uint16_t)(status);
    return acc;
}

/* ============================================================================
 * 9B4E:0499 (phys 0x9B979..0x9B9B6, size=62B)
 * Trace base parameter class (Class 0): eval
 * ============================================================================ */
uint16_t trace_base_eval_2(uint16_t wfm_id)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0x9B4EU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    src_reg = (uint16_t)(wfm_id);
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_04ce; }
    if ((int16_t)(src_reg) >= (int16_t)(0xCU)) { goto L_04ce; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9B4EU, (uint16_t)(0x7e8))));
    data_seg = (uint16_t)(mem_rd16(0x9B4EU, (uint16_t)(0x7ea)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0x1U)) { goto L_04ce; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9B4EU, (uint16_t)(0x7e8))));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    goto L_04d1;
L_04ce:;
    src_reg = (uint16_t)(0xFFFFU);
L_04d1:;
    acc = (uint16_t)(src_reg);
    return acc;
}

/* ============================================================================
 * 9B4E:04D7 (phys 0x9B9B7..0x9BA18, size=98B)
 * Trace base parameter class (Class 0): eval
 * ============================================================================ */
uint16_t trace_base_eval_3(void)
{
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0x9B4EU;
    (void)data_reg;
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_04de:;
    if ((int16_t)(src_reg) >= (int16_t)(0xCU)) { goto L_04f8; }
    base_reg = (uint16_t)(src_reg);
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x1U) & 15U)));
    base_reg = (uint16_t)((base_reg) + (mem_rd16(0x9B4EU, (uint16_t)(0x7e8))));
    data_seg = (uint16_t)(mem_rd16(0x9B4EU, (uint16_t)(0x7ea)));
    mem_wr16(data_seg, (uint16_t)(base_reg), (uint16_t)(0x0U));
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_04de;
L_04f8:;
    mem_wr16(0x1F64U, 0x01D2U, (uint16_t)(0x1U));
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_0504:;
    if ((int16_t)(src_reg) >= (int16_t)(0x8U)) { goto L_0535; }
    dst_reg = (uint16_t)((dst_reg) - (dst_reg));
L_050b:;
    if ((int16_t)(dst_reg) >= (int16_t)(0xCU)) { goto L_0532; }
    acc = (uint16_t)(dst_reg);
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9B4EU, (uint16_t)(0x7f6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    base_reg = (uint16_t)((base_reg) + (mem_rd16(0x9B4EU, (uint16_t)(0x7f2))));
    data_seg = (uint16_t)(mem_rd16(0x9B4EU, (uint16_t)(0x7f4)));
    base_reg = (uint16_t)((base_reg) + (cnt_reg));
    mem_wr16(data_seg, (uint16_t)(base_reg), (uint16_t)(0x0U));
    dst_reg = (uint16_t)((dst_reg) + 1U);
    goto L_050b;
L_0532:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0504;
L_0535:;
    return acc;
}

/* ============================================================================
 * 9B4E:0539 (phys 0x9BA19..0x9BA5F, size=71B)
 * Trace base parameter class (Class 0): process
 * ============================================================================ */
uint16_t trace_base_process_2(void)
{
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9B4EU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_0543:;
    if ((int16_t)(src_reg) >= (int16_t)(0xCU)) { goto L_057a; }
    acc = trace_base_eval(src_reg, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0577; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe))) < (int16_t)(0x0U)) { goto L_0577; }
    acc = rom_sub_F117_05CB(1U, mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x12), (uint16_t)(data_reg));
L_0577:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0543;
L_057a:;
    return acc;
}

/* ============================================================================
 * 9B4E:0580 (phys 0x9BA60..0x9BAA9, size=74B)
 * Trace base parameter class (Class 0): process
 * ============================================================================ */
uint16_t trace_base_process_3(uint16_t wfm_id)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9B4EU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_058a:;
    if ((int16_t)(src_reg) >= (int16_t)(0xCU)) { goto L_05c4; }
    acc = trace_base_eval(src_reg, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_05c1; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x14)));
    if ((acc) != (wfm_id)) { goto L_05c1; }
    acc = rom_sub_F7DA_0028(4U, mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10)), mem_rd16(data_seg, (uint16_t)(dst_reg + 0x12)), mem_rd16(data_seg, (uint16_t)(dst_reg + 6)), 0x8000U);
L_05c1:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_058a;
L_05c4:;
    return acc;
}

/* ============================================================================
 * 9B4E:05CA (phys 0x9BAAA..0x9BADB, size=50B)
 * Trace base parameter class (Class 0): process
 * ============================================================================ */
uint16_t trace_base_process_4(void)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9B4EU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_05d4:;
    if ((int16_t)(src_reg) >= (int16_t)(0xCU)) { goto L_05f6; }
    acc = trace_base_eval(src_reg, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_05f3; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1e), (uint16_t)(0x0U));
L_05f3:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_05d4;
L_05f6:;
    return acc;
}

/* ============================================================================
 * 9B4E:05FC (phys 0x9BADC..0x9BB0D, size=50B)
 * Trace base parameter class (Class 0): process
 * ============================================================================ */
uint16_t trace_base_process_5(void)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9B4EU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_0606:;
    if ((int16_t)(src_reg) >= (int16_t)(0xCU)) { goto L_0628; }
    acc = trace_base_eval(src_reg, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0625; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x20), (uint16_t)(0x0U));
L_0625:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0606;
L_0628:;
    return acc;
}

/* ============================================================================
 * 9B4E:062E (phys 0x9BB0E..0x9BC7F, size=370B)
 * Trace base parameter class (Class 0): copy_buf
 * ============================================================================ */
uint16_t trace_base_copy_buf(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    uint16_t slot_idx = 0U;
    uint16_t acc = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9B4EU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_0638:;
    if ((int16_t)(src_reg) >= (int16_t)(0xCU)) { goto L_068f; }
    acc = trace_base_eval(src_reg, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_068c; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    if ((acc) != (wfm_id)) { goto L_068c; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    if ((acc) != (buf_off)) { goto L_068c; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x16)));
    if ((acc) != (buf_seg)) { goto L_068c; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1c)));
    if ((acc) != (scale_idx)) { goto L_068c; }
    if ((scale_idx) == (0x0U)) { goto L_0680; }
    acc = (uint16_t)(sample_cnt);
    if ((acc) != (mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)))) { goto L_068c; }
L_0680:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa))) + 1U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x20), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x20))) + 1U));
    goto L_0778;
L_068c:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0638;
L_068f:;
    acc = trace_base_set_state();
    src_reg = (uint16_t)(acc);
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_069d; }
    goto L_0778;
L_069d:;
    acc = trace_base_eval(src_reg, frame_bp - 4, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(wfm_id);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(acc));
    acc = (uint16_t)(buf_off);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(acc));
    acc = (uint16_t)(buf_seg);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x16), (uint16_t)(acc));
    if ((scale_idx) != (0x1U)) { goto L_06d1; }
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1c), (uint16_t)(0x1U));
    acc = (uint16_t)(sample_cnt);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1a), (uint16_t)(acc));
L_06d1:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x20), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x20))) + 1U));
    if ((buf_seg) != (0x0U)) { goto L_06e4; }
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x14), (uint16_t)(0x0U));
    goto L_06ec;
L_06e4:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x14), (uint16_t)(0x1U));
L_06ec:;
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)((acc) + (0x6U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x1FU, 0U, mem_rd16(data_seg, (uint16_t)(dst_reg + 0x14)), acc); /* param_db_get */
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    if ((acc) != (0x1000U)) { goto L_071d; }
    goto L_0724;
L_071d:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
L_0724:;
    acc = wfm_sched_q_process(0U, 0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xe), (uint16_t)(acc));
    if ((acc) != (0xFFFFU)) { goto L_0745; }
    acc = trace_base_eval_2(src_reg);
    acc = (uint16_t)(0xFFFEU);
    goto L_079a;
L_0745:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = rom_sub_F117_05CB(1U, mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x12), (uint16_t)(data_reg));
    acc = rom_sub_F117_05CB(1U, mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)));
    acc = rom_fill_invalid_wfm(4U, acc, data_reg, 0x8000U, mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
L_0778:;
    acc = (uint16_t)(src_reg);
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)(sample_cnt);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9B4EU, (uint16_t)(0x7f6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9B4EU, (uint16_t)(0x7f2))));
    data_seg = (uint16_t)(mem_rd16(0x9B4EU, (uint16_t)(0x7f4)));
    dst_reg = (uint16_t)((dst_reg) + (cnt_reg));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x1U));
    acc = (uint16_t)(src_reg);
L_079a:;
    return acc;
}

/* ============================================================================
 * 9B4E:07A0 (phys 0x9BC80..0x9BCC6, size=71B)
 * Trace base parameter class (Class 0): process
 * ============================================================================ */
uint16_t trace_base_process_6(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9B4EU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)data_reg;
    acc = trace_base_eval(buf_off, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_07e1; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa))) - 1U));
    src_reg = (uint16_t)(buf_off);
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9B4EU, (uint16_t)(0x7f6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9B4EU, (uint16_t)(0x7f2))));
    data_seg = (uint16_t)(mem_rd16(0x9B4EU, (uint16_t)(0x7f4)));
    dst_reg = (uint16_t)((dst_reg) + (src_reg));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
L_07e1:;
    return acc;
}

/* ============================================================================
 * 9BCE:0000 (phys 0x9BCE0..0x9BCEA, size=11B)
 * 80287 FPU math constant loader: get_state
 * ============================================================================ */
uint16_t fpu_const_get_state(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t acc = 0U;
    (void)wfm_id; (void)buf_off; (void)buf_seg;
    acc = (uint16_t)((acc) - (acc));
    return acc;
}

/* ============================================================================
 * 9BCE:000B (phys 0x9BCEB..0x9BD25, size=59B)
 * 80287 FPU math constant loader: process
 * ============================================================================ */
uint16_t fpu_const_process(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9BCEU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)buf_seg; (void)sample_cnt;
    acc = fpu_const_get_state(wfm_id, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0040; }
    acc = (uint16_t)(buf_off);
    if ((acc) != (0x2U)) { goto L_0040; }
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    acc = (uint16_t)((acc) + (0xCU));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
L_0040:;
    return acc;
}

/* ============================================================================
 * 9BCE:0046 (phys 0x9BD26..0x9BDCE, size=169B)
 * 80287 FPU math constant loader: process
 * ============================================================================ */
uint16_t fpu_const_process_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9BCEU, ext_seg = 0x9BCEU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)sample_cnt; (void)scale_idx;
    tmp_val = (uint16_t)(0x0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0069; }
    if ((acc) == (0x1U)) { goto L_0096; }
    goto L_00cb;
L_0069:;
    acc = fpu_const_get_state(status, frame_bp - 6, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_00cb; }
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (mem_rd16(ext_seg, (uint16_t)(src_reg)))) { goto L_0091; }
L_008a:;
    tmp_val = (uint16_t)(0x1U);
    goto L_00cb;
L_0091:;
    status = (uint16_t)((status) + 1U);
    goto L_0069;
L_0096:;
    acc = fpu_const_get_state(status, frame_bp - 6, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_00cb; }
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((acc) + (0x2U));
    acc = rom_sub_F98B_0050(4U, acc, slot_idx, buf_off, buf_seg);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_008a; }
    status = (uint16_t)((status) + 1U);
    goto L_0096;
L_00cb:;
    if ((tmp_val) != (0x0U)) { goto L_00dd; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    acc = (uint16_t)(0xFFFFU);
    goto L_00e9;
L_00dd:;
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) + 1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = (uint16_t)(status);
L_00e9:;
    return acc;
}

/* ============================================================================
 * 9BCE:00EF (phys 0x9BDCF..0x9BDDA, size=12B)
 * 80287 FPU math constant loader: get_state
 * ============================================================================ */
uint16_t fpu_const_get_state_2(void)
{
    uint16_t acc = 0U;
    acc = (uint16_t)(0x9U);
    return acc;
}

/* ============================================================================
 * 9BE7:0000 (phys 0x9BE70..0x9BF7C, size=269B)
 * Parameter DB Class 10 (trace_state) GET handler
 * ============================================================================ */
uint16_t param_trace_state_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9BE7U, ext_seg = 0x9BE7U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)slot_idx;
    if ((int16_t)(attr_id) < (int16_t)(0x8U)) { goto L_0025; }
    acc = trace_state_dispatch_3(attr_id, obj_id, val_off, val_seg);
    goto L_0107;
L_0025:;
    acc = trace_state_eval(attr_id, frame_bp - 8, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_003c; }
    goto L_0107;
L_003c:;
    slot_idx = (uint16_t)(0x1U);
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x5U)) { goto L_004c; }
    goto L_0107;
L_004c:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0080;
    case 1U: goto L_00ab;
    case 2U: goto L_00e8;
    case 3U: goto L_00f0;
    case 4U: goto L_00fb;
    case 5U: goto L_0061;
    default: break;
    }
L_0061:;
    acc = (uint16_t)(tmp_val);
    acc = (uint16_t)((acc) + (0x4U));
    acc = rom_str_ncopy(4U, val_off, val_seg, acc, cur_val);
L_007a:;
    goto L_0107;
L_0080:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    dst_reg = (uint16_t)(attr_id);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9BE7U, (uint16_t)(0xca0))));
    data_seg = (uint16_t)(mem_rd16(0x9BE7U, (uint16_t)(0xca2)));
L_009f:;
    acc = ll1_parser_eval_4(mem_rd16(data_seg, (uint16_t)(dst_reg)), mem_rd16(data_seg, (uint16_t)(dst_reg + 2)), 0U, 0U, 0U);
    goto L_007a;
L_00ab:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    acc = param_trace_desc_get(attr_id, 0x1U, frame_bp - 2, 0x1130U);
    if ((status) != (0x1U)) { goto L_0107; }
    dst_reg = (uint16_t)(attr_id);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9BE7U, (uint16_t)(0xca4))));
    data_seg = (uint16_t)(mem_rd16(0x9BE7U, (uint16_t)(0xca6)));
    goto L_009f;
L_00e8:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    goto L_0107;
L_00f0:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    goto L_0105;
L_00fb:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)));
L_0105:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
L_0107:;
    return acc;
}

/* ============================================================================
 * 9BE7:010D (phys 0x9BF7D..0x9C14F, size=467B)
 * Parameter DB Class 10 (trace_state) SET handler
 * ============================================================================ */
uint16_t param_trace_state_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9BE7U, ext_seg = 0x9BE7U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)attr_val; (void)limit_val;
    if ((int16_t)(attr_id) < (int16_t)(0x8U)) { goto L_0132; }
    acc = trace_state_dispatch_4(attr_id, obj_id, val_off, val_seg);
    goto L_02da;
L_0132:;
    acc = trace_state_eval(attr_id, frame_bp - 8, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0149; }
    goto L_02da;
L_0149:;
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x5U)) { goto L_0154; }
    goto L_02da;
L_0154:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0169;
    case 1U: goto L_02da;
    case 2U: goto L_02da;
    case 3U: goto L_02c1;
    case 4U: goto L_02ce;
    case 5U: goto L_0169;
    default: break;
    }
L_0169:;
    acc = (uint16_t)(mem_rd16(0x9BE7U, (uint16_t)(0xca8)));
    data_reg = (uint16_t)(mem_rd16(0x9BE7U, (uint16_t)(0xcaa)));
    step_cnt = (uint16_t)(acc);
    limit_val = (uint16_t)(data_reg);
    acc = (uint16_t)(val_off);
    data_reg = (uint16_t)(val_seg);
    flags = (uint16_t)(acc);
    attr_val = (uint16_t)(data_reg);
L_0185:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x10) + 2U));
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg))) == (0x0U)) { goto L_01b5; }
    if ((int16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) < (int16_t)(0x61U)) { goto L_01a2; }
    if ((int16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) > (int16_t)(0x7AU)) { goto L_01a2; }
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) & 0xFFU));
    acc = (uint16_t)((acc) - (0x20U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xc) + 2U));
    goto L_01ab;
L_01a2:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x10)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x10) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xc) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(ext_seg, (uint16_t)(src_reg))) & 0xFFU));
L_01ab:;
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)((uint8_t)(acc & 0xFFU)));
    step_cnt = (uint16_t)((step_cnt) + 1U);
    flags = (uint16_t)((flags) + 1U);
    goto L_0185;
L_01b5:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xc) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    acc = (uint16_t)(tmp_val);
    acc = (uint16_t)((acc) + (0x4U));
    acc = rom_str_ncopy(5U, acc, cur_val, mem_rd16(0x9BE7U, (uint16_t)(0xca8)), mem_rd16(0x9BE7U, (uint16_t)(0xcaa)), 0x38U);
    acc = trace_state_process(attr_id);
    acc = trace_base_process_5();
    acc = trace_state_coord(attr_id, mem_rd16(0x9BE7U, (uint16_t)(0xca8)), mem_rd16(0x9BE7U, (uint16_t)(0xcaa)));
    status = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_020a; }
    goto L_029a;
L_020a:;
    acc = (uint16_t)(attr_id);
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (mem_rd16(0x9BE7U, (uint16_t)(0xca0))));
    acc = wfm_sched_sync_coord(attr_id, mem_rd16(0x9BE7U, (uint16_t)(0xca8)), mem_rd16(0x9BE7U, (uint16_t)(0xcaa)), acc, mem_rd16(0x9BE7U, (uint16_t)(0xca2)));
    status = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0275; }
    dst_reg = (uint16_t)(attr_id);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9BE7U, (uint16_t)(0xca0))));
    data_seg = (uint16_t)(mem_rd16(0x9BE7U, (uint16_t)(0xca2)));
    acc = ll1_parser_process_2(attr_id, mem_rd16(data_seg, (uint16_t)(dst_reg)), mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    status = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_029a; }
    acc = trig_hw_coord(attr_id);
    status = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_028f; }
    goto L_02da;
L_0275:;
    acc = param_trace_desc_get(attr_id, 0x1U, frame_bp - 4, 0x1130U);
    if ((slot_idx) != (0x1U)) { goto L_029a; }
L_028f:;
    acc = trig_hw_get_state(attr_id);
L_029a:;
    acc = rom_report_instrument_error(5U, status, acc, 0U, 0xFFFFU, mem_rd16(0x2881U, 0x0002U));
    acc = trace_state_process_2(attr_id);
    goto L_02da;
L_02c1:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) & 0xFFU));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_02da;
L_02ce:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) & 0xFFU));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(acc));
L_02da:;
    return acc;
}

/* ============================================================================
 * 9BE7:02E0 (phys 0x9C150..0x9C199, size=74B)
 * Trace state & label class (Class 10): eval
 * ============================================================================ */
uint16_t trace_state_eval(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9BE7U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)buf_off; (void)buf_seg;
    src_reg = (uint16_t)(wfm_id);
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_0324; }
    if ((int16_t)(src_reg) > (int16_t)(0x8U)) { goto L_0324; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9BE7U, (uint16_t)(0xcb0))));
    data_seg = (uint16_t)(mem_rd16(0x9BE7U, (uint16_t)(0xcb2)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0x1U)) { goto L_0324; }
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9BE7U, (uint16_t)(0xcb8))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0x9BE7U, (uint16_t)(0xcb4))));
    data_reg = (uint16_t)(mem_rd16(0x9BE7U, (uint16_t)(0xcb6)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
    acc = (uint16_t)(0x1U);
    goto L_0326;
L_0324:;
    acc = (uint16_t)((acc) - (acc));
L_0326:;
    return acc;
}

/* ============================================================================
 * 9BE7:032A (phys 0x9C19A..0x9C3F4, size=603B)
 * Trace state & label class (Class 10): dispatch (jump-table dispatch)
 * ============================================================================ */
uint16_t trace_state_dispatch(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    uint16_t attr_val = 0U;
    uint16_t chan_idx = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t step_cnt = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9BE7U, ext_seg = 0x9BE7U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)sample_cnt; (void)scale_idx;
    acc = (uint16_t)(frame_bp - 0x76);
    data_reg = (uint16_t)(0x1130U);
    attr_val = (uint16_t)(acc);
    step_cnt = (uint16_t)(data_reg);
    acc = (uint16_t)(frame_bp - 0xb2);
    data_reg = (uint16_t)(0x1130U);
    chan_idx = (uint16_t)(acc);
    rec_seg = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    src_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)(wfm_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x4U)) { goto L_035c; }
    goto L_0561;
L_035c:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_036f;
    case 1U: goto L_0561;
    case 2U: goto L_0561;
    case 3U: goto L_04d5;
    case 4U: goto L_051c;
    default: break;
    }
L_036f:;
    acc = trace_state_eval_4(buf_off, buf_seg, frame_bp - 0x3e, 0x1130U);
    acc = trace_state_eval_5(frame_bp - 0x3e, 0x1130U, frame_bp - 0x76, 0x1130U);
    acc = rom_sub_F98B_0077(5U, frame_bp - 0x76, 0x1130U, 0xCBEU, 0x9BE7U, 0x4U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_03c8; }
    acc = rom_sub_F98B_0077(5U, frame_bp - 0x76, 0x1130U, 0xCC3U, 0x9BE7U, 0x4U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_03eb; }
L_03c8:;
    acc = (uint16_t)(frame_bp - 0x72);
    data_reg = (uint16_t)(0x1130U);
    attr_val = (uint16_t)(acc);
    step_cnt = (uint16_t)(data_reg);
    acc = rom_str_len(2U, frame_bp - 0x76, 0x1130U);
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) - 1U);
    dst_reg = (uint16_t)((dst_reg) + (frame_bp));
    data_seg = (uint16_t)(0x1130U);
    mem_wr8(data_seg, (uint16_t)(dst_reg - 0x76), (uint8_t)(0x0U));
L_03eb:;
    if ((int16_t)(src_reg) < (int16_t)(0x8U)) { goto L_03f3; }
    goto L_0564;
L_03f3:;
    acc = trace_state_eval(src_reg, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0408; }
    goto L_04d1;
L_0408:;
    slot_idx = (uint16_t)(0x1U);
    acc = param_wfm_attr_get(src_reg, 0x1U, frame_bp - 6, 0x1130U);
    if ((slot_idx) == (0x0U)) { goto L_0428; }
    goto L_04d1;
L_0428:;
    acc = param_trace_state_get(src_reg, 0U, mem_rd16(0x9BE7U, (uint16_t)(0xca8)), mem_rd16(0x9BE7U, (uint16_t)(0xcaa)));
    acc = trace_state_eval_5(mem_rd16(0x9BE7U, (uint16_t)(0xca8)), mem_rd16(0x9BE7U, (uint16_t)(0xcaa)), frame_bp - 0xb2, 0x1130U);
    acc = rom_sub_F98B_0077(5U, frame_bp - 0xb2, 0x1130U, 0xCC8U, 0x9BE7U, 0x4U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_048c; }
    acc = rom_sub_F98B_0077(5U, frame_bp - 0xb2, 0x1130U, 0xCCDU, 0x9BE7U, 0x4U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_04b4; }
L_048c:;
    acc = (uint16_t)(frame_bp - 0xae);
    data_reg = (uint16_t)(0x1130U);
    chan_idx = (uint16_t)(acc);
    rec_seg = (uint16_t)(data_reg);
    acc = rom_str_len(2U, frame_bp - 0xb2, 0x1130U);
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) - 1U);
    dst_reg = (uint16_t)((dst_reg) + (frame_bp));
    data_seg = (uint16_t)(0x1130U);
    mem_wr8(data_seg, (uint16_t)(dst_reg - 0xb2), (uint8_t)(0x0U));
L_04b4:;
    acc = rom_sub_F98B_0050(4U, attr_val, step_cnt, chan_idx, rec_seg);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_04d1; }
    goto L_0564;
L_04d1:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_03eb;
L_04d5:;
    if ((int16_t)(src_reg) < (int16_t)(0x8U)) { goto L_04dd; }
    goto L_0564;
L_04dd:;
    acc = trace_state_eval(src_reg, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0519; }
    slot_idx = (uint16_t)(0x1U);
    acc = param_wfm_attr_get(src_reg, 0x1U, frame_bp - 6, 0x1130U);
    if ((slot_idx) != (0x0U)) { goto L_0519; }
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) == (mem_rd16(ext_seg, (uint16_t)(base_reg)))) { goto L_0564; }
L_0519:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_04d5;
L_051c:;
    if ((int16_t)(src_reg) >= (int16_t)(0x8U)) { goto L_0564; }
    acc = trace_state_eval(src_reg, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_055e; }
    slot_idx = (uint16_t)(0x1U);
    acc = param_wfm_attr_get(src_reg, 0x1U, frame_bp - 6, 0x1130U);
    if ((slot_idx) != (0x0U)) { goto L_055e; }
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    if ((acc) == (mem_rd16(ext_seg, (uint16_t)(base_reg)))) { goto L_0564; }
L_055e:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_051c;
L_0561:;
    src_reg = (uint16_t)(0xFFFFU);
L_0564:;
    if ((src_reg) != (0x8U)) { goto L_0575; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    acc = (uint16_t)(0xFFFFU);
    goto L_057f;
L_0575:;
    acc = (uint16_t)(src_reg);
    acc = (uint16_t)((acc) + 1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = (uint16_t)(src_reg);
L_057f:;
    return acc;
}

/* ============================================================================
 * 9BE7:0585 (phys 0x9C3F5..0x9C43C, size=72B)
 * Trace state & label class (Class 10): eval
 * ============================================================================ */
uint16_t trace_state_eval_2(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0x9BE7U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    src_reg = (uint16_t)(wfm_id);
    status = (uint16_t)(0xFFFFU);
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_05c4; }
    if ((int16_t)(src_reg) >= (int16_t)(0x8U)) { goto L_05c4; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9BE7U, (uint16_t)(0xcb0))));
    data_seg = (uint16_t)(mem_rd16(0x9BE7U, (uint16_t)(0xcb2)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) == (buf_off)) { goto L_05c4; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9BE7U, (uint16_t)(0xcb0))));
    acc = (uint16_t)(buf_off);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    status = (uint16_t)(0x1U);
L_05c4:;
    acc = (uint16_t)(status);
    return acc;
}

/* ============================================================================
 * 9BE7:05CD (phys 0x9C43D..0x9C495, size=89B)
 * Trace state & label class (Class 10): eval
 * ============================================================================ */
uint16_t trace_state_eval_3(void)
{
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0x9BE7U;
    (void)data_reg;
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_05d4:;
    if ((int16_t)(src_reg) >= (int16_t)(0x8U)) { goto L_0618; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9BE7U, (uint16_t)(0xcb0))));
    data_seg = (uint16_t)(mem_rd16(0x9BE7U, (uint16_t)(0xcb2)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x1U));
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9BE7U, (uint16_t)(0xcb8))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9BE7U, (uint16_t)(0xcb4))));
    data_seg = (uint16_t)(mem_rd16(0x9BE7U, (uint16_t)(0xcb6)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9BE7U, (uint16_t)(0xcb8))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9BE7U, (uint16_t)(0xcb4))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x0U));
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_05d4;
L_0618:;
    mem_wr16(0x1F8EU, 0x022CU, (uint16_t)(0x1U));
    return acc;
}

/* ============================================================================
 * 9BE7:0626 (phys 0x9C496..0x9C529, size=148B)
 * Trace state & label class (Class 10): process
 * ============================================================================ */
uint16_t trace_state_process(uint16_t wfm_id)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, frame_bp = 0U;
    (void)slot_idx;
    src_reg = (uint16_t)(wfm_id);
    acc = param_db_coord(acc, src_reg, 0x1U);
    status = (uint16_t)(acc);
    if ((int16_t)(status) >= (int16_t)(0x0U)) { goto L_065f; }
    slot_idx = (uint16_t)(0x1U);
    acc = param_wfm_attr_set(src_reg, 0x1U, frame_bp - 4, 0x1130U);
L_065f:;
    acc = param_db_coord(0x5U, src_reg, 0x1U);
    acc = param_db_coord(0x2U, src_reg, 0x1U);
    acc = param_db_coord(acc, src_reg, 0x1U);
    acc = param_db_coord(0x16U, src_reg, 0x1U);
    status = (uint16_t)(src_reg);
    acc = param_math_expr_set(acc, 0U, frame_bp - 2, 0x1130U);
    return acc;
}

/* ============================================================================
 * 9BE7:06BA (phys 0x9C52A..0x9C575, size=76B)
 * Trace state & label class (Class 10): process
 * ============================================================================ */
uint16_t trace_state_process_2(uint16_t wfm_id)
{
    uint16_t acc = 0U, src_reg = 0U;
    src_reg = (uint16_t)(wfm_id);
    acc = param_db_coord(0x5U, src_reg, 0U);
    acc = param_db_coord(0x1U, src_reg, 0U);
    acc = param_db_coord(0x2U, src_reg, 0U);
    acc = param_db_coord(0x16U, src_reg, 0U);
    return acc;
}

/* ============================================================================
 * 9BE7:0706 (phys 0x9C576..0x9C809, size=660B)
 * Trace state & label class (Class 10): coord
 * ============================================================================ */
uint16_t trace_state_coord(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9BE7U, ext_seg = 0x9BE7U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)attr_val; (void)cur_val;
    src_reg = (uint16_t)(wfm_id);
    acc = (uint16_t)(src_reg);
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (mem_rd16(0x9BE7U, (uint16_t)(0xca4))));
    acc = ll1_parser_set_state(acc, mem_rd16(0x9BE7U, (uint16_t)(0xca6)));
    acc = (uint16_t)(buf_off);
    data_reg = (uint16_t)(buf_seg);
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(data_reg);
    status = (uint16_t)(0x0U);
L_073c:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg))) != (0x0U)) { goto L_0775; }
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9BE7U, (uint16_t)(0xcb8))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9BE7U, (uint16_t)(0xcb4))));
    data_seg = (uint16_t)(mem_rd16(0x9BE7U, (uint16_t)(0xcb6)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9BE7U, (uint16_t)(0xcb8))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9BE7U, (uint16_t)(0xcb4))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x0U));
    goto L_0795;
L_0770:;
    limit_val = (uint16_t)((limit_val) + 1U);
    goto L_073c;
L_0775:;
    acc = rom_sub_F98B_0077(5U, limit_val, tmp_val, 0xCD2U, 0x9BE7U, 0x4U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0770; }
    status = (uint16_t)(0x1U);
L_0795:;
    if ((status) == (0x1U)) { goto L_079e; }
    goto L_0862;
L_079e:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    limit_val = (uint16_t)((limit_val) + (0x4U));
L_07a8:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg))) != (0x0U)) { goto L_07b3; }
    goto L_0991;
L_07b3:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(ext_seg, (uint16_t)(base_reg))) & 0xFFU));
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + 1U);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9BE7U, (uint16_t)(0xcba))));
    data_seg = (uint16_t)(mem_rd16(0x9BE7U, (uint16_t)(0xcbc)));
    if (((mem_rd8(data_seg, (uint16_t)(dst_reg))) & (0x10U)) == (0U)) { goto L_07d1; }
    limit_val = (uint16_t)((limit_val) + 1U);
    goto L_07a8;
L_07d1:;
    acc = rom_sub_F98B_0077(5U, limit_val, tmp_val, 0xCD7U, 0x9BE7U, 0x4U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_07ef; }
    goto L_0912;
L_07ef:;
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9BE7U, (uint16_t)(0xcb8))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9BE7U, (uint16_t)(0xcb4))));
    data_seg = (uint16_t)(mem_rd16(0x9BE7U, (uint16_t)(0xcb6)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    attr_val = (uint16_t)(0x0U);
    acc = param_cursor_cfg_set(src_reg, 0x11U, frame_bp - 0x14, 0x1130U);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9BE7U, (uint16_t)(0xcb8))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9BE7U, (uint16_t)(0xcb4))));
    data_seg = (uint16_t)(mem_rd16(0x9BE7U, (uint16_t)(0xcb6)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x0U));
    limit_val = (uint16_t)((limit_val) + (0x4U));
L_0839:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg))) == (0x0U)) { goto L_0862; }
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(ext_seg, (uint16_t)(base_reg))) & 0xFFU));
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + 1U);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9BE7U, (uint16_t)(0xcba))));
    data_seg = (uint16_t)(mem_rd16(0x9BE7U, (uint16_t)(0xcbc)));
    if (((mem_rd8(data_seg, (uint16_t)(dst_reg))) & (0x10U)) != (0U)) { goto L_085d; }
    goto L_0991;
L_085d:;
    limit_val = (uint16_t)((limit_val) + 1U);
    goto L_0839;
L_0862:;
    acc = (uint16_t)(buf_off);
    data_reg = (uint16_t)(buf_seg);
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(data_reg);
L_086e:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg))) != (0x0U)) { goto L_087b; }
L_0876:;
    acc = (uint16_t)((acc) - (acc));
    goto L_0994;
L_087b:;
    acc = rom_sub_F98B_0077(5U, limit_val, tmp_val, 0xCE0U, 0x9BE7U, 0x4U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_089b; }
    limit_val = (uint16_t)((limit_val) + 1U);
    goto L_086e;
L_089b:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    limit_val = (uint16_t)((limit_val) + (0x4U));
    acc = (uint16_t)(src_reg);
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (mem_rd16(0x9BE7U, (uint16_t)(0xca4))));
    acc = wfm_sched_sync_coord(src_reg, limit_val, tmp_val, acc, mem_rd16(0x9BE7U, (uint16_t)(0xca6)));
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_090c; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9BE7U, (uint16_t)(0xca4))));
    data_seg = (uint16_t)(mem_rd16(0x9BE7U, (uint16_t)(0xca6)));
    acc = ll1_parser_process_3(src_reg, mem_rd16(data_seg, (uint16_t)(dst_reg)), mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_090c; }
    cur_val = (uint16_t)(0x1U);
    acc = param_trace_desc_set(src_reg, 0x1U, frame_bp - 6, 0x1130U);
    goto L_0876;
L_090c:;
    acc = (uint16_t)(slot_idx);
    goto L_0994;
L_0912:;
    acc = rom_sub_F98B_0077(5U, limit_val, tmp_val, 0xCDCU, 0x9BE7U, 0x3U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0991; }
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9BE7U, (uint16_t)(0xcb8))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9BE7U, (uint16_t)(0xcb4))));
    data_seg = (uint16_t)(mem_rd16(0x9BE7U, (uint16_t)(0xcb6)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x1U));
    attr_val = (uint16_t)(0x1U);
    acc = param_cursor_cfg_set(src_reg, 0x11U, frame_bp - 0x14, 0x1130U);
    limit_val = (uint16_t)((limit_val) + (0x3U));
    step_cnt = (uint16_t)(src_reg);
    acc = param_cursor_cfg_set(src_reg, 0x10U, frame_bp - 0xc, 0x1130U);
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9BE7U, (uint16_t)(0xcb8))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9BE7U, (uint16_t)(0xcb4))));
    data_seg = (uint16_t)(mem_rd16(0x9BE7U, (uint16_t)(0xcb6)));
    acc = (uint16_t)(step_cnt);
    acc = (uint16_t)((acc) + 1U);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(acc));
    goto L_0839;
L_0991:;
    acc = (uint16_t)(0x9DU);
L_0994:;
    return acc;
}

/* ============================================================================
 * 9BE7:099A (phys 0x9C80A..0x9C884, size=123B)
 * Trace state & label class (Class 10): eval
 * ============================================================================ */
uint16_t trace_state_eval_4(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9BE7U, ext_seg = 0x9BE7U;
    (void)buf_off; (void)sample_cnt;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
L_09a5:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg))) == (0x0U)) { goto L_0a0b; }
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg))) == (0x4FU)) { goto L_09b7; }
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg))) != (0x6FU)) { goto L_09c6; }
L_09b7:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg + 1))) == (0x4EU)) { goto L_0a0b; }
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg + 1))) == (0x6EU)) { goto L_0a0b; }
L_09c6:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg))) == (0x56U)) { goto L_09d3; }
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg))) != (0x76U)) { goto L_09e2; }
L_09d3:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg + 1))) == (0x53U)) { goto L_0a0b; }
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg + 1))) == (0x73U)) { goto L_0a0b; }
L_09e2:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(ext_seg, (uint16_t)(src_reg))) & 0xFFU));
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + 1U);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9BE7U, (uint16_t)(0xcba))));
    data_seg = (uint16_t)(mem_rd16(0x9BE7U, (uint16_t)(0xcbc)));
    if (((mem_rd8(data_seg, (uint16_t)(dst_reg))) & (0x10U)) != (0U)) { goto L_0a06; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(ext_seg, (uint16_t)(src_reg))) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)((uint8_t)(acc & 0xFFU)));
    buf_seg = (uint16_t)((buf_seg) + 1U);
L_0a06:;
    wfm_id = (uint16_t)((wfm_id) + 1U);
    goto L_09a5;
L_0a0b:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    return acc;
}

/* ============================================================================
 * 9BE7:0A15 (phys 0x9C885..0x9C8C9, size=69B)
 * Trace state & label class (Class 10): eval
 * ============================================================================ */
uint16_t trace_state_eval_5(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9BE7U, ext_seg = 0x9BE7U;
    (void)buf_off; (void)sample_cnt;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
L_0a20:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg))) == (0x0U)) { goto L_0a50; }
    if ((int16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) < (int16_t)(0x61U)) { goto L_0a3d; }
    if ((int16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) > (int16_t)(0x7AU)) { goto L_0a3d; }
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) & 0xFFU));
    acc = (uint16_t)((acc) - (0x20U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    goto L_0a46;
L_0a3d:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(ext_seg, (uint16_t)(src_reg))) & 0xFFU));
L_0a46:;
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)((uint8_t)(acc & 0xFFU)));
    wfm_id = (uint16_t)((wfm_id) + 1U);
    buf_seg = (uint16_t)((buf_seg) + 1U);
    goto L_0a20;
L_0a50:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    return acc;
}

/* ============================================================================
 * 9BE7:0A5A (phys 0x9C8CA..0x9C9B3, size=234B)
 * Trace state & label class (Class 10): dispatch (jump-table dispatch)
 * ============================================================================ */
uint16_t trace_state_dispatch_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9BE7U, ext_seg = 0x9BE7U;
    cur_val = (uint16_t)(0xCE5U);
    slot_idx = (uint16_t)(0x9BE7U);
    limit_val = (uint16_t)(0xCE6U);
    tmp_val = (uint16_t)(0x9BE7U);
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_0a74:;
    if ((int16_t)(src_reg) >= (int16_t)(0x3U)) { goto L_0a90; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)((dst_reg) + (frame_bp));
    data_seg = (uint16_t)(0x1130U);
    base_reg = (uint16_t)(src_reg);
    base_reg = (uint16_t)((base_reg) + (buf_seg));
    ext_seg = (uint16_t)(sample_cnt);
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(ext_seg, (uint16_t)(base_reg))) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg - 4), (uint8_t)((uint8_t)(acc & 0xFFU)));
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0a74;
L_0a90:;
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)((dst_reg) + (frame_bp));
    data_seg = (uint16_t)(0x1130U);
    mem_wr8(data_seg, (uint16_t)(dst_reg - 4), (uint8_t)(0x0U));
    acc = (uint16_t)(scale_idx);
    if ((uint16_t)(acc) > (uint16_t)(0x5U)) { goto L_0b03; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0ab7;
    case 1U: goto L_0b03;
    case 2U: goto L_0ac6;
    case 3U: goto L_0ad5;
    case 4U: goto L_0ae4;
    case 5U: goto L_0af3;
    default: break;
    }
L_0ab7:;
    cur_val = (uint16_t)(0xCE7U);
    slot_idx = (uint16_t)(0x9BE7U);
    limit_val = (uint16_t)(0xCECU);
    goto L_0b00;
L_0ac6:;
    cur_val = (uint16_t)(0xCEEU);
    slot_idx = (uint16_t)(0x9BE7U);
    limit_val = (uint16_t)(0xCF4U);
    goto L_0b00;
L_0ad5:;
    cur_val = (uint16_t)(0xCF6U);
    slot_idx = (uint16_t)(0x9BE7U);
    limit_val = (uint16_t)(0xCFCU);
    goto L_0b00;
L_0ae4:;
    cur_val = (uint16_t)(0xCFEU);
    slot_idx = (uint16_t)(0x9BE7U);
    limit_val = (uint16_t)(0xD08U);
    goto L_0b00;
L_0af3:;
    cur_val = (uint16_t)(0xD0BU);
    slot_idx = (uint16_t)(0x9BE7U);
    limit_val = (uint16_t)(0xD15U);
L_0b00:;
    tmp_val = (uint16_t)(0x9BE7U);
L_0b03:;
    acc = rom_sub_F98B_0000(4U, wfm_id, buf_off, cur_val, slot_idx);
    acc = rom_sub_F98B_0000(4U, wfm_id, buf_off, frame_bp - 4, 0x1130U);
    acc = rom_sub_F98B_0000(4U, wfm_id, buf_off, limit_val, tmp_val);
    return acc;
}

/* ============================================================================
 * 9BE7:0B44 (phys 0x9C9B4..0x9CA86, size=211B)
 * Trace state & label class (Class 10): dispatch (jump-table dispatch)
 * ============================================================================ */
uint16_t trace_state_dispatch_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9BE7U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)tmp_val;
    tmp_val = (uint16_t)(0x0U);
    acc = acq_main_copy_buf(wfm_id, frame_bp - 0xb6, 0x1130U, 0x1U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0b6e; }
    goto L_0c0a;
L_0b6e:;
    acc = (uint16_t)(buf_off);
    if ((uint16_t)(acc) <= (uint16_t)(0x5U)) { goto L_0b79; }
    goto L_0c11;
L_0b79:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0bee;
    case 1U: goto L_0c11;
    case 2U: goto L_0c11;
    case 3U: goto L_0be2;
    case 4U: goto L_0c11;
    case 5U: goto L_0b8e;
    default: break;
    }
L_0b8e:;
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(status) & 0xFFU));
    acc = trace_state_dispatch_2(frame_bp - 0xee, 0x1130U, frame_bp - 0xb6, 0x1130U, acc);
    if ((slot_idx) == (0x0U)) { goto L_0bb5; }
    acc = (uint16_t)(0xD18U);
    goto L_0bb9;
L_0bb5:;
    acc = (uint16_t)(0xD20U);
L_0bb9:;
    acc = rom_sub_F98B_0000(3U, frame_bp - 0xee, 0x1130U, acc);
L_0bc8:;
    acc = rom_str_ncopy(5U, buf_seg, sample_cnt, frame_bp - 0xee, 0x1130U, 0x38U);
    goto L_0c11;
L_0be2:;
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(slot_idx) & 0xFFU));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_0c11;
L_0bee:;
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(status) & 0xFFU));
    acc = trace_state_dispatch_2(frame_bp - 0xee, 0x1130U, frame_bp - 0xb6, 0x1130U, acc);
    goto L_0bc8;
L_0c0a:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
L_0c11:;
    return acc;
}

/* ============================================================================
 * 9BE7:0C17 (phys 0x9CA87..0x9CB0E, size=136B)
 * Trace state & label class (Class 10): dispatch (jump-table dispatch)
 * ============================================================================ */
uint16_t trace_state_dispatch_4(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9BE7U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)cur_val; (void)limit_val; (void)status; (void)tmp_val;
    acc = acq_main_copy_buf(wfm_id, frame_bp - 0xb6, 0x1130U, 0x1U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0c99; }
    acc = (uint16_t)(buf_off);
    if ((uint16_t)(acc) > (uint16_t)(0x5U)) { goto L_0c88; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0c56;
    case 1U: goto L_0c88;
    case 2U: goto L_0c88;
    case 3U: goto L_0c7f;
    case 4U: goto L_0c88;
    case 5U: goto L_0c56;
    default: break;
    }
L_0c56:;
    acc = (uint16_t)(wfm_id);
    limit_val = (uint16_t)(acc);
    acc = (uint16_t)(buf_seg);
    data_reg = (uint16_t)(sample_cnt);
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    acc = acq_main_fpu_calc(frame_bp - 0xd8, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0c88; }
    goto L_0c99;
L_0c7f:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    status = (uint16_t)((uint8_t)(acc & 0xFFU));
L_0c88:;
    acc = acq_main_copy_buf_2(wfm_id, frame_bp - 0xb6, 0x1130U);
L_0c99:;
    return acc;
}

/* ============================================================================
 * 9CBA:0000 (phys 0x9CBA0..0x9CBC2, size=35B)
 * Trace descriptor class (Class 5): process
 * ============================================================================ */
uint16_t trace_desc_process(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)wfm_id;
    acc = param_math_dep_get(buf_off, 0x2U, frame_bp - 2, 0x1130U);
    acc = (uint16_t)(status);
    return acc;
}

/* ============================================================================
 * 9CBA:0023 (phys 0x9CBC3..0x9D48E, size=2252B)
 * Parameter DB Class 5 (trace_desc) GET handler
 * ============================================================================ */
uint16_t param_trace_desc_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t attr_val = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9CBAU, ext_seg = 0x9CBAU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)limit_val; (void)fp_tmp;
    acc = trace_desc_eval(attr_id, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0042; }
    goto L_08e9;
L_0042:;
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x2DU)) { goto L_004d; }
    goto L_08e9;
L_004d:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_00b2;
    case 1U: goto L_00c0;
    case 2U: goto L_00cc;
    case 3U: goto L_00d8;
    case 4U: goto L_00e4;
    case 5U: goto L_0287;
    case 6U: goto L_02c7;
    case 7U: goto L_0381;
    case 8U: goto L_03be;
    case 9U: goto L_0402;
    case 10U: goto L_040c;
    case 11U: goto L_046d;
    case 12U: goto L_0479;
    case 13U: goto L_04b0;
    case 14U: goto L_06ed;
    case 15U: goto L_06fa;
    case 16U: goto L_06c5;
    case 17U: goto L_06cf;
    case 18U: goto L_06d9;
    case 19U: goto L_06e3;
    case 20U: goto L_04bc;
    case 21U: goto L_04c9;
    case 22U: goto L_04d6;
    case 23U: goto L_05a5;
    case 24U: goto L_0626;
    case 25U: goto L_065c;
    case 26U: goto L_06a6;
    case 27U: goto L_0707;
    case 28U: goto L_077e;
    case 29U: goto L_07e0;
    case 30U: goto L_0846;
    case 31U: goto L_087a;
    case 32U: goto L_086d;
    case 33U: goto L_0894;
    case 34U: goto L_08e9;
    case 35U: goto L_08e9;
    case 36U: goto L_08c8;
    case 37U: goto L_08e9;
    case 38U: goto L_08ae;
    case 39U: goto L_08d5;
    case 40U: goto L_0860;
    case 41U: goto L_0853;
    case 42U: goto L_0887;
    case 43U: goto L_08a1;
    case 44U: goto L_08e2;
    case 45U: goto L_08bb;
    default: break;
    }
L_00b2:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
L_00bb:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_08e9;
L_00c0:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x50)));
    goto L_00bb;
L_00cc:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)));
    goto L_00bb;
L_00d8:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x52)));
    goto L_00bb;
L_00e4:;
    acc = param_wfm_attr_get(attr_id, 0xFU, frame_bp - 0x1c, 0x1130U);
    if ((rec_seg) != (0x1U)) { goto L_0142; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
L_0104:;
    acc = trace_desc_process(attr_id, 0U);
    slot_idx = (uint16_t)(acc);
    acc = param_trace_base_get(slot_idx, 0x3U, frame_bp - 8, 0x1130U);
    acc = (uint16_t)(0x1U);
L_0132:;
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x1DU, acc, 0U, 0U); /* param_db_get */
    goto L_08e9;
L_0142:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x60)));
    if ((acc) != (0x1U)) { goto L_015a; }
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x14)));
L_0151:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (fp_acc));
    goto L_08e9;
L_015a:;
    acc = param_inst_master_get(0U, 0xBU, frame_bp - 0xe, 0x1130U);
    acc = (uint16_t)(step_cnt);
    if ((acc) == (attr_id)) { goto L_0179; }
    goto L_0264;
L_0179:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x5c)));
    if ((acc) == (0x1U)) { goto L_0187; }
    goto L_025b;
L_0187:;
    limit_val = (uint16_t)(0x0U);
L_018c:;
    acc = math_dep_find_stream(0x7U, frame_bp + 0xa, 0x1130U, frame_bp - 0xc, 0x1130U);
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_01ac; }
    goto L_0252;
L_01ac:;
    acc = param_math_dep_get(slot_idx, 0x9U, frame_bp - 0x20, 0x1130U);
    if ((mode_val) != (0x1U)) { goto L_018c; }
    acc = param_math_dep_get(slot_idx, 0x1U, frame_bp - 0x1e, 0x1130U);
    if ((chan_idx) != (0x0U)) { goto L_0220; }
L_01e0:;
    acc = trace_desc_process(attr_id, slot_idx);
    cur_val = (uint16_t)(acc);
    acc = param_trace_base_get(cur_val, 0x3U, frame_bp - 0xa, 0x1130U);
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x1DU, 0x1U, tmp_val, val_off); /* param_db_get */
    goto L_0252;
L_0220:;
    if ((chan_idx) == (0x1U)) { goto L_0229; }
    goto L_018c;
L_0229:;
    acc = param_math_dep_get(slot_idx, 0x2U, frame_bp - 8, 0x1130U);
    acc = param_wfm_store_get(cur_val, 0x4U, val_off, val_seg);
L_0252:;
    if ((slot_idx) == (0xFFFFU)) { goto L_025b; }
    goto L_08e9;
L_025b:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x9CBAU, (uint16_t)(0x1d5c)));
    goto L_0151;
L_0264:;
    acc = (uint16_t)((acc) - (acc));
L_026b:;
    acc = tbc_sync_fpu_compare(attr_id, acc, 0U, 0U);
    mode_val = (uint16_t)(acc);
    if ((mode_val) != (0x1U)) { goto L_025b; }
    fp_acc = (double)(int16_t)(rec_off);
    goto L_0151;
L_0287:;
    acc = param_trace_desc_get(attr_id, 0x4U, val_off, val_seg);
    acc = trace_desc_coord_4(attr_id);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_02ae; }
    goto L_08e9;
L_02ae:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    acc = rom_fpu_check_exception(1U, attr_id);
    acc = cal_scale_get_state(0U, 0U, 0U, 0U, 0U);
L_02c1:;
    goto L_0151;
L_02c7:;
    acc = param_wfm_attr_get(attr_id, 0xFU, frame_bp - 0x1c, 0x1130U);
    if ((rec_seg) != (0x1U)) { goto L_0317; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
L_02e7:;
    acc = trace_desc_process(attr_id, 0U);
    slot_idx = (uint16_t)(acc);
    acc = param_trace_base_get(slot_idx, 0x3U, frame_bp - 8, 0x1130U);
    acc = (uint16_t)((acc) - (acc));
    goto L_0132;
L_0317:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x60)));
    if ((acc) != (0x1U)) { goto L_0329; }
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x18)));
    goto L_0151;
L_0329:;
    acc = param_inst_master_get(0U, 0xBU, frame_bp - 0xe, 0x1130U);
    acc = (uint16_t)(step_cnt);
    if ((acc) != (attr_id)) { goto L_0368; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x5c)));
    if ((acc) != (0x1U)) { goto L_0362; }
L_0350:;
    acc = (uint16_t)(0x1U);
L_0353:;
    acc = dsp_zero_query_param(attr_id, acc);
    goto L_0151;
L_0362:;
    fp_acc = 0.0;
    goto L_0151;
L_0368:;
    acc = tbc_sync_fpu_compare(attr_id, 0U, frame_bp - 0x1a, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0362; }
    goto L_0350;
L_0381:;
    acc = (uint16_t)(0x6U);
L_038a:;
    acc = param_trace_desc_get(attr_id, acc, 0U, 0U);
    acc = trace_desc_coord_4(attr_id);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_03a8; }
    goto L_08e9;
L_03a8:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    acc = rom_fpu_check_exception(1U, attr_id);
    acc = cal_scale_fpu_calc_6(0U, 0U, 0U, 0U, 0U);
    goto L_02c1;
L_03be:;
    acc = (uint16_t)(0x4U);
L_03c6:;
    acc = param_trace_desc_get(attr_id, acc, 0U, 0U);
    fp_acc = (double)(int16_t)(mem_rd16(0x9CBAU, (uint16_t)(0x1d64)));
    fp_val = ((double)(int16_t)(mem_rd16(0x9CBAU, (uint16_t)(0x1d64))));
    fp_acc = (double)(int16_t)(attr_val);
    cmp_lhs = (((double)(int16_t)(attr_val)) < (fp_val)) ? 0U : ((((double)(int16_t)(attr_val)) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((cmp_lhs) != (cmp_rhs)) { goto L_03f5; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x9CBAU, (uint16_t)(0x1d5c)));
L_03f1:;
    attr_val = (uint16_t)(int16_t)(fp_acc);
L_03f5:;
    fp_acc = (double)(int16_t)(attr_val);
    fp_acc = ((double)(int16_t)(attr_val) / mem_fpu_rd64_bits(mem_rd64(0x9CBAU, (uint16_t)(0x1d66))));
    goto L_0151;
L_0402:;
    acc = (uint16_t)(0x5U);
    goto L_03c6;
L_040c:;
    acc = param_trace_desc_get(attr_id, 0x6U, frame_bp - 0x12, 0x1130U);
    acc = param_trace_desc_get(attr_id, 0x8U, frame_bp - 0x16, 0x1130U);
    fp_acc = (double)(int16_t)(mem_rd16(0x9CBAU, (uint16_t)(0x1d64)));
    fp_val = ((double)(int16_t)(mem_rd16(0x9CBAU, (uint16_t)(0x1d64))));
    fp_acc = (double)(int16_t)(flags);
    cmp_lhs = (((double)(int16_t)(flags)) < (fp_val)) ? 0U : ((((double)(int16_t)(flags)) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0457; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x9CBAU, (uint16_t)(0x1d5c)));
L_0453:;
    flags = (uint16_t)(int16_t)(fp_acc);
L_0457:;
    acc = (uint16_t)(0x8002U);
L_0464:;
    acc = boxcar_fpu_scale(acc, 0U, 0U, 0U, 0U);
    goto L_02c1;
L_046d:;
    acc = (uint16_t)(0xAU);
    goto L_038a;
L_0479:;
    acc = param_trace_desc_get(attr_id, 0x6U, frame_bp - 0x12, 0x1130U);
    acc = (uint16_t)(0x8U);
L_0495:;
    acc = param_trace_desc_get(attr_id, acc, 0U, 0U);
    acc = (uint16_t)(0x7FFEU);
    goto L_0464;
L_04b0:;
    acc = (uint16_t)(0xCU);
    goto L_038a;
L_04bc:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 4)));
    goto L_00bb;
L_04c9:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x54)));
    goto L_00bb;
L_04d6:;
    acc = param_wfm_attr_get(attr_id, 0x10U, frame_bp - 0x1c, 0x1130U);
    if ((rec_seg) != (0x1U)) { goto L_04f9; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    goto L_0104;
L_04f9:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x60)));
    if ((acc) != (0x1U)) { goto L_050b; }
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x2c)));
    goto L_0151;
L_050b:;
    acc = param_inst_master_get(0U, 0xBU, frame_bp - 0xe, 0x1130U);
    acc = (uint16_t)(step_cnt);
    if ((acc) != (attr_id)) { goto L_059a; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x66)));
    if ((acc) == (0x1U)) { goto L_0535; }
    goto L_025b;
L_0535:;
    limit_val = (uint16_t)(0x0U);
L_053a:;
    acc = math_dep_find_stream(0x7U, frame_bp + 0xa, 0x1130U, frame_bp - 0xc, 0x1130U);
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_055a; }
    goto L_0252;
L_055a:;
    acc = param_math_dep_get(slot_idx, 0xAU, frame_bp - 0x20, 0x1130U);
    if ((mode_val) != (0x1U)) { goto L_053a; }
    acc = param_math_dep_get(slot_idx, 0x1U, frame_bp - 0x1e, 0x1130U);
    if ((chan_idx) != (0x0U)) { goto L_0591; }
    goto L_01e0;
L_0591:;
    if ((chan_idx) != (0x1U)) { goto L_053a; }
    goto L_0229;
L_059a:;
    acc = (uint16_t)(0x1U);
    goto L_026b;
L_05a5:;
    acc = param_wfm_attr_get(attr_id, 0x10U, frame_bp - 0x1c, 0x1130U);
    if ((rec_seg) != (0x1U)) { goto L_05c8; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    goto L_02e7;
L_05c8:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x60)));
    if ((acc) != (0x1U)) { goto L_05da; }
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x30)));
    goto L_0151;
L_05da:;
    acc = param_inst_master_get(0U, 0xBU, frame_bp - 0xe, 0x1130U);
    acc = (uint16_t)(step_cnt);
    if ((acc) != (attr_id)) { goto L_0609; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x66)));
    if ((acc) == (0x1U)) { goto L_0604; }
    goto L_0362;
L_0604:;
    acc = (uint16_t)((acc) - (acc));
    goto L_0353;
L_0609:;
    acc = tbc_sync_fpu_compare(attr_id, 0x1U, frame_bp - 0x1a, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0624; }
    goto L_0362;
L_0624:;
    goto L_0604;
L_0626:;
    acc = param_trace_desc_get(attr_id, 0x16U, frame_bp - 0x12, 0x1130U);
    fp_acc = (double)(int16_t)(mem_rd16(0x9CBAU, (uint16_t)(0x1d64)));
    fp_val = ((double)(int16_t)(mem_rd16(0x9CBAU, (uint16_t)(0x1d64))));
    fp_acc = (double)(int16_t)(attr_val);
    cmp_lhs = (((double)(int16_t)(attr_val)) < (fp_val)) ? 0U : ((((double)(int16_t)(attr_val)) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0656; }
    goto L_03f5;
L_0656:;
    fp_acc = 1.0;
    goto L_03f1;
L_065c:;
    acc = param_trace_desc_get(attr_id, 0x17U, frame_bp - 0x12, 0x1130U);
    acc = param_trace_desc_get(attr_id, 0x18U, frame_bp - 0x16, 0x1130U);
    fp_acc = (double)(int16_t)(mem_rd16(0x9CBAU, (uint16_t)(0x1d64)));
    fp_val = ((double)(int16_t)(mem_rd16(0x9CBAU, (uint16_t)(0x1d64))));
    fp_acc = (double)(int16_t)(flags);
    cmp_lhs = (((double)(int16_t)(flags)) < (fp_val)) ? 0U : ((((double)(int16_t)(flags)) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((cmp_lhs) == (cmp_rhs)) { goto L_06a0; }
    goto L_0457;
L_06a0:;
    fp_acc = 1.0;
    goto L_0453;
L_06a6:;
    acc = param_trace_desc_get(attr_id, 0x17U, frame_bp - 0x12, 0x1130U);
    acc = (uint16_t)(0x18U);
    goto L_0495;
L_06c5:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x40)));
    goto L_0151;
L_06cf:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x44)));
    goto L_0151;
L_06d9:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x48)));
    goto L_0151;
L_06e3:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x4c)));
    goto L_0151;
L_06ed:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x58)));
    goto L_00bb;
L_06fa:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x5a)));
    goto L_00bb;
L_0707:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 8)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = param_wfm_attr_get(attr_id, 0xFU, frame_bp - 0x1c, 0x1130U);
    if ((rec_seg) == (0x3U)) { goto L_0730; }
    goto L_08e9;
L_0730:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x60))) == (0x0U)) { goto L_073c; }
    goto L_08e9;
L_073c:;
    acc = param_inst_master_get(0U, 0xBU, frame_bp - 0xe, 0x1130U);
    acc = (uint16_t)(step_cnt);
    if ((acc) != (attr_id)) { goto L_0767; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    cmp_lhs = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x5c))); cmp_rhs = (uint16_t)(0x0U);
L_075f:;
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0764; }
    goto L_08e9;
L_0764:;
    goto L_08e2;
L_0767:;
    acc = (uint16_t)((acc) - (acc));
L_076e:;
    acc = tbc_sync_fpu_compare(attr_id, acc, 0U, 0U);
    acc = (uint16_t)((acc) | (acc));
    goto L_075f;
L_077e:;
    acc = param_inst_master_get(0U, 0x29U, frame_bp - 0x22, 0x1130U);
    if ((range_lo) != (0x3U)) { goto L_07c8; }
    acc = trace_desc_coord_4(attr_id);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_07c8; }
    limit_val = (uint16_t)(0x0U);
    acc = acq_unit_process(0x2U, frame_bp - 0x22, 0x1130U, frame_bp - 0xc, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    goto L_00bb;
L_07c8:;
    acc = param_trace_desc_get(attr_id, 0x1BU, val_off, val_seg);
    goto L_08e9;
L_07e0:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xa)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = param_wfm_attr_get(attr_id, 0x10U, frame_bp - 0x1c, 0x1130U);
    if ((rec_seg) == (0x3U)) { goto L_0809; }
    goto L_08e9;
L_0809:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x60))) == (0x0U)) { goto L_0815; }
    goto L_08e9;
L_0815:;
    acc = param_inst_master_get(0U, 0xBU, frame_bp - 0xe, 0x1130U);
    acc = (uint16_t)(step_cnt);
    if ((acc) != (attr_id)) { goto L_083b; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    cmp_lhs = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x66))); cmp_rhs = (uint16_t)(0x0U);
    goto L_075f;
L_083b:;
    acc = (uint16_t)(0x1U);
    goto L_076e;
L_0846:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xc)));
    goto L_00bb;
L_0853:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x12)));
    goto L_00bb;
L_0860:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x10)));
    goto L_00bb;
L_086d:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x60)));
    goto L_00bb;
L_087a:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x5c)));
    goto L_00bb;
L_0887:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x66)));
    goto L_00bb;
L_0894:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x5e)));
    goto L_00bb;
L_08a1:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x68)));
    goto L_00bb;
L_08ae:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x64)));
    goto L_00bb;
L_08bb:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x56)));
    goto L_00bb;
L_08c8:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x62)));
    goto L_00bb;
L_08d5:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xe)));
    goto L_00bb;
L_08e2:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
L_08e9:;
    return acc;
}

/* ============================================================================
 * 9CBA:08EF (phys 0x9D48F..0x9D59A, size=268B)
 * Trace descriptor class (Class 5): dispatch (jump-table dispatch)
 * ============================================================================ */
uint16_t trace_desc_dispatch(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9CBAU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)buf_seg; (void)sample_cnt;
    acc = trace_desc_eval(wfm_id, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_090e; }
    goto L_09f5;
L_090e:;
    acc = (uint16_t)(buf_off);
    acc = (uint16_t)((acc) - (0x4U));
    if ((uint16_t)(acc) <= (uint16_t)(0x16U)) { goto L_091c; }
    goto L_09f5;
L_091c:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0953;
    case 1U: goto L_09f5;
    case 2U: goto L_095f;
    case 3U: goto L_09f5;
    case 4U: goto L_096b;
    case 5U: goto L_09f5;
    case 6U: goto L_0976;
    case 7U: goto L_09f5;
    case 8U: goto L_0981;
    case 9U: goto L_09f5;
    case 10U: goto L_09f5;
    case 11U: goto L_09f5;
    case 12U: goto L_09ce;
    case 13U: goto L_09c3;
    case 14U: goto L_09e4;
    case 15U: goto L_09d9;
    case 16U: goto L_09f5;
    case 17U: goto L_09f5;
    case 18U: goto L_098c;
    case 19U: goto L_0997;
    case 20U: goto L_09a2;
    case 21U: goto L_09ad;
    case 22U: goto L_09b8;
    default: break;
    }
L_0953:;
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    acc = (uint16_t)((acc) + (0x14U));
    goto L_09ed;
L_095f:;
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    acc = (uint16_t)((acc) + (0x18U));
    goto L_09ed;
L_096b:;
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    acc = (uint16_t)((acc) + (0x20U));
    goto L_09ed;
L_0976:;
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    acc = (uint16_t)((acc) + (0x24U));
    goto L_09ed;
L_0981:;
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    acc = (uint16_t)((acc) + (0x28U));
    goto L_09ed;
L_098c:;
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    acc = (uint16_t)((acc) + (0x2CU));
    goto L_09ed;
L_0997:;
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    acc = (uint16_t)((acc) + (0x30U));
    goto L_09ed;
L_09a2:;
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    acc = (uint16_t)((acc) + (0x34U));
    goto L_09ed;
L_09ad:;
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    acc = (uint16_t)((acc) + (0x38U));
    goto L_09ed;
L_09b8:;
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    acc = (uint16_t)((acc) + (0x3CU));
    goto L_09ed;
L_09c3:;
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    acc = (uint16_t)((acc) + (0x44U));
    goto L_09ed;
L_09ce:;
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    acc = (uint16_t)((acc) + (0x40U));
    goto L_09ed;
L_09d9:;
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    acc = (uint16_t)((acc) + (0x4CU));
    goto L_09ed;
L_09e4:;
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    acc = (uint16_t)((acc) + (0x48U));
L_09ed:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
L_09f5:;
    return acc;
}

/* ============================================================================
 * 9CBA:09FB (phys 0x9D59B..0x9D630, size=150B)
 * Trace descriptor class (Class 5): coord
 * ============================================================================ */
uint16_t trace_desc_coord(uint16_t wfm_id)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, frame_bp = 0U;
    src_reg = (uint16_t)(wfm_id);
    status = (uint16_t)(0x1U);
    acc = param_channel_cfg_set(src_reg, 0x28U, frame_bp - 2, 0x1130U);
    status = (uint16_t)(0x0U);
    acc = param_wfm_attr_get(src_reg, 0x11U, frame_bp - 2, 0x1130U);
    if ((status) != (0x1U)) { goto L_0a8b; }
    acc = wfm_stream_dispatch_3(src_reg);
    acc = param_timebase_get(src_reg, 0x1U, frame_bp - 4, 0x1130U);
    acc = param_timebase_set(src_reg, 0x1U, frame_bp - 4, 0x1130U);
    acc = param_timebase_get(src_reg, 0x7U, frame_bp - 4, 0x1130U);
    acc = param_timebase_set(src_reg, 0x7U, frame_bp - 4, 0x1130U);
L_0a8b:;
    return acc;
}

/* ============================================================================
 * 9CBA:0A91 (phys 0x9D631..0x9DCAF, size=1663B)
 * Parameter DB Class 5 (trace_desc) SET handler
 * ============================================================================ */
uint16_t param_trace_desc_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9CBAU, ext_seg = 0x9CBAU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)val_off; (void)val_seg; (void)cur_val; (void)limit_val; (void)tmp_val; (void)fp_acc; (void)fp_tmp;
    src_reg = (uint16_t)(attr_id);
    acc = trace_desc_eval(src_reg, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0ab1; }
    goto L_110a;
L_0ab1:;
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x2DU)) { goto L_0abc; }
    goto L_110a;
L_0abc:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0b21;
    case 1U: goto L_0b2f;
    case 2U: goto L_0df5;
    case 3U: goto L_0e04;
    case 4U: goto L_0e13;
    case 5U: goto L_110a;
    case 6U: goto L_0e89;
    case 7U: goto L_110a;
    case 8U: goto L_110a;
    case 9U: goto L_110a;
    case 10U: goto L_110a;
    case 11U: goto L_110a;
    case 12U: goto L_110a;
    case 13U: goto L_110a;
    case 14U: goto L_0f6f;
    case 15U: goto L_0fe2;
    case 16U: goto L_0f2f;
    case 17U: goto L_0f3f;
    case 18U: goto L_0f4f;
    case 19U: goto L_0f5f;
    case 20U: goto L_0eb3;
    case 21U: goto L_0ec2;
    case 22U: goto L_0ed1;
    case 23U: goto L_0f05;
    case 24U: goto L_110a;
    case 25U: goto L_110a;
    case 26U: goto L_110a;
    case 27U: goto L_0ff1;
    case 28U: goto L_110a;
    case 29U: goto L_1000;
    case 30U: goto L_100f;
    case 31U: goto L_103c;
    case 32U: goto L_105a;
    case 33U: goto L_1069;
    case 34U: goto L_110a;
    case 35U: goto L_110a;
    case 36U: goto L_10b7;
    case 37U: goto L_110a;
    case 38U: goto L_1087;
    case 39U: goto L_10c5;
    case 40U: goto L_102d;
    case 41U: goto L_101e;
    case 42U: goto L_104b;
    case 43U: goto L_1078;
    case 44U: goto L_10d3;
    case 45U: goto L_1095;
    default: break;
    }
L_0b21:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_110a;
L_0b2f:;
    acc = param_trace_state_get(src_reg, 0x3U, frame_bp - 0x10, 0x1130U);
    acc = rom_display_lock_update(0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x50)));
    if ((acc) == (0x3U)) { goto L_0b54; }
    goto L_0c7e;
L_0b54:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg))) == (0x0U)) { goto L_0b5f; }
    goto L_0c7e;
L_0b5f:;
    acc = wfm_attr_ipc_send_2();
    limit_val = (uint16_t)(0x1U);
    acc = param_wfm_attr_set(src_reg, 0x2U, frame_bp - 0xa, 0x1130U);
    limit_val = (uint16_t)(0x0U);
    acc = param_channel_cfg_set(src_reg, 0x2AU, frame_bp - 0xa, 0x1130U);
    mem_wr16(0x1FB5U, 0x03DCU, (uint16_t)(src_reg));
    acc = rom_ipc_send(5U, 0xF004U, mem_rd16(0x9CBAU, (uint16_t)(0x1d72)), mem_rd16(0x9CBAU, (uint16_t)(0x1d74)), 0xAU, 0x1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x50), (uint16_t)(0x0U));
    attr_val = (uint16_t)(0x0U);
    acc = param_channel_cfg_set(src_reg, 0x5U, frame_bp - 0xe, 0x1130U);
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x25U, 0x1U, 0U, frame_bp - 0xe); /* param_db_get */
    acc = param_channel_cfg_set(src_reg, 0x25U, frame_bp - 0xe, 0x1130U);
    acc = param_channel_cfg_get(src_reg, 0x4U, frame_bp - 8, 0x1130U);
    acc = param_channel_cfg_set(src_reg, 0x4U, frame_bp - 8, 0x1130U);
    acc = channel_cfg_copy_buf(src_reg);
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x50), (uint16_t)(acc));
    limit_val = (uint16_t)(0x0U);
    acc = param_wfm_attr_set(src_reg, 0x2U, frame_bp - 0xa, 0x1130U);
    acc = wfm_attr_eval_3();
    acc = trace_desc_process_3(src_reg, flags);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0c7e; }
    tmp_val = (uint16_t)(0x1400U);
    acc = param_horiz_cfg_set(flags, 0x3U, frame_bp - 8, 0x1130U);
L_0c7e:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x50), (uint16_t)(acc));
    if ((acc) == (0x1U)) { goto L_0c92; }
    goto L_0d2b;
L_0c92:;
    attr_val = (uint16_t)(0x1U);
    acc = param_channel_cfg_set(src_reg, 0x5U, frame_bp - 0xe, 0x1130U);
    acc = param_channel_cfg_set(src_reg, 0x25U, frame_bp - 0xe, 0x1130U);
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x25U, 0x1U, 0U, frame_bp - 0xe); /* param_db_get */
    if ((attr_val) != (0x0U)) { goto L_0ceb; }
    acc = param_channel_cfg_set(src_reg, 0x25U, frame_bp - 0xe, 0x1130U);
L_0ceb:;
    cur_val = (uint16_t)(0x1U);
    acc = param_channel_cfg_set(src_reg, 0x8U, frame_bp - 6, 0x1130U);
    limit_val = (uint16_t)(0x1U);
    acc = param_channel_cfg_set(src_reg, 0x2AU, frame_bp - 0xa, 0x1130U);
    acc = param_channel_cfg_set(src_reg, 0x26U, frame_bp - 0xa, 0x1130U);
    goto L_0dea;
L_0d2b:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x50)));
    if ((acc) == (0x3U)) { goto L_0d39; }
    goto L_0ded;
L_0d39:;
    limit_val = (uint16_t)(0x1U);
    acc = param_wfm_attr_set(src_reg, 0x2U, frame_bp - 0xa, 0x1130U);
    acc = param_channel_cfg_set(src_reg, 0x2AU, frame_bp - 0xa, 0x1130U);
    attr_val = (uint16_t)(0x1U);
    acc = param_channel_cfg_set(src_reg, 0x25U, frame_bp - 0xe, 0x1130U);
    acc = param_channel_cfg_set(src_reg, 0x5U, frame_bp - 0xe, 0x1130U);
    cur_val = (uint16_t)(0x1U);
    acc = param_channel_cfg_set(src_reg, 0x8U, frame_bp - 6, 0x1130U);
    acc = channel_cfg_copy_buf(src_reg);
    limit_val = (uint16_t)(0x0U);
    acc = param_channel_cfg_set(src_reg, 0x26U, frame_bp - 0xa, 0x1130U);
    acc = param_wfm_attr_set(src_reg, 0x2U, frame_bp - 0xa, 0x1130U);
    tmp_val = (uint16_t)(0x800U);
    acc = param_horiz_cfg_set(flags, 0x3U, frame_bp - 8, 0x1130U);
L_0dea:;
L_0ded:;
    acc = rom_display_unlock_update(0U);
    goto L_110a;
L_0df5:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(acc));
    goto L_110a;
L_0e04:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x52), (uint16_t)(acc));
    goto L_110a;
L_0e13:;
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9CBAU, (uint16_t)(0x1d7a))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    base_reg = (uint16_t)((base_reg) + (mem_rd16(0x9CBAU, (uint16_t)(0x1d76))));
    ext_seg = (uint16_t)(mem_rd16(0x9CBAU, (uint16_t)(0x1d78)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    mem_fpu_wr32(ext_seg, (uint16_t)(base_reg + 4), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x14), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
L_0e3b:;
    acc = trace_desc_fpu_scale(dst_reg, status);
L_0e44:;
L_0e47:;
    acc = param_wfm_attr_get(src_reg, 0x8U, frame_bp - 0xc, 0x1130U);
    if ((step_cnt) == (0x2U)) { goto L_0e62; }
    goto L_110a;
L_0e62:;
    limit_val = (uint16_t)(0x2U);
    acc = param_wfm_attr_set(src_reg, 0x4U, frame_bp - 0xa, 0x1130U);
    limit_val = (uint16_t)(0x0U);
    acc = (uint16_t)(0x2U);
    goto L_1100;
L_0e89:;
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9CBAU, (uint16_t)(0x1d7a))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    base_reg = (uint16_t)((base_reg) + (mem_rd16(0x9CBAU, (uint16_t)(0x1d76))));
    ext_seg = (uint16_t)(mem_rd16(0x9CBAU, (uint16_t)(0x1d78)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    mem_fpu_wr32(ext_seg, (uint16_t)(base_reg + 8), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x18), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
    goto L_0e3b;
L_0eb3:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(acc));
    goto L_110a;
L_0ec2:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x54), (uint16_t)(acc));
    goto L_110a;
L_0ed1:;
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9CBAU, (uint16_t)(0x1d7a))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    base_reg = (uint16_t)((base_reg) + (mem_rd16(0x9CBAU, (uint16_t)(0x1d76))));
    ext_seg = (uint16_t)(mem_rd16(0x9CBAU, (uint16_t)(0x1d78)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    mem_fpu_wr32(ext_seg, (uint16_t)(base_reg + 0xc), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x2c), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
L_0ef9:;
    acc = trace_desc_fpu_scale_2(dst_reg, status);
    goto L_0e44;
L_0f05:;
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9CBAU, (uint16_t)(0x1d7a))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    base_reg = (uint16_t)((base_reg) + (mem_rd16(0x9CBAU, (uint16_t)(0x1d76))));
    ext_seg = (uint16_t)(mem_rd16(0x9CBAU, (uint16_t)(0x1d78)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    mem_fpu_wr32(ext_seg, (uint16_t)(base_reg + 0x10), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x30), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
    goto L_0ef9;
L_0f2f:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x40), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
    goto L_110a;
L_0f3f:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x44), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
    goto L_110a;
L_0f4f:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x48), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
    goto L_110a;
L_0f5f:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x4c), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
    goto L_110a;
L_0f6f:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x58), (uint16_t)(acc));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x58))) == (0x0U)) { goto L_0f84; }
    goto L_110a;
L_0f84:;
    fp_acc = mem_fpu_rd32_bits(mem_rd32(0x9CBAU, (uint16_t)(0x1d80)));
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F9CA_00C9(0U);
    mem_wr16(0x1FB5U, 0x0002U, (uint16_t)(acc));
    mem_wr16(0x1FB5U, 0x0004U, (uint16_t)(data_reg));
    fp_acc = mem_fpu_rd32(0x1FB5U, 0x0002U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x48), (mem_fpu_rd32(0x1FB5U, 0x0002U)));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x40), (mem_fpu_rd32(0x1FB5U, 0x0002U)));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(0x9CBAU, (uint16_t)(0x1d84)));
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F9CA_00C9(0U);
    mem_wr16(0x1FB5U, 0x0002U, (uint16_t)(acc));
    mem_wr16(0x1FB5U, 0x0004U, (uint16_t)(data_reg));
    fp_acc = mem_fpu_rd32(0x1FB5U, 0x0002U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x4c), (mem_fpu_rd32(0x1FB5U, 0x0002U)));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x44), (mem_fpu_rd32(0x1FB5U, 0x0002U)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x62), (uint16_t)(0x1U));
    goto L_0e47;
L_0fe2:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x5a), (uint16_t)(acc));
    goto L_110a;
L_0ff1:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(acc));
    goto L_110a;
L_1000:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(acc));
    goto L_110a;
L_100f:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(acc));
    goto L_110a;
L_101e:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x12), (uint16_t)(acc));
    goto L_110a;
L_102d:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(acc));
    goto L_110a;
L_103c:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x5c), (uint16_t)(acc));
    goto L_110a;
L_104b:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x66), (uint16_t)(acc));
    goto L_110a;
L_105a:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x60), (uint16_t)(acc));
    goto L_110a;
L_1069:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x5e), (uint16_t)(acc));
    goto L_110a;
L_1078:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x68), (uint16_t)(acc));
    goto L_110a;
L_1087:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x64), (uint16_t)(acc));
    goto L_110a;
L_1095:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x56), (uint16_t)(acc));
    if ((acc) != (0x1U)) { goto L_10ad; }
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x64), (uint16_t)(0x0U));
    goto L_110a;
L_10ad:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x64), (uint16_t)(0x1U));
    goto L_110a;
L_10b7:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x62), (uint16_t)(acc));
    goto L_110a;
L_10c5:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xe), (uint16_t)(acc));
    goto L_110a;
L_10d3:;
    limit_val = (uint16_t)(0x1U);
    acc = param_wfm_attr_set(src_reg, 0x4U, frame_bp - 0xa, 0x1130U);
    acc = trace_desc_coord(src_reg);
    limit_val = (uint16_t)(0x0U);
    acc = (uint16_t)(0x4U);
L_1100:;
    acc = param_wfm_attr_set(src_reg, acc, 0U, 0U);
L_110a:;
    return acc;
}

/* ============================================================================
 * 9CBA:1110 (phys 0x9DCB0..0x9DCF9, size=74B)
 * Trace descriptor class (Class 5): eval
 * ============================================================================ */
uint16_t trace_desc_eval(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9CBAU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)buf_off; (void)buf_seg;
    src_reg = (uint16_t)(wfm_id);
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_1154; }
    if ((int16_t)(src_reg) > (int16_t)(0x8U)) { goto L_1154; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9CBAU, (uint16_t)(0x1d88))));
    data_seg = (uint16_t)(mem_rd16(0x9CBAU, (uint16_t)(0x1d8a)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0x1U)) { goto L_1154; }
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9CBAU, (uint16_t)(0x1d90))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0x9CBAU, (uint16_t)(0x1d8c))));
    data_reg = (uint16_t)(mem_rd16(0x9CBAU, (uint16_t)(0x1d8e)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
    acc = (uint16_t)(0x1U);
    goto L_1156;
L_1154:;
    acc = (uint16_t)((acc) - (acc));
L_1156:;
    return acc;
}

/* ============================================================================
 * 9CBA:115A (phys 0x9DCFA..0x9DD52, size=89B)
 * Trace descriptor class (Class 5): process
 * ============================================================================ */
uint16_t trace_desc_process_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9CBAU, ext_seg = 0x9CBAU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)scale_idx;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    src_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
L_1167:;
    if ((int16_t)(src_reg) >= (int16_t)(0x8U)) { goto L_1186; }
    acc = trace_desc_eval(src_reg, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_1192; }
    acc = (uint16_t)(wfm_id);
    if ((acc) == (0x1U)) { goto L_1195; }
L_1186:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    acc = (uint16_t)(0xFFFFU);
    goto L_11ad;
L_1192:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_1167;
L_1195:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x50)));
    if ((acc) != (mem_rd16(ext_seg, (uint16_t)(base_reg)))) { goto L_1192; }
    acc = (uint16_t)(src_reg);
    acc = (uint16_t)((acc) + 1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = (uint16_t)(src_reg);
L_11ad:;
    return acc;
}

/* ============================================================================
 * 9CBA:11B3 (phys 0x9DD53..0x9DEB2, size=352B)
 * Trace descriptor class (Class 5): fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t trace_desc_fpu_calc(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9CBAU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_acc; (void)fp_tmp;
    src_reg = (uint16_t)(wfm_id);
    cur_val = (uint16_t)(0xFFFFU);
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_11ca; }
    goto L_130a;
L_11ca:;
    if ((int16_t)(src_reg) < (int16_t)(0x8U)) { goto L_11d2; }
    goto L_130a;
L_11d2:;
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9CBAU, (uint16_t)(0x1d88))));
    data_seg = (uint16_t)(mem_rd16(0x9CBAU, (uint16_t)(0x1d8a)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (buf_off)) { goto L_11ea; }
    goto L_130a;
L_11ea:;
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9CBAU, (uint16_t)(0x1d88))));
    acc = (uint16_t)(buf_off);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    cur_val = (uint16_t)(0x1U);
    if ((buf_off) == (0x1U)) { goto L_1206; }
    goto L_130a;
L_1206:;
    acc = trace_desc_eval(src_reg, frame_bp - 4, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(src_reg));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0xFFFFU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(0xFFFFU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x52), (uint16_t)(0x2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x54), (uint16_t)(0x2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x50), (uint16_t)(0x0U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x9CBAU, (uint16_t)(0x1d5c)));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x14), (mem_fpu_rd64_bits(mem_rd64(0x9CBAU, (uint16_t)(0x1d5c)))));
    fp_acc = 0.0;
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x18), (0.0));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x9CBAU, (uint16_t)(0x1d5c)));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x2c), (mem_fpu_rd64_bits(mem_rd64(0x9CBAU, (uint16_t)(0x1d5c)))));
    fp_acc = 0.0;
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x30), (0.0));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(0x7U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x58), (uint16_t)(0x0U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(0x9CBAU, (uint16_t)(0x1d80)));
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F9CA_00C9(0U);
    mem_wr16(0x1FB5U, 0x0002U, (uint16_t)(acc));
    mem_wr16(0x1FB5U, 0x0004U, (uint16_t)(data_reg));
    fp_acc = mem_fpu_rd32(0x1FB5U, 0x0002U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x48), (mem_fpu_rd32(0x1FB5U, 0x0002U)));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x40), (mem_fpu_rd32(0x1FB5U, 0x0002U)));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(0x9CBAU, (uint16_t)(0x1d84)));
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F9CA_00C9(0U);
    mem_wr16(0x1FB5U, 0x0002U, (uint16_t)(acc));
    mem_wr16(0x1FB5U, 0x0004U, (uint16_t)(data_reg));
    fp_acc = mem_fpu_rd32(0x1FB5U, 0x0002U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x4c), (mem_fpu_rd32(0x1FB5U, 0x0002U)));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x44), (mem_fpu_rd32(0x1FB5U, 0x0002U)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x5c), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x66), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x60), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x5e), (uint16_t)(0x1U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x68), (uint16_t)(0x1U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x62), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xe), (uint16_t)(0xFFFFU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x64), (uint16_t)(0x1U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x56), (uint16_t)(0x0U));
    acc = trace_desc_fpu_scale(dst_reg, status);
    acc = trace_desc_fpu_scale_2(slot_idx, status);
L_130a:;
    acc = (uint16_t)(cur_val);
    return acc;
}

/* ============================================================================
 * 9CBA:1313 (phys 0x9DEB3..0x9DF0E, size=92B)
 * Trace descriptor class (Class 5): init_fields
 * ============================================================================ */
uint16_t trace_desc_init_fields(void)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0x9CBAU;
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_131a:;
    if ((int16_t)(src_reg) >= (int16_t)(0x8U)) { goto L_1334; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9CBAU, (uint16_t)(0x1d88))));
    data_seg = (uint16_t)(mem_rd16(0x9CBAU, (uint16_t)(0x1d8a)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_131a;
L_1334:;
    mem_wr16(0x1FB5U, 0x03D2U, (uint16_t)(0x1U));
    mem_wr16(0x1FB5U, 0x0000U, (uint16_t)(0x0U));
    mem_wr16(0x1FB5U, 0x0006U, (uint16_t)(0x0U));
    mem_wr16(0x1FB5U, 0x03D4U, (uint16_t)(0x0U));
    mem_wr16(0x1FB5U, 0x03D6U, (uint16_t)(0xF004U));
    mem_wr16(0x1FB5U, 0x03D8U, (uint16_t)(0x13U));
    return acc;
}

/* ============================================================================
 * 9CBA:136F (phys 0x9DF0F..0x9DFC5, size=183B)
 * Trace descriptor class (Class 5): fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t trace_desc_fpu_scale(uint16_t wfm_id, uint16_t buf_off)
{
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9CBAU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)status; (void)fp_tmp;
    fp_acc = (double)(int16_t)(mem_rd16(0x9CBAU, (uint16_t)(0x1d64)));
    fp_val = ((double)(int16_t)(mem_rd16(0x9CBAU, (uint16_t)(0x1d64))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x14)));
    cmp_lhs = ((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x14)))) < (fp_val)) ? 0U : (((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x14)))) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((cmp_lhs) != (cmp_rhs)) { goto L_13a1; }
    fp_acc = 1.0;
    fp_acc = (1.0 / mem_fpu_rd64_bits(mem_rd64(0x9CBAU, (uint16_t)(0x1d66))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    goto L_13ae;
L_13a1:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x14)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x14))) / mem_fpu_rd64_bits(mem_rd64(0x9CBAU, (uint16_t)(0x1d66))));
L_13ae:;
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x20), (fp_acc));
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0x20U));
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0x18U));
    acc = boxcar_fpu_scale(0x7FFEU, acc, buf_off, acc, buf_off);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x28), (fp_acc));
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0x20U));
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0x18U));
    acc = boxcar_fpu_scale(0x8002U, acc, buf_off, acc, buf_off);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x24), (fp_acc));
    status = (uint16_t)(0x1U);
    acc = param_channel_cfg_set(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0x28U, frame_bp - 2, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x62), (uint16_t)(0x1U));
    return acc;
}

/* ============================================================================
 * 9CBA:1426 (phys 0x9DFC6..0x9E07C, size=183B)
 * Trace descriptor class (Class 5): fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t trace_desc_fpu_scale_2(uint16_t wfm_id, uint16_t buf_off)
{
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9CBAU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)status; (void)fp_tmp;
    fp_acc = (double)(int16_t)(mem_rd16(0x9CBAU, (uint16_t)(0x1d64)));
    fp_val = ((double)(int16_t)(mem_rd16(0x9CBAU, (uint16_t)(0x1d64))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x34)));
    cmp_lhs = ((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x34)))) < (fp_val)) ? 0U : (((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x34)))) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((cmp_lhs) != (cmp_rhs)) { goto L_1458; }
    fp_acc = 1.0;
    fp_acc = (1.0 / mem_fpu_rd64_bits(mem_rd64(0x9CBAU, (uint16_t)(0x1d66))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    goto L_1465;
L_1458:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x2c)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x2c))) / mem_fpu_rd64_bits(mem_rd64(0x9CBAU, (uint16_t)(0x1d66))));
L_1465:;
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x34), (fp_acc));
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0x34U));
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0x30U));
    acc = boxcar_fpu_scale(0x7FFEU, acc, buf_off, acc, buf_off);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x3c), (fp_acc));
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0x34U));
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0x30U));
    acc = boxcar_fpu_scale(0x8002U, acc, buf_off, acc, buf_off);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x38), (fp_acc));
    status = (uint16_t)(0x1U);
    acc = param_channel_cfg_set(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0x28U, frame_bp - 2, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x62), (uint16_t)(0x1U));
    return acc;
}

/* ============================================================================
 * 9CBA:14DD (phys 0x9E07D..0x9E1BF, size=323B)
 * Trace descriptor class (Class 5): ipc_send (80287 FPU)
 * ============================================================================ */
uint16_t trace_desc_ipc_send(uint16_t wfm_id)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9CBAU, ext_seg = 0x9CBAU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)cur_val; (void)slot_idx; (void)status; (void)fp_acc; (void)fp_tmp;
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9CBAU, (uint16_t)(0x1d90))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0x9CBAU, (uint16_t)(0x1d8c))));
    data_reg = (uint16_t)(mem_rd16(0x9CBAU, (uint16_t)(0x1d8e)));
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(data_reg);
    acc = (uint16_t)((acc) + (0x18U));
    acc = (uint16_t)(limit_val);
    acc = (uint16_t)((acc) + (0x14U));
    acc = (uint16_t)(limit_val);
    acc = (uint16_t)((acc) + (0x40U));
    acc = (uint16_t)(limit_val);
    acc = (uint16_t)((acc) + (0x44U));
    acc = trace_desc_fpu_compare(acc, data_reg, acc, data_reg, acc, data_reg, acc, data_reg);
    acc = trace_desc_fpu_scale(limit_val, tmp_val);
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9CBAU, (uint16_t)(0x1d7a))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    src_reg = (uint16_t)(acc);
    src_reg = (uint16_t)((src_reg) + (mem_rd16(0x9CBAU, (uint16_t)(0x1d76))));
    ext_seg = (uint16_t)(mem_rd16(0x9CBAU, (uint16_t)(0x1d78)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x26)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x26) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x14)));
    mem_fpu_wr32(ext_seg, (uint16_t)(src_reg + 4), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x14)))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x14)));
    acc = rom_fpu_check_exception(2U, frame_bp - 0x2e, 0x1130U);
    acc = tbc_cmd_fpu_calc(wfm_id, 0U, 0U, 0U, 0U, 0U, 0U, 0U);
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9CBAU, (uint16_t)(0x1d7a))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    src_reg = (uint16_t)(acc);
    src_reg = (uint16_t)((src_reg) + (mem_rd16(0x9CBAU, (uint16_t)(0x1d76))));
    ext_seg = (uint16_t)(mem_rd16(0x9CBAU, (uint16_t)(0x1d78)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x26)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x26) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x18)));
    mem_fpu_wr32(ext_seg, (uint16_t)(src_reg + 8), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x18)))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x18)));
    acc = rom_fpu_check_exception(0U);
    acc = cal_verify_fpu_calc_3(wfm_id, 0U, 0U, 0U, 0U, 0U);
    acc = (uint16_t)(0xF000U);
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(0x155U);
    acc = rom_ipc_send(5U, mem_rd16(0x264BU, 0x0002U), frame_bp - 0x22, 0x1130U, 0x22U, 0x1U);
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x1897U, 0x048EU));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x26)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x26) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x50)));
    if ((acc) == (0x1U)) { goto L_15ea; }
L_15ea:;
    acc = (uint16_t)(limit_val);
    acc = (uint16_t)((acc) + (0x30U));
    acc = (uint16_t)(limit_val);
    acc = (uint16_t)((acc) + (0x2CU));
    acc = (uint16_t)(limit_val);
    acc = (uint16_t)((acc) + (0x48U));
    acc = (uint16_t)(limit_val);
    acc = (uint16_t)((acc) + (0x4CU));
    acc = trace_desc_fpu_compare(acc, tmp_val, acc, tmp_val, acc, tmp_val, acc, tmp_val);
    return acc;
}

/* ============================================================================
 * 9E1C:0000 (phys 0x9E1C0..0x9E288, size=201B)
 * Trace source linkage helper: ipc_send (80287 FPU)
 * ============================================================================ */
uint16_t trace_link_ipc_send(uint16_t wfm_id)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9E1CU, ext_seg = 0x9E1CU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)cur_val; (void)slot_idx; (void)status; (void)fp_acc; (void)fp_tmp; (void)data_reg;
    acc = trace_desc_fpu_scale_2(0U, 0U);
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9E1CU, (uint16_t)(0x1d7a))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    src_reg = (uint16_t)(acc);
    src_reg = (uint16_t)((src_reg) + (mem_rd16(0x9E1CU, (uint16_t)(0x1d76))));
    ext_seg = (uint16_t)(mem_rd16(0x9E1CU, (uint16_t)(0x1d78)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x26)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x26) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x2c)));
    mem_fpu_wr32(ext_seg, (uint16_t)(src_reg + 0xc), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x2c)))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x2c)));
    acc = rom_fpu_check_exception(2U, frame_bp - 0x2e, 0x1130U);
    acc = tbc_cmd_fpu_calc(wfm_id, 0x1U, 0U, 0U, 0U, 0U, 0U, 0U);
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9E1CU, (uint16_t)(0x1d7a))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    src_reg = (uint16_t)(acc);
    src_reg = (uint16_t)((src_reg) + (mem_rd16(0x9E1CU, (uint16_t)(0x1d76))));
    ext_seg = (uint16_t)(mem_rd16(0x9E1CU, (uint16_t)(0x1d78)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x26)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x26) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x30)));
    mem_fpu_wr32(ext_seg, (uint16_t)(src_reg + 0x10), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x30)))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x30)));
    acc = rom_fpu_check_exception(0U);
    acc = cal_verify_fpu_calc_3(wfm_id, 0x1U, 0U, 0U, 0U, 0U);
    acc = (uint16_t)(0xF000U);
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(0x156U);
    acc = rom_ipc_send(5U, mem_rd16(0xFFFFU, 0xFFFFU), frame_bp - 0x22, 0x1130U, 0x22U, 0x1U);
    acc = rom_vrtx_sem_post(1U, mem_rd16(0xFFFFU, 0xFFFFU));
    acc = rom_sub_FAD2_0085(0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x26)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x26) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x58), (uint16_t)(0x1U));
    return acc;
}

/* ============================================================================
 * 9CBA:16E9 (phys 0x9E289..0x9E334, size=172B)
 * Trace descriptor class (Class 5): fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t trace_desc_fpu_calc_2(uint16_t wfm_id)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9CBAU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)slot_idx; (void)status; (void)fp_acc; (void)fp_tmp;
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9CBAU, (uint16_t)(0x1d90))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0x9CBAU, (uint16_t)(0x1d8c))));
    data_reg = (uint16_t)(mem_rd16(0x9CBAU, (uint16_t)(0x1d8e)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x14)));
    acc = rom_fpu_check_exception(2U, frame_bp - 0xc, 0x1130U);
    acc = tbc_cmd_fpu_calc(wfm_id, 0U, 0U, 0U, 0U, 0U, 0U, 0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x18)));
    acc = rom_fpu_check_exception(0U);
    acc = cal_verify_fpu_calc_3(wfm_id, 0U, 0U, 0U, 0U, 0U);
    acc = ui_refresh_all_primary();
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x50)));
    if ((acc) != (0x1U)) { goto L_178f; }
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x2c)));
    acc = rom_fpu_check_exception(2U, frame_bp - 0xc, 0x1130U);
    acc = tbc_cmd_fpu_calc(wfm_id, 0x1U, 0U, 0U, 0U, 0U, 0U, 0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x30)));
    acc = rom_fpu_check_exception(0U);
    acc = cal_verify_fpu_calc_3(wfm_id, 0x1U, 0U, 0U, 0U, 0U);
    acc = ui_refresh_all_secondary();
L_178f:;
    return acc;
}

/* ============================================================================
 * 9CBA:1795 (phys 0x9E335..0x9E36F, size=59B)
 * Trace descriptor class (Class 5): fpu_compare (80287 FPU)
 * ============================================================================ */
uint16_t trace_desc_fpu_compare(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags, uint16_t aux_val)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9CBAU, ext_seg = 0x9CBAU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)wfm_id; (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)scale_idx; (void)mode; (void)flags; (void)aux_val; (void)fp_acc; (void)fp_tmp;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    cmp_lhs = ((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))) < (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg))))) ? 0U : (((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))) > (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_17c3; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x9CBAU, (uint16_t)(0x1d5c)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (mem_fpu_rd64_bits(mem_rd64(0x9CBAU, (uint16_t)(0x1d5c)))));
    fp_acc = 0.0;
L_17c3:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    cmp_lhs = ((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))) < (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg))))) ? 0U : (((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))) > (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg))))) ? 2U : 1U); cmp_rhs = 1U;
    return acc;
}

/* ============================================================================
 * 9E1C:01B0 (phys 0x9E370..0x9E4CE, size=351B)
 * Trace source linkage helper: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t trace_link_fpu_scale(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags, uint16_t aux_val)
{
    double fp_delta = 0.0;
    double fp_max = 0.0;
    double fp_min = 0.0;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9E1CU, ext_seg = 0x9E1CU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)wfm_id; (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)scale_idx; (void)mode; (void)flags; (void)aux_val; (void)fp_tmp;
    acc = rom_fpu_status_to_flags(0U);
    if ((cmp_lhs) != (cmp_rhs)) { goto L_01cc; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x9E1CU, (uint16_t)(0x1d5c)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (mem_fpu_rd64_bits(mem_rd64(0x9E1CU, (uint16_t)(0x1d5c)))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    goto L_0303;
L_01cc:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))) - mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg))));
    fp_acc = (fp_acc / mem_fpu_rd64_bits(mem_rd64(0x9E1CU, (uint16_t)(0x1daa))));
    fp_min = (fp_acc);
    fp_acc = fp_min;
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F9E6_0078(0U);
    fp_max = (fp_min);
    fp_acc = fp_max;
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F8BB_0000(0U);
    fp_delta = (fp_max);
    fp_acc = fp_max;
    fp_acc = (fp_max - fp_delta);
    acc = rom_fpu_check_exception(0U);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x9E1CU, (uint16_t)(0x1db2)));
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F9E6_00B4(0U);
    fp_offset = (mem_fpu_rd64_bits(mem_rd64(0x9E1CU, (uint16_t)(0x1db2))));
    fp_acc = fp_offset;
    cmp_lhs = ((fp_offset) < (mem_fpu_rd64_bits(mem_rd64(0x9E1CU, (uint16_t)(0x1dba))))) ? 0U : (((fp_offset) > (mem_fpu_rd64_bits(mem_rd64(0x9E1CU, (uint16_t)(0x1dba))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) > (uint16_t)(cmp_rhs)) { goto L_0266; }
    fp_acc = fp_delta;
    acc = rom_fpu_check_exception(0U);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x9E1CU, (uint16_t)(0x1db2)));
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F9E6_00B4(0U);
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0x9E1CU, (uint16_t)(0x1db2))) * mem_fpu_rd64_bits(mem_rd64(0x9E1CU, (uint16_t)(0x1dba))));
    goto L_02bd;
L_0266:;
    fp_acc = fp_offset;
    cmp_lhs = ((fp_offset) < (mem_fpu_rd64_bits(mem_rd64(0x9E1CU, (uint16_t)(0x1dc2))))) ? 0U : (((fp_offset) > (mem_fpu_rd64_bits(mem_rd64(0x9E1CU, (uint16_t)(0x1dc2))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) > (uint16_t)(cmp_rhs)) { goto L_029b; }
    fp_acc = fp_delta;
    acc = rom_fpu_check_exception(0U);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x9E1CU, (uint16_t)(0x1db2)));
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F9E6_00B4(0U);
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0x9E1CU, (uint16_t)(0x1db2))) * mem_fpu_rd64_bits(mem_rd64(0x9E1CU, (uint16_t)(0x1dc2))));
    goto L_02bd;
L_029b:;
    fp_acc = fp_delta;
    fp_acc = (fp_delta + mem_fpu_rd64_bits(mem_rd64(0x9E1CU, (uint16_t)(0x1d5c))));
    acc = rom_fpu_check_exception(0U);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x9E1CU, (uint16_t)(0x1db2)));
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F9E6_00B4(0U);
L_02bd:;
    fp_scale = (fp_acc);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))) + mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg))));
    fp_acc = (fp_acc / mem_fpu_rd64_bits(mem_rd64(0x9E1CU, (uint16_t)(0x1dba))));
    fp_min = (fp_acc);
    fp_acc = fp_min;
    fp_acc = (fp_min / fp_scale);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F8BB_0000(0U);
    fp_acc = (fp_acc * fp_scale);
    fp_val = (fp_acc);
    fp_acc = fp_scale;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (fp_scale));
    fp_acc = fp_val;
L_0303:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x16)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x16) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (fp_acc));
    return acc;
}

/* ============================================================================
 * 9CBA:192F (phys 0x9E4CF..0x9E5ED, size=287B)
 * Trace descriptor class (Class 5): coord
 * ============================================================================ */
uint16_t trace_desc_coord_2(uint16_t wfm_id)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9CBAU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)step_cnt; (void)tmp_val; (void)data_reg;
    acc = (uint16_t)(mem_rd16(0x1FB5U, 0x0000U));
    if ((acc) != (0x1U)) { goto L_1946; }
    goto L_1a48;
L_1946:;
    tmp_val = (uint16_t)(0x0U);
    step_cnt = (uint16_t)(0x0U);
    dst_reg = (uint16_t)((dst_reg) - (dst_reg));
L_1952:;
    acc = math_dep_find_stream(0x1U, frame_bp - 8, 0x1130U, frame_bp - 0xc, 0x1130U);
    limit_val = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_1972; }
    goto L_1a3f;
L_1972:;
    acc = param_math_dep_get(limit_val, 0x2U, frame_bp - 4, 0x1130U);
    acc = param_trace_base_get(slot_idx, 0x3U, frame_bp - 6, 0x1130U);
    acc = (uint16_t)(cur_val);
    if ((acc) != (wfm_id)) { goto L_1952; }
    src_reg = (uint16_t)((src_reg) - (src_reg));
    status = (uint16_t)(0x0U);
L_19a9:;
    if ((int16_t)(status) >= (int16_t)(0x8U)) { goto L_1952; }
    acc = param_wfm_attr_get(status, 0x1U, frame_bp - 0xe, 0x1130U);
    if ((attr_val) != (0x0U)) { goto L_1a39; }
    acc = param_wfm_attr_get(status, 0x8U, frame_bp - 0x10, 0x1130U);
    if ((flags) != (0x3U)) { goto L_1a39; }
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9CBAU, (uint16_t)(0x1dce))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    base_reg = (uint16_t)((base_reg) + (mem_rd16(0x9CBAU, (uint16_t)(0x1dca))));
    data_seg = (uint16_t)(mem_rd16(0x9CBAU, (uint16_t)(0x1dcc)));
    base_reg = (uint16_t)((base_reg) + (cnt_reg));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg)));
    if ((acc) != (0x1U)) { goto L_1a39; }
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_1a2e; }
    dst_reg = (uint16_t)((dst_reg) | (dst_reg));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_1a17; }
    acc = wfm_attr_ipc_send_2();
    dst_reg = (uint16_t)(0x1U);
L_1a17:;
    acc = param_trace_base_set(slot_idx, 0xCU, frame_bp - 0xc, 0x1130U);
    src_reg = (uint16_t)(0x1U);
L_1a2e:;
    acc = trace_desc_coord(status);
L_1a39:;
    status = (uint16_t)((status) + 1U);
    goto L_19a9;
L_1a3f:;
    dst_reg = (uint16_t)((dst_reg) | (dst_reg));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_1a48; }
    acc = wfm_attr_eval_3();
L_1a48:;
    return acc;
}

/* ============================================================================
 * 9CBA:1A4E (phys 0x9E5EE..0x9E6BA, size=205B)
 * Trace descriptor class (Class 5): coord
 * ============================================================================ */
uint16_t trace_desc_coord_3(uint16_t wfm_id)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    acc = (uint16_t)(mem_rd16(0x1FB5U, 0x0000U));
    if ((acc) != (0x1U)) { goto L_1a65; }
    goto L_1b15;
L_1a65:;
    dst_reg = (uint16_t)((dst_reg) - (dst_reg));
    status = (uint16_t)(0x0U);
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_1a6e:;
    if ((int16_t)(src_reg) < (int16_t)(0x8U)) { goto L_1a76; }
    goto L_1afb;
L_1a76:;
    acc = param_wfm_attr_get(src_reg, 0x1U, frame_bp - 4, 0x1130U);
    if ((slot_idx) != (0x0U)) { goto L_1af7; }
    acc = param_wfm_attr_get(src_reg, 0x8U, frame_bp - 8, 0x1130U);
    if ((tmp_val) != (0x3U)) { goto L_1af7; }
    acc = param_trace_state_get(src_reg, 0x3U, frame_bp - 6, 0x1130U);
    acc = (uint16_t)(wfm_id);
    if ((acc) != (cur_val)) { goto L_1af7; }
    dst_reg = (uint16_t)((dst_reg) | (dst_reg));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_1ad1; }
    acc = wfm_attr_ipc_send_2();
    dst_reg = (uint16_t)(0x1U);
    status = (uint16_t)(0x1U);
L_1ad1:;
    acc = wfm_attr_coord_3(0x1U, src_reg, 0U);
    acc = trace_desc_coord(src_reg);
    acc = wfm_attr_coord_3(acc, src_reg, 0U);
L_1af7:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_1a6e;
L_1afb:;
    if ((status) == (0x0U)) { goto L_1b0c; }
    acc = trace_base_process_3(wfm_id);
L_1b0c:;
    dst_reg = (uint16_t)((dst_reg) | (dst_reg));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_1b15; }
    acc = wfm_attr_eval_3();
L_1b15:;
    return acc;
}

/* ============================================================================
 * 9CBA:1B1B (phys 0x9E6BB..0x9E7DC, size=290B)
 * Trace descriptor class (Class 5): coord
 * ============================================================================ */
uint16_t trace_desc_coord_4(uint16_t wfm_id)
{
    uint16_t attr_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9CBAU, ext_seg = 0x9CBAU;
    (void)data_reg;
    src_reg = (uint16_t)(wfm_id);
    if ((int16_t)(src_reg) < (int16_t)(0x8U)) { goto L_1b8c; }
    acc = acq_main_copy_buf(src_reg, frame_bp - 0xdc, 0x1130U, 0U);
    acc = cal_mgr_fpu_calc(frame_bp - 0xdc, 0x1130U);
    limit_val = (uint16_t)(acc);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9CBAU, (uint16_t)(0x1dd4))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9CBAU, (uint16_t)(0x1dd0))));
    data_seg = (uint16_t)(mem_rd16(0x9CBAU, (uint16_t)(0x1dd2)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0xC00U)) != (0U)) { goto L_1b69; }
    goto L_1c35;
L_1b69:;
    acc = param_vertical_cfg_get(limit_val, 0x7U, frame_bp - 0x26, 0x1130U);
    if ((attr_val) != (0x1U)) { goto L_1b86; }
    goto L_1c35;
L_1b86:;
    acc = (uint16_t)(0x1U);
    goto L_1c37;
L_1b8c:;
    acc = param_trace_desc_get(src_reg, 0x1U, frame_bp - 2, 0x1130U);
    if ((status) != (0x1U)) { goto L_1ba7; }
    goto L_1c35;
L_1ba7:;
    acc = param_trace_desc_get(src_reg, 0x1BU, frame_bp - 4, 0x1130U);
    if ((slot_idx) == (0x2U)) { goto L_1bc5; }
    if ((slot_idx) != (0x3U)) { goto L_1c35; }
L_1bc5:;
    acc = math_dep_process(src_reg, frame_bp - 0x1c, 0x1130U);
    tmp_val = (uint16_t)(acc);
    if ((tmp_val) == (0x0U)) { goto L_1b86; }
    step_cnt = (uint16_t)(0x0U);
L_1be1:;
    acc = (uint16_t)(step_cnt);
    if ((int16_t)(acc) >= (int16_t)(tmp_val)) { goto L_1b86; }
    base_reg = (uint16_t)(step_cnt);
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x1U) & 15U)));
    base_reg = (uint16_t)((base_reg) + (frame_bp));
    ext_seg = (uint16_t)(0x1130U);
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg - 0x1c)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9CBAU, (uint16_t)(0x1dd4))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9CBAU, (uint16_t)(0x1dd0))));
    data_seg = (uint16_t)(mem_rd16(0x9CBAU, (uint16_t)(0x1dd2)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0xC00U)) == (0U)) { goto L_1c35; }
    dst_reg = (uint16_t)(step_cnt);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (frame_bp));
    data_seg = (uint16_t)(0x1130U);
    acc = param_vertical_cfg_get(mem_rd16(data_seg, (uint16_t)(dst_reg - 0x1c)), 0x7U, frame_bp - 0x26, 0x1130U);
    if ((attr_val) == (0x1U)) { goto L_1c35; }
    step_cnt = (uint16_t)((step_cnt) + 1U);
    goto L_1be1;
L_1c35:;
    acc = (uint16_t)((acc) - (acc));
L_1c37:;
    return acc;
}

/* ============================================================================
 * 9CBA:1C3D (phys 0x9E7DD..0x9E838, size=92B)
 * Trace descriptor class (Class 5): process
 * ============================================================================ */
uint16_t trace_desc_process_3(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)slot_idx; (void)status;
    src_reg = (uint16_t)(wfm_id);
    status = (uint16_t)(0x0U);
    slot_idx = (uint16_t)(0x3U);
L_1c52:;
    acc = trace_desc_process_2(0x1U, frame_bp - 4, 0x1130U, frame_bp - 2, 0x1130U);
    dst_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_1c91; }
    if ((src_reg) == (dst_reg)) { goto L_1c52; }
    acc = param_trace_state_get(dst_reg, 0x3U, frame_bp - 6, 0x1130U);
    acc = (uint16_t)(cur_val);
    if ((acc) != (buf_off)) { goto L_1c52; }
    acc = (uint16_t)(0x1U);
    goto L_1c93;
L_1c91:;
    acc = (uint16_t)((acc) - (acc));
L_1c93:;
    return acc;
}

/* ============================================================================
 * 9CBA:1C99 (phys 0x9E839..0x9E881, size=73B)
 * Trace descriptor class (Class 5): process
 * ============================================================================ */
uint16_t trace_desc_process_4(uint16_t wfm_id)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    acc = param_trace_desc_get(wfm_id, 0x3U, frame_bp - 2, 0x1130U);
    acc = param_wfm_attr_get(wfm_id, 0x8U, frame_bp - 4, 0x1130U);
    if ((status) != (0x1U)) { goto L_1cda; }
    if ((slot_idx) != (0x1U)) { goto L_1cda; }
    acc = (uint16_t)(0x1U);
    goto L_1cdc;
L_1cda:;
    acc = (uint16_t)((acc) - (acc));
L_1cdc:;
    return acc;
}

/* ============================================================================
 * 9CBA:1CE2 (phys 0x9E882..0x9E8FA, size=121B)
 * Trace descriptor class (Class 5): coord
 * ============================================================================ */
uint16_t trace_desc_coord_5(void)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, frame_bp = 0U;
    acc = wfm_attr_ipc_send_2();
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_1cf1:;
    if ((int16_t)(src_reg) >= (int16_t)(0x8U)) { goto L_1d39; }
    acc = param_wfm_attr_get(src_reg, 0x1U, frame_bp - 4, 0x1130U);
    if ((status) != (0x0U)) { goto L_1d36; }
    acc = param_wfm_attr_get(src_reg, 0x8U, frame_bp - 6, 0x1130U);
    if ((slot_idx) != (0x3U)) { goto L_1d36; }
    acc = trace_desc_coord(src_reg);
    mem_wr16(0x1FB5U, 0x0006U, (uint16_t)((mem_rd16(0x1FB5U, 0x0006U)) + 1U));
L_1d36:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_1cf1;
L_1d39:;
    acc = trace_base_process_3(0U);
    acc = trace_base_process_3(0x1U);
    acc = wfm_attr_eval_3();
    return acc;
}

/* ============================================================================
 * 9E98:0000 (phys 0x9E980..0x9EB05, size=390B)
 * Parameter DB Class 1 (wfm_attr) GET handler
 * ============================================================================ */
uint16_t param_wfm_attr_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9E98U, ext_seg = 0x9E98U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)val_off; (void)val_seg;
    if ((obj_id) != (0xEU)) { goto L_005d; }
    slot_idx = (uint16_t)(0xFFFFU);
    cur_val = (uint16_t)(0xFFFFU);
L_0018:;
    acc = (uint16_t)(cur_val);
    if ((acc) == (attr_id)) { goto L_0044; }
    if ((int16_t)(slot_idx) >= (int16_t)(0x8U)) { goto L_0044; }
    slot_idx = (uint16_t)((slot_idx) + 1U);
    dst_reg = (uint16_t)(slot_idx);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9E98U, (uint16_t)(0xc0c))));
    data_seg = (uint16_t)(mem_rd16(0x9E98U, (uint16_t)(0xc0e)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0x1U)) { goto L_0018; }
    cur_val = (uint16_t)((cur_val) + 1U);
    goto L_0018;
L_0044:;
    if ((slot_idx) != (0x8U)) { goto L_0054; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0xFFFFU));
    goto L_0180;
L_0054:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(slot_idx);
    goto L_017e;
L_005d:;
    acc = wfm_attr_eval(attr_id, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0074; }
    goto L_015d;
L_0074:;
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x13U)) { goto L_007f; }
    goto L_0180;
L_007f:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_00b0;
    case 1U: goto L_00bc;
    case 2U: goto L_00e3;
    case 3U: goto L_00c9;
    case 4U: goto L_00f0;
    case 5U: goto L_00d6;
    case 6U: goto L_0180;
    case 7U: goto L_0180;
    case 8U: goto L_00fd;
    case 9U: goto L_0121;
    case 10U: goto L_012d;
    case 11U: goto L_0180;
    case 12U: goto L_0180;
    case 13U: goto L_0180;
    case 14U: goto L_0180;
    case 15U: goto L_0109;
    case 16U: goto L_0115;
    case 17U: goto L_0139;
    case 18U: goto L_0145;
    case 19U: goto L_0151;
    default: break;
    }
L_00b0:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    goto L_017e;
L_00bc:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x14)));
    goto L_017e;
L_00c9:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)));
    goto L_017e;
L_00d6:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 4)));
    goto L_017e;
L_00e3:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xa)));
    goto L_017e;
L_00f0:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xc)));
    goto L_017e;
L_00fd:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x16)));
    goto L_017e;
L_0109:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x1c)));
    goto L_017e;
L_0115:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x1e)));
    goto L_017e;
L_0121:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xe)));
    goto L_017e;
L_012d:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x10)));
    goto L_017e;
L_0139:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x20)));
    goto L_017e;
L_0145:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x22)));
    goto L_017e;
L_0151:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x24)));
    goto L_017e;
L_015d:;
    if ((obj_id) != (0x1U)) { goto L_0180; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x1U));
    if ((int16_t)(attr_id) < (int16_t)(0x8U)) { goto L_0180; }
    dst_reg = (uint16_t)(0x1C42U);
    data_seg = 0x3C00U;
    dst_reg = (uint16_t)((dst_reg) + (attr_id));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) & 0xFFU));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
L_017e:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
L_0180:;
    return acc;
}

/* ============================================================================
 * 9E98:0186 (phys 0x9EB06..0x9EC71, size=364B)
 * Parameter DB Class 1 (wfm_attr) SET handler
 * ============================================================================ */
uint16_t param_wfm_attr_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9E98U, ext_seg = 0x9E98U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)val_off; (void)val_seg;
    acc = wfm_attr_eval(attr_id, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_01a5; }
    goto L_02ec;
L_01a5:;
    acc = (uint16_t)(obj_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x13U)) { goto L_01b0; }
    goto L_02ec;
L_01b0:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_01f0;
    case 1U: goto L_01fe;
    case 2U: goto L_0231;
    case 3U: goto L_0246;
    case 4U: goto L_0255;
    case 5U: goto L_026d;
    case 6U: goto L_02ec;
    case 7U: goto L_02ec;
    case 8U: goto L_027b;
    case 9U: goto L_01e1;
    case 10U: goto L_02a5;
    case 11U: goto L_02ec;
    case 12U: goto L_02ec;
    case 13U: goto L_02ec;
    case 14U: goto L_02ec;
    case 15U: goto L_0289;
    case 16U: goto L_0297;
    case 17U: goto L_02c4;
    case 18U: goto L_02d2;
    case 19U: goto L_02e0;
    default: break;
    }
L_01e1:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xe), (uint16_t)(acc));
    goto L_02ec;
L_01f0:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_02ec;
L_01fe:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x14)));
    if ((acc) != (0x1U)) { goto L_0216; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0x1U)) { goto L_0216; }
    goto L_02ec;
L_0216:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = wfm_attr_ipc_send(mem_rd16(data_seg, (uint16_t)(dst_reg)), mem_rd16(data_seg, (uint16_t)(dst_reg)), slot_idx, status);
L_022b:;
    goto L_02ec;
L_0231:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = wfm_attr_process_3(mem_rd16(data_seg, (uint16_t)(dst_reg)), mem_rd16(data_seg, (uint16_t)(dst_reg)));
    goto L_02ec;
L_0246:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(acc));
    goto L_02ec;
L_0255:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = wfm_attr_coord_3(mem_rd16(data_seg, (uint16_t)(dst_reg)), mem_rd16(data_seg, (uint16_t)(dst_reg)), 0x1U);
    goto L_02ec;
L_026d:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(acc));
    goto L_02ec;
L_027b:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x16), (uint16_t)(acc));
    goto L_02ec;
L_0289:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1c), (uint16_t)(acc));
    goto L_02ec;
L_0297:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1e), (uint16_t)(acc));
    goto L_02ec;
L_02a5:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = wfm_attr_apply_param(mem_rd16(data_seg, (uint16_t)(dst_reg)), mem_rd16(data_seg, (uint16_t)(dst_reg)), dst_reg, status);
    goto L_022b;
L_02c4:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x20), (uint16_t)(acc));
    goto L_02ec;
L_02d2:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x22), (uint16_t)(acc));
    goto L_02ec;
L_02e0:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x24), (uint16_t)(acc));
L_02ec:;
    return acc;
}

/* ============================================================================
 * 9E98:02F2 (phys 0x9EC72..0x9ECBB, size=74B)
 * Waveform attribute class (Class 1): eval
 * ============================================================================ */
uint16_t wfm_attr_eval(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9E98U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)buf_off; (void)buf_seg;
    src_reg = (uint16_t)(wfm_id);
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_0336; }
    if ((int16_t)(src_reg) >= (int16_t)(0x8U)) { goto L_0336; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9E98U, (uint16_t)(0xc0c))));
    data_seg = (uint16_t)(mem_rd16(0x9E98U, (uint16_t)(0xc0e)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0x1U)) { goto L_0336; }
    acc = (uint16_t)(src_reg);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9E98U, (uint16_t)(0xc18))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0x9E98U, (uint16_t)(0xc14))));
    data_reg = (uint16_t)(mem_rd16(0x9E98U, (uint16_t)(0xc16)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
    acc = (uint16_t)(0x1U);
    goto L_0338;
L_0336:;
    acc = (uint16_t)((acc) - (acc));
L_0338:;
    return acc;
}

/* ============================================================================
 * 9E98:033C (phys 0x9ECBC..0x9ED51, size=150B)
 * Waveform attribute class (Class 1): process
 * ============================================================================ */
uint16_t wfm_attr_process(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9E98U, ext_seg = 0x9E98U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)scale_idx;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    src_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)(wfm_id);
    if ((acc) == (0x1U)) { goto L_035b; }
    if ((acc) == (0x8U)) { goto L_0389; }
    src_reg = (uint16_t)(0xFFFFU);
    goto L_03b1;
L_035b:;
    if ((int16_t)(src_reg) >= (int16_t)(0x8U)) { goto L_03b1; }
    acc = wfm_attr_eval(src_reg, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_037d; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg))) == (0x0U)) { goto L_03b1; }
L_037a:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_035b;
L_037d:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0x1U)) { goto L_037a; }
    goto L_03b1;
L_0389:;
    if ((int16_t)(src_reg) >= (int16_t)(0x8U)) { goto L_03b1; }
    acc = wfm_attr_eval(src_reg, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_03ae; }
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x16)));
    if ((acc) == (mem_rd16(ext_seg, (uint16_t)(base_reg)))) { goto L_03b1; }
L_03ae:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0389;
L_03b1:;
    if ((src_reg) != (0x8U)) { goto L_03c2; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    acc = (uint16_t)(0xFFFFU);
    goto L_03cc;
L_03c2:;
    acc = (uint16_t)(src_reg);
    acc = (uint16_t)((acc) + 1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = (uint16_t)(src_reg);
L_03cc:;
    return acc;
}

/* ============================================================================
 * 9E98:03D2 (phys 0x9ED52..0x9EDED, size=156B)
 * Waveform attribute class (Class 1): process
 * ============================================================================ */
uint16_t wfm_attr_process_2(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t slot_idx = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9E98U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    src_reg = (uint16_t)(wfm_id);
    slot_idx = (uint16_t)(0xFFFFU);
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_0465; }
    if ((int16_t)(src_reg) >= (int16_t)(0x8U)) { goto L_0465; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9E98U, (uint16_t)(0xc0c))));
    data_seg = (uint16_t)(mem_rd16(0x9E98U, (uint16_t)(0xc0e)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) == (buf_off)) { goto L_0465; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9E98U, (uint16_t)(0xc0c))));
    acc = (uint16_t)(buf_off);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    slot_idx = (uint16_t)(0x1U);
    if ((buf_off) != (0x1U)) { goto L_0465; }
    acc = wfm_attr_eval(src_reg, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0465; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(src_reg));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x14), (uint16_t)(0x1U));
    acc = (uint16_t)(0x1U);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(acc));
    acc = (uint16_t)(0x1U);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(acc));
    acc = (uint16_t)((acc) - (acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1e), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x1c), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x16), (uint16_t)(acc));
    acc = (uint16_t)((acc) - (acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x22), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x20), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x10), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xe), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x24), (uint16_t)(0x0U));
L_0465:;
    acc = (uint16_t)(slot_idx);
    return acc;
}

/* ============================================================================
 * 9E98:046E (phys 0x9EDEE..0x9EE37, size=74B)
 * Waveform attribute class (Class 1): eval
 * ============================================================================ */
uint16_t wfm_attr_eval_2(void)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0x9E98U;
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_0475:;
    if ((int16_t)(src_reg) >= (int16_t)(0x8U)) { goto L_048f; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9E98U, (uint16_t)(0xc0c))));
    data_seg = (uint16_t)(mem_rd16(0x9E98U, (uint16_t)(0xc0e)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0475;
L_048f:;
    mem_wr16(0x1FF3U, 0x0166U, (uint16_t)(0x1U));
    mem_wr16(0x1FF3U, 0x0168U, (uint16_t)(0x0U));
    mem_wr16(0x1FF3U, 0x016AU, (uint16_t)(0xF004U));
    mem_wr16(0x1FF3U, 0x016CU, (uint16_t)(0x13U));
    return acc;
}

/* ============================================================================
 * 9E98:04B8 (phys 0x9EE38..0x9EF00, size=201B)
 * Waveform attribute class (Class 1): ipc_send
 * ============================================================================ */
uint16_t wfm_attr_ipc_send(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9E98U;
    (void)buf_seg; (void)sample_cnt;
    src_reg = (uint16_t)(buf_off);
    if ((wfm_id) != (0x1U)) { goto L_053f; }
    acc = wfm_attr_coord_3(0x3U, src_reg, 0x1U);
    acc = wfm_attr_process_3(0x1U, src_reg);
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x5U, 0x1U, src_reg, frame_bp - 2); /* param_db_get */
    acc = wfm_sched_slot_ipc_send(src_reg, 0U);
    acc = wfm_attr_coord(src_reg);
    mem_wr16(0x1FF3U, 0x0170U, (uint16_t)(src_reg));
    acc = rom_ipc_send(5U, 0xF004U, mem_rd16(0x9E98U, (uint16_t)(0xc1a)), mem_rd16(0x9E98U, (uint16_t)(0xc1c)), 0xAU, 0x1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x14), (uint16_t)(0x1U));
    goto L_057b;
L_053f:;
    if ((wfm_id) != (0x0U)) { goto L_057b; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x14), (uint16_t)(0x0U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x16)));
    if ((acc) == (0x1U)) { goto L_056f; }
    acc = dsp_min_process(src_reg);
    acc = wfm_attr_coord_3(0x2U, src_reg, 0x1U);
L_056f:;
    acc = wfm_attr_process_3(0U, src_reg);
L_057b:;
    return acc;
}

/* ============================================================================
 * 9E98:0581 (phys 0x9EF01..0x9F06E, size=366B)
 * Waveform attribute class (Class 1): coord
 * ============================================================================ */
uint16_t wfm_attr_coord(uint16_t wfm_id)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9E98U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)status; (void)tmp_val;
    src_reg = (uint16_t)(wfm_id);
    acc = wfm_attr_eval(src_reg, frame_bp - 0xe, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_05a1; }
    goto L_06e9;
L_05a1:;
    acc = param_trace_desc_get(src_reg, 0x2U, frame_bp - 6, 0x1130U);
    if ((int16_t)(cur_val) < (int16_t)(0x0U)) { goto L_05d9; }
    acc = param_trace_desc_get(src_reg, 0x3U, frame_bp - 0xa, 0x1130U);
    acc = wfm_attr_coord_2(cur_val, limit_val);
L_05d9:;
    acc = param_trace_desc_get(src_reg, 0x14U, frame_bp - 6, 0x1130U);
    if ((int16_t)(cur_val) < (int16_t)(0x0U)) { goto L_0611; }
    acc = param_trace_desc_get(src_reg, 0x15U, frame_bp - 0xa, 0x1130U);
    acc = wfm_attr_coord_2(cur_val, limit_val);
L_0611:;
    tmp_val = (uint16_t)(0x0U);
    status = (uint16_t)(src_reg);
L_0619:;
    acc = math_dep_find_stream(0x7U, frame_bp - 2, 0x1130U, frame_bp - 8, 0x1130U);
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_0641; }
    acc = math_dep_eval_4(acc);
    goto L_0619;
L_0641:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x16)));
    if ((acc) == (0x1U)) { goto L_066f; }
    acc = param_channel_cfg_get(src_reg, 0x3U, frame_bp - 4, 0x1130U);
    if ((int16_t)(slot_idx) < (int16_t)(0x0U)) { goto L_066f; }
    acc = rom_sub_F117_04C8(1U, slot_idx);
L_066f:;
    acc = (uint16_t)(src_reg);
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (mem_rd16(0x9E98U, (uint16_t)(0xc2a))));
    acc = ll1_parser_set_state(acc, mem_rd16(0x9E98U, (uint16_t)(0xc2c)));
    acc = (uint16_t)(src_reg);
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (mem_rd16(0x9E98U, (uint16_t)(0xc2e))));
    acc = ll1_parser_set_state(acc, mem_rd16(0x9E98U, (uint16_t)(0xc30)));
    acc = wfm_attr_process_2(src_reg, 0U);
    acc = channel_cfg_query_param(src_reg, 0U);
    acc = trace_desc_fpu_calc(src_reg, 0U);
    acc = param_db_coord(0x16U, src_reg, 0U);
    acc = wfm_stream_process(src_reg);
    acc = trig_route_eval_2(src_reg);
L_06e9:;
    return acc;
}

/* ============================================================================
 * 9E98:06EF (phys 0x9F06F..0x9F206, size=408B)
 * Waveform attribute class (Class 1): coord
 * ============================================================================ */
uint16_t wfm_attr_coord_2(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    if ((buf_off) == (0x1U)) { goto L_0700; }
    goto L_07a6;
L_0700:;
    acc = param_math_dep_get(wfm_id, 0x1U, frame_bp - 0x10, 0x1130U);
    if ((flags) == (0x0U)) { goto L_071d; }
    goto L_0881;
L_071d:;
    acc = param_math_dep_get(wfm_id, 0x2U, frame_bp - 4, 0x1130U);
    acc = param_math_dep_get(wfm_id, 0x7U, frame_bp - 0xc, 0x1130U);
    acc = trace_base_process_6(step_cnt, slot_idx);
    acc = param_trace_base_get(slot_idx, 0xBU, frame_bp - 6, 0x1130U);
    if ((cur_val) == (0x0U)) { goto L_0770; }
    goto L_0881;
L_0770:;
    acc = param_trace_base_get(slot_idx, 0x7U, frame_bp - 6, 0x1130U);
    if ((int16_t)(cur_val) < (int16_t)(0x0U)) { goto L_0795; }
    acc = rom_sub_F117_04C8(1U, cur_val);
L_0795:;
    acc = param_db_dispatch_2(0U, slot_idx);
    goto L_0881;
L_07a6:;
    if ((buf_off) == (0x0U)) { goto L_07af; }
    goto L_0881;
L_07af:;
    acc = param_trig_source_get(wfm_id, 0x7U, frame_bp - 0xe, 0x1130U);
    if ((attr_val) == (0x2U)) { goto L_07eb; }
    acc = param_trig_source_get(wfm_id, 0x6U, frame_bp - 2, 0x1130U);
    acc = wfm_attr_coord_2(status, attr_val);
L_07eb:;
    acc = param_trig_source_get(wfm_id, 0x9U, frame_bp - 0xe, 0x1130U);
    if ((attr_val) == (0x2U)) { goto L_0827; }
    acc = param_trig_source_get(wfm_id, 0x8U, frame_bp - 2, 0x1130U);
    acc = wfm_attr_coord_2(status, attr_val);
L_0827:;
    acc = param_trig_source_get(wfm_id, 0x5U, frame_bp - 2, 0x1130U);
    if ((int16_t)(status) < (int16_t)(0x0U)) { goto L_084c; }
    acc = rom_sub_F117_04C8(1U, status);
L_084c:;
    acc = param_trig_source_get(wfm_id, 0x4U, frame_bp - 0xa, 0x1130U);
    acc = (uint16_t)(limit_val);
    acc = (uint16_t)((acc) | (tmp_val));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0876; }
    acc = rom_sub_F0BB_032A(2U, limit_val, tmp_val);
L_0876:;
    acc = trig_src_eval_2(wfm_id);
L_0881:;
    return acc;
}

/* ============================================================================
 * 9E98:0887 (phys 0x9F207..0x9F256, size=80B)
 * Waveform attribute class (Class 1): ipc_send
 * ============================================================================ */
uint16_t wfm_attr_ipc_send_2(void)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)slot_idx; (void)status;
    acc = (uint16_t)(mem_rd16(0x2878U, 0x000CU));
    mem_wr16(0x2878U, 0x000CU, (uint16_t)((mem_rd16(0x2878U, 0x000CU)) + 1U));
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_08d1; }
    slot_idx = (uint16_t)(0x0U);
    status = (uint16_t)(0x1U);
    acc = rom_ipc_send(5U, mem_rd16(0x2878U, 0x0004U), frame_bp - 6, 0x1130U, 0x6U, 0x1U);
    acc = rom_vrtx_task_barrier(1U, mem_rd16(0x2878U, 0x0000U));
L_08d1:;
    return acc;
}

/* ============================================================================
 * 9E98:08D7 (phys 0x9F257..0x9F287, size=49B)
 * Waveform attribute class (Class 1): eval
 * ============================================================================ */
uint16_t wfm_attr_eval_3(void)
{
    uint16_t acc = 0U;
    acc = (uint16_t)(mem_rd16(0x2878U, 0x000CU));
    if ((acc) != (0x1U)) { goto L_08fd; }
    mem_wr16(0x2878U, 0x000CU, (uint16_t)(0x0U));
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x2878U, 0x0002U));
    goto L_0904;
L_08fd:;
    mem_wr16(0x2878U, 0x000CU, (uint16_t)((mem_rd16(0x2878U, 0x000CU)) - 1U));
L_0904:;
    return acc;
}

/* ============================================================================
 * 9E98:0908 (phys 0x9F288..0x9F391, size=266B)
 * Waveform attribute class (Class 1): coord
 * ============================================================================ */
uint16_t wfm_attr_coord_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9E98U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    src_reg = (uint16_t)(buf_off);
    acc = wfm_attr_eval(src_reg, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0928; }
    goto L_0a0c;
L_0928:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x14))) == (0x0U)) { goto L_0934; }
    goto L_0a0c;
L_0934:;
    if ((wfm_id) == (0x1U)) { goto L_0940; }
    if ((wfm_id) != (0x3U)) { goto L_0978; }
L_0940:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(0x1U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 4))) + 1U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    if ((acc) == (0x1U)) { goto L_0956; }
    goto L_0a0c;
L_0956:;
    if ((buf_seg) == (0x0U)) { goto L_0961; }
    acc = wfm_attr_ipc_send_2();
L_0961:;
    if ((wfm_id) != (0x3U)) { goto L_0973; }
    acc = call_bank1_api(0xCAD3U, 0x0772U, src_reg, 0U, 0U, 0U); /* wfm_sched_remove */
L_096d:;
    goto L_0a01;
L_0973:;
    acc = (uint16_t)(0x1U);
    goto L_09f7;
L_0978:;
    if ((wfm_id) == (0x0U)) { goto L_0987; }
    if ((wfm_id) == (0x2U)) { goto L_0987; }
    goto L_0a0c;
L_0987:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4))) <= (int16_t)(0x0U)) { goto L_0a0c; }
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 4))) - 1U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 4))) != (0x0U)) { goto L_0a0c; }
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(0x0U));
    acc = param_trace_desc_get(src_reg, 0x1U, frame_bp - 6, 0x1130U);
    if ((slot_idx) != (0x0U)) { goto L_09c8; }
    acc = param_channel_cfg_set(src_reg, 0x2AU, frame_bp + 0xa, 0x1130U);
L_09c8:;
    if ((buf_seg) == (0x0U)) { goto L_09d3; }
    acc = wfm_attr_ipc_send_2();
L_09d3:;
    if ((wfm_id) != (0x2U)) { goto L_09f5; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x16)));
    if ((acc) != (0x3U)) { goto L_09ec; }
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 4))) + 1U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(0x1U));
L_09ec:;
    acc = wfm_sched_coord(src_reg);
    goto L_096d;
L_09f5:;
    acc = (uint16_t)((acc) - (acc));
L_09f7:;
    acc = call_bank1_api(0xCAD3U, 0x0A22U, src_reg, acc, 0U, 0U); /* wfm_sched_set_paused */
L_0a01:;
    if ((buf_seg) == (0x0U)) { goto L_0a0c; }
    acc = wfm_attr_eval_3();
L_0a0c:;
    return acc;
}

/* ============================================================================
 * 9E98:0A12 (phys 0x9F392..0x9F43E, size=173B)
 * Waveform attribute class (Class 1): process
 * ============================================================================ */
uint16_t wfm_attr_process_3(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9E98U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    src_reg = (uint16_t)(buf_off);
    acc = rom_int_disable(0U);
    slot_idx = (uint16_t)(acc);
    acc = wfm_attr_eval(src_reg, frame_bp - 4, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0aae; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x14))) != (0x0U)) { goto L_0aae; }
    if ((wfm_id) != (0x1U)) { goto L_0a61; }
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(0x1U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 2))) + 1U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    if ((acc) != (0x1U)) { goto L_0aae; }
    acc = rom_sub_F1D1_0CA8(1U, src_reg);
    goto L_0aae;
L_0a61:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2))) <= (int16_t)(0x0U)) { goto L_0aae; }
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 2))) - 1U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 2))) != (0x0U)) { goto L_0aae; }
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(0x0U));
    acc = param_trace_desc_get(src_reg, 0x1U, frame_bp - 8, 0x1130U);
    if ((cur_val) != (0x0U)) { goto L_0a95; }
    acc = (uint16_t)(0xF006U);
    goto L_0aa4;
L_0a95:;
    if ((cur_val) == (0x1U)) { goto L_0aa1; }
    if ((cur_val) != (0x3U)) { goto L_0aae; }
L_0aa1:;
    acc = (uint16_t)(0xF00AU);
L_0aa4:;
    acc = rom_sub_F1D1_0BAC(2U, src_reg, acc);
L_0aae:;
    acc = rom_int_restore(1U, slot_idx);
    return acc;
}

/* ============================================================================
 * 9E98:0ABF (phys 0x9F43F..0x9F538, size=250B)
 * Waveform attribute class (Class 1): apply_param
 * ============================================================================ */
uint16_t wfm_attr_apply_param(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9E98U;
    (void)buf_seg; (void)sample_cnt;
    src_reg = (uint16_t)(buf_off);
    if ((wfm_id) == (0x1U)) { goto L_0ad3; }
    goto L_0bb3;
L_0ad3:;
    acc = param_trace_desc_get(src_reg, 0xEU, frame_bp - 4, 0x1130U);
    if ((slot_idx) != (0x0U)) { goto L_0af4; }
    acc = trace_desc_ipc_send(src_reg);
    goto L_0b84;
L_0af4:;
    acc = param_trace_desc_get(src_reg, 0x24U, frame_bp - 2, 0x1130U);
    if ((status) != (0x0U)) { goto L_0b48; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x16)));
    if ((acc) != (0x2U)) { goto L_0b27; }
    acc = wfm_attr_coord_3(0x3U, src_reg, 0U);
L_0b27:;
    status = (uint16_t)(0x1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x16)));
    if ((acc) != (0x2U)) { goto L_0b5f; }
    acc = param_channel_cfg_set(src_reg, 0x2AU, frame_bp - 2, 0x1130U);
    goto L_0b5c;
L_0b48:;
    status = (uint16_t)(0x0U);
    acc = param_trace_desc_set(src_reg, 0x24U, frame_bp - 2, 0x1130U);
L_0b5c:;
L_0b5f:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x20)));
    if ((acc) != (0x1U)) { goto L_0b73; }
    acc = wfm_stream_process_2(src_reg);
L_0b73:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x22)));
    if ((acc) != (0x1U)) { goto L_0b87; }
    acc = wfm_stream_process_4(src_reg);
L_0b84:;
L_0b87:;
    acc = call_bank1_api(0xAAE8U, 0x0040U, 0x16U, 0x2U, src_reg, frame_bp - 4); /* param_db_set */
    acc = call_bank1_api(0xAAE8U, 0x0040U, 0x16U, 0x8U, src_reg, frame_bp - 4); /* param_db_set */
L_0bb3:;
    return acc;
}

/* ============================================================================
 * 9E98:0BB9 (phys 0x9F539..0x9F58A, size=82B)
 * Waveform attribute class (Class 1): eval
 * ============================================================================ */
uint16_t wfm_attr_eval_4(void)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9E98U;
    (void)status;
    cur_val = (uint16_t)(0x0U);
    acc = (uint16_t)(mem_rd16(0x9E98U, (uint16_t)(0xc14)));
    data_reg = (uint16_t)(mem_rd16(0x9E98U, (uint16_t)(0xc16)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    tmp_val = (uint16_t)(0x0U);
L_0bdb:;
    if ((int16_t)(tmp_val) >= (int16_t)(0x8U)) { goto L_0c02; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x14))) != (0x0U)) { goto L_0bf9; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x16)));
    if ((acc) != (0x3U)) { goto L_0bf9; }
    cur_val = (uint16_t)(0x1U);
    goto L_0c02;
L_0bf9:;
    slot_idx = (uint16_t)((slot_idx) + (0x26U));
    tmp_val = (uint16_t)((tmp_val) + 1U);
    goto L_0bdb;
L_0c02:;
    acc = (uint16_t)(cur_val);
    return acc;
}
