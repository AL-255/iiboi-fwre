/**
 * @file menus_meas_expr.c
 * @brief Tektronix 11801 Executive Processor (EXP Bank 0) — Main Menu Softkeys, Measurement Selection & Waveform Expression Builder.
 *
 * Complete C99 reconstruction of Touchscreen Main Menu Softkeys, Vertical/
 * Trigger/Measurement UI, and Waveform Expression Builder in ROM
 * 0xB4010..0xBFFFF (U210/U220). Complements menus_storage_cal.c.
 *
 * Functions reconstructed in this module: 257
 */

#include "bank0_internal.h"

/**
 * @brief meas_ui_b401_0000 @ B401:0000 (phys 0xB4010, 411B, 21 insns)
 * @address B401:0000 (phys 0xB4010, 411 bytes, 21 insns)
 * @ghidra byte * FUN_b000_4010(void);
 */
uint16_t meas_ui_b401_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x83CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(b0_dec16(cpu, cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0014U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_B402C;
    goto L_B41A5;
L_B402C:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x25U))); return cpu->ax;
L_B41A5:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b401_019b @ B401:019B (phys 0xB41AB, 1050B, 71 insns)
 * @address B401:019B (phys 0xB41AB, 1050 bytes, 71 insns)
 * @calls far_f7de_00cb(F7DE:00CB)
 */
uint16_t meas_ui_b401_019b(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0018U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0x83CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_and16(cpu, cpu->di, (uint16_t)0x000FU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->di));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cpu->cx = (uint16_t)(cpu->di);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(b0_dec16(cpu, cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0014U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_B41E7;
    goto L_B4546;
L_B41E7:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x1E0U))); return cpu->ax;
L_B4546:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0000U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_B45BC;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B4589;
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0FFFU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0852U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF7DEU, 0x00CBU); /* far_f7de_00cb */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_B4578;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B457A;
L_B4578:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B457A:
    B0_SET_LO(cpu->cx, (uint8_t)0x04U);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0010U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1U)), (uint16_t)0xFFEFU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint16_t)(b0_or16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1U)), cpu->ax)));
L_B4589:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x848U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x844U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x846U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x7FFFU));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x8000U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_or16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), cpu->ax)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x7FFFU));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x7FFFU));
    { uint16_t _ea = (uint16_t)(0x83CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x8000U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_or16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), cpu->ax)));
L_B45BC:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b401_05b5 @ B401:05B5 (phys 0xB45C5, 237B, 78 insns)
 * @address B401:05B5 (phys 0xB45C5, 237 bytes, 78 insns)
 * @ghidra void FUN_b000_45c5(undefined2 param_1,uint param_2,int param_3);
 * @calls common_memcpy_words(F7DE:0053), meas_ui_b401_05b5(B401:05B5)
 */
uint16_t meas_ui_b401_05b5(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x83CU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x83EU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0xFFFFU);
    if (!B0_ZF(cpu)) goto L_B461A;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)((uint16_t)0x0000U));
L_B45E8:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0007U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_B4601;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xB401U, 0x05B5U); /* meas_ui_b401_05b5 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)))));
    goto L_B45E8;
L_B4601:
    { uint16_t _ea = (uint16_t)(0x84AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0009U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x1U)), (uint16_t)0xFF7FU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)(b0_or16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x1U)), (uint16_t)0x0000U)));
    goto L_B46AC;
L_B461A:
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x848U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0864U));
    cpu->dx = (uint16_t)(cpu->cs);
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x848U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x844U))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x846U)));
    cpu->bx = (uint16_t)(cpu->ax);
    cpu->cx = (uint16_t)(cpu->dx);
    b0_push(cpu, cpu->cx);
    cpu->ax = (uint16_t)(cpu->bx);
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0002U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF7DEU, 0x0053U); /* common_memcpy_words */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_B46AC;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x848U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x844U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x846U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x848U)));
    cpu->si = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->si + 0x862U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x000FU));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    if (!B0_ZF(cpu)) goto L_B46AC;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x848U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x844U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x846U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x7FFFU));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x8000U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_or16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), cpu->ax)));
L_B46AC:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b401_06a2 @ B401:06A2 (phys 0xB46B2, 212B, 78 insns)
 * @address B401:06A2 (phys 0xB46B2, 212 bytes, 78 insns)
 * @ghidra int FUN_b000_46b2(undefined2 param_1,undefined2 *param_2,undefined2 param_3,int *param_4);
 * @calls common_memcpy_words(F7DE:0053), far_f7de_0113(F7DE:0113)
 */
uint16_t meas_ui_b401_06a2(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x844U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x846U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0002U)));
    { uint16_t _ea = (uint16_t)(0x83CU); cpu->bx = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->bx)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_B46F4:
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x0007U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_B476F;
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0002U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(cpu->si);
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x848U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0864U));
    cpu->dx = (uint16_t)(cpu->cs);
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF7DEU, 0x0113U); /* far_f7de_0113 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_B4756;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->bx = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0002U)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, (uint16_t)0x8000U));
    b0_wr16(cpu->es, (uint16_t)(cpu->bx), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0002U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_far_call(cpu, 0xF7DEU, 0x0053U); /* common_memcpy_words */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0010U)));
    goto L_B4768;
L_B4756:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->bx = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0002U)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x7FFFU));
    b0_wr16(cpu->es, (uint16_t)(cpu->bx), (uint16_t)(cpu->ax));
L_B4768:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0016U)));
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    goto L_B46F4;
L_B476F:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0002U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0xFFFFU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b401_0776 @ B401:0776 (phys 0xB4786, 198B, 70 insns)
 * @address B401:0776 (phys 0xB4786, 198 bytes, 70 insns)
 * @ghidra void FUN_b000_4786(undefined2 param_1,int *param_2);
 * @calls common_memcpy_words(F7DE:0053), meas_ui_b401_05b5(B401:05B5)
 */
uint16_t meas_ui_b401_0776(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, cpu->di));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0xFFFFU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xB401U, 0x05B5U); /* meas_ui_b401_05b5 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0002U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x7FFFU));
    { uint16_t _ea = (uint16_t)(0x83CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
L_B47BF:
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
L_B47C1:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0002U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_B4846;
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x000FU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_B482C;
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x848U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x844U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x846U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x7FFFU));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x848U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x844U))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x846U)));
    cpu->bx = (uint16_t)(cpu->ax);
    cpu->cx = (uint16_t)(cpu->dx);
    b0_push(cpu, cpu->cx);
    cpu->ax = (uint16_t)(cpu->bx);
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0002U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF7DEU, 0x0053U); /* common_memcpy_words */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0010U)));
    goto L_B47C1;
L_B482C:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x848U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x844U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x846U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    goto L_B47BF;
L_B4846:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_0000 @ B492:0000 (phys 0xB4920, 170B, 17 insns)
 * @address B492:0000 (phys 0xB4920, 170 bytes, 17 insns)
 * @ghidra byte * FUN_b000_4920(void);
 */
uint16_t meas_ui_b492_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0007U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_B4931;
    goto L_B49C4;
L_B4931:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x1AU))); return cpu->ax;
L_B49C4:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_00aa @ B492:00AA (phys 0xB49CA, 298B, 17 insns)
 * @address B492:00AA (phys 0xB49CA, 298 bytes, 17 insns)
 * @ghidra byte * FUN_b000_49ca(void);
 */
uint16_t meas_ui_b492_00aa(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0026U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x000AU);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_B49DD;
    goto L_B4AEE;
L_B49DD:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xC6U))); return cpu->ax;
L_B4AEE:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_01d4 @ B492:01D4 (phys 0xB4AF4, 47B, 22 insns)
 * @address B492:01D4 (phys 0xB4AF4, 47 bytes, 22 insns)
 * @ghidra int FUN_b000_4af4(undefined2 param_1,int param_2);
 */
uint16_t meas_ui_b492_01d4(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_B4B09;
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if (B0_ZF(cpu)) goto L_B4B18;
L_B4B05:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    goto L_B4B1F;
L_B4B09:
    { uint16_t _ea = (uint16_t)(0x204U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B4B05;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B4B1F;
L_B4B18:
    { uint16_t _ea = (uint16_t)(0x204U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
L_B4B1F:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_0510 @ B492:0510 (phys 0xB4E30, 28B, 15 insns)
 * @address B492:0510 (phys 0xB4E30, 28 bytes, 15 insns)
 * @ghidra bool FUN_b000_4e30(void);
 */
uint16_t meas_ui_b492_0510(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x48CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_B4E46;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B4E48;
L_B4E46:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B4E48:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_052c @ B492:052C (phys 0xB4E4C, 28B, 15 insns)
 * @address B492:052C (phys 0xB4E4C, 28 bytes, 15 insns)
 * @ghidra bool FUN_b000_4e4c(void);
 */
uint16_t meas_ui_b492_052c(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x490U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if (B0_ZF(cpu)) goto L_B4E62;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B4E64;
L_B4E62:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B4E64:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_0548 @ B492:0548 (phys 0xB4E68, 40B, 19 insns)
 * @address B492:0548 (phys 0xB4E68, 40 bytes, 19 insns)
 * @ghidra undefined2 FUN_b000_4e68(undefined2 param_1,int param_2);
 */
uint16_t meas_ui_b492_0548(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x48CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_B4E7E;
L_B4E79:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B4E8C;
L_B4E7E:
    { uint16_t _ea = (uint16_t)(0x494U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    if (B0_ZF(cpu)) goto L_B4E79;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B4E8C:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_0570 @ B492:0570 (phys 0xB4E90, 182B, 72 insns)
 * @address B492:0570 (phys 0xB4E90, 182 bytes, 72 insns)
 * @ghidra undefined2 FUN_b000_4e90(undefined2 param_1,int param_2);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0222(CDCC:0222)
 */
uint16_t meas_ui_b492_0570(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0222U); /* touch_ui_cdcc_0222 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_B4EAF;
    goto L_B4F3E;
L_B4EAF:
    { uint16_t _ea = (uint16_t)(0x498U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_B4EBB;
    goto L_B4F3E;
L_B4EBB:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x49CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B4F3E;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x49CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_B4F3E;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x49CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0002U);
    if (B0_ZF(cpu)) goto L_B4F3E;
    { uint16_t _ea = (uint16_t)(0x48CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_B4F32;
L_B4F2D:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B4F40;
L_B4F32:
    { uint16_t _ea = (uint16_t)(0x494U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    if (B0_ZF(cpu)) goto L_B4F2D;
L_B4F3E:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B4F40:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_0626 @ B492:0626 (phys 0xB4F46, 26B, 14 insns)
 * @address B492:0626 (phys 0xB4F46, 26 bytes, 14 insns)
 * @ghidra bool FUN_b000_4f46(void);
 */
uint16_t meas_ui_b492_0626(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x49CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_B4F5A;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B4F5C;
L_B4F5A:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B4F5C:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_0640 @ B492:0640 (phys 0xB4F60, 32B, 17 insns)
 * @address B492:0640 (phys 0xB4F60, 32 bytes, 17 insns)
 * @ghidra bool FUN_b000_4f60(void);
 * @calls touch_ui_cdcc_0222(CDCC:0222)
 */
uint16_t meas_ui_b492_0640(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0222U); /* touch_ui_cdcc_0222 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_B4F7A;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B4F7C;
L_B4F7A:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B4F7C:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_0660 @ B492:0660 (phys 0xB4F80, 28B, 15 insns)
 * @address B492:0660 (phys 0xB4F80, 28 bytes, 15 insns)
 * @ghidra bool FUN_b000_4f80(void);
 */
uint16_t meas_ui_b492_0660(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x490U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if (!B0_ZF(cpu)) goto L_B4F96;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B4F98;
L_B4F96:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B4F98:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_067c @ B492:067C (phys 0xB4F9C, 90B, 42 insns)
 * @address B492:067C (phys 0xB4F9C, 90 bytes, 42 insns)
 * @ghidra undefined2 FUN_b000_4f9c(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_b492_067c(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0002U);
    if (!B0_ZF(cpu)) goto L_B4FDD;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0003U);
    if (B0_ZF(cpu)) goto L_B4FE9;
L_B4FDD:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0002U);
    if (!B0_ZF(cpu)) goto L_B4FEE;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x003AU);
    if (!B0_ZF(cpu)) goto L_B4FEE;
L_B4FE9:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B4FF0;
L_B4FEE:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B4FF0:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_06d6 @ B492:06D6 (phys 0xB4FF6, 78B, 38 insns)
 * @address B492:06D6 (phys 0xB4FF6, 78 bytes, 38 insns)
 * @ghidra undefined2 FUN_b000_4ff6(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_b492_06d6(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0005U);
    if (!B0_ZF(cpu)) goto L_B503C;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0006U);
    if (!B0_ZF(cpu)) goto L_B503C;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B503E;
L_B503C:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B503E:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_0724 @ B492:0724 (phys 0xB5044, 51B, 21 insns)
 * @address B492:0724 (phys 0xB5044, 51 bytes, 21 insns)
 * @ghidra undefined2 FUN_b000_5044(void);
 */
uint16_t meas_ui_b492_0724(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x4A0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_B5071;
    { uint16_t _ea = (uint16_t)(0x4A4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x28U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2AU)));
    (void)b0_sub16(cpu, cpu->dx, b0_rd16(cpu->cs, (uint16_t)(0x4AAU)));
    if (!B0_ZF(cpu)) goto L_B5071;
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x4A8U)));
    if (!B0_ZF(cpu)) goto L_B5071;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B5073;
L_B5071:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B5073:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_0757 @ B492:0757 (phys 0xB5077, 78B, 38 insns)
 * @address B492:0757 (phys 0xB5077, 78 bytes, 38 insns)
 * @ghidra undefined2 FUN_b000_5077(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_b492_0757(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B50BD;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_B50BD;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B50BF;
L_B50BD:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B50BF:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_07a5 @ B492:07A5 (phys 0xB50C5, 46B, 25 insns)
 * @address B492:07A5 (phys 0xB50C5, 46 bytes, 25 insns)
 * @ghidra bool FUN_b000_50c5(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_b492_07a5(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0004U);
    if (!B0_ZF(cpu)) goto L_B50EB;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B50ED;
L_B50EB:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B50ED:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_07d3 @ B492:07D3 (phys 0xB50F3, 14B, 9 insns)
 * @address B492:07D3 (phys 0xB50F3, 14 bytes, 9 insns)
 * @ghidra void FUN_b000_50f3(void);
 * @calls far_e519_0000(E519:0000)
 */
uint16_t meas_ui_b492_07d3(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_far_call(cpu, 0xE519U, 0x0000U); /* far_e519_0000 */
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_07e1 @ B492:07E1 (phys 0xB5101, 37B, 17 insns)
 * @address B492:07E1 (phys 0xB5101, 37 bytes, 17 insns)
 * @ghidra void FUN_b000_5101(void);
 * @calls touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t meas_ui_b492_07e1(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0034U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)((uint16_t)0x0002U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_0806 @ B492:0806 (phys 0xB5126, 83B, 31 insns)
 * @address B492:0806 (phys 0xB5126, 83 bytes, 31 insns)
 * @ghidra void FUN_b000_5126(void);
 * @calls meas_ui_b492_0000(B492:0000), touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t meas_ui_b492_0806(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0026U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x24U), (uint16_t)((uint16_t)0x0000U));
L_B5133:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U)), (uint16_t)0x0005U);
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_B515C;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U)));
    b0_far_call(cpu, 0xB492U, 0x0000U); /* meas_ui_b492_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x26U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_B5157;
    { uint16_t _ea = (uint16_t)(0x4ACU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
L_B5157:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x24U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U)))));
    goto L_B5133;
L_B515C:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0059U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_0859 @ B492:0859 (phys 0xB5179, 180B, 66 insns)
 * @address B492:0859 (phys 0xB5179, 180 bytes, 66 insns)
 * @ghidra void FUN_b000_5179(void);
 * @calls common_sprintf_b(F8BE:0025), common_str_len(F98B:00E6), common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0137(CDCC:0137), touch_ui_cdcc_0f47(CDCC:0F47)
 */
uint16_t meas_ui_b492_0859(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0102U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x72U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x49CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_far_call(cpu, 0xCDCCU, 0x0F47U); /* touch_ui_cdcc_0f47 */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_B5227;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x72U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x095CU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE0U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xFEU), (uint16_t)((uint16_t)0x000BU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xF6U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xFCU), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE0U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xE6U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xE4U), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE0U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x00E6U); /* common_str_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xE2U), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x102U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xFEU), (uint16_t)((uint16_t)0x0034U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xFCU), (uint16_t)((uint16_t)0x0002U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x102U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_B5227:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_090d @ B492:090D (phys 0xB522D, 41B, 18 insns)
 * @address B492:090D (phys 0xB522D, 41 bytes, 18 insns)
 * @ghidra void FUN_b000_522d(undefined2 param_1,undefined2 param_2);
 * @calls touch_ui_cdcc_00d3(CDCC:00D3)
 */
uint16_t meas_ui_b492_090d(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x00D3U); /* touch_ui_cdcc_00d3 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x4A0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0x4B0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_0936 @ B492:0936 (phys 0xB5256, 37B, 17 insns)
 * @address B492:0936 (phys 0xB5256, 37 bytes, 17 insns)
 * @ghidra void FUN_b000_5256(void);
 * @calls touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t meas_ui_b492_0936(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0034U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)((uint16_t)0x0000U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_095b @ B492:095B (phys 0xB527B, 37B, 17 insns)
 * @address B492:095B (phys 0xB527B, 37 bytes, 17 insns)
 * @ghidra void FUN_b000_527b(void);
 * @calls touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t meas_ui_b492_095b(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0034U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)((uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_0980 @ B492:0980 (phys 0xB52A0, 28B, 15 insns)
 * @address B492:0980 (phys 0xB52A0, 28 bytes, 15 insns)
 * @ghidra bool FUN_b000_52a0(void);
 */
uint16_t meas_ui_b492_0980(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x48CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if (!B0_ZF(cpu)) goto L_B52B6;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B52B8;
L_B52B6:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B52B8:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_0e80 @ B492:0E80 (phys 0xB57A0, 26B, 14 insns)
 * @address B492:0E80 (phys 0xB57A0, 26 bytes, 14 insns)
 * @ghidra bool FUN_b000_57a0(void);
 * @calls far_fad2_0c28(FAD2:0C28)
 */
uint16_t meas_ui_b492_0e80(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_far_call(cpu, 0xFAD2U, 0x0C28U); /* far_fad2_0c28 */
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if (!B0_ZF(cpu)) goto L_B57B4;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B57B6;
L_B57B4:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B57B6:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_0e9a @ B492:0E9A (phys 0xB57BA, 62B, 30 insns)
 * @address B492:0E9A (phys 0xB57BA, 62 bytes, 30 insns)
 * @ghidra undefined2 FUN_b000_57ba(undefined2 param_1,int param_2);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_b492_0e9a(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x000EU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_B57E3;
L_B57DE:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B57F2;
L_B57E3:
    { uint16_t _ea = (uint16_t)(0xCEAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if (B0_ZF(cpu)) goto L_B57DE;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B57F2:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_0ed8 @ B492:0ED8 (phys 0xB57F8, 61B, 29 insns)
 * @address B492:0ED8 (phys 0xB57F8, 61 bytes, 29 insns)
 * @ghidra undefined2 FUN_b000_57f8(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_b492_0ed8(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x000EU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_B582D;
    { uint16_t _ea = (uint16_t)(0xCEEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    if (!B0_ZF(cpu)) goto L_B582D;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B582F;
L_B582D:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B582F:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_0f15 @ B492:0F15 (phys 0xB5835, 16B, 10 insns)
 * @address B492:0F15 (phys 0xB5835, 16 bytes, 10 insns)
 * @ghidra undefined2 FUN_b000_5835(void);
 */
uint16_t meas_ui_b492_0f15(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0xCEAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_0f25 @ B492:0F25 (phys 0xB5845, 117B, 43 insns)
 * @address B492:0F25 (phys 0xB5845, 117 bytes, 43 insns)
 * @ghidra undefined4 FUN_b000_5845(undefined2 param_1,int param_2);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0b78(CDCC:0B78)
 */
uint16_t meas_ui_b492_0f25(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xCF2U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xCF4U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x000EU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_B5892;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xCF4U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xCF2U)));
    b0_far_call(cpu, 0xCDCCU, 0x0B78U); /* touch_ui_cdcc_0b78 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    goto L_B58AE;
L_B5892:
    { uint16_t _ea = (uint16_t)(0xCEAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if (!B0_ZF(cpu)) goto L_B58A6;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x1450U));
    goto L_B58AB;
L_B58A6:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x1476U));
L_B58AB:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->cs));
L_B58AE:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_0f9a @ B492:0F9A (phys 0xB58BA, 94B, 41 insns)
 * @address B492:0F9A (phys 0xB58BA, 94 bytes, 41 insns)
 * @ghidra void FUN_b000_58ba(undefined2 param_1,int param_2);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_00d3(CDCC:00D3), touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t meas_ui_b492_0f9a(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0024U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x000EU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_B58F8;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)((uint16_t)0x0038U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x24U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    goto L_B590F;
L_B58F8:
    { uint16_t _ea = (uint16_t)(0xCEAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if (!B0_ZF(cpu)) goto L_B5912;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x00D3U); /* touch_ui_cdcc_00d3 */
L_B590F:
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_B5912:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_0ff8 @ B492:0FF8 (phys 0xB5918, 26B, 14 insns)
 * @address B492:0FF8 (phys 0xB5918, 26 bytes, 14 insns)
 * @ghidra bool FUN_b000_5918(void);
 * @calls far_fad2_0c28(FAD2:0C28)
 */
uint16_t meas_ui_b492_0ff8(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_far_call(cpu, 0xFAD2U, 0x0C28U); /* far_fad2_0c28 */
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_B592C;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B592E;
L_B592C:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B592E:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_1012 @ B492:1012 (phys 0xB5932, 26B, 14 insns)
 * @address B492:1012 (phys 0xB5932, 26 bytes, 14 insns)
 * @ghidra bool FUN_b000_5932(void);
 */
uint16_t meas_ui_b492_1012(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0xCEEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_B5946;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B5948;
L_B5946:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B5948:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_102c @ B492:102C (phys 0xB594C, 44B, 23 insns)
 * @address B492:102C (phys 0xB594C, 44 bytes, 23 insns)
 * @ghidra undefined2 FUN_b000_594c(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_b492_102c(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0001U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0013U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0016U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_1058 @ B492:1058 (phys 0xB5978, 79B, 35 insns)
 * @address B492:1058 (phys 0xB5978, 79 bytes, 35 insns)
 * @ghidra undefined2 FUN_b000_5978(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), far_fad2_0149(FAD2:0149)
 */
uint16_t meas_ui_b492_1058(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0xCEEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_B59BF;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_B59BF;
    { uint16_t _ea = (uint16_t)(0xCEEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xFAD2U, 0x0149U); /* far_fad2_0149 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_B59BF;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B59C1;
L_B59BF:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B59C1:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_10a7 @ B492:10A7 (phys 0xB59C7, 51B, 21 insns)
 * @address B492:10A7 (phys 0xB59C7, 51 bytes, 21 insns)
 * @ghidra undefined2 FUN_b000_59c7(void);
 */
uint16_t meas_ui_b492_10a7(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0xCF6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B59F4;
    { uint16_t _ea = (uint16_t)(0xCFAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x28U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2AU)));
    (void)b0_sub16(cpu, cpu->dx, b0_rd16(cpu->cs, (uint16_t)(0xD00U)));
    if (!B0_ZF(cpu)) goto L_B59F4;
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0xCFEU)));
    if (!B0_ZF(cpu)) goto L_B59F4;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B59F6;
L_B59F4:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B59F6:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_10da @ B492:10DA (phys 0xB59FA, 41B, 18 insns)
 * @address B492:10DA (phys 0xB59FA, 41 bytes, 18 insns)
 * @ghidra undefined2 FUN_b000_59fa(void);
 */
uint16_t meas_ui_b492_10da(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0xCFAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x28U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2AU)));
    (void)b0_sub16(cpu, cpu->dx, b0_rd16(cpu->cs, (uint16_t)(0xD04U)));
    if (!B0_ZF(cpu)) goto L_B5A1D;
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0xD02U)));
    if (!B0_ZF(cpu)) goto L_B5A1D;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B5A1F;
L_B5A1D:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B5A1F:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_1103 @ B492:1103 (phys 0xB5A23, 41B, 18 insns)
 * @address B492:1103 (phys 0xB5A23, 41 bytes, 18 insns)
 * @ghidra undefined2 FUN_b000_5a23(void);
 */
uint16_t meas_ui_b492_1103(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0xCFAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x28U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2AU)));
    (void)b0_sub16(cpu, cpu->dx, b0_rd16(cpu->cs, (uint16_t)(0xD08U)));
    if (!B0_ZF(cpu)) goto L_B5A46;
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0xD06U)));
    if (!B0_ZF(cpu)) goto L_B5A46;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B5A48;
L_B5A46:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B5A48:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_112c @ B492:112C (phys 0xB5A4C, 41B, 18 insns)
 * @address B492:112C (phys 0xB5A4C, 41 bytes, 18 insns)
 * @ghidra undefined2 FUN_b000_5a4c(void);
 */
uint16_t meas_ui_b492_112c(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0xCFAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x28U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2AU)));
    (void)b0_sub16(cpu, cpu->dx, b0_rd16(cpu->cs, (uint16_t)(0xD0CU)));
    if (!B0_ZF(cpu)) goto L_B5A6F;
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0xD0AU)));
    if (!B0_ZF(cpu)) goto L_B5A6F;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B5A71;
