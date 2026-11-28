/**
 * @file hardcopy_plotter_ext.c
 * @brief Tektronix 11801 Executive Processor (EXP Bank 0) — Hardcopy Spooler, Raster Printer & HPGL/PCL Plotter (Complete).
 *
 * Complete C99 reconstruction of all remaining Hardcopy Spooler (T09),
 * Raster/Vector Formatter (T18), 8/24-pin, Tek 4692/4696, HP PCL, and HPGL
 * plotter routines in ROM 0xAF030..0xB400F (U210/U220). Complements hardcopy_plotter.c.
 *
 * Functions reconstructed in this module: 71
 */

#include "bank0_internal.h"

/**
 * @brief VRTX Task 9 (prio 70, Bank 0, FPU): Front-panel & hardcopy dispatcher
 * @address AF03:0000 (phys 0xAF030, 823 bytes, 87 insns)
 * @ghidra int FUN_a000_f030(undefined2 param_1,int param_2,int param_3);
 * @calls common_vrtx_qwait(EFEB:07A1), far_f2eb_0000(F2EB:0000), far_f5d8_0000(F5D8:0000), hc_b0fe_0152(B0FE:0152), hc_init_page_buffer(B0FE:00A2)
 */
uint16_t task09_fp_hardcopy_dispatch(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x002CU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x3CAU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x3CCU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x22U), (uint16_t)((uint16_t)0x0000U));
    b0_far_call(cpu, 0xB0FEU, 0x00A2U); /* hc_init_page_buffer */
    { uint16_t _ea = (uint16_t)(0x3CEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    { uint16_t _ea = (uint16_t)(0x3D2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xEFEBU, 0x07A1U); /* common_vrtx_qwait */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x3D6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF5D8U, 0x0000U); /* far_f5d8_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x3CCU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x3CAU)));
    b0_far_call(cpu, 0xB0FEU, 0x0152U); /* hc_b0fe_0152 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_AF094:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x28U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0172U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x3CCU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x3CAU)));
    { uint16_t _ea = (uint16_t)(0x3DAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xF2EBU, 0x0000U); /* far_f2eb_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xF00AU);
    if (!B0_ZF(cpu)) goto L_AF0C9;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_AF0CB;
L_AF0C9:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_AF0CB:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x26U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_AF136;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)))));
    { uint16_t _ea = (uint16_t)(0x3D6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_AF0E4;
    goto L_AF16E;
L_AF0E4:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xBDU))); return cpu->ax;
L_AF136:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0004U);
    if (!B0_ZF(cpu)) goto L_AF157;
    { uint16_t _ea = (uint16_t)(0x3D6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_AF152;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x28U), (uint16_t)((uint16_t)0x0001U));
L_AF152:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x22U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x22U)))));
    goto L_AF16E;
L_AF157:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0005U);
    if (!B0_ZF(cpu)) goto L_AF169;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x28U), (uint16_t)((uint16_t)0x0003U));
    goto L_AF16E;
L_AF169:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x28U), (uint16_t)((uint16_t)0x0007U));
L_AF16E:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x28U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0007U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_AF179;
    goto L_AF35B;
L_AF179:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x152U))); return cpu->ax;
L_AF35B:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x28U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_AF364;
    goto L_AF16E;
L_AF364:
    goto L_AF094;
    return cpu->ax;
}

/**
 * @brief hc_af03_0361 @ AF03:0361 (phys 0xAF391, 36B, 18 insns)
 * @address AF03:0361 (phys 0xAF391, 36 bytes, 18 insns)
 * @ghidra void FUN_a000_f391(void);
 * @calls far_f2eb_0549(F2EB:0549)
 */
uint16_t hc_af03_0361(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0054U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF2EBU, 0x0549U); /* far_f2eb_0549 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0x3E2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_af03_0385 @ AF03:0385 (phys 0xAF3B5, 36B, 18 insns)
 * @address AF03:0385 (phys 0xAF3B5, 36 bytes, 18 insns)
 * @ghidra void FUN_a000_f3b5(void);
 * @calls far_f2eb_0549(F2EB:0549)
 */
uint16_t hc_af03_0385(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0055U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF2EBU, 0x0549U); /* far_f2eb_0549 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0x3E6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_af03_03a9 @ AF03:03A9 (phys 0xAF3D9, 32B, 16 insns)
 * @address AF03:03A9 (phys 0xAF3D9, 32 bytes, 16 insns)
 * @ghidra void FUN_a000_f3d9(void);
 * @calls far_f2eb_0575(F2EB:0575)
 */
uint16_t hc_af03_03a9(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0053U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF2EBU, 0x0575U); /* far_f2eb_0575 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x3DEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_af43_0093 @ AF43:0093 (phys 0xAF4C3, 67B, 31 insns)
 * @address AF43:0093 (phys 0xAF4C3, 67 bytes, 31 insns)
 * @ghidra void FUN_a000_f4c3(void);
 * @calls common_str_copy(F98B:00A0), common_str_len(F98B:00E6)
 */
uint16_t hc_af43_0093(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0064U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x64U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x64U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x00E6U); /* common_str_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x64U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x184CU); cpu->bx = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_indirect_call(cpu, 0xAF4FAU); /* lcall es:[bx] */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_af43_0166 @ AF43:0166 (phys 0xAF596, 525B, 48 insns)
 * @address AF43:0166 (phys 0xAF596, 525 bytes, 48 insns)
 * @ghidra void FUN_a000_f596(undefined2 param_1,int param_2,int param_3,uint param_4);
 * @calls hc_af43_0093(AF43:0093), hc_emit_raster_line(AF43:0000)
 */
uint16_t hc_af43_0166(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x19B9U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->cs));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0004U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_AF5B1;
    goto L_AF750;
L_AF5B1:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x18AU))); return cpu->ax;
L_AF750:
    { uint16_t _ea = (uint16_t)(0x1858U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0080U);
    if (B0_ZF(cpu)) goto L_AF78C;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1946U);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x186CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xAF43U, 0x0000U); /* hc_emit_raster_line */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    { uint16_t _ea = (uint16_t)(0x1858U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0080U));
L_AF78C:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x19FCU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xAF43U, 0x0093U); /* hc_af43_0093 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    cpu->dx = (uint16_t)(cpu->ax);
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_af43_0373 @ AF43:0373 (phys 0xAF7A3, 583B, 65 insns)
 * @address AF43:0373 (phys 0xAF7A3, 583 bytes, 65 insns)
 * @ghidra void FUN_a000_f7a3(void);
 * @calls hc_af43_0093(AF43:0093), hc_emit_raster_line(AF43:0000)
 */
uint16_t hc_af43_0373(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x19FFU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->cs));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x1A34U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->cs));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0004U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_AF7C6;
    goto L_AF972;
L_AF7C6:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x39FU))); return cpu->ax;
L_AF972:
    { uint16_t _ea = (uint16_t)(0x187AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0080U);
    if (B0_ZF(cpu)) goto L_AF9D3;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1952U);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x1868U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0003U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xAF43U, 0x0000U); /* hc_emit_raster_line */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1952U);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x1870U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0005U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xAF43U, 0x0000U); /* hc_emit_raster_line */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    { uint16_t _ea = (uint16_t)(0x187AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0080U));
L_AF9D3:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1A3BU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xAF43U, 0x0093U); /* hc_af43_0093 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    cpu->dx = (uint16_t)(cpu->ax);
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_af43_05ba @ AF43:05BA (phys 0xAF9EA, 226B, 20 insns)
 * @address AF43:05BA (phys 0xAF9EA, 226 bytes, 20 insns)
 * @ghidra void FUN_a000_f9ea(void);
 * @calls hc_af43_0093(AF43:0093)
 */
uint16_t hc_af43_05ba(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0004U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_AF9FA;
    goto L_AFABB;
L_AF9FA:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x5D3U))); return cpu->ax;
L_AFABB:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1AACU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xAF43U, 0x0093U); /* hc_af43_0093 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_af43_069c @ AF43:069C (phys 0xAFACC, 469B, 34 insns)
 * @address AF43:069C (phys 0xAFACC, 469 bytes, 34 insns)
 * @ghidra void FUN_a000_facc(void);
 * @calls hc_af43_0093(AF43:0093)
 */
uint16_t hc_af43_069c(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000EU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x1ABEU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->cs));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0004U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_AFAE7;
    goto L_AFC73;
L_AFAE7:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x6C0U))); return cpu->ax;
L_AFC73:
    { uint16_t _ea = (uint16_t)(0x1886U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_AFC8A;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1964U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xAF43U, 0x0093U); /* hc_af43_0093 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_AFC8A:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1AE1U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xAF43U, 0x0093U); /* hc_af43_0093 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    cpu->dx = (uint16_t)(cpu->ax);
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_af43_0871 @ AF43:0871 (phys 0xAFCA1, 684B, 24 insns)
 * @address AF43:0871 (phys 0xAFCA1, 684 bytes, 24 insns)
 * @ghidra undefined4 FUN_a000_fca1(void);
 * @calls hc_af43_0093(AF43:0093)
 */
uint16_t hc_af43_0871(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0020U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0004U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_AFCB4;
    goto L_AFF36;
L_AFCB4:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x88DU))); return cpu->ax;
L_AFF36:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1AE4U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xAF43U, 0x0093U); /* hc_af43_0093 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    cpu->dx = (uint16_t)(cpu->ax);
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_af43_0b1d @ AF43:0B1D (phys 0xAFF4D, 427B, 26 insns)
 * @address AF43:0B1D (phys 0xAFF4D, 427 bytes, 26 insns)
 * @ghidra char * FUN_a000_ff4d(void);
 * @calls hc_af43_0093(AF43:0093)
 */
uint16_t hc_af43_0b1d(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x1AE6U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->cs));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0004U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_AFF68;
    goto L_B00E1;
L_AFF68:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xB41U))); return cpu->ax;
L_B00E1:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1B3AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xAF43U, 0x0093U); /* hc_af43_0093 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    cpu->dx = (uint16_t)(cpu->ax);
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_af43_0cc8 @ AF43:0CC8 (phys 0xB00F8, 430B, 50 insns)
 * @address AF43:0CC8 (phys 0xB00F8, 430 bytes, 50 insns)
 * @ghidra int FUN_b000_00f8(undefined2 param_1,byte *param_2,int param_3,undefined4 param_4);
 * @calls hc_af43_0093(AF43:0093), hc_emit_raster_line(AF43:0000)
 */
uint16_t hc_af43_0cc8(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x1B41U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->cs));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x1B74U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->cs));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0004U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_B011B;
    goto L_B0252;
L_B011B:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xCF4U))); return cpu->ax;
L_B0252:
    { uint16_t _ea = (uint16_t)(0x18A4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x000CU);
    if (B0_ZF(cpu)) goto L_B028F;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x198EU);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x1868U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xAF43U, 0x0000U); /* hc_emit_raster_line */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    { uint16_t _ea = (uint16_t)(0x18A4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x000CU));
L_B028F:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1B7BU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xAF43U, 0x0093U); /* hc_af43_0093 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    cpu->dx = (uint16_t)(cpu->ax);
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_af43_0e76 @ AF43:0E76 (phys 0xB02A6, 325B, 26 insns)
 * @address AF43:0E76 (phys 0xB02A6, 325 bytes, 26 insns)
 * @ghidra uint * FUN_b000_02a6(undefined2 param_1,undefined1 *param_2,byte *param_3,uint *param_4,undefined2 param_5);
 * @calls hc_af43_0093(AF43:0093)
 */
uint16_t hc_af43_0e76(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x001AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x1B7DU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->cs));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0004U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_B02C1;
    goto L_B03D4;
L_B02C1:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xE9AU))); return cpu->ax;
L_B03D4:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1BA2U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xAF43U, 0x0093U); /* hc_af43_0093 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    cpu->dx = (uint16_t)(cpu->ax);
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_af43_0fbb @ AF43:0FBB (phys 0xB03EB, 124B, 45 insns)
 * @address AF43:0FBB (phys 0xB03EB, 124 bytes, 45 insns)
 * @ghidra int FUN_b000_03eb(undefined2 param_1,undefined4 param_2,int param_3);
 * @calls hc_b0fe_11a1(B0FE:11A1)
 */
