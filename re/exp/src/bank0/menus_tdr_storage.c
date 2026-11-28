/**
 * @file menus_tdr_storage.c
 * @brief Tektronix 11801 Executive Processor (EXP Bank 0) — TDR/TDT, Window, Storage/Recall & Calibration Menus.
 *
 * Complete C99 reconstruction of TDR/TDT, Window, Storage/Recall (STO/FPS),
 * and Enhanced Accuracy / Calibration Menus in ROM 0xC0060..0xCCFFF
 * (U630/U730). Complements menus_storage_cal.c.
 *
 * Functions reconstructed in this module: 223
 */

#include "bank0_internal.h"

/**
 * @brief menu_sto_c006_0000 @ C006:0000 (phys 0xC0060, 245B, 94 insns)
 * @address C006:0000 (phys 0xC0060, 245 bytes, 94 insns)
 * @ghidra undefined2 FUN_c000_0060(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), far_e93e_07f3(E93E:07F3), far_fad2_0149(FAD2:0149)
 */
uint16_t menu_sto_c006_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0074U));
    { uint16_t _ea = (uint16_t)(0xE86U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0001U));
L_C0076:
    { uint16_t _ea = (uint16_t)(0xE8AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_C0085;
    goto L_C011A;
L_C0085:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x74U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->ax = (uint16_t)(b0_dec16(cpu, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0008U);
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_C00E0;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0xE8EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0011U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000FU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_C00D8;
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x74U)), (uint8_t)0x00U);
    if (B0_ZF(cpu)) goto L_C0114;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->ax = (uint16_t)(b0_dec16(cpu, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xFAD2U, 0x0149U); /* far_fad2_0149 */
    goto L_C00F0;
L_C00D8:
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x74U)), (uint8_t)0x00U);
    if (B0_ZF(cpu)) goto L_C0114;
    goto L_C00F8;
L_C00E0:
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x74U)), (uint8_t)0x00U);
    if (B0_ZF(cpu)) goto L_C0114;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->ax = (uint16_t)(b0_dec16(cpu, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE93EU, 0x07F3U); /* far_e93e_07f3 */
L_C00F0:
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_C0114;
L_C00F8:
    { uint16_t _ea = (uint16_t)(0xE86U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->es, (uint16_t)(cpu->si), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->es, (uint16_t)(cpu->si)))));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xE92U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xE94U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
L_C0114:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)))));
    goto L_C0076;
L_C011A:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0xE8EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0014U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000FU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0xE96U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if (!B0_ZF(cpu)) goto L_C014D;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_C014D;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_C014F;
L_C014D:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_C014F:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c006_00f5 @ C006:00F5 (phys 0xC0155, 54B, 26 insns)
 * @address C006:00F5 (phys 0xC0155, 54 bytes, 26 insns)
 * @ghidra bool FUN_c000_0155(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t menu_sto_c006_00f5(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0xE8EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0014U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000FU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x014CU);
    if (B0_ZF(cpu)) goto L_C0183;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_C0185;
L_C0183:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_C0185:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c006_012b @ C006:012B (phys 0xC018B, 54B, 26 insns)
 * @address C006:012B (phys 0xC018B, 54 bytes, 26 insns)
 * @ghidra bool FUN_c000_018b(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t menu_sto_c006_012b(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0xE8EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0014U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000FU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x014CU);
    if (!B0_ZF(cpu)) goto L_C01B9;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_C01BB;
L_C01B9:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_C01BB:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c006_0161 @ C006:0161 (phys 0xC01C1, 276B, 96 insns)
 * @address C006:0161 (phys 0xC01C1, 276 bytes, 96 insns)
 * @ghidra void FUN_c000_01c1(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), far_fad2_0373(FAD2:0373), meas_find_table_index(B7F7:033D)
 */
uint16_t menu_sto_c006_0161(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_C01CE:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x002EU);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_C01EC;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xE9AU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xE9CU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_C01CE;
L_C01EC:
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xE98U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xE96U)));
    { uint16_t _ea = (uint16_t)(0xE8EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0014U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000FU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0xE96U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (!B0_ZF(cpu)) goto L_C021C;
    goto L_C02B2;
L_C021C:
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xB7F7U, 0x033DU); /* meas_find_table_index */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_C022F;
    goto L_C02B2;
L_C022F:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0xE8EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0011U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000FU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_C026D;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xEA2U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xE9EU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xEA0U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x14U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U)));
    goto L_C0287;
L_C026D:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xEA2U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xE9EU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xEA0U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x12U)));
L_C0287:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
L_C028D:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x6U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_C02B2;
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0002U)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->si)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xE9AU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xE9CU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    goto L_C028D;
L_C02B2:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0001U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0007U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xFAD2U, 0x0373U); /* far_fad2_0373 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c006_0275 @ C006:0275 (phys 0xC02D5, 41B, 22 insns)
 * @address C006:0275 (phys 0xC02D5, 41 bytes, 22 insns)
 * @ghidra void FUN_c000_02d5(void);
 * @calls far_fad2_0373(FAD2:0373)
 */
uint16_t menu_sto_c006_0275(b0_cpu_t *cpu)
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
    cpu->ax = (uint16_t)((uint16_t)0x0007U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xFAD2U, 0x0373U); /* far_fad2_0373 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c006_029e @ C006:029E (phys 0xC02FE, 26B, 13 insns)
 * @address C006:029E (phys 0xC02FE, 26 bytes, 13 insns)
 * @ghidra undefined2 FUN_c000_02fe(undefined2 param_1,int param_2);
 */
uint16_t menu_sto_c006_029e(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xE9AU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xE9CU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c006_02b8 @ C006:02B8 (phys 0xC0318, 305B, 21 insns)
 * @address C006:02B8 (phys 0xC0318, 305 bytes, 21 insns)
 */
uint16_t menu_sto_c006_02b8(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x0012U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0017U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_C0333;
    goto L_C043B;
L_C0333:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x2DCU))); return cpu->ax;
L_C043B:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c006_03e9 @ C006:03E9 (phys 0xC0449, 57B, 27 insns)
 * @address C006:03E9 (phys 0xC0449, 57 bytes, 27 insns)
 * @ghidra bool FUN_c000_0449(undefined2 param_1,undefined2 param_2,int param_3);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t menu_sto_c006_03e9(b0_cpu_t *cpu)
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
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0x0004U);
    if (!B0_ZF(cpu)) goto L_C0479;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_C0479;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    goto L_C047C;
L_C0479:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
L_C047C:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c006_0422 @ C006:0422 (phys 0xC0482, 330B, 22 insns)
 * @address C006:0422 (phys 0xC0482, 330 bytes, 22 insns)
 */
uint16_t menu_sto_c006_0422(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x0009U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0024U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_C04A2;
    goto L_C05BE;
L_C04A2:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x44BU))); return cpu->ax;
L_C05BE:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c006_056c @ C006:056C (phys 0xC05CC, 84B, 37 insns)
 * @address C006:056C (phys 0xC05CC, 84 bytes, 37 insns)
 * @ghidra undefined2 FUN_c000_05cc(undefined2 param_1,int param_2,int param_3);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t menu_sto_c006_056c(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0xE8EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0016U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000FU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0x0004U);
    if (!B0_ZF(cpu)) goto L_C0601;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    if (!B0_ZF(cpu)) goto L_C0618;
L_C05FC:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_C061A;
L_C0601:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xE92U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xE94U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_dec16(cpu, cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    if (B0_ZF(cpu)) goto L_C05FC;
L_C0618:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_C061A:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c006_05c0 @ C006:05C0 (phys 0xC0620, 16B, 10 insns)
 * @address C006:05C0 (phys 0xC0620, 16 bytes, 10 insns)
 * @ghidra undefined2 FUN_c000_0620(void);
 */
uint16_t menu_sto_c006_05c0(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0xEAAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c006_05d0 @ C006:05D0 (phys 0xC0630, 16B, 10 insns)
 * @address C006:05D0 (phys 0xC0630, 16 bytes, 10 insns)
 * @ghidra undefined2 FUN_c000_0630(void);
 */
uint16_t menu_sto_c006_05d0(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0xE86U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c006_05e0 @ C006:05E0 (phys 0xC0640, 227B, 82 insns)
 * @address C006:05E0 (phys 0xC0640, 227 bytes, 82 insns)
 * @ghidra void FUN_c000_0640(void);
 * @calls common_sprintf_b(F8BE:0025), common_trampoline_b1_aae8_0009(EEB5:0000), meas_find_table_index(B7F7:033D)
 */
uint16_t menu_sto_c006_05e0(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x007CU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0xE8EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0014U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000FU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_C06CA;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_far_call(cpu, 0xB7F7U, 0x033DU); /* meas_find_table_index */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_C06CA;
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xEA2U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xE9EU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xEA0U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x18U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xEA2U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xE9EU))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xEA2U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xE9EU))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->dx));
    goto L_C06E0;
L_C06CA:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0014U));
    cpu->ax = (uint16_t)((uint16_t)0x2430U);
    cpu->dx = (uint16_t)(cpu->cs);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->dx));
L_C06E0:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x2435U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x7CU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x7CU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x243BU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xEB0U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xEAEU)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000EU));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c006_06c3 @ C006:06C3 (phys 0xC0723, 153B, 54 insns)
 * @address C006:06C3 (phys 0xC0723, 153 bytes, 54 insns)
 * @ghidra undefined2 FUN_c000_0723(undefined2 param_1,int param_2);
 * @calls common_sprintf_b(F8BE:0025), meas_ui_b7f7_0375(B7F7:0375)
 */
uint16_t menu_sto_c006_06c3(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0070U));
    { uint16_t _ea = (uint16_t)(0xE8EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_C073C;
    cpu->ax = (uint16_t)((uint16_t)0x2440U);
    b0_push(cpu, cpu->cs);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    goto L_C07B6;
L_C073C:
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x70U), (uint8_t)((uint8_t)0x00U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    { uint16_t _ea = (uint16_t)(0xE8EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x70U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xB7F7U, 0x0375U); /* meas_ui_b7f7_0375 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xEA8U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xFE6U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x70U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xEA8U)));
    cpu->di = (uint16_t)(cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xFDCU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xFDAU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xEA8U)));
    cpu->di = (uint16_t)(cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xFD8U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xFD6U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x2443U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xEB0U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xEAEU)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x001AU));
L_C07B6:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c006_075c @ C006:075C (phys 0xC07BC, 198B, 80 insns)
 * @address C006:075C (phys 0xC07BC, 198 bytes, 80 insns)
 * @ghidra void FUN_c000_07bc(undefined2 param_1,int param_2);
 * @calls common_sprintf_b(F8BE:0025), common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t menu_sto_c006_075c(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x00E0U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xEA8U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xFE6U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x72U), (uint8_t)((uint8_t)0x00U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0xE8EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0011U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000FU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_C0803;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x2450U);
    goto L_C0807;
L_C0803:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x2459U);
L_C0807:
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x72U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0003U);
    if (!B0_ZF(cpu)) goto L_C0855;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x72U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x2462U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE0U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE0U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x2477U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xEB0U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xEAEU)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000EU));
    goto L_C087C;
L_C0855:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x72U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x2485U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x247CU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xEB0U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xEAEU)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0014U));
L_C087C:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c006_0822 @ C006:0822 (phys 0xC0882, 292B, 120 insns)
 * @address C006:0822 (phys 0xC0882, 292 bytes, 120 insns)
 * @ghidra void FUN_c000_0882(undefined2 param_1,int param_2);
 * @calls common_sprintf_b(F8BE:0025), common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0a50(CDCC:0A50)
 */
uint16_t menu_sto_c006_0822(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x01BCU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0006U);
    if (!B0_ZF(cpu)) goto L_C08CC;
    cpu->ax = (uint16_t)((uint16_t)0x0014U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0xE8EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x72U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0A50U); /* touch_ui_cdcc_0a50 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x72U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x2497U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xEB0U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xEAEU)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    goto L_C09A0;
L_C08CC:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0xE8EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0016U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000FU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_C090F;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0007U);
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_C090F;
    cpu->ax = (uint16_t)((uint16_t)0x0014U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE0U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0A50U); /* touch_ui_cdcc_0a50 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    goto L_C096A;
L_C090F:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14EU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_C0951;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14EU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x24AFU);
    goto L_C095B;
L_C0951:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14EU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x24B7U);
L_C095B:
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE0U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
L_C096A:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x24C1U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1BCU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE0U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1BCU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x24D2U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xEB0U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xEAEU)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
L_C09A0:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c006_0946 @ C006:0946 (phys 0xC09A6, 355B, 136 insns)
 * @address C006:0946 (phys 0xC09A6, 355 bytes, 136 insns)
 * @ghidra undefined2 FUN_c000_09a6(undefined2 param_1,int param_2,int param_3);
 * @calls common_sprintf_b(F8BE:0025), common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0e05(CDCC:0E05)
 */
uint16_t menu_sto_c006_0946(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x014EU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0x0004U);
    if (!B0_ZF(cpu)) goto L_C0A0C;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_C09F2;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
L_C09D3:
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xEB0U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xEAEU)));
    b0_far_call(cpu, 0xCDCCU, 0x0E05U); /* touch_ui_cdcc_0e05 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xEAEU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xEB0U)));
    goto L_C0B03;
L_C09F2:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x24DDU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xEB0U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xEAEU)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    goto L_C0B03;
L_C0A0C:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xE92U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xE94U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_C0A43;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xE92U))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0008U);
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_C0A43;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xE92U))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_dec16(cpu, cpu->ax));
    b0_push(cpu, cpu->ax);
    goto L_C09D3;
L_C0A43:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x70U));
    b0_push(cpu, cpu->ax);
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xE92U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xE94U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_dec16(cpu, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14EU));
    b0_push(cpu, cpu->ax);
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xE92U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xE94U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_dec16(cpu, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xE92U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xE94U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x24DEU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xDEU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14EU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_C0AC4;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x24E8U);
    goto L_C0AC8;
L_C0AC4:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x24EDU);
L_C0AC8:
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14CU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14CU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x70U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xDEU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x24F4U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xEB0U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xEAEU)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0018U));
L_C0B03:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c006_0aa9 @ C006:0AA9 (phys 0xC0B09, 664B, 27 insns)
 * @address C006:0AA9 (phys 0xC0B09, 664 bytes, 27 insns)
 * @calls touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_c006_0aa9(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0052U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x0009U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0024U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_C0B24;
    goto L_C0D83;
L_C0B24:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xACDU))); return cpu->ax;
L_C0D83:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_C0D9B;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2EU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_C0D9B:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c006_0d41 @ C006:0D41 (phys 0xC0DA1, 69B, 28 insns)
 * @address C006:0D41 (phys 0xC0DA1, 69 bytes, 28 insns)
 * @ghidra void FUN_c000_0da1(undefined2 param_1,int param_2,undefined2 param_3,undefined2 param_4,int param_5);
 * @calls touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_c006_0d41(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0047U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)((uint16_t)0x00D4U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)), (uint16_t)0x0004U);
    if (!B0_ZF(cpu)) goto L_C0DBF;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    goto L_C0DD0;
L_C0DBF:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xE92U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xE94U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
L_C0DD0:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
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
 * @brief menu_sto_c006_0d86 @ C006:0D86 (phys 0xC0DE6, 70B, 29 insns)
 * @address C006:0D86 (phys 0xC0DE6, 70 bytes, 29 insns)
 * @ghidra undefined2 FUN_c000_0de6(undefined2 param_1,int param_2);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t menu_sto_c006_0d86(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xEA8U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xFF2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_C0E23;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000EU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_C0E23:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c006_0dcc @ C006:0DCC (phys 0xC0E2C, 130B, 16 insns)
 * @address C006:0DCC (phys 0xC0E2C, 130 bytes, 16 insns)
 */
uint16_t menu_sto_c006_0dcc(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x0009U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0010U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_C0EA7;
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xDE5U))); return cpu->ax;
L_C0EA7:
    cpu->ax = (uint16_t)((uint16_t)0xFFFFU);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c006_0e4e @ C006:0E4E (phys 0xC0EAE, 56B, 24 insns)
 * @address C006:0E4E (phys 0xC0EAE, 56 bytes, 24 insns)
 * @ghidra int FUN_c000_0eae(undefined2 param_1,int param_2);
 */
uint16_t menu_sto_c006_0e4e(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_C0EB9:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x002EU);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_C0EDD;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xEA8U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xFF0U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    if (!B0_ZF(cpu)) goto L_C0ED8;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    goto L_C0EE0;
L_C0ED8:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_C0EB9;
L_C0EDD:
    cpu->ax = (uint16_t)((uint16_t)0xFFFFU);
L_C0EE0:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c006_2530 @ C006:2530 (phys 0xC2590, 37B, 17 insns)
 * @address C006:2530 (phys 0xC2590, 37 bytes, 17 insns)
 * @ghidra void FUN_c000_2590(void);
 * @calls touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_c006_2530(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0092U));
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
 * @brief menu_sto_c006_2555 @ C006:2555 (phys 0xC25B5, 22B, 13 insns)
 * @address C006:2555 (phys 0xC25B5, 22 bytes, 13 insns)
 * @ghidra bool FUN_c000_25b5(undefined2 param_1,int param_2);
 */