L_B5A6F:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B5A71:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_1155 @ B492:1155 (phys 0xB5A75, 41B, 18 insns)
 * @address B492:1155 (phys 0xB5A75, 41 bytes, 18 insns)
 * @ghidra undefined2 FUN_b000_5a75(void);
 */
uint16_t meas_ui_b492_1155(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0xCFAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x28U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2AU)));
    (void)b0_sub16(cpu, cpu->dx, b0_rd16(cpu->cs, (uint16_t)(0xD10U)));
    if (!B0_ZF(cpu)) goto L_B5A98;
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0xD0EU)));
    if (!B0_ZF(cpu)) goto L_B5A98;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B5A9A;
L_B5A98:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B5A9A:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_117e @ B492:117E (phys 0xB5A9E, 41B, 18 insns)
 * @address B492:117E (phys 0xB5A9E, 41 bytes, 18 insns)
 * @ghidra undefined2 FUN_b000_5a9e(void);
 */
uint16_t meas_ui_b492_117e(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0xCFAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x28U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2AU)));
    (void)b0_sub16(cpu, cpu->dx, b0_rd16(cpu->cs, (uint16_t)(0xD14U)));
    if (!B0_ZF(cpu)) goto L_B5AC1;
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0xD12U)));
    if (!B0_ZF(cpu)) goto L_B5AC1;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B5AC3;
L_B5AC1:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B5AC3:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_11a7 @ B492:11A7 (phys 0xB5AC7, 41B, 18 insns)
 * @address B492:11A7 (phys 0xB5AC7, 41 bytes, 18 insns)
 * @ghidra undefined2 FUN_b000_5ac7(void);
 */
uint16_t meas_ui_b492_11a7(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0xCFAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x28U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2AU)));
    (void)b0_sub16(cpu, cpu->dx, b0_rd16(cpu->cs, (uint16_t)(0xD18U)));
    if (!B0_ZF(cpu)) goto L_B5AEA;
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0xD16U)));
    if (!B0_ZF(cpu)) goto L_B5AEA;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B5AEC;
L_B5AEA:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B5AEC:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_11d0 @ B492:11D0 (phys 0xB5AF0, 12B, 9 insns)
 * @address B492:11D0 (phys 0xB5AF0, 12 bytes, 9 insns)
 * @ghidra undefined2 FUN_b000_5af0(void);
 */
uint16_t meas_ui_b492_11d0(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0023U);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_11dc @ B492:11DC (phys 0xB5AFC, 187B, 76 insns)
 * @address B492:11DC (phys 0xB5AFC, 187 bytes, 76 insns)
 * @ghidra void FUN_b000_5afc(void);
 * @calls common_sprintf_b(F8BE:0025), common_str_copy(F98B:00A0), common_trampoline_b1_aae8_0009(EEB5:0000), far_fad2_010c(FAD2:010C)
 */
uint16_t meas_ui_b492_11dc(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x00DEU));
    { uint16_t _ea = (uint16_t)(0xCEEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_B5B6A;
    cpu->ax = (uint16_t)((uint16_t)0x006DU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6EU));
    b0_push(cpu, cpu->ax);
    cpu->si = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xCEEU)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->si)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xD1AU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xD1CU)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xFAD2U, 0x010CU); /* far_fad2_010c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xDEU));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0xCEEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xDEU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_B5B64;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1484U);
    goto L_B5B80;
L_B5B64:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x148EU);
    goto L_B5B80;
L_B5B6A:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1493U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6EU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1494U);
L_B5B80:
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xDCU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xDCU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6EU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1495U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xCF4U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xCF2U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_1297 @ B492:1297 (phys 0xB5BB7, 404B, 55 insns)
 * @address B492:1297 (phys 0xB5BB7, 404 bytes, 55 insns)
 * @ghidra byte * FUN_b000_5bb7(undefined2 param_1,byte *param_2,undefined2 param_3);
 * @calls common_sprintf_b(F8BE:0025), common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_b492_1297(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x00ECU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0xE4U), (uint8_t)(B0_AL(cpu)));
    b0_misc_op(cpu, "cwde ");
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x76U), (uint8_t)(B0_AL(cpu)));
    { uint16_t _ea = (uint16_t)(0xCEEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_B5BDC;
    goto L_B5D19;
L_B5BDC:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_B5BFE;
    goto L_B5D19;
L_B5BFE:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x467U))); return cpu->ax;
L_B5D19:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE4U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x76U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x14FAU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x14EFU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x14DAU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xCF4U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xCF2U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0018U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_142b @ B492:142B (phys 0xB5D4B, 273B, 99 insns)
 * @address B492:142B (phys 0xB5D4B, 273 bytes, 99 insns)
 * @ghidra void FUN_b000_5d4b(void);
 * @calls common_sprintf_b(F8BE:0025), common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_b492_142b(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0029U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_B5DCF;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xD40U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xD3EU)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xD40U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xD3EU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xD34U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xD32U)));
    goto L_B5E44;
L_B5DCF:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B5E18;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xD40U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xD3EU)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xD40U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xD3EU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xD38U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xD36U)));
    goto L_B5E44;
L_B5E18:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xD40U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xD3EU)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xD40U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xD3EU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xD3CU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xD3AU)));
L_B5E44:
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xCF4U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xCF2U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_153c @ B492:153C (phys 0xB5E5C, 174B, 76 insns)
 * @address B492:153C (phys 0xB5E5C, 174 bytes, 76 insns)
 * @ghidra void FUN_b000_5e5c(void);
 * @calls common_sprintf_b(F8BE:0025), common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_b492_153c(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0074U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x72U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0xCEEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x72U)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_B5ECC;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x74U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0xCEEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0023U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x70U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x74U)));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0021U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x70U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B5EC6;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x158DU);
    goto L_B5ED0;
L_B5EC6:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1597U);
    goto L_B5ED0;
L_B5ECC:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x159EU);
L_B5ED0:
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6EU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6EU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x15B7U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x15B0U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x15A0U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xCF4U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xCF2U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0014U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_15ea @ B492:15EA (phys 0xB5F0A, 55B, 22 insns)
 * @address B492:15EA (phys 0xB5F0A, 55 bytes, 22 insns)
 * @ghidra void FUN_b000_5f0a(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_b492_15ea(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0xCF6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0xCEEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_B5F3D;
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xD20U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xD1EU)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0023U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_B5F3D:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_1621 @ B492:1621 (phys 0xB5F41, 25B, 14 insns)
 * @address B492:1621 (phys 0xB5F41, 25 bytes, 14 insns)
 * @ghidra void FUN_b000_5f41(void);
 * @calls touch_ui_cdcc_00d3(CDCC:00D3)
 */
uint16_t meas_ui_b492_1621(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x00D3U); /* touch_ui_cdcc_00d3 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_163a @ B492:163A (phys 0xB5F5A, 111B, 45 insns)
 * @address B492:163A (phys 0xB5F5A, 111 bytes, 45 insns)
 * @ghidra void FUN_b000_5f5a(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_b492_163a(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_B5F8C;
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xD6AU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xD6CU)));
    goto L_B5FBD;
L_B5F8C:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B5FB3;
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xD6EU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xD70U)));
    goto L_B5FBD;
L_B5FB3:
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xD72U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xD74U)));
L_B5FBD:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_16a9 @ B492:16A9 (phys 0xB5FC9, 49B, 26 insns)
 * @address B492:16A9 (phys 0xB5FC9, 49 bytes, 26 insns)
 * @ghidra bool FUN_b000_5fc9(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_b492_16a9(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0002U);
    if (!B0_ZF(cpu)) goto L_B5FF2;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B5FF4;
L_B5FF2:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B5FF4:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_16da @ B492:16DA (phys 0xB5FFA, 65B, 32 insns)
 * @address B492:16DA (phys 0xB5FFA, 65 bytes, 32 insns)
 * @ghidra undefined2 FUN_b000_5ffa(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), far_fad2_0182(FAD2:0182)
 */
uint16_t meas_ui_b492_16da(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xFAD2U, 0x0182U); /* far_fad2_0182 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (!B0_ZF(cpu)) goto L_B6033;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_B6033;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B6035;
L_B6033:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B6035:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_171b @ B492:171B (phys 0xB603B, 64B, 32 insns)
 * @address B492:171B (phys 0xB603B, 64 bytes, 32 insns)
 * @ghidra undefined2 FUN_b000_603b(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0222(CDCC:0222)
 */
uint16_t meas_ui_b492_171b(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0222U); /* touch_ui_cdcc_0222 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_B6073;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0002U);
    if (!B0_ZF(cpu)) goto L_B6073;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B6075;
L_B6073:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B6075:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_175b @ B492:175B (phys 0xB607B, 84B, 36 insns)
 * @address B492:175B (phys 0xB607B, 84 bytes, 36 insns)
 * @ghidra undefined2 FUN_b000_607b(undefined2 param_1,int param_2);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), far_fad2_00d3(FAD2:00D3)
 */
uint16_t meas_ui_b492_175b(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0xCEEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (!B0_ZF(cpu)) goto L_B6091;
L_B608D:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    goto L_B60C9;
L_B6091:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0003U);
    if (!B0_ZF(cpu)) goto L_B60C6;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0xCEEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0xCEEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xFAD2U, 0x00D3U); /* far_fad2_00d3 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_B608D;
L_B60C6:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
L_B60C9:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_17af @ B492:17AF (phys 0xB60CF, 28B, 15 insns)
 * @address B492:17AF (phys 0xB60CF, 28 bytes, 15 insns)
 * @ghidra bool FUN_b000_60cf(void);
 */