uint16_t hc_af43_0fbb(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B0421;
    { uint16_t _ea = (uint16_t)(0x1860U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0014U));
    { uint16_t _ea = (uint16_t)(0x18B0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x18B0U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    { uint16_t _ea = (uint16_t)(0x18B4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si))));
    goto L_B0463;
L_B0421:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    if (B0_ZF(cpu)) goto L_B045D;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x1U)));
    B0_SET_LO(cpu->cx, (uint8_t)0x04U);
    cpu->ax = (uint16_t)(b0_shr16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x000FU));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_B045D;
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x1U)), (uint16_t)0xFF0FU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)(b0_or16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x1U)), (uint16_t)0x0000U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    { uint16_t _ea = (uint16_t)(0x18B4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xB0FEU, 0x11A1U); /* hc_b0fe_11a1 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    goto L_B0463;
L_B045D:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
L_B0463:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_af43_1037 @ AF43:1037 (phys 0xB0467, 100B, 39 insns)
 * @address AF43:1037 (phys 0xB0467, 100 bytes, 39 insns)
 * @ghidra int FUN_b000_0467(undefined2 param_1,int param_2,int param_3,int param_4);
 * @calls hc_b0fe_1207(B0FE:1207)
 */
uint16_t hc_af43_1037(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B04A1;
    { uint16_t _ea = (uint16_t)(0x1860U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0014U));
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    { uint16_t _ea = (uint16_t)(0x18B8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x18B8U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    { uint16_t _ea = (uint16_t)(0x18BCU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si))));
    goto L_B04C7;
L_B04A1:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    if (B0_ZF(cpu)) goto L_B04C3;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    { uint16_t _ea = (uint16_t)(0x18BCU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xB0FEU, 0x1207U); /* hc_b0fe_1207 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    goto L_B04C7;
L_B04C3:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    cpu->dx = (uint16_t)(cpu->ax);
L_B04C7:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_af43_109b @ AF43:109B (phys 0xB04CB, 130B, 45 insns)
 * @address AF43:109B (phys 0xB04CB, 130 bytes, 45 insns)
 * @ghidra undefined4 FUN_b000_04cb(undefined2 param_1,undefined4 param_2,int param_3);
 * @calls hc_b0fe_0ebc(B0FE:0EBC), hc_b0fe_0ee5(B0FE:0EE5)
 */
uint16_t hc_af43_109b(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B04F3;
    { uint16_t _ea = (uint16_t)(0x1854U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x000FU));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if (!B0_ZF(cpu)) goto L_B0543;
    { uint16_t _ea = (uint16_t)(0x1860U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), cpu->ax)));
    goto L_B0543;
L_B04F3:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    if (B0_ZF(cpu)) goto L_B0543;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_and16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x1U)), (uint16_t)0x00F0U);
    if (!B0_ZF(cpu)) goto L_B0543;
    { uint16_t _ea = (uint16_t)(0x1854U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x000FU));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if (!B0_ZF(cpu)) goto L_B052B;
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1884U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1882U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xB0FEU, 0x0EE5U); /* hc_b0fe_0ee5 */
    goto L_B0540;
L_B052B:
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1884U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1882U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xB0FEU, 0x0EBCU); /* hc_b0fe_0ebc */
L_B0540:
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_B0543:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_af43_111d @ AF43:111D (phys 0xB054D, 13B, 10 insns)
 * @address AF43:111D (phys 0xB054D, 13 bytes, 10 insns)
 * @ghidra void FUN_b000_054d(void);
 */