uint16_t menu_sto_c006_2555(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_C25C5;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_C25C7;
L_C25C5:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_C25C7:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c006_256b @ C006:256B (phys 0xC25CB, 88B, 35 insns)
 * @address C006:256B (phys 0xC25CB, 88 bytes, 35 insns)
 * @ghidra bool FUN_c000_25cb(undefined2 param_1,int param_2);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t menu_sto_c006_256b(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x410U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x40EU)));
    cpu->ax = (uint16_t)((uint16_t)0x03E7U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0011U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000FU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0x40EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_C260E;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    (void)b0_sub16(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x42EU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_C261D;
L_C2609:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_C261F;
L_C260E:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    (void)b0_sub16(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x42CU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_C2609;
L_C261D:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_C261F:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c006_25c3 @ C006:25C3 (phys 0xC2623, 243B, 89 insns)
 * @address C006:25C3 (phys 0xC2623, 243 bytes, 89 insns)
 * @ghidra undefined4 FUN_c000_2623(undefined2 param_1,int param_2);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t menu_sto_c006_25c3(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0000U));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x414U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x412U)));
    cpu->ax = (uint16_t)((uint16_t)0x03E7U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0011U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000FU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0x412U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_C2668;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x42EU)));
    goto L_C2674;
L_C2668:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x42CU)));
L_C2674:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x41AU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x416U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x418U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x18U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_C270D;
    { uint16_t _ea = (uint16_t)(0x41CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x03E7U);
    if (B0_ZF(cpu)) goto L_C26A3;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0000U));
    goto L_C270D;
L_C26A3:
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
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x41AU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x416U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x418U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x18U)));
    if (B0_ZF(cpu)) goto L_C2703;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x41AU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x416U))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x18U)));
    if (!B0_ZF(cpu)) goto L_C2708;
L_C2703:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_C270A;
L_C2708:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_C270A:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
L_C270D:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c006_26b6 @ C006:26B6 (phys 0xC2716, 12B, 9 insns)
 * @address C006:26B6 (phys 0xC2716, 12 bytes, 9 insns)
 * @ghidra undefined2 FUN_c000_2716(void);
 */
uint16_t menu_sto_c006_26b6(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x000CU);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c006_26c2 @ C006:26C2 (phys 0xC2722, 188B, 76 insns)
 * @address C006:26C2 (phys 0xC2722, 188 bytes, 76 insns)
 * @ghidra void FUN_c000_2722(undefined2 param_1,int param_2);
 * @calls common_sprintf_b(F8BE:0025), common_trampoline_b1_aae8_0009(EEB5:0000), meas_ui_b7f7_0375(B7F7:0375)
 */
uint16_t menu_sto_c006_26c2(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0070U));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x422U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x420U)));
    cpu->ax = (uint16_t)((uint16_t)0x03E7U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0011U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000FU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0x420U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_C2762;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x42EU)));
    goto L_C276E;
L_C2762:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x42CU)));
L_C276E:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x03E7U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x70U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xB7F7U, 0x0375U); /* meas_ui_b7f7_0375 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0021U);
    if (!B0_ZF(cpu)) goto L_C279E;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x70U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0693U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0688U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0678U);
    goto L_C27C5;
L_C279E:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x70U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x41AU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x416U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x418U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x069AU);
L_C27C5:
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x426U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x424U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0014U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c006_277e @ C006:277E (phys 0xC27DE, 416B, 50 insns)
 * @address C006:277E (phys 0xC27DE, 416 bytes, 50 insns)
 * @ghidra int * FUN_c000_27de(int param_1);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_c006_277e(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x002EU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x0001U));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x42AU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x428U)));
    cpu->ax = (uint16_t)((uint16_t)0x03E7U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0011U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000FU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0x428U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_C2823;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x42EU)));
    goto L_C282F;
L_C2823:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x42CU)));
L_C282F:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x0009U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0022U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_C283D;
    goto L_C2960;
L_C283D:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x2B6U))); return cpu->ax;
L_C2960:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x0000U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_C2978;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2EU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_C2978:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c006_291e @ C006:291E (phys 0xC297E, 32B, 16 insns)
 * @address C006:291E (phys 0xC297E, 32 bytes, 16 insns)
 * @ghidra void FUN_c000_297e(void);
 * @calls touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_c006_291e(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x004CU));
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
 * @brief menu_sto_c006_2c30 @ C006:2C30 (phys 0xC2C90, 238B, 19 insns)
 * @address C006:2C30 (phys 0xC2C90, 238 bytes, 19 insns)
 * @ghidra uint FUN_c000_2c90(undefined2 param_1,uint param_2,undefined2 param_3,undefined2 param_4,undefined2 param_5,undefined2 param_6,undefined2 param_7,undefined2 param_8);
 */
uint16_t menu_sto_c006_2c30(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0007U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_C2CA8;
    goto L_C2D75;
L_C2CA8:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x21U))); return cpu->ax;
L_C2D75:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c006_2d1e @ C006:2D1E (phys 0xC2D7E, 236B, 27 insns)
 * @address C006:2D1E (phys 0xC2D7E, 236 bytes, 27 insns)
 * @ghidra uint FUN_c000_2d7e(undefined2 param_1,uint param_2,undefined2 param_3);
 * @calls touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_c006_2d1e(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0024U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x24U), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x00A0U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0008U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_C2D9B;
    goto L_C2E4C;
L_C2D9B:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x114U))); return cpu->ax;
L_C2E4C:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x24U), (uint16_t)((uint16_t)0x0000U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_C2E64;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_C2E64:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c006_2e0a @ C006:2E0A (phys 0xC2E6A, 313B, 47 insns)
 * @address C006:2E0A (phys 0xC2E6A, 313 bytes, 47 insns)
 * @ghidra undefined4 FUN_c000_2e6a(undefined2 param_1,int param_2);
 * @calls common_sprintf_b(F8BE:0025)
 */
uint16_t menu_sto_c006_2e0a(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0072U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x6EU), (uint8_t)((uint8_t)0x00U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x0005U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_C2E84;
    goto L_C2F50;
L_C2E84:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x1FDU))); return cpu->ax;
L_C2F50:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0621U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6EU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6EU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x72U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x31EU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x31CU)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0623U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x31AU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x318U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0014U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x318U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x31AU)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c337_0000 @ C337:0000 (phys 0xC3370, 21B, 12 insns)
 * @address C337:0000 (phys 0xC3370, 21 bytes, 12 insns)
 * @ghidra void FUN_c000_3370(void);
 * @calls channel_selector_build_groups(CEF6:0EAC)
 */
uint16_t menu_sto_c337_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x006EU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCEF6U, 0x0EACU); /* channel_selector_build_groups */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c337_0015 @ C337:0015 (phys 0xC3385, 92B, 42 insns)
 * @address C337:0015 (phys 0xC3385, 92 bytes, 42 insns)
 * @ghidra void FUN_c000_3385(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_c337_0015(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0026U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x24U));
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
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x26U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0017U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x015AU));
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
 * @brief menu_sto_c337_0071 @ C337:0071 (phys 0xC33E1, 92B, 42 insns)
 * @address C337:0071 (phys 0xC33E1, 92 bytes, 42 insns)
 * @ghidra void FUN_c000_33e1(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_c337_0071(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0026U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x24U));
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
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x26U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0017U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x015BU));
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
 * @brief menu_sto_c337_00cd @ C337:00CD (phys 0xC343D, 92B, 42 insns)
 * @address C337:00CD (phys 0xC343D, 92 bytes, 42 insns)
 * @ghidra void FUN_c000_343d(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_c337_00cd(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0026U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x24U));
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
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x26U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0017U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x015CU));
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
 * @brief menu_sto_c337_0129 @ C337:0129 (phys 0xC3499, 138B, 59 insns)
 * @address C337:0129 (phys 0xC3499, 138 bytes, 59 insns)
 * @ghidra void FUN_c000_3499(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_c337_0129(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0028U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x24U));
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
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x26U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0017U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x00CAU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U))));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0007U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001DU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x28U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_C350B;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0001U));
    goto L_C3510;
L_C350B:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0000U));
L_C3510:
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
 * @brief menu_sto_c337_01b3 @ C337:01B3 (phys 0xC3523, 155B, 63 insns)
 * @address C337:01B3 (phys 0xC3523, 155 bytes, 63 insns)
 * @ghidra undefined4 FUN_c000_3523(void);
 * @calls common_sprintf_b(F8BE:0025), common_trampoline_b1_aae8_0009(EEB5:0000), far_fad2_0728(FAD2:0728), touch_ui_cef6_00b5(CEF6:00B5)
 */
uint16_t menu_sto_c337_01b3(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_far_call(cpu, 0xCEF6U, 0x00B5U); /* touch_ui_cef6_00b5 */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0007U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_far_call(cpu, 0xFAD2U, 0x0728U); /* far_fad2_0728 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_C3592;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)((uint16_t)0x0007U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001DU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_C356A;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E18U);
    goto L_C356E;
L_C356A:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E1BU);
L_C356E:
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E16U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E0EU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0DFEU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xA16U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xA14U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0014U));
    goto L_C35AE;
L_C3592:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E25U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E1FU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xA16U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xA14U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
L_C35AE:
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xA14U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xA16U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c337_024e @ C337:024E (phys 0xC35BE, 138B, 59 insns)
 * @address C337:024E (phys 0xC35BE, 138 bytes, 59 insns)
 * @ghidra void FUN_c000_35be(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_c337_024e(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0028U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x24U));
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
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x26U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0017U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x00CCU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U))));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001DU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x28U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_C3630;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0001U));
    goto L_C3635;
L_C3630:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0000U));
L_C3635:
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
 * @brief menu_sto_c337_02d8 @ C337:02D8 (phys 0xC3648, 160B, 66 insns)
 * @address C337:02D8 (phys 0xC3648, 160 bytes, 66 insns)
 * @ghidra undefined4 FUN_c000_3648(void);
 * @calls common_sprintf_b(F8BE:0025), common_trampoline_b1_aae8_0009(EEB5:0000), far_fad2_0728(FAD2:0728), touch_ui_cef6_00b5(CEF6:00B5)
 */
uint16_t menu_sto_c337_02d8(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_far_call(cpu, 0xCEF6U, 0x00B5U); /* touch_ui_cef6_00b5 */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_far_call(cpu, 0xFAD2U, 0x0728U); /* far_fad2_0728 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_C36B7;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001DU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_C368F;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E4AU);
    goto L_C3693;
L_C368F:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E4CU);
L_C3693:
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E41U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E3DU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E2DU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xA16U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xA14U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0014U));
    goto L_C36D8;
L_C36B7:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E5DU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E59U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E4EU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xA16U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xA14U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
L_C36D8:
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xA14U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xA16U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c337_0378 @ C337:0378 (phys 0xC36E8, 138B, 59 insns)
 * @address C337:0378 (phys 0xC36E8, 138 bytes, 59 insns)
 * @ghidra void FUN_c000_36e8(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_c337_0378(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0028U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x24U));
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
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x26U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0017U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x00D0U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U))));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001DU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x28U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_C375A;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0001U));
    goto L_C375F;
L_C375A:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0000U));
L_C375F:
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
 * @brief menu_sto_c337_0402 @ C337:0402 (phys 0xC3772, 155B, 63 insns)
 * @address C337:0402 (phys 0xC3772, 155 bytes, 63 insns)
 * @ghidra undefined4 FUN_c000_3772(void);
 * @calls common_sprintf_b(F8BE:0025), common_trampoline_b1_aae8_0009(EEB5:0000), far_fad2_0728(FAD2:0728), touch_ui_cef6_00b5(CEF6:00B5)
 */
uint16_t menu_sto_c337_0402(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_far_call(cpu, 0xCEF6U, 0x00B5U); /* touch_ui_cef6_00b5 */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_far_call(cpu, 0xFAD2U, 0x0728U); /* far_fad2_0728 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_C37E1;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001DU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_C37B9;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E82U);
    goto L_C37BD;
L_C37B9:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E85U);
L_C37BD:
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E80U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E76U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E66U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xA16U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xA14U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0014U));
    goto L_C37FD;
L_C37E1:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E8FU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E89U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xA16U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xA14U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
L_C37FD:
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xA14U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xA16U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c337_049d @ C337:049D (phys 0xC380D, 136B, 55 insns)
 * @address C337:049D (phys 0xC380D, 136 bytes, 55 insns)
 * @ghidra undefined4 FUN_c000_380d(void);
 * @calls common_sprintf_b(F8BE:0025), far_fad2_0728(FAD2:0728), touch_ui_cdcc_0947(CDCC:0947), touch_ui_cef6_00b5(CEF6:00B5)
 */
uint16_t menu_sto_c337_049d(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0070U));
    b0_far_call(cpu, 0xCEF6U, 0x00B5U); /* touch_ui_cef6_00b5 */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x70U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x002CU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x70U)));
    b0_far_call(cpu, 0xFAD2U, 0x0728U); /* far_fad2_0728 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_C3869;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6EU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000BU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x70U)));
    b0_far_call(cpu, 0xCDCCU, 0x0947U); /* touch_ui_cdcc_0947 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0EBCU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0EA9U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E99U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xA16U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xA14U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0014U));
    goto L_C3885;
L_C3869:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0EC3U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0EBDU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xA16U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xA14U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
L_C3885:
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xA14U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xA16U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c337_0525 @ C337:0525 (phys 0xC3895, 26B, 13 insns)
 * @address C337:0525 (phys 0xC3895, 26 bytes, 13 insns)
 * @ghidra void FUN_c000_3895(undefined2 param_1,undefined2 param_2);
 * @calls far_fad2_0728(FAD2:0728), touch_ui_cef6_00b5(CEF6:00B5)
 */
uint16_t menu_sto_c337_0525(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xCEF6U, 0x00B5U); /* touch_ui_cef6_00b5 */
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xFAD2U, 0x0728U); /* far_fad2_0728 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c337_053f @ C337:053F (phys 0xC38AF, 84B, 34 insns)
 * @address C337:053F (phys 0xC38AF, 84 bytes, 34 insns)
 * @ghidra undefined2 FUN_c000_38af(undefined2 param_1,undefined2 param_2);
 * @calls far_fad2_0728(FAD2:0728), touch_ui_cef6_00b5(CEF6:00B5)
 */
uint16_t menu_sto_c337_053f(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_far_call(cpu, 0xCEF6U, 0x00B5U); /* touch_ui_cef6_00b5 */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    b0_misc_op(cpu, "cdq ");
    b0_idiv16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xA18U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_shl16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint8_t)((uint8_t)0x01U))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_far_call(cpu, 0xFAD2U, 0x0728U); /* far_fad2_0728 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_C38FB;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xFAD2U, 0x0728U); /* far_fad2_0728 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_C38FB;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_C38FD;
L_C38FB:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_C38FD:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c337_0593 @ C337:0593 (phys 0xC3903, 138B, 57 insns)
 * @address C337:0593 (phys 0xC3903, 138 bytes, 57 insns)
 * @ghidra undefined4 FUN_c000_3903(void);
 * @calls common_sprintf_b(F8BE:0025), menu_sto_c337_053f(C337:053F), touch_ui_cdcc_0947(CDCC:0947), touch_ui_cef6_00b5(CEF6:00B5)
 */
uint16_t menu_sto_c337_0593(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0070U));
    b0_far_call(cpu, 0xCEF6U, 0x00B5U); /* touch_ui_cef6_00b5 */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x70U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x002BU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xC337U, 0x053FU); /* menu_sto_c337_053f */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_C395C;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6EU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0009U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x70U)));
    b0_far_call(cpu, 0xCDCCU, 0x0947U); /* touch_ui_cdcc_0947 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0EEFU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0EE6U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0ED6U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xA16U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xA14U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0014U));
    goto L_C397D;
L_C395C:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0F06U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0F02U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0EF7U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xA16U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xA14U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
L_C397D:
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xA14U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xA16U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c337_061d @ C337:061D (phys 0xC398D, 21B, 12 insns)
 * @address C337:061D (phys 0xC398D, 21 bytes, 12 insns)
 * @ghidra void FUN_c000_398d(void);
 * @calls touch_ui_cef6_0b70(CEF6:0B70)
 */
uint16_t menu_sto_c337_061d(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x006EU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCEF6U, 0x0B70U); /* touch_ui_cef6_0b70 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c337_0632 @ C337:0632 (phys 0xC39A2, 71B, 29 insns)
 * @address C337:0632 (phys 0xC39A2, 71 bytes, 29 insns)
 * @ghidra void FUN_c000_39a2(void);
 * @calls far_fad2_0728(FAD2:0728), touch_ui_cdcc_0137(CDCC:0137), touch_ui_cef6_00b5(CEF6:00B5)
 */
uint16_t menu_sto_c337_0632(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)), (uint16_t)0x002BU);
    if (!B0_ZF(cpu)) goto L_C39CB;
    cpu->ax = (uint16_t)((uint16_t)0x004DU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCEF6U, 0x00B5U); /* touch_ui_cef6_00b5 */
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xFAD2U, 0x0728U); /* far_fad2_0728 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_C39CB;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0x10U), (uint16_t)((uint16_t)0x004DU));
L_C39CB:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0034U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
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
 * @brief menu_sto_c337_0679 @ C337:0679 (phys 0xC39E9, 78B, 33 insns)
 * @address C337:0679 (phys 0xC39E9, 78 bytes, 33 insns)
 * @ghidra undefined4 FUN_c000_39e9(void);
 * @calls common_sprintf_b(F8BE:0025), common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cef6_01e4(CEF6:01E4)
 */
uint16_t menu_sto_c337_0679(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x006EU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6EU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCEF6U, 0x01E4U); /* touch_ui_cef6_01e4 */
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x002DU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6EU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0F0EU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xA16U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xA14U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xA14U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xA16U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c337_06c7 @ C337:06C7 (phys 0xC3A37, 86B, 36 insns)
 * @address C337:06C7 (phys 0xC3A37, 86 bytes, 36 insns)
 * @ghidra undefined2 FUN_c000_3a37(void);
 * @calls far_fad2_0728(FAD2:0728), touch_ui_cef6_00b5(CEF6:00B5)
 */