uint16_t meas_ui_b492_17af(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0xCEEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (!B0_ZF(cpu)) goto L_B60E4;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    goto L_B60E7;
L_B60E4:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
L_B60E7:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_17cb @ B492:17CB (phys 0xB60EB, 28B, 15 insns)
 * @address B492:17CB (phys 0xB60EB, 28 bytes, 15 insns)
 * @ghidra bool FUN_b000_60eb(void);
 */
uint16_t meas_ui_b492_17cb(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0xCEEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (!B0_ZF(cpu)) goto L_B6100;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    goto L_B6103;
L_B6100:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
L_B6103:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_17e7 @ B492:17E7 (phys 0xB6107, 49B, 26 insns)
 * @address B492:17E7 (phys 0xB6107, 49 bytes, 26 insns)
 * @ghidra bool FUN_b000_6107(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_b492_17e7(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0007U);
    if (B0_ZF(cpu)) goto L_B6130;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B6132;
L_B6130:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B6132:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_1818 @ B492:1818 (phys 0xB6138, 51B, 27 insns)
 * @address B492:1818 (phys 0xB6138, 51 bytes, 27 insns)
 * @ghidra bool FUN_b000_6138(undefined2 param_1,int param_2);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_b492_1818(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    if (!B0_ZF(cpu)) goto L_B6163;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B6165;
L_B6163:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B6165:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_184b @ B492:184B (phys 0xB616B, 51B, 27 insns)
 * @address B492:184B (phys 0xB616B, 51 bytes, 27 insns)
 * @ghidra bool FUN_b000_616b(undefined2 param_1,int param_2);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_b492_184b(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0029U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    if (!B0_ZF(cpu)) goto L_B6196;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B6198;
L_B6196:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B6198:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_187e @ B492:187E (phys 0xB619E, 46B, 25 insns)
 * @address B492:187E (phys 0xB619E, 46 bytes, 25 insns)
 * @ghidra bool FUN_b000_619e(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_b492_187e(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0048U);
    if (!B0_ZF(cpu)) goto L_B61C4;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B61C6;
L_B61C4:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B61C6:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_18ac @ B492:18AC (phys 0xB61CC, 46B, 25 insns)
 * @address B492:18AC (phys 0xB61CC, 46 bytes, 25 insns)
 * @ghidra bool FUN_b000_61cc(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_b492_18ac(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0049U);
    if (!B0_ZF(cpu)) goto L_B61F2;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B61F4;
L_B61F2:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B61F4:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_18da @ B492:18DA (phys 0xB61FA, 32B, 16 insns)
 * @address B492:18DA (phys 0xB61FA, 32 bytes, 16 insns)
 * @ghidra void FUN_b000_61fa(void);
 * @calls touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t meas_ui_b492_18da(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_18fa @ B492:18FA (phys 0xB621A, 32B, 16 insns)
 * @address B492:18FA (phys 0xB621A, 32 bytes, 16 insns)
 * @ghidra void FUN_b000_621a(void);
 * @calls touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t meas_ui_b492_18fa(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0009U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_191a @ B492:191A (phys 0xB623A, 32B, 16 insns)
 * @address B492:191A (phys 0xB623A, 32 bytes, 16 insns)
 * @ghidra void FUN_b000_623a(void);
 * @calls touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t meas_ui_b492_191a(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0040U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_193a @ B492:193A (phys 0xB625A, 38B, 18 insns)
 * @address B492:193A (phys 0xB625A, 38 bytes, 18 insns)
 * @ghidra void FUN_b000_625a(void);
 * @calls touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t meas_ui_b492_193a(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0146U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_1960 @ B492:1960 (phys 0xB6280, 37B, 17 insns)
 * @address B492:1960 (phys 0xB6280, 37 bytes, 17 insns)
 * @ghidra void FUN_b000_6280(void);
 * @calls touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t meas_ui_b492_1960(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0034U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)((uint16_t)0x0048U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_1985 @ B492:1985 (phys 0xB62A5, 38B, 18 insns)
 * @address B492:1985 (phys 0xB62A5, 38 bytes, 18 insns)
 * @ghidra void FUN_b000_62a5(void);
 * @calls touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t meas_ui_b492_1985(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0147U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_19ab @ B492:19AB (phys 0xB62CB, 72B, 33 insns)
 * @address B492:19AB (phys 0xB62CB, 72 bytes, 33 insns)
 * @ghidra void FUN_b000_62cb(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t meas_ui_b492_19ab(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0024U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x002DU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)((uint16_t)0x0139U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B62FB;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B62FD;
L_B62FB:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B62FD:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x24U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_19f3 @ B492:19F3 (phys 0xB6313, 37B, 17 insns)
 * @address B492:19F3 (phys 0xB6313, 37 bytes, 17 insns)
 * @ghidra void FUN_b000_6313(void);
 * @calls touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t meas_ui_b492_19f3(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0034U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)((uint16_t)0x0049U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_1a18 @ B492:1A18 (phys 0xB6338, 103B, 48 insns)
 * @address B492:1A18 (phys 0xB6338, 103 bytes, 48 insns)
 * @ghidra void FUN_b000_6338(void);
 * @calls common_fpu_push_double(F9CA:0011), common_sprintf_b(F8BE:0025), common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_b492_1a18(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0072U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x002BU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_fpu_op(cpu, "fld dword ptr [bp - 4]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1610U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x72U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x72U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x162FU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1625U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1615U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xCF4U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xCF2U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0014U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_1a7f @ B492:1A7F (phys 0xB639F, 106B, 50 insns)
 * @address B492:1A7F (phys 0xB639F, 106 bytes, 50 insns)
 * @ghidra void FUN_b000_639f(void);
 * @calls common_sprintf_b(F8BE:0025), common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_b492_1a7f(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0070U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x002DU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B63CB;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1639U);
    goto L_B63CF;
L_B63CB:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x163CU);
L_B63CF:
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x70U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x70U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1659U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1650U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1640U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xCF4U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xCF2U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0014U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_1ae9 @ B492:1AE9 (phys 0xB6409, 103B, 48 insns)
 * @address B492:1AE9 (phys 0xB6409, 103 bytes, 48 insns)
 * @ghidra void FUN_b000_6409(void);
 * @calls common_fpu_push_double(F9CA:0011), common_sprintf_b(F8BE:0025), common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_b492_1ae9(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0072U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x002AU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_fpu_op(cpu, "fld dword ptr [bp - 4]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1664U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x72U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x72U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1686U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x167AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x166AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xCF4U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xCF2U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0014U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b492_1b50 @ B492:1B50 (phys 0xB6470, 25B, 14 insns)
 * @address B492:1B50 (phys 0xB6470, 25 bytes, 14 insns)
 * @ghidra bool FUN_b000_6470(void);
 * @calls far_fad2_0c28(FAD2:0C28)
 */
uint16_t meas_ui_b492_1b50(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_far_call(cpu, 0xFAD2U, 0x0C28U); /* far_fad2_0c28 */
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (!B0_ZF(cpu)) goto L_B6483;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B6485;
L_B6483:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B6485:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b6f5_0000 @ B6F5:0000 (phys 0xB6F50, 26B, 14 insns)
 * @address B6F5:0000 (phys 0xB6F50, 26 bytes, 14 insns)
 * @ghidra bool FUN_b000_6f50(void);
 * @calls far_fad2_0c28(FAD2:0C28)
 */
uint16_t meas_ui_b6f5_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_far_call(cpu, 0xFAD2U, 0x0C28U); /* far_fad2_0c28 */
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if (!B0_ZF(cpu)) goto L_B6F64;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B6F66;
L_B6F64:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B6F66:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b6f5_001a @ B6F5:001A (phys 0xB6F6A, 113B, 40 insns)
 * @address B6F5:001A (phys 0xB6F6A, 113 bytes, 40 insns)
 * @ghidra uint FUN_b000_6f6a(void);
 */
uint16_t meas_ui_b6f5_001a(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_B6F7C:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0088U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_B6FD2;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x84EU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x84AU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x84CU)));
    (void)b0_and16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0100U);
    if (B0_ZF(cpu)) goto L_B6FA2;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B6FA4;
L_B6FA2:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B6FA4:
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B6FC8;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x84EU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x84AU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x84CU)));
    (void)b0_and16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0020U);
    if (B0_ZF(cpu)) goto L_B6FC8;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B6FCA;
L_B6FC8:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B6FCA:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_or16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), cpu->ax)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_B6F7C;
L_B6FD2:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b6f5_008b @ B6F5:008B (phys 0xB6FDB, 63B, 30 insns)
 * @address B6F5:008B (phys 0xB6FDB, 63 bytes, 30 insns)
 * @ghidra undefined2 FUN_b000_6fdb(undefined2 param_1,undefined2 param_2);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), meas_ui_b6f5_0182(B6F5:0182), touch_ui_cef6_06fb(CEF6:06FB)
 */
uint16_t meas_ui_b6f5_008b(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0022U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0002U);
    if (!B0_ZF(cpu)) goto L_B7005;
    b0_far_call(cpu, 0xB6F5U, 0x0182U); /* meas_ui_b6f5_0182 */
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (!B0_ZF(cpu)) goto L_B7009;
L_B7005:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    goto L_B7014;
L_B7009:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xCEF6U, 0x06FBU); /* touch_ui_cef6_06fb */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_B7014:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b6f5_00ca @ B6F5:00CA (phys 0xB701A, 46B, 25 insns)
 * @address B6F5:00CA (phys 0xB701A, 46 bytes, 25 insns)
 * @ghidra bool FUN_b000_701a(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_b6f5_00ca(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0022U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0002U);
    if (!B0_ZF(cpu)) goto L_B7040;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B7042;
L_B7040:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B7042:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b6f5_00f8 @ B6F5:00F8 (phys 0xB7048, 41B, 18 insns)
 * @address B6F5:00F8 (phys 0xB7048, 41 bytes, 18 insns)
 * @ghidra undefined2 FUN_b000_7048(void);
 */
uint16_t meas_ui_b6f5_00f8(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x850U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x28U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2AU)));
    (void)b0_sub16(cpu, cpu->dx, b0_rd16(cpu->cs, (uint16_t)(0x856U)));
    if (!B0_ZF(cpu)) goto L_B706B;
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x854U)));
    if (!B0_ZF(cpu)) goto L_B706B;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B706D;
L_B706B:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B706D:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b6f5_0121 @ B6F5:0121 (phys 0xB7071, 48B, 26 insns)
 * @address B6F5:0121 (phys 0xB7071, 48 bytes, 26 insns)
 * @ghidra bool FUN_b000_7071(undefined2 param_1,int param_2);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_b6f5_0121(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0022U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    if (!B0_ZF(cpu)) goto L_B7099;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B709B;
L_B7099:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B709B:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b6f5_0151 @ B6F5:0151 (phys 0xB70A1, 49B, 26 insns)
 * @address B6F5:0151 (phys 0xB70A1, 49 bytes, 26 insns)
 * @ghidra bool FUN_b000_70a1(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_b6f5_0151(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0009U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0022U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B70CA;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B70CC;
L_B70CA:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B70CC:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b6f5_0182 @ B6F5:0182 (phys 0xB70D2, 113B, 40 insns)
 * @address B6F5:0182 (phys 0xB70D2, 113 bytes, 40 insns)
 * @ghidra uint FUN_b000_70d2(void);
 */
uint16_t meas_ui_b6f5_0182(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_B70E4:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0088U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_B713A;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x84EU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x84AU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x84CU)));
    (void)b0_and16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0100U);
    if (B0_ZF(cpu)) goto L_B710A;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B710C;
L_B710A:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B710C:
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B7130;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x84EU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x84AU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x84CU)));
    (void)b0_and16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0008U);
    if (B0_ZF(cpu)) goto L_B7130;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B7132;
L_B7130:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B7132:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_or16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), cpu->ax)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_B70E4;
L_B713A:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b6f5_01f3 @ B6F5:01F3 (phys 0xB7143, 136B, 54 insns)
 * @address B6F5:01F3 (phys 0xB7143, 136 bytes, 54 insns)
 * @ghidra undefined2 FUN_b000_7143(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), delay_menu_set_param(CEF6:014E)
 */
uint16_t meas_ui_b6f5_01f3(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0022U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0002U);
    if (!B0_ZF(cpu)) goto L_B71C3;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCEF6U, 0x014EU); /* delay_menu_set_param */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x84EU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x84AU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x84CU)));
    (void)b0_and16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0100U);
    if (B0_ZF(cpu)) goto L_B719A;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B719C;
L_B719A:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B719C:
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B71C3;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x84EU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x84AU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x84CU)));
    (void)b0_and16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0020U);
    if (B0_ZF(cpu)) goto L_B71C3;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B71C5;
L_B71C3:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B71C5:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b6f5_027b @ B6F5:027B (phys 0xB71CB, 46B, 25 insns)
 * @address B6F5:027B (phys 0xB71CB, 46 bytes, 25 insns)
 * @ghidra bool FUN_b000_71cb(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_b6f5_027b(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0022U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B71F0;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    goto L_B71F3;
L_B71F0:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
L_B71F3:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b6f5_02a9 @ B6F5:02A9 (phys 0xB71F9, 118B, 48 insns)
 * @address B6F5:02A9 (phys 0xB71F9, 118 bytes, 48 insns)
 * @ghidra void FUN_b000_71f9(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t meas_ui_b6f5_02a9(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0024U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0105U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x24U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0022U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U)), (uint16_t)0x0003U);
    if (B0_ZF(cpu)) goto L_B7227;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U)), (uint16_t)0x0004U);
    if (!B0_ZF(cpu)) goto L_B722E;
L_B7227:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)((uint16_t)0x0009U));
    goto L_B7233;
L_B722E:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)((uint16_t)0x0007U));
L_B7233:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x24U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)));
    cpu->ax = (uint16_t)((uint16_t)0x0022U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_B7257;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0000U));
    goto L_B725C;
L_B7257:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0001U));
L_B725C:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b6f5_031f @ B6F5:031F (phys 0xB726F, 37B, 17 insns)
 * @address B6F5:031F (phys 0xB726F, 37 bytes, 17 insns)
 * @ghidra void FUN_b000_726f(void);
 * @calls touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t meas_ui_b6f5_031f(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0034U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)((uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b6f5_0344 @ B6F5:0344 (phys 0xB7294, 32B, 16 insns)
 * @address B6F5:0344 (phys 0xB7294, 32 bytes, 16 insns)
 * @ghidra void FUN_b000_7294(void);
 * @calls touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t meas_ui_b6f5_0344(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0018U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b6f5_0364 @ B6F5:0364 (phys 0xB72B4, 9B, 8 insns)
 * @address B6F5:0364 (phys 0xB72B4, 9 bytes, 8 insns)
 * @ghidra void FUN_b000_72b4(void);
 */
uint16_t meas_ui_b6f5_0364(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b6f5_036d @ B6F5:036D (phys 0xB72BD, 74B, 32 insns)
 * @address B6F5:036D (phys 0xB72BD, 74 bytes, 32 insns)
 * @ghidra void FUN_b000_72bd(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t meas_ui_b6f5_036d(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0024U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0022U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)((uint16_t)0x0016U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B72EF;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)((uint16_t)0x0001U));
    goto L_B72F4;
L_B72EF:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)((uint16_t)0x0000U));
L_B72F4:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x24U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b6f5_03b7 @ B6F5:03B7 (phys 0xB7307, 79B, 33 insns)
 * @address B6F5:03B7 (phys 0xB7307, 79 bytes, 33 insns)
 * @ghidra void FUN_b000_7307(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t meas_ui_b6f5_03b7(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0024U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x24U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cpu->ax = (uint16_t)((uint16_t)0x0022U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x000FU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_B733E;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0000U));
    goto L_B7343;
L_B733E:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0001U));
L_B7343:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b6f5_0406 @ B6F5:0406 (phys 0xB7356, 111B, 43 insns)
 * @address B6F5:0406 (phys 0xB7356, 111 bytes, 43 insns)
 * @ghidra void FUN_b000_7356(void);
 * @calls delay_menu_set_param(CEF6:014E), touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t meas_ui_b6f5_0406(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B737B;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0034U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)((uint16_t)0x0002U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_B737B:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x004EU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)), (uint16_t)0x0003U);
    if (!B0_ZF(cpu)) goto L_B7393;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)((uint16_t)0x0001U));
    goto L_B73B2;
L_B7393:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)), (uint16_t)0x0004U);
    if (!B0_ZF(cpu)) goto L_B73A0;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)((uint16_t)0x0002U));
    goto L_B73B2;
L_B73A0:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCEF6U, 0x014EU); /* delay_menu_set_param */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_B73B2:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b6f5_0475 @ B6F5:0475 (phys 0xB73C5, 86B, 42 insns)
 * @address B6F5:0475 (phys 0xB73C5, 86 bytes, 42 insns)
 * @ghidra void FUN_b000_73c5(void);
 * @calls common_sprintf_b(F8BE:0025), common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_b6f5_0475(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0022U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B73EF;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0DC6U);
    goto L_B73F3;
L_B73EF:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0DC9U);
L_B73F3:
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0DBDU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0DB4U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0DA4U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x85AU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x858U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0014U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b6f5_04cb @ B6F5:04CB (phys 0xB741B, 86B, 42 insns)
 * @address B6F5:04CB (phys 0xB741B, 86 bytes, 42 insns)
 * @ghidra void FUN_b000_741b(void);
 * @calls common_sprintf_b(F8BE:0025), common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_b6f5_04cb(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0022U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B7445;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0DEEU);
    goto L_B7449;
L_B7445:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0DF1U);
L_B7449:
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0DE5U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0DDCU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0DCCU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x85AU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x858U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0014U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b6f5_0521 @ B6F5:0521 (phys 0xB7471, 178B, 84 insns)
 * @address B6F5:0521 (phys 0xB7471, 178 bytes, 84 insns)
 * @ghidra void FUN_b000_7471(void);
 * @calls common_sprintf_b(F8BE:0025), common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_b6f5_0521(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0022U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0003U);
    if (B0_ZF(cpu)) goto L_B749A;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0004U);
    if (!B0_ZF(cpu)) goto L_B74D3;
L_B749A:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0009U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0022U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B74BE;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E1AU);
    goto L_B74C2;
L_B74BE:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E1DU);
L_B74C2:
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E0FU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E04U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0DF4U);
    goto L_B750A;
L_B74D3:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0007U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0022U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B74F7;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E44U);
    goto L_B74FB;
L_B74F7:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E47U);
L_B74FB:
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E3AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E31U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E21U);
L_B750A:
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x85AU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x858U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0014U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b6f5_05d3 @ B6F5:05D3 (phys 0xB7523, 291B, 126 insns)
 * @address B6F5:05D3 (phys 0xB7523, 291 bytes, 126 insns)
 * @ghidra void FUN_b000_7523(void);
 * @calls chan_id_to_group(CEF6:0341), common_sprintf_b(F8BE:0025), common_trampoline_b1_aae8_0009(EEB5:0000), delay_menu_set_param(CEF6:014E)
 */
uint16_t meas_ui_b6f5_05d3(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0022U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_B755C;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E68U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E62U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E5BU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E4BU);
    goto L_B762D;
L_B755C:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B7578;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E8EU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E88U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E81U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E71U);
    goto L_B762D;
L_B7578:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0002U);
    if (!B0_ZF(cpu)) goto L_B75F9;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCEF6U, 0x014EU); /* delay_menu_set_param */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCEF6U, 0x0341U); /* chan_id_to_group */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x000AU);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_B75AF;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x0E97U));
    goto L_B75B4;
L_B75AF:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x0EB1U));
L_B75B4:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->cs));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x85CU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x85EU)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0ED8U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0ED2U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0ECBU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x85AU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x858U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x001AU));
    goto L_B7640;
L_B75F9:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0003U);
    if (!B0_ZF(cpu)) goto L_B7614;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0EFDU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0EF7U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0EF0U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0EE0U);
    goto L_B762D;
L_B7614:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0004U);
    if (!B0_ZF(cpu)) goto L_B7640;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0F25U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0F1FU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0F18U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0F08U);
L_B762D:
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x85AU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x858U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0014U));
L_B7640:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b6f5_06f6 @ B6F5:06F6 (phys 0xB7646, 101B, 44 insns)
 * @address B6F5:06F6 (phys 0xB7646, 101 bytes, 44 insns)
 * @ghidra void FUN_b000_7646(void);
 * @calls common_sprintf_b(F8BE:0025), touch_ui_cdcc_08ff(CDCC:08FF), touch_ui_cef6_0920(CEF6:0920)
 */
uint16_t meas_ui_b6f5_06f6(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x006EU));
    b0_far_call(cpu, 0xCEF6U, 0x0920U); /* touch_ui_cef6_0920 */
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (!B0_ZF(cpu)) goto L_B7675;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0F36U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0F30U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x85AU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x858U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    goto L_B76A5;
L_B7675:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6EU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x08FFU); /* touch_ui_cdcc_08ff */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0F52U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0F4CU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0F3CU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x85AU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x858U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0014U));
L_B76A5:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b6f5_075b @ B6F5:075B (phys 0xB76AB, 42B, 21 insns)
 * @address B6F5:075B (phys 0xB76AB, 42 bytes, 21 insns)
 * @ghidra void FUN_b000_76ab(void);
 * @calls common_sprintf_b(F8BE:0025)
 */
uint16_t meas_ui_b6f5_075b(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0F69U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0F5FU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0F54U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x85AU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x858U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b6f5_0785 @ B6F5:0785 (phys 0xB76D5, 89B, 42 insns)
 * @address B6F5:0785 (phys 0xB76D5, 89 bytes, 42 insns)
 * @ghidra undefined4 FUN_b000_76d5(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_b6f5_0785(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0022U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B76FF;
    cpu->ax = (uint16_t)((uint16_t)0x0F6EU);
    b0_push(cpu, cpu->cs);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    goto L_B7728;
L_B76FF:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0022U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x860U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x862U)));
L_B7728:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b6f5_07de @ B6F5:07DE (phys 0xB772E, 86B, 42 insns)
 * @address B6F5:07DE (phys 0xB772E, 86 bytes, 42 insns)
 * @ghidra void FUN_b000_772e(void);
 * @calls common_sprintf_b(F8BE:0025), common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_b6f5_07de(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0022U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B7758;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0F8FU);
    goto L_B775C;
L_B7758:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0F94U);
L_B775C:
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0F8EU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0F89U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0F79U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x85AU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x858U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0014U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b6f5_0834 @ B6F5:0834 (phys 0xB7784, 21B, 12 insns)
 * @address B6F5:0834 (phys 0xB7784, 21 bytes, 12 insns)
 * @ghidra void FUN_b000_7784(void);
 * @calls channel_selector_build_groups(CEF6:0EAC)
 */
uint16_t meas_ui_b6f5_0834(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x006CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCEF6U, 0x0EACU); /* channel_selector_build_groups */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b7f7_0000 @ B7F7:0000 (phys 0xB7F70, 26B, 14 insns)
 * @address B7F7:0000 (phys 0xB7F70, 26 bytes, 14 insns)
 * @ghidra bool FUN_b000_7f70(void);
 * @calls far_fad2_0c28(FAD2:0C28)
 */
uint16_t meas_ui_b7f7_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_far_call(cpu, 0xFAD2U, 0x0C28U); /* far_fad2_0c28 */
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0004U);
    if (!B0_ZF(cpu)) goto L_B7F84;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B7F86;
L_B7F84:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B7F86:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b7f7_001a @ B7F7:001A (phys 0xB7F8A, 37B, 17 insns)
 * @address B7F7:001A (phys 0xB7F8A, 37 bytes, 17 insns)
 * @ghidra void FUN_b000_7f8a(void);
 * @calls touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t meas_ui_b7f7_001a(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0073U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0001U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b7f7_003f @ B7F7:003F (phys 0xB7FAF, 37B, 17 insns)
 * @address B7F7:003F (phys 0xB7FAF, 37 bytes, 17 insns)
 * @ghidra void FUN_b000_7faf(void);
 * @calls touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t meas_ui_b7f7_003f(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0073U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0000U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b7f7_0064 @ B7F7:0064 (phys 0xB7FD4, 32B, 16 insns)
 * @address B7F7:0064 (phys 0xB7FD4, 32 bytes, 16 insns)
 * @ghidra bool FUN_b000_7fd4(void);
 * @calls meas_get_nth_active_id(B7F7:02BC)
 */
uint16_t meas_ui_b7f7_0064(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xB7F7U, 0x02BCU); /* meas_get_nth_active_id */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_B7FEE;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B7FF0;
L_B7FEE:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B7FF0:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b7f7_0084 @ B7F7:0084 (phys 0xB7FF4, 26B, 14 insns)
 * @address B7F7:0084 (phys 0xB7FF4, 26 bytes, 14 insns)
 * @ghidra bool FUN_b000_7ff4(void);
 */
uint16_t meas_ui_b7f7_0084(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0xD2EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_B8008;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B800A;
L_B8008:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B800A:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b7f7_009e @ B7F7:009E (phys 0xB800E, 69B, 31 insns)
 * @address B7F7:009E (phys 0xB800E, 69 bytes, 31 insns)
 * @ghidra undefined2 FUN_b000_800e(undefined2 param_1,undefined2 param_2);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), meas_get_nth_active_id(B7F7:02BC)
 */
uint16_t meas_ui_b7f7_009e(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0xD2EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0014U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000FU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_B804B;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xB7F7U, 0x02BCU); /* meas_get_nth_active_id */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    if (!B0_ZF(cpu)) goto L_B804B;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B804D;
L_B804B:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B804D:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b7f7_00e3 @ B7F7:00E3 (phys 0xB8053, 66B, 25 insns)
 * @address B7F7:00E3 (phys 0xB8053, 66 bytes, 25 insns)
 * @ghidra undefined2 FUN_b000_8053(void);
 */
uint16_t meas_ui_b7f7_00e3(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0xD32U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x28U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2AU)));
    (void)b0_sub16(cpu, cpu->dx, b0_rd16(cpu->cs, (uint16_t)(0xD38U)));
    if (!B0_ZF(cpu)) goto L_B8071;
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0xD36U)));
    if (B0_ZF(cpu)) goto L_B808A;