uint16_t hc_af43_111d(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    cpu->dx = (uint16_t)(cpu->ax);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_af43_112a @ AF43:112A (phys 0xB055A, 107B, 41 insns)
 * @address AF43:112A (phys 0xB055A, 107 bytes, 41 insns)
 * @ghidra void FUN_b000_055a(undefined2 param_1,int param_2,int param_3,int param_4,int param_5);
 * @calls common_vrtx_delay_ms(EFEB:069E), far_f5d8_004f(F5D8:004F), far_f5d8_0130(F5D8:0130)
 */
uint16_t hc_af43_112a(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    if (B0_ZF(cpu)) goto L_B059F;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_B059F;
L_B056D:
    { uint16_t _ea = (uint16_t)(0x18C0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B0580;
    b0_far_call(cpu, 0xF5D8U, 0x0130U); /* far_f5d8_0130 */
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (!B0_ZF(cpu)) goto L_B058E;
L_B0580:
    cpu->ax = (uint16_t)((uint16_t)0x0050U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEFEBU, 0x069EU); /* common_vrtx_delay_ms */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_B056D;
L_B058E:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xF5D8U, 0x004FU); /* far_f5d8_004f */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
L_B059F:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_B05BD;
L_B05A5:
    { uint16_t _ea = (uint16_t)(0x18C0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_B05BD;
    cpu->ax = (uint16_t)((uint16_t)0x0050U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEFEBU, 0x069EU); /* common_vrtx_delay_ms */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_B05A5;
L_B05BD:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    cpu->dx = (uint16_t)(cpu->ax);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_af43_1195 @ AF43:1195 (phys 0xB05C5, 178B, 63 insns)
 * @address AF43:1195 (phys 0xB05C5, 178 bytes, 63 insns)
 * @ghidra void FUN_b000_05c5(undefined2 param_1,int param_2,int param_3,int param_4,int param_5);
 * @calls common_vrtx_delay_ms(EFEB:069E), far_efc9_0000(EFC9:0000), far_f487_01b7(F487:01B7)
 */
uint16_t hc_af43_1195(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    if (B0_ZF(cpu)) goto L_B0637;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_B0637;
L_B05D8:
    { uint16_t _ea = (uint16_t)(0x18C4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B060A;
    { uint16_t _ea = (uint16_t)(0x18CCU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x18C8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    (void)b0_sub16(cpu, cpu->dx, b0_rd16(cpu->es, (uint16_t)(cpu->si + 0x2U)));
    if (!B0_ZF(cpu)) goto L_B05FC;
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    if (B0_ZF(cpu)) goto L_B060A;
L_B05FC:
    cpu->ax = (uint16_t)((uint16_t)0x0050U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEFEBU, 0x069EU); /* common_vrtx_delay_ms */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_B05D8;
L_B060A:
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x18D2U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x18D0U)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + 0xAU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_far_call(cpu, 0xEFC9U, 0x0000U); /* far_efc9_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    { uint16_t _ea = (uint16_t)(0x18C4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B0637;
    b0_far_call(cpu, 0xF487U, 0x01B7U); /* far_f487_01b7 */
L_B0637:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_B066F;
L_B063D:
    { uint16_t _ea = (uint16_t)(0x18C4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B066F;
    { uint16_t _ea = (uint16_t)(0x18CCU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x18C8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    (void)b0_sub16(cpu, cpu->dx, b0_rd16(cpu->es, (uint16_t)(cpu->si + 0x2U)));
    if (!B0_ZF(cpu)) goto L_B0661;
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    if (B0_ZF(cpu)) goto L_B066F;
L_B0661:
    cpu->ax = (uint16_t)((uint16_t)0x0050U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEFEBU, 0x069EU); /* common_vrtx_delay_ms */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_B063D;
L_B066F:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    cpu->dx = (uint16_t)(cpu->ax);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_af43_1247 @ AF43:1247 (phys 0xB0677, 178B, 63 insns)
 * @address AF43:1247 (phys 0xB0677, 178 bytes, 63 insns)
 * @ghidra void FUN_b000_0677(undefined2 param_1,int param_2,int param_3,int param_4,int param_5);
 * @calls common_comm_read_with_abort(E70F:0000), common_vrtx_delay_ms(EFEB:069E), far_f576_01dc(F576:01DC)
 */
uint16_t hc_af43_1247(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    if (B0_ZF(cpu)) goto L_B06E9;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_B06E9;
L_B068A:
    { uint16_t _ea = (uint16_t)(0x18D4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B06BC;
    { uint16_t _ea = (uint16_t)(0x18DCU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x18D8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    (void)b0_sub16(cpu, cpu->dx, b0_rd16(cpu->es, (uint16_t)(cpu->si + 0x2U)));
    if (!B0_ZF(cpu)) goto L_B06AE;
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    if (B0_ZF(cpu)) goto L_B06BC;
L_B06AE:
    cpu->ax = (uint16_t)((uint16_t)0x0050U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEFEBU, 0x069EU); /* common_vrtx_delay_ms */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_B068A;
L_B06BC:
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x18E2U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x18E0U)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + 0xAU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_far_call(cpu, 0xE70FU, 0x0000U); /* common_comm_read_with_abort */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    { uint16_t _ea = (uint16_t)(0x18D4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B06E9;
    b0_far_call(cpu, 0xF576U, 0x01DCU); /* far_f576_01dc */
L_B06E9:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_B0721;
L_B06EF:
    { uint16_t _ea = (uint16_t)(0x18D4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B0721;
    { uint16_t _ea = (uint16_t)(0x18DCU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x18D8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    (void)b0_sub16(cpu, cpu->dx, b0_rd16(cpu->es, (uint16_t)(cpu->si + 0x2U)));
    if (!B0_ZF(cpu)) goto L_B0713;
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    if (B0_ZF(cpu)) goto L_B0721;
L_B0713:
    cpu->ax = (uint16_t)((uint16_t)0x0050U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEFEBU, 0x069EU); /* common_vrtx_delay_ms */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_B06EF;
L_B0721:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    cpu->dx = (uint16_t)(cpu->ax);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief VRTX Task 18 (prio 90, Bank 0, FPU): Hardcopy / HPGL plotter engine
 * @address AF43:137E (phys 0xB07AE, 65 bytes, 20 insns)
 * @ghidra void FUN_b000_07ae(void);
 * @calls common_vrtx_qwait(EFEB:07A1), hc_af43_13c3(AF43:13C3), hc_b0fe_0472(B0FE:0472)
 */
uint16_t task18_hardcopy_plotter(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x18E4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    { uint16_t _ea = (uint16_t)(0x18E8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xEFEBU, 0x07A1U); /* common_vrtx_qwait */
L_B07C6:
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x18F2U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x18F0U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x18EEU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x18ECU)));
    b0_far_call(cpu, 0xB0FEU, 0x0472U); /* hc_b0fe_0472 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xAF43U, 0x13C3U); /* hc_af43_13c3 */
    goto L_B07C6;
    return cpu->ax;
}

/**
 * @brief hc_af43_13c3 @ AF43:13C3 (phys 0xB07F3, 74B, 21 insns)
 * @address AF43:13C3 (phys 0xB07F3, 74 bytes, 21 insns)
 * @ghidra void FUN_b000_07f3(void);
 * @calls hc_b0fe_0472(B0FE:0472)
 */
uint16_t hc_af43_13c3(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000EU));
L_B07FB:
    { uint16_t _ea = (uint16_t)(0x18ECU); cpu->bx = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bx); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0004U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_B081F;
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x13E5U))); return cpu->ax;
L_B081F:
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x18F2U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x18F0U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x18EEU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x18ECU)));
    b0_far_call(cpu, 0xB0FEU, 0x0472U); /* hc_b0fe_0472 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    goto L_B07FB;
    return cpu->ax;
}

/**
 * @brief hc_af43_180c @ AF43:180C (phys 0xB0C3C, 32B, 16 insns)
 * @address AF43:180C (phys 0xB0C3C, 32 bytes, 16 insns)
 * @ghidra void FUN_b000_0c3c(void);
 * @calls far_f2eb_0575(F2EB:0575)
 */
uint16_t hc_af43_180c(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0056U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF2EBU, 0x0575U); /* far_f2eb_0575 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x18FCU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_af43_182c @ AF43:182C (phys 0xB0C5C, 32B, 16 insns)
 * @address AF43:182C (phys 0xB0C5C, 32 bytes, 16 insns)
 * @ghidra void FUN_b000_0c5c(void);
 * @calls far_f2eb_0575(F2EB:0575)
 */
uint16_t hc_af43_182c(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0057U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF2EBU, 0x0575U); /* far_f2eb_0575 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x1908U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b0fe_0000 @ B0FE:0000 (phys 0xB0FE0, 32B, 16 insns)
 * @address B0FE:0000 (phys 0xB0FE0, 32 bytes, 16 insns)
 * @ghidra void FUN_b000_0fe0(void);
 * @calls far_f2eb_0575(F2EB:0575)
 */
uint16_t hc_b0fe_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000EU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF2EBU, 0x0575U); /* far_f2eb_0575 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0xD9AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b0fe_0020 @ B0FE:0020 (phys 0xB1000, 32B, 16 insns)
 * @address B0FE:0020 (phys 0xB1000, 32 bytes, 16 insns)
 * @ghidra void FUN_b000_1000(void);
 * @calls far_f2eb_0575(F2EB:0575)
 */
uint16_t hc_b0fe_0020(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000FU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF2EBU, 0x0575U); /* far_f2eb_0575 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0xD9EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b0fe_0040 @ B0FE:0040 (phys 0xB1020, 32B, 16 insns)
 * @address B0FE:0040 (phys 0xB1020, 32 bytes, 16 insns)
 * @ghidra void FUN_b000_1020(void);
 * @calls far_f2eb_0575(F2EB:0575)
 */
uint16_t hc_b0fe_0040(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF2EBU, 0x0575U); /* far_f2eb_0575 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0xDA2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b0fe_0060 @ B0FE:0060 (phys 0xB1040, 32B, 16 insns)
 * @address B0FE:0060 (phys 0xB1040, 32 bytes, 16 insns)
 * @ghidra void FUN_b000_1040(void);
 * @calls far_f2eb_0575(F2EB:0575)
 */
uint16_t hc_b0fe_0060(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0011U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF2EBU, 0x0575U); /* far_f2eb_0575 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0xDA6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b0fe_0080 @ B0FE:0080 (phys 0xB1060, 34B, 19 insns)
 * @address B0FE:0080 (phys 0xB1060, 34 bytes, 19 insns)
 * @ghidra void FUN_b000_1060(void);
 * @calls common_ipc_send_msg(F2EB:029D)
 */
uint16_t hc_b0fe_0080(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0032U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E1AU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0xF00CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF2EBU, 0x029DU); /* common_ipc_send_msg */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b0fe_0152 @ B0FE:0152 (phys 0xB1132, 148B, 53 insns)
 * @address B0FE:0152 (phys 0xB1132, 148 bytes, 53 insns)
 * @ghidra void FUN_b000_1132(undefined2 param_1,int param_2,undefined2 param_3);
 * @calls common_ipc_send_msg(F2EB:029D), far_f2eb_0000(F2EB:0000)
 */
uint16_t hc_b0fe_0152(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0010U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0xDDEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0xF00AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x0014U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000CU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0xF00AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF2EBU, 0x029DU); /* common_ipc_send_msg */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0172U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    { uint16_t _ea = (uint16_t)(0xDDEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xF2EBU, 0x0000U); /* far_f2eb_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0xDE2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si + 0x8U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0xDE6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si + 0x6U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0xDD6U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x1U)), (uint16_t)0xFF7FU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)(b0_or16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x1U)), (uint16_t)0x0000U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b0fe_01e6 @ B0FE:01E6 (phys 0xB11C6, 102B, 39 insns)
 * @address B0FE:01E6 (phys 0xB11C6, 102 bytes, 39 insns)
 * @ghidra char * FUN_b000_11c6(undefined2 param_1,char *param_2,uint *param_3);
 */
uint16_t hc_b0fe_01e6(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->es, (uint16_t)(cpu->si)), (uint8_t)0x04U);
    if (!B0_ZF(cpu)) goto L_B11E5;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0FFFU));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0004U));
    goto L_B11E8;
L_B11E5:
    cpu->ax = (uint16_t)((uint16_t)0x0014U);
L_B11E8:
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0xFFFEU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xDC6U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xDC8U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x7754U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), cpu->ax)));
    cpu->bx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->cx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    (void)b0_sub16(cpu, cpu->bx, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_B1220;
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xDC6U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xDC8U)));
    goto L_B1226;
L_B1220:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
L_B1226:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b0fe_024c @ B0FE:024C (phys 0xB122C, 550B, 26 insns)
 * @address B0FE:024C (phys 0xB122C, 550 bytes, 26 insns)
 * @ghidra uint FUN_b000_122c(undefined2 param_1,uint param_2,undefined2 param_3);
 */
uint16_t hc_b0fe_024c(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000EU));
    { uint16_t _ea = (uint16_t)(0xDC2U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    { uint16_t _ea = (uint16_t)(0xDC2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->di); cpu->si = (uint16_t)(b0_rd16(cpu->ds, _ea)); cpu->es = b0_rd16(cpu->ds, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0xDAEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr8(cpu->es, (uint16_t)(cpu->si + 0x1U), (uint8_t)(B0_AL(cpu)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0005U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_B125E;
    goto L_B144C;
L_B125E:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x287U))); return cpu->ax;
L_B144C:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b0fe_0472 @ B0FE:0472 (phys 0xB1452, 408B, 124 insns)
 * @address B0FE:0472 (phys 0xB1452, 408 bytes, 124 insns)
 * @ghidra byte * FUN_b000_1452(undefined2 param_1,byte *param_2,undefined2 *param_3);
 * @calls common_vrtx_qsignal(EFEB:0704), common_vrtx_qwait(EFEB:07A1), hc_b0fe_01e6(B0FE:01E6), hc_b0fe_0e50(B0FE:0E50), hc_b0fe_0e72(B0FE:0E72)
 */
uint16_t hc_b0fe_0472(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
L_B145A:
    { uint16_t _ea = (uint16_t)(0xDA2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xDD4U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xDD2U)));
    b0_far_call(cpu, 0xB0FEU, 0x0E50U); /* hc_b0fe_0e50 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0xDC2U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0xDBEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    (void)b0_sub16(cpu, cpu->dx, b0_rd16(cpu->es, (uint16_t)(cpu->si + 0x2U)));
    if (!B0_ZF(cpu)) goto L_B1490;
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    if (!B0_ZF(cpu)) goto L_B1490;
    goto L_B1529;
L_B1490:
    { uint16_t _ea = (uint16_t)(0xDCEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0xDCAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_B14AF;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B14B1;
L_B14AF:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B14B1:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_B14C1;
    { uint16_t _ea = (uint16_t)(0xDCAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0002U));
L_B14C1:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0xDBEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xB0FEU, 0x01E6U); /* hc_b0fe_01e6 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(0xDBEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    { uint16_t _ea = (uint16_t)(0xDB2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), cpu->ax)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0004U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_B1567;
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x529U))); return cpu->ax;
L_B1529:
    { uint16_t _ea = (uint16_t)(0xDCEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0xDD6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->di); cpu->si = (uint16_t)(b0_rd16(cpu->ds, _ea)); cpu->es = b0_rd16(cpu->ds, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0xDEAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_B154A;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B154C;
L_B154A:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B154C:
    B0_SET_LO(cpu->cx, (uint8_t)0x07U);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0080U));
    b0_wr16(cpu->es, (uint16_t)(cpu->si + 0x1U), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->es, (uint16_t)(cpu->si + 0x1U)), (uint16_t)0xFF7FU)));
    b0_wr16(cpu->es, (uint16_t)(cpu->si + 0x1U), (uint16_t)(b0_or16(cpu, b0_rd16(cpu->es, (uint16_t)(cpu->si + 0x1U)), cpu->ax)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_B1567:
    { uint16_t _ea = (uint16_t)(0xDA2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xDD4U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xDD2U)));
    b0_far_call(cpu, 0xB0FEU, 0x0E72U); /* hc_b0fe_0e72 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_B1595;
    { uint16_t _ea = (uint16_t)(0xD9AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xEFEBU, 0x0704U); /* common_vrtx_qsignal */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_B1595:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_B15AA;
    { uint16_t _ea = (uint16_t)(0xD9EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xEFEBU, 0x07A1U); /* common_vrtx_qwait */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_B15AA:
    { uint16_t _ea = (uint16_t)(0xDCEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_B15B7;
    goto L_B145A;
L_B15B7:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->es, (uint16_t)(cpu->si)), (uint8_t)0x04U);
    if (!B0_ZF(cpu)) goto L_B15CA;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    goto L_B15CE;
L_B15CA:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    cpu->dx = (uint16_t)(cpu->ax);
L_B15CE:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b0fe_060a @ B0FE:060A (phys 0xB15EA, 734B, 247 insns)
 * @address B0FE:060A (phys 0xB15EA, 734 bytes, 247 insns)
 * @ghidra void FUN_b000_15ea(undefined2 param_1,uint param_2);
 * @calls common_memcpy_bytes(F7DE:0037), common_vrtx_qsignal(EFEB:0704), hc_b0fe_01e6(B0FE:01E6), hc_b0fe_0e50(B0FE:0E50), hc_b0fe_0e72(B0FE:0E72), hc_b223_0000(B223:0000)
 */
uint16_t hc_b0fe_060a(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0014U));
    { uint16_t _ea = (uint16_t)(0xDC2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0xDA2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xDD4U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xDD2U)));
    b0_far_call(cpu, 0xB0FEU, 0x0E50U); /* hc_b0fe_0e50 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0xDB2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0xDBEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_B166A;
L_B163A:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x1U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    if (B0_ZF(cpu)) goto L_B166A;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xEU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xB0FEU, 0x01E6U); /* hc_b0fe_01e6 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    { uint16_t _ea = (uint16_t)(0xDB2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), cpu->ax)));
    goto L_B163A;
L_B166A:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
L_B1670:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0xDC2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, cpu->dx, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    if (!B0_ZF(cpu)) goto L_B1684;
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if (B0_ZF(cpu)) goto L_B16D4;
L_B1684:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_B1696;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x1U)));
    b0_misc_op(cpu, "cwde ");
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    if (!B0_ZF(cpu)) goto L_B16D4;
L_B1696:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x04U);
    if (!B0_ZF(cpu)) goto L_B16BF;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x3U)));
    B0_SET_LO(cpu->cx, (uint8_t)0x04U);
    cpu->ax = (uint16_t)(b0_shr16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x000FU));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0007U);
    if (B0_CF(cpu)) goto L_B16BF;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0002U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xB223U, 0x0000U); /* hc_b223_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_B16BF:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xEU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_far_call(cpu, 0xB0FEU, 0x01E6U); /* hc_b0fe_01e6 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    goto L_B1670;
L_B16D4:
    { uint16_t _ea = (uint16_t)(0xDB6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_B16E1;
    goto L_B179A;
L_B16E1:
    { uint16_t _ea = (uint16_t)(0xDBEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)b0_sub16(cpu, cpu->dx, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    if (B0_ZF(cpu)) goto L_B16F4;
    goto L_B179A;
L_B16F4:
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if (B0_ZF(cpu)) goto L_B16FB;
    goto L_B179A;
L_B16FB:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x01U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_B170B;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    goto L_B170E;
L_B170B:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
L_B170E:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint8_t)(B0_AL(cpu)));
    { uint16_t _ea = (uint16_t)(0xDD6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->di); cpu->si = (uint16_t)(b0_rd16(cpu->ds, _ea)); cpu->es = b0_rd16(cpu->ds, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0xDEEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x6U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xDF2U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xDF4U)));
    { uint16_t _ea = (uint16_t)(0xDEEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xEU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xB0FEU, 0x01E6U); /* hc_b0fe_01e6 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(0xDC2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    { uint16_t _ea = (uint16_t)(0xDB2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), cpu->ax)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)b0_sub16(cpu, cpu->dx, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    if (!B0_ZF(cpu)) goto L_B17AA;
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    if (!B0_ZF(cpu)) goto L_B17AA;
    { uint16_t _ea = (uint16_t)(0xDC2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    goto L_B17AA;
L_B179A:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    { uint16_t _ea = (uint16_t)(0xDC2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
L_B17AA:
    { uint16_t _ea = (uint16_t)(0xDD6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0xDBEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0xDC2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    (void)b0_sub16(cpu, cpu->dx, b0_rd16(cpu->es, (uint16_t)(cpu->si + 0x2U)));
    if (!B0_ZF(cpu)) goto L_B17D4;
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    if (B0_ZF(cpu)) goto L_B17D9;
L_B17D4:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B17DB;
L_B17D9:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B17DB:
    B0_SET_LO(cpu->cx, (uint8_t)0x07U);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0080U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x14U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x1U)), (uint16_t)0xFF7FU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)(b0_or16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x1U)), cpu->ax)));
L_B17ED:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    (void)b0_sub16(cpu, cpu->dx, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    if (!B0_ZF(cpu)) goto L_B1803;
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    if (B0_ZF(cpu)) goto L_B1864;
L_B1803:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xEU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xB0FEU, 0x01E6U); /* hc_b0fe_01e6 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    { uint16_t _ea = (uint16_t)(0xDC2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xF7DEU, 0x0037U); /* common_memcpy_bytes */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xEU));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0xDC2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xB0FEU, 0x01E6U); /* hc_b0fe_01e6 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(0xDC2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    { uint16_t _ea = (uint16_t)(0xDB2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), cpu->ax)));
    goto L_B17ED;
L_B1864:
    { uint16_t _ea = (uint16_t)(0xDCEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_B188F;
    { uint16_t _ea = (uint16_t)(0xDC2U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0xDBEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    (void)b0_sub16(cpu, cpu->dx, b0_rd16(cpu->es, (uint16_t)(cpu->si + 0x2U)));
    if (!B0_ZF(cpu)) goto L_B188A;
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    if (B0_ZF(cpu)) goto L_B188F;
L_B188A:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B1891;
L_B188F:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B1891:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0xDA2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xDD4U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xDD2U)));
    b0_far_call(cpu, 0xB0FEU, 0x0E72U); /* hc_b0fe_0e72 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_B18C2;
    { uint16_t _ea = (uint16_t)(0xD9EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xEFEBU, 0x0704U); /* common_vrtx_qsignal */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_B18C2:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b0fe_08e8 @ B0FE:08E8 (phys 0xB18C8, 462B, 171 insns)
 * @address B0FE:08E8 (phys 0xB18C8, 462 bytes, 171 insns)
 * @ghidra void FUN_b000_18c8(undefined2 param_1,undefined4 param_2);
 * @calls common_ipc_send_msg(F2EB:029D), common_report_instrument_error(E63A:0000), common_vrtx_delay_ms(EFEB:069E), common_vrtx_qwait(EFEB:07A1), far_f5d8_00ca(F5D8:00CA), meas_ui_b401_019b(B401:019B)
 */
uint16_t hc_b0fe_08e8(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0020U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_B18E2;
    goto L_B1A61;
L_B18E2:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B18FF;
    { uint16_t _ea = (uint16_t)(0xDEAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_B18F9;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B18FC;
L_B18F9:
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
L_B18FC:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)(cpu->ax));
L_B18FF:
    { uint16_t _ea = (uint16_t)(0xDF6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0xDDEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU)), (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_B191C;
    goto L_B19C9;
L_B191C:
    { uint16_t _ea = (uint16_t)(0xDD6U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)(cpu->ax));
    (void)b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1FU)), (uint16_t)0x0060U);
    if (!B0_ZF(cpu)) goto L_B1953;
    b0_far_call(cpu, 0xF5D8U, 0x00CAU); /* far_f5d8_00ca */
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (!B0_ZF(cpu)) goto L_B1953;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x000FU));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0005U);
    if (B0_ZF(cpu)) goto L_B1953;
    cpu->ax = (uint16_t)((uint16_t)0xFFFFU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x011FU);
    goto L_B1A87;