uint16_t menu_sto_c337_06c7(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_far_call(cpu, 0xCEF6U, 0x00B5U); /* touch_ui_cef6_00b5 */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    b0_misc_op(cpu, "cdq ");
    b0_idiv16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xA18U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_shl16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint8_t)((uint8_t)0x01U))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0007U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_far_call(cpu, 0xFAD2U, 0x0728U); /* far_fad2_0728 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_C3A85;
    cpu->ax = (uint16_t)((uint16_t)0x0007U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xFAD2U, 0x0728U); /* far_fad2_0728 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_C3A85;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_C3A87;
L_C3A85:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_C3A87:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c337_071d @ C337:071D (phys 0xC3A8D, 124B, 50 insns)
 * @address C337:071D (phys 0xC3A8D, 124 bytes, 50 insns)
 * @ghidra undefined2 FUN_c000_3a8d(void);
 * @calls far_fad2_0728(FAD2:0728), touch_ui_cef6_00b5(CEF6:00B5)
 */
uint16_t menu_sto_c337_071d(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_far_call(cpu, 0xCEF6U, 0x00B5U); /* touch_ui_cef6_00b5 */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    b0_misc_op(cpu, "cdq ");
    b0_idiv16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xA18U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_shl16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint8_t)((uint8_t)0x01U))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x004DU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_far_call(cpu, 0xFAD2U, 0x0728U); /* far_fad2_0728 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_C3AD6;
    cpu->ax = (uint16_t)((uint16_t)0x004DU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xFAD2U, 0x0728U); /* far_fad2_0728 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (!B0_ZF(cpu)) goto L_C3AFC;
L_C3AD6:
    cpu->ax = (uint16_t)((uint16_t)0x002BU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_far_call(cpu, 0xFAD2U, 0x0728U); /* far_fad2_0728 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_C3B01;
    cpu->ax = (uint16_t)((uint16_t)0x002BU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xFAD2U, 0x0728U); /* far_fad2_0728 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_C3B01;
L_C3AFC:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_C3B03;
L_C3B01:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_C3B03:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c337_0799 @ C337:0799 (phys 0xC3B09, 167B, 63 insns)
 * @address C337:0799 (phys 0xC3B09, 167 bytes, 63 insns)
 * @ghidra undefined4 FUN_c000_3b09(void);
 * @calls common_sprintf_b(F8BE:0025), far_fad2_0728(FAD2:0728), menu_sto_c337_071d(C337:071D), touch_ui_cdcc_0947(CDCC:0947), touch_ui_cef6_00b5(CEF6:00B5)
 */
uint16_t menu_sto_c337_0799(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0074U));
    b0_far_call(cpu, 0xCEF6U, 0x00B5U); /* touch_ui_cef6_00b5 */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x74U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x004DU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x74U)));
    b0_far_call(cpu, 0xFAD2U, 0x0728U); /* far_fad2_0728 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_C3B33;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x72U), (uint16_t)((uint16_t)0x0F1CU));
    goto L_C3B38;
L_C3B33:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x72U), (uint16_t)((uint16_t)0x0F24U));
L_C3B38:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x70U), (uint16_t)(cpu->cs));
    b0_far_call(cpu, 0xC337U, 0x071DU); /* menu_sto_c337_071d */
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_C3B7E;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6EU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0009U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x74U)));
    b0_far_call(cpu, 0xCDCCU, 0x0947U); /* touch_ui_cdcc_0947 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0F38U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x70U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x72U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0F28U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xA16U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xA14U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0014U));
    goto L_C3BA0;
L_C3B7E:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0F4BU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x70U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x72U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0F40U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xA16U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xA14U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
L_C3BA0:
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xA14U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xA16U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c337_0840 @ C337:0840 (phys 0xC3BB0, 20B, 11 insns)
 * @address C337:0840 (phys 0xC3BB0, 20 bytes, 11 insns)
 * @ghidra void FUN_c000_3bb0(void);
 * @calls touch_ui_cdcc_0ef8(CDCC:0EF8)
 */
uint16_t menu_sto_c337_0840(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xCDCCU, 0x0EF8U); /* touch_ui_cdcc_0ef8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c337_0854 @ C337:0854 (phys 0xC3BC4, 195B, 83 insns)
 * @address C337:0854 (phys 0xC3BC4, 195 bytes, 83 insns)
 * @ghidra undefined4 FUN_c000_3bc4(void);
 * @calls common_fpu_push_double(F9CA:0011), common_sprintf_b(F8BE:0025), common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cef6_00b5(CEF6:00B5), touch_ui_cef6_07eb(CEF6:07EB)
 */
uint16_t menu_sto_c337_0854(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0018U));
    b0_far_call(cpu, 0xCEF6U, 0x07EBU); /* touch_ui_cef6_07eb */
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_C3C43;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCEF6U, 0x00B5U); /* touch_ui_cef6_00b5 */
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001DU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_fpu_op(cpu, "fld dword ptr [bp - 0x18]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0F53U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCEF6U, 0x00B5U); /* touch_ui_cef6_00b5 */
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0022U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001DU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_fpu_op(cpu, "fld dword ptr [bp - 0x18]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0F58U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    goto L_C3C4C;
L_C3C43:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint8_t)(B0_AL(cpu)));
    b0_misc_op(cpu, "cwde ");
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint8_t)(B0_AL(cpu)));
L_C3C4C:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0F84U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0F73U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0F5EU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xA16U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xA14U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0018U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xA14U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xA16U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c337_0917 @ C337:0917 (phys 0xC3C87, 21B, 12 insns)
 * @address C337:0917 (phys 0xC3C87, 21 bytes, 12 insns)
 * @ghidra void FUN_c000_3c87(void);
 * @calls touch_ui_cef6_0b70(CEF6:0B70)
 */
uint16_t menu_sto_c337_0917(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x006EU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCEF6U, 0x0B70U); /* touch_ui_cef6_0b70 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c337_092c @ C337:092C (phys 0xC3C9C, 94B, 45 insns)
 * @address C337:092C (phys 0xC3C9C, 94 bytes, 45 insns)
 * @ghidra void FUN_c000_3c9c(void);
 * @calls common_sprintf_b(F8BE:0025), common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cef6_00b5(CEF6:00B5)
 */
uint16_t menu_sto_c337_092c(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCEF6U, 0x00B5U); /* touch_ui_cef6_00b5 */
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0023U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001DU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0FC1U);
    b0_push(cpu, cpu->ax);
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_C3CCE;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0FAFU);
    goto L_C3CD2;
L_C3CCE:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0FB6U);
L_C3CD2:
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0FAAU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0FA5U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0F90U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xA16U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xA14U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0018U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c337_098a @ C337:098A (phys 0xC3CFA, 138B, 59 insns)
 * @address C337:098A (phys 0xC3CFA, 138 bytes, 59 insns)
 * @ghidra void FUN_c000_3cfa(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_c337_098a(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0028U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x24U));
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
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x26U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0017U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x016CU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U))));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0023U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001DU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x28U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_C3D6C;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0001U));
    goto L_C3D71;
L_C3D6C:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0000U));
L_C3D71:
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
 * @brief menu_sto_c337_1060 @ C337:1060 (phys 0xC43D0, 60B, 29 insns)
 * @address C337:1060 (phys 0xC43D0, 60 bytes, 29 insns)
 * @ghidra undefined2 FUN_c000_43d0(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t menu_sto_c337_1060(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x58EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_C4404;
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
    if (!B0_ZF(cpu)) goto L_C4404;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_C4406;
L_C4404:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_C4406:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c337_109c @ C337:109C (phys 0xC440C, 59B, 15 insns)
 * @address C337:109C (phys 0xC440C, 59 bytes, 15 insns)
 * @ghidra int FUN_c000_440c(undefined2 param_1,int param_2);
 */
uint16_t menu_sto_c337_109c(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x0007U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_C4443;
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x55U))); return cpu->ax;
L_C4443:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c337_10d7 @ C337:10D7 (phys 0xC4447, 349B, 39 insns)
 * @address C337:10D7 (phys 0xC4447, 349 bytes, 39 insns)
 * @ghidra undefined1 * FUN_c000_4447(undefined2 param_1,int param_2);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_c337_10d7(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0028U));
    { uint16_t _ea = (uint16_t)(0x58EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x24U), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x26U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U)));
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0023U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0008U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_C4486;
    goto L_C4591;
L_C4486:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xBFU))); return cpu->ax;
L_C4591:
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
 * @brief menu_sto_c337_1234 @ C337:1234 (phys 0xC45A4, 738B, 33 insns)
 * @address C337:1234 (phys 0xC45A4, 738 bytes, 33 insns)
 * @ghidra undefined4 FUN_c000_45a4(undefined2 param_1,int param_2);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t menu_sto_c337_1234(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x00ECU));
    { uint16_t _ea = (uint16_t)(0x58EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xDEU), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE0U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xDEU)));
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0023U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0008U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_C45E0;
    goto L_C4876;
L_C45E0:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x219U))); return cpu->ax;
L_C4876:
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x592U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x594U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c337_1516 @ C337:1516 (phys 0xC4886, 101B, 51 insns)
 * @address C337:1516 (phys 0xC4886, 101 bytes, 51 insns)
 * @ghidra void FUN_c000_4886(void);
 * @calls common_sprintf_b(F8BE:0025), common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t menu_sto_c337_1516(b0_cpu_t *cpu)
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
    if (!B0_ZF(cpu)) goto L_C48BF;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x090CU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0905U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x08FAU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x08EAU);
    goto L_C48D2;
L_C48BF:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0933U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x092CU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0921U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0911U);
L_C48D2:
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x594U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x592U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0014U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c337_157b @ C337:157B (phys 0xC48EB, 115B, 50 insns)
 * @address C337:157B (phys 0xC48EB, 115 bytes, 50 insns)
 * @ghidra undefined2 FUN_c000_48eb(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t menu_sto_c337_157b(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(0x58EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0023U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0021U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)((uint16_t)0x0007U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0021U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_C4956;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_C4956;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_C4958;
L_C4956:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_C4958:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c4d5_0000 @ C4D5:0000 (phys 0xC4D50, 113B, 44 insns)
 * @address C4D5:0000 (phys 0xC4D50, 113 bytes, 44 insns)
 * @ghidra undefined2 FUN_c000_4d50(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), menu_sto_c4d5_028d(C4D5:028D)
 */
uint16_t menu_sto_c4d5_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0076U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x76U), (uint16_t)((uint16_t)0x0000U));
    b0_far_call(cpu, 0xC4D5U, 0x028DU); /* menu_sto_c4d5_028d */
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0008U));
L_C4D6D:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_C4D9E;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x74U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x74U)), (uint8_t)0x00U);
    if (B0_ZF(cpu)) goto L_C4D99;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x76U), (uint16_t)((uint16_t)0x0001U));
    goto L_C4D9E;
L_C4D99:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    goto L_C4D6D;
L_C4D9E:
    { uint16_t _ea = (uint16_t)(0x7C0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0xFFFFU);
    if (!B0_ZF(cpu)) goto L_C4DB8;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x76U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_C4DB8;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    goto L_C4DBB;
L_C4DB8:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
L_C4DBB:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c4d5_0071 @ C4D5:0071 (phys 0xC4DC1, 448B, 19 insns)
 * @address C4D5:0071 (phys 0xC4DC1, 448 bytes, 19 insns)
 * @ghidra undefined4 FUN_c000_4dc1(undefined2 param_1,int param_2);
 */
uint16_t menu_sto_c4d5_0071(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0078U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x0004U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0004U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_C4DD7;
    goto L_C4F78;
L_C4DD7:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x90U))); return cpu->ax;
L_C4F78:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c4d5_0231 @ C4D5:0231 (phys 0xC4F81, 66B, 31 insns)
 * @address C4D5:0231 (phys 0xC4F81, 66 bytes, 31 insns)
 * @ghidra undefined2 FUN_c000_4f81(undefined2 param_1,int param_2);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t menu_sto_c4d5_0231(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x006EU));
    { uint16_t _ea = (uint16_t)(0x7CCU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_C4FBA;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6EU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x6EU)), (uint8_t)0x00U);
    if (!B0_ZF(cpu)) goto L_C4FBA;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    goto L_C4FBD;
L_C4FBA:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
L_C4FBD:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c4d5_0273 @ C4D5:0273 (phys 0xC4FC3, 26B, 13 insns)
 * @address C4D5:0273 (phys 0xC4FC3, 26 bytes, 13 insns)
 * @ghidra undefined2 FUN_c000_4fc3(undefined2 param_1,int param_2);
 */
uint16_t menu_sto_c4d5_0273(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x7C8U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x7CAU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c4d5_028d @ C4D5:028D (phys 0xC4FDD, 19B, 11 insns)
 * @address C4D5:028D (phys 0xC4FDD, 19 bytes, 11 insns)
 * @ghidra int FUN_c000_4fdd(void);
 */
uint16_t menu_sto_c4d5_028d(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x7D0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x0008U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c4d5_02a0 @ C4D5:02A0 (phys 0xC4FF0, 260B, 112 insns)
 * @address C4D5:02A0 (phys 0xC4FF0, 260 bytes, 112 insns)
 * @ghidra undefined4 FUN_c000_4ff0(undefined2 param_1,int param_2);
 * @calls common_sprintf_b(F8BE:0025), common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t menu_sto_c4d5_02a0(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x01BAU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0008U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0976U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6EU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1B8U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1B8U)), (uint8_t)0x00U);
    if (!B0_ZF(cpu)) goto L_C505B;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0979U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xDCU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0984U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14AU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    goto L_C50B7;
L_C505B:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1BAU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1B8U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x098FU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xDCU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1BAU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_C509F;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0995U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0992U);
    goto L_C50A8;
L_C509F:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x099DU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x099AU);
L_C50A8:
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14AU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
L_C50B7:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14AU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xDCU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6EU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x09BEU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x09A4U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x7D6U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x7D4U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0018U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x7D4U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x7D6U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c4d5_03a4 @ C4D5:03A4 (phys 0xC50F4, 259B, 110 insns)
 * @address C4D5:03A4 (phys 0xC50F4, 259 bytes, 110 insns)
 * @ghidra undefined4 FUN_c000_50f4(undefined2 param_1,int param_2);
 * @calls common_sprintf_b(F8BE:0025)
 */
uint16_t menu_sto_c4d5_03a4(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x00DEU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0004U);
    if (B0_ZF(cpu)) goto L_C5110;
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0005U);
    if (!B0_ZF(cpu)) goto L_C510D;
    goto L_C51C6;
L_C510D:
    goto L_C51E7;
L_C5110:
    { uint16_t _ea = (uint16_t)(0x7C0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xDEU), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xDEU)), (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_C512E;
    { uint16_t _ea = (uint16_t)(0x7C4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (!B0_ZF(cpu)) goto L_C5155;
L_C512E:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x09C9U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6EU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x09D4U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xDCU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    goto L_C5198;
L_C5155:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x09EDU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xDEU)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x09E8U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x09DFU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6EU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0012U));
    { uint16_t _ea = (uint16_t)(0x7C4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x09F7U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x09F1U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xDCU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000EU));
L_C5198:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xDCU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6EU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0A1BU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0A10U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x09FCU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x7D6U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x7D4U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0018U));
    goto L_C51E7;
L_C51C6:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0A33U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0A2AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0A20U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x7D6U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x7D4U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
L_C51E7:
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x7D4U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x7D6U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c4d5_04a7 @ C4D5:04A7 (phys 0xC51F7, 116B, 43 insns)
 * @address C4D5:04A7 (phys 0xC51F7, 116 bytes, 43 insns)
 * @ghidra void FUN_c000_51f7(void);
 * @calls menu_sto_c4d5_028d(C4D5:028D), touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_c4d5_04a7(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0026U));
    { uint16_t _ea = (uint16_t)(0x7CCU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    b0_far_call(cpu, 0xC4D5U, 0x028DU); /* menu_sto_c4d5_028d */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_C5212:
    (void)b0_sub16(cpu, cpu->si, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_C5237;
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x7C8U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x7CAU)));
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_C5234;
    { uint16_t _ea = (uint16_t)(0x7CCU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->si));
L_C5234:
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    goto L_C5212;
L_C5237:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x22U), (uint16_t)((uint16_t)0x012BU));
    { uint16_t _ea = (uint16_t)(0x7CCU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_C524F;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0xFFFFU));
    goto L_C5258;
L_C524F:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cpu->ax));
L_C5258:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x26U));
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
 * @brief menu_sto_c4d5_051b @ C4D5:051B (phys 0xC526B, 122B, 44 insns)
 * @address C4D5:051B (phys 0xC526B, 122 bytes, 44 insns)
 * @ghidra void FUN_c000_526b(undefined2 param_1,int param_2);
 * @calls menu_sto_c4d5_028d(C4D5:028D), menu_sto_c4d5_04a7(C4D5:04A7)
 */