L_B8071:
    { uint16_t _ea = (uint16_t)(0xD32U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x28U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2AU)));
    (void)b0_sub16(cpu, cpu->dx, b0_rd16(cpu->cs, (uint16_t)(0xD3CU)));
    if (!B0_ZF(cpu)) goto L_B808F;
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0xD3AU)));
    if (!B0_ZF(cpu)) goto L_B808F;
L_B808A:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B8091;
L_B808F:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B8091:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b7f7_0125 @ B7F7:0125 (phys 0xB8095, 41B, 18 insns)
 * @address B7F7:0125 (phys 0xB8095, 41 bytes, 18 insns)
 * @ghidra undefined2 FUN_b000_8095(void);
 */
uint16_t meas_ui_b7f7_0125(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0xD32U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x28U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2AU)));
    (void)b0_sub16(cpu, cpu->dx, b0_rd16(cpu->cs, (uint16_t)(0xD40U)));
    if (!B0_ZF(cpu)) goto L_B80B8;
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0xD3EU)));
    if (!B0_ZF(cpu)) goto L_B80B8;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B80BA;
L_B80B8:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B80BA:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b7f7_014e @ B7F7:014E (phys 0xB80BE, 66B, 27 insns)
 * @address B7F7:014E (phys 0xB80BE, 66 bytes, 27 insns)
 * @ghidra undefined2 FUN_b000_80be(void);
 * @calls meas_find_table_index(B7F7:033D), meas_get_nth_active_id(B7F7:02BC)
 */
uint16_t meas_ui_b7f7_014e(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xB7F7U, 0x02BCU); /* meas_get_nth_active_id */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_B80F7;
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xB7F7U, 0x033DU); /* meas_find_table_index */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_B80F7;
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xD42U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xD72U)));
    goto L_B80FA;
L_B80F7:
    cpu->ax = (uint16_t)((uint16_t)0xFFFFU);
L_B80FA:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b7f7_0190 @ B7F7:0190 (phys 0xB8100, 58B, 24 insns)
 * @address B7F7:0190 (phys 0xB8100, 58 bytes, 24 insns)
 * @ghidra void FUN_b000_8100(void);
 * @calls meas_get_nth_active_id(B7F7:02BC), touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t meas_ui_b7f7_0190(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xB7F7U, 0x02BCU); /* meas_get_nth_active_id */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0xD44U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_B8134;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0045U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_B8134:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b7f7_01ca @ B7F7:01CA (phys 0xB813A, 242B, 86 insns)
 * @address B7F7:01CA (phys 0xB813A, 242 bytes, 86 insns)
 * @ghidra void FUN_b000_813a(void);
 * @calls common_sprintf_b(F8BE:0025), common_trampoline_b1_aae8_0009(EEB5:0000), meas_find_table_index(B7F7:033D), meas_get_nth_active_id(B7F7:02BC)
 */
uint16_t meas_ui_b7f7_01ca(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0074U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xB7F7U, 0x02BCU); /* meas_get_nth_active_id */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (!B0_ZF(cpu)) goto L_B8158;
    goto L_B820F;
L_B8158:
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xB7F7U, 0x033DU); /* meas_find_table_index */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_B816B;
    goto L_B820F;
L_B816B:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000BU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_B81E1;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xD42U)));
    cpu->di = (uint16_t)(cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xD68U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xD66U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x11E1U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x74U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xD42U)));
    cpu->di = (uint16_t)(cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xD6CU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xD6AU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x74U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x11E5U);
L_B81CC:
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xD4AU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xD48U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    goto L_B8226;
L_B81E1:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xD42U)));
    cpu->di = (uint16_t)(cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xD6CU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xD6AU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xD42U)));
    cpu->di = (uint16_t)(cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xD68U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xD66U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x11F0U);
    goto L_B81CC;
L_B820F:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x11FBU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xD4AU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xD48U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_B8226:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b7f7_0375 @ B7F7:0375 (phys 0xB82E5, 1366B, 66 insns)
 * @address B7F7:0375 (phys 0xB82E5, 1366 bytes, 66 insns)
 * @ghidra byte * FUN_b000_82e5(void);
 * @calls common_sprintf_b(F8BE:0025), common_trampoline_b1_aae8_0009(EEB5:0000), far_f98b_0000(F98B:0000)
 */
uint16_t meas_ui_b7f7_0375(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x001AU));
    b0_fpu_op(cpu, "fld qword ptr cs:[0xd4c]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 8]");
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xD58U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xD54U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xD56U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x12U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x14U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->dx));
    if (B0_ZF(cpu)) goto L_B832A;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B832C;
L_B832A:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B832C:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->ax = (uint16_t)((uint16_t)0x0016U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000FU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x002DU);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_B8352;
    goto L_B87FD;
L_B8352:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x3EBU))); return cpu->ax;
L_B87FD:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1264U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)((uint16_t)0x0000U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_B882F;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xF98BU, 0x0000U); /* far_f98b_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_B882F:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b7f7_08cb @ B7F7:08CB (phys 0xB883B, 347B, 58 insns)
 * @address B7F7:08CB (phys 0xB883B, 347 bytes, 58 insns)
 * @ghidra char * FUN_b000_883b(undefined2 param_1,char *param_2,undefined1 *param_3);
 * @calls common_sprintf_b(F8BE:0025), meas_find_table_index(B7F7:033D)
 */
uint16_t meas_ui_b7f7_08cb(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x00E2U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x74U), (uint8_t)(B0_AL(cpu)));
    b0_misc_op(cpu, "cwde ");
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0xE2U), (uint8_t)(B0_AL(cpu)));
    b0_misc_op(cpu, "cwde ");
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    b0_misc_op(cpu, "cwde ");
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    b0_far_call(cpu, 0xB7F7U, 0x033DU); /* meas_find_table_index */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_B886F;
    goto L_B898A;
L_B886F:
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xD42U)));
    cpu->di = (uint16_t)(cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xD68U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xD66U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1266U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xD42U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xD74U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x013DU));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x000FU);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_B88AD;
    goto L_B8977;
L_B88AD:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x946U))); return cpu->ax;
L_B8977:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1279U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_B898A:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b7f7_0a26 @ B7F7:0A26 (phys 0xB8996, 389B, 146 insns)
 * @address B7F7:0A26 (phys 0xB8996, 389 bytes, 146 insns)
 * @ghidra undefined1 *FUN_b000_8996(undefined2 param_1,undefined1 *param_2,undefined1 *param_3,int param_4,int param_5);
 * @calls common_sprintf_b(F8BE:0025), common_trampoline_b1_aae8_0009(EEB5:0000), menu_sto_c006_0e4e(C006:0E4E)
 */
uint16_t meas_ui_b7f7_0a26(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0074U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x74U), (uint8_t)(B0_AL(cpu)));
    b0_misc_op(cpu, "cwde ");
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    b0_misc_op(cpu, "cwde ");
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    b0_far_call(cpu, 0xC006U, 0x0E4EU); /* menu_sto_c006_0e4e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_B89C4;
    goto L_B8B0F;
L_B89C4:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B89E7;
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xD58U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xD54U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xD56U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x127BU);
    goto L_B8A05;
L_B89E7:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xD58U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xD54U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xD56U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x127EU);
L_B8A05:
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B8A28;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0xD2EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    goto L_B8A31;
L_B8A28:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x03E7U);
    b0_push(cpu, cpu->ax);
L_B8A31:
    cpu->ax = (uint16_t)((uint16_t)0x0015U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000FU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_B8A4D;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_B8A61;
L_B8A4D:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)), (uint16_t)0x00CEU);
    if (B0_ZF(cpu)) goto L_B8A61;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)), (uint16_t)0x00CFU);
    if (B0_ZF(cpu)) goto L_B8A61;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B8A81;
L_B8A61:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xD58U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xD54U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xD56U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x14U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x12U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1281U);
    goto L_B8B00;
L_B8A81:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xD58U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xD54U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xD56U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x12U)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x14U))));
    if (!B0_ZF(cpu)) goto L_B8AB2;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1284U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    goto L_B8B0F;
L_B8AB2:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B8ADE;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0xD2EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x74U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    goto L_B8AE7;
L_B8ADE:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x74U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
L_B8AE7:
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0015U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x74U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1286U);
L_B8B00:
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
L_B8B0F:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b7f7_0bab @ B7F7:0BAB (phys 0xB8B1B, 102B, 37 insns)
 * @address B7F7:0BAB (phys 0xB8B1B, 102 bytes, 37 insns)
 * @ghidra bool FUN_b000_8b1b(undefined2 param_1,int param_2);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_b7f7_0bab(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0xD32U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x28U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2AU)));
    (void)b0_sub16(cpu, cpu->dx, b0_rd16(cpu->cs, (uint16_t)(0xD3CU)));
    if (!B0_ZF(cpu)) goto L_B8B49;
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0xD3AU)));
    if (!B0_ZF(cpu)) goto L_B8B49;
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xD64U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xD62U)));
    cpu->ax = (uint16_t)((uint16_t)0x03E7U);
    b0_push(cpu, cpu->ax);
    goto L_B8B5A;
L_B8B49:
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xD64U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xD62U)));
    { uint16_t _ea = (uint16_t)(0xD2EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
L_B8B5A:
    cpu->ax = (uint16_t)((uint16_t)0x0011U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000FU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0xD62U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    if (!B0_ZF(cpu)) goto L_B8B7B;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B8B7D;
L_B8B7B:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B8B7D:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b7f7_0c11 @ B7F7:0C11 (phys 0xB8B81, 129B, 54 insns)
 * @address B7F7:0C11 (phys 0xB8B81, 129 bytes, 54 insns)
 * @ghidra void FUN_b000_8b81(void);
 * @calls common_sprintf_b(F8BE:0025)
 */
uint16_t meas_ui_b7f7_0c11(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x00DCU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B8B96;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1289U);
    goto L_B8B9A;
L_B8B96:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1292U);
L_B8B9A:
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6EU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(0xD32U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x28U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2AU)));
    (void)b0_sub16(cpu, cpu->dx, b0_rd16(cpu->cs, (uint16_t)(0xD3CU)));
    if (!B0_ZF(cpu)) goto L_B8BC7;
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0xD3AU)));
    if (!B0_ZF(cpu)) goto L_B8BC7;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x129BU);
    goto L_B8BCB;
L_B8BC7:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x12A3U);
L_B8BCB:
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xDCU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xDCU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6EU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x12B0U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xD4AU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xD48U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b7f7_0c92 @ B7F7:0C92 (phys 0xB8C02, 156B, 39 insns)
 * @address B7F7:0C92 (phys 0xB8C02, 156 bytes, 39 insns)
 * @ghidra void FUN_b000_8c02(undefined2 param_1,undefined2 param_2);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t meas_ui_b7f7_0c92(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0024U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x24U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U)));
    cpu->bx = (uint16_t)((uint16_t)0x0CC6U);
    cpu->cx = (uint16_t)((uint16_t)0x0008U);
L_B8C2B:
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(cpu->bx)));
    if ((--cpu->cx, cpu->cx != 0U && !B0_ZF(cpu))) goto L_B8C2B;
    if (!B0_ZF(cpu)) goto L_B8C7B;
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x10U))); return cpu->ax;
L_B8C7B:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0047U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)((uint16_t)0x00D7U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b7f7_12f0 @ B7F7:12F0 (phys 0xB9260, 26B, 14 insns)
 * @address B7F7:12F0 (phys 0xB9260, 26 bytes, 14 insns)
 * @ghidra bool FUN_b000_9260(void);
 * @calls far_fad2_0c28(FAD2:0C28)
 */
uint16_t meas_ui_b7f7_12f0(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_far_call(cpu, 0xFAD2U, 0x0C28U); /* far_fad2_0c28 */
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0005U);
    if (!B0_ZF(cpu)) goto L_B9274;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B9276;
L_B9274:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B9276:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b7f7_130a @ B7F7:130A (phys 0xB927A, 314B, 17 insns)
 * @address B7F7:130A (phys 0xB927A, 314 bytes, 17 insns)
 * @ghidra uint * FUN_b000_927a(undefined2 param_1,uint *param_2,undefined2 param_3,undefined2 param_4,undefined2 param_5,int param_6,int param_7);
 */
uint16_t meas_ui_b7f7_130a(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0007U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_B928D;
    goto L_B93AE;
L_B928D:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x36U))); return cpu->ax;
L_B93AE:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b7f7_1444 @ B7F7:1444 (phys 0xB93B4, 241B, 15 insns)
 * @address B7F7:1444 (phys 0xB93B4, 241 bytes, 15 insns)
 * @ghidra undefined4 FUN_b000_93b4(undefined2 param_1,uint param_2,undefined2 param_3,undefined2 param_4,undefined2 param_5,undefined2 param_6);
 */
uint16_t meas_ui_b7f7_1444(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0007U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_B93C4;
    goto L_B94A1;
L_B93C4:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x16DU))); return cpu->ax;
L_B94A1:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b7f7_1535 @ B7F7:1535 (phys 0xB94A5, 189B, 82 insns)
 * @address B7F7:1535 (phys 0xB94A5, 189 bytes, 82 insns)
 * @ghidra void FUN_b000_94a5(void);
 * @calls common_sprintf_a(F8BE:0000), common_sprintf_b(F8BE:0025), common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_b7f7_1535(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x00E0U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xDEU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0013U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xDEU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_B9519;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0580U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6EU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE0U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0014U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0x306U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xE0U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0583U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xDCU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    goto L_B9530;
L_B9519:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x058EU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6EU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0xDCU), (uint8_t)((uint8_t)0x00U));
L_B9530:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xDCU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6EU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x05B0U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x05A7U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0592U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x32CU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x32AU)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0018U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b98b_0000 @ B98B:0000 (phys 0xB98B0, 241B, 16 insns)
 * @address B98B:0000 (phys 0xB98B0, 241 bytes, 16 insns)
 * @ghidra int FUN_b000_98b0(undefined2 param_1,uint *param_2);
 */
uint16_t meas_ui_b98b_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0007U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_B98C0;
    goto L_B999B;
L_B98C0:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x19U))); return cpu->ax;
L_B999B:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b98b_00f1 @ B98B:00F1 (phys 0xB99A1, 90B, 17 insns)
 * @address B98B:00F1 (phys 0xB99A1, 90 bytes, 17 insns)
 * @ghidra byte * FUN_b000_99a1(undefined2 param_1,int param_2);
 */
uint16_t meas_ui_b98b_00f1(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x0004U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0004U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_B99F5;
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x10DU))); return cpu->ax;
L_B99F5:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b98b_014b @ B98B:014B (phys 0xB99FB, 25B, 15 insns)
 * @address B98B:014B (phys 0xB99FB, 25 bytes, 15 insns)
 * @ghidra void FUN_b000_99fb(void);
 * @calls meas_ui_b98b_00f1(B98B:00F1)
 */
uint16_t meas_ui_b98b_014b(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xB98BU, 0x00F1U); /* meas_ui_b98b_00f1 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b98b_0164 @ B98B:0164 (phys 0xB9A14, 221B, 59 insns)
 * @address B98B:0164 (phys 0xB9A14, 221 bytes, 59 insns)
 * @ghidra byte * FUN_b000_9a14(undefined2 param_1,uint param_2);
 * @calls common_sprintf_b(F8BE:0025)
 */
uint16_t meas_ui_b98b_0164(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0038U));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    B0_SET_LO(cpu->cx, (uint8_t)0x03U);
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x294U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x296U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    B0_SET_LO(cpu->cx, (uint8_t)0x03U);
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x298U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x29AU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    cpu->si = (uint16_t)((uint16_t)(cpu->bp - 0x1CU));
    b0_push(cpu, cpu->ss);
    cpu->es = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x34U), (uint16_t)(cpu->si));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x32U), (uint16_t)(cpu->es));
    cpu->di = (uint16_t)((uint16_t)(cpu->bp - 0x30U));
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x38U), (uint16_t)(cpu->di));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x36U), (uint16_t)(cpu->ds));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    b0_misc_op(cpu, "cwde ");
    b0_wr8(cpu->es, (uint16_t)(cpu->si), (uint8_t)(B0_AL(cpu)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0005U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_B9ABC;
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x1C9U))); return cpu->ax;
L_B9ABC:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x36U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x38U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x32U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x34U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0678U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x27EU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x27CU)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0018U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b98b_0241 @ B98B:0241 (phys 0xB9AF1, 26B, 14 insns)
 * @address B98B:0241 (phys 0xB9AF1, 26 bytes, 14 insns)
 * @ghidra bool FUN_b000_9af1(void);
 * @calls far_fad2_0c28(FAD2:0C28)
 */
uint16_t meas_ui_b98b_0241(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_far_call(cpu, 0xFAD2U, 0x0C28U); /* far_fad2_0c28 */
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0006U);
    if (!B0_ZF(cpu)) goto L_B9B05;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_B9B07;
L_B9B05:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_B9B07:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b9fd_0000 @ B9FD:0000 (phys 0xB9FD0, 707B, 181 insns)
 * @address B9FD:0000 (phys 0xB9FD0, 707 bytes, 181 insns)
 * @ghidra uint * FUN_b000_9fd0(byte *param_1,undefined4 param_2,undefined4 param_3,uint *param_4,undefined2 param_5);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_b9fd_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0014U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0xC38U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0xC3CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_BA00D;
    goto L_BA26D;
L_BA00D:
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC42U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC40U)));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC46U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC44U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC4AU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC48U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0xC48U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->si)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xC72U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xC74U)));
    { uint16_t _ea = (uint16_t)(0xC4CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0xC44U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_BA090;
    goto L_BA25B;
L_BA090:
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC52U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC50U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC56U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC54U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    cpu->ax = (uint16_t)((uint16_t)0x000FU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_BA0CA:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    cpu->ax = (uint16_t)((uint16_t)0x000EU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_BA0EB;
    goto L_BA1E5;
L_BA0EB:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_BA0CA;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_BA12C;
    goto L_BA1DF;
L_BA12C:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x165U))); return cpu->ax;
L_BA1DF:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)))));
    goto L_BA0CA;