L_B1953:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)((uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0xDAEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x007FU));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    { uint16_t _ea = (uint16_t)(0xDAAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0xDBAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x7FFFU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0xDFAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    if (B0_ZF(cpu)) goto L_B19A3;
L_B1989:
    { uint16_t _ea = (uint16_t)(0xDEAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_B19A3;
    cpu->ax = (uint16_t)((uint16_t)0x0050U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEFEBU, 0x069EU); /* common_vrtx_delay_ms */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_B1989;
L_B19A3:
    { uint16_t _ea = (uint16_t)(0xDFAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1CU));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0xDDEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xF2EBU, 0x029DU); /* common_ipc_send_msg */
    goto L_B1A8D;
L_B19C9:
    { uint16_t _ea = (uint16_t)(0xDAEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0xDAAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)((uint16_t)0x0005U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU)), (uint16_t)0x0003U);
    if (!B0_ZF(cpu)) goto L_B1A0B;
    { uint16_t _ea = (uint16_t)(0xDBAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_B19FC;
    cpu->ax = (uint16_t)((uint16_t)0xFFFFU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x023BU);
    goto L_B1A87;
L_B19FC:
    cpu->ax = (uint16_t)((uint16_t)0xFFFFU);
    { uint16_t _ea = (uint16_t)(0xDBAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
    goto L_B1A28;
L_B1A0B:
    { uint16_t _ea = (uint16_t)(0xDBAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_B1A90;
    { uint16_t _ea = (uint16_t)(0xDAEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0xDBAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_B1A28:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1CU));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0xDDEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xF2EBU, 0x029DU); /* common_ipc_send_msg */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0xDFEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xEFEBU, 0x07A1U); /* common_vrtx_qwait */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0xFFFFU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x022DU);
    goto L_B1A87;
L_B1A61:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1EU));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xB401U, 0x019BU); /* meas_ui_b401_019b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_B1A90;
    cpu->ax = (uint16_t)((uint16_t)0xFFFFU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x00D8U);
L_B1A87:
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE63AU, 0x0000U); /* common_report_instrument_error */
L_B1A8D:
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_B1A90:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b0fe_0ab6 @ B0FE:0AB6 (phys 0xB1A96, 163B, 72 insns)
 * @address B0FE:0AB6 (phys 0xB1A96, 163 bytes, 72 insns)
 * @ghidra void FUN_b000_1a96(undefined2 param_1,undefined4 param_2);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), meas_ui_b401_0000(B401:0000), meas_ui_b401_019b(B401:019B)
 */
uint16_t hc_b0fe_0ab6(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xB401U, 0x0000U); /* meas_ui_b401_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0011U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xB401U, 0x0000U); /* meas_ui_b401_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0012U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xB401U, 0x0000U); /* meas_ui_b401_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), cpu->ax)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_B1B0A;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    goto L_B1B15;
L_B1B0A:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_B1B18;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
L_B1B15:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
L_B1B18:
    b0_fpu_op(cpu, "fild word ptr [bp - 2]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x10]");
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xB401U, 0x019BU); /* meas_ui_b401_019b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b0fe_0b59 @ B0FE:0B59 (phys 0xB1B39, 91B, 45 insns)
 * @address B0FE:0B59 (phys 0xB1B39, 91 bytes, 45 insns)
 * @ghidra void FUN_b000_1b39(undefined2 param_1,undefined4 param_2);
 * @calls common_report_instrument_error(E63A:0000), meas_ui_b401_019b(B401:019B)
 */
uint16_t hc_b0fe_0b59(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0009U));
    cpu->si = (uint16_t)(cpu->ax);
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x0009U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_B1B53;
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x0010U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_B1B61;
L_B1B53:
    cpu->ax = (uint16_t)((uint16_t)0xFFFFU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x00D7U);
    goto L_B1B87;
L_B1B61:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0010U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->si);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xB401U, 0x019BU); /* meas_ui_b401_019b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_B1B90;
    cpu->ax = (uint16_t)((uint16_t)0xFFFFU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x13CAU);
L_B1B87:
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE63AU, 0x0000U); /* common_report_instrument_error */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_B1B90:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b0fe_0bb4 @ B0FE:0BB4 (phys 0xB1B94, 297B, 119 insns)
 * @address B0FE:0BB4 (phys 0xB1B94, 297 bytes, 119 insns)
 * @ghidra void FUN_b000_1b94(undefined2 param_1,int param_2,undefined4 param_3);
 * @calls common_report_instrument_error(E63A:0000), common_vrtx_lock(EFEB:07BD), common_vrtx_unlock(EFEB:07C3), hc_b0fe_0b59(B0FE:0B59), meas_ui_b401_0000(B401:0000), meas_ui_b401_019b(B401:019B)
 */
uint16_t hc_b0fe_0bb4(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000CU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    b0_far_call(cpu, 0xEFEBU, 0x07BDU); /* common_vrtx_lock */
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xB401U, 0x0000U); /* meas_ui_b401_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + 0xAU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xB401U, 0x019BU); /* meas_ui_b401_019b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0006U);
    if (B0_ZF(cpu)) goto L_B1C4B;
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0009U);
    if (B0_ZF(cpu)) goto L_B1BEB;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0008U));
    goto L_B1C8F;
L_B1BEB:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_B1C00;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0003U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_B1C18;
L_B1C00:
    cpu->ax = (uint16_t)((uint16_t)0xFFFFU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x00D7U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE63AU, 0x0000U); /* common_report_instrument_error */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    goto L_B1C9E;
L_B1C18:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0006U);
    if (!B0_ZF(cpu)) goto L_B1C23;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B1C25;
L_B1C23:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B1C25:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->cx = (uint16_t)(cpu->ax);
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cpu->si = (uint16_t)(b0_shl16(cpu, cpu->si, (uint8_t)((uint8_t)0x01U)));
    cpu->si = (uint16_t)(b0_shl16(cpu, cpu->si, (uint8_t)((uint8_t)0x01U)));
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, cpu->cx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->si + 0xE0AU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xCU), (uint16_t)(cpu->ax));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xB0FEU, 0x0B59U); /* hc_b0fe_0b59 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_B1C9E;
L_B1C4B:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xB401U, 0x0000U); /* meas_ui_b401_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->si + 0x8U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->di));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xE02U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_B1C7D;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0003U);
    if (!B0_ZF(cpu)) goto L_B1C85;
L_B1C7D:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_or16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), cpu->ax)));
    goto L_B1C8B;
L_B1C85:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), cpu->ax)));
L_B1C8B:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
L_B1C8F:
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xB401U, 0x019BU); /* meas_ui_b401_019b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_B1C9E:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xB401U, 0x019BU); /* meas_ui_b401_019b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_far_call(cpu, 0xEFEBU, 0x07C3U); /* common_vrtx_unlock */
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b0fe_0cdd @ B0FE:0CDD (phys 0xB1CBD, 27B, 14 insns)
 * @address B0FE:0CDD (phys 0xB1CBD, 27 bytes, 14 insns)
 * @ghidra void FUN_b000_1cbd(void);
 * @calls hc_b0fe_0bb4(B0FE:0BB4)
 */
uint16_t hc_b0fe_0cdd(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xB0FEU, 0x0BB4U); /* hc_b0fe_0bb4 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b0fe_0cf8 @ B0FE:0CF8 (phys 0xB1CD8, 27B, 14 insns)
 * @address B0FE:0CF8 (phys 0xB1CD8, 27 bytes, 14 insns)
 * @ghidra void FUN_b000_1cd8(void);
 * @calls hc_b0fe_0bb4(B0FE:0BB4)
 */
uint16_t hc_b0fe_0cf8(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xB0FEU, 0x0BB4U); /* hc_b0fe_0bb4 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b0fe_0d13 @ B0FE:0D13 (phys 0xB1CF3, 27B, 14 insns)
 * @address B0FE:0D13 (phys 0xB1CF3, 27 bytes, 14 insns)
 * @ghidra void FUN_b000_1cf3(void);
 * @calls hc_b0fe_0bb4(B0FE:0BB4)
 */
uint16_t hc_b0fe_0d13(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xB0FEU, 0x0BB4U); /* hc_b0fe_0bb4 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b0fe_0d2e @ B0FE:0D2E (phys 0xB1D0E, 26B, 14 insns)
 * @address B0FE:0D2E (phys 0xB1D0E, 26 bytes, 14 insns)
 * @ghidra void FUN_b000_1d0e(void);
 * @calls hc_b0fe_0bb4(B0FE:0BB4)
 */
uint16_t hc_b0fe_0d2e(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xB0FEU, 0x0BB4U); /* hc_b0fe_0bb4 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b0fe_0d48 @ B0FE:0D48 (phys 0xB1D28, 27B, 14 insns)
 * @address B0FE:0D48 (phys 0xB1D28, 27 bytes, 14 insns)
 * @ghidra void FUN_b000_1d28(void);
 * @calls hc_b0fe_0bb4(B0FE:0BB4)
 */
uint16_t hc_b0fe_0d48(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xB0FEU, 0x0BB4U); /* hc_b0fe_0bb4 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b0fe_0d63 @ B0FE:0D63 (phys 0xB1D43, 27B, 14 insns)
 * @address B0FE:0D63 (phys 0xB1D43, 27 bytes, 14 insns)
 * @ghidra void FUN_b000_1d43(void);
 * @calls hc_b0fe_0bb4(B0FE:0BB4)
 */
uint16_t hc_b0fe_0d63(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xB0FEU, 0x0BB4U); /* hc_b0fe_0bb4 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b0fe_0d7e @ B0FE:0D7E (phys 0xB1D5E, 27B, 14 insns)
 * @address B0FE:0D7E (phys 0xB1D5E, 27 bytes, 14 insns)
 * @ghidra void FUN_b000_1d5e(void);
 * @calls hc_b0fe_0bb4(B0FE:0BB4)
 */
uint16_t hc_b0fe_0d7e(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xB0FEU, 0x0BB4U); /* hc_b0fe_0bb4 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b0fe_0e50 @ B0FE:0E50 (phys 0xB1E30, 34B, 17 insns)
 * @address B0FE:0E50 (phys 0xB1E30, 34 bytes, 17 insns)
 * @ghidra void FUN_b000_1e30(undefined2 param_1,int *param_2);
 * @calls common_vrtx_qaccept_or_pend(EFEB:04D7)
 */
uint16_t hc_b0fe_0e50(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_misc_op(cpu, "lock inc word ptr [si]");
    if (B0_ZF(cpu)) goto L_B1E4C;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_far_call(cpu, 0xEFEBU, 0x04D7U); /* common_vrtx_qaccept_or_pend */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_B1E4C:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b0fe_0e72 @ B0FE:0E72 (phys 0xB1E52, 39B, 20 insns)
 * @address B0FE:0E72 (phys 0xB1E52, 39 bytes, 20 insns)
 * @ghidra void FUN_b000_1e52(undefined2 param_1,int *param_2);
 * @calls common_vrtx_qsignal(EFEB:0704)
 */
uint16_t hc_b0fe_0e72(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->flags &= (uint16_t)~B0_FLAG_IF;
    b0_misc_op(cpu, "lock dec word ptr [si]");
    if (!B0_SF(cpu)) goto L_B1E6B;
    b0_wr16(cpu->ds, (uint16_t)(cpu->si), (uint16_t)((uint16_t)0xFFFFU));
    cpu->flags |= B0_FLAG_IF;
L_B1E65:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
L_B1E6B:
    cpu->flags |= B0_FLAG_IF;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_far_call(cpu, 0xEFEBU, 0x0704U); /* common_vrtx_qsignal */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_B1E65;
    return cpu->ax;
}

/**
 * @brief hc_b0fe_0e99 @ B0FE:0E99 (phys 0xB1E79, 35B, 21 insns)
 * @address B0FE:0E99 (phys 0xB1E79, 35 bytes, 21 insns)
 * @ghidra void FUN_b000_1e79(undefined2 param_1,int *param_2);
 */
uint16_t hc_b0fe_0e99(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->bx = (uint16_t)(cpu->di);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    cpu->cx = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->di)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->cx));
    cpu->di = (uint16_t)(b0_inc16(cpu, cpu->di));
    cpu->flags |= B0_FLAG_DF;
    b0_str_op(cpu, "repe scasb al, byte ptr es:[di]");
    if (B0_ZF(cpu)) goto L_B1E93;
    cpu->ax = (uint16_t)(cpu->cx);
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
L_B1E93:
    b0_wr16(cpu->es, (uint16_t)(cpu->bx), (uint16_t)(cpu->ax));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b0fe_0ebc @ B0FE:0EBC (phys 0xB1E9C, 41B, 22 insns)
 * @address B0FE:0EBC (phys 0xB1E9C, 41 bytes, 22 insns)
 * @ghidra int * FUN_b000_1e9c(undefined2 param_1,int *param_2,int param_3);
 */
uint16_t hc_b0fe_0ebc(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->cx = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->di)));
    if ((cpu->cx == 0U)) goto L_B1EBA;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->bx = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, (uint16_t)0x0002U));
    cpu->flags &= (uint16_t)~B0_FLAG_DF;
L_B1EB0:
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->di)));
    B0_SET_LO(cpu->ax, b0_shl8(cpu, B0_AL(cpu), (uint8_t)((uint8_t)0x01U)));
    b0_misc_op(cpu, "xlatb ");
    b0_str_op(cpu, "stosb");
    if ((--cpu->cx, cpu->cx != 0U)) goto L_B1EB0;
L_B1EBA:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->ax = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->dx = (uint16_t)(cpu->ds);
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b0fe_0ee5 @ B0FE:0EE5 (phys 0xB1EC5, 79B, 45 insns)
 * @address B0FE:0EE5 (phys 0xB1EC5, 79 bytes, 45 insns)
 * @ghidra int * FUN_b000_1ec5(undefined2 param_1,int *param_2,int param_3);
 */