uint16_t menu_sto_c4d5_051b(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x7C8U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x7CAU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_C5297;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x7C8U))));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    goto L_C52DA;
L_C5297:
    { uint16_t _ea = (uint16_t)(0x7CCU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_C52C7;
    b0_far_call(cpu, 0xC4D5U, 0x028DU); /* menu_sto_c4d5_028d */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_C52AD:
    (void)b0_sub16(cpu, cpu->si, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_C52C7;
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x7C8U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x7CAU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    goto L_C52AD;
L_C52C7:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x7C8U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x7CAU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
L_C52DA:
    b0_far_call(cpu, 0xC4D5U, 0x04A7U); /* menu_sto_c4d5_04a7 */
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c4d5_0595 @ C4D5:0595 (phys 0xC52E5, 84B, 33 insns)
 * @address C4D5:0595 (phys 0xC52E5, 84 bytes, 33 insns)
 * @ghidra void FUN_c000_52e5(undefined2 param_1,int param_2);
 * @calls touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_c4d5_0595(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0004U);
    if (B0_ZF(cpu)) goto L_C52FC;
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0005U);
    if (B0_ZF(cpu)) goto L_C5317;
    goto L_C5326;
L_C52FC:
    { uint16_t _ea = (uint16_t)(0x7C4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x7C0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x012FU));
    goto L_C5326;
L_C5317:
    { uint16_t _ea = (uint16_t)(0x7C4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x012DU));
L_C5326:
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
 * @brief menu_sto_c4d5_05e9 @ C4D5:05E9 (phys 0xC5339, 123B, 45 insns)
 * @address C4D5:05E9 (phys 0xC5339, 123 bytes, 45 insns)
 * @ghidra void FUN_c000_5339(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), menu_sto_c4d5_028d(C4D5:028D), menu_sto_c4d5_04a7(C4D5:04A7)
 */
uint16_t menu_sto_c4d5_05e9(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0072U));
    b0_far_call(cpu, 0xC4D5U, 0x028DU); /* menu_sto_c4d5_028d */
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x72U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x70U), (uint16_t)((uint16_t)0x0008U));
L_C5351:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x70U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x72U)));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_C53A9;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6EU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x70U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x6EU)), (uint8_t)0x00U);
    if (B0_ZF(cpu)) goto L_C538E;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x70U)));
    cpu->di = (uint16_t)(b0_sub16(cpu, cpu->di, (uint16_t)0x0008U));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x7C8U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x7CAU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    goto L_C53A4;
L_C538E:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x70U)));
    cpu->di = (uint16_t)(b0_sub16(cpu, cpu->di, (uint16_t)0x0008U));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x7C8U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x7CAU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_C53A4:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x70U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x70U)))));
    goto L_C5351;
L_C53A9:
    b0_far_call(cpu, 0xC4D5U, 0x04A7U); /* menu_sto_c4d5_04a7 */
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c4d5_0664 @ C4D5:0664 (phys 0xC53B4, 124B, 47 insns)
 * @address C4D5:0664 (phys 0xC53B4, 124 bytes, 47 insns)
 * @ghidra void FUN_c000_53b4(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), menu_sto_c4d5_028d(C4D5:028D), touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_c4d5_0664(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0094U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x90U), (uint16_t)((uint16_t)0x0132U));
    b0_far_call(cpu, 0xC4D5U, 0x028DU); /* menu_sto_c4d5_028d */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x72U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x70U), (uint16_t)((uint16_t)0x0000U));
L_C53D0:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x70U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x72U)));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_C542A;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x70U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x7C8U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x7CAU)));
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_C5425;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6EU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x70U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x6EU)), (uint8_t)0x00U);
    if (B0_ZF(cpu)) goto L_C5425;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x70U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x88U), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x94U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_C5425:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x70U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x70U)))));
    goto L_C53D0;
L_C542A:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c4d5_06e0 @ C4D5:06E0 (phys 0xC5430, 124B, 47 insns)
 * @address C4D5:06E0 (phys 0xC5430, 124 bytes, 47 insns)
 * @ghidra void FUN_c000_5430(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), menu_sto_c4d5_028d(C4D5:028D), touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_c4d5_06e0(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0094U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x90U), (uint16_t)((uint16_t)0x0130U));
    b0_far_call(cpu, 0xC4D5U, 0x028DU); /* menu_sto_c4d5_028d */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x72U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x70U), (uint16_t)((uint16_t)0x0000U));
L_C544C:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x70U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x72U)));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_C54A6;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x70U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x7C8U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x7CAU)));
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_C54A1;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6EU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x70U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x6EU)), (uint8_t)0x00U);
    if (B0_ZF(cpu)) goto L_C54A1;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x70U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x86U), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x94U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_C54A1:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x70U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x70U)))));
    goto L_C544C;
L_C54A6:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c4d5_075c @ C4D5:075C (phys 0xC54AC, 100B, 37 insns)
 * @address C4D5:075C (phys 0xC54AC, 100 bytes, 37 insns)
 * @ghidra void FUN_c000_54ac(void);
 * @calls menu_sto_c4d5_028d(C4D5:028D)
 */
uint16_t menu_sto_c4d5_075c(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xC4D5U, 0x028DU); /* menu_sto_c4d5_028d */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_C54BC:
    (void)b0_sub16(cpu, cpu->si, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_C54D6;
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x7C8U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x7CAU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    goto L_C54BC;
L_C54D6:
    { uint16_t _ea = (uint16_t)(0x7CCU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x7C4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_C54F0;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_C550A;
L_C54F0:
    { uint16_t _ea = (uint16_t)(0x7C4U); cpu->bx = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    cpu->di = (uint16_t)(b0_sub16(cpu, cpu->di, (uint16_t)0x0008U));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x7C8U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x7CAU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
L_C550A:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c4d5_0aa0 @ C4D5:0AA0 (phys 0xC57F0, 32B, 17 insns)
 * @address C4D5:0AA0 (phys 0xC57F0, 32 bytes, 17 insns)
 * @ghidra bool FUN_c000_57f0(void);
 * @calls touch_ui_cdcc_0222(CDCC:0222)
 */
uint16_t menu_sto_c4d5_0aa0(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0222U); /* touch_ui_cdcc_0222 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_C580A;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_C580C;
L_C580A:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_C580C:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c4d5_0ac0 @ C4D5:0AC0 (phys 0xC5810, 164B, 69 insns)
 * @address C4D5:0AC0 (phys 0xC5810, 164 bytes, 69 insns)
 * @ghidra undefined2 FUN_c000_5810(undefined2 param_1,undefined2 param_2);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), far_fad2_00d3(FAD2:00D3)
 */
uint16_t menu_sto_c4d5_0ac0(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(0x89CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_C5825;
    goto L_C58AC;
L_C5825:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0012U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0023U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_C58AC;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0029U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0003U);
    if (!B0_ZF(cpu)) goto L_C5871;
    { uint16_t _ea = (uint16_t)(0x89CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xFAD2U, 0x00D3U); /* far_fad2_00d3 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_C58AE;
L_C5871:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x000EU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_C58AC;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_C58AE;
L_C58AC:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_C58AE:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c4d5_0b64 @ C4D5:0B64 (phys 0xC58B4, 60B, 29 insns)
 * @address C4D5:0B64 (phys 0xC58B4, 60 bytes, 29 insns)
 * @ghidra undefined2 FUN_c000_58b4(undefined2 param_1,int param_2);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t menu_sto_c4d5_0b64(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x89CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_C58E8;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0012U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0023U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    if (!B0_ZF(cpu)) goto L_C58E8;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_C58EA;
L_C58E8:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_C58EA:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c4d5_0ba0 @ C4D5:0BA0 (phys 0xC58F0, 97B, 43 insns)
 * @address C4D5:0BA0 (phys 0xC58F0, 97 bytes, 43 insns)
 * @ghidra undefined2 FUN_c000_58f0(undefined2 param_1,undefined2 param_2);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t menu_sto_c4d5_0ba0(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0x89CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_C5949;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x000EU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0023U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    if (!B0_ZF(cpu)) goto L_C5949;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_C5949;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_C594B;
L_C5949:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_C594B:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c4d5_0c01 @ C4D5:0C01 (phys 0xC5951, 38B, 19 insns)
 * @address C4D5:0C01 (phys 0xC5951, 38 bytes, 19 insns)
 * @ghidra undefined2 FUN_c000_5951(undefined2 param_1,int param_2);
 * @calls touch_ui_cdcc_0222(CDCC:0222)
 */
uint16_t menu_sto_c4d5_0c01(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_C5970;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0222U); /* touch_ui_cdcc_0222 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_C5970;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    goto L_C5973;
L_C5970:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
L_C5973:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c4d5_0c27 @ C4D5:0C27 (phys 0xC5977, 20B, 12 insns)
 * @address C4D5:0C27 (phys 0xC5977, 20 bytes, 12 insns)
 * @ghidra void FUN_c000_5977(void);
 * @calls touch_ui_cdcc_0222(CDCC:0222)
 */
uint16_t menu_sto_c4d5_0c27(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0222U); /* touch_ui_cdcc_0222 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c4d5_0c3b @ C4D5:0C3B (phys 0xC598B, 113B, 46 insns)
 * @address C4D5:0C3B (phys 0xC598B, 113 bytes, 46 insns)
 * @ghidra undefined4 FUN_c000_598b(void);
 * @calls common_sprintf_b(F8BE:0025), common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0e05(CDCC:0E05)
 */
uint16_t menu_sto_c4d5_0c3b(b0_cpu_t *cpu)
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
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_C59C6;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x8A2U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x8A0U)));
    b0_far_call(cpu, 0xCDCCU, 0x0E05U); /* touch_ui_cdcc_0e05 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    goto L_C59EC;
L_C59C6:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0F04U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0F02U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0EFCU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0EECU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x8A2U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x8A0U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0014U));
L_C59EC:
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x8A0U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x8A2U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c4d5_0cac @ C4D5:0CAC (phys 0xC59FC, 61B, 25 insns)
 * @address C4D5:0CAC (phys 0xC59FC, 61 bytes, 25 insns)
 * @ghidra void FUN_c000_59fc(undefined2 param_1,undefined2 param_2);
 * @calls touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_c4d5_0cac(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x005BU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0034U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)((uint16_t)0x0005U));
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
 * @brief menu_sto_c4d5_0ce9 @ C4D5:0CE9 (phys 0xC5A39, 92B, 38 insns)
 * @address C4D5:0CE9 (phys 0xC5A39, 92 bytes, 38 insns)
 * @ghidra void FUN_c000_5a39(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_c4d5_0ce9(b0_cpu_t *cpu)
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
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_C5A8F;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)((uint16_t)0x006BU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x24U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)((uint16_t)0x005BU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)((uint16_t)0x0001U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x24U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_C5A8F:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c4d5_0d45 @ C4D5:0D45 (phys 0xC5A95, 37B, 17 insns)
 * @address C4D5:0D45 (phys 0xC5A95, 37 bytes, 17 insns)
 * @ghidra void FUN_c000_5a95(void);
 * @calls touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_c4d5_0d45(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0059U));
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
 * @brief menu_sto_c4d5_0d6a @ C4D5:0D6A (phys 0xC5ABA, 37B, 17 insns)
 * @address C4D5:0D6A (phys 0xC5ABA, 37 bytes, 17 insns)
 * @ghidra void FUN_c000_5aba(void);
 * @calls touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_c4d5_0d6a(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0059U));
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
 * @brief menu_sto_c4d5_0d8f @ C4D5:0D8F (phys 0xC5ADF, 412B, 141 insns)
 * @address C4D5:0D8F (phys 0xC5ADF, 412 bytes, 141 insns)
 * @ghidra undefined2 FUN_c000_5adf(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), far_fad2_0c28(FAD2:0C28)
 */
uint16_t menu_sto_c4d5_0d8f(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0003U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)((uint16_t)0x08E8U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->cs));
    b0_far_call(cpu, 0xFAD2U, 0x0C28U); /* far_fad2_0c28 */
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0007U);
    if (B0_ZF(cpu)) goto L_C5B03;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    goto L_C5C75;
L_C5B03:
    { uint16_t _ea = (uint16_t)(0x8A4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_C5B19;
    { uint16_t _ea = (uint16_t)(0x8A8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    goto L_C5B31;
L_C5B19:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xCU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000DU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_C5B31:
    { uint16_t _ea = (uint16_t)(0x89CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_C5B3E;
    goto L_C5BC5;
L_C5B3E:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x002DU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0023U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_C5BCA;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x89CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0012U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0023U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x89CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_C5BB2;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x988U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x98AU)));
L_C5BAA:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->dx));
    goto L_C5BCA;
L_C5BB2:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x998U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x99AU)));
    goto L_C5BAA;
L_C5BC5:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0007U));
L_C5BCA:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_C5BCF:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0022U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_C5BED;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x8ACU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x8AEU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_C5BCF;
L_C5BED:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x10U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_C5C12;
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x0002U)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->si)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x8ACU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x8AEU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    goto L_C5BED;
L_C5C12:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0029U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0007U);
    if (B0_ZF(cpu)) goto L_C5C3F;
    { uint16_t _ea = (uint16_t)(0x8ACU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2AU), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x22U), (uint16_t)((uint16_t)0x0000U));
L_C5C3F:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0002U);
    if (!B0_ZF(cpu)) goto L_C5C72;
    { uint16_t _ea = (uint16_t)(0x8ACU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xEU), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x10U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x12U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x16U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x18U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1AU), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xCU), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x14U), (uint16_t)((uint16_t)0x0000U));
L_C5C72:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
L_C5C75:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c4d5_0f2b @ C4D5:0F2B (phys 0xC5C7B, 26B, 13 insns)
 * @address C4D5:0F2B (phys 0xC5C7B, 26 bytes, 13 insns)
 * @ghidra undefined2 FUN_c000_5c7b(undefined2 param_1,int param_2);
 */
uint16_t menu_sto_c4d5_0f2b(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x8ACU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x8AEU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c4d5_0f45 @ C4D5:0F45 (phys 0xC5C95, 26B, 14 insns)
 * @address C4D5:0F45 (phys 0xC5C95, 26 bytes, 14 insns)
 * @ghidra bool FUN_c000_5c95(void);
 */
uint16_t menu_sto_c4d5_0f45(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x89CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_C5CA9;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_C5CAB;
L_C5CA9:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_C5CAB:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c4d5_0f5f @ C4D5:0F5F (phys 0xC5CAF, 41B, 18 insns)
 * @address C4D5:0F5F (phys 0xC5CAF, 41 bytes, 18 insns)
 * @ghidra undefined2 FUN_c000_5caf(void);
 */
uint16_t menu_sto_c4d5_0f5f(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x8B0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x28U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2AU)));
    (void)b0_sub16(cpu, cpu->dx, b0_rd16(cpu->cs, (uint16_t)(0x8B6U)));
    if (!B0_ZF(cpu)) goto L_C5CD2;
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x8B4U)));
    if (!B0_ZF(cpu)) goto L_C5CD2;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_C5CD4;
L_C5CD2:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_C5CD4:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c4d5_0f88 @ C4D5:0F88 (phys 0xC5CD8, 130B, 50 insns)
 * @address C4D5:0F88 (phys 0xC5CD8, 130 bytes, 50 insns)
 * @ghidra undefined4 FUN_c000_5cd8(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t menu_sto_c4d5_0f88(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0x89CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_C5D2A;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)((uint16_t)0x0012U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0023U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)((uint16_t)0x002FU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0023U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_C5D2A:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_C5D43;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x8D4U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x8D6U)));
    goto L_C5D54;
L_C5D43:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x8C0U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x8C2U)));
L_C5D54:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c4d5_100a @ C4D5:100A (phys 0xC5D5A, 635B, 44 insns)
 * @address C4D5:100A (phys 0xC5D5A, 635 bytes, 44 insns)
 * @calls common_fatal_panic_vector(FFFF:0005), common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t menu_sto_c4d5_100a(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0x8A0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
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
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x001EU);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_C5DA5;
    goto L_C5FC0;
L_C5DA5:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x5BEU))); return cpu->ax;
L_C5FC0:
    b0_far_call(cpu, 0xFFFFU, 0x0005U); /* common_fatal_panic_vector */
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x8A0U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x8A2U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c4d5_1285 @ C4D5:1285 (phys 0xC5FD5, 46B, 21 insns)
 * @address C4D5:1285 (phys 0xC5FD5, 46 bytes, 21 insns)
 * @ghidra void FUN_c000_5fd5(void);
 * @calls meas_ui_b492_00aa(B492:00AA)
 */
uint16_t menu_sto_c4d5_1285(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x8B8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_C5FEB;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0005U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_C5FF0;
L_C5FEB:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    goto L_C5FF7;
L_C5FF0:
    { uint16_t _ea = (uint16_t)(0x8B8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
L_C5FF7:
    b0_far_call(cpu, 0xB492U, 0x00AAU); /* meas_ui_b492_00aa */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c4d5_12b3 @ C4D5:12B3 (phys 0xC6003, 41B, 18 insns)
 * @address C4D5:12B3 (phys 0xC6003, 41 bytes, 18 insns)
 * @ghidra undefined2 FUN_c000_6003(void);
 */
uint16_t menu_sto_c4d5_12b3(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x8B0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x28U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2AU)));
    (void)b0_sub16(cpu, cpu->dx, b0_rd16(cpu->cs, (uint16_t)(0x8BEU)));
    if (!B0_ZF(cpu)) goto L_C6026;
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x8BCU)));
    if (!B0_ZF(cpu)) goto L_C6026;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_C6028;
L_C6026:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_C6028:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c4d5_12dc @ C4D5:12DC (phys 0xC602C, 95B, 42 insns)
 * @address C4D5:12DC (phys 0xC602C, 95 bytes, 42 insns)
 * @ghidra undefined2 FUN_c000_602c(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t menu_sto_c4d5_12dc(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0x89CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_C6083;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->ax = (uint16_t)((uint16_t)0x0012U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0023U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_C6083;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0002U);
    if (B0_ZF(cpu)) goto L_C6083;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_C6085;
L_C6083:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_C6085:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c695_0000 @ C695:0000 (phys 0xC6950, 59B, 26 insns)
 * @address C695:0000 (phys 0xC6950, 59 bytes, 26 insns)
 * @ghidra undefined2 FUN_c000_6950(void);
 * @calls far_fad2_0182(FAD2:0182)
 */
uint16_t menu_sto_c695_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xE92U)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0xE94U))));
    if (B0_ZF(cpu)) goto L_C6985;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xFAD2U, 0x0182U); /* far_fad2_0182 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (!B0_ZF(cpu)) goto L_C6980;
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xFAD2U, 0x0182U); /* far_fad2_0182 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_C6985;
L_C6980:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_C6987;
L_C6985:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_C6987:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c695_003b @ C695:003B (phys 0xC698B, 75B, 35 insns)
 * @address C695:003B (phys 0xC698B, 75 bytes, 35 insns)
 * @ghidra bool FUN_c000_698b(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t menu_sto_c695_003b(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x000EU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_C69CE;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_C69D0;
L_C69CE:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_C69D0:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c695_0086 @ C695:0086 (phys 0xC69D6, 55B, 27 insns)
 * @address C695:0086 (phys 0xC69D6, 55 bytes, 27 insns)
 * @ghidra bool FUN_c000_69d6(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t menu_sto_c695_0086(b0_cpu_t *cpu)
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
    { uint16_t _ea = (uint16_t)(0xE96U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    if (!B0_ZF(cpu)) goto L_C6A05;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_C6A07;
L_C6A05:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_C6A07:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c695_00bd @ C695:00BD (phys 0xC6A0D, 20B, 12 insns)
 * @address C695:00BD (phys 0xC6A0D, 20 bytes, 12 insns)
 * @ghidra void FUN_c000_6a0d(void);
 * @calls touch_ui_cdcc_0222(CDCC:0222)
 */