L_BA1E5:
    { uint16_t _ea = (uint16_t)(0xC40U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if (B0_ZF(cpu)) goto L_BA1F6;
    cpu->cx = (uint16_t)((uint16_t)0x0004U);
    goto L_BA1F8;
L_BA1F6:
    cpu->cx = (uint16_t)(b0_sub16(cpu, cpu->cx, cpu->cx));
L_BA1F8:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_BA203;
    cpu->si = (uint16_t)((uint16_t)0x0010U);
    goto L_BA205;
L_BA203:
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_BA205:
    { uint16_t _ea = (uint16_t)(0xC44U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_BA216;
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    goto L_BA218;
L_BA216:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_BA218:
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU))));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->si));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->cx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    (void)b0_sub8(cpu, b0_rd8(cpu->cs, (uint16_t)(cpu->di + 0xC87U)), (uint8_t)0x00U);
    if (B0_ZF(cpu)) goto L_BA23E;
    { uint16_t _ea = (uint16_t)(0xC38U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_BA23E;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_BA240;
L_BA23E:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_BA240:
    { uint16_t _ea = (uint16_t)(0xC5EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->cs, (uint16_t)(cpu->di + 0xC86U)));
    b0_misc_op(cpu, "cwde ");
    { uint16_t _ea = (uint16_t)(0xC62U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    goto L_BA28A;
L_BA25B:
    { uint16_t _ea = (uint16_t)(0xC40U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0xC54U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    goto L_BA0CA;
L_BA26D:
    { uint16_t _ea = (uint16_t)(0xC40U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xC72U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xC74U)));
    { uint16_t _ea = (uint16_t)(0xC4CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
L_BA28A:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b9fd_02c3 @ B9FD:02C3 (phys 0xBA293, 94B, 18 insns)
 * @address B9FD:02C3 (phys 0xBA293, 94 bytes, 18 insns)
 * @ghidra byte * FUN_b000_a293(byte *param_1,byte *param_2,undefined2 param_3,uint param_4,byte *param_5,byte *param_6,uint param_7,undefined2 param_8,byte *param_9,byte *param_10,int param_11,byte *param_12,byte *param_13,byte *param_14,char param_15,byte *param_16,byte *param_17,char param_18,byte *param_19);
 */
uint16_t meas_ui_b9fd_02c3(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0xC40U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_BA2E8;
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x2DDU))); return cpu->ax;
L_BA2E8:
    cpu->ax = (uint16_t)((uint16_t)0x1069U);
    b0_push(cpu, cpu->cs);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b9fd_0321 @ B9FD:0321 (phys 0xBA2F1, 38B, 18 insns)
 * @address B9FD:0321 (phys 0xBA2F1, 38 bytes, 18 insns)
 * @ghidra undefined2 FUN_b000_a2f1(void);
 */
uint16_t meas_ui_b9fd_0321(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0xC38U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_BA30C;
    { uint16_t _ea = (uint16_t)(0xC40U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if (B0_ZF(cpu)) goto L_BA311;
L_BA30C:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_BA313;
L_BA311:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_BA313:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b9fd_0347 @ B9FD:0347 (phys 0xBA317, 38B, 18 insns)
 * @address B9FD:0347 (phys 0xBA317, 38 bytes, 18 insns)
 * @ghidra undefined2 FUN_b000_a317(void);
 */
uint16_t meas_ui_b9fd_0347(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0xC38U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_BA337;
    { uint16_t _ea = (uint16_t)(0xC40U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if (!B0_ZF(cpu)) goto L_BA337;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_BA339;
L_BA337:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_BA339:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b9fd_036d @ B9FD:036D (phys 0xBA33D, 87B, 35 insns)
 * @address B9FD:036D (phys 0xBA33D, 87 bytes, 35 insns)
 * @ghidra void FUN_b000_a33d(undefined2 param_1,int param_2);
 * @calls common_fpu_push_double(F9CA:0011), common_sprintf_a(F8BE:0000), common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_b9fd_036d(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001FU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_fpu_op(cpu, "fld qword ptr [bp - 8]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xC7CU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xC7AU)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1083U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC68U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC66U)));
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0014U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b9fd_03c4 @ B9FD:03C4 (phys 0xBA394, 32B, 16 insns)
 * @address B9FD:03C4 (phys 0xBA394, 32 bytes, 16 insns)
 * @ghidra void FUN_b000_a394(void);
 * @calls touch_ui_cdcc_0ef8(CDCC:0EF8)
 */
uint16_t meas_ui_b9fd_03c4(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_BA3A4;
    cpu->ax = (uint16_t)((uint16_t)0x0026U);
    goto L_BA3A7;
L_BA3A4:
    cpu->ax = (uint16_t)((uint16_t)0x0027U);
L_BA3A7:
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0EF8U); /* touch_ui_cdcc_0ef8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b9fd_03e4 @ B9FD:03E4 (phys 0xBA3B4, 37B, 17 insns)
 * @address B9FD:03E4 (phys 0xBA3B4, 37 bytes, 17 insns)
 * @ghidra void FUN_b000_a3b4(void);
 * @calls touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t meas_ui_b9fd_03e4(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0034U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)((uint16_t)0x0026U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b9fd_0409 @ B9FD:0409 (phys 0xBA3D9, 115B, 50 insns)
 * @address B9FD:0409 (phys 0xBA3D9, 115 bytes, 50 insns)
 * @ghidra void FUN_b000_a3d9(undefined2 param_1,int param_2);
 * @calls common_sprintf_a(F8BE:0000), common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_b9fd_0409(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0016U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xC66U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xC68U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001FU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)));
    b0_misc_op(cpu, "cdq ");
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x10BCU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xC7CU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xC7AU)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x10A2U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b9fd_047c @ B9FD:047C (phys 0xBA44C, 112B, 46 insns)
 * @address B9FD:047C (phys 0xBA44C, 112 bytes, 46 insns)
 * @ghidra undefined2 FUN_b000_a44c(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_b9fd_047c(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0xC38U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_BA4B4;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_BA485;
L_BA480:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_BA4B6;
L_BA485:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0xC38U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0014U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0023U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0800U);
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_BA4B4;
    { uint16_t _ea = (uint16_t)(0xC54U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if (!B0_ZF(cpu)) goto L_BA480;
L_BA4B4:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_BA4B6:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b9fd_04ec @ B9FD:04EC (phys 0xBA4BC, 53B, 26 insns)
 * @address B9FD:04EC (phys 0xBA4BC, 53 bytes, 26 insns)
 * @ghidra bool FUN_b000_a4bc(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_b9fd_04ec(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0xC38U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0003U);
    if (!B0_ZF(cpu)) goto L_BA4E9;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_BA4EB;
L_BA4E9:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_BA4EB:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b9fd_0521 @ B9FD:0521 (phys 0xBA4F1, 252B, 87 insns)
 * @address B9FD:0521 (phys 0xBA4F1, 252 bytes, 87 insns)
 * @ghidra void FUN_b000_a4f1(void);
 * @calls common_sprintf_len(F8BE:004A), common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t meas_ui_b9fd_0521(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0092U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x70U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0xC38U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0xC44U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_BA585;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8EU), (uint16_t)((uint16_t)0x000BU));
    { uint16_t _ea = (uint16_t)(0xC38U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x86U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0xC6AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8CU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xC66U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xC68U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x76U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x74U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0xC4CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x70U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x10C7U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC68U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC66U)));
    b0_far_call(cpu, 0xF8BEU, 0x004AU); /* common_sprintf_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x72U), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x92U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_BA585:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0xC38U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0003U);
    if (!B0_ZF(cpu)) goto L_BA5C1;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8EU), (uint16_t)((uint16_t)0x00A5U));
    { uint16_t _ea = (uint16_t)(0xC38U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x86U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8AU), (uint16_t)((uint16_t)0x0000U));
    goto L_BA5D9;
L_BA5C1:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8EU), (uint16_t)((uint16_t)0x00A5U));
    { uint16_t _ea = (uint16_t)(0xC38U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x86U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8AU), (uint16_t)((uint16_t)0x0003U));
L_BA5D9:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x92U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b9fd_061d @ B9FD:061D (phys 0xBA5ED, 115B, 53 insns)
 * @address B9FD:061D (phys 0xBA5ED, 115 bytes, 53 insns)
 * @ghidra void FUN_b000_a5ed(void);
 * @calls common_sprintf_b(F8BE:0025), common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_b9fd_061d(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0070U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x70U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0xC38U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x70U)), (uint16_t)0x0003U);
    if (!B0_ZF(cpu)) goto L_BA61D;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x10D0U);
    goto L_BA621;
L_BA61D:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x10D3U);
L_BA621:
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x10CDU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6EU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6EU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x10EDU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x10E7U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x10D7U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC70U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC6EU)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0014U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b9fd_0690 @ B9FD:0690 (phys 0xBA660, 51B, 27 insns)
 * @address B9FD:0690 (phys 0xBA660, 51 bytes, 27 insns)
 * @ghidra bool FUN_b000_a660(undefined2 param_1,int param_2);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_b9fd_0690(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000CU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    if (!B0_ZF(cpu)) goto L_BA68B;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_BA68D;
L_BA68B:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_BA68D:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b9fd_06c3 @ B9FD:06C3 (phys 0xBA693, 38B, 18 insns)
 * @address B9FD:06C3 (phys 0xBA693, 38 bytes, 18 insns)
 * @ghidra void FUN_b000_a693(void);
 * @calls touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t meas_ui_b9fd_06c3(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x00C8U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b9fd_06e9 @ B9FD:06E9 (phys 0xBA6B9, 58B, 28 insns)
 * @address B9FD:06E9 (phys 0xBA6B9, 58 bytes, 28 insns)
 * @ghidra undefined2 FUN_b000_a6b9(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_b9fd_06e9(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0xC38U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_BA6EB;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_BA6EB;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_BA6ED;
L_BA6EB:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_BA6ED:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b9fd_0723 @ B9FD:0723 (phys 0xBA6F3, 154B, 56 insns)
 * @address B9FD:0723 (phys 0xBA6F3, 154 bytes, 56 insns)
 * @ghidra void FUN_b000_a6f3(void);
 * @calls common_sprintf_len(F8BE:004A), common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t meas_ui_b9fd_0723(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0090U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6EU));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0xC38U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0xC44U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_BA787;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8CU), (uint16_t)((uint16_t)0x000BU));
    { uint16_t _ea = (uint16_t)(0xC38U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x84U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0xC6AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8AU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xC66U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xC68U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x74U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x72U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0xC4CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6EU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x10F8U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC68U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC66U)));
    b0_far_call(cpu, 0xF8BEU, 0x004AU); /* common_sprintf_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x70U), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x90U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_BA787:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b9fd_07bd @ B9FD:07BD (phys 0xBA78D, 189B, 65 insns)
 * @address B9FD:07BD (phys 0xBA78D, 189 bytes, 65 insns)
 * @ghidra undefined2 FUN_b000_a78d(undefined2 param_1,int param_2);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0ff4(CDCC:0FF4)
 */
uint16_t meas_ui_b9fd_07bd(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC5CU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xC58U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xC5AU)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_BA842;
    b0_far_call(cpu, 0xCDCCU, 0x0FF4U); /* touch_ui_cdcc_0ff4 */
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_BA842;
    { uint16_t _ea = (uint16_t)(0xC5EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_BA7F1;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC5CU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xC58U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xC5AU)));
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_BA83D;
L_BA7F1:
    { uint16_t _ea = (uint16_t)(0xC62U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_BA842;
    { uint16_t _ea = (uint16_t)(0xC54U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if (B0_ZF(cpu)) goto L_BA83D;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC5CU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xC58U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xC5AU)));
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_BA83D;
    { uint16_t _ea = (uint16_t)(0xC48U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC5CU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xC58U))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    if (!B0_ZF(cpu)) goto L_BA842;
L_BA83D:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_BA844;
L_BA842:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_BA844:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b9fd_087a @ B9FD:087A (phys 0xBA84A, 159B, 57 insns)
 * @address B9FD:087A (phys 0xBA84A, 159 bytes, 57 insns)
 * @ghidra undefined2 FUN_b000_a84a(undefined2 param_1,int param_2);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), far_f98b_0050(F98B:0050)
 */
uint16_t meas_ui_b9fd_087a(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x006EU));
    { uint16_t _ea = (uint16_t)(0xC44U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_BA861;
    goto L_BA8E1;
L_BA861:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6EU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC5CU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xC58U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xC5AU)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC52U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC50U)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6EU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x0050U); /* far_f98b_0050 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (!B0_ZF(cpu)) goto L_BA8E1;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC5CU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xC58U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xC5AU)));
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_BA8DC;
    { uint16_t _ea = (uint16_t)(0xC48U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC5CU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xC58U))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    if (!B0_ZF(cpu)) goto L_BA8E1;
L_BA8DC:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_BA8E3;
L_BA8E1:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_BA8E3:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b9fd_0919 @ B9FD:0919 (phys 0xBA8E9, 87B, 37 insns)
 * @address B9FD:0919 (phys 0xBA8E9, 87 bytes, 37 insns)
 * @ghidra undefined2 FUN_b000_a8e9(undefined2 param_1,undefined2 param_2);
 * @calls common_sprintf_a(F8BE:0000), far_f98b_0050(F98B:0050), meas_ui_b9fd_0a59(B9FD:0A59)
 */
uint16_t meas_ui_b9fd_0919(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0014U));
    { uint16_t _ea = (uint16_t)(0xC44U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_BA938;
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC52U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC50U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xB9FDU, 0x0A59U); /* meas_ui_b9fd_0a59 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x10FEU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x0050U); /* far_f98b_0050 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (!B0_ZF(cpu)) goto L_BA938;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_BA93A;
L_BA938:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_BA93A:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b9fd_0970 @ B9FD:0970 (phys 0xBA940, 16B, 10 insns)
 * @address B9FD:0970 (phys 0xBA940, 16 bytes, 10 insns)
 * @ghidra undefined2 FUN_b000_a940(void);
 */
uint16_t meas_ui_b9fd_0970(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0xC3CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b9fd_0980 @ B9FD:0980 (phys 0xBA950, 82B, 28 insns)
 * @address B9FD:0980 (phys 0xBA950, 82 bytes, 28 insns)
 * @ghidra undefined4 FUN_b000_a950(undefined2 param_1,int param_2);
 * @calls touch_ui_cdcc_0e05(CDCC:0E05)
 */
uint16_t meas_ui_b9fd_0980(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC5CU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xC58U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xC5AU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xC6EU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xC70U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC70U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC6EU)));
    b0_far_call(cpu, 0xCDCCU, 0x0E05U); /* touch_ui_cdcc_0e05 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b9fd_09d2 @ B9FD:09D2 (phys 0xBA9A2, 91B, 37 insns)
 * @address B9FD:09D2 (phys 0xBA9A2, 91 bytes, 37 insns)
 * @ghidra undefined2 FUN_b000_a9a2(undefined2 param_1,int param_2);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0ff4(CDCC:0FF4)
 */
uint16_t meas_ui_b9fd_09d2(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC5CU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xC58U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xC5AU)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_far_call(cpu, 0xCDCCU, 0x0FF4U); /* touch_ui_cdcc_0ff4 */
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_BA9F5;
    { uint16_t _ea = (uint16_t)(0xC5EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_BA9F5;
    { uint16_t _ea = (uint16_t)(0xC38U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_BA9F5;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_BA9F7;
L_BA9F5:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_BA9F7:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b9fd_0a2d @ B9FD:0A2D (phys 0xBA9FD, 44B, 23 insns)
 * @address B9FD:0A2D (phys 0xBA9FD, 44 bytes, 23 insns)
 * @ghidra undefined2 FUN_b000_a9fd(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_b9fd_0a2d(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0009U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b9fd_0a59 @ B9FD:0A59 (phys 0xBAA29, 46B, 24 insns)
 * @address B9FD:0A59 (phys 0xBAA29, 46 bytes, 24 insns)
 * @ghidra undefined2 FUN_b000_aa29(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_b9fd_0a59(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000EU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b9fd_0a87 @ B9FD:0A87 (phys 0xBAA57, 84B, 36 insns)
 * @address B9FD:0A87 (phys 0xBAA57, 84 bytes, 36 insns)
 * @ghidra void FUN_b000_aa57(undefined2 param_1,undefined2 param_2);
 * @calls common_sprintf_a(F8BE:0000), meas_ui_b9fd_0a59(B9FD:0A59)
 */
uint16_t meas_ui_b9fd_0a87(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0016U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xC66U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xC68U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xB9FDU, 0x0A59U); /* meas_ui_b9fd_0a59 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x110EU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1105U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_b9fd_0adb @ B9FD:0ADB (phys 0xBAAAB, 348B, 113 insns)
 * @address B9FD:0ADB (phys 0xBAAAB, 348 bytes, 113 insns)
 * @ghidra void FUN_b000_aaab(undefined2 param_1,int param_2,undefined2 param_3,undefined2 param_4,int param_5);
 * @calls common_sprintf_b(F8BE:0025), common_sprintf_len(F8BE:004A), common_trampoline_b1_aae8_0009(EEB5:0000), meas_ui_b9fd_0a59(B9FD:0A59), touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t meas_ui_b9fd_0adb(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0094U));
    { uint16_t _ea = (uint16_t)(0xC4CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x94U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x92U), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x90U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0xC38U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_BAAEB;
    goto L_BAB75;
L_BAAEB:
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC52U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC50U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC5CU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xC58U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xC5AU)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0xC54U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if (!B0_ZF(cpu)) goto L_BAB98;
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC4AU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC48U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC5CU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xC58U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xC5AU)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0xC48U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->si)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xC72U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xC74U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x94U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x92U), (uint16_t)(cpu->dx));
    goto L_BAB98;
L_BAB75:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xB9FDU, 0x0A59U); /* meas_ui_b9fd_0a59 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1119U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC52U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC50U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_BAB98:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x000BU));
    { uint16_t _ea = (uint16_t)(0xC38U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0xC6AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xC66U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xC68U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x92U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x94U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC52U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC50U)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x90U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1120U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC68U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xC66U)));
    b0_far_call(cpu, 0xF8BEU, 0x004AU); /* common_sprintf_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0014U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bb1f_0000 @ BB1F:0000 (phys 0xBB1F0, 59B, 19 insns)
 * @address BB1F:0000 (phys 0xBB1F0, 59 bytes, 19 insns)
 * @ghidra void FUN_b000_b1f0(void);
 */
uint16_t meas_ui_bb1f_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x868U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x86CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x870U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0x874U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0xFFFFU));
    { uint16_t _ea = (uint16_t)(0x878U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)((uint16_t)0x0000U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bb1f_003b @ BB1F:003B (phys 0xBB22B, 69B, 28 insns)
 * @address BB1F:003B (phys 0xBB22B, 69 bytes, 28 insns)
 * @ghidra void FUN_b000_b22b(undefined2 param_1,undefined2 param_2,undefined2 param_3);
 * @calls far_fad2_023f(FAD2:023F), meas_ui_bb1f_00cb(BB1F:00CB), meas_ui_bb1f_00f6(BB1F:00F6)
 */
uint16_t meas_ui_bb1f_003b(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    { uint16_t _ea = (uint16_t)(0x878U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xFAD2U, 0x023FU); /* far_fad2_023f */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    { uint16_t _ea = (uint16_t)(0x878U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_BB265;
    b0_far_call(cpu, 0xBB1FU, 0x00F6U); /* meas_ui_bb1f_00f6 */
    goto L_BB26A;
L_BB265:
    b0_far_call(cpu, 0xBB1FU, 0x00CBU); /* meas_ui_bb1f_00cb */
L_BB26A:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bb1f_0080 @ BB1F:0080 (phys 0xBB270, 75B, 28 insns)
 * @address BB1F:0080 (phys 0xBB270, 75 bytes, 28 insns)
 * @ghidra void FUN_b000_b270(void);
 * @calls far_fad2_01fd(FAD2:01FD), far_fad2_028d(FAD2:028D), meas_ui_bb1f_00cb(BB1F:00CB)
 */
uint16_t meas_ui_bb1f_0080(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x878U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xFAD2U, 0x01FDU); /* far_fad2_01fd */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->dx));
    if (B0_ZF(cpu)) goto L_BB2B0;
    { uint16_t _ea = (uint16_t)(0x878U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xFAD2U, 0x028DU); /* far_fad2_028d */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x878U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
L_BB2B0:
    b0_far_call(cpu, 0xBB1FU, 0x00CBU); /* meas_ui_bb1f_00cb */
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bb1f_00cb @ BB1F:00CB (phys 0xBB2BB, 43B, 18 insns)
 * @address BB1F:00CB (phys 0xBB2BB, 43 bytes, 18 insns)
 * @ghidra void FUN_b000_b2bb(void);
 * @calls far_fad2_06e9(FAD2:06E9), meas_ui_bb1f_00f6(BB1F:00F6)
 */
uint16_t meas_ui_bb1f_00cb(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x878U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x874U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xFAD2U, 0x06E9U); /* far_fad2_06e9 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_BB2E2;
    b0_far_call(cpu, 0xBB1FU, 0x00F6U); /* meas_ui_bb1f_00f6 */
L_BB2E2:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bb1f_00f6 @ BB1F:00F6 (phys 0xBB2E6, 119B, 47 insns)
 * @address BB1F:00F6 (phys 0xBB2E6, 119 bytes, 47 insns)
 * @ghidra void FUN_b000_b2e6(void);
 * @calls common_ipc_send_msg(F2EB:029D), common_str_copy(F98B:00A0), far_fad2_030b(FAD2:030B)
 */
uint16_t meas_ui_bb1f_00f6(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x007AU));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x87AU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x878U)));
    b0_far_call(cpu, 0xFAD2U, 0x030BU); /* far_fad2_030b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x7AU), (uint16_t)((uint16_t)0xF000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x78U), (uint16_t)((uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x007AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x7AU));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x87CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xF2EBU, 0x029DU); /* common_ipc_send_msg */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x78U), (uint16_t)((uint16_t)0x0001U));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x09B0U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6EU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x007AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x7AU));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x87CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xF2EBU, 0x029DU); /* common_ipc_send_msg */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bb1f_016d @ BB1F:016D (phys 0xBB35D, 162B, 63 insns)
 * @address BB1F:016D (phys 0xBB35D, 162 bytes, 63 insns)
 * @ghidra void FUN_b000_b35d(void);
 * @calls common_sprintf_b(F8BE:0025), common_str_len(F98B:00E6), far_fad2_010c(FAD2:010C), touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t meas_ui_bb1f_016d(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x00FEU));
    cpu->ax = (uint16_t)((uint16_t)0x006DU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x90U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x878U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xFAD2U, 0x010CU); /* far_fad2_010c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0x880U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->si)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x884U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x886U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x90U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E78U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xFEU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x000BU));
    { uint16_t _ea = (uint16_t)(0x874U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x870U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xFEU));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xFEU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x00E6U); /* common_str_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bb1f_020f @ BB1F:020F (phys 0xBB3FF, 202B, 68 insns)
 * @address BB1F:020F (phys 0xBB3FF, 202 bytes, 68 insns)
 * @ghidra void FUN_b000_b3ff(void);
 * @calls channel_selector_build_groups(CEF6:0EAC), common_trampoline_b1_aae8_0009(EEB5:0000), far_fad2_01bb(FAD2:01BB), meas_ui_bb1f_00cb(BB1F:00CB), meas_ui_bb1f_00f6(BB1F:00F6)
 */
uint16_t meas_ui_bb1f_020f(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x006DU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCEF6U, 0x0EACU); /* channel_selector_build_groups */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x86CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_BB45B;
    { uint16_t _ea = (uint16_t)(0x880U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x874U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0xFFFFU));
L_BB42D:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0009U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_BB454;
    { uint16_t _ea = (uint16_t)(0x868U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_BB454:
    b0_far_call(cpu, 0xBB1FU, 0x00CBU); /* meas_ui_bb1f_00cb */
    goto L_BB4C3;
L_BB45B:
    { uint16_t _ea = (uint16_t)(0x888U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x874U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x882U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x880U)));
    { uint16_t _ea = (uint16_t)(0x888U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0x874U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->si)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x88CU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x88EU)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x87AU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x878U)));
    b0_far_call(cpu, 0xFAD2U, 0x01BBU); /* far_fad2_01bb */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_BB4BE;
    goto L_BB42D;
L_BB4BE:
    b0_far_call(cpu, 0xBB1FU, 0x00F6U); /* meas_ui_bb1f_00f6 */
L_BB4C3:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bb1f_02d9 @ BB1F:02D9 (phys 0xBB4C9, 27B, 12 insns)
 * @address BB1F:02D9 (phys 0xBB4C9, 27 bytes, 12 insns)
 * @ghidra void FUN_b000_b4c9(void);
 * @calls far_fad2_030b(FAD2:030B)
 */
uint16_t meas_ui_bb1f_02d9(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x87AU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x878U)));
    b0_far_call(cpu, 0xFAD2U, 0x030BU); /* far_fad2_030b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bb1f_02f4 @ BB1F:02F4 (phys 0xBB4E4, 64B, 26 insns)
 * @address BB1F:02F4 (phys 0xBB4E4, 64 bytes, 26 insns)
 * @ghidra undefined2 FUN_b000_b4e4(undefined2 param_1,int param_2);
 * @calls far_fad2_02cf(FAD2:02CF)
 */
uint16_t meas_ui_bb1f_02f4(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x890U)));
    cpu->di = (uint16_t)(cpu->ax);
    (void)b0_sub16(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x8AAU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_BB51E;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x890U)));
    cpu->di = (uint16_t)(cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x8A8U)));
    b0_far_call(cpu, 0xFAD2U, 0x02CFU); /* far_fad2_02cf */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_BB51E;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_BB520;