uint16_t hc_b0fe_0ee5(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->cx = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->di)));
    if ((cpu->cx == 0U)) goto L_B1F09;
    b0_push(cpu, cpu->cx);
    b0_wr16(cpu->es, (uint16_t)(cpu->di), (uint16_t)(b0_shl16(cpu, b0_rd16(cpu->es, (uint16_t)(cpu->di)), (uint8_t)((uint8_t)0x01U))));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, (uint16_t)0x0002U));
    b0_push(cpu, cpu->di);
    cpu->si = (uint16_t)(cpu->di);
    cpu->ax = (uint16_t)(cpu->es);
    cpu->ds = (uint16_t)(cpu->ax);
    cpu->dx = (uint16_t)(cpu->cx);
    cpu->dx = (uint16_t)(b0_dec16(cpu, cpu->dx));
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, cpu->dx));
    cpu->dx = (uint16_t)(b0_shl16(cpu, cpu->dx, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->dx));
    cpu->flags |= B0_FLAG_DF;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B1EEC:
    b0_str_op(cpu, "lodsb");
    b0_str_op(cpu, "stosw");
    if ((--cpu->cx, cpu->cx != 0U)) goto L_B1EEC;
    cpu->flags &= (uint16_t)~B0_FLAG_DF;
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->cx = (uint16_t)(b0_pop(cpu));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->bx = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
L_B1EF6:
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->di)));
    B0_SET_LO(cpu->ax, b0_shl8(cpu, B0_AL(cpu), (uint8_t)((uint8_t)0x01U)));
    B0_SET_HI(cpu->ax, B0_AL(cpu));
    B0_SET_LO(cpu->ax, b0_inc8(cpu, B0_AL(cpu)));
    b0_misc_op(cpu, "xlatb ");
    b0_str_op(cpu, "stosb");
    B0_SET_LO(cpu->ax, B0_AH(cpu));
    b0_misc_op(cpu, "xlatb ");
    b0_str_op(cpu, "stosb");
    if ((--cpu->cx, cpu->cx != 0U)) goto L_B1EF6;
L_B1F09:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->ax = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->dx = (uint16_t)(cpu->ds);
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b0fe_0f34 @ B0FE:0F34 (phys 0xB1F14, 90B, 49 insns)
 * @address B0FE:0F34 (phys 0xB1F14, 90 bytes, 49 insns)
 * @ghidra void FUN_b000_1f14(undefined2 param_1,uint *param_2,uint *param_3,char param_4);
 */
uint16_t hc_b0fe_0f34(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->cx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->si)));
    if ((cpu->cx == 0U)) goto L_B1F61;
    cpu->dx = (uint16_t)(cpu->cx);
    cpu->bx = (uint16_t)(cpu->cx);
    cpu->cx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    cpu->cx = (uint16_t)(b0_inc16(cpu, cpu->cx));
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, (uint16_t)0x0002U));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, (uint16_t)0x0002U));
    B0_SET_HI(cpu->ax, (uint8_t)0x01U);
    cpu->flags &= (uint16_t)~B0_FLAG_DF;
    goto L_B1F3F;
L_B1F37:
    B0_SET_LO(cpu->ax, B0_AH(cpu));
    b0_str_op(cpu, "stosb");
    cpu->dx = (uint16_t)(b0_dec16(cpu, cpu->dx));
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_B1F50;
    B0_SET_HI(cpu->ax, (uint8_t)0x01U);
L_B1F3F:
    b0_str_op(cpu, "lodsb");
    B0_SET_LO(cpu->ax, b0_rcr8(cpu, B0_AL(cpu), (uint8_t)(B0_CL(cpu))));
    B0_SET_HI(cpu->ax, b0_rcl8(cpu, B0_AH(cpu), (uint8_t)((uint8_t)0x01U)));
    if (B0_CF(cpu)) goto L_B1F37;
    cpu->dx = (uint16_t)(b0_dec16(cpu, cpu->dx));
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_B1F3F;
L_B1F49:
    B0_SET_HI(cpu->ax, b0_rcl8(cpu, B0_AH(cpu), (uint8_t)((uint8_t)0x01U)));
    if (!B0_CF(cpu)) goto L_B1F49;
    B0_SET_LO(cpu->ax, B0_AH(cpu));
    b0_str_op(cpu, "stosb");
L_B1F50:
    cpu->flags |= B0_FLAG_DF;
    cpu->di = (uint16_t)(b0_dec16(cpu, cpu->di));
    B0_SET_LO(cpu->ax, b0_sub8(cpu, B0_AL(cpu), B0_AL(cpu)));
    cpu->bx = (uint16_t)(b0_add16(cpu, cpu->bx, (uint16_t)0x0007U));
    cpu->bx = (uint16_t)(b0_shr16(cpu, cpu->bx, (uint8_t)((uint8_t)0x03U)));
    cpu->cx = (uint16_t)(cpu->bx);
    b0_str_op(cpu, "repe scasb al, byte ptr es:[di]");
    if (B0_ZF(cpu)) goto L_B1F61;
    cpu->cx = (uint16_t)(b0_inc16(cpu, cpu->cx));
L_B1F61:
    cpu->ax = (uint16_t)(cpu->cx);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b0fe_0f8e @ B0FE:0F8E (phys 0xB1F6E, 115B, 60 insns)
 * @address B0FE:0F8E (phys 0xB1F6E, 115 bytes, 60 insns)
 * @ghidra void FUN_b000_1f6e(undefined2 param_1,int *param_2,int *param_3,int param_4);
 */
uint16_t hc_b0fe_0f8e(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->flags &= (uint16_t)~B0_FLAG_DF;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->cx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->si)));
    if ((cpu->cx == 0U)) goto L_B1FD4;
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, (uint16_t)0x0002U));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, (uint16_t)0x0002U));
    cpu->bx = (uint16_t)(cpu->di);
    cpu->ax = (uint16_t)((uint16_t)0x0100U);
    cpu->dx = (uint16_t)((uint16_t)0x0500U);
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B1FB7;
    goto L_B1F9E;
L_B1F95:
    B0_SET_LO(cpu->ax, B0_AH(cpu));
    b0_str_op(cpu, "stosb");
    cpu->cx = (uint16_t)(b0_dec16(cpu, cpu->cx));
    if ((cpu->cx == 0U)) goto L_B1FC7;
    cpu->ax = (uint16_t)((uint16_t)0x0100U);
L_B1F9E:
    b0_str_op(cpu, "lodsb");
    (void)b0_sub8(cpu, B0_DL(cpu), B0_AL(cpu));
    B0_SET_HI(cpu->ax, b0_rcl8(cpu, B0_AH(cpu), (uint8_t)((uint8_t)0x01U)));
    (void)b0_sub8(cpu, B0_DH(cpu), B0_AL(cpu));
    B0_SET_HI(cpu->ax, b0_rcl8(cpu, B0_AH(cpu), (uint8_t)((uint8_t)0x01U)));
    if (B0_CF(cpu)) goto L_B1F95;
    if ((--cpu->cx, cpu->cx != 0U)) goto L_B1F9E;
    goto L_B1FC0;
L_B1FAE:
    B0_SET_LO(cpu->ax, B0_AH(cpu));
    b0_str_op(cpu, "stosb");
    cpu->cx = (uint16_t)(b0_dec16(cpu, cpu->cx));
    if ((cpu->cx == 0U)) goto L_B1FC7;
    cpu->ax = (uint16_t)((uint16_t)0x0100U);
L_B1FB7:
    b0_str_op(cpu, "lodsb");
    (void)b0_sub8(cpu, B0_DL(cpu), B0_AL(cpu));
    B0_SET_HI(cpu->ax, b0_rcl8(cpu, B0_AH(cpu), (uint8_t)((uint8_t)0x01U)));
    if (B0_CF(cpu)) goto L_B1FAE;
    if ((--cpu->cx, cpu->cx != 0U)) goto L_B1FB7;
L_B1FC0:
    B0_SET_HI(cpu->ax, b0_shl8(cpu, B0_AH(cpu), (uint8_t)((uint8_t)0x01U)));
    if (!B0_CF(cpu)) goto L_B1FC0;
    B0_SET_LO(cpu->ax, B0_AH(cpu));
    b0_str_op(cpu, "stosb");
L_B1FC7:
    cpu->flags |= B0_FLAG_DF;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    cpu->cx = (uint16_t)(cpu->di);
    cpu->cx = (uint16_t)(b0_sub16(cpu, cpu->cx, cpu->bx));
    cpu->di = (uint16_t)(b0_dec16(cpu, cpu->di));
    b0_str_op(cpu, "repe scasb al, byte ptr es:[di]");
    if (B0_ZF(cpu)) goto L_B1FD4;
    cpu->cx = (uint16_t)(b0_inc16(cpu, cpu->cx));
L_B1FD4:
    cpu->ax = (uint16_t)(cpu->cx);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b0fe_1001 @ B0FE:1001 (phys 0xB1FE1, 97B, 35 insns)
 * @address B0FE:1001 (phys 0xB1FE1, 97 bytes, 35 insns)
 * @ghidra byte * FUN_b000_1fe1(uint param_1,uint *param_2,byte *param_3,byte *param_4,byte *param_5,byte *param_6,char param_7,byte *param_8,byte *param_9,char param_10,byte *param_11);
 */
uint16_t hc_b0fe_1001(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    cpu->cx = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, cpu->ax));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, cpu->cx));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_B1FFD;
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
L_B1FFD:
    if ((cpu->cx == 0U)) goto L_B203C;
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, (uint16_t)0x0002U));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, (uint16_t)0x0004U));
    cpu->bx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    cpu->bx = (uint16_t)(b0_dec16(cpu, cpu->bx));
    cpu->dx = (uint16_t)(cpu->bx);
    cpu->dx = (uint16_t)(b0_shr16(cpu, cpu->dx, (uint8_t)((uint8_t)0x02U)));
    cpu->di = (uint16_t)(b0_sub16(cpu, cpu->di, cpu->dx));
    cpu->bx = (uint16_t)(b0_and16(cpu, cpu->bx, (uint16_t)0x0003U));
    cpu->bx = (uint16_t)(b0_shl16(cpu, cpu->bx, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x1072U)));
    goto L_B2022;
L_B2022:
    B0_SET_LO(cpu->bx, b0_rd8(cpu->es, (uint16_t)(cpu->si)));
    cpu->bx = (uint16_t)(b0_and16(cpu, cpu->bx, (uint16_t)0x0007U));
    cpu->bx = (uint16_t)(b0_shl16(cpu, cpu->bx, (uint8_t)((uint8_t)0x01U)));
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x1062U))); return cpu->ax;
L_B203C:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b0fe_107a @ B0FE:107A (phys 0xB205A, 85B, 28 insns)
 * @address B0FE:107A (phys 0xB205A, 85 bytes, 28 insns)
 * @ghidra void FUN_b000_205a(undefined2 param_1,uint *param_2,int *param_3);
 */
uint16_t hc_b0fe_107a(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->cx = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->di)));
    if ((cpu->cx == 0U)) goto L_B20A9;
    cpu->ax = (uint16_t)(cpu->cx);
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, cpu->ax));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, cpu->cx));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->si)));
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_B2076;
    b0_wr16(cpu->ds, (uint16_t)(cpu->si), (uint16_t)(cpu->ax));
L_B2076:
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    cpu->bx = (uint16_t)(b0_sub16(cpu, cpu->bx, cpu->bx));
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, (uint16_t)0x0002U));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, (uint16_t)0x0002U));
    goto L_B2088;
L_B2088:
    B0_SET_LO(cpu->bx, b0_add8(cpu, B0_BL(cpu), b0_rd8(cpu->es, (uint16_t)(cpu->di))));
    B0_SET_LO(cpu->bx, b0_and8(cpu, B0_BL(cpu), (uint8_t)0x0FU));
    cpu->bx = (uint16_t)(b0_shl16(cpu, cpu->bx, (uint8_t)((uint8_t)0x01U)));
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x10CFU))); return cpu->ax;
L_B20A9:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b0fe_10ef @ B0FE:10EF (phys 0xB20CF, 95B, 28 insns)
 * @address B0FE:10EF (phys 0xB20CF, 95 bytes, 28 insns)
 * @ghidra void FUN_b000_20cf(undefined2 param_1,uint *param_2,int *param_3);
 */
uint16_t hc_b0fe_10ef(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->cx = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->di)));
    if ((cpu->cx == 0U)) goto L_B2128;
    cpu->ax = (uint16_t)(cpu->cx);
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, cpu->ax));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, cpu->cx));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->si)));
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_B20EB;
    b0_wr16(cpu->ds, (uint16_t)(cpu->si), (uint16_t)(cpu->ax));
L_B20EB:
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    cpu->bx = (uint16_t)(b0_sub16(cpu, cpu->bx, cpu->bx));
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, (uint16_t)0x0002U));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, (uint16_t)0x0002U));
    goto L_B20FD;