uint16_t menu_sto_c695_00bd(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0222U); /* touch_ui_cdcc_0222 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c695_00d1 @ C695:00D1 (phys 0xC6A21, 97B, 36 insns)
 * @address C695:00D1 (phys 0xC6A21, 97 bytes, 36 insns)
 * @ghidra undefined4 FUN_c000_6a21(undefined2 param_1,undefined2 param_2);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0e05(CDCC:0E05)
 */
uint16_t menu_sto_c695_00d1(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xE9AU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xE9CU)));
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
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_C6A6E;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xE9CU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xE9AU)));
    b0_far_call(cpu, 0xCDCCU, 0x0E05U); /* touch_ui_cdcc_0e05 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    goto L_C6A76;
L_C6A6E:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x17A2U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->cs));
L_C6A76:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c695_0132 @ C695:0132 (phys 0xC6A82, 87B, 32 insns)
 * @address C695:0132 (phys 0xC6A82, 87 bytes, 32 insns)
 * @ghidra undefined4 FUN_c000_6a82(void);
 * @calls common_sprintf_b(F8BE:0025), far_fad2_0494(FAD2:0494)
 */
uint16_t menu_sto_c695_0132(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xFAD2U, 0x0494U); /* far_fad2_0494 */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0xFFFFU);
    if (!B0_ZF(cpu)) goto L_C6AAF;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x17A3U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xE9CU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xE9AU)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    goto L_C6AC9;
L_C6AAF:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x17B5U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xE9CU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xE9AU)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_C6AC9:
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xE9AU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xE9CU)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c695_0189 @ C695:0189 (phys 0xC6AD9, 69B, 31 insns)
 * @address C695:0189 (phys 0xC6AD9, 69 bytes, 31 insns)
 * @ghidra void FUN_c000_6ad9(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_c695_0189(b0_cpu_t *cpu)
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
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_C6B18;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)((uint16_t)0x0060U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x24U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_C6B18:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c695_01ce @ C695:01CE (phys 0xC6B1E, 32B, 16 insns)
 * @address C695:01CE (phys 0xC6B1E, 32 bytes, 16 insns)
 * @ghidra void FUN_c000_6b1e(void);
 * @calls touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_c695_01ce(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0061U));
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
 * @brief menu_sto_c695_01ee @ C695:01EE (phys 0xC6B3E, 65B, 32 insns)
 * @address C695:01EE (phys 0xC6B3E, 65 bytes, 32 insns)
 * @ghidra undefined2 FUN_c000_6b3e(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0222(CDCC:0222)
 */
uint16_t menu_sto_c695_01ee(b0_cpu_t *cpu)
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
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_C6B77;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0222U); /* touch_ui_cdcc_0222 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0008U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_C6B77;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_C6B79;
L_C6B77:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_C6B79:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c695_022f @ C695:022F (phys 0xC6B7F, 39B, 22 insns)
 * @address C695:022F (phys 0xC6B7F, 39 bytes, 22 insns)
 * @ghidra undefined2 FUN_c000_6b7f(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t menu_sto_c695_022f(b0_cpu_t *cpu)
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
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c695_0256 @ C695:0256 (phys 0xC6BA6, 84B, 36 insns)
 * @address C695:0256 (phys 0xC6BA6, 84 bytes, 36 insns)
 * @ghidra undefined4 FUN_c000_6ba6(undefined2 param_1,int param_2);
 * @calls common_sprintf_a(F8BE:0000), common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t menu_sto_c695_0256(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xE9AU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xE9CU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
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
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x17C6U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c695_02aa @ C695:02AA (phys 0xC6BFA, 134B, 56 insns)
 * @address C695:02AA (phys 0xC6BFA, 134 bytes, 56 insns)
 * @ghidra void FUN_c000_6bfa(undefined2 param_1,int param_2);
 * @calls common_sprintf_a(F8BE:0000), common_str_len(F98B:00E6), common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0137(CDCC:0137), touch_ui_cdcc_0f47(CDCC:0F47)
 */
uint16_t menu_sto_c695_02aa(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0094U));
    b0_far_call(cpu, 0xCDCCU, 0x0F47U); /* touch_ui_cdcc_0f47 */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_C6C7A;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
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
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x17CFU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x94U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x22U), (uint16_t)((uint16_t)0x000BU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x94U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x94U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x00E6U); /* common_str_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x26U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_C6C7A:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c695_0330 @ C695:0330 (phys 0xC6C80, 147B, 61 insns)
 * @address C695:0330 (phys 0xC6C80, 147 bytes, 61 insns)
 * @ghidra bool FUN_c000_6c80(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0222(CDCC:0222)
 */
uint16_t menu_sto_c695_0330(b0_cpu_t *cpu)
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
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    cpu->si = (uint16_t)(cpu->ax);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
L_C6C9D:
    (void)b0_sub16(cpu, cpu->si, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_C6CF6;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->si);
    cpu->ax = (uint16_t)((uint16_t)0x000EU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->ax = (uint16_t)((uint16_t)0x000FU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_C6CDC;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0003U);
    if (!B0_ZF(cpu)) goto L_C6CF3;
L_C6CDC:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xE9EU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xEA0U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
L_C6CF3:
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    goto L_C6C9D;
L_C6CF6:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_C6D0B;
    { uint16_t _ea = (uint16_t)(0xEA2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_C6D0D;
L_C6D0B:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_C6D0D:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c695_03c3 @ C695:03C3 (phys 0xC6D13, 43B, 19 insns)
 * @address C695:03C3 (phys 0xC6D13, 43 bytes, 19 insns)
 * @ghidra bool FUN_c000_6d13(undefined2 param_1,int param_2);
 */
uint16_t menu_sto_c695_03c3(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->si = (uint16_t)(b0_shl16(cpu, cpu->si, (uint8_t)((uint8_t)0x01U)));
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, b0_rd16(cpu->cs, (uint16_t)(0xE9EU))));
    cpu->es = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xEA0U)));
    { uint16_t _ea = (uint16_t)(0xE96U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    if (!B0_ZF(cpu)) goto L_C6D38;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_C6D3A;
L_C6D38:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_C6D3A:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c695_03ee @ C695:03EE (phys 0xC6D3E, 87B, 36 insns)
 * @address C695:03EE (phys 0xC6D3E, 87 bytes, 36 insns)
 * @ghidra int FUN_c000_6d3e(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0222(CDCC:0222)
 */
uint16_t menu_sto_c695_03ee(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0222U); /* touch_ui_cdcc_0222 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
L_C6D5E:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_C6D8C;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)((uint16_t)0x000FU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0002U);
    if (B0_ZF(cpu)) goto L_C6D87;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)))));
L_C6D87:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    goto L_C6D5E;
L_C6D8C:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c695_0445 @ C695:0445 (phys 0xC6D95, 54B, 19 insns)
 * @address C695:0445 (phys 0xC6D95, 54 bytes, 19 insns)
 * @ghidra undefined4 FUN_c000_6d95(undefined2 param_1,int param_2);
 * @calls touch_ui_cdcc_0e05(CDCC:0E05)
 */
uint16_t menu_sto_c695_0445(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xE9EU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xEA0U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xE9CU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xE9AU)));
    b0_far_call(cpu, 0xCDCCU, 0x0E05U); /* touch_ui_cdcc_0e05 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xE9AU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xE9CU)));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c695_047b @ C695:047B (phys 0xC6DCB, 53B, 23 insns)
 * @address C695:047B (phys 0xC6DCB, 53 bytes, 23 insns)
 * @ghidra void FUN_c000_6dcb(undefined2 param_1,int param_2);
 * @calls touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_c695_047b(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0066U));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xE9EU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xEA0U)));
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
 * @brief menu_sto_c695_04b0 @ C695:04B0 (phys 0xC6E00, 32B, 16 insns)
 * @address C695:04B0 (phys 0xC6E00, 32 bytes, 16 insns)
 * @ghidra void FUN_c000_6e00(void);
 * @calls touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_c695_04b0(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0067U));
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
 * @brief menu_sto_c695_04d0 @ C695:04D0 (phys 0xC6E20, 186B, 65 insns)
 * @address C695:04D0 (phys 0xC6E20, 186 bytes, 65 insns)
 * @ghidra void FUN_c000_6e20(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), menu_sto_c695_08e5(C695:08E5), touch_ui_cdcc_0222(CDCC:0222)
 */
uint16_t menu_sto_c695_04d0(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0222U); /* touch_ui_cdcc_0222 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_C6E3B:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0008U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_C6E76;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_C6E5E;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xEA6U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xEA8U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    goto L_C6E71;
L_C6E5E:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xEA6U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xEA8U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_C6E71:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_C6E3B;
L_C6E76:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0009U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_C6E93:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0100U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_C6ECF;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_C6EB7;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xEAAU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xEACU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    goto L_C6ECA;
L_C6EB7:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xEAAU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xEACU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_C6ECA:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_C6E93;
L_C6ECF:
    b0_far_call(cpu, 0xC695U, 0x08E5U); /* menu_sto_c695_08e5 */
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c695_058a @ C695:058A (phys 0xC6EDA, 64B, 32 insns)
 * @address C695:058A (phys 0xC6EDA, 64 bytes, 32 insns)
 * @ghidra undefined2 FUN_c000_6eda(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0222(CDCC:0222)
 */
uint16_t menu_sto_c695_058a(b0_cpu_t *cpu)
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
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_C6F0D;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0222U); /* touch_ui_cdcc_0222 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_C6F12;
L_C6F0D:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_C6F14;
L_C6F12:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_C6F14:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c695_05ca @ C695:05CA (phys 0xC6F1A, 31B, 17 insns)
 * @address C695:05CA (phys 0xC6F1A, 31 bytes, 17 insns)
 * @ghidra bool FUN_c000_6f1a(void);
 * @calls touch_ui_cdcc_0222(CDCC:0222)
 */
uint16_t menu_sto_c695_05ca(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0222U); /* touch_ui_cdcc_0222 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_C6F33;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_C6F35;
L_C6F33:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_C6F35:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c695_05e9 @ C695:05E9 (phys 0xC6F39, 38B, 18 insns)
 * @address C695:05E9 (phys 0xC6F39, 38 bytes, 18 insns)
 * @ghidra bool FUN_c000_6f39(undefined2 param_1,int param_2);
 */
uint16_t menu_sto_c695_05e9(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xEA6U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xEA8U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if (!B0_ZF(cpu)) goto L_C6F59;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_C6F5B;
L_C6F59:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_C6F5B:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c695_060f @ C695:060F (phys 0xC6F5F, 88B, 32 insns)
 * @address C695:060F (phys 0xC6F5F, 88 bytes, 32 insns)
 * @ghidra void FUN_c000_6f5f(undefined2 param_1,int param_2);
 * @calls menu_sto_c695_08e5(C695:08E5)
 */
uint16_t menu_sto_c695_060f(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xEA6U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xEA8U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_C6F8A;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xEA6U))));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0002U));
    goto L_C6FAE;
L_C6F8A:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xEA6U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xEA8U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if (!B0_ZF(cpu)) goto L_C6FAE;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xEA6U))));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
L_C6FAE:
    b0_far_call(cpu, 0xC695U, 0x08E5U); /* menu_sto_c695_08e5 */
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c695_0667 @ C695:0667 (phys 0xC6FB7, 49B, 26 insns)
 * @address C695:0667 (phys 0xC6FB7, 49 bytes, 26 insns)
 * @ghidra bool FUN_c000_6fb7(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t menu_sto_c695_0667(b0_cpu_t *cpu)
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
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_C6FE0;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_C6FE2;
L_C6FE0:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_C6FE2:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c695_0698 @ C695:0698 (phys 0xC6FE8, 36B, 17 insns)
 * @address C695:0698 (phys 0xC6FE8, 36 bytes, 17 insns)
 * @ghidra bool FUN_c000_6fe8(undefined2 param_1,int param_2);
 */
uint16_t menu_sto_c695_0698(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xEAAU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xEACU)));
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_C7006;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_C7008;
L_C7006:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_C7008:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c695_06bc @ C695:06BC (phys 0xC700C, 38B, 18 insns)
 * @address C695:06BC (phys 0xC700C, 38 bytes, 18 insns)
 * @ghidra bool FUN_c000_700c(undefined2 param_1,int param_2);
 */
uint16_t menu_sto_c695_06bc(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xEAAU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xEACU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if (!B0_ZF(cpu)) goto L_C702C;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_C702E;
L_C702C:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_C702E:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c695_06e2 @ C695:06E2 (phys 0xC7032, 83B, 31 insns)
 * @address C695:06E2 (phys 0xC7032, 83 bytes, 31 insns)
 * @ghidra void FUN_c000_7032(undefined2 param_1,int param_2);
 */
uint16_t menu_sto_c695_06e2(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xEAAU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xEACU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_C705D;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xEAAU))));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0002U));
    goto L_C7081;
L_C705D:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xEAAU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xEACU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if (!B0_ZF(cpu)) goto L_C7081;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xEAAU))));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
L_C7081:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c695_0735 @ C695:0735 (phys 0xC7085, 306B, 118 insns)
 * @address C695:0735 (phys 0xC7085, 306 bytes, 118 insns)
 * @ghidra void FUN_c000_7085(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_c695_0735(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x022AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_C7098:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0008U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_C70E5;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xEA6U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xEA8U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if (!B0_ZF(cpu)) goto L_C70E0;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)((uint16_t)0x000EU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->bp));
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di - 0x22AU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
L_C70E0:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_C7098;
L_C70E5:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0000U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_C710F;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x26U), (uint16_t)((uint16_t)0x006DU));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22AU));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2AU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_C710F:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0009U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0001U));
L_C7131:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_C7187;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0100U);
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_C7187;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_dec16(cpu, cpu->di));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xEAAU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xEACU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if (!B0_ZF(cpu)) goto L_C7182;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)((uint16_t)0x000EU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->bp));
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di - 0x22AU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
L_C7182:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_C7131;
L_C7187:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0000U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_C71B1;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x26U), (uint16_t)((uint16_t)0x006EU));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22AU));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2AU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_C71B1:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_0117 @ C70A:0117 (phys 0xC71B7, 126B, 48 insns)
 * @address C70A:0117 (phys 0xC71B7, 126 bytes, 48 insns)
 * @ghidra void FUN_c000_71b7(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0222(CDCC:0222)
 */
uint16_t menu_sto_c70a_0117(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0222U); /* touch_ui_cdcc_0222 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_C71D2:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_C71F2;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xEA6U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xEA8U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_C71D2;
L_C71F2:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0009U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_C720F:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_C722F;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xEAAU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xEACU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_C720F;
L_C722F:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c695_08e5 @ C695:08E5 (phys 0xC7235, 204B, 76 insns)
 * @address C695:08E5 (phys 0xC7235, 204 bytes, 76 insns)
 * @ghidra void FUN_c000_7235(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), menu_sto_c695_09b1(C695:09B1)
 */
uint16_t menu_sto_c695_08e5(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0001U));
L_C7242:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)((uint16_t)0x000EU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0xFFFFU);
    if (!B0_ZF(cpu)) goto L_C7263;
    goto L_C72FB;