L_BB51E:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_BB520:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bb1f_0334 @ BB1F:0334 (phys 0xBB524, 47B, 18 insns)
 * @address BB1F:0334 (phys 0xBB524, 47 bytes, 18 insns)
 * @ghidra void FUN_b000_b524(undefined2 param_1,int param_2);
 * @calls far_fad2_02cf(FAD2:02CF)
 */
uint16_t meas_ui_bb1f_0334(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x892U)));
    cpu->di = (uint16_t)(cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x98AU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x892U)));
    cpu->di = (uint16_t)(cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x984U)));
    b0_far_call(cpu, 0xFAD2U, 0x02CFU); /* far_fad2_02cf */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bb1f_0363 @ BB1F:0363 (phys 0xBB553, 81B, 37 insns)
 * @address BB1F:0363 (phys 0xBB553, 81 bytes, 37 insns)
 * @ghidra undefined2 FUN_b000_b553(undefined2 param_1,int param_2);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), far_fad2_02cf(FAD2:02CF)
 */
uint16_t meas_ui_bb1f_0363(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x868U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_BB574;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x000BU);
L_BB569:
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xFAD2U, 0x02CFU); /* far_fad2_02cf */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_BB59E;
L_BB574:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000EU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0001U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_BB59C;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    goto L_BB569;
L_BB59C:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_BB59E:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bb1f_03b4 @ BB1F:03B4 (phys 0xBB5A4, 24B, 14 insns)
 * @address BB1F:03B4 (phys 0xBB5A4, 24 bytes, 14 insns)
 * @ghidra void FUN_b000_b5a4(void);
 * @calls far_fad2_02cf(FAD2:02CF)
 */
uint16_t meas_ui_bb1f_03b4(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0009U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xFAD2U, 0x02CFU); /* far_fad2_02cf */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bb1f_03cc @ BB1F:03CC (phys 0xBB5BC, 24B, 14 insns)
 * @address BB1F:03CC (phys 0xBB5BC, 24 bytes, 14 insns)
 * @ghidra void FUN_b000_b5bc(void);
 * @calls far_fad2_02cf(FAD2:02CF)
 */
uint16_t meas_ui_bb1f_03cc(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xFAD2U, 0x02CFU); /* far_fad2_02cf */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bb1f_03e4 @ BB1F:03E4 (phys 0xBB5D4, 24B, 14 insns)
 * @address BB1F:03E4 (phys 0xBB5D4, 24 bytes, 14 insns)
 * @ghidra void FUN_b000_b5d4(void);
 * @calls far_fad2_02cf(FAD2:02CF)
 */
uint16_t meas_ui_bb1f_03e4(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xFAD2U, 0x02CFU); /* far_fad2_02cf */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bb1f_03fc @ BB1F:03FC (phys 0xBB5EC, 24B, 14 insns)
 * @address BB1F:03FC (phys 0xBB5EC, 24 bytes, 14 insns)
 * @ghidra void FUN_b000_b5ec(void);
 * @calls far_fad2_02cf(FAD2:02CF)
 */
uint16_t meas_ui_bb1f_03fc(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xFAD2U, 0x02CFU); /* far_fad2_02cf */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bb1f_0414 @ BB1F:0414 (phys 0xBB604, 49B, 26 insns)
 * @address BB1F:0414 (phys 0xBB604, 49 bytes, 26 insns)
 * @ghidra bool FUN_b000_b604(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_bb1f_0414(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0009U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0001U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_BB62D;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_BB62F;
L_BB62D:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_BB62F:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bb1f_0445 @ BB1F:0445 (phys 0xBB635, 28B, 15 insns)
 * @address BB1F:0445 (phys 0xBB635, 28 bytes, 15 insns)
 * @ghidra bool FUN_b000_b635(undefined2 param_1,int param_2);
 */
uint16_t meas_ui_bb1f_0445(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x868U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    if (!B0_ZF(cpu)) goto L_BB64B;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_BB64D;
L_BB64B:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_BB64D:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bb1f_0461 @ BB1F:0461 (phys 0xBB651, 12B, 9 insns)
 * @address BB1F:0461 (phys 0xBB651, 12 bytes, 9 insns)
 * @ghidra undefined2 FUN_b000_b651(void);
 */
uint16_t meas_ui_bb1f_0461(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bb1f_046d @ BB1F:046D (phys 0xBB65D, 12B, 9 insns)
 * @address BB1F:046D (phys 0xBB65D, 12 bytes, 9 insns)
 * @ghidra undefined2 FUN_b000_b65d(void);
 */
uint16_t meas_ui_bb1f_046d(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bb1f_0479 @ BB1F:0479 (phys 0xBB669, 62B, 32 insns)
 * @address BB1F:0479 (phys 0xBB669, 62 bytes, 32 insns)
 * @ghidra undefined2 FUN_b000_b669(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_bb1f_0479(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x868U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_BB686;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    goto L_BB691;
L_BB686:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
L_BB691:
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0009U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bb1f_04b7 @ BB1F:04B7 (phys 0xBB6A7, 101B, 34 insns)
 * @address BB1F:04B7 (phys 0xBB6A7, 101 bytes, 34 insns)
 * @ghidra undefined4 FUN_b000_b6a7(void);
 * @calls common_str_copy(F98B:00A0), far_fad2_010c(FAD2:010C)
 */
uint16_t meas_ui_bb1f_04b7(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x894U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x28U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2AU)));
    (void)b0_sub16(cpu, cpu->dx, b0_rd16(cpu->cs, (uint16_t)(0x89AU)));
    if (!B0_ZF(cpu)) goto L_BB6E7;
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x898U)));
    if (!B0_ZF(cpu)) goto L_BB6E7;
    cpu->ax = (uint16_t)((uint16_t)0x006DU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x89EU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x89CU)));
    { uint16_t _ea = (uint16_t)(0x878U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xFAD2U, 0x010CU); /* far_fad2_010c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    goto L_BB6FE;
L_BB6E7:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E7EU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x89EU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x89CU)));
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_BB6FE:
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x89CU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x89EU)));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bb1f_051c @ BB1F:051C (phys 0xBB70C, 52B, 20 insns)
 * @address BB1F:051C (phys 0xBB70C, 52 bytes, 20 insns)
 * @ghidra void FUN_b000_b70c(undefined2 param_1,int param_2);
 * @calls common_sprintf_b(F8BE:0025)
 */
uint16_t meas_ui_bb1f_051c(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x890U)));
    cpu->di = (uint16_t)(cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x8A2U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x8A0U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E7FU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x89EU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x89CU)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bb1f_0550 @ BB1F:0550 (phys 0xBB740, 29B, 13 insns)
 * @address BB1F:0550 (phys 0xBB740, 29 bytes, 13 insns)
 * @ghidra undefined4 FUN_b000_b740(undefined2 param_1,int param_2);
 */
uint16_t meas_ui_bb1f_0550(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x892U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x980U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x982U)));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bb1f_056d @ BB1F:056D (phys 0xBB75D, 137B, 60 insns)
 * @address BB1F:056D (phys 0xBB75D, 137 bytes, 60 insns)
 * @ghidra void FUN_b000_b75d(undefined2 param_1,int param_2);
 * @calls common_sprintf_b(F8BE:0025), common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_bb1f_056d(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0070U));
    { uint16_t _ea = (uint16_t)(0x868U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_BB786;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x70U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    goto L_BB7C1;
L_BB786:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000EU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0001U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_BB7AF;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E84U);
    goto L_BB7B6;
L_BB7AF:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E8DU);
L_BB7B6:
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x70U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
L_BB7C1:
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x70U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E95U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x89EU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x89CU)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bb1f_05f6 @ BB1F:05F6 (phys 0xBB7E6, 96B, 35 insns)
 * @address BB1F:05F6 (phys 0xBB7E6, 96 bytes, 35 insns)
 * @ghidra void FUN_b000_b7e6(undefined2 param_1,int param_2);
 * @calls common_str_copy(F98B:00A0), meas_ui_bb1f_003b(BB1F:003B)
 */
uint16_t meas_ui_bb1f_05f6(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0019U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x890U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x8A8U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x19U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x890U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x8ACU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x17U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x890U)));
    cpu->di = (uint16_t)(cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x8A6U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x8A4U)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xFU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x19U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xBB1FU, 0x003BU); /* meas_ui_bb1f_003b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bb1f_0656 @ BB1F:0656 (phys 0xBB846, 100B, 37 insns)
 * @address BB1F:0656 (phys 0xBB846, 100 bytes, 37 insns)
 * @ghidra void FUN_b000_b846(undefined2 param_1,int param_2);
 * @calls meas_ui_bb1f_003b(BB1F:003B), ui_strlcpy(CDCC:0000)
 */
uint16_t meas_ui_bb1f_0656(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0019U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x892U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x984U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x19U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x892U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x98AU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x17U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x892U)));
    cpu->di = (uint16_t)(cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x988U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x986U)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xFU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0000U); /* ui_strlcpy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x19U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xBB1FU, 0x003BU); /* meas_ui_bb1f_003b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bb1f_06ba @ BB1F:06BA (phys 0xBB8AA, 63B, 29 insns)
 * @address BB1F:06BA (phys 0xBB8AA, 63 bytes, 29 insns)
 * @ghidra void FUN_b000_b8aa(undefined2 param_1,undefined2 param_2);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_bb1f_06ba(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0009U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_BB8D9;
    { uint16_t _ea = (uint16_t)(0x868U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    goto L_BB8E3;
L_BB8D9:
    { uint16_t _ea = (uint16_t)(0x868U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
L_BB8E3:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bb1f_06f9 @ BB1F:06F9 (phys 0xBB8E9, 123B, 53 insns)
 * @address BB1F:06F9 (phys 0xBB8E9, 123 bytes, 53 insns)
 * @ghidra void FUN_b000_b8e9(undefined2 param_1,int param_2);
 * @calls common_sprintf_b(F8BE:0025), common_trampoline_b1_aae8_0009(EEB5:0000), meas_ui_bb1f_003b(BB1F:003B)
 */