L_B20FD:
    B0_SET_LO(cpu->bx, b0_add8(cpu, B0_BL(cpu), b0_rd8(cpu->es, (uint16_t)(cpu->di))));
    B0_SET_LO(cpu->bx, b0_and8(cpu, B0_BL(cpu), (uint8_t)0x0FU));
    cpu->bx = (uint16_t)(b0_shl16(cpu, cpu->bx, (uint8_t)((uint8_t)0x01U)));
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x114EU))); return cpu->ax;
L_B2128:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b0fe_116e @ B0FE:116E (phys 0xB214E, 51B, 25 insns)
 * @address B0FE:116E (phys 0xB214E, 51 bytes, 25 insns)
 * @ghidra void FUN_b000_214e(undefined2 param_1,uint *param_2,uint *param_3,byte param_4);
 */
uint16_t hc_b0fe_116e(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->bx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->si)));
    (void)b0_sub16(cpu, cpu->bx, b0_rd16(cpu->es, (uint16_t)(cpu->di)));
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_B2163;
    b0_wr16(cpu->es, (uint16_t)(cpu->di), (uint16_t)(cpu->bx));
L_B2163:
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, (uint16_t)0x0002U));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, (uint16_t)0x0002U));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
L_B216C:
    cpu->bx = (uint16_t)(b0_or16(cpu, cpu->bx, cpu->bx));
    if (B0_ZF(cpu)) goto L_B217B;
    cpu->bx = (uint16_t)(b0_dec16(cpu, cpu->bx));
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), (uint8_t)0x00U);
    if (B0_ZF(cpu)) goto L_B216C;
    b0_wr8(cpu->es, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(b0_or8(cpu, b0_rd8(cpu->es, (uint16_t)(cpu->bx + cpu->di)), B0_AL(cpu))));
    goto L_B216C;
L_B217B:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b0fe_11a1 @ B0FE:11A1 (phys 0xB2181, 86B, 44 insns)
 * @address B0FE:11A1 (phys 0xB2181, 86 bytes, 44 insns)
 * @ghidra int * FUN_b000_2181(undefined2 param_1,int *param_2,uint *param_3);
 */
uint16_t hc_b0fe_11a1(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->flags &= (uint16_t)~B0_FLAG_DF;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_str_op(cpu, "lodsw");
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0FFFU));
    cpu->bx = (uint16_t)(cpu->ax);
    cpu->bx = (uint16_t)(b0_add16(cpu, cpu->bx, cpu->si));
    (void)b0_sub16(cpu, cpu->bx, cpu->si);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_B21C3;
    cpu->cx = (uint16_t)(b0_sub16(cpu, cpu->cx, cpu->cx));
L_B219E:
    b0_str_op(cpu, "lodsb");
    B0_SET_HI(cpu->ax, B0_AL(cpu));
    B0_SET_LO(cpu->ax, b0_and8(cpu, B0_AL(cpu), (uint8_t)0x07U));
    B0_SET_HI(cpu->ax, b0_shr8(cpu, B0_AH(cpu), (uint8_t)((uint8_t)0x03U)));
    B0_SET_LO(cpu->cx, B0_AH(cpu));
    B0_SET_HI(cpu->ax, b0_and8(cpu, B0_AH(cpu), (uint8_t)0x07U));
    B0_SET_LO(cpu->cx, b0_shr8(cpu, B0_CL(cpu), (uint8_t)((uint8_t)0x03U)));
    if (!B0_ZF(cpu)) goto L_B21BD;
    B0_SET_LO(cpu->cx, b0_rd8(cpu->ds, (uint16_t)(cpu->si)));
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    (void)b0_sub8(cpu, B0_CL(cpu), (uint8_t)0x04U);
    if (!B0_CF(cpu)) goto L_B21BD;
    B0_SET_HI(cpu->cx, b0_rd8(cpu->ds, (uint16_t)(cpu->si)));
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    { uint16_t _t = (uint16_t)(B0_CH(cpu)); B0_SET_HI(cpu->cx, B0_CL(cpu)); B0_SET_LO(cpu->cx, _t); }
L_B21BD:
    b0_str_op(cpu, "rep stosw word ptr es:[di], ax");
    (void)b0_sub16(cpu, cpu->bx, cpu->si);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_B219E;
L_B21C3:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cpu->si);
    cpu->dx = (uint16_t)(cpu->ds);
    cpu->di = (uint16_t)(b0_sub16(cpu, cpu->di, cpu->si));
    cpu->di = (uint16_t)(b0_sub16(cpu, cpu->di, (uint16_t)0x0002U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->si), (uint16_t)(cpu->di));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b0fe_1207 @ B0FE:1207 (phys 0xB21E7, 64B, 33 insns)
 * @address B0FE:1207 (phys 0xB21E7, 64 bytes, 33 insns)
 * @ghidra int * FUN_b000_21e7(undefined2 param_1,int *param_2,uint *param_3);
 */
uint16_t hc_b0fe_1207(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->flags &= (uint16_t)~B0_FLAG_DF;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_str_op(cpu, "lodsw");
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0FFFU));
    cpu->cx = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    b0_str_op(cpu, "stosw");
    B0_SET_LO(cpu->dx, (uint8_t)0x0FU);
    cpu->bx = (uint16_t)(b0_sub16(cpu, cpu->bx, cpu->bx));
L_B2200:
    b0_str_op(cpu, "lodsb");
    B0_SET_HI(cpu->ax, B0_AL(cpu));
    B0_SET_LO(cpu->bx, B0_AL(cpu));
    B0_SET_LO(cpu->bx, b0_shr8(cpu, B0_BL(cpu), (uint8_t)((uint8_t)0x04U)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->cs, (uint16_t)(cpu->bx + 0x11F7U)));
    b0_str_op(cpu, "stosb");
    B0_SET_LO(cpu->bx, B0_AH(cpu));
    B0_SET_LO(cpu->bx, b0_and8(cpu, B0_BL(cpu), B0_DL(cpu)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->cs, (uint16_t)(cpu->bx + 0x11F7U)));
    b0_str_op(cpu, "stosb");
    if ((--cpu->cx, cpu->cx != 0U)) goto L_B2200;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cpu->di);
    cpu->dx = (uint16_t)(cpu->es);
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b223_0000 @ B223:0000 (phys 0xB2230, 62B, 26 insns)
 * @address B223:0000 (phys 0xB2230, 62 bytes, 26 insns)
 * @ghidra void FUN_b000_2230(undefined2 param_1,undefined4 param_2);
 * @calls far_eeb5_00be(EEB5:00BE), far_f117_04c8(F117:04C8)
 */
uint16_t hc_b223_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x1U)));
    B0_SET_LO(cpu->cx, (uint8_t)0x04U);
    cpu->ax = (uint16_t)(b0_shr16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x000FU));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0008U);
    if (B0_ZF(cpu)) goto L_B2256;
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0009U);
    if (!B0_ZF(cpu)) goto L_B226A;
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_far_call(cpu, 0xEEB5U, 0x00BEU); /* far_eeb5_00be */
    goto L_B2267;
L_B2256:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_B226A;
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    b0_far_call(cpu, 0xF117U, 0x04C8U); /* far_f117_04c8 */
L_B2267:
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_B226A:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b223_003e @ B223:003E (phys 0xB226E, 289B, 94 insns)
 * @address B223:003E (phys 0xB226E, 289 bytes, 94 insns)
 * @ghidra int FUN_b000_226e(void);
 * @calls far_f8be_006c(F8BE:006C)
 */
uint16_t hc_b223_003e(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x0AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cpu->ax = (uint16_t)(b0_sar16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0007U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0x10U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x0003U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0004U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_B22BD;
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x77U))); return cpu->ax;
L_B22BD:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x14E8U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x14EAU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x14ECU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if (B0_ZF(cpu)) goto L_B22F6;
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1719U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xF8BEU, 0x006CU); /* far_f8be_006c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
L_B22F6:
    { uint16_t _ea = (uint16_t)(0x14F0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if (B0_ZF(cpu)) goto L_B232E;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->si = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x14F0U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->si), (uint16_t)(cpu->di));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x1524U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x1522U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xF8BEU, 0x006CU); /* far_f8be_006c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
L_B232E:
    { uint16_t _ea = (uint16_t)(0x14F4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if (B0_ZF(cpu)) goto L_B236B;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    cpu->si = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x14F4U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->si), (uint16_t)(cpu->di));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x1538U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x1536U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1720U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xF8BEU, 0x006CU); /* far_f8be_006c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
L_B236B:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di - 0x1U)), (uint8_t)0x0AU);
    if (!B0_ZF(cpu)) goto L_B237C;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    goto L_B2389;
L_B237C:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di - 0x1U), (uint8_t)((uint8_t)0x0AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
L_B2389:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b223_015f @ B223:015F (phys 0xB238F, 275B, 109 insns)
 * @address B223:015F (phys 0xB238F, 275 bytes, 109 insns)
 * @ghidra void FUN_b000_238f(undefined2 param_1,undefined2 param_2,undefined2 param_3);
 * @calls common_fpu_push_double(F9CA:0011), common_sprintf_len(F8BE:004A)
 */
uint16_t hc_b223_015f(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0016U));
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x20U)));
    cpu->si = (uint16_t)(b0_shl16(cpu, cpu->si, (uint8_t)((uint8_t)0x01U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x22U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    B0_SET_LO(cpu->cx, (uint8_t)0x03U);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, cpu->si));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x15AAU));
    cpu->dx = (uint16_t)(cpu->cs);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x1U)));
    b0_misc_op(cpu, "cwde ");
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    b0_misc_op(cpu, "cwde ");
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x22U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x1EU)));
    B0_SET_LO(cpu->cx, (uint8_t)0x04U);
    cpu->ax = (uint16_t)(b0_sar16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0800U);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->di));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0x1EU), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x000DU);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_B2435;
    b0_fpu_op(cpu, "fild word ptr cs:[0x14fa]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x16]");
    b0_fpu_op(cpu, "fild word ptr cs:[0x14f8]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0xe]");
    b0_fpu_op(cpu, "fld qword ptr [bp + 0x16]");
    b0_fpu_op(cpu, "fdiv qword ptr [bp - 0xe]");
    b0_fpu_op(cpu, "fadd qword ptr [bp - 0x16]");
    b0_fpu_op(cpu, "fstp qword ptr [bp + 0x16]");
    b0_fpu_op(cpu, "fld qword ptr [bp + 0x16]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x1EU)));
    b0_fpu_op(cpu, "fld qword ptr [bp + 0x16]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x1558U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x1556U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xF8BEU, 0x004AU); /* common_sprintf_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x001AU));
    goto L_B249C;
L_B2435:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x000BU);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_B2455;
    b0_fpu_op(cpu, "fild word ptr cs:[0x14fa]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x16]");
    b0_fpu_op(cpu, "fild word ptr cs:[0x14f8]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0xe]");
    b0_fpu_op(cpu, "fld qword ptr [bp + 0xe]");
    goto L_B246D;
L_B2455:
    b0_fpu_op(cpu, "fild word ptr cs:[0x14fa]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x16]");
    b0_fpu_op(cpu, "fild word ptr cs:[0x14f8]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0xe]");
    b0_fpu_op(cpu, "fld qword ptr [bp + 0x16]");
L_B246D:
    b0_fpu_op(cpu, "fdiv qword ptr [bp - 0xe]");
    b0_fpu_op(cpu, "fadd qword ptr [bp - 0x16]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x1EU)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x1558U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x1556U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xF8BEU, 0x004AU); /* common_sprintf_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0012U));
L_B249C:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b223_0272 @ B223:0272 (phys 0xB24A2, 833B, 301 insns)
 * @address B223:0272 (phys 0xB24A2, 833 bytes, 301 insns)
 * @ghidra int FUN_b000_24a2(undefined2 param_1,undefined1 *param_2,undefined2 param_3,undefined4 param_4,uint *param_5,undefined2 param_6);
 * @calls common_fpu_load_i16(F9CA:0020), common_fpu_push_double(F9CA:0011), far_f8be_006c(F8BE:006C), hc_b223_003e(B223:003E), hc_b223_015f(B223:015F)
 */
uint16_t hc_b223_0272(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0050U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    (void)b0_and16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x7U)), (uint16_t)0x00C0U);
    if (!B0_ZF(cpu)) goto L_B24C5;
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    goto L_B24C8;
L_B24C5:
    cpu->ax = (uint16_t)((uint16_t)0x0007U);
L_B24C8:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    b0_fpu_op(cpu, "fild word ptr cs:[0x14fc]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0xe]");
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x28U), (uint16_t)(cpu->dx));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_B24F5;
    b0_fpu_op(cpu, "fld qword ptr [bp - 0xe]");
    b0_fpu_op(cpu, "fidiv word ptr [bp - 2]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0xe]");
    goto L_B2510;