L_C7263:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_C7268:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)((uint16_t)0x000EU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_C72C9;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_far_call(cpu, 0xC695U, 0x09B1U); /* menu_sto_c695_09b1 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (!B0_ZF(cpu)) goto L_C72C4;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xEA6U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xEA8U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if (B0_ZF(cpu)) goto L_C72C4;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->di = (uint16_t)(b0_dec16(cpu, cpu->di));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xEAAU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xEACU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    goto L_C72C9;
L_C72C4:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_C7268;
L_C72C9:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0xFFFFU);
    if (!B0_ZF(cpu)) goto L_C72F5;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->di = (uint16_t)(b0_dec16(cpu, cpu->di));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xEAAU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xEACU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if (B0_ZF(cpu)) goto L_C72F5;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->di = (uint16_t)(b0_dec16(cpu, cpu->di));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xEAAU))));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
L_C72F5:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    goto L_C7242;
L_C72FB:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c695_09b1 @ C695:09B1 (phys 0xC7301, 121B, 54 insns)
 * @address C695:09B1 (phys 0xC7301, 121 bytes, 54 insns)
 * @ghidra undefined2 FUN_c000_7301(undefined2 param_1,int param_2);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), far_eeb5_00ef(EEB5:00EF)
 */
uint16_t menu_sto_c695_09b1(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_C730E:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + 0xCU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0007U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x00EFU); /* far_eeb5_00ef */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_C7371;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_C730E;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    if (!B0_ZF(cpu)) goto L_C730E;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    goto L_C7374;
L_C7371:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
L_C7374:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_02da @ C70A:02DA (phys 0xC737A, 18B, 10 insns)
 * @address C70A:02DA (phys 0xC737A, 18 bytes, 10 insns)
 * @ghidra void FUN_c000_737a(void);
 */
uint16_t menu_sto_c70a_02da(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0xEAEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_02ec @ C70A:02EC (phys 0xC738C, 12B, 9 insns)
 * @address C70A:02EC (phys 0xC738C, 12 bytes, 9 insns)
 * @ghidra undefined2 FUN_c000_738c(void);
 */
uint16_t menu_sto_c70a_02ec(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_02f8 @ C70A:02F8 (phys 0xC7398, 155B, 59 insns)
 * @address C70A:02F8 (phys 0xC7398, 155 bytes, 59 insns)
 * @ghidra undefined4 FUN_c000_7398(undefined2 param_1,int param_2);
 * @calls common_sprintf_a(F8BE:0000), common_str_copy(F98B:00A0)
 */
uint16_t menu_sto_c70a_02f8(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xE9AU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xE9CU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xEB6U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xEB2U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xEB4U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xEU)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U))));
    if (B0_ZF(cpu)) goto L_C7414;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xEB6U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xEB2U))));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    b0_misc_op(cpu, "cwde ");
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xEB6U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0xEB2U))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xEB4U)));
    cpu->bx = (uint16_t)(cpu->ax);
    cpu->cx = (uint16_t)(cpu->dx);
    b0_push(cpu, cpu->cx);
    cpu->ax = (uint16_t)(cpu->bx);
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0001U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x17D5U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000EU));
    goto L_C7427;
L_C7414:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x17E9U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_C7427:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_0393 @ C70A:0393 (phys 0xC7433, 49B, 22 insns)
 * @address C70A:0393 (phys 0xC7433, 49 bytes, 22 insns)
 * @ghidra void FUN_c000_7433(undefined2 param_1,int param_2);
 * @calls touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_c70a_0393(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0084U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0xEAEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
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
 * @brief menu_sto_c70a_03c4 @ C70A:03C4 (phys 0xC7464, 148B, 15 insns)
 * @address C70A:03C4 (phys 0xC7464, 148 bytes, 15 insns)
 * @ghidra void FUN_c000_7464(undefined2 param_1,uint param_2);
 */
uint16_t menu_sto_c70a_03c4(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0007U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_C7474;
    goto L_C74F4;
L_C7474:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xB2DU))); return cpu->ax;
L_C74F4:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_0458 @ C70A:0458 (phys 0xC74F8, 12B, 9 insns)
 * @address C70A:0458 (phys 0xC74F8, 12 bytes, 9 insns)
 * @ghidra undefined2 FUN_c000_74f8(void);
 */
uint16_t menu_sto_c70a_0458(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_0464 @ C70A:0464 (phys 0xC7504, 63B, 25 insns)
 * @address C70A:0464 (phys 0xC7504, 63 bytes, 25 insns)
 * @ghidra undefined4 FUN_c000_7504(undefined2 param_1,int param_2);
 * @calls common_str_copy(F98B:00A0)
 */
uint16_t menu_sto_c70a_0464(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xE9AU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xE9CU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xEC2U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xEC0U)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_04a3 @ C70A:04A3 (phys 0xC7543, 128B, 14 insns)
 * @address C70A:04A3 (phys 0xC7543, 128 bytes, 14 insns)
 * @ghidra byte * FUN_c000_7543(void);
 */
uint16_t menu_sto_c70a_04a3(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0007U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_C75BF;
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xC09U))); return cpu->ax;
L_C75BF:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_0523 @ C70A:0523 (phys 0xC75C3, 45B, 20 insns)
 * @address C70A:0523 (phys 0xC75C3, 45 bytes, 20 insns)
 * @ghidra undefined4 FUN_c000_75c3(undefined2 param_1,int param_2);
 */
uint16_t menu_sto_c70a_0523(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xEB6U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xEB2U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xEB4U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xEU)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U))));
    if (B0_ZF(cpu)) goto L_C75EA;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_C75EC;
L_C75EA:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_C75EC:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_0550 @ C70A:0550 (phys 0xC75F0, 39B, 19 insns)
 * @address C70A:0550 (phys 0xC75F0, 39 bytes, 19 insns)
 * @ghidra void FUN_c000_75f0(void);
 * @calls touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_c70a_0550(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0056U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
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
 * @brief menu_sto_c70a_0577 @ C70A:0577 (phys 0xC7617, 74B, 32 insns)
 * @address C70A:0577 (phys 0xC7617, 74 bytes, 32 insns)
 * @ghidra void FUN_c000_7617(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_c70a_0577(b0_cpu_t *cpu)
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
    cpu->ax = (uint16_t)((uint16_t)0x0013U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x00AAU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_C7649;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0001U));
    goto L_C764E;
L_C7649:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0000U));
L_C764E:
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
 * @brief menu_sto_c70a_05c1 @ C70A:05C1 (phys 0xC7661, 26B, 14 insns)
 * @address C70A:05C1 (phys 0xC7661, 26 bytes, 14 insns)
 * @ghidra bool FUN_c000_7661(void);
 */
uint16_t menu_sto_c70a_05c1(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0xEB8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_C7675;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_C7677;
L_C7675:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_C7677:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_05db @ C70A:05DB (phys 0xC767B, 97B, 35 insns)
 * @address C70A:05DB (phys 0xC767B, 97 bytes, 35 insns)
 * @ghidra void FUN_c000_767b(void);
 */
uint16_t menu_sto_c70a_05db(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_C7686:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x000AU);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_C76D6;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xEB6U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xEB2U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xEB4U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xEU)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U))));
    if (!B0_ZF(cpu)) goto L_C76BE;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xEBCU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xEBEU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    goto L_C76D1;
L_C76BE:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xEBCU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xEBEU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
L_C76D1:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_C7686;
L_C76D6:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_063c @ C70A:063C (phys 0xC76DC, 38B, 18 insns)
 * @address C70A:063C (phys 0xC76DC, 38 bytes, 18 insns)
 * @ghidra bool FUN_c000_76dc(undefined2 param_1,int param_2);
 */
uint16_t menu_sto_c70a_063c(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xEBCU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xEBEU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if (!B0_ZF(cpu)) goto L_C76FC;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_C76FE;
L_C76FC:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_C76FE:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_0662 @ C70A:0662 (phys 0xC7702, 83B, 31 insns)
 * @address C70A:0662 (phys 0xC7702, 83 bytes, 31 insns)
 * @ghidra void FUN_c000_7702(undefined2 param_1,int param_2);
 */
uint16_t menu_sto_c70a_0662(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xEBCU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xEBEU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_C772D;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xEBCU))));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0002U));
    goto L_C7751;
L_C772D:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xEBCU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xEBEU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if (!B0_ZF(cpu)) goto L_C7751;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xEBCU))));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
L_C7751:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_06b5 @ C70A:06B5 (phys 0xC7755, 77B, 31 insns)
 * @address C70A:06B5 (phys 0xC7755, 77 bytes, 31 insns)
 * @ghidra void FUN_c000_7755(void);
 * @calls touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_c70a_06b5(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0024U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_C7762:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x000AU);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_C779C;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xEBCU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xEBEU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if (!B0_ZF(cpu)) goto L_C7797;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)((uint16_t)0x0057U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x24U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_C7797:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_C7762;
L_C779C:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_0702 @ C70A:0702 (phys 0xC77A2, 64B, 26 insns)
 * @address C70A:0702 (phys 0xC77A2, 64 bytes, 26 insns)
 * @ghidra void FUN_c000_77a2(void);
 */
uint16_t menu_sto_c70a_0702(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_C77AD:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x000AU);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_C77DC;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xEBCU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xEBEU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_C77D7;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xEBCU))));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0002U));
L_C77D7:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_C77AD;
L_C77DC:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_1300 @ C70A:1300 (phys 0xC83A0, 31B, 16 insns)
 * @address C70A:1300 (phys 0xC83A0, 31 bytes, 16 insns)
 * @ghidra undefined2 FUN_c000_83a0(undefined2 param_1,int param_2);
 * @calls touch_ui_cdcc_0ef8(CDCC:0EF8)
 */
uint16_t menu_sto_c70a_1300(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_C83B9;
    cpu->ax = (uint16_t)((uint16_t)0x000FU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0EF8U); /* touch_ui_cdcc_0ef8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_C83BB;
L_C83B9:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_C83BB:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_131f @ C70A:131F (phys 0xC83BF, 12B, 9 insns)
 * @address C70A:131F (phys 0xC83BF, 12 bytes, 9 insns)
 * @ghidra undefined2 FUN_c000_83bf(void);
 */
uint16_t menu_sto_c70a_131f(b0_cpu_t *cpu)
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
 * @brief menu_sto_c70a_132b @ C70A:132B (phys 0xC83CB, 310B, 62 insns)
 * @address C70A:132B (phys 0xC83CB, 310 bytes, 62 insns)
 * @ghidra undefined4 FUN_c000_83cb(undefined2 param_1,uint param_2);
 * @calls common_sprintf_b(F8BE:0025)
 */
uint16_t menu_sto_c70a_132b(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x003CU));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    B0_SET_LO(cpu->cx, (uint8_t)0x03U);
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x1C0U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x1C2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    B0_SET_LO(cpu->cx, (uint8_t)0x03U);
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x1C4U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x1C6U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->dx));
    cpu->si = (uint16_t)((uint16_t)(cpu->bp - 0x20U));
    b0_push(cpu, cpu->ss);
    cpu->es = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x38U), (uint16_t)(cpu->si));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x36U), (uint16_t)(cpu->es));
    cpu->di = (uint16_t)((uint16_t)(cpu->bp - 0x34U));
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x3CU), (uint16_t)(cpu->di));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x3AU), (uint16_t)(cpu->ds));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    b0_misc_op(cpu, "cwde ");
    b0_wr8(cpu->es, (uint16_t)(cpu->si), (uint8_t)(B0_AL(cpu)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_C842A;
    goto L_C84C2;
L_C842A:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x93U))); return cpu->ax;
L_C84C2:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x3AU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x3CU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x36U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x38U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x02E1U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1BEU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1BCU)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0018U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x1BCU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x1BEU)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_1461 @ C70A:1461 (phys 0xC8501, 83B, 21 insns)
 * @address C70A:1461 (phys 0xC8501, 83 bytes, 21 insns)
 * @ghidra int FUN_c000_8501(undefined2 param_1,uint param_2);
 * @calls touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_c70a_1461(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_C8541;
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x17AU))); return cpu->ax;
L_C8541:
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
 * @brief menu_sto_c70a_1630 @ C70A:1630 (phys 0xC86D0, 51B, 21 insns)
 * @address C70A:1630 (phys 0xC86D0, 51 bytes, 21 insns)
 * @ghidra void FUN_c000_86d0(void);
 * @calls channel_selector_build_groups(CEF6:0EAC), far_e93e_0af1(E93E:0AF1), touch_ui_cdcc_0109(CDCC:0109)
 */
uint16_t menu_sto_c70a_1630(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x006FU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCEF6U, 0x0EACU); /* channel_selector_build_groups */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x698U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    b0_far_call(cpu, 0xE93EU, 0x0AF1U); /* far_e93e_0af1 */
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (!B0_ZF(cpu)) goto L_C86FF;
    cpu->ax = (uint16_t)((uint16_t)0x023CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0109U); /* touch_ui_cdcc_0109 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_C86FF:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_1663 @ C70A:1663 (phys 0xC8703, 155B, 20 insns)
 * @address C70A:1663 (phys 0xC8703, 155 bytes, 20 insns)
 * @ghidra undefined4 FUN_c000_8703(void);
 */
uint16_t menu_sto_c70a_1663(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0xBU), (uint8_t)((uint8_t)0x00U));
    { uint16_t _ea = (uint16_t)(0x698U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0004U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_C878E;
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x54U))); return cpu->ax;
L_C878E:
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x69CU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x69EU)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_16fe @ C70A:16FE (phys 0xC879E, 471B, 91 insns)
 * @address C70A:16FE (phys 0xC879E, 471 bytes, 91 insns)
 * @ghidra undefined4 FUN_c000_879e(undefined2 param_1,uint param_2);
 * @calls common_sprintf_b(F8BE:0025), common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t menu_sto_c70a_16fe(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x001AU));
    { uint16_t _ea = (uint16_t)(0x698U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_C87B3;
    goto L_C8892;
L_C87B3:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0004U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_C87BE;
    goto L_C8965;
L_C87BE:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xF7U))); return cpu->ax;
L_C8892:
    { uint16_t _ea = (uint16_t)(0x698U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_dec16(cpu, cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_C88CD;
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x1D8U))); return cpu->ax;
L_C88CD:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0004U);
    if (!B0_ZF(cpu)) goto L_C88F3;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0BA4U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x69EU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x69CU)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    goto L_C8965;
L_C88F3:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x6A8U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x002CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x002CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0BD7U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x69EU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x69CU)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0014U));
L_C8965:
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x69CU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x69EU)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_18d5 @ C70A:18D5 (phys 0xC8975, 122B, 17 insns)
 * @address C70A:18D5 (phys 0xC8975, 122 bytes, 17 insns)
 * @ghidra undefined4 FUN_c000_8975(void);
 */
uint16_t menu_sto_c70a_18d5(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x698U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0004U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_C89E1;
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x2BFU))); return cpu->ax;
L_C89E1:
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x69CU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x69EU)));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_194f @ C70A:194F (phys 0xC89EF, 889B, 32 insns)
 * @address C70A:194F (phys 0xC89EF, 889 bytes, 32 insns)
 * @ghidra undefined4 FUN_c000_89ef(undefined2 param_1,int param_2);
 * @calls common_fatal_panic_vector(FFFF:0005)
 */
uint16_t menu_sto_c70a_194f(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x9U), (uint8_t)((uint8_t)0x00U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint8_t)((uint8_t)0x00U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x22U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x698U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0004U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_C8A21;
    goto L_C8D53;
L_C8A21:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x35AU))); return cpu->ax;
L_C8D53:
    b0_far_call(cpu, 0xFFFFU, 0x0005U); /* common_fatal_panic_vector */
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x69CU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x69EU)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_24a0 @ C70A:24A0 (phys 0xC9540, 74B, 32 insns)
 * @address C70A:24A0 (phys 0xC9540, 74 bytes, 32 insns)
 * @ghidra void FUN_c000_9540(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_c70a_24a0(b0_cpu_t *cpu)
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
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0025U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_C956D;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0001U));
    goto L_C9572;
L_C956D:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0000U));
L_C9572:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0079U));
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
 * @brief menu_sto_c70a_24ea @ C70A:24EA (phys 0xC958A, 95B, 45 insns)
 * @address C70A:24EA (phys 0xC958A, 95 bytes, 45 insns)
 * @ghidra void FUN_c000_958a(void);
 * @calls common_sprintf_b(F8BE:0025), common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t menu_sto_c70a_24ea(b0_cpu_t *cpu)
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
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0025U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_C95B5;
    cpu->ax = (uint16_t)((uint16_t)0x04F4U);
    goto L_C95B8;
L_C95B5:
    cpu->ax = (uint16_t)((uint16_t)0x04F8U);
L_C95B8:
    b0_push(cpu, cpu->cs);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x08ADU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x08A4U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0894U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x4EEU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x4ECU)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0014U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_2549 @ C70A:2549 (phys 0xC95E9, 74B, 32 insns)
 * @address C70A:2549 (phys 0xC95E9, 74 bytes, 32 insns)
 * @ghidra void FUN_c000_95e9(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_c70a_2549(b0_cpu_t *cpu)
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
    cpu->ax = (uint16_t)((uint16_t)0x0007U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0025U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_C9616;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0001U));
    goto L_C961B;
L_C9616:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0000U));
L_C961B:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x007AU));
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
 * @brief menu_sto_c70a_2593 @ C70A:2593 (phys 0xC9633, 95B, 45 insns)
 * @address C70A:2593 (phys 0xC9633, 95 bytes, 45 insns)
 * @ghidra void FUN_c000_9633(void);
 * @calls common_sprintf_b(F8BE:0025), common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t menu_sto_c70a_2593(b0_cpu_t *cpu)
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
    cpu->ax = (uint16_t)((uint16_t)0x0007U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0025U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_C965E;
    cpu->ax = (uint16_t)((uint16_t)0x04F4U);
    goto L_C9661;
L_C965E:
    cpu->ax = (uint16_t)((uint16_t)0x04F8U);
L_C9661:
    b0_push(cpu, cpu->cs);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x08D0U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x08C5U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x08B5U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x4EEU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x4ECU)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0014U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_25f2 @ C70A:25F2 (phys 0xC9692, 74B, 32 insns)
 * @address C70A:25F2 (phys 0xC9692, 74 bytes, 32 insns)
 * @ghidra void FUN_c000_9692(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_c70a_25f2(b0_cpu_t *cpu)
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
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0025U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_C96BF;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0001U));
    goto L_C96C4;
L_C96BF:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0000U));
L_C96C4:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0121U));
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
 * @brief menu_sto_c70a_263c @ C70A:263C (phys 0xC96DC, 95B, 45 insns)
 * @address C70A:263C (phys 0xC96DC, 95 bytes, 45 insns)
 * @ghidra void FUN_c000_96dc(void);
 * @calls common_sprintf_b(F8BE:0025), common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t menu_sto_c70a_263c(b0_cpu_t *cpu)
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
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0025U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_C9707;
    cpu->ax = (uint16_t)((uint16_t)0x04F4U);
    goto L_C970A;
L_C9707:
    cpu->ax = (uint16_t)((uint16_t)0x04F8U);