uint16_t meas_ui_bb1f_06f9(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0019U));
    { uint16_t _ea = (uint16_t)(0x868U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_BB91D;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x19U), (uint16_t)((uint16_t)0x000BU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x17U), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xFU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    goto L_BB94E;
L_BB91D:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x19U), (uint16_t)((uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x17U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000EU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x17U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E9BU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xFU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
L_BB94E:
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x19U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xBB1FU, 0x003BU); /* meas_ui_bb1f_003b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bb1f_0774 @ BB1F:0774 (phys 0xBB964, 52B, 21 insns)
 * @address BB1F:0774 (phys 0xBB964, 52 bytes, 21 insns)
 * @ghidra void FUN_b000_b964(void);
 * @calls meas_ui_bb1f_016d(BB1F:016D), touch_ui_cdcc_0109(CDCC:0109), touch_ui_cdcc_0f47(CDCC:0F47)
 */
uint16_t meas_ui_bb1f_0774(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x86CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_BB98F;
    b0_far_call(cpu, 0xCDCCU, 0x0F47U); /* touch_ui_cdcc_0f47 */
    { uint16_t _ea = (uint16_t)(0x874U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_BB98F;
    cpu->ax = (uint16_t)((uint16_t)0x0039U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0109U); /* touch_ui_cdcc_0109 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_BB98F:
    b0_far_call(cpu, 0xBB1FU, 0x016DU); /* meas_ui_bb1f_016d */
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bb1f_07a8 @ BB1F:07A8 (phys 0xBB998, 59B, 27 insns)
 * @address BB1F:07A8 (phys 0xBB998, 59 bytes, 27 insns)
 * @ghidra void FUN_b000_b998(void);
 * @calls meas_ui_bb1f_003b(BB1F:003B), ui_strlcpy(CDCC:0000)
 */
uint16_t meas_ui_bb1f_07a8(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0019U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x19U), (uint16_t)((uint16_t)0x0009U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x17U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0EA1U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xFU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0000U); /* ui_strlcpy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x19U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xBB1FU, 0x003BU); /* meas_ui_bb1f_003b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bb1f_07e3 @ BB1F:07E3 (phys 0xBB9D3, 59B, 27 insns)
 * @address BB1F:07E3 (phys 0xBB9D3, 59 bytes, 27 insns)
 * @ghidra void FUN_b000_b9d3(void);
 * @calls meas_ui_bb1f_003b(BB1F:003B), ui_strlcpy(CDCC:0000)
 */
uint16_t meas_ui_bb1f_07e3(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0019U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x19U), (uint16_t)((uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x17U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0EA3U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xFU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0000U); /* ui_strlcpy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x19U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xBB1FU, 0x003BU); /* meas_ui_bb1f_003b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bb1f_081e @ BB1F:081E (phys 0xBBA0E, 59B, 27 insns)
 * @address BB1F:081E (phys 0xBBA0E, 59 bytes, 27 insns)
 * @ghidra void FUN_b000_ba0e(void);
 * @calls meas_ui_bb1f_003b(BB1F:003B), ui_strlcpy(CDCC:0000)
 */
uint16_t meas_ui_bb1f_081e(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0019U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x19U), (uint16_t)((uint16_t)0x000CU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x17U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0EA5U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xFU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0000U); /* ui_strlcpy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x19U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xBB1FU, 0x003BU); /* meas_ui_bb1f_003b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bb1f_0859 @ BB1F:0859 (phys 0xBBA49, 14B, 9 insns)
 * @address BB1F:0859 (phys 0xBBA49, 14 bytes, 9 insns)
 * @ghidra void FUN_b000_ba49(void);
 * @calls meas_ui_bb1f_0080(BB1F:0080)
 */
uint16_t meas_ui_bb1f_0859(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_far_call(cpu, 0xBB1FU, 0x0080U); /* meas_ui_bb1f_0080 */
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bc14_0000 @ BC14:0000 (phys 0xBC140, 37B, 17 insns)
 * @address BC14:0000 (phys 0xBC140, 37 bytes, 17 insns)
 * @ghidra void FUN_b000_c140(void);
 * @calls far_fad2_033f(FAD2:033F)
 */
uint16_t meas_ui_bc14_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0092U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0000U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xFAD2U, 0x033FU); /* far_fad2_033f */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bc14_0025 @ BC14:0025 (phys 0xBC165, 22B, 13 insns)
 * @address BC14:0025 (phys 0xBC165, 22 bytes, 13 insns)
 * @ghidra bool FUN_b000_c165(undefined2 param_1,int param_2);
 */
uint16_t meas_ui_bc14_0025(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_BC175;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_BC177;
L_BC175:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_BC177:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bc14_003b @ BC14:003B (phys 0xBC17B, 53B, 26 insns)
 * @address BC14:003B (phys 0xBC17B, 53 bytes, 26 insns)
 * @ghidra bool FUN_b000_c17b(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_bc14_003b(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x4D4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0011U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000FU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_BC1A8;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_BC1AA;
L_BC1A8:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_BC1AA:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bc14_0070 @ BC14:0070 (phys 0xBC1B0, 65B, 30 insns)
 * @address BC14:0070 (phys 0xBC1B0, 65 bytes, 30 insns)
 * @ghidra undefined2 FUN_b000_c1b0(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_bc14_0070(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x4D4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (!B0_ZF(cpu)) goto L_BC1C6;
L_BC1C2:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    goto L_BC1EB;
L_BC1C6:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x4D4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_BC1C2;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
L_BC1EB:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bc14_00b1 @ BC14:00B1 (phys 0xBC1F1, 25B, 14 insns)
 * @address BC14:00B1 (phys 0xBC1F1, 25 bytes, 14 insns)
 * @ghidra void FUN_b000_c1f1(void);
 * @calls meas_can_toggle_on_trace(BC14:00FC)
 */
uint16_t meas_ui_bc14_00b1(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x04E2U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xBC14U, 0x00FCU); /* meas_can_toggle_on_trace */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bc14_00ca @ BC14:00CA (phys 0xBC20A, 25B, 14 insns)
 * @address BC14:00CA (phys 0xBC20A, 25 bytes, 14 insns)
 * @ghidra void FUN_b000_c20a(void);
 * @calls meas_can_toggle_on_trace(BC14:00FC)
 */
uint16_t meas_ui_bc14_00ca(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x04F0U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xBC14U, 0x00FCU); /* meas_can_toggle_on_trace */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bc14_00e3 @ BC14:00E3 (phys 0xBC223, 25B, 14 insns)
 * @address BC14:00E3 (phys 0xBC223, 25 bytes, 14 insns)
 * @ghidra void FUN_b000_c223(void);
 * @calls meas_can_toggle_on_trace(BC14:00FC)
 */
uint16_t meas_ui_bc14_00e3(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x04FEU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xBC14U, 0x00FCU); /* meas_can_toggle_on_trace */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bc14_0193 @ BC14:0193 (phys 0xBC2D3, 25B, 14 insns)
 * @address BC14:0193 (phys 0xBC2D3, 25 bytes, 14 insns)
 * @ghidra void FUN_b000_c2d3(void);
 * @calls meas_ui_bc14_01de(BC14:01DE)
 */
uint16_t meas_ui_bc14_0193(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x04E2U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xBC14U, 0x01DEU); /* meas_ui_bc14_01de */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bc14_01ac @ BC14:01AC (phys 0xBC2EC, 25B, 14 insns)
 * @address BC14:01AC (phys 0xBC2EC, 25 bytes, 14 insns)
 * @ghidra void FUN_b000_c2ec(void);
 * @calls meas_ui_bc14_01de(BC14:01DE)
 */
uint16_t meas_ui_bc14_01ac(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x04F0U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xBC14U, 0x01DEU); /* meas_ui_bc14_01de */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bc14_01c5 @ BC14:01C5 (phys 0xBC305, 25B, 14 insns)
 * @address BC14:01C5 (phys 0xBC305, 25 bytes, 14 insns)
 * @ghidra void FUN_b000_c305(void);
 * @calls meas_ui_bc14_01de(BC14:01DE)
 */
uint16_t meas_ui_bc14_01c5(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x04FEU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xBC14U, 0x01DEU); /* meas_ui_bc14_01de */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bc14_01de @ BC14:01DE (phys 0xBC31E, 71B, 34 insns)
 * @address BC14:01DE (phys 0xBC31E, 71 bytes, 34 insns)
 * @ghidra undefined2 FUN_b000_c31e(undefined2 param_1,int param_2,int param_3,undefined2 param_4);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_bc14_01de(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (!B0_ZF(cpu)) goto L_BC33A;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    goto L_BC35F;
L_BC33A:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
L_BC35F:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bc14_0225 @ BC14:0225 (phys 0xBC365, 12B, 9 insns)
 * @address BC14:0225 (phys 0xBC365, 12 bytes, 9 insns)
 * @ghidra undefined2 FUN_b000_c365(void);
 */
uint16_t meas_ui_bc14_0225(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0007U);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bc14_0231 @ BC14:0231 (phys 0xBC371, 12B, 9 insns)
 * @address BC14:0231 (phys 0xBC371, 12 bytes, 9 insns)
 * @ghidra undefined2 FUN_b000_c371(void);
 */
uint16_t meas_ui_bc14_0231(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0007U);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bc14_023d @ BC14:023D (phys 0xBC37D, 12B, 9 insns)
 * @address BC14:023D (phys 0xBC37D, 12 bytes, 9 insns)
 * @ghidra undefined2 FUN_b000_c37d(void);
 */
uint16_t meas_ui_bc14_023d(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bc14_0249 @ BC14:0249 (phys 0xBC389, 179B, 65 insns)
 * @address BC14:0249 (phys 0xBC389, 179 bytes, 65 insns)
 * @ghidra void FUN_b000_c389(undefined2 param_1,int param_2,int param_3,undefined2 param_4);
 * @calls common_sprintf_b(F8BE:0025), meas_find_table_index(B7F7:033D)
 */
uint16_t meas_ui_bc14_0249(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (!B0_ZF(cpu)) goto L_BC3BA;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0814U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x4DAU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x4D8U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    goto L_BC436;
L_BC3BA:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xB7F7U, 0x033DU); /* meas_find_table_index */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_BC41A;
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x4E0U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x4DCU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x4DEU)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x4E0U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x4DCU))));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0815U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x4DAU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x4D8U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    goto L_BC436;
L_BC41A:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0826U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0820U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x4DAU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x4D8U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
L_BC436:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bc14_02fc @ BC14:02FC (phys 0xBC43C, 25B, 14 insns)
 * @address BC14:02FC (phys 0xBC43C, 25 bytes, 14 insns)
 * @ghidra void FUN_b000_c43c(void);
 * @calls meas_ui_bc14_0249(BC14:0249)
 */
uint16_t meas_ui_bc14_02fc(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x04E2U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xBC14U, 0x0249U); /* meas_ui_bc14_0249 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bc14_0315 @ BC14:0315 (phys 0xBC455, 25B, 14 insns)
 * @address BC14:0315 (phys 0xBC455, 25 bytes, 14 insns)
 * @ghidra void FUN_b000_c455(void);
 * @calls meas_ui_bc14_0249(BC14:0249)
 */
uint16_t meas_ui_bc14_0315(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x04F0U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xBC14U, 0x0249U); /* meas_ui_bc14_0249 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bc14_032e @ BC14:032E (phys 0xBC46E, 25B, 14 insns)
 * @address BC14:032E (phys 0xBC46E, 25 bytes, 14 insns)
 * @ghidra void FUN_b000_c46e(void);
 * @calls meas_ui_bc14_0249(BC14:0249)
 */
uint16_t meas_ui_bc14_032e(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x04FEU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xBC14U, 0x0249U); /* meas_ui_bc14_0249 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bc14_0347 @ BC14:0347 (phys 0xBC487, 101B, 51 insns)
 * @address BC14:0347 (phys 0xBC487, 101 bytes, 51 insns)
 * @ghidra void FUN_b000_c487(void);
 * @calls common_sprintf_b(F8BE:0025), common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_bc14_0347(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x002CU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_BC4C0;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x084AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0843U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0838U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0828U);
    goto L_BC4D3;
L_BC4C0:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0871U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x086AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x085FU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x084FU);
L_BC4D3:
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x4DAU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x4D8U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0014U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bc14_03ac @ BC14:03AC (phys 0xBC4EC, 110B, 46 insns)
 * @address BC14:03AC (phys 0xBC4EC, 110 bytes, 46 insns)
 * @ghidra void FUN_b000_c4ec(undefined2 param_1,int param_2,int param_3,undefined2 param_4);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t meas_ui_bc14_03ac(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0024U));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_BC554;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_BC532;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)((uint16_t)0x0044U));
    goto L_BC537;
L_BC532:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)((uint16_t)0x0043U));
L_BC537:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x24U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_BC554:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bc14_041a @ BC14:041A (phys 0xBC55A, 25B, 14 insns)
 * @address BC14:041A (phys 0xBC55A, 25 bytes, 14 insns)
 * @ghidra void FUN_b000_c55a(void);
 * @calls meas_ui_bc14_03ac(BC14:03AC)
 */
uint16_t meas_ui_bc14_041a(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x04E2U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xBC14U, 0x03ACU); /* meas_ui_bc14_03ac */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bc14_0433 @ BC14:0433 (phys 0xBC573, 25B, 14 insns)
 * @address BC14:0433 (phys 0xBC573, 25 bytes, 14 insns)
 * @ghidra void FUN_b000_c573(void);
 * @calls meas_ui_bc14_03ac(BC14:03AC)
 */
uint16_t meas_ui_bc14_0433(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x04F0U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xBC14U, 0x03ACU); /* meas_ui_bc14_03ac */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bc14_044c @ BC14:044C (phys 0xBC58C, 25B, 14 insns)
 * @address BC14:044C (phys 0xBC58C, 25 bytes, 14 insns)
 * @ghidra void FUN_b000_c58c(void);
 * @calls meas_ui_bc14_03ac(BC14:03AC)
 */
uint16_t meas_ui_bc14_044c(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x04FEU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xBC14U, 0x03ACU); /* meas_ui_bc14_03ac */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bc14_0465 @ BC14:0465 (phys 0xBC5A5, 74B, 32 insns)
 * @address BC14:0465 (phys 0xBC5A5, 74 bytes, 32 insns)
 * @ghidra void FUN_b000_c5a5(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t meas_ui_bc14_0465(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0024U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x015DU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x24U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x002CU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_BC5D7;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0001U));
    goto L_BC5DC;
L_BC5D7:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0000U));
L_BC5DC:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bc14_04af @ BC14:04AF (phys 0xBC5EF, 37B, 17 insns)
 * @address BC14:04AF (phys 0xBC5EF, 37 bytes, 17 insns)
 * @ghidra void FUN_b000_c5ef(void);
 * @calls touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t meas_ui_bc14_04af(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0044U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)((uint16_t)0xFFFEU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bc14_0900 @ BC14:0900 (phys 0xBCA40, 54B, 27 insns)
 * @address BC14:0900 (phys 0xBCA40, 54 bytes, 27 insns)
 * @ghidra undefined1 FUN_b000_ca40(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_bc14_0900(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0001U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000BU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_BCA6D;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    goto L_BCA70;
L_BCA6D:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
L_BCA70:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bc14_0936 @ BC14:0936 (phys 0xBCA76, 110B, 48 insns)
 * @address BC14:0936 (phys 0xBCA76, 110 bytes, 48 insns)
 * @ghidra undefined2 FUN_b000_ca76(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), meas_get_nth_active_id(B7F7:02BC)
 */
uint16_t meas_ui_bc14_0936(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xB7F7U, 0x02BCU); /* meas_get_nth_active_id */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_BCADB;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0023U);
    if (!B0_ZF(cpu)) goto L_BCAD6;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    if (!B0_ZF(cpu)) goto L_BCAD6;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_BCAD8;
L_BCAD6:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_BCAD8:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
L_BCADB:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bc14_09a4 @ BC14:09A4 (phys 0xBCAE4, 81B, 39 insns)
 * @address BC14:09A4 (phys 0xBCAE4, 81 bytes, 39 insns)
 * @ghidra void FUN_b000_cae4(void);
 * @calls common_sprintf_b(F8BE:0025), common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_bc14_09a4(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000BU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_BCB0E;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0471U);
    goto L_BCB12;
L_BCB0E:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0474U);
L_BCB12:
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0470U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x045CU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2D8U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2D6U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bc14_09f5 @ BC14:09F5 (phys 0xBCB35, 212B, 85 insns)
 * @address BC14:09F5 (phys 0xBCB35, 212 bytes, 85 insns)
 * @ghidra void FUN_b000_cb35(void);
 * @calls common_fpu_push_double(F9CA:0011), common_sprintf_b(F8BE:0025), common_sprintf_len(F8BE:004A), far_eeb5_0174(EEB5:0174), meas_get_nth_active_id(B7F7:02BC), meas_ui_b7f7_08cb(B7F7:08CB)
 */
uint16_t meas_ui_bc14_09f5(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0156U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x156U), (uint8_t)(B0_AL(cpu)));
    b0_misc_op(cpu, "cwde ");
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0xE8U), (uint8_t)(B0_AL(cpu)));
    b0_misc_op(cpu, "cwde ");
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x7AU), (uint8_t)(B0_AL(cpu)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xB7F7U, 0x02BCU); /* meas_get_nth_active_id */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (!B0_ZF(cpu)) goto L_BCB63;
    goto L_BCBEC;
L_BCB63:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xCU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    { uint16_t _ea = (uint16_t)(0x2DAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xEEB5U, 0x0174U); /* far_eeb5_0174 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x156U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE8U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xB7F7U, 0x08CBU); /* meas_ui_b7f7_08cb */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x156U));
    b0_push(cpu, cpu->ax);
    b0_fpu_op(cpu, "fld qword ptr [bp - 0xc]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0478U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x7AU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x004AU); /* common_sprintf_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0014U));
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0xE8U)), (uint8_t)0x00U);
    if (B0_ZF(cpu)) goto L_BCBE6;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x7AU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x048EU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE8U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x047EU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2D8U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2D6U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0014U));
    goto L_BCC03;
L_BCBE6:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0492U);
    goto L_BCBF0;
L_BCBEC:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0494U);
L_BCBF0:
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2D8U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2D6U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_BCC03:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bc14_0ac9 @ BC14:0AC9 (phys 0xBCC09, 53B, 25 insns)
 * @address BC14:0AC9 (phys 0xBCC09, 53 bytes, 25 insns)
 * @ghidra undefined2 FUN_b000_cc09(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_bc14_0ac9(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x2DAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_BCC35;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0012U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000FU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_BCC35:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bc14_0afe @ BC14:0AFE (phys 0xBCC3E, 101B, 42 insns)
 * @address BC14:0AFE (phys 0xBCC3E, 101 bytes, 42 insns)
 * @ghidra void FUN_b000_cc3e(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t meas_ui_bc14_0afe(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0024U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000BU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)((uint16_t)0x0046U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_BCC6E;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_BCC70;
L_BCC6E:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_BCC70:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x24U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_BCC9D;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)((uint16_t)0x0034U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0002U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x24U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_BCC9D:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bc14_0b63 @ BC14:0B63 (phys 0xBCCA3, 37B, 17 insns)
 * @address BC14:0B63 (phys 0xBCCA3, 37 bytes, 17 insns)
 * @ghidra void FUN_b000_cca3(void);
 * @calls touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t meas_ui_bc14_0b63(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x004AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)((uint16_t)0xFFFEU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bc14_0b88 @ BC14:0B88 (phys 0xBCCC8, 77B, 30 insns)
 * @address BC14:0B88 (phys 0xBCCC8, 77 bytes, 30 insns)
 * @ghidra void FUN_b000_ccc8(void);
 * @calls meas_get_nth_active_id(B7F7:02BC), touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t meas_ui_bc14_0b88(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0024U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xB7F7U, 0x02BCU); /* meas_get_nth_active_id */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_BCD0F;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)((uint16_t)0x004AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x24U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)((uint16_t)0x0034U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0023U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x24U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_BCD0F:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bcf4_0000 @ BCF4:0000 (phys 0xBCF40, 1833B, 80 insns)
 * @address BCF4:0000 (phys 0xBCF40, 1833 bytes, 80 insns)
 * @calls common_sprintf_b(F8BE:0025), common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_bcf4_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x023AU));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x150U), (uint8_t)(B0_AL(cpu)));
    b0_misc_op(cpu, "cwde ");
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0xE2U), (uint8_t)(B0_AL(cpu)));
    b0_misc_op(cpu, "cwde ");
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x74U), (uint8_t)(B0_AL(cpu)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x004DU);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_BCF7A;
    goto L_BD5EA;
L_BCF7A:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x43U))); return cpu->ax;
L_BD5EA:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x267DU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x74U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_BD626;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE2U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x74U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x267FU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x16EEU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x16ECU)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    goto L_BD663;
L_BD626:
    { uint16_t _ea = (uint16_t)(0x16F0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if (!B0_ZF(cpu)) goto L_BD63E;
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x16F6U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x16F4U)));
    goto L_BD642;
L_BD63E:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
L_BD642:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x269DU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x74U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x268AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x16EEU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x16ECU)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0014U));
L_BD663:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bcf4_0729 @ BCF4:0729 (phys 0xBD669, 54B, 24 insns)
 * @address BCF4:0729 (phys 0xBD669, 54 bytes, 24 insns)
 * @ghidra undefined2 FUN_b000_d669(undefined2 param_1,int param_2);
 * @calls far_fad2_0c28(FAD2:0C28), touch_ui_cdcc_0222(CDCC:0222)
 */
uint16_t meas_ui_bcf4_0729(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_far_call(cpu, 0xFAD2U, 0x0C28U); /* far_fad2_0c28 */
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if (B0_ZF(cpu)) goto L_BD683;
L_BD678:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_BD699;
L_BD67E:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_BD69B;
L_BD683:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0222U); /* touch_ui_cdcc_0222 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_BD678;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_BD67E;
L_BD699:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_BD69B:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bcf4_075f @ BCF4:075F (phys 0xBD69F, 42B, 20 insns)
 * @address BCF4:075F (phys 0xBD69F, 42 bytes, 20 insns)
 * @ghidra undefined2 FUN_b000_d69f(void);
 * @calls far_fad2_0c28(FAD2:0C28), touch_ui_cdcc_0222(CDCC:0222)
 */
uint16_t meas_ui_bcf4_075f(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0222U); /* touch_ui_cdcc_0222 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_BD6C3;
    b0_far_call(cpu, 0xFAD2U, 0x0C28U); /* far_fad2_0c28 */
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if (!B0_ZF(cpu)) goto L_BD6C3;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_BD6C5;
L_BD6C3:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_BD6C5:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bcf4_0789 @ BCF4:0789 (phys 0xBD6C9, 106B, 45 insns)
 * @address BCF4:0789 (phys 0xBD6C9, 106 bytes, 45 insns)
 * @ghidra undefined2 FUN_b000_d6c9(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_bcf4_0789(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x16E8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_BD72A;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_BD719;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_BD725;
L_BD719:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0002U);
    if (!B0_ZF(cpu)) goto L_BD72A;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0003U);
    if (!B0_ZF(cpu)) goto L_BD72A;
L_BD725:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0001U));
L_BD72A:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bcf4_07f3 @ BCF4:07F3 (phys 0xBD733, 26B, 14 insns)
 * @address BCF4:07F3 (phys 0xBD733, 26 bytes, 14 insns)
 * @ghidra bool FUN_b000_d733(void);
 */
uint16_t meas_ui_bcf4_07f3(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x16E8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_BD747;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_BD749;
L_BD747:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_BD749:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bcf4_080d @ BCF4:080D (phys 0xBD74D, 53B, 22 insns)
 * @address BCF4:080D (phys 0xBD74D, 53 bytes, 22 insns)
 * @ghidra undefined2 FUN_b000_d74d(undefined2 param_1,int param_2);
 */
uint16_t meas_ui_bcf4_080d(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x16F8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x28U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2AU)));
    (void)b0_sub16(cpu, cpu->dx, b0_rd16(cpu->cs, (uint16_t)(0x16FEU)));
    if (!B0_ZF(cpu)) goto L_BD77C;
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x16FCU)));
    if (!B0_ZF(cpu)) goto L_BD77C;
    { uint16_t _ea = (uint16_t)(0x1700U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    if (!B0_ZF(cpu)) goto L_BD77C;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_BD77E;
L_BD77C:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_BD77E:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bcf4_0842 @ BCF4:0842 (phys 0xBD782, 41B, 18 insns)
 * @address BCF4:0842 (phys 0xBD782, 41 bytes, 18 insns)
 * @ghidra undefined2 FUN_b000_d782(void);
 */
uint16_t meas_ui_bcf4_0842(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x16F8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x28U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2AU)));
    (void)b0_sub16(cpu, cpu->dx, b0_rd16(cpu->cs, (uint16_t)(0x1706U)));
    if (!B0_ZF(cpu)) goto L_BD7A5;
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x1704U)));
    if (!B0_ZF(cpu)) goto L_BD7A5;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_BD7A7;
L_BD7A5:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_BD7A7:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bcf4_086b @ BCF4:086B (phys 0xBD7AB, 19B, 11 insns)
 * @address BCF4:086B (phys 0xBD7AB, 19 bytes, 11 insns)
 * @ghidra void FUN_b000_d7ab(undefined2 param_1,undefined2 param_2);
 */