L_B24F5:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_neg16(cpu, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF9CAU, 0x0020U); /* common_fpu_load_i16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_fpu_op(cpu, "fmul qword ptr [bp - 0xe]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0xe]");
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0001U));
L_B2510:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1842U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xF8BEU, 0x006CU); /* far_f8be_006c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x32U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x30U), (uint16_t)(cpu->dx));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0002U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_B253E;
    { uint16_t _ea = (uint16_t)(0x14FEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_B253E;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B2540;
L_B253E:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B2540:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU), (uint16_t)(cpu->ax));
    b0_fpu_op(cpu, "fild word ptr cs:[0x1502]");
    b0_fpu_op(cpu, "fst qword ptr [bp - 0x1e]");
    b0_fpu_op(cpu, "fst qword ptr [bp - 0x16]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x26]");
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2EU), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0010U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x3EU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x3CU), (uint16_t)(cpu->dx));
L_B2569:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xEU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xEU), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xEU)))));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (!B0_ZF(cpu)) goto L_B2579;
    goto L_B27C7;
L_B2579:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x3EU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x1U)));
    B0_SET_LO(cpu->cx, (uint8_t)0x04U);
    cpu->ax = (uint16_t)(b0_shr16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x000FU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x40U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0FFFU));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x42U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x40U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x16U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x30U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x32U)));
    b0_far_call(cpu, 0xB223U, 0x003EU); /* hc_b223_003e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x32U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x30U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(b0_or16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x42U)));
    b0_mul16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x42U), (uint16_t)(cpu->ax));
L_B25BD:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x42U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B25C6;
    goto L_B27C0;
L_B25C6:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B25CF;
    goto L_B267D;
L_B25CF:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2EU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B264A;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x48U), (uint16_t)((uint16_t)0x7FFFU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU), (uint16_t)((uint16_t)0x8001U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x28U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0x12U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0x14U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x50U), (uint16_t)((uint16_t)0x0000U));
L_B25F0:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x50U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_B262B;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x12U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x48U)));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_B260D;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x50U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x48U), (uint16_t)(cpu->ax));
L_B260D:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x12U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU)));
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_B2622;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x50U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4EU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU), (uint16_t)(cpu->ax));
L_B2622:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x50U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x50U)))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0x12U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)), (uint16_t)0x0002U)));
    goto L_B25F0;
L_B262B:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4EU)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)));
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_B263E;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x46U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4EU)));
    goto L_B2647;
L_B263E:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4EU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x46U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)));
L_B2647:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x44U), (uint16_t)(cpu->ax));
L_B264A:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2EU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->bp));
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    b0_fpu_op(cpu, "fild word ptr [di - 0x46]");
    b0_fpu_op(cpu, "fmul qword ptr [bp - 0xe]");
    b0_fpu_op(cpu, "fadd qword ptr [bp - 0x26]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x1e]");
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2EU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->bp));
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di - 0x46U)));
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x28U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0x12U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0x14U), (uint16_t)(cpu->dx));
L_B267D:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x12U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x34U), (uint16_t)(cpu->ax));
    cpu->bx = (uint16_t)((uint16_t)0x0466U);
    cpu->cx = (uint16_t)((uint16_t)0x0003U);
L_B268B:
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(cpu->bx)));
    if ((--cpu->cx, cpu->cx != 0U && !B0_ZF(cpu))) goto L_B268B;
    if (!B0_ZF(cpu)) goto L_B26B9;
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x6U))); return cpu->ax;
L_B26A4:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x36U), (uint16_t)((uint16_t)0x0002U));
    goto L_B2706;
L_B26AB:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x36U), (uint16_t)((uint16_t)0x0003U));
    goto L_B2706;
L_B26B9:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_misc_op(cpu, "cdq ");
    cpu->bx = (uint16_t)(cpu->ax);
    cpu->cx = (uint16_t)(cpu->dx);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x34U)));
    b0_misc_op(cpu, "cdq ");
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, cpu->bx));
    cpu->dx = (uint16_t)(b0_adc16(cpu, cpu->dx, cpu->cx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x3AU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x38U), (uint16_t)(cpu->dx));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x38U)), (uint16_t)0x0000U);
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_B26DE;
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_B26E5;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x3AU)), (uint16_t)0x7FFFU);
    if (B0_CF(cpu)) goto L_B26E5;
L_B26DE:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x34U), (uint16_t)((uint16_t)0x7FFFU));
    goto L_B26A4;
L_B26E5:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x38U)), (uint16_t)0xFFFFU);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_B26F4;
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_B26FB;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x3AU)), (uint16_t)0x8000U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_B26FB;
L_B26F4:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x34U), (uint16_t)((uint16_t)0x8001U));
    goto L_B26AB;
L_B26FB:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x3AU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x34U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x36U), (uint16_t)((uint16_t)0x0001U));
L_B2706:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x36U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x34U)));
    b0_fpu_op(cpu, "fld qword ptr [bp - 0x1e]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_fpu_op(cpu, "fld qword ptr [bp - 0x16]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x30U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x32U)));
    b0_far_call(cpu, 0xB223U, 0x015FU); /* hc_b223_015f */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x001CU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x32U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x32U)), cpu->ax)));
    b0_fpu_op(cpu, "fld qword ptr [bp - 0x1e]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x16]");
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x32U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x02E4U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_B277D;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x32U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x32U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x32U)))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x0AU));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x32U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    { uint16_t _ea = (uint16_t)(0x1504U); cpu->bx = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_indirect_call(cpu, 0xB2766U); /* lcall es:[bx] */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x32U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x30U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(b0_or16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0001U)));
L_B277D:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_B27AA;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2EU)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_B27A2;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x42U), (uint16_t)(b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x42U)), cpu->ax)));
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU)), cpu->ax)));
    b0_fpu_op(cpu, "fild word ptr cs:[0x14fc]");
    b0_fpu_op(cpu, "fadd qword ptr [bp - 0x26]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x26]");
L_B27A2:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2EU), (uint16_t)(b0_xor16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2EU)), (uint16_t)0x0001U)));
    goto L_B25BD;
L_B27AA:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x42U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x42U)))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0x12U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)), (uint16_t)0x0002U)));
    b0_fpu_op(cpu, "fld qword ptr [bp - 0xe]");
    b0_fpu_op(cpu, "fadd qword ptr [bp - 0x1e]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x1e]");
    goto L_B25BD;
L_B27C0:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x3EU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x3EU)), (uint16_t)0x0002U)));
    goto L_B2569;
L_B27C7:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1849U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x30U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x32U)));
    b0_far_call(cpu, 0xF8BEU, 0x006CU); /* far_f8be_006c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b223_05b3 @ B223:05B3 (phys 0xB27E3, 327B, 120 insns)
 * @address B223:05B3 (phys 0xB27E3, 327 bytes, 120 insns)
 * @ghidra int FUN_b000_27e3(undefined2 param_1,undefined1 *param_2,undefined2 param_3,undefined4 param_4,int *param_5);
 * @calls common_fpu_push_double(F9CA:0011), far_f8be_006c(F8BE:006C), hc_b223_003e(B223:003E), hc_b223_015f(B223:015F)
 */
uint16_t hc_b223_05b3(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0018U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_and16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x7U)), (uint16_t)0x00C0U);
    if (!B0_ZF(cpu)) goto L_B27FA;
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    goto L_B27FD;
L_B27FA:
    cpu->ax = (uint16_t)((uint16_t)0x0007U);
L_B27FD:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x11U)));
    B0_SET_LO(cpu->cx, (uint8_t)0x04U);
    cpu->ax = (uint16_t)(b0_shr16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x000FU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x184EU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x16U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xB223U, 0x003EU); /* hc_b223_003e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x006CU); /* far_f8be_006c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->dx));
L_B2842:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (!B0_ZF(cpu)) goto L_B284F;
    goto L_B290E;
L_B284F:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x12U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->ax));
    b0_fpu_op(cpu, "fild word ptr [bp - 0xe]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x18]");
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)), (uint16_t)0x7FFFU);
    if (B0_ZF(cpu)) goto L_B2894;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)), (uint16_t)0x8000U);
    if (B0_ZF(cpu)) goto L_B2894;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)), (uint16_t)0x8001U);
    if (B0_ZF(cpu)) goto L_B2894;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x7FFFU);
    if (B0_ZF(cpu)) goto L_B2894;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x8000U);
    if (B0_ZF(cpu)) goto L_B2894;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x8001U);
    if (B0_ZF(cpu)) goto L_B2894;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B2896;
L_B2894:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B2896:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    b0_fpu_op(cpu, "fld qword ptr [bp - 0x18]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_fpu_op(cpu, "fldz ");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    b0_far_call(cpu, 0xB223U, 0x015FU); /* hc_b223_015f */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x001CU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), cpu->ax)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x02E4U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_B2907;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x0AU));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    { uint16_t _ea = (uint16_t)(0x1504U); cpu->bx = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_indirect_call(cpu, 0xB28F0U); /* lcall es:[bx] */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_or16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0001U)));
L_B2907:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0x12U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)), (uint16_t)0x0004U)));
    goto L_B2842;
L_B290E:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1855U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    b0_far_call(cpu, 0xF8BEU, 0x006CU); /* far_f8be_006c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b223_06fa @ B223:06FA (phys 0xB292A, 721B, 258 insns)
 * @address B223:06FA (phys 0xB292A, 721 bytes, 258 insns)
 * @ghidra int FUN_b000_292a(undefined2 param_1,undefined1 *param_2,int param_3,uint *param_4);
 * @calls common_memcpy_ds(F9A4:0000), far_f8be_006c(F8BE:006C), hc_b223_003e(B223:003E)
 */
uint16_t hc_b223_06fa(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0014U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    if (!B0_ZF(cpu)) goto L_B295D;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    { uint16_t _ea = (uint16_t)(0x150CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1508U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x150CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1508U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    goto L_B2BF5;
L_B295D:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x1U)));
    B0_SET_LO(cpu->cx, (uint8_t)0x04U);
    cpu->ax = (uint16_t)(b0_shr16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x000FU));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0004U);
    if (!B0_ZF(cpu)) goto L_B29C6;
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x150AU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1508U)));
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x185AU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x1510U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xB223U, 0x003EU); /* hc_b223_003e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x006CU); /* far_f8be_006c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->dx));
    goto L_B2BF2;
L_B29C6:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x1510U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xB223U, 0x003EU); /* hc_b223_003e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x1514U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0xFFU);
    if (!B0_ZF(cpu)) goto L_B2A2F;
    { uint16_t _ea = (uint16_t)(0x150CU); cpu->bx = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x1508U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->bx)));
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_B2A15;
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->bx)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
L_B2A10:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    goto L_B2BF5;
L_B2A15:
    { uint16_t _ea = (uint16_t)(0x1508U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)((uint16_t)0x02FCU);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0xFFFFU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0000U));
    goto L_B2A70;
L_B2A2F:
    { uint16_t _ea = (uint16_t)(0x1508U); cpu->bx = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x150CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->bx + 0x2U)));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_B2A4E;
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->bx + 0x2U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->ax));
    goto L_B2A10;
L_B2A4E:
    { uint16_t _ea = (uint16_t)(0x150CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)((uint16_t)0x02FCU);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1508U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0001U));
L_B2A70:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x1U)));
    B0_SET_LO(cpu->cx, (uint8_t)0x04U);
    cpu->ax = (uint16_t)(b0_shr16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x000FU));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0005U);
    if (B0_ZF(cpu)) goto L_B2A85;
    goto L_B2B32;
L_B2A85:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0FFFU));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0xFFFEU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->dx));
L_B2A9E:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)))));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_B2AAB;
    goto L_B2BEF;
L_B2AAB:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, (uint16_t)0x0100U));
    cpu->si = (uint16_t)(cpu->ax);
L_B2AB7:
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_B2B2C;
    (void)b0_and16(cpu, cpu->si, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_B2AD2;
L_B2AC2:
    cpu->si = (uint16_t)(b0_sar16(cpu, cpu->si, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), cpu->ax)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), cpu->ax)));
    goto L_B2AB7;
L_B2AD2:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x185EU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    b0_far_call(cpu, 0xF8BEU, 0x006CU); /* far_f8be_006c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x02E4U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_B2AC2;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x12U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x0AU));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    { uint16_t _ea = (uint16_t)(0x1504U); cpu->bx = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_indirect_call(cpu, 0xB2B18U); /* lcall es:[bx] */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->dx));
    goto L_B2AC2;
L_B2B2C:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)))));
    goto L_B2A9E;
L_B2B32:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0FFFU));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0xFFFEU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->dx));
L_B2B4E:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0001U);
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_B2B57;
    goto L_B2BEF;
L_B2B57:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    b0_imul16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), cpu->ax)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    b0_imul16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), cpu->ax)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x1U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    cpu->si = (uint16_t)(cpu->ax);
L_B2B77:
    cpu->ax = (uint16_t)(cpu->si);
    cpu->si = (uint16_t)(b0_dec16(cpu, cpu->si));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_B2BE4;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x186CU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    b0_far_call(cpu, 0xF8BEU, 0x006CU); /* far_f8be_006c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x02E4U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_B2BD6;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x12U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x0AU));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    { uint16_t _ea = (uint16_t)(0x1504U); cpu->bx = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_indirect_call(cpu, 0xB2BC4U); /* lcall es:[bx] */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->dx));
L_B2BD6:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), cpu->ax)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), cpu->ax)));
    goto L_B2B77;
L_B2BE4:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0002U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)), (uint16_t)0x0002U)));
    goto L_B2B4E;
L_B2BEF:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
L_B2BF2:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
L_B2BF5:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b223_09cb @ B223:09CB (phys 0xB2BFB, 178B, 72 insns)
 * @address B223:09CB (phys 0xB2BFB, 178 bytes, 72 insns)
 * @ghidra int FUN_b000_2bfb(undefined2 param_1,int param_2,undefined2 param_3,undefined4 param_4);
 * @calls common_memcpy_ds(F9A4:0000), far_f8be_006c(F8BE:006C), hc_b223_003e(B223:003E)
 */
uint16_t hc_b223_09cb(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0010U));
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0002U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_and8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xCU)), (uint8_t)0x01U);
    if (B0_ZF(cpu)) goto L_B2C3F;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