L_C970A:
    b0_push(cpu, cpu->cs);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x08F0U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x08E8U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x08D8U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x4EEU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x4ECU)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0014U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_269b @ C70A:269B (phys 0xC973B, 83B, 31 insns)
 * @address C70A:269B (phys 0xC973B, 83 bytes, 31 insns)
 * @ghidra void FUN_c000_973b(void);
 * @calls touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_c70a_269b(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0079U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0000U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x007AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0000U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0121U));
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
 * @brief menu_sto_c70a_26ee @ C70A:26EE (phys 0xC978E, 16B, 10 insns)
 * @address C70A:26EE (phys 0xC978E, 16 bytes, 10 insns)
 * @ghidra undefined2 FUN_c000_978e(void);
 */
uint16_t menu_sto_c70a_26ee(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x4F0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_26fe @ C70A:26FE (phys 0xC979E, 32B, 16 insns)
 * @address C70A:26FE (phys 0xC979E, 32 bytes, 16 insns)
 * @ghidra void FUN_c000_979e(void);
 * @calls touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_c70a_26fe(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x00AEU));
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
 * @brief menu_sto_c70a_271e @ C70A:271E (phys 0xC97BE, 51B, 27 insns)
 * @address C70A:271E (phys 0xC97BE, 51 bytes, 27 insns)
 * @ghidra bool FUN_c000_97be(undefined2 param_1,int param_2);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t menu_sto_c70a_271e(b0_cpu_t *cpu)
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
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0025U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    if (!B0_ZF(cpu)) goto L_C97E9;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_C97EB;
L_C97E9:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_C97EB:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_2751 @ C70A:2751 (phys 0xC97F1, 38B, 18 insns)
 * @address C70A:2751 (phys 0xC97F1, 38 bytes, 18 insns)
 * @ghidra void FUN_c000_97f1(void);
 * @calls touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_c70a_2751(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0122U));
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
 * @brief menu_sto_c70a_2777 @ C70A:2777 (phys 0xC9817, 21B, 12 insns)
 * @address C70A:2777 (phys 0xC9817, 21 bytes, 12 insns)
 * @ghidra void FUN_c000_9817(void);
 * @calls touch_ui_cdcc_0ef8(CDCC:0EF8)
 */
uint16_t menu_sto_c70a_2777(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0013U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0EF8U); /* touch_ui_cdcc_0ef8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_278c @ C70A:278C (phys 0xC982C, 309B, 60 insns)
 * @address C70A:278C (phys 0xC982C, 309 bytes, 60 insns)
 * @ghidra uint FUN_c000_982c(undefined2 param_1,int param_2);
 * @calls common_sprintf_b(F8BE:0025)
 */
uint16_t menu_sto_c70a_278c(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x003EU));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    B0_SET_LO(cpu->cx, (uint8_t)0x03U);
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x4FCU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x4FEU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->dx));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    B0_SET_LO(cpu->cx, (uint8_t)0x03U);
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x500U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x502U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->dx));
    cpu->si = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ss);
    cpu->es = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x3AU), (uint16_t)(cpu->si));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x38U), (uint16_t)(cpu->es));
    cpu->di = (uint16_t)((uint16_t)(cpu->bp - 0x36U));
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x3EU), (uint16_t)(cpu->di));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x3CU), (uint16_t)(cpu->ds));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    b0_misc_op(cpu, "cwde ");
    b0_wr8(cpu->es, (uint16_t)(cpu->si), (uint8_t)(B0_AL(cpu)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_C988B;
    goto L_C992C;
L_C988B:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x354U))); return cpu->ax;
L_C992C:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x3CU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x3EU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x38U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x3AU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x093CU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x4EEU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x4ECU)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0018U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_28c1 @ C70A:28C1 (phys 0xC9961, 202B, 26 insns)
 * @address C70A:28C1 (phys 0xC9961, 202 bytes, 26 insns)
 * @ghidra uint FUN_c000_9961(undefined2 param_1,uint param_2,undefined2 param_3,int param_4,undefined1 param_5,undefined1 param_6,undefined1 param_7,undefined1 param_8,undefined1 param_9,undefined2 param_10,int param_11);
 * @calls touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_c70a_28c1(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0028U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_C9979;
    goto L_C9A0D;
L_C9979:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x442U))); return cpu->ax;
L_C9A0D:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_C9A25;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x24U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_C9A25:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_2ea0 @ C70A:2EA0 (phys 0xC9F40, 56B, 22 insns)
 * @address C70A:2EA0 (phys 0xC9F40, 56 bytes, 22 insns)
 * @ghidra undefined2 FUN_c000_9f40(undefined2 param_1,int param_2);
 * @calls touch_ui_cdcc_0ef8(CDCC:0EF8)
 */
uint16_t menu_sto_c70a_2ea0(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2DEU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x2ECU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0034U);
    if (!B0_ZF(cpu)) goto L_C9F72;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2DEU)));
    cpu->di = (uint16_t)(cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x2F0U)));
    b0_far_call(cpu, 0xCDCCU, 0x0EF8U); /* touch_ui_cdcc_0ef8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_C9F74;
L_C9F72:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_C9F74:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_2ed8 @ C70A:2ED8 (phys 0xC9F78, 12B, 9 insns)
 * @address C70A:2ED8 (phys 0xC9F78, 12 bytes, 9 insns)
 * @ghidra undefined2 FUN_c000_9f78(void);
 */
uint16_t menu_sto_c70a_2ed8(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0009U);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_2ee4 @ C70A:2EE4 (phys 0xC9F84, 536B, 62 insns)
 * @address C70A:2EE4 (phys 0xC9F84, 536 bytes, 62 insns)
 * @ghidra char * FUN_c000_9f84(undefined2 param_1,uint param_2);
 * @calls common_sprintf_b(F8BE:0025)
 */
uint16_t menu_sto_c70a_2ee4(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x004AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2DEU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x2E4U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x2E6U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2DEU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x2E8U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x2EAU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->dx));
    cpu->si = (uint16_t)((uint16_t)(cpu->bp - 0x2EU));
    b0_push(cpu, cpu->ss);
    cpu->es = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x46U), (uint16_t)(cpu->si));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x44U), (uint16_t)(cpu->es));
    cpu->di = (uint16_t)((uint16_t)(cpu->bp - 0x42U));
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU), (uint16_t)(cpu->di));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x48U), (uint16_t)(cpu->ds));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    b0_misc_op(cpu, "cwde ");
    b0_wr8(cpu->es, (uint16_t)(cpu->si), (uint8_t)(B0_AL(cpu)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0008U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_C9FE9;
    goto L_CA15D;
L_C9FE9:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xB2U))); return cpu->ax;
L_CA15D:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x48U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x44U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x46U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0514U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2E2U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2E0U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0018U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2E0U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2E2U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_30fc @ C70A:30FC (phys 0xCA19C, 130B, 50 insns)
 * @address C70A:30FC (phys 0xCA19C, 130 bytes, 50 insns)
 * @ghidra void FUN_c000_a19c(undefined2 param_1,int param_2);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_c70a_30fc(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0024U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2DEU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x2ECU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0034U);
    if (!B0_ZF(cpu)) goto L_CA1CF;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2DEU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x2EEU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(cpu->ax));
    goto L_CA20B;
L_CA1CF:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0006U);
    if (!B0_ZF(cpu)) goto L_CA1F9;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x24U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0009U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0026U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x392U)));
    goto L_CA208;
L_CA1F9:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2DEU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x2EEU)));
L_CA208:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cpu->ax));
L_CA20B:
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
 * @brief menu_sto_c70a_33f0 @ C70A:33F0 (phys 0xCA490, 9B, 8 insns)
 * @address C70A:33F0 (phys 0xCA490, 9 bytes, 8 insns)
 * @ghidra void FUN_c000_a490(void);
 */
uint16_t menu_sto_c70a_33f0(b0_cpu_t *cpu)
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
 * @brief menu_sto_c70a_33f9 @ C70A:33F9 (phys 0xCA499, 32B, 16 insns)
 * @address C70A:33F9 (phys 0xCA499, 32 bytes, 16 insns)
 * @ghidra void FUN_c000_a499(void);
 * @calls far_fad2_057b(FAD2:057B)
 */
uint16_t menu_sto_c70a_33f9(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x008FU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xFAD2U, 0x057BU); /* far_fad2_057b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_3419 @ C70A:3419 (phys 0xCA4B9, 32B, 14 insns)
 * @address C70A:3419 (phys 0xCA4B9, 32 bytes, 14 insns)
 * @ghidra void FUN_c000_a4b9(undefined2 param_1,int param_2);
 * @calls touch_ui_cdcc_0ef8(CDCC:0EF8)
 */
uint16_t menu_sto_c70a_3419(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xD8U)));
    cpu->di = (uint16_t)(cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xE6U)));
    b0_far_call(cpu, 0xCDCCU, 0x0EF8U); /* touch_ui_cdcc_0ef8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_3439 @ C70A:3439 (phys 0xCA4D9, 12B, 9 insns)
 * @address C70A:3439 (phys 0xCA4D9, 12 bytes, 9 insns)
 * @ghidra undefined2 FUN_c000_a4d9(void);
 */
uint16_t menu_sto_c70a_3439(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_3445 @ C70A:3445 (phys 0xCA4E5, 12B, 9 insns)
 * @address C70A:3445 (phys 0xCA4E5, 12 bytes, 9 insns)
 * @ghidra undefined2 FUN_c000_a4e5(void);
 */
uint16_t menu_sto_c70a_3445(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_3451 @ C70A:3451 (phys 0xCA4F1, 29B, 13 insns)
 * @address C70A:3451 (phys 0xCA4F1, 29 bytes, 13 insns)
 * @ghidra undefined4 FUN_c000_a4f1(undefined2 param_1,int param_2);
 */
uint16_t menu_sto_c70a_3451(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xD8U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xE2U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xE4U)));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_346e @ C70A:346E (phys 0xCA50E, 39B, 17 insns)
 * @address C70A:346E (phys 0xCA50E, 39 bytes, 17 insns)
 * @ghidra void FUN_c000_a50e(void);
 * @calls common_sprintf_b(F8BE:0025)
 */
uint16_t menu_sto_c70a_346e(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0xDEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x030EU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xDCU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xDAU)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_3495 @ C70A:3495 (phys 0xCA535, 50B, 21 insns)
 * @address C70A:3495 (phys 0xCA535, 50 bytes, 21 insns)
 * @ghidra void FUN_c000_a535(undefined2 param_1,int param_2);
 * @calls touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_c70a_3495(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0034U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xD8U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xE6U)));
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
 * @brief menu_sto_c70a_3760 @ C70A:3760 (phys 0xCA800, 26B, 14 insns)
 * @address C70A:3760 (phys 0xCA800, 26 bytes, 14 insns)
 * @ghidra bool FUN_c000_a800(void);
 * @calls far_fad2_0c28(FAD2:0C28)
 */
uint16_t menu_sto_c70a_3760(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_far_call(cpu, 0xFAD2U, 0x0C28U); /* far_fad2_0c28 */
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0008U);
    if (!B0_ZF(cpu)) goto L_CA814;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_CA816;
L_CA814:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_CA816:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_377a @ C70A:377A (phys 0xCA81A, 239B, 16 insns)
 * @address C70A:377A (phys 0xCA81A, 239 bytes, 16 insns)
 * @ghidra int FUN_c000_a81a(int param_1,uint param_2,byte param_3,undefined2 param_4,undefined2 param_5,undefined2 param_6,int param_7);
 * @calls common_fatal_panic_vector(FFFF:0005)
 */
uint16_t menu_sto_c70a_377a(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0006U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_CA82A;
    goto L_CA900;
L_CA82A:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x33U))); return cpu->ax;
L_CA900:
    b0_far_call(cpu, 0xFFFFU, 0x0005U); /* common_fatal_panic_vector */
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_3869 @ C70A:3869 (phys 0xCA909, 354B, 20 insns)
 * @address C70A:3869 (phys 0xCA909, 354 bytes, 20 insns)
 * @ghidra uint FUN_c000_a909(undefined2 param_1,uint param_2);
 * @calls common_fatal_panic_vector(FFFF:0005)
 */
uint16_t menu_sto_c70a_3869(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0005U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_CA91F;
    goto L_CAA5D;
L_CA91F:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x128U))); return cpu->ax;
L_CAA5D:
    b0_far_call(cpu, 0xFFFFU, 0x0005U); /* common_fatal_panic_vector */
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_39cb @ C70A:39CB (phys 0xCAA6B, 247B, 80 insns)
 * @address C70A:39CB (phys 0xCAA6B, 247 bytes, 80 insns)
 * @ghidra uint FUN_c000_aa6b(int param_1,int param_2,undefined2 param_3,undefined4 param_4,int param_5);
 * @calls common_sprintf_b(F8BE:0025), common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t menu_sto_c70a_39cb(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000EU));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    B0_SET_LO(cpu->cx, (uint8_t)0x03U);
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x3D4U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x3D6U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    B0_SET_LO(cpu->cx, (uint8_t)0x03U);
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x3D8U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x3DAU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x06D1U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->cs));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0006U);
    if (!B0_ZF(cpu)) goto L_CAAFF;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xEU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001BU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_CAB33;
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x2D8U))); return cpu->ax;
L_CAAFF:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0007U);
    if (!B0_ZF(cpu)) goto L_CAB33;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xEU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001EU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_CAB28;
    cpu->ax = (uint16_t)((uint16_t)0x06E9U);
    goto L_CAB2B;
L_CAB28:
    cpu->ax = (uint16_t)((uint16_t)0x06ECU);
L_CAB2B:
    b0_push(cpu, cpu->cs);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->dx));
L_CAB33:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x06F0U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x3D2U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x3D0U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0014U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_3ac2 @ C70A:3AC2 (phys 0xCAB62, 72B, 33 insns)
 * @address C70A:3AC2 (phys 0xCAB62, 72 bytes, 33 insns)
 * @ghidra void FUN_c000_ab62(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_c70a_3ac2(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0024U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)((uint16_t)0x00E3U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001EU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_CAB91;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    goto L_CAB94;
L_CAB91:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
L_CAB94:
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
 * @brief menu_sto_c70a_3e70 @ C70A:3E70 (phys 0xCAF10, 21B, 12 insns)
 * @address C70A:3E70 (phys 0xCAF10, 21 bytes, 12 insns)
 * @ghidra void FUN_c000_af10(void);
 * @calls channel_selector_build_groups(CEF6:0EAC)
 */
uint16_t menu_sto_c70a_3e70(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0032U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCEF6U, 0x0EACU); /* channel_selector_build_groups */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_4260 @ C70A:4260 (phys 0xCB300, 21B, 12 insns)
 * @address C70A:4260 (phys 0xCB300, 21 bytes, 12 insns)
 * @ghidra void FUN_c000_b300(void);
 * @calls channel_selector_build_groups(CEF6:0EAC)
 */
uint16_t menu_sto_c70a_4260(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0069U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCEF6U, 0x0EACU); /* channel_selector_build_groups */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_4690 @ C70A:4690 (phys 0xCB730, 21B, 12 insns)
 * @address C70A:4690 (phys 0xCB730, 21 bytes, 12 insns)
 * @ghidra void FUN_c000_b730(void);
 * @calls channel_selector_build_groups(CEF6:0EAC)
 */
uint16_t menu_sto_c70a_4690(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x006AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCEF6U, 0x0EACU); /* channel_selector_build_groups */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_4a90 @ C70A:4A90 (phys 0xCBB30, 50B, 26 insns)
 * @address C70A:4A90 (phys 0xCBB30, 50 bytes, 26 insns)
 * @ghidra bool FUN_c000_bb30(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t menu_sto_c70a_4a90(b0_cpu_t *cpu)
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
    cpu->ax = (uint16_t)((uint16_t)0x001DU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x00C8U);
    if (B0_ZF(cpu)) goto L_CBB5A;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_CBB5C;
L_CBB5A:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_CBB5C:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_4ac2 @ C70A:4AC2 (phys 0xCBB62, 21B, 12 insns)
 * @address C70A:4AC2 (phys 0xCBB62, 21 bytes, 12 insns)
 * @ghidra void FUN_c000_bb62(void);
 * @calls touch_ui_cdcc_0ef8(CDCC:0EF8)
 */
uint16_t menu_sto_c70a_4ac2(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0036U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0EF8U); /* touch_ui_cdcc_0ef8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_4ad7 @ C70A:4AD7 (phys 0xCBB77, 85B, 37 insns)
 * @address C70A:4AD7 (phys 0xCBB77, 85 bytes, 37 insns)
 * @ghidra undefined4 FUN_c000_bb77(void);
 * @calls common_sprintf_b(F8BE:0025), common_trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cef6_00b5(CEF6:00B5)
 */
uint16_t menu_sto_c70a_4ad7(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCEF6U, 0x00B5U); /* touch_ui_cef6_00b5 */
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001DU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x041AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0410U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0400U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x12AU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x128U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0012U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x128U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x12AU)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_4b2c @ C70A:4B2C (phys 0xCBBCC, 118B, 52 insns)
 * @address C70A:4B2C (phys 0xCBBCC, 118 bytes, 52 insns)
 * @ghidra undefined4 FUN_c000_bbcc(undefined2 param_1,int param_2);
 * @calls common_fpu_push_double(F9CA:0011), common_sprintf_b(F8BE:0025), common_sprintf_len(F8BE:004A), common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t menu_sto_c70a_4b2c(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x003AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_fpu_op(cpu, "fld qword ptr [bp - 8]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x041BU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x3AU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x004AU); /* common_sprintf_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x3AU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0438U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0430U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x041FU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x12AU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x128U)));
    b0_far_call(cpu, 0xF8BEU, 0x0025U); /* common_sprintf_b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0016U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x128U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x12AU)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_4ba2 @ C70A:4BA2 (phys 0xCBC42, 21B, 12 insns)
 * @address C70A:4BA2 (phys 0xCBC42, 21 bytes, 12 insns)
 * @ghidra void FUN_c000_bc42(void);
 * @calls channel_selector_build_groups(CEF6:0EAC)
 */
uint16_t menu_sto_c70a_4ba2(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0035U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCEF6U, 0x0EACU); /* channel_selector_build_groups */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_4f80 @ C70A:4F80 (phys 0xCC020, 21B, 12 insns)
 * @address C70A:4F80 (phys 0xCC020, 21 bytes, 12 insns)
 * @ghidra void FUN_c000_c020(void);
 * @calls channel_selector_build_groups(CEF6:0EAC)
 */
uint16_t menu_sto_c70a_4f80(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0068U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCEF6U, 0x0EACU); /* channel_selector_build_groups */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_c70a_53c0 @ C70A:53C0 (phys 0xCC460, 21B, 12 insns)
 * @address C70A:53C0 (phys 0xCC460, 21 bytes, 12 insns)
 * @ghidra void FUN_c000_c460(void);
 * @calls channel_selector_build_groups(CEF6:0EAC)
 */
uint16_t menu_sto_c70a_53c0(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0037U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCEF6U, 0x0EACU); /* channel_selector_build_groups */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_cc85_0000 @ CC85:0000 (phys 0xCC850, 89B, 34 insns)
 * @address CC85:0000 (phys 0xCC850, 89 bytes, 34 insns)
 * @ghidra undefined2 FUN_c000_c850(void);
 * @calls meas_ui_b401_0000(B401:0000), touch_ui_cdcc_0ef8(CDCC:0EF8)
 */
uint16_t menu_sto_cc85_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x6E0U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x6DEU)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xB401U, 0x0000U); /* meas_ui_b401_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)((uint16_t)0x002AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0EF8U); /* touch_ui_cdcc_0ef8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_CC899;
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x6E4U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x6E2U)));
    cpu->ax = (uint16_t)((uint16_t)0x0015U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xB401U, 0x0000U); /* meas_ui_b401_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    goto L_CC8A2;
L_CC899:
    { uint16_t _ea = (uint16_t)(0x6E2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0xFFFFU));
L_CC8A2:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_cc85_0059 @ CC85:0059 (phys 0xCC8A9, 31B, 16 insns)
 * @address CC85:0059 (phys 0xCC8A9, 31 bytes, 16 insns)
 * @ghidra bool FUN_c000_c8a9(undefined2 param_1,uint param_2);
 */
uint16_t menu_sto_cc85_0059(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x6DEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x000FU));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    if (!B0_ZF(cpu)) goto L_CC8C2;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_CC8C4;
L_CC8C2:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_CC8C4:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_cc85_0078 @ CC85:0078 (phys 0xCC8C8, 12B, 9 insns)
 * @address CC85:0078 (phys 0xCC8C8, 12 bytes, 9 insns)
 * @ghidra undefined2 FUN_c000_c8c8(void);
 */
uint16_t menu_sto_cc85_0078(b0_cpu_t *cpu)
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
 * @brief menu_sto_cc85_0084 @ CC85:0084 (phys 0xCC8D4, 49B, 24 insns)
 * @address CC85:0084 (phys 0xCC8D4, 49 bytes, 24 insns)
 * @ghidra undefined4 FUN_c000_c8d4(void);
 * @calls meas_ui_b401_0000(B401:0000)
 */
uint16_t menu_sto_cc85_0084(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xB401U, 0x0000U); /* meas_ui_b401_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x6F2U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x6F4U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_cc85_00b5 @ CC85:00B5 (phys 0xCC905, 39B, 19 insns)
 * @address CC85:00B5 (phys 0xCC905, 39 bytes, 19 insns)
 * @ghidra undefined4 FUN_c000_c905(undefined2 param_1,int param_2);
 */
uint16_t menu_sto_cc85_00b5(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0007U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_CC923;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x6F2U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x6F4U)));
    goto L_CC928;