uint16_t meas_ui_bcf4_086b(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x1700U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bcf4_087e @ BCF4:087E (phys 0xBD7BE, 220B, 63 insns)
 * @address BCF4:087E (phys 0xBD7BE, 220 bytes, 63 insns)
 * @ghidra byte * FUN_b000_d7be(undefined2 param_1,uint param_2);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t meas_ui_bcf4_087e(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x002AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_BD814;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_BD814;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x22U), (uint16_t)((uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x26U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_BD894;
L_BD814:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0002U);
    if (!B0_ZF(cpu)) goto L_BD894;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0003U);
    if (!B0_ZF(cpu)) goto L_BD894;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x16E8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x28U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_BD894;
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x90DU))); return cpu->ax;
L_BD894:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bcf4_095a @ BCF4:095A (phys 0xBD89A, 43B, 20 insns)
 * @address BCF4:095A (phys 0xBD89A, 43 bytes, 20 insns)
 * @ghidra void FUN_b000_d89a(void);
 * @calls touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t meas_ui_bcf4_095a(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0042U));
    { uint16_t _ea = (uint16_t)(0x16E8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bcf4_0985 @ BCF4:0985 (phys 0xBD8C5, 22B, 13 insns)
 * @address BCF4:0985 (phys 0xBD8C5, 22 bytes, 13 insns)
 * @ghidra void FUN_b000_d8c5(void);
 * @calls touch_ui_cdcc_00d3(CDCC:00D3)
 */
uint16_t meas_ui_bcf4_0985(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x00D3U); /* touch_ui_cdcc_00d3 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bcf4_099b @ BCF4:099B (phys 0xBD8DB, 23B, 13 insns)
 * @address BCF4:099B (phys 0xBD8DB, 23 bytes, 13 insns)
 * @ghidra void FUN_b000_d8db(void);
 * @calls meas_ui_bcf4_0000(BCF4:0000)
 */
uint16_t meas_ui_bcf4_099b(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xBCF4U, 0x0000U); /* meas_ui_bcf4_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bcf4_09b2 @ BCF4:09B2 (phys 0xBD8F2, 165B, 59 insns)
 * @address BCF4:09B2 (phys 0xBD8F2, 165 bytes, 59 insns)
 * @ghidra void FUN_b000_d8f2(void);
 * @calls common_sprintf_b(F8BE:0025), touch_ui_cdcc_025d(CDCC:025D), touch_ui_cdcc_031e(CDCC:031E)
 */
uint16_t meas_ui_bcf4_09b2(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x007AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x16ECU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x16EEU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xCU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x025DU); /* touch_ui_cdcc_025d */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_BD955;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x7AU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    b0_far_call(cpu, 0xCDCCU, 0x031EU); /* touch_ui_cdcc_031e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x7AU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x269FU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    goto L_BD991;
L_BD955:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->bx = (uint16_t)((uint16_t)0x0A29U);
    cpu->cx = (uint16_t)((uint16_t)0x0003U);
L_BD95E:
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(cpu->bx)));
    if ((--cpu->cx, cpu->cx != 0U && !B0_ZF(cpu))) goto L_BD95E;
    if (!B0_ZF(cpu)) goto L_BD986;
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x6U))); return cpu->ax;
L_BD986:
    cpu->ax = (uint16_t)((uint16_t)0x26E0U);
    cpu->dx = (uint16_t)(cpu->cs);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
L_BD991:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bcf4_0a57 @ BCF4:0A57 (phys 0xBD997, 284B, 79 insns)
 * @address BCF4:0A57 (phys 0xBD997, 284 bytes, 79 insns)
 * @ghidra ulong FUN_b000_d997(undefined2 param_1,uint param_2,uint *param_3);
 * @calls common_sprintf_b(F8BE:0025), common_trampoline_b1_aae8_0009(EEB5:0000), meas_ui_bcf4_09b2(BCF4:09B2)
 */
uint16_t meas_ui_bcf4_0a57(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x16ECU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x16EEU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x26F0U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->dx);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(0x16E8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_BD9CD;
    goto L_BDAA7;
L_BD9CD:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_BDA09;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_BDA09;
    goto L_BDA9C;
L_BDA09:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0002U);
    if (B0_ZF(cpu)) goto L_BDA12;
    goto L_BDAA7;
L_BDA12:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0003U);
    if (B0_ZF(cpu)) goto L_BDA1B;
    goto L_BDAA7;
L_BDA1B:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x16E8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_BDAA7;
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xB08U))); return cpu->ax;
L_BDA9C:
    b0_far_call(cpu, 0xBCF4U, 0x09B2U); /* meas_ui_bcf4_09b2 */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
L_BDAA7:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bcf4_0b73 @ BCF4:0B73 (phys 0xBDAB3, 105B, 46 insns)
 * @address BCF4:0B73 (phys 0xBDAB3, 105 bytes, 46 insns)
 * @ghidra void FUN_b000_dab3(void);
 * @calls common_sprintf_b(F8BE:0025), touch_ui_cdcc_0a50(CDCC:0A50)
 */
uint16_t meas_ui_bcf4_0b73(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x00DCU));
    { uint16_t _ea = (uint16_t)(0x16E8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x2751U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6EU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x16E8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xDCU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0A50U); /* touch_ui_cdcc_0a50 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xDCU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6EU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x2767U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x16EEU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x16ECU)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bcf4_0bdc @ BCF4:0BDC (phys 0xBDB1C, 181B, 67 insns)
 * @address BCF4:0BDC (phys 0xBDB1C, 181 bytes, 67 insns)
 * @ghidra void FUN_b000_db1c(void);
 * @calls common_sprintf_b(F8BE:0025), touch_ui_cdcc_0a50(CDCC:0A50)
 */
uint16_t meas_ui_bcf4_0bdc(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x00DCU));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0xDCU), (uint8_t)(B0_AL(cpu)));
    b0_misc_op(cpu, "cwde ");
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x6EU), (uint8_t)(B0_AL(cpu)));
    { uint16_t _ea = (uint16_t)(0x16E8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_BDB88;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x16E2U)));
    cpu->di = (uint16_t)(cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x1C1AU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x1C18U)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6EU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x16E2U)));
    cpu->di = (uint16_t)(cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x1C20U)));
    { uint16_t _ea = (uint16_t)(0x16E8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xDCU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0A50U); /* touch_ui_cdcc_0a50 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    goto L_BDBA9;
L_BDB88:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x16E2U)));
    cpu->di = (uint16_t)(cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x1C1EU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x1C1CU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6EU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_BDBA9:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xDCU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6EU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x276CU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x16EEU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x16ECU)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bcf4_0c91 @ BCF4:0C91 (phys 0xBDBD1, 115B, 50 insns)
 * @address BCF4:0C91 (phys 0xBDBD1, 115 bytes, 50 insns)
 * @ghidra void FUN_b000_dbd1(void);
 * @calls common_sprintf_b(F8BE:0025), touch_ui_cdcc_0a50(CDCC:0A50)
 */
uint16_t meas_ui_bcf4_0c91(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x00DCU));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0xDCU), (uint8_t)(B0_AL(cpu)));
    b0_misc_op(cpu, "cwde ");
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x6EU), (uint8_t)(B0_AL(cpu)));
    { uint16_t _ea = (uint16_t)(0x16E8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x2771U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6EU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x16E8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xDCU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0A50U); /* touch_ui_cdcc_0a50 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xDCU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6EU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x2787U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x16EEU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x16ECU)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bcf4_0d04 @ BCF4:0D04 (phys 0xBDC44, 43B, 20 insns)
 * @address BCF4:0D04 (phys 0xBDC44, 43 bytes, 20 insns)
 * @ghidra void FUN_b000_dc44(void);
 * @calls touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t meas_ui_bcf4_0d04(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0066U));
    { uint16_t _ea = (uint16_t)(0x16E8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bcf4_0d2f @ BCF4:0D2F (phys 0xBDC6F, 98B, 45 insns)
 * @address BCF4:0D2F (phys 0xBDC6F, 98 bytes, 45 insns)
 * @ghidra void FUN_b000_dc6f(undefined2 param_1,undefined8 param_2);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t meas_ui_bcf4_0d2f(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0085U));
    { uint16_t _ea = (uint16_t)(0x16F0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(cpu->ax));
    b0_fpu_op(cpu, "fld qword ptr [bp + 0xa]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x12]");
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0018U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0017U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bcf4_0d91 @ BCF4:0D91 (phys 0xBDCD1, 714B, 96 insns)
 * @address BCF4:0D91 (phys 0xBDCD1, 714 bytes, 96 insns)
 * @ghidra undefined1 * FUN_b000_dcd1(undefined2 param_1,int param_2,undefined2 param_3,undefined4 param_4);
 */
uint16_t meas_ui_bcf4_0d91(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000EU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0012U);
    if (!B0_ZF(cpu)) goto L_BDD35;
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x16F4U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x16F6U)));
    { uint16_t _ea = (uint16_t)(0x1708U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x1708U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->es, (uint16_t)(cpu->si), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->es, (uint16_t)(cpu->si)))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x20U));
    { uint16_t _ea = (uint16_t)(0x170CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x1710U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    b0_fpu_op(cpu, "fldz ");
    { uint16_t _ea = (uint16_t)(0x1714U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_fpu_op(cpu, "fstp qword ptr [di]");
    b0_fpu_op(cpu, "fldz ");
    { uint16_t _ea = (uint16_t)(0x1718U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_fpu_op(cpu, "fstp qword ptr [di]");
    { uint16_t _ea = (uint16_t)(0x171CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    goto L_BDF8A;
L_BDD35:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x000EU);
    if (!B0_ZF(cpu)) goto L_BDD5B;
    { uint16_t _ea = (uint16_t)(0x171CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_xor16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0001U)));
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_BDD4E;
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    goto L_BDD51;
L_BDD4E:
    cpu->ax = (uint16_t)((uint16_t)0x002DU);
L_BDD51:
    { uint16_t _ea = (uint16_t)(0x16F4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    goto L_BDF8A;
L_BDD5B:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1722U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x17E0U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1724U)));
    cpu->si = (uint16_t)(cpu->ax);
    { uint16_t _ea = (uint16_t)(0x170CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1720U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, cpu->si));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x18B2U));
    cpu->dx = (uint16_t)(cpu->cs);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0006U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_BDDA7;
    goto L_BDF50;
L_BDDA7:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xE70U))); return cpu->ax;
L_BDF50:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_BDF75;
    { uint16_t _ea = (uint16_t)(0x1710U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->es, (uint16_t)(cpu->si), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->es, (uint16_t)(cpu->si)))));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x1726U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x1728U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
L_BDF75:
    { uint16_t _ea = (uint16_t)(0x1710U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0028U);
    if (!B0_ZF(cpu)) goto L_BDF8A;
    { uint16_t _ea = (uint16_t)(0x170CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0004U));
L_BDF8A:
    { uint16_t _ea = (uint16_t)(0x1708U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bcf4_105b @ BCF4:105B (phys 0xBDF9B, 359B, 134 insns)
 * @address BCF4:105B (phys 0xBDF9B, 359 bytes, 134 insns)
 * @ghidra undefined2 FUN_b000_df9b(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_bcf4_105b(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_BDFA8:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0001U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_BDFB1;
    goto L_BE0F9;
L_BDFB1:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1740U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x173CU))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x173EU)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)((uint16_t)0x0007U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1740U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x173CU))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x173EU)));
    cpu->bx = (uint16_t)(cpu->ax);
    cpu->cx = (uint16_t)(cpu->dx);
    b0_push(cpu, cpu->cx);
    cpu->ax = (uint16_t)(cpu->bx);
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0006U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)((uint16_t)0x0009U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1740U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x173CU))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x173EU)));
    cpu->bx = (uint16_t)(cpu->ax);
    cpu->cx = (uint16_t)(cpu->dx);
    b0_push(cpu, cpu->cx);
    cpu->ax = (uint16_t)(cpu->bx);
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0002U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1740U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x173CU))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x173EU)));
    cpu->bx = (uint16_t)(cpu->ax);
    cpu->cx = (uint16_t)(cpu->dx);
    b0_push(cpu, cpu->cx);
    cpu->ax = (uint16_t)(cpu->bx);
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1740U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x173CU))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x173EU)));
    cpu->bx = (uint16_t)(cpu->ax);
    cpu->cx = (uint16_t)(cpu->dx);
    b0_push(cpu, cpu->cx);
    cpu->ax = (uint16_t)(cpu->bx);
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0010U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_BDFA8;
L_BE0F9:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bcf4_11c2 @ BCF4:11C2 (phys 0xBE102, 21B, 12 insns)
 * @address BCF4:11C2 (phys 0xBE102, 21 bytes, 12 insns)
 * @ghidra void FUN_b000_e102(void);
 * @calls meas_ui_bcf4_0d91(BCF4:0D91)
 */
uint16_t meas_ui_bcf4_11c2(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0012U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xBCF4U, 0x0D91U); /* meas_ui_bcf4_0d91 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bcf4_11d7 @ BCF4:11D7 (phys 0xBE117, 43B, 19 insns)
 * @address BCF4:11D7 (phys 0xBE117, 43 bytes, 19 insns)
 * @ghidra undefined4 FUN_b000_e117(undefined2 param_1,int param_2);
 */
uint16_t meas_ui_bcf4_11d7(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1740U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x173CU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x173EU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x004EU);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_BE13C;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_BE13E;
L_BE13C:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_BE13E:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bcf4_1202 @ BCF4:1202 (phys 0xBE142, 28B, 15 insns)
 * @address BCF4:1202 (phys 0xBE142, 28 bytes, 15 insns)
 * @ghidra bool FUN_b000_e142(undefined2 param_1,int param_2);
 */
uint16_t meas_ui_bcf4_1202(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x16F0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    if (!B0_ZF(cpu)) goto L_BE158;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_BE15A;
L_BE158:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_BE15A:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bcf4_121e @ BCF4:121E (phys 0xBE15E, 31B, 15 insns)
 * @address BCF4:121E (phys 0xBE15E, 31 bytes, 15 insns)
 * @ghidra void FUN_b000_e15e(undefined2 param_1,undefined2 param_2);
 * @calls meas_ui_bcf4_0d91(BCF4:0D91)
 */
uint16_t meas_ui_bcf4_121e(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0012U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xBCF4U, 0x0D91U); /* meas_ui_bcf4_0d91 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x16F0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bcf4_123d @ BCF4:123D (phys 0xBE17D, 24B, 13 insns)
 * @address BCF4:123D (phys 0xBE17D, 24 bytes, 13 insns)
 * @ghidra void FUN_b000_e17d(void);
 * @calls meas_ui_bcf4_0000(BCF4:0000)
 */
uint16_t meas_ui_bcf4_123d(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xBCF4U, 0x0000U); /* meas_ui_bcf4_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bcf4_1255 @ BCF4:1255 (phys 0xBE195, 64B, 25 insns)
 * @address BCF4:1255 (phys 0xBE195, 64 bytes, 25 insns)
 * @ghidra undefined4 FUN_b000_e195(undefined2 param_1,int param_2);
 */
uint16_t meas_ui_bcf4_1255(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1722U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x17E0U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1724U)));
    cpu->si = (uint16_t)(cpu->ax);
    { uint16_t _ea = (uint16_t)(0x170CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1720U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->si));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x18B2U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_BE1CF;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_BE1D1;
L_BE1CF:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_BE1D1:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bcf4_1295 @ BCF4:1295 (phys 0xBE1D5, 12B, 9 insns)
 * @address BCF4:1295 (phys 0xBE1D5, 12 bytes, 9 insns)
 * @ghidra undefined2 FUN_b000_e1d5(void);
 */
uint16_t meas_ui_bcf4_1295(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bcf4_12a1 @ BCF4:12A1 (phys 0xBE1E1, 29B, 13 insns)
 * @address BCF4:12A1 (phys 0xBE1E1, 29 bytes, 13 insns)
 * @ghidra undefined4 FUN_b000_e1e1(undefined2 param_1,int param_2);
 */
uint16_t meas_ui_bcf4_12a1(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1722U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x17DAU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x17DCU)));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bcf4_12be @ BCF4:12BE (phys 0xBE1FE, 35B, 16 insns)
 * @address BCF4:12BE (phys 0xBE1FE, 35 bytes, 16 insns)
 * @ghidra void FUN_b000_e1fe(undefined2 param_1,int param_2);
 * @calls meas_ui_bcf4_0d91(BCF4:0D91)
 */
uint16_t meas_ui_bcf4_12be(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1722U)));
    cpu->di = (uint16_t)(cpu->ax);
    B0_SET_LO(cpu->ax, b0_rd8(cpu->cs, (uint16_t)(cpu->di + 0x17DEU)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xBCF4U, 0x0D91U); /* meas_ui_bcf4_0d91 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bcf4_12e1 @ BCF4:12E1 (phys 0xBE221, 86B, 35 insns)
 * @address BCF4:12E1 (phys 0xBE221, 86 bytes, 35 insns)
 * @ghidra undefined4 FUN_b000_e221(undefined2 param_1,int param_2);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t meas_ui_bcf4_12e1(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x16F0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1740U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x173CU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x173EU)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001BU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1742U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x1758U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    if (!B0_ZF(cpu)) goto L_BE26F;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_BE271;
L_BE26F:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_BE271:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bcf4_1337 @ BCF4:1337 (phys 0xBE277, 88B, 33 insns)
 * @address BCF4:1337 (phys 0xBE277, 88 bytes, 33 insns)
 * @ghidra void FUN_b000_e277(undefined2 param_1,int param_2);
 * @calls far_fad2_0d2e(FAD2:0D2E)
 */
uint16_t meas_ui_bcf4_1337(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1742U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x1758U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    B0_SET_LO(cpu->cx, (uint8_t)0x04U);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x1744U))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x1746U)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x16F0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1740U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x173CU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x173EU)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_far_call(cpu, 0xFAD2U, 0x0D2EU); /* far_fad2_0d2e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bcf4_138f @ BCF4:138F (phys 0xBE2CF, 12B, 9 insns)
 * @address BCF4:138F (phys 0xBE2CF, 12 bytes, 9 insns)
 * @ghidra undefined2 FUN_b000_e2cf(void);
 */
uint16_t meas_ui_bcf4_138f(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bcf4_139b @ BCF4:139B (phys 0xBE2DB, 75B, 30 insns)
 * @address BCF4:139B (phys 0xBE2DB, 75 bytes, 30 insns)
 * @ghidra void FUN_b000_e2db(undefined2 param_1,int param_2);
 * @calls common_sprintf_b(F8BE:0025)
 */
uint16_t meas_ui_bcf4_139b(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    B0_SET_LO(cpu->cx, (uint8_t)0x04U);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x1744U))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x1746U)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1742U)));
    cpu->di = (uint16_t)(cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x1756U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x1754U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x278CU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x174AU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1748U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0014U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bcf4_13e6 @ BCF4:13E6 (phys 0xBE326, 60B, 24 insns)
 * @address BCF4:13E6 (phys 0xBE326, 60 bytes, 24 insns)
 * @ghidra void FUN_b000_e326(undefined2 param_1,int param_2);
 * @calls touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t meas_ui_bcf4_13e6(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0064U));
    { uint16_t _ea = (uint16_t)(0x1700U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1742U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x1758U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bcf4_1422 @ BCF4:1422 (phys 0xBE362, 453B, 41 insns)
 * @address BCF4:1422 (phys 0xBE362, 453 bytes, 41 insns)
 * @ghidra void FUN_b000_e362(undefined2 param_1,int param_2);
 * @calls common_sprintf_b(F8BE:0025)
 */
uint16_t meas_ui_bcf4_1422(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x007EU));
    { uint16_t _ea = (uint16_t)(0x16F0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1740U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x173CU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x173EU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0004U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_BE38D;
    goto L_BE4F0;
L_BE38D:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x1456U))); return cpu->ax;
L_BE4F0:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6EU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x174EU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x174CU)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x27B6U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x174AU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1748U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0014U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief meas_ui_bcf4_15e7 @ BCF4:15E7 (phys 0xBE527, 250B, 29 insns)
 * @address BCF4:15E7 (phys 0xBE527, 250 bytes, 29 insns)
 * @ghidra void FUN_b000_e527(void);
 * @calls common_fatal_panic_vector(FFFF:0005), common_fpu_push_double(F9CA:0011), meas_ui_bcf4_0d2f(BCF4:0D2F)
 */
uint16_t meas_ui_bcf4_15e7(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(0x16F0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1740U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x173CU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x173EU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0004U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_BE552;
    goto L_BE605;
L_BE552:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x161BU))); return cpu->ax;
L_BE605:
    b0_far_call(cpu, 0xFFFFU, 0x0005U); /* common_fatal_panic_vector */
    b0_fpu_op(cpu, "fld qword ptr [bp - 8]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_far_call(cpu, 0xBCF4U, 0x0D2FU); /* meas_ui_bcf4_0d2f */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}