L_B2C3F:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_and8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xCU)), (uint8_t)0x02U);
    if (B0_ZF(cpu)) goto L_B2C5A;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
L_B2C5A:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->ax = (uint16_t)((uint16_t)0x02FCU);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x02FCU);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x187AU);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xDU)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_push(cpu, cpu->ax);
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xB223U, 0x003EU); /* hc_b223_003e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x006CU); /* far_f8be_006c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b223_0a7d @ B223:0A7D (phys 0xB2CAD, 50B, 15 insns)
 * @address B223:0A7D (phys 0xB2CAD, 50 bytes, 15 insns)
 * @ghidra uint FUN_b000_2cad(undefined2 param_1,undefined1 *param_2,undefined1 *param_3,undefined4 param_4,uint *param_5,undefined1 *param_6);
 */
uint16_t hc_b223_0a7d(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_B2CD8;
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xA93U))); return cpu->ax;
L_B2CD8:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b223_0aaf @ B223:0AAF (phys 0xB2CDF, 624B, 234 insns)
 * @address B223:0AAF (phys 0xB2CDF, 624 bytes, 234 insns)
 * @ghidra int FUN_b000_2cdf(undefined2 param_1,int param_2,undefined2 param_3,undefined4 param_4);
 * @calls far_f8be_006c(F8BE:006C), hc_b223_003e(B223:003E), hc_b223_0a7d(B223:0A7D)
 */
uint16_t hc_b223_0aaf(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_push(cpu, cpu->ax);
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xDU)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xB223U, 0x0A7DU); /* hc_b223_0a7d */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xB223U, 0x003EU); /* hc_b223_003e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_B2D36;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x19D5U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->dx);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xF8BEU, 0x006CU); /* far_f8be_006c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    goto L_B2F40;
L_B2D36:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1905U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xF8BEU, 0x006CU); /* far_f8be_006c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_B2D51:
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x0009U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_B2D72;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x191CU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xF8BEU, 0x006CU); /* far_f8be_006c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    goto L_B2D51;
L_B2D72:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1929U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xF8BEU, 0x006CU); /* far_f8be_006c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_B2D8D:
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x0009U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_B2DAE;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1934U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xF8BEU, 0x006CU); /* far_f8be_006c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    goto L_B2D8D;
L_B2DAE:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1940U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xF8BEU, 0x006CU); /* far_f8be_006c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x194AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->dx);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xF8BEU, 0x006CU); /* far_f8be_006c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_B2DE0:
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x0009U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_B2E01;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1957U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xF8BEU, 0x006CU); /* far_f8be_006c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    goto L_B2DE0;
L_B2E01:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1963U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xF8BEU, 0x006CU); /* far_f8be_006c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_B2E1C:
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x0009U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_B2E3D;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x196DU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xF8BEU, 0x006CU); /* far_f8be_006c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    goto L_B2E1C;
L_B2E3D:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x197AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xF8BEU, 0x006CU); /* far_f8be_006c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    { uint16_t _ea = (uint16_t)(0x1504U); cpu->bx = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_indirect_call(cpu, 0xB2E6CU); /* lcall es:[bx] */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_B2E80:
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x0009U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_B2EAB;
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x160CU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x160AU)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1995U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xF8BEU, 0x006CU); /* far_f8be_006c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    goto L_B2E80;
L_B2EAB:
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x160CU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x160AU)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x19A7U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xF8BEU, 0x006CU); /* far_f8be_006c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    { uint16_t _ea = (uint16_t)(0x1504U); cpu->bx = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_indirect_call(cpu, 0xB2EE4U); /* lcall es:[bx] */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_B2EF8:
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x0009U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_B2F23;
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1610U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x160EU)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x19BCU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xF8BEU, 0x006CU); /* far_f8be_006c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    goto L_B2EF8;
L_B2F23:
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1610U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x160EU)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x19CEU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xF8BEU, 0x006CU); /* far_f8be_006c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
L_B2F40:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b223_0e43 @ B223:0E43 (phys 0xB3073, 393B, 154 insns)
 * @address B223:0E43 (phys 0xB3073, 393 bytes, 154 insns)
 * @ghidra int FUN_b000_3073(undefined2 param_1,int param_2,undefined2 param_3,undefined4 param_4);
 * @calls common_memcpy_ds(F9A4:0000), far_f8be_006c(F8BE:006C), hc_b223_003e(B223:003E), hpgl_emit_label_string(B223:0D1F)
 */
uint16_t hc_b223_0e43(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0014U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x000EU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xCU)), (uint8_t)0xFFU);
    if (!B0_ZF(cpu)) goto L_B3098;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B309A;
L_B3098:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B309A:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0002U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0028U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_B30D4;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0080U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_B30D4;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x01A0U);
    if (B0_ZF(cpu)) goto L_B30D4;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0016U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0016U)));
L_B30D4:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_B30DD;
    goto L_B3168;
L_B30DD:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU))));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0009U));
    b0_misc_op(cpu, "cdq ");
    b0_idiv16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1518U)));
    cpu->si = (uint16_t)(cpu->ax);
L_B30EE:
    cpu->si = (uint16_t)(b0_or16(cpu, cpu->si, cpu->si));
    if (B0_ZF(cpu)) goto L_B3104;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x12U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x20U);
    if (!B0_ZF(cpu)) goto L_B3104;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x000AU)));
    cpu->si = (uint16_t)(b0_dec16(cpu, cpu->si));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)))));
    goto L_B30EE;
L_B3104:
    cpu->si = (uint16_t)(b0_or16(cpu, cpu->si, cpu->si));
    if (!B0_ZF(cpu)) goto L_B310D;
    cpu->ax = (uint16_t)(cpu->si);
    goto L_B31F6;
L_B310D:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x02FAU);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1BBFU);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x14F4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xB223U, 0x003EU); /* hc_b223_003e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x006CU); /* far_f8be_006c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->si);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xB223U, 0x0D1FU); /* hpgl_emit_label_string */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->dx));
    goto L_B31F0;
L_B3168:
    { uint16_t _ea = (uint16_t)(0x14F4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xB223U, 0x003EU); /* hc_b223_003e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    b0_misc_op(cpu, "cdq ");
    b0_idiv16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x14F8U)));
    cpu->si = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x0010U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
L_B31A4:
    cpu->ax = (uint16_t)(cpu->si);
    cpu->si = (uint16_t)(b0_dec16(cpu, cpu->si));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_B31F0;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x02FAU);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1BCAU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x006CU); /* far_f8be_006c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    b0_far_call(cpu, 0xB223U, 0x0D1FU); /* hpgl_emit_label_string */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0010U)));
    goto L_B31A4;
L_B31F0:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
L_B31F6:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b223_0fcc @ B223:0FCC (phys 0xB31FC, 299B, 114 insns)
 * @address B223:0FCC (phys 0xB31FC, 299 bytes, 114 insns)
 * @ghidra int FUN_b000_31fc(undefined2 param_1,int param_2,undefined2 param_3,undefined4 param_4);
 * @calls common_memcpy_ds(F9A4:0000), far_f8be_006c(F8BE:006C), hc_b223_003e(B223:003E), hpgl_emit_label_string(B223:0D1F)
 */
uint16_t hc_b223_0fcc(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0012U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xDU)), (uint8_t)0x01U);
    if (!B0_ZF(cpu)) goto L_B321E;
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, (uint16_t)0x000CU));
    goto L_B3231;
L_B321E:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    cpu->si = (uint16_t)(cpu->ax);
    cpu->si = (uint16_t)(b0_shl16(cpu, cpu->si, (uint8_t)((uint8_t)0x01U)));
    cpu->si = (uint16_t)(b0_shl16(cpu, cpu->si, (uint8_t)((uint8_t)0x01U)));
    { uint16_t _ea = (uint16_t)(cpu->si + 0x1612U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
L_B3231:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->di));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->ds));
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x00U);
    if (!B0_ZF(cpu)) goto L_B3241;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    goto L_B3321;
L_B3241:
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0002U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0x14F4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xB223U, 0x003EU); /* hc_b223_003e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->dx));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0016U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_B3299;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0080U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_B3299;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x02A0U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_B3299;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0016U)));
L_B3299:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xDU)), (uint8_t)0x01U);
    if (!B0_ZF(cpu)) goto L_B32E1;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x02FCU);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1DBFU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    b0_far_call(cpu, 0xF8BEU, 0x006CU); /* far_f8be_006c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xB223U, 0x0D1FU); /* hpgl_emit_label_string */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->dx));
    goto L_B331B;
L_B32E1:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x02FCU);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1DCAU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    b0_far_call(cpu, 0xF8BEU, 0x006CU); /* far_f8be_006c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x12U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x53U);
    if (!B0_ZF(cpu)) goto L_B331B;
    { uint16_t _ea = (uint16_t)(0x14F0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_B331B:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
L_B3321:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b223_10f7 @ B223:10F7 (phys 0xB3327, 484B, 43 insns)
 * @address B223:10F7 (phys 0xB3327, 484 bytes, 43 insns)
 * @ghidra byte * FUN_b000_3327(undefined2 param_1,byte *param_2,int param_3,byte *param_4);
 * @calls hc_b223_0000(B223:0000)
 */
uint16_t hc_b223_10f7(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x1U)));
    B0_SET_LO(cpu->cx, (uint8_t)0x04U);
    cpu->ax = (uint16_t)(b0_shr16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x000FU));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x0003U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0006U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_B3349;
    goto L_B34CF;
L_B3349:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x1122U))); return cpu->ax;
L_B34CF:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_far_call(cpu, 0xB223U, 0x0000U); /* hc_b223_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->si = (uint16_t)(b0_or16(cpu, cpu->si, cpu->si));
    if (B0_ZF(cpu)) goto L_B3505;
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x0AU));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    { uint16_t _ea = (uint16_t)(0x1504U); cpu->bx = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_indirect_call(cpu, 0xB34FFU); /* lcall es:[bx] */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_B3505:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief hc_b223_12db @ B223:12DB (phys 0xB350B, 457B, 165 insns)
 * @address B223:12DB (phys 0xB350B, 457 bytes, 165 insns)
 * @ghidra void FUN_b000_350b(undefined2 param_1,uint param_2);
 * @calls common_ipc_send_msg(F2EB:029D), common_memcpy_words(F7DE:0053), common_trampoline_b1_aae8_0009(EEB5:0000), common_vrtx_qwait(EFEB:07A1), far_eeb5_008b(EEB5:008B), far_eeb5_00be(EEB5:00BE), far_eeb5_00ef(EEB5:00EF), far_f117_0367(F117:0367), far_f117_05cb(F117:05CB), far_f1d1_0046(F1D1:0046), ... (+2 more)
 */
uint16_t hc_b223_12db(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0052U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x000FU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0006U);
    if (!B0_ZF(cpu)) goto L_B354D;
    { uint16_t _ea = (uint16_t)(0x151AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x151EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xF2EBU, 0x029DU); /* common_ipc_send_msg */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_B354D:
    b0_far_call(cpu, 0xEEB5U, 0x008BU); /* far_eeb5_008b */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_far_call(cpu, 0xF1D1U, 0x0046U); /* far_f1d1_0046 */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x48U), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x48U)), (uint16_t)0xF000U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x48U), (uint16_t)(b0_or16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x48U)), (uint16_t)0x0034U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x47U), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x47U)), (uint16_t)0xFF0FU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x47U), (uint16_t)(b0_or16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x47U)), (uint16_t)0x0080U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)((uint16_t)0x0001U));
L_B357D:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xCU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x12U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x00EFU); /* far_eeb5_00ef */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (!B0_ZF(cpu)) goto L_B359F;
    goto L_B3676;
L_B359F:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)), (uint16_t)0x0003U);
    if (B0_ZF(cpu)) goto L_B357D;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4EU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4CU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    cpu->ax = (uint16_t)((uint16_t)0x002BU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)((uint16_t)0x0017U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x42U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF7DEU, 0x0053U); /* common_memcpy_words */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)((uint16_t)0xFFFFU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4EU)));
    b0_far_call(cpu, 0xF117U, 0x0367U); /* far_f117_0367 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x44U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_B361F;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B3621;
L_B361F:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B3621:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x46U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_B365D;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x52U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4EU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x50U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x44U)));
    b0_far_call(cpu, 0xF117U, 0x05CBU); /* far_f117_05cb */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF7DEU, 0x0053U); /* common_memcpy_words */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    goto L_B3662;
L_B365D:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)((uint16_t)0x0000U));
L_B3662:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x48U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xB0FEU, 0x024CU); /* hc_b0fe_024c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    goto L_B357D;
L_B3676:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_B3689;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_far_call(cpu, 0xEEB5U, 0x00BEU); /* far_eeb5_00be */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_B36B4;
L_B3689:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x51U), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x51U)), (uint16_t)0xFF0FU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x51U), (uint16_t)(b0_or16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x51U)), (uint16_t)0x0090U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x52U), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U)), (uint16_t)0xF000U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x52U), (uint16_t)(b0_or16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U)), (uint16_t)0x0004U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x50U), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x52U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xB0FEU, 0x024CU); /* hc_b0fe_024c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
L_B36B4:
    b0_far_call(cpu, 0xF1D1U, 0x006CU); /* far_f1d1_006c */
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0006U);
    if (!B0_ZF(cpu)) goto L_B36CE;
    { uint16_t _ea = (uint16_t)(0x151AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xEFEBU, 0x07A1U); /* common_vrtx_qwait */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_B36CE:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}