L_CC923:
    cpu->ax = (uint16_t)((uint16_t)0x0B5AU);
    b0_push(cpu, cpu->cs);
    cpu->dx = (uint16_t)(b0_pop(cpu));
L_CC928:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_cc85_00dc @ CC85:00DC (phys 0xCC92C, 53B, 18 insns)
 * @address CC85:00DC (phys 0xCC92C, 53 bytes, 18 insns)
 * @ghidra undefined2 FUN_c000_c92c(void);
 */
uint16_t menu_sto_cc85_00dc(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x6DEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x000FU));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0004U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_CC95B;
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xFCU))); return cpu->ax;
L_CC95B:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_cc85_0111 @ CC85:0111 (phys 0xCC961, 83B, 25 insns)
 * @address CC85:0111 (phys 0xCC961, 83 bytes, 25 insns)
 * @ghidra uint FUN_c000_c961(undefined2 param_1,int param_2);
 */
uint16_t menu_sto_cc85_0111(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x6DEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x000FU));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0004U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_CC99A;
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x131U))); return cpu->ax;
L_CC99A:
    { uint16_t _ea = (uint16_t)(0x6E2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x0009U));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    if (!B0_ZF(cpu)) goto L_CC9AE;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_CC9B0;
L_CC9AE:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_CC9B0:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_cc85_0164 @ CC85:0164 (phys 0xCC9B4, 329B, 72 insns)
 * @address CC85:0164 (phys 0xCC9B4, 329 bytes, 72 insns)
 * @ghidra void FUN_c000_c9b4(undefined2 param_1,int param_2);
 * @calls common_sprintf_a(F8BE:0000), meas_ui_b401_0000(B401:0000)
 */
uint16_t menu_sto_cc85_0164(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0048U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x46U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x44U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x6DEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x000FU));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if (B0_ZF(cpu)) goto L_CC9DF;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x000FU));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if (!B0_ZF(cpu)) goto L_CC9FD;
L_CC9DF:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x42U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0009U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xB401U, 0x0000U); /* meas_ui_b401_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x48U), (uint16_t)((uint16_t)0x0000U));
L_CC9FD:
    { uint16_t _ea = (uint16_t)(0x6DEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x000FU));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0004U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_CCA12;
    goto L_CCAA4;
L_CCA12:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x1CBU))); return cpu->ax;
L_CCAA4:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x48U), (uint16_t)((uint16_t)0x0002U));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0D20U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x40U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x46U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x44U), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x48U)));
    cpu->si = (uint16_t)(b0_shl16(cpu, cpu->si, (uint8_t)((uint8_t)0x01U)));
    cpu->si = (uint16_t)(b0_shl16(cpu, cpu->si, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x6EAU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->si));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x710U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x70EU)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0D21U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x6E8U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x6E6U)));
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_cc85_02ad @ CC85:02AD (phys 0xCCAFD, 49B, 24 insns)
 * @address CC85:02AD (phys 0xCCAFD, 49 bytes, 24 insns)
 * @ghidra undefined4 FUN_c000_cafd(void);
 * @calls meas_ui_b401_0000(B401:0000)
 */
uint16_t menu_sto_cc85_02ad(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xB401U, 0x0000U); /* meas_ui_b401_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x7A6U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x7A8U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_cc85_02de @ CC85:02DE (phys 0xCCB2E, 63B, 25 insns)
 * @address CC85:02DE (phys 0xCCB2E, 63 bytes, 25 insns)
 * @ghidra void FUN_c000_cb2e(void);
 * @calls common_sprintf_a(F8BE:0000)
 */
uint16_t menu_sto_cc85_02de(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x6DEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    B0_SET_LO(cpu->cx, (uint8_t)0x04U);
    cpu->ax = (uint16_t)(b0_shr16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_and16(cpu, cpu->di, (uint16_t)0x0007U));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x7A8U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x7A6U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0D4DU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x6E8U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x6E6U)));
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_cc85_031d @ CC85:031D (phys 0xCCB6D, 54B, 17 insns)
 * @address CC85:031D (phys 0xCCB6D, 54 bytes, 17 insns)
 * @ghidra undefined2 FUN_c000_cb6d(void);
 */
uint16_t menu_sto_cc85_031d(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x6DEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x000FU));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0006U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_CCB9C;
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x33AU))); return cpu->ax;
L_CCB9C:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_cc85_0353 @ CC85:0353 (phys 0xCCBA3, 123B, 37 insns)
 * @address CC85:0353 (phys 0xCCBA3, 123 bytes, 37 insns)
 * @ghidra undefined4 FUN_c000_cba3(void);
 * @calls common_sprintf_a(F8BE:0000)
 */
uint16_t menu_sto_cc85_0353(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x6DEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x000FU));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0006U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_CCBDE;
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x370U))); return cpu->ax;
L_CCBDE:
    { uint16_t _ea = (uint16_t)(0x6DEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_and16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0080U);
    if (!B0_ZF(cpu)) goto L_CCBEF;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0D91U);
    goto L_CCBF3;
L_CCBEF:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0D9CU);
L_CCBF3:
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0D90U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0D7CU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x6E8U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x6E6U)));
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x6E6U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x6E8U)));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_cc85_03ce @ CC85:03CE (phys 0xCCC1E, 31B, 16 insns)
 * @address CC85:03CE (phys 0xCCC1E, 31 bytes, 16 insns)
 * @ghidra bool FUN_c000_cc1e(void);
 */
uint16_t menu_sto_cc85_03ce(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x6DEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x000FU));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0004U);
    if (!B0_ZF(cpu)) goto L_CCC37;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_CCC39;
L_CCC37:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_CCC39:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_cc85_03ed @ CC85:03ED (phys 0xCCC3D, 133B, 52 insns)
 * @address CC85:03ED (phys 0xCCC3D, 133 bytes, 52 insns)
 * @ghidra void FUN_c000_cc3d(void);
 * @calls common_sprintf_a(F8BE:0000)
 */
uint16_t menu_sto_cc85_03ed(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(0x6DEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x000FU));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0004U);
    if (!B0_ZF(cpu)) goto L_CCC89;
    (void)b0_and16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x1U)), (uint16_t)0x0002U);
    if (B0_ZF(cpu)) goto L_CCC60;
    cpu->ax = (uint16_t)((uint16_t)0x0DA5U);
    goto L_CCC63;
L_CCC60:
    cpu->ax = (uint16_t)((uint16_t)0x0DACU);
L_CCC63:
    b0_push(cpu, cpu->cs);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x6DEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_and16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x1U)), (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_CCC7C;
    cpu->ax = (uint16_t)((uint16_t)0x0DB3U);
    goto L_CCC7F;
L_CCC7C:
    cpu->ax = (uint16_t)((uint16_t)0x0DBEU);
L_CCC7F:
    b0_push(cpu, cpu->cs);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    goto L_CCC99;
L_CCC89:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    cpu->dx = (uint16_t)(cpu->ax);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
L_CCC99:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0DBFU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x6E8U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x6E6U)));
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_cc85_0472 @ CC85:0472 (phys 0xCCCC2, 64B, 25 insns)
 * @address CC85:0472 (phys 0xCCCC2, 64 bytes, 25 insns)
 * @ghidra void FUN_c000_ccc2(void);
 * @calls common_sprintf_a(F8BE:0000)
 */
uint16_t menu_sto_cc85_0472(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x6DEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x1U)));
    B0_SET_LO(cpu->cx, (uint8_t)0x05U);
    cpu->ax = (uint16_t)(b0_shr16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_and16(cpu, cpu->di, (uint16_t)0x0003U));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x7BCU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x7BAU)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0DF2U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x6E8U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x6E6U)));
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_cc85_04b2 @ CC85:04B2 (phys 0xCCD02, 30B, 16 insns)
 * @address CC85:04B2 (phys 0xCCD02, 30 bytes, 16 insns)
 * @ghidra void FUN_c000_cd02(void);
 */
uint16_t menu_sto_cc85_04b2(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x6DEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x1U)));
    B0_SET_LO(cpu->cx, (uint8_t)0x07U);
    cpu->ax = (uint16_t)(b0_shr16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_cc85_04d0 @ CC85:04D0 (phys 0xCCD20, 51B, 22 insns)
 * @address CC85:04D0 (phys 0xCCD20, 51 bytes, 22 insns)
 * @ghidra bool FUN_c000_cd20(void);
 * @calls meas_ui_b401_0000(B401:0000)
 */
uint16_t menu_sto_cc85_04d0(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x6EEU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x6ECU)));
    cpu->ax = (uint16_t)((uint16_t)0x0014U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xB401U, 0x0000U); /* meas_ui_b401_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(0x6ECU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_CCD4D;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_CCD4F;
L_CCD4D:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_CCD4F:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_cc85_0503 @ CC85:0503 (phys 0xCCD53, 32B, 15 insns)
 * @address CC85:0503 (phys 0xCCD53, 32 bytes, 15 insns)
 * @ghidra void FUN_c000_cd53(void);
 * @calls common_sprintf_a(F8BE:0000)
 */
uint16_t menu_sto_cc85_0503(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0E0CU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x6E8U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x6E6U)));
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_cc85_0523 @ CC85:0523 (phys 0xCCD73, 44B, 20 insns)
 * @address CC85:0523 (phys 0xCCD73, 44 bytes, 20 insns)
 * @ghidra void FUN_c000_cd73(void);
 * @calls touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_cc85_0523(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0063U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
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
 * @brief menu_sto_cc85_054f @ CC85:054F (phys 0xCCD9F, 64B, 26 insns)
 * @address CC85:054F (phys 0xCCD9F, 64 bytes, 26 insns)
 * @ghidra void FUN_c000_cd9f(void);
 * @calls menu_sto_cc85_0523(CC85:0523), touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_cc85_054f(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCC85U, 0x0523U); /* menu_sto_cc85_0523 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x6E2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_CCDD9;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0034U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)((uint16_t)0x0002U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_CCDD9:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_cc85_058f @ CC85:058F (phys 0xCCDDF, 118B, 38 insns)
 * @address CC85:058F (phys 0xCCDDF, 118 bytes, 38 insns)
 * @ghidra void FUN_c000_cddf(undefined2 param_1,int param_2);
 * @calls meas_ui_b401_019b(B401:019B), touch_ui_cdcc_0137(CDCC:0137)
 */
uint16_t menu_sto_cc85_058f(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    { uint16_t _ea = (uint16_t)(0x6DEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x000FU));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0004U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_CCE1B;
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x5B2U))); return cpu->ax;
L_CCE1B:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0009U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + 0xAU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0015U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xB401U, 0x019BU); /* meas_ui_b401_019b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0034U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)((uint16_t)0x002AU));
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
 * @brief menu_sto_cc85_0605 @ CC85:0605 (phys 0xCCE55, 25B, 14 insns)
 * @address CC85:0605 (phys 0xCCE55, 25 bytes, 14 insns)
 * @ghidra void FUN_c000_ce55(void);
 * @calls menu_sto_cc85_0523(CC85:0523)
 */
uint16_t menu_sto_cc85_0605(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0FFFU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCC85U, 0x0523U); /* menu_sto_cc85_0523 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_cc85_061e @ CC85:061E (phys 0xCCE6E, 46B, 22 insns)
 * @address CC85:061E (phys 0xCCE6E, 46 bytes, 22 insns)
 * @ghidra void FUN_c000_ce6e(void);
 * @calls menu_sto_cc85_0523(CC85:0523)
 */
uint16_t menu_sto_cc85_061e(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x6DEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_and16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0080U);
    if (!B0_ZF(cpu)) goto L_CCE84;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_CCE86;
L_CCE84:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_CCE86:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0007U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCC85U, 0x0523U); /* menu_sto_cc85_0523 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_cc85_064c @ CC85:064C (phys 0xCCE9C, 43B, 21 insns)
 * @address CC85:064C (phys 0xCCE9C, 43 bytes, 21 insns)
 * @ghidra void FUN_c000_ce9c(void);
 * @calls menu_sto_cc85_0523(CC85:0523)
 */
uint16_t menu_sto_cc85_064c(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x6DEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x1U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x000FU));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0003U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCC85U, 0x0523U); /* menu_sto_cc85_0523 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_cc85_0677 @ CC85:0677 (phys 0xCCEC7, 51B, 24 insns)
 * @address CC85:0677 (phys 0xCCEC7, 51 bytes, 24 insns)
 * @ghidra void FUN_c000_cec7(void);
 * @calls menu_sto_cc85_0523(CC85:0523)
 */
uint16_t menu_sto_cc85_0677(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x6DEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x1U)));
    B0_SET_LO(cpu->cx, (uint8_t)0x05U);
    cpu->ax = (uint16_t)(b0_shr16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0003U));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    cpu->dx = (uint16_t)(b0_sub16(cpu, cpu->dx, cpu->dx));
    b0_div16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x6F0U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->dx);
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCC85U, 0x0523U); /* menu_sto_cc85_0523 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_cc85_06aa @ CC85:06AA (phys 0xCCEFA, 24B, 14 insns)
 * @address CC85:06AA (phys 0xCCEFA, 24 bytes, 14 insns)
 * @ghidra void FUN_c000_cefa(void);
 * @calls menu_sto_cc85_0523(CC85:0523)
 */
uint16_t menu_sto_cc85_06aa(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCC85U, 0x0523U); /* menu_sto_cc85_0523 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief menu_sto_cc85_06c2 @ CC85:06C2 (phys 0xCCF12, 28B, 14 insns)
 * @address CC85:06C2 (phys 0xCCF12, 28 bytes, 14 insns)
 * @ghidra void FUN_c000_cf12(void);
 * @calls menu_sto_cc85_0523(CC85:0523)
 */
uint16_t menu_sto_cc85_06c2(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x6ECU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0014U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xCC85U, 0x0523U); /* menu_sto_cc85_0523 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}
