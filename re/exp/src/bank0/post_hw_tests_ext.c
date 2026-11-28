/**
 * @file post_hw_tests_ext.c
 * @brief Tektronix 11801 Executive Processor (EXP Bank 0) — POST [9..23] & Extended Hardware Self-Tests (Complete).
 *
 * Complete C99 reconstruction of all remaining POST and Extended Hardware
 * Self-Test routines in ROM 0x82B50..0x8D1FF (U240/U230): diagnostic graphics,
 * NVRAM/DRAM/expansion RAM, 8279/front-panel, Centronics, DUART, GPIB, WCA.
 * Complements post_hw_tests.c.
 *
 * Functions reconstructed in this module: 177
 */

#include "bank0_internal.h"

/**
 * @brief post_hw_82b5_0104 @ 82B5:0104 (phys 0x82C54, 61B, 24 insns)
 * @address 82B5:0104 (phys 0x82C54, 61 bytes, 24 insns)
 * @ghidra undefined1 * FUN_8000_2c54(undefined2 param_1,undefined1 *param_2);
 * @calls common_str_copy(F98B:00A0), common_str_len(F98B:00E6)
 */
uint16_t post_hw_82b5_0104(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xF98BU, 0x00E6U); /* common_str_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), cpu->ax)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x20U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_82b5_0141 @ 82B5:0141 (phys 0x82C91, 113B, 42 insns)
 * @address 82B5:0141 (phys 0x82C91, 113 bytes, 42 insns)
 * @ghidra void FUN_8000_2c91(undefined2 param_1,undefined2 param_2,undefined2 param_3);
 * @calls common_str_copy(F98B:00A0), common_str_len(F98B:00E6), dmm_9829_0000(9829:0000)
 */
uint16_t post_hw_82b5_0141(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xF98BU, 0x00E6U); /* common_str_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
L_82CAF:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_82CC6;
    { uint16_t _ea = (uint16_t)(0x2E0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x20U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    goto L_82CAF;
L_82CC6:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_sar16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)((uint16_t)0x001BU);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->di));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2E0U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2E2U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9829U, 0x0000U); /* dmm_9829_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_82b5_01b2 @ 82B5:01B2 (phys 0x82D02, 40B, 20 insns)
 * @address 82B5:01B2 (phys 0x82D02, 40 bytes, 20 insns)
 * @ghidra void FUN_8000_2d02(undefined2 param_1,undefined2 param_2,undefined2 param_3);
 * @calls diag_draw_polygons(82B5:0000), post_hw_82b5_0141(82B5:0141)
 */
uint16_t post_hw_82b5_01b2(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x02E4U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x82B5U, 0x0000U); /* diag_draw_polygons */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x82B5U, 0x0141U); /* post_hw_82b5_0141 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_82b5_01da @ 82B5:01DA (phys 0x82D2A, 211B, 85 insns)
 * @address 82B5:01DA (phys 0x82D2A, 211 bytes, 85 insns)
 * @ghidra void FUN_8000_2d2a(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,undefined2 param_5);
 * @calls dss_81ab_0000(81AB:0000), dss_81b4_0000(81B4:0000), dss_81d0_0000(81D0:0000), dss_81db_0000(81DB:0000), post_hw_82b5_0104(82B5:0104), post_hw_82b5_0141(82B5:0141)
 */
uint16_t post_hw_82b5_01da(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x007EU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x81DBU, 0x0000U); /* dss_81db_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x26U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x81B4U, 0x0000U); /* dss_81b4_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x38U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x81ABU, 0x0000U); /* dss_81ab_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x46U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x81D0U, 0x0000U); /* dss_81d0_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x7EU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x82B5U, 0x0104U); /* post_hw_82b5_0104 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x48U), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x26U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->dx);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU)));
    b0_far_call(cpu, 0x82B5U, 0x0104U); /* post_hw_82b5_0104 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x48U), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x38U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->dx);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU)));
    b0_far_call(cpu, 0x82B5U, 0x0104U); /* post_hw_82b5_0104 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x48U), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x46U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->dx);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU)));
    b0_far_call(cpu, 0x82B5U, 0x0104U); /* post_hw_82b5_0104 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x48U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU)))));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4AU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x7EU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x82B5U, 0x0141U); /* post_hw_82b5_0141 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_82b5_02ad @ 82B5:02AD (phys 0x82DFD, 46B, 22 insns)
 * @address 82B5:02AD (phys 0x82DFD, 46 bytes, 22 insns)
 * @ghidra void FUN_8000_2dfd(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,undefined2 param_5);
 * @calls diag_draw_polygons(82B5:0000), post_hw_82b5_01da(82B5:01DA)
 */
uint16_t post_hw_82b5_02ad(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x02E4U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x82B5U, 0x0000U); /* diag_draw_polygons */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x82B5U, 0x01DAU); /* post_hw_82b5_01da */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_82e5_0000 @ 82E5:0000 (phys 0x82E50, 54B, 22 insns)
 * @address 82E5:0000 (phys 0x82E50, 54 bytes, 22 insns)
 * @ghidra void FUN_8000_2e50(void);
 * @calls far_f5f3_0a17(F5F3:0A17), far_f5f3_0ab2(F5F3:0AB2), far_f5f3_0b4f(F5F3:0B4F), far_f5f3_0b61(F5F3:0B61), far_f5f3_0b73(F5F3:0B73)
 */
uint16_t post_hw_82e5_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_far_call(cpu, 0xF5F3U, 0x0B73U); /* far_f5f3_0b73 */
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (!B0_ZF(cpu)) goto L_82E71;
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF5F3U, 0x0AB2U); /* far_f5f3_0ab2 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_far_call(cpu, 0xF5F3U, 0x0B4FU); /* far_f5f3_0b4f */
    goto L_82E82;
L_82E71:
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF5F3U, 0x0A17U); /* far_f5f3_0a17 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_far_call(cpu, 0xF5F3U, 0x0B61U); /* far_f5f3_0b61 */
L_82E82:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_82e9_0000 @ 82E9:0000 (phys 0x82E90, 265B, 94 insns)
 * @address 82E9:0000 (phys 0x82E90, 265 bytes, 94 insns)
 * @ghidra void FUN_8000_2e90(undefined2 param_1,int *param_2,uint *param_3,uint *param_4,uint *param_5,uint param_6);
 * @calls dss_81b4_0000(81B4:0000)
 */
uint16_t post_hw_82e9_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0026U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_dec16(cpu, cpu->ax));
    B0_SET_LO(cpu->cx, (uint8_t)0x04U);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x10AU))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x10CU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_dec16(cpu, cpu->ax));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si + 0xCU))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x24U), (uint16_t)(cpu->ax));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x112U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x10EU))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x110U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x1EU); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x12U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_dec16(cpu, cpu->ax));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si + 0xDU))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x26U), (uint16_t)(cpu->ax));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x118U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x114U))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x116U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x22U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x16U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x22U); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si + 0x10U)));
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_82F0F;
    goto L_82F93;
L_82F0F:
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x12U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x1EU); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si + 0xFU)));
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_82F93;
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
L_82F27:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si + 0xEU)));
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_82F72;
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
L_82F3B:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0010U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0008U);
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_82F54;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xBU)), (uint8_t)0x4EU);
    if (B0_ZF(cpu)) goto L_82F3B;
L_82F54:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0008U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_82F72;
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x10AU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x10CU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
L_82F72:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x81B4U, 0x0000U); /* dss_81b4_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x9U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x1AU)));
    if (!B0_ZF(cpu)) goto L_82F27;
L_82F93:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_82e9_0120 @ 82E9:0120 (phys 0x82FB0, 35B, 18 insns)
 * @address 82E9:0120 (phys 0x82FB0, 35 bytes, 18 insns)
 * @ghidra void FUN_8000_2fb0(void);
 * @calls post_hw_830d_0000(830D:0000)
 */
uint16_t post_hw_82e9_0120(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0200U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x830DU, 0x0000U); /* post_hw_830d_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_82e9_0143 @ 82E9:0143 (phys 0x82FD3, 35B, 18 insns)
 * @address 82E9:0143 (phys 0x82FD3, 35 bytes, 18 insns)
 * @ghidra void FUN_8000_2fd3(void);
 * @calls post_hw_830d_0000(830D:0000)
 */
uint16_t post_hw_82e9_0143(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0400U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x830DU, 0x0000U); /* post_hw_830d_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_82e9_0166 @ 82E9:0166 (phys 0x82FF6, 35B, 18 insns)
 * @address 82E9:0166 (phys 0x82FF6, 35 bytes, 18 insns)
 * @ghidra void FUN_8000_2ff6(void);
 * @calls post_hw_830d_0000(830D:0000)
 */
uint16_t post_hw_82e9_0166(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3100U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x830DU, 0x0000U); /* post_hw_830d_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_82e9_0189 @ 82E9:0189 (phys 0x83019, 35B, 18 insns)
 * @address 82E9:0189 (phys 0x83019, 35 bytes, 18 insns)
 * @ghidra void FUN_8000_3019(void);
 * @calls post_hw_830d_0000(830D:0000)
 */
uint16_t post_hw_82e9_0189(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0A00U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x830DU, 0x0000U); /* post_hw_830d_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8302_001c @ 8302:001C (phys 0x8303C, 35B, 18 insns)
 * @address 8302:001C (phys 0x8303C, 35 bytes, 18 insns)
 * @ghidra void FUN_8000_303c(void);
 * @calls post_hw_830d_0000(830D:0000)
 */
uint16_t post_hw_8302_001c(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4100U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x830DU, 0x0000U); /* post_hw_830d_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8302_003f @ 8302:003F (phys 0x8305F, 35B, 18 insns)
 * @address 8302:003F (phys 0x8305F, 35 bytes, 18 insns)
 * @ghidra void FUN_8000_305f(void);
 * @calls post_hw_830d_0000(830D:0000)
 */
uint16_t post_hw_8302_003f(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x6200U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x830DU, 0x0000U); /* post_hw_830d_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8302_0062 @ 8302:0062 (phys 0x83082, 35B, 18 insns)
 * @address 8302:0062 (phys 0x83082, 35 bytes, 18 insns)
 * @ghidra void FUN_8000_3082(void);
 * @calls post_hw_830d_0000(830D:0000)
 */
uint16_t post_hw_8302_0062(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0007U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1800U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x830DU, 0x0000U); /* post_hw_830d_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8302_0085 @ 8302:0085 (phys 0x830A5, 35B, 18 insns)
 * @address 8302:0085 (phys 0x830A5, 35 bytes, 18 insns)
 * @ghidra void FUN_8000_30a5(void);
 * @calls post_hw_830d_0000(830D:0000)
 */
uint16_t post_hw_8302_0085(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3700U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x830DU, 0x0000U); /* post_hw_830d_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_830d_0000 @ 830D:0000 (phys 0x830D0, 260B, 92 insns)
 * @address 830D:0000 (phys 0x830D0, 260 bytes, 92 insns)
 * @ghidra void FUN_8000_30d0(undefined2 param_1,int param_2,uint param_3,uint param_4,undefined1 *param_5);
 * @calls common_io_in16_ptr(E07C:0000), common_io_out16(E07D:0000)
 */
uint16_t post_hw_830d_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(b0_sub16(cpu, cpu->dx, cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x10U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0x0000U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x20U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0xA000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
L_83107:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    if (!B0_CF(cpu)) goto L_83136;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x104U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x106U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07CU, 0x0000U); /* common_io_in16_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    goto L_83107;
L_83136:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
L_8313B:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    if (!B0_CF(cpu)) goto L_83168;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x104U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x106U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    goto L_8313B;
L_83168:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
L_8316D:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    if (!B0_CF(cpu)) goto L_831BF;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x104U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x106U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_83191:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    if (!B0_CF(cpu)) goto L_831BA;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x104U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x106U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_83191;
L_831BA:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    goto L_8316D;
L_831BF:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0xA000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8326_0000 @ 8326:0000 (phys 0x83260, 185B, 73 insns)
 * @address 8326:0000 (phys 0x83260, 185 bytes, 73 insns)
 * @ghidra void FUN_8000_3260(void);
 * @calls common_io_out8(E07F:0000)
 */
uint16_t post_hw_8326_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x8004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x8020U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_83289:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0008U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_832A4;
    cpu->ax = (uint16_t)((uint16_t)0x0060U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0200U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_83289;
L_832A4:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_832A9:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0008U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_832C4;
    cpu->ax = (uint16_t)((uint16_t)0x0060U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0400U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_832A9;
L_832C4:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_832C9:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0008U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_832E4;
    cpu->ax = (uint16_t)((uint16_t)0x0060U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0900U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_832C9;
L_832E4:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3200U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0070U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00B0U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8331_000a @ 8331:000A (phys 0x8331A, 12B, 10 insns)
 * @address 8331:000A (phys 0x8331A, 12 bytes, 10 insns)
 * @ghidra void FUN_8000_331a(void);
 */
uint16_t post_hw_8331_000a(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->flags |= B0_FLAG_IF;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8332_0006 @ 8332:0006 (phys 0x83326, 12B, 10 insns)
 * @address 8332:0006 (phys 0x83326, 12 bytes, 10 insns)
 * @ghidra void FUN_8000_3326(void);
 */
uint16_t post_hw_8332_0006(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->flags &= (uint16_t)~B0_FLAG_IF;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8332_0020 @ 8332:0020 (phys 0x83340, 67B, 31 insns)
 * @address 8332:0020 (phys 0x83340, 67 bytes, 31 insns)
 * @ghidra void FUN_8000_3340(undefined2 param_1,char *param_2);
 * @calls far_e1d4_0000(E1D4:0000), far_e1d4_0092(E1D4:0092)
 */
uint16_t post_hw_8332_0020(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0xC000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xE1D4U, 0x0000U); /* far_e1d4_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (!B0_ZF(cpu)) goto L_8337F;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0xC000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xE1D4U, 0x0092U); /* far_e1d4_0092 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_8337F:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8332_0063 @ 8332:0063 (phys 0x83383, 67B, 31 insns)
 * @address 8332:0063 (phys 0x83383, 67 bytes, 31 insns)
 * @ghidra void FUN_8000_3383(undefined2 param_1,char *param_2);
 * @calls far_e1d4_0000(E1D4:0000), far_e1d4_0092(E1D4:0092)
 */
uint16_t post_hw_8332_0063(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0xA000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xE1D4U, 0x0000U); /* far_e1d4_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (!B0_ZF(cpu)) goto L_833C2;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0xA000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xE1D4U, 0x0092U); /* far_e1d4_0092 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_833C2:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8332_00a6 @ 8332:00A6 (phys 0x833C6, 67B, 31 insns)
 * @address 8332:00A6 (phys 0x833C6, 67 bytes, 31 insns)
 * @ghidra void FUN_8000_33c6(undefined2 param_1,char *param_2);
 * @calls far_e1d4_0000(E1D4:0000), far_e1d4_0092(E1D4:0092)
 */
uint16_t post_hw_8332_00a6(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x8000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xE1D4U, 0x0000U); /* far_e1d4_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (!B0_ZF(cpu)) goto L_83405;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x8000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xE1D4U, 0x0092U); /* far_e1d4_0092 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_83405:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8332_00e9 @ 8332:00E9 (phys 0x83409, 65B, 31 insns)
 * @address 8332:00E9 (phys 0x83409, 65 bytes, 31 insns)
 * @ghidra void FUN_8000_3409(undefined2 param_1,char *param_2);
 * @calls far_e1d4_0000(E1D4:0000), far_e1d4_0092(E1D4:0092)
 */
uint16_t post_hw_8332_00e9(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0xC000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xE1D4U, 0x0000U); /* far_e1d4_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (!B0_ZF(cpu)) goto L_83446;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0xC000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xE1D4U, 0x0092U); /* far_e1d4_0092 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_83446:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8332_012a @ 8332:012A (phys 0x8344A, 65B, 31 insns)
 * @address 8332:012A (phys 0x8344A, 65 bytes, 31 insns)
 * @ghidra void FUN_8000_344a(undefined2 param_1,char *param_2);
 * @calls far_e1d4_0000(E1D4:0000), far_e1d4_0092(E1D4:0092)
 */
uint16_t post_hw_8332_012a(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0xA000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xE1D4U, 0x0000U); /* far_e1d4_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (!B0_ZF(cpu)) goto L_83487;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0xA000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xE1D4U, 0x0092U); /* far_e1d4_0092 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_83487:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8332_0170 @ 8332:0170 (phys 0x83490, 67B, 31 insns)
 * @address 8332:0170 (phys 0x83490, 67 bytes, 31 insns)
 * @ghidra void FUN_8000_3490(undefined2 param_1,char *param_2);
 * @calls far_e1d4_0000(E1D4:0000), far_e1d4_0092(E1D4:0092)
 */
uint16_t post_hw_8332_0170(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0xC000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xE1D4U, 0x0000U); /* far_e1d4_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (!B0_ZF(cpu)) goto L_834CF;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0xC000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xE1D4U, 0x0092U); /* far_e1d4_0092 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_834CF:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8332_01b3 @ 8332:01B3 (phys 0x834D3, 67B, 31 insns)
 * @address 8332:01B3 (phys 0x834D3, 67 bytes, 31 insns)
 * @ghidra void FUN_8000_34d3(undefined2 param_1,char *param_2);
 * @calls far_e1d4_0000(E1D4:0000), far_e1d4_0092(E1D4:0092)
 */
uint16_t post_hw_8332_01b3(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0xA000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xE1D4U, 0x0000U); /* far_e1d4_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (!B0_ZF(cpu)) goto L_83512;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0xA000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xE1D4U, 0x0092U); /* far_e1d4_0092 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_83512:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8332_01f6 @ 8332:01F6 (phys 0x83516, 67B, 31 insns)
 * @address 8332:01F6 (phys 0x83516, 67 bytes, 31 insns)
 * @ghidra void FUN_8000_3516(undefined2 param_1,char *param_2);
 * @calls far_e1d4_0000(E1D4:0000), far_e1d4_0092(E1D4:0092)
 */
uint16_t post_hw_8332_01f6(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x8000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xE1D4U, 0x0000U); /* far_e1d4_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (!B0_ZF(cpu)) goto L_83555;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x8000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xE1D4U, 0x0092U); /* far_e1d4_0092 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_83555:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8332_0239 @ 8332:0239 (phys 0x83559, 65B, 31 insns)
 * @address 8332:0239 (phys 0x83559, 65 bytes, 31 insns)
 * @ghidra void FUN_8000_3559(undefined2 param_1,char *param_2);
 * @calls far_e1d4_0000(E1D4:0000), far_e1d4_0092(E1D4:0092)
 */
uint16_t post_hw_8332_0239(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0xC000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xE1D4U, 0x0000U); /* far_e1d4_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (!B0_ZF(cpu)) goto L_83596;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0xC000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xE1D4U, 0x0092U); /* far_e1d4_0092 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_83596:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8332_027a @ 8332:027A (phys 0x8359A, 65B, 31 insns)
 * @address 8332:027A (phys 0x8359A, 65 bytes, 31 insns)
 * @ghidra void FUN_8000_359a(undefined2 param_1,char *param_2);
 * @calls far_e1d4_0000(E1D4:0000), far_e1d4_0092(E1D4:0092)
 */
uint16_t post_hw_8332_027a(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0xA000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xE1D4U, 0x0000U); /* far_e1d4_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (!B0_ZF(cpu)) goto L_835D7;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0xA000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xE1D4U, 0x0092U); /* far_e1d4_0092 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_835D7:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8332_02c0 @ 8332:02C0 (phys 0x835E0, 71B, 33 insns)
 * @address 8332:02C0 (phys 0x835E0, 71 bytes, 33 insns)
 * @ghidra void FUN_8000_35e0(undefined2 param_1,char *param_2);
 * @calls far_e1d4_0000(E1D4:0000), far_e1d4_012e(E1D4:012E)
 */
uint16_t post_hw_8332_02c0(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0xC000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xE1D4U, 0x0000U); /* far_e1d4_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (!B0_ZF(cpu)) goto L_83623;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x00DAU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0xC000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000CU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xE1D4U, 0x012EU); /* far_e1d4_012e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
L_83623:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8332_0307 @ 8332:0307 (phys 0x83627, 71B, 33 insns)
 * @address 8332:0307 (phys 0x83627, 71 bytes, 33 insns)
 * @ghidra void FUN_8000_3627(undefined2 param_1,char *param_2);
 * @calls far_e1d4_0000(E1D4:0000), far_e1d4_012e(E1D4:012E)
 */
uint16_t post_hw_8332_0307(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0xA000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xE1D4U, 0x0000U); /* far_e1d4_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (!B0_ZF(cpu)) goto L_8366A;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x00BAU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0xA000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000CU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xE1D4U, 0x012EU); /* far_e1d4_012e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
L_8366A:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8332_034e @ 8332:034E (phys 0x8366E, 71B, 33 insns)
 * @address 8332:034E (phys 0x8366E, 71 bytes, 33 insns)
 * @ghidra void FUN_8000_366e(undefined2 param_1,char *param_2);
 * @calls far_e1d4_0000(E1D4:0000), far_e1d4_012e(E1D4:012E)
 */
uint16_t post_hw_8332_034e(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x8000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xE1D4U, 0x0000U); /* far_e1d4_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (!B0_ZF(cpu)) goto L_836B1;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x009AU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x8000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000CU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xE1D4U, 0x012EU); /* far_e1d4_012e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
L_836B1:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8332_0395 @ 8332:0395 (phys 0x836B5, 69B, 33 insns)
 * @address 8332:0395 (phys 0x836B5, 69 bytes, 33 insns)
 * @ghidra void FUN_8000_36b5(undefined2 param_1,char *param_2);
 * @calls far_e1d4_0000(E1D4:0000), far_e1d4_012e(E1D4:012E)
 */
uint16_t post_hw_8332_0395(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0xC000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xE1D4U, 0x0000U); /* far_e1d4_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (!B0_ZF(cpu)) goto L_836F6;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x00D8U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0xC000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000CU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xE1D4U, 0x012EU); /* far_e1d4_012e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
L_836F6:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8332_03da @ 8332:03DA (phys 0x836FA, 69B, 33 insns)
 * @address 8332:03DA (phys 0x836FA, 69 bytes, 33 insns)
 * @ghidra void FUN_8000_36fa(undefined2 param_1,char *param_2);
 * @calls far_e1d4_0000(E1D4:0000), far_e1d4_012e(E1D4:012E)
 */
uint16_t post_hw_8332_03da(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0xA000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xE1D4U, 0x0000U); /* far_e1d4_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (!B0_ZF(cpu)) goto L_8373B;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x00B8U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0xA000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000CU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xE1D4U, 0x012EU); /* far_e1d4_012e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
L_8373B:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8332_0420 @ 8332:0420 (phys 0x83740, 71B, 33 insns)
 * @address 8332:0420 (phys 0x83740, 71 bytes, 33 insns)
 * @ghidra void FUN_8000_3740(undefined2 param_1,char *param_2);
 * @calls far_e1d4_0000(E1D4:0000), far_e1d4_012e(E1D4:012E)
 */
uint16_t post_hw_8332_0420(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0xC000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xE1D4U, 0x0000U); /* far_e1d4_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (!B0_ZF(cpu)) goto L_83783;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x00DBU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0xC000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000DU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xE1D4U, 0x012EU); /* far_e1d4_012e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
L_83783:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8332_0467 @ 8332:0467 (phys 0x83787, 71B, 33 insns)
 * @address 8332:0467 (phys 0x83787, 71 bytes, 33 insns)
 * @ghidra void FUN_8000_3787(undefined2 param_1,char *param_2);
 * @calls far_e1d4_0000(E1D4:0000), far_e1d4_012e(E1D4:012E)
 */
uint16_t post_hw_8332_0467(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0xA000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xE1D4U, 0x0000U); /* far_e1d4_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (!B0_ZF(cpu)) goto L_837CA;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x00BBU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0xA000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000DU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xE1D4U, 0x012EU); /* far_e1d4_012e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
L_837CA:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8332_04ae @ 8332:04AE (phys 0x837CE, 71B, 33 insns)
 * @address 8332:04AE (phys 0x837CE, 71 bytes, 33 insns)
 * @ghidra void FUN_8000_37ce(undefined2 param_1,char *param_2);
 * @calls far_e1d4_0000(E1D4:0000), far_e1d4_012e(E1D4:012E)
 */
uint16_t post_hw_8332_04ae(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x8000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xE1D4U, 0x0000U); /* far_e1d4_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (!B0_ZF(cpu)) goto L_83811;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x009BU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x8000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000DU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xE1D4U, 0x012EU); /* far_e1d4_012e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
L_83811:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8332_04f5 @ 8332:04F5 (phys 0x83815, 69B, 33 insns)
 * @address 8332:04F5 (phys 0x83815, 69 bytes, 33 insns)
 * @ghidra void FUN_8000_3815(undefined2 param_1,char *param_2);
 * @calls far_e1d4_0000(E1D4:0000), far_e1d4_012e(E1D4:012E)
 */
uint16_t post_hw_8332_04f5(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0xC000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xE1D4U, 0x0000U); /* far_e1d4_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (!B0_ZF(cpu)) goto L_83856;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x00D9U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0xC000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000DU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xE1D4U, 0x012EU); /* far_e1d4_012e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
L_83856:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8332_053a @ 8332:053A (phys 0x8385A, 69B, 33 insns)
 * @address 8332:053A (phys 0x8385A, 69 bytes, 33 insns)
 * @ghidra void FUN_8000_385a(undefined2 param_1,char *param_2);
 * @calls far_e1d4_0000(E1D4:0000), far_e1d4_012e(E1D4:012E)
 */
uint16_t post_hw_8332_053a(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0xA000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xE1D4U, 0x0000U); /* far_e1d4_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (!B0_ZF(cpu)) goto L_8389B;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x00B9U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0xA000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000DU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xE1D4U, 0x012EU); /* far_e1d4_012e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
L_8389B:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_838a_0000 @ 838A:0000 (phys 0x838A0, 134B, 44 insns)
 * @address 838A:0000 (phys 0x838A0, 134 bytes, 44 insns)
 * @ghidra void FUN_8000_38a0(undefined2 param_1,undefined1 *param_2);
 * @calls far_e061_0000(E061:0000)
 */
uint16_t post_hw_838a_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x52EU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x52CU)));
    b0_far_call(cpu, 0xE061U, 0x0000U); /* far_e061_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x2152U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0x2152U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    { uint16_t _ea = (uint16_t)(0x530U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xDEADU);
    if (B0_ZF(cpu)) goto L_83905;
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x532U)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xE061U, 0x0000U); /* far_e061_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0xDEADU));
    { uint16_t _ea = (uint16_t)(0x530U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    goto L_83922;
L_83905:
    { uint16_t _ea = (uint16_t)(0x52CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x2152U);
    if (B0_ZF(cpu)) goto L_83922;
    { uint16_t _ea = (uint16_t)(0x52CU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x32U));
L_83922:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_838a_0086 @ 838A:0086 (phys 0x83926, 33B, 14 insns)
 * @address 838A:0086 (phys 0x83926, 33 bytes, 14 insns)
 * @ghidra void FUN_8000_3926(undefined2 param_1,undefined2 param_2,undefined2 param_3);
 * @calls far_e1d4_01e6(E1D4:01E6)
 */
uint16_t post_hw_838a_0086(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x532U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x530U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xE1D4U, 0x01E6U); /* far_e1d4_01e6 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_838a_00a7 @ 838A:00A7 (phys 0x83947, 140B, 55 insns)
 * @address 838A:00A7 (phys 0x83947, 140 bytes, 55 insns)
 * @ghidra void FUN_8000_3947(undefined2 param_1,char *param_2);
 * @calls post_hw_8538_0000(8538:0000), post_hw_8542_0000(8542:0000), post_hw_8553_0000(8553:0000), post_hw_8555_0000(8555:0000)
 */
uint16_t post_hw_838a_00a7(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x530U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x532U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x2000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8538U, 0x0000U); /* post_hw_8538_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (!B0_ZF(cpu)) goto L_839CD;
    cpu->ax = (uint16_t)((uint16_t)0x2000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0x8553U, 0x0000U); /* post_hw_8553_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x2000U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0x8542U, 0x0000U); /* post_hw_8542_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)((uint16_t)0x2000U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)((uint16_t)0x4000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8555U, 0x0000U); /* post_hw_8555_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_839CD:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_838a_0133 @ 838A:0133 (phys 0x839D3, 162B, 54 insns)
 * @address 838A:0133 (phys 0x839D3, 162 bytes, 54 insns)
 * @ghidra void FUN_8000_39d3(undefined2 param_1,undefined1 *param_2);
 * @calls common_switch_ram_bank(EFEB:0618), far_e061_0000(E061:0000)
 */
uint16_t post_hw_838a_0133(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEFEBU, 0x0618U); /* common_switch_ram_bank */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x536U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x534U)));
    b0_far_call(cpu, 0xE061U, 0x0000U); /* far_e061_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x2152U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0x2152U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    { uint16_t _ea = (uint16_t)(0x538U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xDEADU);
    if (B0_ZF(cpu)) goto L_83A47;
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x53AU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xE061U, 0x0000U); /* far_e061_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0xDEADU));
    { uint16_t _ea = (uint16_t)(0x538U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    goto L_83A64;
L_83A47:
    { uint16_t _ea = (uint16_t)(0x534U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x2152U);
    if (B0_ZF(cpu)) goto L_83A64;
    { uint16_t _ea = (uint16_t)(0x534U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x32U));
L_83A64:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_far_call(cpu, 0xEFEBU, 0x0618U); /* common_switch_ram_bank */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_838a_01d5 @ 838A:01D5 (phys 0x83A75, 191B, 68 insns)
 * @address 838A:01D5 (phys 0x83A75, 191 bytes, 68 insns)
 * @ghidra void FUN_8000_3a75(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,undefined2 param_5,undefined2 param_6,undefined2 param_7);
 * @calls common_switch_ram_bank(EFEB:0618), post_hw_8542_0000(8542:0000), post_hw_8553_0000(8553:0000), post_hw_8555_0000(8555:0000)
 */
uint16_t post_hw_838a_01d5(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEFEBU, 0x0618U); /* common_switch_ram_bank */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x538U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x53AU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0002U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0xBAD2U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0002U)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0xBAD1U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xEFEBU, 0x0618U); /* common_switch_ram_bank */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cpu->ax = (uint16_t)((uint16_t)0x4000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_far_call(cpu, 0x8553U, 0x0000U); /* post_hw_8553_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_far_call(cpu, 0x8542U, 0x0000U); /* post_hw_8542_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)((uint16_t)0x4000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8555U, 0x0000U); /* post_hw_8555_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEFEBU, 0x0618U); /* common_switch_ram_bank */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0002U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_838a_0294 @ 838A:0294 (phys 0x83B34, 133B, 55 insns)
 * @address 838A:0294 (phys 0x83B34, 133 bytes, 55 insns)
 * @ghidra void FUN_8000_3b34(undefined2 param_1,undefined2 param_2,char *param_3);
 * @calls common_switch_ram_bank(EFEB:0618), post_hw_838a_01d5(838A:01D5), post_hw_8538_0000(8538:0000)
 */
uint16_t post_hw_838a_0294(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xEFEBU, 0x0618U); /* common_switch_ram_bank */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)((uint16_t)0x8000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8538U, 0x0000U); /* post_hw_8538_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (!B0_ZF(cpu)) goto L_83BA8;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->di);
    cpu->ax = (uint16_t)((uint16_t)0x8000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x2000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x838AU, 0x01D5U); /* post_hw_838a_01d5 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (!B0_ZF(cpu)) goto L_83BA8;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->di);
    cpu->ax = (uint16_t)((uint16_t)0x6000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x838AU, 0x01D5U); /* post_hw_838a_01d5 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
L_83BA8:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_far_call(cpu, 0xEFEBU, 0x0618U); /* common_switch_ram_bank */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_838a_0319 @ 838A:0319 (phys 0x83BB9, 61B, 24 insns)
 * @address 838A:0319 (phys 0x83BB9, 61 bytes, 24 insns)
 * @ghidra void FUN_8000_3bb9(undefined2 param_1,undefined2 param_2,undefined2 param_3);
 * @calls common_switch_ram_bank(EFEB:0618), far_e1d4_01e6(E1D4:01E6)
 */
uint16_t post_hw_838a_0319(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEFEBU, 0x0618U); /* common_switch_ram_bank */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x53AU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x538U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xE1D4U, 0x01E6U); /* far_e1d4_01e6 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_far_call(cpu, 0xEFEBU, 0x0618U); /* common_switch_ram_bank */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_838a_0356 @ 838A:0356 (phys 0x83BF6, 157B, 54 insns)
 * @address 838A:0356 (phys 0x83BF6, 157 bytes, 54 insns)
 * @ghidra void FUN_8000_3bf6(undefined2 param_1,undefined2 param_2,undefined2 param_3);
 * @calls common_switch_ram_bank(EFEB:0618), far_e1d4_01e6(E1D4:01E6)
 */
uint16_t post_hw_838a_0356(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEFEBU, 0x0618U); /* common_switch_ram_bank */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x538U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x53AU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x6U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0002U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0xBAD4U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0002U)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0xBAD3U));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEFEBU, 0x0618U); /* common_switch_ram_bank */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x53EU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x53CU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xE1D4U, 0x01E6U); /* far_e1d4_01e6 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEFEBU, 0x0618U); /* common_switch_ram_bank */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x6U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0002U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_far_call(cpu, 0xEFEBU, 0x0618U); /* common_switch_ram_bank */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_838a_03f3 @ 838A:03F3 (phys 0x83C93, 26B, 14 insns)
 * @address 838A:03F3 (phys 0x83C93, 26 bytes, 14 insns)
 * @ghidra void FUN_8000_3c93(void);
 * @calls post_hw_838a_0294(838A:0294)
 */
uint16_t post_hw_838a_03f3(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x838AU, 0x0294U); /* post_hw_838a_0294 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_838a_040d @ 838A:040D (phys 0x83CAD, 27B, 14 insns)
 * @address 838A:040D (phys 0x83CAD, 27 bytes, 14 insns)
 * @ghidra void FUN_8000_3cad(void);
 * @calls post_hw_838a_0294(838A:0294)
 */
uint16_t post_hw_838a_040d(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x838AU, 0x0294U); /* post_hw_838a_0294 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief Enter Extended Diagnostics mode when NVRAM magic == 0x07CF
 * @address 838A:0428 (phys 0x83CC8, 259 bytes, 90 insns)
 * @ghidra void FUN_8000_3cc8(void);
 * @calls common_switch_ram_bank(EFEB:0618), far_e061_0000(E061:0000), post_hw_854e_0000(854E:0000)
 */
uint16_t bank0_enter_ext_diag(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x542U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x540U)));
    b0_far_call(cpu, 0xE061U, 0x0000U); /* far_e061_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x540U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x542U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    (void)b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_83D18;
    { uint16_t _ea = (uint16_t)(0x540U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0xDEADU));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)((uint16_t)0xDEADU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0001U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(b0_adc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0000U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
L_83D18:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    cpu->dx = (uint16_t)((uint16_t)0x0004U);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    cpu->dx = (uint16_t)(b0_sbb16(cpu, cpu->dx, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cpu->cx = (uint16_t)((uint16_t)0x0001U);
L_83D26:
    cpu->dx = (uint16_t)(b0_shr16(cpu, cpu->dx, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rcr16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    if ((--cpu->cx, cpu->cx != 0U)) goto L_83D26;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0x854EU, 0x0000U); /* post_hw_854e_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEFEBU, 0x0618U); /* common_switch_ram_bank */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x7FFEU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x2000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x854EU, 0x0000U); /* post_hw_854e_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x6000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x854EU, 0x0000U); /* post_hw_854e_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEFEBU, 0x0618U); /* common_switch_ram_bank */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x8000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x2000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x854EU, 0x0000U); /* post_hw_854e_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x6000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x854EU, 0x0000U); /* post_hw_854e_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    b0_far_call(cpu, 0xEFEBU, 0x0618U); /* common_switch_ram_bank */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x544U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0BADU));
    { uint16_t _ea = (uint16_t)(0x548U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0xF00DU));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_838a_0550 @ 838A:0550 (phys 0x83DF0, 208B, 69 insns)
 * @address 838A:0550 (phys 0x83DF0, 208 bytes, 69 insns)
 * @ghidra void FUN_8000_3df0(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in8_u16ptr(E080:0000), common_io_out8(E07F:0000), post_hw_8331_000a(8331:000A), post_hw_8332_0006(8332:0006)
 */
uint16_t post_hw_838a_0550(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x0902U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x25CU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si + 0xEU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si + 0xEU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    b0_far_call(cpu, 0x8332U, 0x0006U); /* post_hw_8332_0006 */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
L_83E2A:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0008U);
    if (!B0_CF(cpu)) goto L_83EA5;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x25CU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x25EU)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0902U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0902U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x25CU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x25EU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if (B0_ZF(cpu)) goto L_83EA0;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_83EA0;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0001U));
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->si = (uint16_t)(b0_shl16(cpu, cpu->si, (uint8_t)((uint8_t)0x01U)));
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, b0_rd16(cpu->cs, (uint16_t)(0x25CU))));
    cpu->es = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x25EU)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
L_83EA0:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    goto L_83E2A;
L_83EA5:
    cpu->ax = (uint16_t)((uint16_t)0x00FFU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0902U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_far_call(cpu, 0x8331U, 0x000AU); /* post_hw_8331_000a */
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_83e1_00b0 @ 83E1:00B0 (phys 0x83EC0, 198B, 67 insns)
 * @address 83E1:00B0 (phys 0x83EC0, 198 bytes, 67 insns)
 * @ghidra void FUN_8000_3ec0(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in8_u16ptr(E080:0000), common_io_out8(E07F:0000)
 */
uint16_t post_hw_83e1_00b0(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x0202U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x25CU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si + 0xEU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si + 0xEU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
L_83EF5:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0008U);
    if (!B0_CF(cpu)) goto L_83F70;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x25CU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x25EU)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0202U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0202U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x25CU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x25EU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if (B0_ZF(cpu)) goto L_83F6B;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_83F6B;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0001U));
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->si = (uint16_t)(b0_shl16(cpu, cpu->si, (uint8_t)((uint8_t)0x01U)));
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, b0_rd16(cpu->cs, (uint16_t)(0x25CU))));
    cpu->es = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x25EU)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
L_83F6B:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)))));
    goto L_83EF5;
L_83F70:
    cpu->ax = (uint16_t)((uint16_t)0x00FFU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0202U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_83e1_0176 @ 83E1:0176 (phys 0x83F86, 198B, 67 insns)
 * @address 83E1:0176 (phys 0x83F86, 198 bytes, 67 insns)
 * @ghidra void FUN_8000_3f86(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in8_u16ptr(E080:0000), common_io_out8(E07F:0000)
 */
uint16_t post_hw_83e1_0176(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x0402U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x25CU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si + 0xEU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si + 0xEU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
L_83FBB:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0008U);
    if (!B0_CF(cpu)) goto L_84036;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x25CU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x25EU)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0402U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0402U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x25CU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x25EU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if (B0_ZF(cpu)) goto L_84031;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_84031;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0001U));
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->si = (uint16_t)(b0_shl16(cpu, cpu->si, (uint8_t)((uint8_t)0x01U)));
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, b0_rd16(cpu->cs, (uint16_t)(0x25CU))));
    cpu->es = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x25EU)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
L_84031:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)))));
    goto L_83FBB;
L_84036:
    cpu->ax = (uint16_t)((uint16_t)0x00FFU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0402U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8405_0000 @ 8405:0000 (phys 0x84050, 33B, 14 insns)
 * @address 8405:0000 (phys 0x84050, 33 bytes, 14 insns)
 * @ghidra void FUN_8000_4050(undefined2 param_1,undefined2 param_2,undefined2 param_3);
 * @calls post_hw_8550_0000(8550:0000)
 */
uint16_t post_hw_8405_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x7D2U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x7D0U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x8550U, 0x0000U); /* post_hw_8550_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8405_0021 @ 8405:0021 (phys 0x84071, 226B, 85 insns)
 * @address 8405:0021 (phys 0x84071, 226 bytes, 85 insns)
 * @ghidra void FUN_8000_4071(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in8_u16ptr(E080:0000), common_io_out8(E07F:0000), common_pit_init_50hz(EFEB:012F), diag_delay_spin(831E:003F)
 */
uint16_t post_hw_8405_0021(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x00F0U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3200U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0034U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0064U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3100U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0064U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3100U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_far_call(cpu, 0x831EU, 0x003FU); /* diag_delay_spin */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0034U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00D2U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3100U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3100U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_far_call(cpu, 0xEFEBU, 0x012FU); /* common_pit_init_50hz */
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    B0_SET_LO(cpu->cx, (uint8_t)0x08U);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x51D9U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x5269U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x51D9U);
    if (!B0_CF(cpu)) goto L_84138;
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    goto L_8414D;
L_84138:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x5269U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_84147;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x32U));
    goto L_8414D;
L_84147:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
L_8414D:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8405_0103 @ 8405:0103 (phys 0x84153, 33B, 14 insns)
 * @address 8405:0103 (phys 0x84153, 33 bytes, 14 insns)
 * @ghidra void FUN_8000_4153(undefined2 param_1,undefined2 param_2,undefined2 param_3);
 * @calls post_hw_8550_0000(8550:0000)
 */
uint16_t post_hw_8405_0103(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x7D6U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x7D4U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x8550U, 0x0000U); /* post_hw_8550_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8405_0124 @ 8405:0124 (phys 0x84174, 221B, 84 insns)
 * @address 8405:0124 (phys 0x84174, 221 bytes, 84 insns)
 * @ghidra void FUN_8000_4174(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in8_u16ptr(E080:0000), common_io_out8(E07F:0000), diag_delay_spin(831E:003F)
 */
uint16_t post_hw_8405_0124(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x00F0U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3200U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0070U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0064U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3102U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0064U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3102U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_far_call(cpu, 0x831EU, 0x003FU); /* diag_delay_spin */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0070U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00D4U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3102U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3102U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    B0_SET_LO(cpu->cx, (uint8_t)0x08U);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x2CC7U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x2E67U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x2CC7U);
    if (!B0_CF(cpu)) goto L_84236;
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    goto L_8424B;
L_84236:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x2E67U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_84245;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x32U));
    goto L_8424B;
L_84245:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
L_8424B:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8405_0201 @ 8405:0201 (phys 0x84251, 33B, 14 insns)
 * @address 8405:0201 (phys 0x84251, 33 bytes, 14 insns)
 * @ghidra void FUN_8000_4251(undefined2 param_1,undefined2 param_2,undefined2 param_3);
 * @calls post_hw_8550_0000(8550:0000)
 */
uint16_t post_hw_8405_0201(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x7DAU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x7D8U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x8550U, 0x0000U); /* post_hw_8550_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8405_0222 @ 8405:0222 (phys 0x84272, 269B, 100 insns)
 * @address 8405:0222 (phys 0x84272, 269 bytes, 100 insns)
 * @ghidra void FUN_8000_4272(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in8_u16ptr(E080:0000), common_io_out8(E07F:0000), diag_delay_spin(831E:003F)
 */
uint16_t post_hw_8405_0222(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0078U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3200U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00B0U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0064U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3104U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0064U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3104U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_far_call(cpu, 0x831EU, 0x003FU); /* diag_delay_spin */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0040U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3200U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_far_call(cpu, 0x831EU, 0x003FU); /* diag_delay_spin */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3200U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_far_call(cpu, 0x831EU, 0x003FU); /* diag_delay_spin */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x00B0U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00D8U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3104U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3104U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    B0_SET_LO(cpu->cx, (uint8_t)0x08U);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x2BF0U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x2D90U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x2BF0U);
    if (B0_CF(cpu)) goto L_8436B;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x2D90U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_84373;
L_8436B:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    goto L_84379;
L_84373:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
L_84379:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8405_032f @ 8405:032F (phys 0x8437F, 33B, 14 insns)
 * @address 8405:032F (phys 0x8437F, 33 bytes, 14 insns)
 * @ghidra void FUN_8000_437f(undefined2 param_1,undefined2 param_2,undefined2 param_3);
 * @calls post_hw_8550_0000(8550:0000)
 */
uint16_t post_hw_8405_032f(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x7DEU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x7DCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x8550U, 0x0000U); /* post_hw_8550_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8405_0350 @ 8405:0350 (phys 0x843A0, 291B, 111 insns)
 * @address 8405:0350 (phys 0x843A0, 291 bytes, 111 insns)
 * @ghidra void FUN_8000_43a0(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in8_u16ptr(E080:0000), common_io_out8(E07F:0000)
 */
uint16_t post_hw_8405_0350(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x0100U));
    cpu->ax = (uint16_t)((uint16_t)0x0080U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3200U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00B0U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0064U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3104U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0064U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3104U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x8004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_84402:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    if (!B0_CF(cpu)) goto L_8441F;
    cpu->ax = (uint16_t)((uint16_t)0x00E8U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_84402;
L_8441F:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x8004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00B0U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00D8U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3104U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3104U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    B0_SET_LO(cpu->cx, (uint8_t)0x08U);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x6357U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x6375U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x6357U);
    if (!B0_CF(cpu)) goto L_84499;
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    goto L_844AE;
L_84499:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x6375U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_844A8;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x32U));
    goto L_844AE;
L_844A8:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
L_844AE:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3200U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief POST[9] (LED 0x13): Non-banked NVRAM test
 * @address 8405:0473 (phys 0x844C3, 273 bytes, 99 insns)
 * @ghidra void FUN_8000_44c3(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in8_ptr(E07E:0000), common_io_out8(E07F:0000), common_pit_init_50hz(EFEB:012F), diag_delay_abortable(831E:0000), far_e206_0000(E206:0000), far_e206_009e(E206:009E), far_e206_00ef(E206:00EF), far_e206_035b(E206:035B)
 */
uint16_t post_nvram_nobank(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x00F0U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3200U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0034U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x3U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3200U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07EU, 0x0000U); /* common_io_in8_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x009EU); /* far_e206_009e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_84516;
    goto L_845AF;
L_84516:
    cpu->ax = (uint16_t)((uint16_t)0x0022U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x00EFU); /* far_e206_00ef */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0080U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3100U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3100U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_far_call(cpu, 0x831EU, 0x0000U); /* diag_delay_abortable */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x3100U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0022U));
    { uint16_t _ea = (uint16_t)(0x7E0U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    { uint16_t _ea = (uint16_t)(0x7E0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x00FFU);
    if (!B0_ZF(cpu)) goto L_8458E;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
L_8458E:
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0022U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x035BU); /* far_e206_035b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_845C9;
L_845AF:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x3100U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0x0002U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x32U));
L_845C9:
    b0_far_call(cpu, 0xEFEBU, 0x012FU); /* common_pit_init_50hz */
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief POST[10] (LED 0x12): Banked NVRAM test
 * @address 8405:0584 (phys 0x845D4, 308 bytes, 117 insns)
 * @ghidra void FUN_8000_45d4(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_out8(E07F:0000), diag_delay_abortable(831E:0000), far_e206_0000(E206:0000), far_e206_009e(E206:009E), far_e206_00ef(E206:00EF), far_e206_035b(E206:035B)
 */
uint16_t post_nvram_banked(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x00F0U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x3102U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3200U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0070U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x009EU); /* far_e206_009e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_84621;
    goto L_846F2;
L_84621:
    cpu->ax = (uint16_t)((uint16_t)0x0038U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x00EFU); /* far_e206_00ef */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3200U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0070U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0080U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3102U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3102U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_far_call(cpu, 0x831EU, 0x0000U); /* diag_delay_abortable */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0038U));
    { uint16_t _ea = (uint16_t)(0x7E0U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    { uint16_t _ea = (uint16_t)(0x7E0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x00FFU);
    if (!B0_ZF(cpu)) goto L_846BE;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
L_846BE:
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0038U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x035BU); /* far_e206_035b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_84702;
L_846F2:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0x0000U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x32U));
L_84702:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief POST[11] (LED 0x11): Expansion RAM test
 * @address 8405:06B8 (phys 0x84708, 279 bytes, 105 insns)
 * @ghidra void FUN_8000_4708(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_out8(E07F:0000), diag_delay_abortable(831E:0000), far_e206_0000(E206:0000), far_e206_009e(E206:009E), far_e206_00ef(E206:00EF), far_e206_035b(E206:035B)
 */
uint16_t post_ram_expansion(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x00F0U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x3104U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3200U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00B0U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x009EU); /* far_e206_009e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_84756;
    goto L_84809;
L_84756:
    cpu->ax = (uint16_t)((uint16_t)0x0039U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x00EFU); /* far_e206_00ef */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0080U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3104U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3104U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_far_call(cpu, 0x831EU, 0x0000U); /* diag_delay_abortable */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0039U));
    { uint16_t _ea = (uint16_t)(0x7E0U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    { uint16_t _ea = (uint16_t)(0x7E0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x00FFU);
    if (!B0_ZF(cpu)) goto L_847D7;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
L_847D7:
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0039U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x035BU); /* far_e206_035b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_84819;
L_84809:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0x0001U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x32U));
L_84819:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8405_07f0 @ 8405:07F0 (phys 0x84840, 276B, 106 insns)
 * @address 8405:07F0 (phys 0x84840, 276 bytes, 106 insns)
 * @ghidra void FUN_8000_4840(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in8_u16ptr(E080:0000), common_io_out8(E07F:0000), far_f7fe_0000(F7FE:0000)
 */
uint16_t post_hw_8405_07f0(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x0100U));
    cpu->ax = (uint16_t)((uint16_t)0x0040U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3200U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00B0U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0064U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3104U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0064U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3104U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x8004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_848A2:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    if (!B0_CF(cpu)) goto L_848BE;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x8020U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_848A2;
L_848BE:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x8004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00B0U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00D8U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3104U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3104U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    B0_SET_LO(cpu->cx, (uint8_t)0x08U);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x6455U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x6473U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x6464U);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF7FEU, 0x0000U); /* far_f7fe_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x000FU);
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_84948;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    goto L_8494E;
L_84948:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
L_8494E:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8405_0904 @ 8405:0904 (phys 0x84954, 277B, 106 insns)
 * @address 8405:0904 (phys 0x84954, 277 bytes, 106 insns)
 * @ghidra void FUN_8000_4954(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in8_u16ptr(E080:0000), common_io_out8(E07F:0000), far_f7fe_0000(F7FE:0000)
 */
uint16_t post_hw_8405_0904(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x0100U));
    cpu->ax = (uint16_t)((uint16_t)0x0040U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3200U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00B0U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0064U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3104U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0064U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3104U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x8004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_849B6:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    if (!B0_CF(cpu)) goto L_849D3;
    cpu->ax = (uint16_t)((uint16_t)0x0070U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_849B6;
L_849D3:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x8004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00B0U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00D8U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3104U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3104U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    B0_SET_LO(cpu->cx, (uint8_t)0x08U);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x6355U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x6373U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x6364U);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF7FEU, 0x0000U); /* far_f7fe_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x000FU);
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_84A5D;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    goto L_84A63;
L_84A5D:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
L_84A63:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8405_0a19 @ 8405:0A19 (phys 0x84A69, 277B, 106 insns)
 * @address 8405:0A19 (phys 0x84A69, 277 bytes, 106 insns)
 * @ghidra void FUN_8000_4a69(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in8_u16ptr(E080:0000), common_io_out8(E07F:0000), far_f7fe_0000(F7FE:0000)
 */
uint16_t post_hw_8405_0a19(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x0100U));
    cpu->ax = (uint16_t)((uint16_t)0x0040U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3200U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00B0U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0064U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3104U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0064U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3104U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x8004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_84ACB:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    if (!B0_CF(cpu)) goto L_84AE8;
    cpu->ax = (uint16_t)((uint16_t)0x0060U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3302U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_84ACB;
L_84AE8:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x8004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00B0U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00D8U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3104U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3104U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    B0_SET_LO(cpu->cx, (uint8_t)0x08U);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x6255U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x6273U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x6264U);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF7FEU, 0x0000U); /* far_f7fe_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x000FU);
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_84B72;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    goto L_84B78;
L_84B72:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
L_84B78:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8405_0b2e @ 8405:0B2E (phys 0x84B7E, 277B, 106 insns)
 * @address 8405:0B2E (phys 0x84B7E, 277 bytes, 106 insns)
 * @ghidra void FUN_8000_4b7e(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in8_u16ptr(E080:0000), common_io_out8(E07F:0000), far_f7fe_0000(F7FE:0000)
 */
uint16_t post_hw_8405_0b2e(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x0100U));
    cpu->ax = (uint16_t)((uint16_t)0x0040U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3200U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00B0U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0064U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3104U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0064U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3104U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x8004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_84BE0:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    if (!B0_CF(cpu)) goto L_84BFD;
    cpu->ax = (uint16_t)((uint16_t)0x00A6U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x6206U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_84BE0;
L_84BFD:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x8004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00B0U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00D8U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3104U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3104U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    B0_SET_LO(cpu->cx, (uint8_t)0x08U);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x6055U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x6073U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x6064U);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF7FEU, 0x0000U); /* far_f7fe_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x000FU);
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_84C87;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    goto L_84C8D;
L_84C87:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
L_84C8D:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8405_0c50 @ 8405:0C50 (phys 0x84CA0, 280B, 107 insns)
 * @address 8405:0C50 (phys 0x84CA0, 280 bytes, 107 insns)
 * @ghidra void FUN_8000_4ca0(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in8_u16ptr(E080:0000), common_io_out8(E07F:0000), far_f7fe_0000(F7FE:0000)
 */
uint16_t post_hw_8405_0c50(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)((uint16_t)0x0100U));
    cpu->ax = (uint16_t)((uint16_t)0x0040U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3200U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00B0U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0064U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3104U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0064U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3104U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x8020U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    cpu->dx = (uint16_t)((uint16_t)0xD000U);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_84D0D:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    if (!B0_CF(cpu)) goto L_84D22;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_84D0D;
L_84D22:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x8020U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00B0U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00D8U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3104U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3104U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    B0_SET_LO(cpu->cx, (uint8_t)0x08U);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x6455U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x6473U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x6464U);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF7FEU, 0x0000U); /* far_f7fe_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x000FU);
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_84DAC;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    goto L_84DB2;
L_84DAC:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
L_84DB2:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief POST[12] (LED 0x10): 8259A PIC register test
 * @address 84DC:0000 (phys 0x84DC0, 319 bytes, 124 insns)
 * @ghidra void FUN_8000_4dc0(undefined2 param_1,undefined1 *param_2);
 * @calls common_fpu_push_double(F9CA:0011), common_fpu_status_to_flags(F9CA:0004), far_f9e6_0000(F9E6:0000), far_f9e6_0014(F9E6:0014), far_f9e6_0028(F9E6:0028), far_f9e6_0064(F9E6:0064), far_f9e6_0078(F9E6:0078), far_f9e6_008c(F9E6:008C), far_f9e6_00a0(F9E6:00A0)
 */
uint16_t post_pic_8259(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0048U));
    b0_fpu_op(cpu, "fld qword ptr cs:[0x140]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 8]");
    b0_fpu_op(cpu, "fld qword ptr cs:[0x148]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x10]");
    b0_fpu_op(cpu, "fld qword ptr cs:[0x150]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x18]");
    b0_fpu_op(cpu, "fld qword ptr cs:[0x158]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x30]");
    b0_fpu_op(cpu, "fld qword ptr cs:[0x160]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x38]");
    b0_fpu_op(cpu, "fld qword ptr [bp - 0x18]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_far_call(cpu, 0xF9E6U, 0x0028U); /* far_f9e6_0028 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x48]");
    b0_fpu_op(cpu, "fld qword ptr [bp - 0x10]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_far_call(cpu, 0xF9E6U, 0x0014U); /* far_f9e6_0014 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x40]");
    b0_fpu_op(cpu, "fld qword ptr [bp - 8]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_far_call(cpu, 0xF9E6U, 0x0000U); /* far_f9e6_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_fpu_op(cpu, "fmul qword ptr [bp - 0x40]");
    b0_fpu_op(cpu, "fmul qword ptr [bp - 0x48]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_far_call(cpu, 0xF9E6U, 0x0064U); /* far_f9e6_0064 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x20]");
    b0_fpu_op(cpu, "fld qword ptr cs:[0x178]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_far_call(cpu, 0xF9E6U, 0x00A0U); /* far_f9e6_00a0 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x48]");
    b0_fpu_op(cpu, "fld qword ptr cs:[0x170]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_far_call(cpu, 0xF9E6U, 0x0078U); /* far_f9e6_0078 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x40]");
    b0_fpu_op(cpu, "fld qword ptr cs:[0x168]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_far_call(cpu, 0xF9E6U, 0x008CU); /* far_f9e6_008c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_fpu_op(cpu, "fmul qword ptr [bp - 0x40]");
    b0_fpu_op(cpu, "fmul qword ptr [bp - 0x48]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x28]");
    b0_fpu_op(cpu, "fld qword ptr [bp - 0x28]");
    b0_fpu_op(cpu, "fdiv qword ptr [bp - 0x20]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x28]");
    b0_fpu_op(cpu, "fld qword ptr [bp - 0x30]");
    b0_fpu_op(cpu, "fsub qword ptr [bp - 0x38]");
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_fpu_op(cpu, "fstp dword ptr [di + 1]");
    b0_fpu_op(cpu, "fld qword ptr [bp - 0x30]");
    b0_fpu_op(cpu, "fadd qword ptr [bp - 0x38]");
    b0_fpu_op(cpu, "fstp dword ptr [di + 5]");
    b0_fpu_op(cpu, "fld qword ptr [bp - 0x28]");
    b0_fpu_op(cpu, "fstp dword ptr [di + 9]");
    b0_fpu_op(cpu, "fld dword ptr [di + 1]");
    b0_fpu_op(cpu, "fcomp qword ptr [bp - 0x28]");
    b0_far_call(cpu, 0xF9CAU, 0x0004U); /* common_fpu_status_to_flags */
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_84EF3;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_fpu_op(cpu, "fld dword ptr [di + 5]");
    b0_fpu_op(cpu, "fcomp qword ptr [bp - 0x28]");
    b0_far_call(cpu, 0xF9CAU, 0x0004U); /* common_fpu_status_to_flags */
    if (B0_CF(cpu)) goto L_84EF3;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    goto L_84EF9;
L_84EF3:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
L_84EF9:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief POST[23] (LED 0x05): Timer IRQ & pre-RTOS check
 * @address 84F4:0132 (phys 0x85072, 362 bytes, 121 insns)
 * @ghidra void FUN_8000_5072(undefined2 param_1,char *param_2);
 * @calls common_io_out16(E07D:0000), common_io_out8(E07F:0000), diag_delay_spin(831E:003F), far_e061_0000(E061:0000), post_init_dma_test_buffers(84F4:005A), post_test_dsy_ipc_reg(84F4:0000)
 */
uint16_t post_timer_irq_final(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0010U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x84F4U, 0x0000U); /* post_test_dsy_ipc_reg */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (B0_ZF(cpu)) goto L_8509D;
    goto L_851D6;
L_8509D:
    b0_far_call(cpu, 0x84F4U, 0x005AU); /* post_init_dma_test_buffers */
    cpu->ax = (uint16_t)((uint16_t)0x7F01U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0A08U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0A0AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0A0CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0013U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0A22U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0A20U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0A00U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_far_call(cpu, 0x831EU, 0x003FU); /* diag_delay_spin */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0018U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0A00U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x0048U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0003U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x5555U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0x5555U));
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    cpu->dx = (uint16_t)((uint16_t)0x3000U);
    { uint16_t _ea = (uint16_t)(0x3FEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)((uint16_t)0x0040U);
    cpu->dx = (uint16_t)((uint16_t)0x3000U);
    { uint16_t _ea = (uint16_t)(0x402U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
L_85156:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0005U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_851D6;
    { uint16_t _ea = (uint16_t)(0x402U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x3FEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    if (B0_ZF(cpu)) goto L_851C1;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_851C1;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0x402U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xE061U, 0x0000U); /* far_e061_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x3FEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->di); cpu->si = (uint16_t)(b0_rd16(cpu->ds, _ea)); cpu->es = b0_rd16(cpu->ds, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x402U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->di); cpu->si = (uint16_t)(b0_rd16(cpu->ds, _ea)); cpu->es = b0_rd16(cpu->ds, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x32U));
L_851C1:
    { uint16_t _ea = (uint16_t)(0x3FEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0002U)));
    { uint16_t _ea = (uint16_t)(0x402U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0002U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    goto L_85156;
L_851D6:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief POST[13] (LED 0x0F): 8253 PIT timer test
 * @address 84F4:029C (phys 0x851DC, 350 bytes, 130 insns)
 * @ghidra void FUN_8000_51dc(undefined2 param_1,char *param_2);
 * @calls common_io_out16(E07D:0000), common_io_out8(E07F:0000), diag_delay_abortable(831E:0000), far_e206_0000(E206:0000), far_e206_009e(E206:009E), far_e206_00ef(E206:00EF), far_e206_035b(E206:035B), post_init_dma_test_buffers(84F4:005A), post_test_dsy_ipc_reg(84F4:0000)
 */
uint16_t post_pit_8253(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0010U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x84F4U, 0x0000U); /* post_test_dsy_ipc_reg */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (B0_ZF(cpu)) goto L_85200;
    goto L_85334;
L_85200:
    cpu->ax = (uint16_t)((uint16_t)0x7B01U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0A08U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0A0AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0A0CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0013U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0A22U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0A20U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0018U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0A00U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x0A08U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x009EU); /* far_e206_009e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_85281;
    goto L_85324;
L_85281:
    b0_far_call(cpu, 0x84F4U, 0x005AU); /* post_init_dma_test_buffers */
    cpu->ax = (uint16_t)((uint16_t)0x002EU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x00EFU); /* far_e206_00ef */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0A00U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_far_call(cpu, 0x831EU, 0x0000U); /* diag_delay_abortable */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x002EU));
    { uint16_t _ea = (uint16_t)(0x406U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x406U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x002EU);
    if (B0_ZF(cpu)) goto L_852F5;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x32U));
L_852F5:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x002EU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x035BU); /* far_e206_035b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_85334;
L_85324:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0x0006U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x33U));
L_85334:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8535_0000 @ 8535:0000 (phys 0x85350, 36B, 22 insns)
 * @address 8535:0000 (phys 0x85350, 36 bytes, 22 insns)
 * @ghidra void FUN_8000_5350(undefined2 param_1,undefined2 *param_2,undefined2 *param_3,int param_4);
 */
uint16_t post_hw_8535_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ds);
    b0_push(cpu, cpu->es);
    cpu->flags &= (uint16_t)~B0_FLAG_DF;
    cpu->cx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_str_op(cpu, "rep movsw word ptr es:[di], word ptr [si]");
    cpu->ax = (uint16_t)(cpu->ss);
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, cpu->si));
    cpu->ss = (uint16_t)(cpu->ax);
    cpu->es = (uint16_t)(b0_pop(cpu));
    cpu->ds = (uint16_t)(b0_pop(cpu));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8538_0000 @ 8538:0000 (phys 0x85380, 155B, 70 insns)
 * @address 8538:0000 (phys 0x85380, 155 bytes, 70 insns)
 * @ghidra void FUN_8000_5380(undefined2 param_1,int *param_2,int param_3,undefined1 *param_4);
 */
uint16_t post_hw_8538_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->cx);
    b0_push(cpu, cpu->bx);
    b0_push(cpu, cpu->es);
    b0_push(cpu, cpu->ds);
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->flags &= (uint16_t)~B0_FLAG_DF;
    cpu->cx = (uint16_t)(cpu->dx);
    cpu->ax = (uint16_t)((uint16_t)0xAAAAU);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_str_op(cpu, "rep stosw word ptr es:[di], ax");
    cpu->cx = (uint16_t)(cpu->dx);
    cpu->bx = (uint16_t)((uint16_t)0xCCCCU);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
L_853A0:
    b0_str_op(cpu, "scasw");
    if (!B0_ZF(cpu)) goto L_853E5;
    b0_wr16(cpu->es, (uint16_t)(cpu->di - 0x2U), (uint16_t)(cpu->bx));
    if ((--cpu->cx, cpu->cx != 0U)) goto L_853A0;
    cpu->ax = (uint16_t)(cpu->bx);
    cpu->cx = (uint16_t)(cpu->dx);
    cpu->bx = (uint16_t)((uint16_t)0x5555U);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
L_853B3:
    b0_str_op(cpu, "scasw");
    if (!B0_ZF(cpu)) goto L_853E5;
    b0_wr16(cpu->es, (uint16_t)(cpu->di - 0x2U), (uint16_t)(cpu->bx));
    if ((--cpu->cx, cpu->cx != 0U)) goto L_853B3;
    cpu->ax = (uint16_t)(cpu->bx);
    cpu->cx = (uint16_t)(cpu->dx);
    cpu->bx = (uint16_t)((uint16_t)0x0000U);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
L_853C6:
    b0_str_op(cpu, "scasw");
    if (!B0_ZF(cpu)) goto L_853E5;
    b0_wr16(cpu->es, (uint16_t)(cpu->di - 0x2U), (uint16_t)(cpu->bx));
    if ((--cpu->cx, cpu->cx != 0U)) goto L_853C6;
    cpu->di = (uint16_t)(b0_sub16(cpu, cpu->di, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x10U); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)((uint8_t)0x30U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->si + 0x5U), (uint16_t)((uint16_t)0x5555U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->si + 0x9U), (uint16_t)((uint16_t)0x5555U));
    goto L_853F7;
L_853E5:
    cpu->di = (uint16_t)(b0_sub16(cpu, cpu->di, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x10U); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)((uint8_t)0x31U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->si + 0x5U), (uint16_t)(cpu->ax));
    cpu->bx = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->si + 0x9U), (uint16_t)(cpu->bx));
L_853F7:
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    cpu->dx = (uint16_t)(cpu->es);
    cpu->cx = (uint16_t)((uint16_t)0x0004U);
L_853FF:
    cpu->dx = (uint16_t)(b0_shl16(cpu, cpu->dx, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rcl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    if ((--cpu->cx, cpu->cx != 0U)) goto L_853FF;
    cpu->dx = (uint16_t)(b0_add16(cpu, cpu->dx, cpu->di));
    cpu->ax = (uint16_t)(b0_adc16(cpu, cpu->ax, (uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->si + 0x1U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ds, (uint16_t)(cpu->si + 0x3U), (uint16_t)(cpu->ax));
    cpu->ds = (uint16_t)(b0_pop(cpu));
    cpu->es = (uint16_t)(b0_pop(cpu));
    cpu->bx = (uint16_t)(b0_pop(cpu));
    cpu->cx = (uint16_t)(b0_pop(cpu));
    cpu->dx = (uint16_t)(b0_pop(cpu));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8542_0000 @ 8542:0000 (phys 0x85420, 179B, 84 insns)
 * @address 8542:0000 (phys 0x85420, 179 bytes, 84 insns)
 * @ghidra void FUN_8000_5420(undefined2 param_1,int *param_2,int param_3,undefined1 *param_4);
 */
uint16_t post_hw_8542_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->cx);
    b0_push(cpu, cpu->bx);
    b0_push(cpu, cpu->es);
    b0_push(cpu, cpu->ds);
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->flags &= (uint16_t)~B0_FLAG_DF;
    cpu->cx = (uint16_t)(cpu->dx);
    cpu->ax = (uint16_t)((uint16_t)0xAAAAU);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_str_op(cpu, "rep stosw word ptr es:[di], ax");
    cpu->cx = (uint16_t)(cpu->dx);
    cpu->bx = (uint16_t)((uint16_t)0xCCCCU);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
L_85440:
    b0_str_op(cpu, "scasw");
    if (!B0_ZF(cpu)) goto L_85490;
    b0_wr16(cpu->es, (uint16_t)(cpu->di - 0x2U), (uint16_t)(cpu->bx));
    if ((--cpu->cx, cpu->cx != 0U)) goto L_85440;
    cpu->ax = (uint16_t)(cpu->bx);
    cpu->cx = (uint16_t)(cpu->dx);
    cpu->bx = (uint16_t)((uint16_t)0xF0F0U);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
L_85453:
    b0_str_op(cpu, "scasw");
    if (!B0_ZF(cpu)) goto L_85490;
    b0_wr16(cpu->es, (uint16_t)(cpu->di - 0x2U), (uint16_t)(cpu->bx));
    if ((--cpu->cx, cpu->cx != 0U)) goto L_85453;
    cpu->ax = (uint16_t)(cpu->bx);
    cpu->cx = (uint16_t)(cpu->dx);
    cpu->bx = (uint16_t)((uint16_t)0x5555U);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
L_85466:
    b0_str_op(cpu, "scasw");
    if (!B0_ZF(cpu)) goto L_85490;
    b0_wr16(cpu->es, (uint16_t)(cpu->di - 0x2U), (uint16_t)(cpu->bx));
    if ((--cpu->cx, cpu->cx != 0U)) goto L_85466;
    cpu->ax = (uint16_t)(cpu->bx);
    cpu->cx = (uint16_t)(cpu->dx);
    cpu->bx = (uint16_t)((uint16_t)0xAAAAU);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
L_85479:
    b0_str_op(cpu, "scasw");
    if (!B0_ZF(cpu)) goto L_85490;
    b0_wr16(cpu->es, (uint16_t)(cpu->di - 0x2U), (uint16_t)(cpu->bx));
    if ((--cpu->cx, cpu->cx != 0U)) goto L_85479;
    cpu->ax = (uint16_t)(cpu->bx);
    cpu->cx = (uint16_t)(cpu->dx);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
L_85489:
    b0_str_op(cpu, "scasw");
    if (!B0_ZF(cpu)) goto L_85490;
    if ((--cpu->cx, cpu->cx != 0U)) goto L_85489;
    cpu->ax = (uint16_t)(cpu->bx);
L_85490:
    cpu->di = (uint16_t)(b0_sub16(cpu, cpu->di, (uint16_t)0x0002U));
    cpu->bx = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    cpu->dx = (uint16_t)(cpu->es);
    cpu->cx = (uint16_t)((uint16_t)0x0004U);
L_8549D:
    cpu->dx = (uint16_t)(b0_shl16(cpu, cpu->dx, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rcl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    if ((--cpu->cx, cpu->cx != 0U)) goto L_8549D;
    cpu->dx = (uint16_t)(b0_add16(cpu, cpu->dx, cpu->di));
    cpu->ax = (uint16_t)(b0_adc16(cpu, cpu->ax, (uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x10U); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, cpu->bx, b0_rd16(cpu->es, (uint16_t)(cpu->di)));
    if (B0_ZF(cpu)) goto L_854B6;
    b0_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)((uint8_t)0x31U));
    goto L_854B9;
L_854B6:
    b0_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)((uint8_t)0x30U));
L_854B9:
    b0_wr16(cpu->ds, (uint16_t)(cpu->si + 0x1U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ds, (uint16_t)(cpu->si + 0x3U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->si + 0x5U), (uint16_t)(cpu->bx));
    cpu->bx = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->si + 0x9U), (uint16_t)(cpu->bx));
    cpu->ds = (uint16_t)(b0_pop(cpu));
    cpu->es = (uint16_t)(b0_pop(cpu));
    cpu->bx = (uint16_t)(b0_pop(cpu));
    cpu->cx = (uint16_t)(b0_pop(cpu));
    cpu->dx = (uint16_t)(b0_pop(cpu));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_854e_0000 @ 854E:0000 (phys 0x854E0, 27B, 18 insns)
 * @address 854E:0000 (phys 0x854E0, 27 bytes, 18 insns)
 * @ghidra void FUN_8000_54e0(undefined2 param_1,undefined2 *param_2,int param_3);
 */
uint16_t post_hw_854e_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->cx);
    b0_push(cpu, cpu->es);
    cpu->flags &= (uint16_t)~B0_FLAG_DF;
    cpu->cx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->ax = (uint16_t)((uint16_t)0xDEADU);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_str_op(cpu, "rep stosw word ptr es:[di], ax");
    cpu->es = (uint16_t)(b0_pop(cpu));
    cpu->cx = (uint16_t)(b0_pop(cpu));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8550_0000 @ 8550:0000 (phys 0x85500, 35B, 20 insns)
 * @address 8550:0000 (phys 0x85500, 35 bytes, 20 insns)
 * @ghidra void FUN_8000_5500(void);
 */
uint16_t post_hw_8550_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_rcr16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    if (B0_CF(cpu)) goto L_8550E;
    goto L_8550F;
L_8550E:
    cpu->sp = (uint16_t)(b0_dec16(cpu, cpu->sp));
L_8550F:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_push(cpu, cpu->ax);
    b0_indirect_call(cpu, 0x85517U); /* lcall [bp + 0xe] */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8553_0000 @ 8553:0000 (phys 0x85530, 27B, 18 insns)
 * @address 8553:0000 (phys 0x85530, 27 bytes, 18 insns)
 * @ghidra void FUN_8000_5530(undefined2 param_1,undefined2 *param_2,undefined2 *param_3,int param_4);
 */
uint16_t post_hw_8553_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ds);
    b0_push(cpu, cpu->es);
    cpu->flags &= (uint16_t)~B0_FLAG_DF;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->cx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    b0_str_op(cpu, "rep movsw word ptr es:[di], word ptr [si]");
    cpu->es = (uint16_t)(b0_pop(cpu));
    cpu->ds = (uint16_t)(b0_pop(cpu));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8555_0000 @ 8555:0000 (phys 0x85550, 48B, 27 insns)
 * @address 8555:0000 (phys 0x85550, 48 bytes, 27 insns)
 * @ghidra void FUN_8000_5550(undefined2 param_1,undefined4 param_2,undefined4 param_3,int param_4);
 */
uint16_t post_hw_8555_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ds);
    b0_push(cpu, cpu->es);
    cpu->flags &= (uint16_t)~B0_FLAG_DF;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->ax));
    cpu->cx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
L_8556D:
    if ((cpu->cx == 0U)) goto L_85578;
    b0_str_op(cpu, "movsw");
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, (uint16_t)0x0004U));
    cpu->di = (uint16_t)(b0_sub16(cpu, cpu->di, (uint16_t)0x0004U));
    if ((--cpu->cx, cpu->cx != 0U)) goto L_8556D;
L_85578:
    cpu->es = (uint16_t)(b0_pop(cpu));
    cpu->ds = (uint16_t)(b0_pop(cpu));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief Initialize NVRAM structures post-POST
 * @address 8558:0099 (phys 0x85619, 100 bytes, 41 insns)
 * @ghidra void FUN_8000_5619(void);
 * @calls common_io_out8(E07F:0000), diag_delay_spin(831E:003F)
 */
uint16_t bank0_nvram_init(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3302U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00FFU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x831EU, 0x003FU); /* diag_delay_spin */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0022U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3302U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_85650:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0041U);
    if (!B0_CF(cpu)) goto L_85677;
    cpu->ax = (uint16_t)((uint16_t)0x00FFU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x831EU, 0x003FU); /* diag_delay_spin */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x00E0U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3302U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_85650;
L_85677:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8558_00fd @ 8558:00FD (phys 0x8567D, 572B, 208 insns)
 * @address 8558:00FD (phys 0x8567D, 572 bytes, 208 insns)
 * @ghidra void FUN_8000_567d(undefined2 param_1,undefined1 *param_2);
 * @calls bank0_nvram_init(8558:0099), common_io_in8_ptr(E07E:0000), common_io_in8_u16ptr(E080:0000), common_io_out8(E07F:0000), diag_delay_spin(831E:003F)
 */
uint16_t post_hw_8558_00fd(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0020U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x3300U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)((uint16_t)0x00AAU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x00CCU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)((uint16_t)0x00F0U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0055U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    b0_far_call(cpu, 0x8558U, 0x0099U); /* bank0_nvram_init */
    cpu->ax = (uint16_t)((uint16_t)0x0070U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3302U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)((uint16_t)0x0000U));
L_856C7:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x0008U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_856F6;
    cpu->ax = (uint16_t)(cpu->bp);
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U))));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x0018U));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3300U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07EU, 0x0000U); /* common_io_in8_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x00FFU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x831EU, 0x003FU); /* diag_delay_spin */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)))));
    goto L_856C7;
L_856F6:
    cpu->ax = (uint16_t)((uint16_t)0x0090U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3302U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)((uint16_t)0x0000U));
L_8570B:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x0008U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_85725;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)));
    cpu->ax = (uint16_t)((uint16_t)0x3300U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)))));
    goto L_8570B;
L_85725:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)((uint16_t)0xFFFFU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x0001U));
L_85734:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)), (uint16_t)0x0004U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_8573D;
    goto L_857FE;
L_8573D:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x0008U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_8574F;
    goto L_857F0;
L_8574F:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_85758;
    goto L_857F0;
L_85758:
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, (uint16_t)0x0060U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3302U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3300U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    cpu->di = (uint16_t)(b0_dec16(cpu, cpu->di));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->bp));
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di - 0x20U)));
    if (B0_ZF(cpu)) goto L_857BF;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_857BF;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    cpu->si = (uint16_t)(b0_dec16(cpu, cpu->si));
    cpu->si = (uint16_t)(b0_shl16(cpu, cpu->si, (uint8_t)((uint8_t)0x01U)));
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, cpu->bp));
    b0_push(cpu, cpu->ss);
    cpu->es = (uint16_t)(b0_pop(cpu));
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si - 0x20U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
L_857BF:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, (uint16_t)0x0080U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3302U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->bp));
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di - 0x20U)));
    cpu->ax = (uint16_t)((uint16_t)0x3300U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_8573D;
L_857F0:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    cpu->ax = (uint16_t)(b0_neg16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)))));
    goto L_85734;
L_857FE:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)((uint16_t)0x0007U));
L_85803:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_8580C;
    goto L_85895;
L_8580C:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, (uint16_t)0x0060U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3302U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3300U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)));
    if (B0_ZF(cpu)) goto L_85861;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_85861;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
L_85861:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, (uint16_t)0x0080U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3302U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->di = (uint16_t)(cpu->bp);
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U))));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di - 0x18U)));
    b0_misc_op(cpu, "cwde ");
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3300U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)))));
    goto L_85803;
L_85895:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_misc_op(cpu, "cdq ");
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)(cpu->dx));
    b0_far_call(cpu, 0x8558U, 0x0099U); /* bank0_nvram_init */
    cpu->ax = (uint16_t)((uint16_t)0x7FFFU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x831EU, 0x003FU); /* diag_delay_spin */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8558_0339 @ 8558:0339 (phys 0x858B9, 512B, 180 insns)
 * @address 8558:0339 (phys 0x858B9, 512 bytes, 180 insns)
 * @ghidra void FUN_8000_58b9(undefined2 param_1,undefined1 *param_2);
 * @calls bank0_nvram_init(8558:0099), common_io_in8_ptr(E07E:0000), common_io_in8_u16ptr(E080:0000), common_io_out8(E07F:0000), diag_delay_spin(831E:003F)
 */
uint16_t post_hw_8558_0339(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x3300U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0070U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3302U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_858F3:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0008U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_85922;
    cpu->ax = (uint16_t)(cpu->bp);
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x0010U));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3300U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07EU, 0x0000U); /* common_io_in8_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x00FFU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x831EU, 0x003FU); /* diag_delay_spin */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_858F3;
L_85922:
    b0_far_call(cpu, 0x8558U, 0x0099U); /* bank0_nvram_init */
    cpu->ax = (uint16_t)((uint16_t)0x00DDU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3302U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3302U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0080U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0080U);
    if (B0_ZF(cpu)) goto L_85976;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0080U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0080U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x3302U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
L_85976:
    cpu->ax = (uint16_t)((uint16_t)0x00FFU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x831EU, 0x003FU); /* diag_delay_spin */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3302U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0080U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0080U);
    if (!B0_ZF(cpu)) goto L_859C7;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_859C7;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x32U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0080U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x3302U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
L_859C7:
    cpu->ax = (uint16_t)((uint16_t)0x0060U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3302U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3300U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x00FFU);
    if (B0_ZF(cpu)) goto L_85A0B;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_85A0B;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x33U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x00FFU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
L_85A0B:
    cpu->ax = (uint16_t)((uint16_t)0x00D3U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3302U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00FFU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x831EU, 0x003FU); /* diag_delay_spin */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0060U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3302U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3300U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_85A6A;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_85A6A;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x34U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
L_85A6A:
    b0_far_call(cpu, 0x8558U, 0x0099U); /* bank0_nvram_init */
    cpu->ax = (uint16_t)((uint16_t)0x0090U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3302U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_85A84:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0008U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_85AA7;
    cpu->di = (uint16_t)(cpu->bp);
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di - 0x10U)));
    b0_misc_op(cpu, "cwde ");
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3300U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_85A84;
L_85AA7:
    cpu->ax = (uint16_t)((uint16_t)0x7FFFU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x831EU, 0x003FU); /* diag_delay_spin */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief POST[14] (LED 0x0E): 8279 / Front-panel interface test
 * @address 8558:0539 (phys 0x85AB9, 235 bytes, 85 insns)
 * @ghidra void FUN_8000_5ab9(undefined2 param_1,undefined1 *param_2);
 * @calls bank0_nvram_init(8558:0099), common_io_out8(E07F:0000), diag_delay_abortable(831E:0000), diag_delay_spin(831E:003F), far_e206_0000(E206:0000), far_e206_009e(E206:009E), far_e206_00ef(E206:00EF), far_e206_035b(E206:035B)
 */
uint16_t post_8279_front_panel(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_far_call(cpu, 0x8558U, 0x0099U); /* bank0_nvram_init */
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x009EU); /* far_e206_009e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_85AD9;
    goto L_85B7F;
L_85AD9:
    cpu->ax = (uint16_t)((uint16_t)0x0024U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x00EFU); /* far_e206_00ef */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3400U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0400U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x831EU, 0x003FU); /* diag_delay_spin */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3400U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0400U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x831EU, 0x0000U); /* diag_delay_abortable */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x3302U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0024U));
    { uint16_t _ea = (uint16_t)(0x624U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    { uint16_t _ea = (uint16_t)(0x624U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0024U);
    if (B0_ZF(cpu)) goto L_85B5E;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
L_85B5E:
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0024U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x035BU); /* far_e206_035b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_85B8F;
L_85B7F:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0x0004U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x32U));
L_85B8F:
    b0_far_call(cpu, 0x8558U, 0x0099U); /* bank0_nvram_init */
    cpu->ax = (uint16_t)((uint16_t)0x7FFFU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x831EU, 0x003FU); /* diag_delay_spin */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief Check NVRAM for Extended Diagnostics request (0x07CF)
 * @address 85BB:0000 (phys 0x85BB0, 162 bytes, 60 insns)
 * @ghidra void FUN_8000_5bb0(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_out8(E07F:0000), diag_delay_spin(831E:003F), post_test_8279_fifo_drain(8558:0000)
 */
uint16_t bank0_check_diag_request(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0012U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x3300U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x07FFU));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0x07FFU));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3400U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8558U, 0x0000U); /* post_test_8279_fifo_drain */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3400U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x3FFFU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x831EU, 0x003FU); /* diag_delay_spin */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8558U, 0x0000U); /* post_test_8279_fifo_drain */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x007FU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_and16(cpu, cpu->di, (uint16_t)0x000FU));
    B0_SET_LO(cpu->cx, (uint8_t)0x04U);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->di));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)), (uint16_t)0x07FFU);
    if (B0_ZF(cpu)) goto L_85C40;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
L_85C40:
    cpu->ax = (uint16_t)((uint16_t)0x7FFFU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x831EU, 0x003FU); /* diag_delay_spin */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_85bb_00a2 @ 85BB:00A2 (phys 0x85C52, 759B, 261 insns)
 * @address 85BB:00A2 (phys 0x85C52, 759 bytes, 261 insns)
 * @ghidra void FUN_8000_5c52(undefined2 param_1,undefined1 *param_2);
 * @calls bank0_nvram_init(8558:0099), common_io_in8_ptr(E07E:0000), common_memcpy_ds(F9A4:0000), common_vrtx_qsignal(EFEB:0704), diag_prepare_screen(82B5:00D6), dtex_91b6_02a0(91B6:02A0), dtex_91b6_036e(91B6:036E), dtex_935f_0000(935F:0000), dtex_9369_0000(9369:0000), dtex_9420_0000(9420:0000), ... (+5 more)
 */
uint16_t post_hw_85bb_00a2(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x002EU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0000U));
L_85C64:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)), (uint16_t)0x0008U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_85C85;
    cpu->di = (uint16_t)(cpu->bp);
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di - 0x2AU), (uint8_t)((uint8_t)0x32U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)));
    b0_far_call(cpu, 0xF5F3U, 0x0AB2U); /* far_f5f3_0ab2 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)))));
    goto L_85C64;
L_85C85:
    cpu->ax = (uint16_t)((uint16_t)0x0032U);
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint8_t)(B0_AL(cpu)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x21U), (uint8_t)(B0_AL(cpu)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x22U), (uint8_t)(B0_AL(cpu)));
    b0_far_call(cpu, 0x8558U, 0x0099U); /* bank0_nvram_init */
    b0_far_call(cpu, 0x82B5U, 0x00D6U); /* diag_prepare_screen */
    { uint16_t _ea = (uint16_t)(0x3A6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x3A2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x39EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x39AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x82B5U, 0x02ADU); /* post_hw_82b5_02ad */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0000U));
L_85CC8:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)), (uint16_t)0x0011U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_85D1B;
    cpu->ax = (uint16_t)((uint16_t)0x000EU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x3AAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x049AU));
    cpu->dx = (uint16_t)(cpu->cs);
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0x3ACU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x458U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x456U)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9420U, 0x0000U); /* dtex_9420_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)))));
    goto L_85CC8;
L_85D1B:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0000U));
L_85D20:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)), (uint16_t)0x000BU);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_85D86;
    cpu->ax = (uint16_t)((uint16_t)0x000EU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x3AAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x03BCU));
    cpu->dx = (uint16_t)(cpu->cs);
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0x3ACU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x3B2U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x3B0U)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9420U, 0x0000U); /* dtex_9420_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)))));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x3B2U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x3B0U)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9420U, 0x0000U); /* dtex_9420_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)))));
    goto L_85D20;
L_85D86:
    b0_far_call(cpu, 0x91B6U, 0x02A0U); /* dtex_91b6_02a0 */
L_85D8B:
    { uint16_t _ea = (uint16_t)(0x3B4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_85DA9;
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEFEBU, 0x0704U); /* common_vrtx_qsignal */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x3B4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0xFFFFU));
L_85DA9:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x3B8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xF2EBU, 0x0000U); /* far_f2eb_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2BU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4202U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07EU, 0x0000U); /* common_io_in8_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x2BU), (uint8_t)(b0_and8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x2BU)), (uint8_t)0x01U)));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_85DE8;
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x2BU)), (uint8_t)0x01U);
    if (!B0_ZF(cpu)) goto L_85DA9;
L_85DE8:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)), (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_85DF1;
    goto L_85ED5;
L_85DF1:
    { uint16_t _ea = (uint16_t)(0x3B4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0x935FU, 0x0000U); /* dtex_935f_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x2DU), (uint8_t)(B0_AL(cpu)));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x000BU);
    if (B0_ZF(cpu)) goto L_85E15;
    goto L_85EF7;
L_85E15:
    b0_far_call(cpu, 0xF5F3U, 0x0B83U); /* far_f5f3_0b83 */
    cpu->ax = (uint16_t)((uint16_t)0x000EU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x3AAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x03BCU));
    cpu->dx = (uint16_t)(cpu->cs);
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0x3ACU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(cpu->bp);
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di - 0x2AU)), (uint8_t)0x33U);
    if (!B0_ZF(cpu)) goto L_85E74;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0008U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_85E62;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_far_call(cpu, 0xF5F3U, 0x0AB2U); /* far_f5f3_0ab2 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_85E62:
    cpu->di = (uint16_t)(cpu->bp);
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di - 0x2AU), (uint8_t)((uint8_t)0x32U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)((uint16_t)0x0002U));
    goto L_85EA2;
L_85E74:
    cpu->di = (uint16_t)(cpu->bp);
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di - 0x2AU)), (uint8_t)0x32U);
    if (!B0_ZF(cpu)) goto L_85EA2;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0008U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_85E92;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_far_call(cpu, 0xF5F3U, 0x0A17U); /* far_f5f3_0a17 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_85E92:
    cpu->di = (uint16_t)(cpu->bp);
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di - 0x2AU), (uint8_t)((uint8_t)0x33U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)((uint16_t)0x0003U));
L_85EA2:
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x3B2U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x3B0U)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9420U, 0x0000U); /* dtex_9420_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)))));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x3B2U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x3B0U)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9420U, 0x0000U); /* dtex_9420_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    goto L_85EF7;
L_85ED5:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2CU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4206U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07EU, 0x0000U); /* common_io_in8_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x2CU)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9369U, 0x0000U); /* dtex_9369_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x2DU), (uint8_t)(B0_AL(cpu)));
L_85EF7:
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x2DU)), (uint8_t)0x58U);
    if (B0_ZF(cpu)) goto L_85F00;
    goto L_85D8B;
L_85F00:
    b0_far_call(cpu, 0x8558U, 0x0099U); /* bank0_nvram_init */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0000U));
L_85F0A:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)), (uint16_t)0x0008U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_85F20;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)));
    b0_far_call(cpu, 0xF5F3U, 0x0AB2U); /* far_f5f3_0ab2 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)))));
    goto L_85F0A;
L_85F20:
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF5F3U, 0x0A17U); /* far_f5f3_0a17 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF5F3U, 0x0A17U); /* far_f5f3_0a17 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_far_call(cpu, 0x91B6U, 0x036EU); /* dtex_91b6_036e */
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x20U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_85bb_0620 @ 85BB:0620 (phys 0x861D0, 253B, 94 insns)
 * @address 85BB:0620 (phys 0x861D0, 253 bytes, 94 insns)
 * @ghidra void FUN_8000_61d0(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_out8(E07F:0000), diag_delay_spin(831E:003F), post_test_8279_fifo_drain(8558:0000)
 */
uint16_t post_hw_85bb_0620(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0018U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x3300U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x7U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xBU), (uint16_t)((uint16_t)0x0000U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3400U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8558U, 0x0000U); /* post_test_8279_fifo_drain */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3400U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x3FFFU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x831EU, 0x003FU); /* diag_delay_spin */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8558U, 0x0000U); /* post_test_8279_fifo_drain */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    b0_misc_op(cpu, "cdq ");
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    b0_misc_op(cpu, "cdq ");
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    cpu->cx = (uint16_t)((uint16_t)0x0008U);
L_8625E:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->dx = (uint16_t)(b0_rcl16(cpu, cpu->dx, (uint8_t)((uint8_t)0x01U)));
    if ((--cpu->cx, cpu->cx != 0U)) goto L_8625E;
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U))));
    cpu->dx = (uint16_t)(b0_or16(cpu, cpu->dx, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    b0_misc_op(cpu, "cdq ");
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    cpu->cx = (uint16_t)((uint16_t)0x0008U);
L_86283:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->dx = (uint16_t)(b0_rcl16(cpu, cpu->dx, (uint8_t)((uint8_t)0x01U)));
    if ((--cpu->cx, cpu->cx != 0U)) goto L_86283;
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U))));
    cpu->dx = (uint16_t)(b0_or16(cpu, cpu->dx, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->dx));
    cpu->cx = (uint16_t)((uint16_t)0x0002U);
L_86298:
    cpu->dx = (uint16_t)(b0_shr16(cpu, cpu->dx, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rcr16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    if ((--cpu->cx, cpu->cx != 0U)) goto L_86298;
    cpu->dx = (uint16_t)(b0_and16(cpu, cpu->dx, (uint16_t)0x003FU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->dx));
    if (B0_ZF(cpu)) goto L_862BB;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xBU), (uint16_t)(cpu->dx));
L_862BB:
    cpu->ax = (uint16_t)((uint16_t)0x7FFFU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x831EU, 0x003FU); /* diag_delay_spin */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_85bb_071d @ 85BB:071D (phys 0x862CD, 220B, 79 insns)
 * @address 85BB:071D (phys 0x862CD, 220 bytes, 79 insns)
 * @ghidra void FUN_8000_62cd(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_out8(E07F:0000), diag_delay_spin(831E:003F), post_test_8279_fifo_drain(8558:0000)
 */
uint16_t post_hw_85bb_071d(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0018U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x3300U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x7U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xBU), (uint16_t)((uint16_t)0x0000U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3400U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8558U, 0x0000U); /* post_test_8279_fifo_drain */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3400U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x3FFFU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x831EU, 0x003FU); /* diag_delay_spin */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8558U, 0x0000U); /* post_test_8279_fifo_drain */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->di = (uint16_t)(b0_and16(cpu, cpu->di, (uint16_t)0x0007U));
    cpu->ax = (uint16_t)(cpu->di);
    b0_misc_op(cpu, "cdq ");
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_misc_op(cpu, "cdq ");
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    cpu->cx = (uint16_t)((uint16_t)0x0008U);
L_86361:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->dx = (uint16_t)(b0_rcl16(cpu, cpu->dx, (uint8_t)((uint8_t)0x01U)));
    if ((--cpu->cx, cpu->cx != 0U)) goto L_86361;
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U))));
    cpu->dx = (uint16_t)(b0_or16(cpu, cpu->dx, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)), (uint16_t)0x07FFU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U))));
    if (B0_ZF(cpu)) goto L_86397;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xBU), (uint16_t)(cpu->dx));
L_86397:
    cpu->ax = (uint16_t)((uint16_t)0x7FFFU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x831EU, 0x003FU); /* diag_delay_spin */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_85bb_07f9 @ 85BB:07F9 (phys 0x863A9, 264B, 97 insns)
 * @address 85BB:07F9 (phys 0x863A9, 264 bytes, 97 insns)
 * @ghidra void FUN_8000_63a9(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_out8(E07F:0000), diag_delay_spin(831E:003F), post_test_8279_fifo_drain(8558:0000)
 */
uint16_t post_hw_85bb_07f9(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0018U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x3300U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0xFFFFU));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x7U), (uint16_t)((uint16_t)0x003FU));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0xFFFFU));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xBU), (uint16_t)((uint16_t)0x003FU));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3400U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x3FFFU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x831EU, 0x003FU); /* diag_delay_spin */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8558U, 0x0000U); /* post_test_8279_fifo_drain */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    b0_misc_op(cpu, "cdq ");
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    b0_misc_op(cpu, "cdq ");
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    cpu->cx = (uint16_t)((uint16_t)0x0008U);
L_8641A:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->dx = (uint16_t)(b0_rcl16(cpu, cpu->dx, (uint8_t)((uint8_t)0x01U)));
    if ((--cpu->cx, cpu->cx != 0U)) goto L_8641A;
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U))));
    cpu->dx = (uint16_t)(b0_or16(cpu, cpu->dx, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    b0_misc_op(cpu, "cdq ");
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    cpu->cx = (uint16_t)((uint16_t)0x0008U);
L_8643F:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->dx = (uint16_t)(b0_rcl16(cpu, cpu->dx, (uint8_t)((uint8_t)0x01U)));
    if ((--cpu->cx, cpu->cx != 0U)) goto L_8643F;
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U))));
    cpu->dx = (uint16_t)(b0_or16(cpu, cpu->dx, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->dx));
    cpu->cx = (uint16_t)((uint16_t)0x0002U);
L_86454:
    cpu->dx = (uint16_t)(b0_shr16(cpu, cpu->dx, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rcr16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    if ((--cpu->cx, cpu->cx != 0U)) goto L_86454;
    cpu->dx = (uint16_t)(b0_and16(cpu, cpu->dx, (uint16_t)0x003FU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->dx));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)), (uint16_t)0x003FU);
    if (!B0_ZF(cpu)) goto L_86470;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)), (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_86482;
L_86470:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xBU), (uint16_t)(cpu->dx));
L_86482:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3400U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8558U, 0x0000U); /* post_test_8279_fifo_drain */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x7FFFU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x831EU, 0x003FU); /* diag_delay_spin */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_85bb_0901 @ 85BB:0901 (phys 0x864B1, 225B, 80 insns)
 * @address 85BB:0901 (phys 0x864B1, 225 bytes, 80 insns)
 * @ghidra void FUN_8000_64b1(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_out8(E07F:0000), diag_delay_spin(831E:003F), post_test_8279_fifo_drain(8558:0000)
 */
uint16_t post_hw_85bb_0901(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0018U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x3300U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x07FFU));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x7U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0x07FFU));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xBU), (uint16_t)((uint16_t)0x0000U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3400U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x3FFFU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x831EU, 0x003FU); /* diag_delay_spin */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8558U, 0x0000U); /* post_test_8279_fifo_drain */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->di = (uint16_t)(b0_and16(cpu, cpu->di, (uint16_t)0x0007U));
    cpu->ax = (uint16_t)(cpu->di);
    b0_misc_op(cpu, "cdq ");
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_misc_op(cpu, "cdq ");
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    cpu->cx = (uint16_t)((uint16_t)0x0008U);
L_86528:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->dx = (uint16_t)(b0_rcl16(cpu, cpu->dx, (uint8_t)((uint8_t)0x01U)));
    if ((--cpu->cx, cpu->cx != 0U)) goto L_86528;
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U))));
    cpu->dx = (uint16_t)(b0_or16(cpu, cpu->dx, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)), (uint16_t)0x07FFU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)((uint16_t)0x0000U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_86551;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)), (uint16_t)0x07FFU);
    if (B0_ZF(cpu)) goto L_86563;
L_86551:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xBU), (uint16_t)(cpu->dx));
L_86563:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3400U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8558U, 0x0000U); /* post_test_8279_fifo_drain */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x7FFFU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x831EU, 0x003FU); /* diag_delay_spin */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_85bb_09e2 @ 85BB:09E2 (phys 0x86592, 408B, 138 insns)
 * @address 85BB:09E2 (phys 0x86592, 408 bytes, 138 insns)
 * @ghidra void FUN_8000_6592(undefined2 param_1,undefined1 *param_2);
 * @calls bank0_nvram_init(8558:0099), common_io_in8_ptr(E07E:0000), common_vrtx_qsignal(EFEB:0704), diag_prepare_screen(82B5:00D6), dtex_91b6_02a0(91B6:02A0), dtex_91b6_036e(91B6:036E), dtex_935f_0000(935F:0000), dtex_9369_0000(9369:0000), dtex_93fb_0000(93FB:0000), far_f2eb_0000(F2EB:0000)
 */
uint16_t post_hw_85bb_09e2(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x001EU));
    b0_far_call(cpu, 0x8558U, 0x0099U); /* bank0_nvram_init */
    b0_far_call(cpu, 0x82B5U, 0x00D6U); /* diag_prepare_screen */
    { uint16_t _ea = (uint16_t)(0x55AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0225U));
    cpu->ax = (uint16_t)((uint16_t)0x02BFU);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xCU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x93FBU, 0x0000U); /* dtex_93fb_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)((uint16_t)0x0000U));
L_865D8:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)), (uint16_t)0x002BU);
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_86619;
    cpu->ax = (uint16_t)((uint16_t)0x002BU);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U))));
    B0_SET_LO(cpu->cx, (uint8_t)0x04U);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)));
    b0_misc_op(cpu, "cdq ");
    b0_idiv16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x55EU)));
    cpu->dx = (uint16_t)(b0_or16(cpu, cpu->dx, cpu->dx));
    if (B0_ZF(cpu)) goto L_86602;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x000AU));
    goto L_86607;
L_86602:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x0006U));
L_86607:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xCU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x93FBU, 0x0000U); /* dtex_93fb_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)))));
    goto L_865D8;
L_86619:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x02BFU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)((uint16_t)0x0000U));
L_86628:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)), (uint16_t)0x0037U);
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_86667;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x560U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)));
    b0_misc_op(cpu, "cdq ");
    b0_idiv16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x562U)));
    cpu->dx = (uint16_t)(b0_or16(cpu, cpu->dx, cpu->dx));
    if (!B0_ZF(cpu)) goto L_86650;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x000AU));
    goto L_86655;
L_86650:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x0006U));
L_86655:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xCU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x93FBU, 0x0000U); /* dtex_93fb_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)))));
    goto L_86628;
L_86667:
    b0_far_call(cpu, 0x91B6U, 0x02A0U); /* dtex_91b6_02a0 */
L_8666C:
    { uint16_t _ea = (uint16_t)(0x564U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_8668A;
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEFEBU, 0x0704U); /* common_vrtx_qsignal */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x564U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0xFFFFU));
L_8668A:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x568U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xF2EBU, 0x0000U); /* far_f2eb_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1BU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4202U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07EU, 0x0000U); /* common_io_in8_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1BU), (uint8_t)(b0_and8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1BU)), (uint8_t)0x01U)));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_866C9;
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1BU)), (uint8_t)0x01U);
    if (!B0_ZF(cpu)) goto L_8668A;
L_866C9:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_866E9;
    { uint16_t _ea = (uint16_t)(0x564U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    b0_far_call(cpu, 0x935FU, 0x0000U); /* dtex_935f_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_86708;
L_866E9:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1CU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4206U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07EU, 0x0000U); /* common_io_in8_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9369U, 0x0000U); /* dtex_9369_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_86708:
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1DU), (uint8_t)(B0_AL(cpu)));
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1DU)), (uint8_t)0x58U);
    if (B0_ZF(cpu)) goto L_86714;
    goto L_8666C;
L_86714:
    b0_far_call(cpu, 0x8558U, 0x0099U); /* bank0_nvram_init */
    b0_far_call(cpu, 0x91B6U, 0x036EU); /* dtex_91b6_036e */
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x20U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8674_0099 @ 8674:0099 (phys 0x867D9, 97B, 36 insns)
 * @address 8674:0099 (phys 0x867D9, 97 bytes, 36 insns)
 * @ghidra void FUN_8000_67d9(undefined2 param_1,int param_2);
 * @calls common_io_out8(E07F:0000)
 */
uint16_t post_hw_8674_0099(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000EU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x0080U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x00C0U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x00E0U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x00A0U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0080U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x0000U));
L_867FF:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_86834;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x0000U));
L_8680C:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)), (uint16_t)0x0005U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_8682F;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->bp));
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di - 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x203AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)))));
    goto L_8680C;
L_8682F:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)))));
    goto L_867FF;
L_86834:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8674_00fa @ 8674:00FA (phys 0x8683A, 333B, 113 insns)
 * @address 8674:00FA (phys 0x8683A, 333 bytes, 113 insns)
 * @ghidra void FUN_8000_683a(undefined2 param_1,undefined1 *param_2,int param_3);
 * @calls common_io_in8_u16ptr(E080:0000), diag_delay_spin(831E:003F), fp_ctrl_pulse_reset(8674:0000), fp_led_walk_sequence(8674:0038), post_hw_8674_0099(8674:0099)
 */
uint16_t post_hw_8674_00fa(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_misc_op(cpu, "cdq ");
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0x0000U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    b0_far_call(cpu, 0x8674U, 0x0000U); /* fp_ctrl_pulse_reset */
    cpu->ax = (uint16_t)((uint16_t)0x1FFFU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x831EU, 0x003FU); /* diag_delay_spin */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x003FU)));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x003FU);
    if (B0_ZF(cpu)) goto L_868A3;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x003FU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
L_868A3:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8674U, 0x0038U); /* fp_led_walk_sequence */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x003FU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x003EU);
    if (B0_ZF(cpu)) goto L_868F8;
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x003FU);
    if (!B0_ZF(cpu)) goto L_86904;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8674U, 0x0038U); /* fp_led_walk_sequence */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x003FU)));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x003EU);
    if (!B0_ZF(cpu)) goto L_86904;
L_868F8:
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8674U, 0x0099U); /* post_hw_8674_0099 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_86904:
    cpu->ax = (uint16_t)((uint16_t)0x0040U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8674U, 0x0099U); /* post_hw_8674_0099 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8674U, 0x0038U); /* fp_led_walk_sequence */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x003FU)));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_86943;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8674U, 0x0038U); /* fp_led_walk_sequence */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_86943:
    cpu->ax = (uint16_t)((uint16_t)0x003FU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8674U, 0x0038U); /* fp_led_walk_sequence */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x003FU)));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_86981;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_86981;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x32U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
L_86981:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8674_0247 @ 8674:0247 (phys 0x86987, 27B, 14 insns)
 * @address 8674:0247 (phys 0x86987, 27 bytes, 14 insns)
 * @ghidra void FUN_8000_6987(void);
 * @calls post_hw_8674_00fa(8674:00FA)
 */
uint16_t post_hw_8674_0247(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x202CU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x8674U, 0x00FAU); /* post_hw_8674_00fa */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8674_0262 @ 8674:0262 (phys 0x869A2, 27B, 14 insns)
 * @address 8674:0262 (phys 0x869A2, 27 bytes, 14 insns)
 * @ghidra void FUN_8000_69a2(void);
 * @calls post_hw_8674_00fa(8674:00FA)
 */
uint16_t post_hw_8674_0262(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x202EU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x8674U, 0x00FAU); /* post_hw_8674_00fa */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8674_027d @ 8674:027D (phys 0x869BD, 58B, 26 insns)
 * @address 8674:027D (phys 0x869BD, 58 bytes, 26 insns)
 * @ghidra void FUN_8000_69bd(void);
 * @calls common_fpu_push_double(F9CA:0011), common_fpu_status_to_flags(F9CA:0004), common_fpu_trunc_to_int(F9CA:0083)
 */
uint16_t post_hw_8674_027d(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_fpu_op(cpu, "fldz ");
    b0_fpu_op(cpu, "fcomp qword ptr [bp + 0xa]");
    b0_far_call(cpu, 0xF9CAU, 0x0004U); /* common_fpu_status_to_flags */
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_869DC;
    b0_fpu_op(cpu, "fld qword ptr [bp + 0xa]");
    b0_fpu_op(cpu, "fadd qword ptr cs:[0xc84]");
    goto L_869E6;
L_869DC:
    b0_fpu_op(cpu, "fld qword ptr [bp + 0xa]");
    b0_fpu_op(cpu, "fsub qword ptr cs:[0xc84]");
L_869E6:
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_far_call(cpu, 0xF9CAU, 0x0083U); /* common_fpu_trunc_to_int */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8674_02b7 @ 8674:02B7 (phys 0x869F7, 273B, 98 insns)
 * @address 8674:02B7 (phys 0x869F7, 273 bytes, 98 insns)
 * @ghidra void FUN_8000_69f7(undefined2 param_1,int param_2);
 * @calls common_fpu_push_double(F9CA:0011), dtex_93fb_0000(93FB:0000), far_f9e6_0000(F9E6:0000), far_f9e6_0014(F9E6:0014), post_hw_8674_027d(8674:027D)
 */
uint16_t post_hw_8674_02b7(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0024U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0xC8CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    b0_fpu_op(cpu, "fild word ptr [bp + 0xa]");
    b0_fpu_op(cpu, "fmul qword ptr cs:[0xc90]");
    b0_fpu_op(cpu, "fmul qword ptr cs:[0xc98]");
    b0_fpu_op(cpu, "fdiv qword ptr cs:[0xca0]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x24]");
    b0_fpu_op(cpu, "fld qword ptr [bp - 0x24]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_far_call(cpu, 0xF9E6U, 0x0014U); /* far_f9e6_0014 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_fpu_op(cpu, "fmul qword ptr cs:[0xca8]");
    b0_fpu_op(cpu, "fadd qword ptr [bp + 0xe]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x14]");
    b0_fpu_op(cpu, "fld qword ptr [bp - 0x24]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_far_call(cpu, 0xF9E6U, 0x0000U); /* far_f9e6_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_fpu_op(cpu, "fmul qword ptr cs:[0xca8]");
    b0_fpu_op(cpu, "fadd qword ptr [bp + 0x16]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x1c]");
    b0_fpu_op(cpu, "fld qword ptr [bp - 0x14]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_far_call(cpu, 0x8674U, 0x027DU); /* post_hw_8674_027d */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    b0_fpu_op(cpu, "fld qword ptr [bp - 0x1c]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_far_call(cpu, 0x8674U, 0x027DU); /* post_hw_8674_027d */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_fpu_op(cpu, "fld qword ptr [bp - 0x24]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_far_call(cpu, 0xF9E6U, 0x0014U); /* far_f9e6_0014 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_fpu_op(cpu, "fmul qword ptr cs:[0xcb0]");
    b0_fpu_op(cpu, "fadd qword ptr [bp + 0xe]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x14]");
    b0_fpu_op(cpu, "fld qword ptr [bp - 0x24]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_far_call(cpu, 0xF9E6U, 0x0000U); /* far_f9e6_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_fpu_op(cpu, "fmul qword ptr cs:[0xcb0]");
    b0_fpu_op(cpu, "fadd qword ptr [bp + 0x16]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x1c]");
    b0_fpu_op(cpu, "fld qword ptr [bp - 0x14]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_far_call(cpu, 0x8674U, 0x027DU); /* post_hw_8674_027d */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    b0_fpu_op(cpu, "fld qword ptr [bp - 0x1c]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_far_call(cpu, 0x8674U, 0x027DU); /* post_hw_8674_027d */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xCU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x93FBU, 0x0000U); /* dtex_93fb_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8674_03c8 @ 8674:03C8 (phys 0x86B08, 303B, 111 insns)
 * @address 8674:03C8 (phys 0x86B08, 303 bytes, 111 insns)
 * @ghidra void FUN_8000_6b08(void);
 * @calls common_fpu_push_double(F9CA:0011), common_fpu_status_to_flags(F9CA:0004), dtex_93fb_0000(93FB:0000), far_f9e6_0000(F9E6:0000), far_f9e6_0014(F9E6:0014), post_hw_8674_027d(8674:027D)
 */
uint16_t post_hw_8674_03c8(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0024U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x000BU));
    { uint16_t _ea = (uint16_t)(0xC8CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    b0_fpu_op(cpu, "fldz ");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_far_call(cpu, 0xF9E6U, 0x0014U); /* far_f9e6_0014 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_fpu_op(cpu, "fmul qword ptr [bp + 0x1a]");
    b0_fpu_op(cpu, "fadd qword ptr [bp + 0xa]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x14]");
    b0_fpu_op(cpu, "fldz ");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_far_call(cpu, 0xF9E6U, 0x0000U); /* far_f9e6_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_fpu_op(cpu, "fmul qword ptr [bp + 0x1a]");
    b0_fpu_op(cpu, "fadd qword ptr [bp + 0x12]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x1c]");
    b0_fpu_op(cpu, "fld qword ptr [bp - 0x14]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_far_call(cpu, 0x8674U, 0x027DU); /* post_hw_8674_027d */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    b0_fpu_op(cpu, "fld qword ptr [bp - 0x1c]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_far_call(cpu, 0x8674U, 0x027DU); /* post_hw_8674_027d */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_fpu_op(cpu, "fld qword ptr cs:[0xcb8]");
L_86B85:
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x24]");
    b0_fpu_op(cpu, "fld qword ptr cs:[0xc90]");
    b0_fpu_op(cpu, "fmul qword ptr cs:[0xc98]");
    b0_fpu_op(cpu, "fadd qword ptr cs:[0xcb8]");
    b0_fpu_op(cpu, "fcomp qword ptr [bp - 0x24]");
    b0_far_call(cpu, 0xF9CAU, 0x0004U); /* common_fpu_status_to_flags */
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_86BA9;
    goto L_86C31;
L_86BA9:
    b0_fpu_op(cpu, "fld qword ptr [bp - 0x24]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_far_call(cpu, 0xF9E6U, 0x0014U); /* far_f9e6_0014 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_fpu_op(cpu, "fmul qword ptr [bp + 0x1a]");
    b0_fpu_op(cpu, "fadd qword ptr [bp + 0xa]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x14]");
    b0_fpu_op(cpu, "fld qword ptr [bp - 0x24]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_far_call(cpu, 0xF9E6U, 0x0000U); /* far_f9e6_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_fpu_op(cpu, "fmul qword ptr [bp + 0x1a]");
    b0_fpu_op(cpu, "fadd qword ptr [bp + 0x12]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x1c]");
    b0_fpu_op(cpu, "fld qword ptr [bp - 0x14]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_far_call(cpu, 0x8674U, 0x027DU); /* post_hw_8674_027d */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    b0_fpu_op(cpu, "fld qword ptr [bp - 0x1c]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_far_call(cpu, 0x8674U, 0x027DU); /* post_hw_8674_027d */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xCU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x93FBU, 0x0000U); /* dtex_93fb_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_fpu_op(cpu, "fld qword ptr cs:[0xcb8]");
    b0_fpu_op(cpu, "fadd qword ptr [bp - 0x24]");
    goto L_86B85;
L_86C31:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8674_04f7 @ 8674:04F7 (phys 0x86C37, 76B, 29 insns)
 * @address 8674:04F7 (phys 0x86C37, 76 bytes, 29 insns)
 * @ghidra void FUN_8000_6c37(void);
 * @calls dtex_9420_0000(9420:0000)
 */
uint16_t post_hw_8674_04f7(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000EU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x0002U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0xC8CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0001U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xEU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9420U, 0x0000U); /* dtex_9420_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8674_0543 @ 8674:0543 (phys 0x86C83, 55B, 24 insns)
 * @address 8674:0543 (phys 0x86C83, 55 bytes, 24 insns)
 * @ghidra void FUN_8000_6c83(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,undefined2 param_5);
 * @calls common_sprintf_a(F8BE:0000), post_hw_8674_04f7(8674:04F7)
 */
uint16_t post_hw_8674_0543(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x1034U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x8674U, 0x04F7U); /* post_hw_8674_04f7 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8674_057a @ 8674:057A (phys 0x86CBA, 192B, 74 insns)
 * @address 8674:057A (phys 0x86CBA, 192 bytes, 74 insns)
 * @ghidra void FUN_8000_6cba(undefined2 param_1,int *param_2,int *param_3,int *param_4);
 * @calls common_fpu_push_double(F9CA:0011), post_hw_8674_02b7(8674:02B7)
 */
uint16_t post_hw_8674_057a(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_fpu_op(cpu, "fld qword ptr [bp + 0x1e]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_fpu_op(cpu, "fld qword ptr [bp + 0x16]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    cpu->ax = (uint16_t)((uint16_t)0x000BU);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x12U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x8674U, 0x02B7U); /* post_hw_8674_02b7 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0014U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0020U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_86CFD;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0040U)));
    goto L_86D07;
L_86CFD:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0xFFE0U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_86D07;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0040U)));
L_86D07:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x12U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), cpu->ax)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0031U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_86D26;
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0032U)));
    goto L_86D31;
L_86D26:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x12U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_86D31;
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0032U)));
L_86D31:
    b0_fpu_op(cpu, "fld qword ptr [bp + 0x1e]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_fpu_op(cpu, "fld qword ptr [bp + 0x16]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    cpu->ax = (uint16_t)((uint16_t)0x000FU);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x12U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x8674U, 0x02B7U); /* post_hw_8674_02b7 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0014U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x26U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(b0_add8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), B0_AL(cpu))));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x26U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x7EU);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_86D69;
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x5FU)));
    goto L_86D74;
L_86D69:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x26U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x20U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_86D74;
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(b0_add8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x5FU)));
L_86D74:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8674_063a @ 8674:063A (phys 0x86D7A, 1610B, 568 insns)
 * @address 8674:063A (phys 0x86D7A, 1610 bytes, 568 insns)
 * @ghidra void FUN_8000_6d7a(undefined2 param_1,undefined1 *param_2);
 * @calls common_fpu_push_double(F9CA:0011), common_io_in8_ptr(E07E:0000), common_io_in8_u16ptr(E080:0000), common_vrtx_delay_ms(EFEB:069E), common_vrtx_qsignal(EFEB:0704), diag_clear_screen(82B5:009D), diag_draw_polygons(82B5:0000), diag_prepare_screen(82B5:00D6), dss_820d_0000(820D:0000), dtex_91b6_02a0(91B6:02A0), ... (+13 more)
 */
uint16_t post_hw_8674_063a(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0044U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x38U), (uint8_t)((uint8_t)0x20U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x37U), (uint8_t)((uint8_t)0x20U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x36U), (uint8_t)((uint8_t)0x00U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x3BU), (uint8_t)((uint8_t)0x20U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x3AU), (uint8_t)((uint8_t)0x20U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x39U), (uint8_t)((uint8_t)0x00U));
    b0_far_call(cpu, 0x8674U, 0x0000U); /* fp_ctrl_pulse_reset */
    b0_far_call(cpu, 0x82B5U, 0x00D6U); /* diag_prepare_screen */
    { uint16_t _ea = (uint16_t)(0xCCCU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0xCC8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0xCC4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0xCC0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x82B5U, 0x02ADU); /* post_hw_82b5_02ad */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_fpu_op(cpu, "fld qword ptr cs:[0xca8]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_fpu_op(cpu, "fld qword ptr cs:[0xcd8]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_fpu_op(cpu, "fld qword ptr cs:[0xcd0]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_far_call(cpu, 0x8674U, 0x03C8U); /* post_hw_8674_03c8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0018U));
    b0_fpu_op(cpu, "fld qword ptr cs:[0xcb0]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_fpu_op(cpu, "fld qword ptr cs:[0xcd8]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_fpu_op(cpu, "fld qword ptr cs:[0xcd0]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_far_call(cpu, 0x8674U, 0x03C8U); /* post_hw_8674_03c8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0018U));
    b0_fpu_op(cpu, "fld qword ptr cs:[0xca8]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_fpu_op(cpu, "fld qword ptr cs:[0xce0]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_fpu_op(cpu, "fld qword ptr cs:[0xcd0]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_far_call(cpu, 0x8674U, 0x03C8U); /* post_hw_8674_03c8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0018U));
    b0_fpu_op(cpu, "fld qword ptr cs:[0xcb0]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_fpu_op(cpu, "fld qword ptr cs:[0xce0]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_fpu_op(cpu, "fld qword ptr cs:[0xcd0]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_far_call(cpu, 0x8674U, 0x03C8U); /* post_hw_8674_03c8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0018U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)((uint16_t)0x0000U));
L_86E71:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)), (uint16_t)0x0032U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_86EA1;
    b0_fpu_op(cpu, "fld qword ptr cs:[0xcd8]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_fpu_op(cpu, "fld qword ptr cs:[0xcd0]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    cpu->ax = (uint16_t)((uint16_t)0x000BU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)));
    b0_far_call(cpu, 0x8674U, 0x02B7U); /* post_hw_8674_02b7 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0014U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)))));
    goto L_86E71;
L_86EA1:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)((uint16_t)0x0000U));
L_86EA6:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)), (uint16_t)0x0032U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_86ED6;
    b0_fpu_op(cpu, "fld qword ptr cs:[0xce0]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_fpu_op(cpu, "fld qword ptr cs:[0xcd0]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    cpu->ax = (uint16_t)((uint16_t)0x000BU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)));
    b0_far_call(cpu, 0x8674U, 0x02B7U); /* post_hw_8674_02b7 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0014U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)))));
    goto L_86EA6;
L_86ED6:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x26U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x24U), (uint16_t)(cpu->ax));
    b0_fpu_op(cpu, "fld qword ptr cs:[0xcd8]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_fpu_op(cpu, "fld qword ptr cs:[0xcd0]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    cpu->ax = (uint16_t)((uint16_t)0x000FU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U)));
    b0_far_call(cpu, 0x8674U, 0x02B7U); /* post_hw_8674_02b7 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0014U));
    b0_fpu_op(cpu, "fld qword ptr cs:[0xce0]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_fpu_op(cpu, "fld qword ptr cs:[0xcd0]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    cpu->ax = (uint16_t)((uint16_t)0x000FU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U)));
    b0_far_call(cpu, 0x8674U, 0x02B7U); /* post_hw_8674_02b7 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0014U));
    cpu->ax = (uint16_t)((uint16_t)0x003FU);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x28U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x003FU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000DU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001BU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x38U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8674U, 0x0543U); /* post_hw_8674_0543 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)((uint16_t)0x003FU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001DU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001BU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x3BU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8674U, 0x0543U); /* post_hw_8674_0543 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x44U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x43U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x41U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x3FU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x3DU), (uint16_t)(cpu->dx));
    b0_far_call(cpu, 0x91B6U, 0x02A0U); /* dtex_91b6_02a0 */
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x32U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x30U), (uint16_t)(cpu->ax));
L_86F81:
    { uint16_t _ea = (uint16_t)(0xCE8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_86F9F;
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEFEBU, 0x0704U); /* common_vrtx_qsignal */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0xCE8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0xFFFFU));
L_86F9F:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2AU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x202CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2EU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x202EU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU)), (uint16_t)0x003FU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2EU), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2EU)), (uint16_t)0x003FU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x28U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU)));
    if (B0_ZF(cpu)) goto L_87041;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x3DU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x3FU)));
    b0_fpu_op(cpu, "fld qword ptr cs:[0xcd8]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_fpu_op(cpu, "fld qword ptr cs:[0xcd0]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x24U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2AU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8674U, 0x057AU); /* post_hw_8674_057a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0020U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x30U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_87029;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x32U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_87029;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU)));
    cpu->ax = (uint16_t)((uint16_t)0x000DU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001BU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x38U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8674U, 0x0543U); /* post_hw_8674_0543 */
    goto L_8703E;
L_87029:
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x22U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x3DU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x3FU)));
    b0_far_call(cpu, 0x8674U, 0x04F7U); /* post_hw_8674_04f7 */
L_8703E:
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_87041:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2EU)));
    if (B0_ZF(cpu)) goto L_870B7;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x41U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x43U)));
    b0_fpu_op(cpu, "fld qword ptr cs:[0xce0]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_fpu_op(cpu, "fld qword ptr cs:[0xcd0]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x26U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2EU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2CU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8674U, 0x057AU); /* post_hw_8674_057a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0020U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x30U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_8709F;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x32U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_8709F;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2EU)));
    cpu->ax = (uint16_t)((uint16_t)0x001DU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001BU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x3BU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8674U, 0x0543U); /* post_hw_8674_0543 */
    goto L_870B4;
L_8709F:
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x22U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x3DU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x3FU)));
    b0_far_call(cpu, 0x8674U, 0x04F7U); /* post_hw_8674_04f7 */
L_870B4:
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_870B7:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0xCECU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xF2EBU, 0x0000U); /* far_f2eb_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x33U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4202U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07EU, 0x0000U); /* common_io_in8_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x33U), (uint8_t)(b0_and8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x33U)), (uint8_t)0x01U)));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_870F9;
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x33U)), (uint8_t)0x01U);
    if (B0_ZF(cpu)) goto L_870F9;
    goto L_86F9F;
L_870F9:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)), (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_87102;
    goto L_8725F;
L_87102:
    { uint16_t _ea = (uint16_t)(0xCE8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0x935FU, 0x0000U); /* dtex_935f_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x35U), (uint8_t)(B0_AL(cpu)));
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x35U)), (uint8_t)0x58U);
    if (!B0_ZF(cpu)) goto L_87126;
    goto L_87281;
L_87126:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0005U);
    if (B0_ZF(cpu)) goto L_87131;
    goto L_87281;
L_87131:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0006U);
    if (B0_ZF(cpu)) goto L_8713A;
    goto L_871ED;
L_8713A:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x30U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_87189;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x30U), (uint16_t)((uint16_t)0x0000U));
L_87145:
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x44U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x43U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x41U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x3FU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x3DU), (uint16_t)(cpu->dx));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU)));
    cpu->ax = (uint16_t)((uint16_t)0x000DU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001BU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x38U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8674U, 0x0543U); /* post_hw_8674_0543 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2EU)));
    cpu->ax = (uint16_t)((uint16_t)0x001DU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001BU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x3BU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8674U, 0x0543U); /* post_hw_8674_0543 */
L_87183:
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    goto L_87281;
L_87189:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x30U), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x38U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x3FU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x3DU), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x37U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x43U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x41U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)((uint16_t)0x001BU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x22U), (uint16_t)((uint16_t)0x000DU));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000DU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001BU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x38U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8674U, 0x04F7U); /* post_hw_8674_04f7 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x32U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_871D0;
    goto L_87281;
L_871D0:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x32U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001DU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001BU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x3BU));
L_871E5:
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8674U, 0x04F7U); /* post_hw_8674_04f7 */
    goto L_87183;
L_871ED:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x000EU);
    if (B0_ZF(cpu)) goto L_871F6;
    goto L_87281;
L_871F6:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x32U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_87204;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x32U), (uint16_t)((uint16_t)0x0000U));
    goto L_87145;
L_87204:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x32U), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x3BU));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x3FU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x3DU), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x3AU));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x43U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x41U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)((uint16_t)0x001BU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x22U), (uint16_t)((uint16_t)0x001DU));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001DU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001BU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x3BU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8674U, 0x04F7U); /* post_hw_8674_04f7 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x30U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_87281;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x30U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000DU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001BU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x38U));
    goto L_871E5;
L_8725F:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x34U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4206U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07EU, 0x0000U); /* common_io_in8_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x34U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9369U, 0x0000U); /* dtex_9369_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x35U), (uint8_t)(B0_AL(cpu)));
L_87281:
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x35U)), (uint8_t)0x58U);
    if (B0_ZF(cpu)) goto L_8728A;
    goto L_86F81;
L_8728A:
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x38U)), (uint8_t)0x42U);
    if (!B0_ZF(cpu)) goto L_87296;
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x37U)), (uint8_t)0x52U);
    if (B0_ZF(cpu)) goto L_872A8;
L_87296:
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x3BU)), (uint8_t)0x42U);
    if (B0_ZF(cpu)) goto L_8729F;
    goto L_873B3;
L_8729F:
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x3AU)), (uint8_t)0x52U);
    if (B0_ZF(cpu)) goto L_872A8;
    goto L_873B3;
L_872A8:
    b0_far_call(cpu, 0x82B5U, 0x009DU); /* diag_clear_screen */
    cpu->ax = (uint16_t)((uint16_t)0x025FU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0047U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0D50U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x82B5U, 0x0000U); /* diag_draw_polygons */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)((uint16_t)0x025FU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0093U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0D50U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x82B5U, 0x0000U); /* diag_draw_polygons */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)((uint16_t)0x025FU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x00E4U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0F50U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x82B5U, 0x0000U); /* diag_draw_polygons */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)((uint16_t)0x025FU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x013FU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0CF0U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x82B5U, 0x0000U); /* diag_draw_polygons */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)((uint16_t)0x025FU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0190U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0D50U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x82B5U, 0x0000U); /* diag_draw_polygons */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x30U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_87322;
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0xBU), (uint8_t)((uint8_t)0x34U));
    goto L_87326;
L_87322:
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0xBU), (uint8_t)((uint8_t)0x35U));
L_87326:
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint8_t)((uint8_t)0xFEU));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE082U, 0x0000U); /* far_e082_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0000U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x30U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_87362;
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x3BU)), (uint8_t)0x5AU);
    if (!B0_ZF(cpu)) goto L_87362;
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x3AU)), (uint8_t)0x7BU);
    if (!B0_ZF(cpu)) goto L_87362;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    goto L_87376;
L_87362:
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x38U)), (uint8_t)0x39U);
    if (!B0_ZF(cpu)) goto L_8737F;
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x37U)), (uint8_t)0x25U);
    if (!B0_ZF(cpu)) goto L_8737F;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
L_87376:
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8778U, 0x022EU); /* post_hw_8778_022e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_8737F:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x820DU, 0x0000U); /* dss_820d_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF2EBU, 0x0000U); /* far_f2eb_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_873B3;
    cpu->ax = (uint16_t)((uint16_t)0x07D0U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEFEBU, 0x069EU); /* common_vrtx_delay_ms */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_873B3:
    b0_far_call(cpu, 0x91B6U, 0x036EU); /* dtex_91b6_036e */
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x20U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8778_0000 @ 8778:0000 (phys 0x87780, 109B, 45 insns)
 * @address 8778:0000 (phys 0x87780, 109 bytes, 45 insns)
 * @ghidra void FUN_8000_7780(void);
 * @calls common_fpu_load_u16(F9CA:0028), common_fpu_push_double(F9CA:0011), far_f9e6_008c(F9E6:008C), far_f9e6_00a0(F9E6:00A0)
 */
uint16_t post_hw_8778_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xF9CAU, 0x0028U); /* common_fpu_load_u16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_fpu_op(cpu, "fdiv qword ptr cs:[0x320]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 8]");
    b0_fpu_op(cpu, "fld qword ptr cs:[0x328]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_far_call(cpu, 0xF9E6U, 0x008CU); /* far_f9e6_008c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x10]");
    b0_fpu_op(cpu, "fld qword ptr [bp - 8]");
    b0_fpu_op(cpu, "fmul qword ptr [bp - 0x10]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x10]");
    b0_fpu_op(cpu, "fld qword ptr [bp - 0x10]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_far_call(cpu, 0xF9E6U, 0x00A0U); /* far_f9e6_00a0 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_fpu_op(cpu, "fstp qword ptr [bp - 8]");
    b0_fpu_op(cpu, "fild word ptr cs:[0x330]");
    b0_fpu_op(cpu, "fmul qword ptr [bp - 8]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 8]");
    b0_fpu_op(cpu, "fld qword ptr [bp - 8]");
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8778_006d @ 8778:006D (phys 0x877ED, 60B, 27 insns)
 * @address 8778:006D (phys 0x877ED, 60 bytes, 27 insns)
 * @ghidra void FUN_8000_77ed(void);
 * @calls common_fpu_push_double(F9CA:0011), common_fpu_trunc_to_int(F9CA:0083)
 */
uint16_t post_hw_8778_006d(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_fpu_op(cpu, "fild word ptr cs:[0x334]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0xa]");
    b0_fpu_op(cpu, "fild word ptr cs:[0x332]");
    b0_fpu_op(cpu, "fmul qword ptr [bp + 0xa]");
    b0_fpu_op(cpu, "fdiv qword ptr [bp - 0xa]");
    b0_fpu_op(cpu, "fchs ");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_far_call(cpu, 0xF9CAU, 0x0083U); /* common_fpu_trunc_to_int */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x00FFU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8778_00a9 @ 8778:00A9 (phys 0x87829, 200B, 73 insns)
 * @address 8778:00A9 (phys 0x87829, 200 bytes, 73 insns)
 * @ghidra void FUN_8000_7829(undefined2 param_1,int param_2);
 * @calls common_io_out16(E07D:0000)
 */
uint16_t post_hw_8778_00a9(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x662U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x664U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
L_87848:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_87854;
    goto L_878EB;
L_87854:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si + 0x2U)));
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_87869;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0xFFFFU));
L_87869:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
L_87872:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)))));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_878E4;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
L_87884:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    if (B0_ZF(cpu)) goto L_878BC;
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, (uint16_t)0x0100U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3800U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
L_878A4:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_878B4;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)))));
    goto L_878A4;
L_878B4:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), cpu->ax)));
    goto L_87884;
L_878BC:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x00FFU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3800U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
L_878D4:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_87872;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)))));
    goto L_878D4;
L_878E4:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x000AU)));
    goto L_87848;
L_878EB:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8778_0171 @ 8778:0171 (phys 0x878F1, 189B, 69 insns)
 * @address 8778:0171 (phys 0x878F1, 189 bytes, 69 insns)
 * @ghidra void FUN_8000_78f1(undefined2 param_1,undefined2 param_2,uint param_3,uint param_4);
 * @calls common_fpu_push_double(F9CA:0011), common_io_out16(E07D:0000), post_hw_8778_0000(8778:0000), post_hw_8778_006d(8778:006D)
 */
uint16_t post_hw_8778_0171(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0014U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x8778U, 0x0000U); /* post_hw_8778_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_fpu_op(cpu, "fstp qword ptr [bp - 8]");
    b0_fpu_op(cpu, "fld qword ptr [bp - 8]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_far_call(cpu, 0x8778U, 0x006DU); /* post_hw_8778_006d */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x00FFU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3800U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, (uint16_t)0x0100U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3800U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xFU), (uint16_t)((uint16_t)0x057FU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xDU), (uint16_t)((uint16_t)0x0000U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0xBU), (uint8_t)((uint8_t)0x00U));
L_8794D:
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0xBU)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    if (!B0_CF(cpu)) goto L_87995;
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint8_t)((uint8_t)0x00U));
L_8795B:
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    if (!B0_CF(cpu)) goto L_87990;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x13U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x11U), (uint16_t)((uint16_t)0x0000U));
L_8796F:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x13U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x11U)));
    (void)b0_sub16(cpu, cpu->dx, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xDU)));
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_87981;
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_8798B;
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xFU)));
    if (!B0_CF(cpu)) goto L_8798B;
L_87981:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x13U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x13U)), (uint16_t)0x0001U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x11U), (uint16_t)(b0_adc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x11U)), (uint16_t)0x0000U)));
    goto L_8796F;
L_8798B:
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint8_t)(b0_inc8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x14U)))));
    goto L_8795B;
L_87990:
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0xBU), (uint8_t)(b0_inc8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0xBU)))));
    goto L_8794D;
L_87995:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x00FFU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3800U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8778_022e @ 8778:022E (phys 0x879AE, 241B, 91 insns)
 * @address 8778:022E (phys 0x879AE, 241 bytes, 91 insns)
 * @ghidra void FUN_8000_79ae(undefined2 param_1,int param_2);
 * @calls post_hw_8778_00a9(8778:00A9), post_hw_8778_0171(8778:0171)
 */
uint16_t post_hw_8778_022e(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000EU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x336U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x063EU));
    cpu->dx = (uint16_t)(cpu->cs);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->dx));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x3U), (uint8_t)(B0_AL(cpu)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x1U)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint8_t)(B0_AL(cpu)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_879E8:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0xC8U);
    if (!B0_ZF(cpu)) goto L_879F3;
    goto L_87A99;
L_879F3:
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0xC9U);
    if (!B0_ZF(cpu)) goto L_87A0E;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0001U));
    goto L_87A33;
L_87A0E:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_87A33;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    (void)b0_sub16(cpu, cpu->dx, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    if (!B0_ZF(cpu)) goto L_87A33;
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    if (!B0_ZF(cpu)) goto L_87A33;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xEU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->dx));
L_87A33:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0xFEU);
    if (!B0_ZF(cpu)) goto L_87A4B;
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x1U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8778U, 0x00A9U); /* post_hw_8778_00a9 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_87A92;
L_87A4B:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x1U)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x5U), (uint8_t)(B0_AL(cpu)));
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x1U)), (uint8_t)0x10U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_87A72;
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x00FFU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8778U, 0x0171U); /* post_hw_8778_0171 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    goto L_87A76;
L_87A72:
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x5U), (uint8_t)(b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x5U)), (uint8_t)0x10U)));
L_87A76:
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x3U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_push(cpu, cpu->ax);
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x5U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8778U, 0x0171U); /* post_hw_8778_0171 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
L_87A92:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)), (uint16_t)0x0002U)));
    goto L_879E8;
L_87A99:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief POST[15] (LED 0x0D): RS-232 SCN2681 DUART test
 * @address 87DF:00B9 (phys 0x87EA9, 240 bytes, 88 insns)
 * @ghidra void FUN_8000_7ea9(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_out8(E07F:0000), diag_delay_abortable(831E:0000), far_e206_0000(E206:0000), far_e206_009e(E206:009E), far_e206_00ef(E206:00EF), far_e206_035b(E206:035B), fp_diag_led_init(87DF:0000), fp_diag_led_probe(87DF:0047)
 */
uint16_t post_rs232_duart(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x00FFU));
    b0_far_call(cpu, 0x87DFU, 0x0000U); /* fp_diag_led_init */
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x203CU));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x009EU); /* far_e206_009e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_87EDD;
    goto L_87F7E;
L_87EDD:
    cpu->ax = (uint16_t)((uint16_t)0x002CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x00EFU); /* far_e206_00ef */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x203CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_far_call(cpu, 0x831EU, 0x0000U); /* diag_delay_abortable */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x002CU));
    { uint16_t _ea = (uint16_t)(0x1AAU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    { uint16_t _ea = (uint16_t)(0x1AAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x002CU);
    if (B0_ZF(cpu)) goto L_87F4F;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
L_87F4F:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x002CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x035BU); /* far_e206_035b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_87F8E;
L_87F7E:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0x0004U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x32U));
L_87F8E:
    b0_far_call(cpu, 0x87DFU, 0x0047U); /* fp_diag_led_probe */
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_87fa_0000 @ 87FA:0000 (phys 0x87FA0, 157B, 61 insns)
 * @address 87FA:0000 (phys 0x87FA0, 157 bytes, 61 insns)
 * @ghidra void FUN_8000_7fa0(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in8_u16ptr(E080:0000), diag_delay_spin(831E:003F)
 */
uint16_t post_hw_87fa_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x0FFFU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3700U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3706U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    b0_far_call(cpu, 0x831EU, 0x003FU); /* diag_delay_spin */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3700U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3706U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x3700U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    if (!B0_ZF(cpu)) goto L_88037;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    if (!B0_ZF(cpu)) goto L_88037;
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
L_88037:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief POST[16] (LED 0x0C): GPIB TMS9914A controller test
 * @address 87FA:009D (phys 0x8803D, 302 bytes, 113 insns)
 * @ghidra void FUN_8000_803d(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in8_ptr(E07E:0000), common_io_out8(E07F:0000), diag_delay_abortable(831E:0000), far_e206_0000(E206:0000), far_e206_009e(E206:009E), far_e206_00ef(E206:00EF), far_e206_035b(E206:035B)
 */
uint16_t post_gpib_9914(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0FFFU));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3720U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x3U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3720U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07EU, 0x0000U); /* common_io_in8_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x3720U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x009EU); /* far_e206_009e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_8808E;
    goto L_88155;
L_8808E:
    cpu->ax = (uint16_t)((uint16_t)0x003EU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x00EFU); /* far_e206_00ef */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3722U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3720U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_far_call(cpu, 0x831EU, 0x0000U); /* diag_delay_abortable */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x000CU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3722U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x003EU));
    { uint16_t _ea = (uint16_t)(0x35CU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    { uint16_t _ea = (uint16_t)(0x35CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x003EU);
    if (B0_ZF(cpu)) goto L_88120;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
L_88120:
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x003EU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x035BU); /* far_e206_035b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_88165;
L_88155:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0x0006U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x32U));
L_88165:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8800_016b @ 8800:016B (phys 0x8816B, 400B, 147 insns)
 * @address 8800:016B (phys 0x8816B, 400 bytes, 147 insns)
 * @ghidra void FUN_8000_816b(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in8_ptr(E07E:0000), common_io_out8(E07F:0000), common_vrtx_qsignal(EFEB:0704), diag_prepare_screen(82B5:00D6), dtex_91b6_02a0(91B6:02A0), dtex_91b6_036e(91B6:036E), dtex_935f_0000(935F:0000), dtex_9369_0000(9369:0000), far_e206_0000(E206:0000), far_e206_00ef(E206:00EF), ... (+3 more)
 */
uint16_t post_hw_8800_016b(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_far_call(cpu, 0x82B5U, 0x00D6U); /* diag_prepare_screen */
    { uint16_t _ea = (uint16_t)(0x36CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x368U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x364U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x360U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x82B5U, 0x02ADU); /* post_hw_82b5_02ad */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)((uint16_t)0x003EU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x00EFU); /* far_e206_00ef */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3722U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_far_call(cpu, 0x91B6U, 0x02A0U); /* dtex_91b6_02a0 */
L_881E0:
    { uint16_t _ea = (uint16_t)(0x370U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_881FE;
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEFEBU, 0x0704U); /* common_vrtx_qsignal */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x370U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0xFFFFU));
L_881FE:
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3720U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x374U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xF2EBU, 0x0000U); /* far_f2eb_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xDU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4202U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07EU, 0x0000U); /* common_io_in8_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0xDU), (uint8_t)(b0_and8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0xDU)), (uint8_t)0x01U)));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_8824D;
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0xDU)), (uint8_t)0x01U);
    if (!B0_ZF(cpu)) goto L_881FE;
L_8824D:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_8826D;
    { uint16_t _ea = (uint16_t)(0x370U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0x935FU, 0x0000U); /* dtex_935f_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_8828C;
L_8826D:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xEU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4206U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07EU, 0x0000U); /* common_io_in8_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9369U, 0x0000U); /* dtex_9369_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_8828C:
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0xFU), (uint8_t)(B0_AL(cpu)));
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0xFU)), (uint8_t)0x58U);
    if (B0_ZF(cpu)) goto L_88298;
    goto L_881E0;
L_88298:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3720U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x000CU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3722U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x003EU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x035BU); /* far_e206_035b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_far_call(cpu, 0x91B6U, 0x036EU); /* dtex_91b6_036e */
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x20U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8800_0320 @ 8800:0320 (phys 0x88320, 161B, 60 insns)
 * @address 8800:0320 (phys 0x88320, 161 bytes, 60 insns)
 * @ghidra void FUN_8000_8320(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in8_u16ptr(E080:0000), common_io_out8(E07F:0000)
 */
uint16_t post_hw_8800_0320(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3900U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3900U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0002U));
L_88352:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x00FFU);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_88392;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)((uint16_t)0x3900U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3900U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    if (B0_ZF(cpu)) goto L_88387;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
L_88387:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    goto L_88352;
L_88392:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x3900U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_883B5;
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    goto L_883BB;
L_883B5:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
L_883BB:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8800_03d0 @ 8800:03D0 (phys 0x883D0, 83B, 33 insns)
 * @address 8800:03D0 (phys 0x883D0, 83 bytes, 33 insns)
 * @ghidra void FUN_8000_83d0(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_out16(E07D:0000)
 */
uint16_t post_hw_8800_03d0(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0100U));
L_883DD:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x01FFU);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_88408;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)((uint16_t)0x3800U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
L_883F8:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0001U);
    if (!B0_CF(cpu)) goto L_88403;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    goto L_883F8;
L_88403:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_883DD;
L_88408:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3800U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x20U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief POST[17] (LED 0x0B): Centronics parallel port test
 * @address 8843:0000 (phys 0x88430, 246 bytes, 87 insns)
 * @ghidra void FUN_8000_8430(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in8_u16ptr(E080:0000), common_io_out8(E07F:0000), far_e206_009e(E206:009E)
 */
uint16_t post_centronics(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x0402U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0x0000U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    cpu->ax = (uint16_t)((uint16_t)0x0080U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4100U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4102U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4100U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_884C6;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x4100U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
L_884C6:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4102U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_884FE;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_884FE;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x32U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x4102U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
L_884FE:
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x009EU); /* far_e206_009e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_88520;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_88520;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x33U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0x0002U));
L_88520:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8843_00f6 @ 8843:00F6 (phys 0x88526, 202B, 73 insns)
 * @address 8843:00F6 (phys 0x88526, 202 bytes, 73 insns)
 * @ghidra void FUN_8000_8526(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in8_u16ptr(E080:0000), common_io_out8(E07F:0000)
 */
uint16_t post_hw_8843_00f6(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x4106U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0x0000U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    cpu->ax = (uint16_t)((uint16_t)0x0080U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4100U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4102U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4104U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x00FEU)));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_885C1;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x4104U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
L_885C1:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_885EA;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_885EA;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x32U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
L_885EA:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8843_01c0 @ 8843:01C0 (phys 0x885F0, 351B, 131 insns)
 * @address 8843:01C0 (phys 0x885F0, 351 bytes, 131 insns)
 * @ghidra void FUN_8000_85f0(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_out8(E07F:0000), diag_delay_abortable(831E:0000), far_e206_0000(E206:0000), far_e206_009e(E206:009E), far_e206_00ef(E206:00EF), far_e206_035b(E206:035B)
 */
uint16_t post_hw_8843_01c0(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x00FFU));
    cpu->ax = (uint16_t)((uint16_t)0x0080U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4100U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4102U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x4106U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x009EU); /* far_e206_009e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_88659;
    goto L_8872F;
L_88659:
    cpu->ax = (uint16_t)((uint16_t)0x003AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x00EFU); /* far_e206_00ef */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4100U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x008AU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_far_call(cpu, 0x831EU, 0x0000U); /* diag_delay_abortable */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4100U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x003AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x035BU); /* far_e206_035b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x003AU));
    { uint16_t _ea = (uint16_t)(0x432U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    { uint16_t _ea = (uint16_t)(0x432U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x003AU);
    if (B0_ZF(cpu)) goto L_88749;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    goto L_88749;
L_8872F:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x32U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x0402U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0x0002U));
L_88749:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8843_031f @ 8843:031F (phys 0x8874F, 275B, 97 insns)
 * @address 8843:031F (phys 0x8874F, 275 bytes, 97 insns)
 * @ghidra void FUN_8000_874f(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in8_u16ptr(E080:0000), common_io_out8(E07F:0000)
 */
uint16_t post_hw_8843_031f(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x410EU));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x436U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si + 0xEU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si + 0xEU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    cpu->ax = (uint16_t)((uint16_t)0x0080U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4100U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4102U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x008AU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
L_887D1:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0008U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_8884C;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x436U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x438U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x410EU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x410CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x436U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x438U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if (B0_ZF(cpu)) goto L_88847;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_88847;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->si = (uint16_t)(b0_shl16(cpu, cpu->si, (uint8_t)((uint8_t)0x01U)));
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, b0_rd16(cpu->cs, (uint16_t)(0x436U))));
    cpu->es = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x438U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
L_88847:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    goto L_887D1;
L_8884C:
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8887_0000 @ 8887:0000 (phys 0x88870, 221B, 76 insns)
 * @address 8887:0000 (phys 0x88870, 221 bytes, 76 insns)
 * @ghidra void FUN_8000_8870(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in8_u16ptr(E080:0000), common_io_out8(E07F:0000), diag_delay_spin(831E:003F)
 */
uint16_t post_hw_8887_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0010U));
    cpu->ax = (uint16_t)((uint16_t)0x00A6U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x6206U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x6206U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x6202U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x412U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x412U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
L_888C7:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0005U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_88937;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x40AU)));
    cpu->ax = (uint16_t)((uint16_t)0x6200U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_far_call(cpu, 0x831EU, 0x003FU); /* diag_delay_spin */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x6202U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x40AU)));
    if (B0_ZF(cpu)) goto L_88932;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_88932;
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->si = (uint16_t)(b0_shl16(cpu, cpu->si, (uint8_t)((uint8_t)0x01U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->si + 0x40AU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0001U));
L_88932:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    goto L_888C7;
L_88937:
    cpu->ax = (uint16_t)((uint16_t)0x0009U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x6206U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief POST[18] (LED 0x0A): TBC / Acquisition interrupt test
 * @address 8887:00DD (phys 0x8894D, 307 bytes, 111 insns)
 * @ghidra void FUN_8000_894d(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in8_u16ptr(E080:0000), common_io_out8(E07F:0000), diag_delay_abortable(831E:0000), diag_delay_spin(831E:003F), far_e206_0000(E206:0000), far_e206_009e(E206:009E), far_e206_00ef(E206:00EF), far_e206_035b(E206:035B)
 */
uint16_t post_tbc_acq_int(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0010U));
    cpu->ax = (uint16_t)((uint16_t)0x00A6U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x6206U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x6206U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x6206U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x009EU); /* far_e206_009e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_8899D;
    goto L_88A5A;
L_8899D:
    cpu->ax = (uint16_t)((uint16_t)0x0026U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x00EFU); /* far_e206_00ef */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x000DU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x6206U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x40AU)));
    cpu->ax = (uint16_t)((uint16_t)0x6200U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_far_call(cpu, 0x831EU, 0x003FU); /* diag_delay_spin */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x6202U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_far_call(cpu, 0x831EU, 0x0000U); /* diag_delay_abortable */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x000CU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x6206U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0026U));
    { uint16_t _ea = (uint16_t)(0x406U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    { uint16_t _ea = (uint16_t)(0x406U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0026U);
    if (B0_ZF(cpu)) goto L_88A39;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
L_88A39:
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0026U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x035BU); /* far_e206_035b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_88A6A;
L_88A5A:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0x0006U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x32U));
L_88A6A:
    cpu->ax = (uint16_t)((uint16_t)0x0009U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x6206U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8887_0290 @ 8887:0290 (phys 0x88B00, 373B, 135 insns)
 * @address 8887:0290 (phys 0x88B00, 373 bytes, 135 insns)
 * @ghidra void FUN_8000_8b00(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_out8(E07F:0000), post_test_centronics_loopback(8887:0210)
 */
uint16_t post_hw_8887_0290(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)((uint16_t)0x00A6U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x6206U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0009U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x6206U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x000DU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x6206U);
L_88B32:
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_far_call(cpu, 0x8887U, 0x0210U); /* post_test_centronics_loopback */
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_88B5E;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0004U);
    if (!B0_CF(cpu)) goto L_88B5E;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->cs, (uint16_t)(cpu->di + 0x414U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x6200U);
    goto L_88B32;
L_88B5E:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0020U));
L_88B63:
    b0_far_call(cpu, 0x8887U, 0x0210U); /* post_test_centronics_loopback */
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_88BB9;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x007FU);
    if (!B0_CF(cpu)) goto L_88BB9;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x6200U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    (void)b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x001FU);
    if (!B0_ZF(cpu)) goto L_88B63;
    b0_far_call(cpu, 0x8887U, 0x0210U); /* post_test_centronics_loopback */
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_88B63;
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x6200U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x000DU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x6200U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_88B63;
L_88BB9:
    b0_far_call(cpu, 0x8887U, 0x0210U); /* post_test_centronics_loopback */
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_88BE3;
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x6200U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x000DU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x6200U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_88BE3:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x00A0U));
L_88BE8:
    b0_far_call(cpu, 0x8887U, 0x0210U); /* post_test_centronics_loopback */
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_88C3F;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x00FFU);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_88C3F;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x6200U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    (void)b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x001FU);
    if (!B0_ZF(cpu)) goto L_88BE8;
    b0_far_call(cpu, 0x8887U, 0x0210U); /* post_test_centronics_loopback */
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_88BE8;
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x6200U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x000DU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x6200U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_88BE8;
L_88C3F:
    b0_far_call(cpu, 0x8887U, 0x0210U); /* post_test_centronics_loopback */
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_88C69;
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x6200U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x000DU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x6200U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_88C69:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x20U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_88c9_02f1 @ 88C9:02F1 (phys 0x88F81, 214B, 70 insns)
 * @address 88C9:02F1 (phys 0x88F81, 214 bytes, 70 insns)
 * @ghidra void FUN_8000_8f81(undefined2 param_1,int param_2,undefined1 *param_3);
 * @calls common_io_in8_u16ptr(E080:0000), common_io_out8(E07F:0000), diag_delay_spin(831E:003F), duart_diag_init_loopback(88C9:01BE), duart_diag_init_normal(88C9:00B4), duart_diag_wait_rx_ready(88C9:0000), duart_diag_wait_tx_empty(88C9:005A)
 */
uint16_t post_hw_88c9_02f1(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0100U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x4206U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->cs, (uint16_t)(0x822U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->cs, (uint16_t)(0x822U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_88FC4;
    b0_far_call(cpu, 0x88C9U, 0x00B4U); /* duart_diag_init_normal */
    goto L_88FCF;
L_88FC4:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_88FCF;
    b0_far_call(cpu, 0x88C9U, 0x01BEU); /* duart_diag_init_loopback */
L_88FCF:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
L_88FD4:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0005U);
    if (!B0_CF(cpu)) goto L_8904C;
    b0_far_call(cpu, 0x88C9U, 0x005AU); /* duart_diag_wait_tx_empty */
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->cs, (uint16_t)(cpu->di + 0x81EU)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4206U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_far_call(cpu, 0x88C9U, 0x0000U); /* duart_diag_wait_rx_ready */
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_far_call(cpu, 0x831EU, 0x003FU); /* diag_delay_spin */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4206U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->cs, (uint16_t)(cpu->di + 0x81EU)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    if (B0_ZF(cpu)) goto L_89047;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_89047;
    B0_SET_LO(cpu->ax, b0_rd8(cpu->cs, (uint16_t)(cpu->di + 0x81EU)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0001U));
L_89047:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    goto L_88FD4;
L_8904C:
    b0_far_call(cpu, 0x88C9U, 0x00B4U); /* duart_diag_init_normal */
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_88c9_03c7 @ 88C9:03C7 (phys 0x89057, 27B, 14 insns)
 * @address 88C9:03C7 (phys 0x89057, 27 bytes, 14 insns)
 * @ghidra void FUN_8000_9057(void);
 * @calls post_hw_88c9_02f1(88C9:02F1)
 */
uint16_t post_hw_88c9_03c7(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x88C9U, 0x02F1U); /* post_hw_88c9_02f1 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief POST[19] (LED 0x09): WCA control register test
 * @address 88C9:03E2 (phys 0x89072, 304 bytes, 109 insns)
 * @ghidra void FUN_8000_9072(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_out8(E07F:0000), diag_delay_abortable(831E:0000), duart_diag_init_loopback(88C9:01BE), duart_diag_init_normal(88C9:00B4), duart_diag_wait_tx_empty(88C9:005A), far_e206_0000(E206:0000), far_e206_009e(E206:009E), far_e206_00ef(E206:00EF), far_e206_035b(E206:035B)
 */
uint16_t post_wca_control(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0100U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0055U));
    b0_far_call(cpu, 0x88C9U, 0x01BEU); /* duart_diag_init_loopback */
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x420AU));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x009EU); /* far_e206_009e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_890AD;
    goto L_89187;
L_890AD:
    cpu->ax = (uint16_t)((uint16_t)0x003CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x00EFU); /* far_e206_00ef */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x420AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_far_call(cpu, 0x88C9U, 0x005AU); /* duart_diag_wait_tx_empty */
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)((uint16_t)0x4206U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_far_call(cpu, 0x831EU, 0x0000U); /* diag_delay_abortable */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x003CU));
    { uint16_t _ea = (uint16_t)(0x81AU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    { uint16_t _ea = (uint16_t)(0x81AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x003CU);
    if (B0_ZF(cpu)) goto L_89133;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
L_89133:
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4204U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x420AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x003CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x035BU); /* far_e206_035b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_89197;
L_89187:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0x0004U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x32U));
L_89197:
    b0_far_call(cpu, 0x88C9U, 0x00B4U); /* duart_diag_init_normal */
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_88c9_0512 @ 88C9:0512 (phys 0x891A2, 486B, 178 insns)
 * @address 88C9:0512 (phys 0x891A2, 486 bytes, 178 insns)
 * @ghidra void FUN_8000_91a2(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in8_u16ptr(E080:0000), common_io_out8(E07F:0000), diag_delay_abortable(831E:0000), duart_diag_init_loopback(88C9:01BE), duart_diag_init_normal(88C9:00B4), far_e206_0000(E206:0000), far_e206_00ef(E206:00EF), far_e206_035b(E206:035B)
 */
uint16_t post_hw_88c9_0512(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000EU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0FFFU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0055U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0xFFFFU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x4202U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    b0_far_call(cpu, 0x88C9U, 0x01BEU); /* duart_diag_init_loopback */
    cpu->ax = (uint16_t)((uint16_t)0x003CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x00EFU); /* far_e206_00ef */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x420AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x81AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x00FFU));
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4204U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00BBU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4202U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00E0U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4208U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4204U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00B0U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00FFU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3104U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00FFU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3104U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3200U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->ax = (uint16_t)((uint16_t)0x4206U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0x831EU, 0x0000U); /* diag_delay_abortable */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x00D8U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3104U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3104U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    B0_SET_LO(cpu->cx, (uint8_t)0x08U);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x16FBU);
    if (!B0_CF(cpu)) goto L_8930E;
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x16FBU));
    goto L_8932B;
L_8930E:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x19D9U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_89322;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x19D9U));
    goto L_8932B;
L_89322:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
L_8932B:
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x420AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x003CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x035BU); /* far_e206_035b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4204U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_far_call(cpu, 0x88C9U, 0x00B4U); /* duart_diag_init_normal */
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_88c9_06f8 @ 88C9:06F8 (phys 0x89388, 264B, 92 insns)
 * @address 88C9:06F8 (phys 0x89388, 264 bytes, 92 insns)
 * @ghidra void FUN_8000_9388(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in8_u16ptr(E080:0000), common_io_out8(E07F:0000), diag_delay_spin(831E:003F), duart_diag_init_loopback(88C9:01BE), duart_diag_init_normal(88C9:00B4), duart_diag_wait_tx_empty(88C9:005A)
 */
uint16_t post_hw_88c9_06f8(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0014U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)((uint16_t)0x00AAU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x00CCU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x00F0U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x000FU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0055U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0056U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)((uint16_t)0x0100U));
    b0_far_call(cpu, 0x88C9U, 0x01BEU); /* duart_diag_init_loopback */
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4202U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_far_call(cpu, 0x88C9U, 0x005AU); /* duart_diag_wait_tx_empty */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
L_893D3:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0006U);
    if (!B0_CF(cpu)) goto L_89406;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->bp));
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di - 0x10U)));
    cpu->ax = (uint16_t)((uint16_t)0x4206U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_far_call(cpu, 0x88C9U, 0x005AU); /* duart_diag_wait_tx_empty */
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    b0_far_call(cpu, 0x831EU, 0x003FU); /* diag_delay_spin */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    goto L_893D3;
L_89406:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4202U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x4202U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0010U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0010U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0010U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0010U);
    if (B0_ZF(cpu)) goto L_89443;
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
L_89443:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x13U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4206U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x13U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4206U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4204U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0045U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4204U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_far_call(cpu, 0x88C9U, 0x00B4U); /* duart_diag_init_normal */
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_88c9_0800 @ 88C9:0800 (phys 0x89490, 26B, 14 insns)
 * @address 88C9:0800 (phys 0x89490, 26 bytes, 14 insns)
 * @ghidra void FUN_8000_9490(void);
 * @calls post_hw_88c9_02f1(88C9:02F1)
 */
uint16_t post_hw_88c9_0800(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x88C9U, 0x02F1U); /* post_hw_88c9_02f1 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_894c_0038 @ 894C:0038 (phys 0x894F8, 57B, 26 insns)
 * @address 894C:0038 (phys 0x894F8, 57 bytes, 26 insns)
 * @ghidra void FUN_8000_94f8(void);
 * @calls common_io_out16(E07D:0000)
 */
uint16_t post_hw_894c_0038(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1980U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x007FU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1860U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1900U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_894c_0071 @ 894C:0071 (phys 0x89531, 41B, 20 insns)
 * @address 894C:0071 (phys 0x89531, 41 bytes, 20 insns)
 * @ghidra void FUN_8000_9531(void);
 * @calls common_io_out16(E07D:0000)
 */
uint16_t post_hw_894c_0071(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1900U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x007FU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1860U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_894c_009a @ 894C:009A (phys 0x8955A, 40B, 19 insns)
 * @address 894C:009A (phys 0x8955A, 40 bytes, 19 insns)
 * @ghidra void FUN_8000_955a(void);
 * @calls common_io_out16(E07D:0000)
 */
uint16_t post_hw_894c_009a(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x1980U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1980U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8963_0000 @ 8963:0000 (phys 0x89630, 206B, 73 insns)
 * @address 8963:0000 (phys 0x89630, 206 bytes, 73 insns)
 * @ghidra void FUN_8000_9630(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in16_ptr(E07C:0000), common_io_out16(E07D:0000), post_hw_894c_0071(894C:0071), wca_diag_reset(894C:0000)
 */
uint16_t post_hw_8963_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0012U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)((uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x0020U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x0040U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x0080U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x1860U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    b0_far_call(cpu, 0x894CU, 0x0000U); /* wca_diag_reset */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_89681:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0006U);
    if (!B0_CF(cpu)) goto L_896F3;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->bp));
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di - 0x12U)));
    cpu->ax = (uint16_t)((uint16_t)0x1860U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1860U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07CU, 0x0000U); /* common_io_in16_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->bp));
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x00E3U));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di - 0x12U)));
    if (B0_ZF(cpu)) goto L_896EE;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_896EE;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->si = (uint16_t)(b0_shl16(cpu, cpu->si, (uint8_t)((uint8_t)0x01U)));
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, cpu->bp));
    b0_push(cpu, cpu->ss);
    cpu->es = (uint16_t)(b0_pop(cpu));
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si - 0x12U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x00E3U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
L_896EE:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_89681;
L_896F3:
    b0_far_call(cpu, 0x894CU, 0x0071U); /* post_hw_894c_0071 */
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief POST[20] (LED 0x08): WCA compressor test
 * @address 8963:00CE (phys 0x896FE, 252 bytes, 92 insns)
 * @ghidra void FUN_8000_96fe(undefined2 param_1,undefined1 *param_2);
 * @calls diag_delay_abortable(831E:0000), far_e206_0000(E206:0000), far_e206_009e(E206:009E), far_e206_00ef(E206:00EF), far_e206_035b(E206:035B), post_hw_894c_0038(894C:0038), post_hw_894c_0071(894C:0071), post_hw_894c_009a(894C:009A), wca_diag_set_ctrl_bit(894C:00FF)
 */
uint16_t post_wca_compressor(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x00FFU));
    b0_far_call(cpu, 0x894CU, 0x0038U); /* post_hw_894c_0038 */
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x1860U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x009EU); /* far_e206_009e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_89732;
    goto L_897DF;
L_89732:
    cpu->ax = (uint16_t)((uint16_t)0x002AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x00EFU); /* far_e206_00ef */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x001EU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x009AU); /* post_hw_894c_009a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_far_call(cpu, 0x831EU, 0x0000U); /* diag_delay_abortable */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x002AU));
    { uint16_t _ea = (uint16_t)(0x41AU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    { uint16_t _ea = (uint16_t)(0x41AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x002AU);
    if (B0_ZF(cpu)) goto L_897A0;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
L_897A0:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x00FFU); /* wca_diag_set_ctrl_bit */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x002AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x035BU); /* far_e206_035b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    goto L_897EF;
L_897DF:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0x0002U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x32U));
L_897EF:
    b0_far_call(cpu, 0x894CU, 0x0071U); /* post_hw_894c_0071 */
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief POST[21] (LED 0x07): WCA adder test
 * @address 8963:01CA (phys 0x897FA, 309 bytes, 115 insns)
 * @ghidra void FUN_8000_97fa(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_out16(E07D:0000), diag_delay_abortable(831E:0000), far_e206_0000(E206:0000), far_e206_009e(E206:009E), far_e206_00ef(E206:00EF), far_e206_035b(E206:035B), post_hw_894c_0038(894C:0038), post_hw_894c_0071(894C:0071), post_hw_894c_009a(894C:009A), wca_diag_set_ctrl_bit(894C:00FF)
 */
uint16_t post_wca_adder(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0FFFU));
    b0_far_call(cpu, 0x894CU, 0x0038U); /* post_hw_894c_0038 */
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x1860U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x009EU); /* far_e206_009e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_8982D;
    goto L_89914;
L_8982D:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1840U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1846U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1842U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x00EFU); /* far_e206_00ef */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0009U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x00FFU); /* wca_diag_set_ctrl_bit */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0018U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x009AU); /* post_hw_894c_009a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_far_call(cpu, 0x831EU, 0x0000U); /* diag_delay_abortable */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0028U));
    { uint16_t _ea = (uint16_t)(0x41AU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    { uint16_t _ea = (uint16_t)(0x41AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0028U);
    if (B0_ZF(cpu)) goto L_898D6;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
L_898D6:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x00FFU); /* wca_diag_set_ctrl_bit */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x035BU); /* far_e206_035b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    goto L_89924;
L_89914:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0x0000U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x32U));
L_89924:
    b0_far_call(cpu, 0x894CU, 0x0071U); /* post_hw_894c_0071 */
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief POST[22] (LED 0x06): WCA memory/pipeline test
 * @address 8963:02FF (phys 0x8992F, 282 bytes, 104 insns)
 * @ghidra void FUN_8000_992f(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_out16(E07D:0000), diag_delay_abortable(831E:0000), far_e206_0000(E206:0000), far_e206_009e(E206:009E), far_e206_00ef(E206:00EF), far_e206_035b(E206:035B), post_hw_894c_0038(894C:0038), post_hw_894c_0071(894C:0071), wca_diag_set_ctrl_bit(894C:00FF)
 */
uint16_t post_wca_memory(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x00FFU));
    b0_far_call(cpu, 0x894CU, 0x0038U); /* post_hw_894c_0038 */
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x1860U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x009EU); /* far_e206_009e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_89960;
    goto L_89A2E;
L_89960:
    cpu->ax = (uint16_t)((uint16_t)0x0029U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x00EFU); /* far_e206_00ef */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x008AU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1980U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x009AU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1980U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1980U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_far_call(cpu, 0x831EU, 0x0000U); /* diag_delay_abortable */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0029U));
    { uint16_t _ea = (uint16_t)(0x41AU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    { uint16_t _ea = (uint16_t)(0x41AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0029U);
    if (B0_ZF(cpu)) goto L_899F2;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
L_899F2:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x00FFU); /* wca_diag_set_ctrl_bit */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0029U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x035BU); /* far_e206_035b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    goto L_89A3E;
L_89A2E:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0x0001U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x32U));
L_89A3E:
    b0_far_call(cpu, 0x894CU, 0x0071U); /* post_hw_894c_0071 */
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8963_0420 @ 8963:0420 (phys 0x89A50, 379B, 123 insns)
 * @address 8963:0420 (phys 0x89A50, 379 bytes, 123 insns)
 * @ghidra void FUN_8000_9a50(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in16_ptr(E07C:0000), common_io_out16(E07D:0000), post_hw_894c_0071(894C:0071), post_hw_894c_009a(894C:009A), post_hw_8d1e_000e(8D1E:000E), wca_diag_clock_pulses(894C:00C2), wca_diag_reset(894C:0000), wca_diag_set_ctrl_bit(894C:00FF)
 */
uint16_t post_hw_8963_0420(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0028U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x00FFU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x28U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x26U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x24U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x22U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x1840U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x436U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si + 0x1EU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si + 0x1EU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    b0_far_call(cpu, 0x894CU, 0x0000U); /* wca_diag_reset */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_89ADF:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0010U);
    if (B0_CF(cpu)) goto L_89AE8;
    goto L_89BC0;
L_89AE8:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1846U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x7FFFU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1840U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x436U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x438U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x1842U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0009U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x00FFU); /* wca_diag_set_ctrl_bit */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0018U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x009AU); /* post_hw_894c_009a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8D1EU, 0x000EU); /* post_hw_8d1e_000e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x00C2U); /* wca_diag_clock_pulses */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1860U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07CU, 0x0000U); /* common_io_in16_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->bp));
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0008U));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di - 0x28U)));
    if (B0_ZF(cpu)) goto L_89BAA;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_89BAA;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0001U));
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->si = (uint16_t)(b0_shl16(cpu, cpu->si, (uint8_t)((uint8_t)0x01U)));
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, cpu->bp));
    b0_push(cpu, cpu->ss);
    cpu->es = (uint16_t)(b0_pop(cpu));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si - 0x28U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0008U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
L_89BAA:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x00FFU); /* wca_diag_set_ctrl_bit */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_89ADF;
L_89BC0:
    b0_far_call(cpu, 0x894CU, 0x0071U); /* post_hw_894c_0071 */
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8963_059b @ 8963:059B (phys 0x89BCB, 698B, 238 insns)
 * @address 8963:059B (phys 0x89BCB, 698 bytes, 238 insns)
 * @ghidra void FUN_8000_9bcb(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in16_ptr(E07C:0000), common_io_out16(E07D:0000), post_hw_894c_0071(894C:0071), post_hw_894c_009a(894C:009A), post_hw_8d1e_000e(8D1E:000E), wca_diag_clock_pulses(894C:00C2), wca_diag_reset(894C:0000), wca_diag_set_ctrl_bit(894C:00FF)
 */
uint16_t post_hw_8963_059b(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x002AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x28U), (uint16_t)((uint16_t)0x0011U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x26U), (uint16_t)((uint16_t)0x0022U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x24U), (uint16_t)((uint16_t)0x0044U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x22U), (uint16_t)((uint16_t)0x0088U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)((uint16_t)0x0110U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0220U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)((uint16_t)0x0440U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0880U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)((uint16_t)0x1100U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)((uint16_t)0x2200U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)((uint16_t)0x4400U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)((uint16_t)0x8800U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)((uint16_t)0x1000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x2000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x4000U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x1840U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    b0_far_call(cpu, 0x894CU, 0x0000U); /* wca_diag_reset */
    cpu->ax = (uint16_t)((uint16_t)0x0101U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8D1EU, 0x000EU); /* post_hw_8d1e_000e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0014U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x00C2U); /* wca_diag_clock_pulses */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0001U));
L_89C67:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0010U);
    if (B0_CF(cpu)) goto L_89C70;
    goto L_89D90;
L_89C70:
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1842U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x436U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x438U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x1840U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x436U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x438U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x1846U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x00FFU); /* wca_diag_set_ctrl_bit */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x001EU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x009AU); /* post_hw_894c_009a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8D1EU, 0x000EU); /* post_hw_8d1e_000e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1980U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07CU, 0x0000U); /* common_io_in16_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x00FFU)));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x00C2U); /* wca_diag_clock_pulses */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1980U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07CU, 0x0000U); /* common_io_in16_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x00FFU)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->di = (uint16_t)(b0_shr16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0001U));
    B0_SET_LO(cpu->cx, (uint8_t)0x07U);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, cpu->di));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    B0_SET_LO(cpu->cx, (uint8_t)0x08U);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->bp));
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di - 0x2AU)));
    if (B0_ZF(cpu)) goto L_89D6E;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_89D6E;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x0001U));
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->si = (uint16_t)(b0_shl16(cpu, cpu->si, (uint8_t)((uint8_t)0x01U)));
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, cpu->bp));
    b0_push(cpu, cpu->ss);
    cpu->es = (uint16_t)(b0_pop(cpu));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si - 0x2AU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
L_89D6E:
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x00C2U); /* wca_diag_clock_pulses */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x00FFU); /* wca_diag_set_ctrl_bit */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_89C67;
L_89D90:
    cpu->ax = (uint16_t)((uint16_t)0x0011U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1842U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1840U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x3FFFU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1846U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x00FFU); /* wca_diag_set_ctrl_bit */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x001EU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x009AU); /* post_hw_894c_009a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8D1EU, 0x000EU); /* post_hw_8d1e_000e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1980U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07CU, 0x0000U); /* common_io_in16_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x00FFU)));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x00C2U); /* wca_diag_clock_pulses */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1980U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07CU, 0x0000U); /* common_io_in16_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x00FFU)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->di = (uint16_t)(b0_shr16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0001U));
    B0_SET_LO(cpu->cx, (uint8_t)0x07U);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, cpu->di));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    B0_SET_LO(cpu->cx, (uint8_t)0x08U);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_89E5E;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_89E5E;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x32U));
L_89E5E:
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x00C2U); /* wca_diag_clock_pulses */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x00FFU); /* wca_diag_set_ctrl_bit */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_far_call(cpu, 0x894CU, 0x0071U); /* post_hw_894c_0071 */
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8963_0860 @ 8963:0860 (phys 0x89E90, 394B, 133 insns)
 * @address 8963:0860 (phys 0x89E90, 394 bytes, 133 insns)
 * @ghidra void FUN_8000_9e90(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in16_ptr(E07C:0000), common_io_out16(E07D:0000), far_f1d1_00dd(F1D1:00DD), post_hw_894c_0071(894C:0071), post_hw_894c_009a(894C:009A), post_hw_8d1e_000e(8D1E:000E), wca_diag_clock_pulses(894C:00C2), wca_diag_reset(894C:0000)
 */
uint16_t post_hw_8963_0860(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x1AAU)));
    cpu->dx = (uint16_t)(b0_sub16(cpu, cpu->dx, cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x1BCU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x1BCU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_89EC5:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x000FU);
    if (B0_CF(cpu)) goto L_89ECE;
    goto L_8A00F;
L_89ECE:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
L_89ED3:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0009U);
    if (B0_CF(cpu)) goto L_89EDC;
    goto L_8A009;
L_89EDC:
    b0_far_call(cpu, 0x894CU, 0x0000U); /* wca_diag_reset */
    cpu->ax = (uint16_t)((uint16_t)0x0101U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8D1EU, 0x000EU); /* post_hw_8d1e_000e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0014U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x00C2U); /* wca_diag_clock_pulses */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x009AU); /* post_hw_894c_009a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0040U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8D1EU, 0x000EU); /* post_hw_8d1e_000e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)((uint16_t)0x1874U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x18AU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x18CU)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x18EU)));
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x009AU); /* post_hw_894c_009a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x00C2U); /* wca_diag_clock_pulses */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1980U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07CU, 0x0000U); /* common_io_in16_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x00FFU)));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x00C2U); /* wca_diag_clock_pulses */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1980U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07CU, 0x0000U); /* common_io_in16_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x00FFU)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cpu->di = (uint16_t)(b0_shr16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0001U));
    B0_SET_LO(cpu->cx, (uint8_t)0x07U);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, cpu->di));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    B0_SET_LO(cpu->cx, (uint8_t)0x08U);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x1ACU)));
    if (B0_ZF(cpu)) goto L_89FFE;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_89FFE;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0001U));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x18EU)));
    cpu->dx = (uint16_t)(b0_sub16(cpu, cpu->dx, cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)(cpu->dx));
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->si = (uint16_t)(b0_shl16(cpu, cpu->si, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->si + 0x1ACU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->cs, (uint16_t)(cpu->si + 0x1BEU)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
L_89FFE:
    b0_far_call(cpu, 0x894CU, 0x0071U); /* post_hw_894c_0071 */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    goto L_89ED3;
L_8A009:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_89EC5;
L_8A00F:
    b0_far_call(cpu, 0xF1D1U, 0x00DDU); /* far_f1d1_00dd */
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8963_0a30 @ 8963:0A30 (phys 0x8A060, 387B, 126 insns)
 * @address 8963:0A30 (phys 0x8A060, 387 bytes, 126 insns)
 * @ghidra void FUN_8000_a060(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in16_ptr(E07C:0000), common_io_out16(E07D:0000), post_hw_894c_0071(894C:0071), post_hw_8d1e_000e(8D1E:000E), wca_diag_clock_pulses(894C:00C2), wca_diag_reset(894C:0000)
 */
uint16_t post_hw_8963_0a30(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x1870U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x184U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si + 0xEU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si + 0xEU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    b0_far_call(cpu, 0x894CU, 0x0000U); /* wca_diag_reset */
    cpu->ax = (uint16_t)((uint16_t)0x0101U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8D1EU, 0x000EU); /* post_hw_8d1e_000e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0014U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x00C2U); /* wca_diag_clock_pulses */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x0000U));
L_8A0B8:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x00EBU);
    if (B0_CF(cpu)) goto L_8A0C2;
    goto L_8A153;
L_8A0C2:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x00C2U); /* wca_diag_clock_pulses */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x00E3U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1860U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x187EU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07CU, 0x0000U); /* common_io_in16_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0063U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1860U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0101U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0101U);
    if (!B0_ZF(cpu)) goto L_8A14D;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x00EBU);
    if (!B0_CF(cpu)) goto L_8A14D;
    cpu->ax = (uint16_t)((uint16_t)0x0014U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x00C2U); /* wca_diag_clock_pulses */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)))));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0005U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_8A14D;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x187EU));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    goto L_8A1D8;
L_8A14D:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)))));
    goto L_8A0B8;
L_8A153:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_8A158:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0008U);
    if (!B0_CF(cpu)) goto L_8A1D8;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x184U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x186U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x1870U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1980U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07CU, 0x0000U); /* common_io_in16_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x00FFU)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x184U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x186U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if (B0_ZF(cpu)) goto L_8A1D3;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_8A1D3;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0001U));
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->si = (uint16_t)(b0_shl16(cpu, cpu->si, (uint8_t)((uint8_t)0x01U)));
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, b0_rd16(cpu->cs, (uint16_t)(0x184U))));
    cpu->es = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x186U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x32U));
L_8A1D3:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_8A158;
L_8A1D8:
    b0_far_call(cpu, 0x894CU, 0x0071U); /* post_hw_894c_0071 */
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8a1f_0000 @ 8A1F:0000 (phys 0x8A1F0, 372B, 132 insns)
 * @address 8A1F:0000 (phys 0x8A1F0, 372 bytes, 132 insns)
 * @ghidra void FUN_8000_a1f0(undefined2 param_1,uint param_2,undefined2 *param_3,undefined2 param_4,undefined2 *param_5,undefined2 param_6);
 */
uint16_t post_hw_8a1f_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0020U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0020U);
    if (!B0_ZF(cpu)) goto L_8A21F;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
L_8A21F:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0010U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0010U);
    if (!B0_ZF(cpu)) goto L_8A23C;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
L_8A23C:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0001U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_8A259;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0005U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
L_8A259:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0004U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0004U);
    if (!B0_ZF(cpu)) goto L_8A276;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0003U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
L_8A276:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0002U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if (!B0_ZF(cpu)) goto L_8A293;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
L_8A293:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0008U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0008U);
    if (!B0_ZF(cpu)) goto L_8A2B0;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
L_8A2B0:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0020U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0020U);
    if (!B0_ZF(cpu)) goto L_8A2CD;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
L_8A2CD:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0004U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0004U);
    if (!B0_ZF(cpu)) goto L_8A2EA;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0003U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
L_8A2EA:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0010U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0010U);
    if (!B0_ZF(cpu)) goto L_8A307;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
L_8A307:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0008U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0008U);
    if (!B0_ZF(cpu)) goto L_8A324;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
L_8A324:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0001U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_8A341;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0005U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
L_8A341:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0002U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if (!B0_ZF(cpu)) goto L_8A35E;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
L_8A35E:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8a1f_0174 @ 8A1F:0174 (phys 0x8A364, 143B, 56 insns)
 * @address 8A1F:0174 (phys 0x8A364, 143 bytes, 56 insns)
 * @ghidra void FUN_8000_a364(undefined2 param_1,int param_2,undefined2 param_3,int param_4,undefined2 param_5);
 */
uint16_t post_hw_8a1f_0174(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_8A36F:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x00FFU);
    if (B0_ZF(cpu)) goto L_8A3ED;
    cpu->bx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->bx = (uint16_t)(b0_shl16(cpu, cpu->bx, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(b0_add16(cpu, cpu->bx, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cpu->es = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x7B4U)));
    cpu->si = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->si + 0x7BEU)));
    b0_wr16(cpu->es, (uint16_t)(cpu->bx), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x00FFU);
    if (B0_ZF(cpu)) goto L_8A36F;
    cpu->bx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->bx = (uint16_t)(b0_add16(cpu, cpu->bx, (uint16_t)0xFFFFU));
    cpu->bx = (uint16_t)(b0_shl16(cpu, cpu->bx, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(b0_add16(cpu, cpu->bx, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x7B4U)));
    cpu->si = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, (uint16_t)0xFFFFU));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(cpu->si + 0x7BEU))));
    b0_wr16(cpu->es, (uint16_t)(cpu->bx), (uint16_t)(cpu->ax));
    goto L_8A36F;
L_8A3ED:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8a1f_0203 @ 8A1F:0203 (phys 0x8A3F3, 25B, 14 insns)
 * @address 8A1F:0203 (phys 0x8A3F3, 25 bytes, 14 insns)
 * @ghidra void FUN_8000_a3f3(void);
 * @calls common_io_out16(E07D:0000)
 */
uint16_t post_hw_8a1f_0203(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0055U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1870U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8a1f_021c @ 8A1F:021C (phys 0x8A40C, 84B, 36 insns)
 * @address 8A1F:021C (phys 0x8A40C, 84 bytes, 36 insns)
 * @ghidra void FUN_8000_a40c(void);
 * @calls common_io_out16(E07D:0000), post_hw_894c_009a(894C:009A), wca_diag_set_ctrl_bit(894C:00FF)
 */
uint16_t post_hw_8a1f_021c(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1846U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00A9U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1842U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00AAU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1840U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000BU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x00FFU); /* wca_diag_set_ctrl_bit */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0012U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x009AU); /* post_hw_894c_009a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8a1f_0270 @ 8A1F:0270 (phys 0x8A460, 84B, 36 insns)
 * @address 8A1F:0270 (phys 0x8A460, 84 bytes, 36 insns)
 * @ghidra void FUN_8000_a460(void);
 * @calls common_io_out16(E07D:0000), post_hw_894c_009a(894C:009A), wca_diag_set_ctrl_bit(894C:00FF)
 */
uint16_t post_hw_8a1f_0270(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1846U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00A9U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1842U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00AAU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1840U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0009U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x00FFU); /* wca_diag_set_ctrl_bit */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0018U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x009AU); /* post_hw_894c_009a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8a1f_02c4 @ 8A1F:02C4 (phys 0x8A4B4, 77B, 32 insns)
 * @address 8A1F:02C4 (phys 0x8A4B4, 77 bytes, 32 insns)
 * @ghidra void FUN_8000_a4b4(void);
 * @calls common_io_out16(E07D:0000), post_hw_894c_009a(894C:009A), wca_diag_set_ctrl_bit(894C:00FF)
 */
uint16_t post_hw_8a1f_02c4(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1874U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00CCU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1800U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0007U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x00FFU); /* wca_diag_set_ctrl_bit */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x7B6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x009AU); /* post_hw_894c_009a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8a1f_0311 @ 8A1F:0311 (phys 0x8A501, 83B, 31 insns)
 * @address 8A1F:0311 (phys 0x8A501, 83 bytes, 31 insns)
 * @calls wca_diag_set_ctrl_bit(894C:00FF)
 */
uint16_t post_hw_8a1f_0311(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x00DCU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x4000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x1234U));
    { uint16_t _ea = (uint16_t)(0x7B6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8A53A;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0007U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x00FFU); /* wca_diag_set_ctrl_bit */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x7B6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_8A53A:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8a1f_0364 @ 8A1F:0364 (phys 0x8A554, 84B, 36 insns)
 * @address 8A1F:0364 (phys 0x8A554, 84 bytes, 36 insns)
 * @ghidra void FUN_8000_a554(void);
 * @calls common_io_out16(E07D:0000), post_hw_894c_009a(894C:009A), wca_diag_set_ctrl_bit(894C:00FF)
 */
uint16_t post_hw_8a1f_0364(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1846U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00A9U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1842U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00AAU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1840U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x00FFU); /* wca_diag_set_ctrl_bit */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x001EU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x009AU); /* post_hw_894c_009a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8a1f_03b8 @ 8A1F:03B8 (phys 0x8A5A8, 137B, 36 insns)
 * @address 8A1F:03B8 (phys 0x8A5A8, 137 bytes, 36 insns)
 * @calls wca_diag_clock_pulses(894C:00C2)
 */
uint16_t post_hw_8a1f_03b8(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_8A5B3:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x00FFU);
    if (B0_ZF(cpu)) goto L_8A62B;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0005U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_8A611;
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x3EDU))); return cpu->ax;
L_8A611:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x894CU, 0x00C2U); /* wca_diag_clock_pulses */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_8A5B3;
L_8A62B:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8a1f_0441 @ 8A1F:0441 (phys 0x8A631, 382B, 131 insns)
 * @address 8A1F:0441 (phys 0x8A631, 382 bytes, 131 insns)
 * @ghidra void FUN_8000_a631(undefined2 param_1,char param_2,int *param_3,undefined2 param_4,char *param_5);
 * @calls common_io_in16_ptr(E07C:0000), wca_diag_clock_pulses(894C:00C2)
 */
uint16_t post_hw_8a1f_0441(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x00FFU);
    if (B0_ZF(cpu)) goto L_8A66E;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x7B4U)));
    cpu->di = (uint16_t)(cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x7C0U)));
    b0_far_call(cpu, 0x894CU, 0x00C2U); /* wca_diag_clock_pulses */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_8A66E:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x00FFU);
    if (!B0_ZF(cpu)) goto L_8A683;
    goto L_8A7A9;
L_8A683:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1980U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07CU, 0x0000U); /* common_io_in16_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x00FFU)));
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->si = (uint16_t)(b0_shl16(cpu, cpu->si, (uint8_t)((uint8_t)0x01U)));
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->si)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x7B4U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x7C6U)));
    if (B0_ZF(cpu)) goto L_8A6F2;
    { uint16_t _ea = (uint16_t)(0x7BAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_8A6F2;
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x7B4U)));
    cpu->si = (uint16_t)(cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x10U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->si + 0x7C6U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0031U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
L_8A6F2:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x7B4U)));
    cpu->di = (uint16_t)(cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x7C2U)));
    b0_far_call(cpu, 0x894CU, 0x00C2U); /* wca_diag_clock_pulses */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1980U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07CU, 0x0000U); /* common_io_in16_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x00FFU)));
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->si = (uint16_t)(b0_shl16(cpu, cpu->si, (uint8_t)((uint8_t)0x01U)));
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->si)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x7B4U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x7C8U)));
    if (B0_ZF(cpu)) goto L_8A782;
    { uint16_t _ea = (uint16_t)(0x7BAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_8A782;
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x7B4U)));
    cpu->si = (uint16_t)(cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x10U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->si + 0x7C8U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0031U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
L_8A782:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x7B4U)));
    cpu->di = (uint16_t)(cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x7C4U)));
    b0_far_call(cpu, 0x894CU, 0x00C2U); /* wca_diag_clock_pulses */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_8A66E;
L_8A7A9:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8a1f_05bf @ 8A1F:05BF (phys 0x8A7AF, 501B, 180 insns)
 * @address 8A1F:05BF (phys 0x8A7AF, 501 bytes, 180 insns)
 * @ghidra void FUN_8000_a7af(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_out16(E07D:0000), diag_delay_spin(831E:003F), post_hw_894c_0038(894C:0038), post_hw_894c_0071(894C:0071), post_hw_894c_009a(894C:009A), post_hw_8a1f_0000(8A1F:0000), post_hw_8a1f_0174(8A1F:0174), post_hw_8a1f_03b8(8A1F:03B8), post_hw_8a1f_0441(8A1F:0441), post_hw_8d1e_000e(8D1E:000E), ... (+3 more)
 */
uint16_t post_hw_8a1f_05bf(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0028U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x1980U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0x0000U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    { uint16_t _ea = (uint16_t)(0x7BAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_8A7DF:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0008U);
    if (B0_CF(cpu)) goto L_8A7E8;
    goto L_8A99E;
L_8A7E8:
    { uint16_t _ea = (uint16_t)(0x7B6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
L_8A7F6:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0006U);
    if (!B0_CF(cpu)) goto L_8A82B;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->bp));
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di - 0x10U), (uint16_t)((uint16_t)0x00FFU));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->bp));
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di - 0x1CU), (uint16_t)((uint16_t)0x00FFU));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->bp));
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di - 0x28U), (uint16_t)((uint16_t)0x00FFU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    goto L_8A7F6;
L_8A82B:
    b0_far_call(cpu, 0x894CU, 0x0000U); /* wca_diag_reset */
    cpu->ax = (uint16_t)((uint16_t)0x0101U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8D1EU, 0x000EU); /* post_hw_8d1e_000e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x806U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0020U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0020U);
    if (!B0_ZF(cpu)) goto L_8A863;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0101U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8D1EU, 0x000EU); /* post_hw_8d1e_000e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00FCU);
    goto L_8A866;
L_8A863:
    cpu->ax = (uint16_t)((uint16_t)0x0014U);
L_8A866:
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x00C2U); /* wca_diag_clock_pulses */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1CU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x806U)));
    b0_far_call(cpu, 0x8A1FU, 0x0000U); /* post_hw_8a1f_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8A1FU, 0x0174U); /* post_hw_8a1f_0174 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8A1FU, 0x03B8U); /* post_hw_8a1f_03b8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(0x7B6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8A8D1;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0007U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x00FFU); /* wca_diag_set_ctrl_bit */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x7B6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_8A8D1:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1CU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_far_call(cpu, 0x8A1FU, 0x0441U); /* post_hw_8a1f_0441 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    (void)b0_and16(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x806U)), (uint16_t)0x0019U);
    if (!B0_ZF(cpu)) goto L_8A8F8;
    goto L_8A993;
L_8A8F8:
    b0_far_call(cpu, 0x894CU, 0x0038U); /* post_hw_894c_0038 */
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1846U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1842U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1840U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x806U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0001U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_8A942;
    cpu->ax = (uint16_t)((uint16_t)0x001EU);
    goto L_8A96E;
L_8A942:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x806U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0008U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0008U);
    if (!B0_ZF(cpu)) goto L_8A959;
    cpu->ax = (uint16_t)((uint16_t)0x0018U);
    goto L_8A96E;
L_8A959:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x806U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0010U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0010U);
    if (!B0_ZF(cpu)) goto L_8A977;
    cpu->ax = (uint16_t)((uint16_t)0x0012U);
L_8A96E:
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x009AU); /* post_hw_894c_009a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_8A977:
    cpu->ax = (uint16_t)((uint16_t)0x00FFU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x831EU, 0x003FU); /* diag_delay_spin */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x00FFU); /* wca_diag_set_ctrl_bit */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_8A993:
    b0_far_call(cpu, 0x894CU, 0x0071U); /* post_hw_894c_0071 */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_8A7DF;
L_8A99E:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8aa1_0000 @ 8AA1:0000 (phys 0x8AA10, 12B, 9 insns)
 * @address 8AA1:0000 (phys 0x8AA10, 12 bytes, 9 insns)
 * @ghidra undefined2 FUN_8000_aa10(void);
 */
uint16_t post_hw_8aa1_0000(b0_cpu_t *cpu)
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
 * @brief post_hw_8aa1_000c @ 8AA1:000C (phys 0x8AA1C, 313B, 109 insns)
 * @address 8AA1:000C (phys 0x8AA1C, 313 bytes, 109 insns)
 * @ghidra void FUN_8000_aa1c(undefined2 param_1,undefined1 *param_2);
 * @calls far_e061_0000(E061:0000), post_hw_894c_0071(894C:0071), post_hw_8aa1_0000(8AA1:0000), wca_diag_set_ctrl_bit(894C:00FF)
 */
uint16_t post_hw_8aa1_000c(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
    b0_far_call(cpu, 0x894CU, 0x0071U); /* post_hw_894c_0071 */
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x00FFU); /* wca_diag_set_ctrl_bit */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_far_call(cpu, 0x8AA1U, 0x0000U); /* post_hw_8aa1_0000 */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_dec16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x21CU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x21AU)));
    b0_far_call(cpu, 0xE061U, 0x0000U); /* far_e061_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)(cpu->dx));
    cpu->bx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cpu->bx = (uint16_t)(b0_shl16(cpu, cpu->bx, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(b0_add16(cpu, cpu->bx, b0_rd16(cpu->cs, (uint16_t)(0x216U))));
    cpu->es = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x218U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->bx)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->bx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cpu->bx = (uint16_t)(b0_shl16(cpu, cpu->bx, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(b0_add16(cpu, cpu->bx, b0_rd16(cpu->cs, (uint16_t)(0x216U))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->bx)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_8AA95:
    (void)b0_sub16(cpu, cpu->si, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    if (!B0_CF(cpu)) goto L_8AAC9;
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x21AU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x21CU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
    cpu->bx = (uint16_t)(cpu->si);
    cpu->bx = (uint16_t)(b0_shl16(cpu, cpu->bx, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(b0_add16(cpu, cpu->bx, b0_rd16(cpu->cs, (uint16_t)(0x216U))));
    cpu->es = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x218U)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x6U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->bx)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    goto L_8AA95;
L_8AAC9:
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_8AACB:
    (void)b0_sub16(cpu, cpu->si, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    if (!B0_CF(cpu)) goto L_8AB3F;
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x21AU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x21CU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
    cpu->bx = (uint16_t)(cpu->si);
    cpu->bx = (uint16_t)(b0_shl16(cpu, cpu->bx, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(b0_add16(cpu, cpu->bx, b0_rd16(cpu->cs, (uint16_t)(0x216U))));
    cpu->es = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x218U)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x6U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->bx)));
    if (B0_ZF(cpu)) goto L_8AB3C;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_8AB3C;
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xE061U, 0x0000U); /* far_e061_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)(cpu->dx));
    cpu->bx = (uint16_t)(cpu->si);
    cpu->bx = (uint16_t)(b0_shl16(cpu, cpu->bx, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(b0_add16(cpu, cpu->bx, b0_rd16(cpu->cs, (uint16_t)(0x216U))));
    cpu->es = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x218U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->bx)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x6U); cpu->bx = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->bx)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0001U));
L_8AB3C:
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    goto L_8AACB;
L_8AB3F:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x00FFU); /* wca_diag_set_ctrl_bit */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8aa1_0145 @ 8AA1:0145 (phys 0x8AB55, 89B, 37 insns)
 * @address 8AA1:0145 (phys 0x8AB55, 89 bytes, 37 insns)
 * @ghidra void FUN_8000_ab55(undefined2 param_1,undefined2 param_2,undefined2 param_3);
 * @calls far_e1d4_01e6(E1D4:01E6), post_hw_894c_0071(894C:0071), post_hw_8aa1_0000(8AA1:0000), wca_diag_set_ctrl_bit(894C:00FF)
 */
uint16_t post_hw_8aa1_0145(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x0071U); /* post_hw_894c_0071 */
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x00FFU); /* wca_diag_set_ctrl_bit */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_far_call(cpu, 0x8AA1U, 0x0000U); /* post_hw_8aa1_0000 */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0004U);
    if (!B0_ZF(cpu)) goto L_8AB82;
    cpu->ax = (uint16_t)((uint16_t)0x7000U);
    goto L_8AB85;
L_8AB82:
    cpu->ax = (uint16_t)((uint16_t)0x5000U);
L_8AB85:
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0xFFFEU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xE1D4U, 0x01E6U); /* far_e1d4_01e6 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x00FFU); /* wca_diag_set_ctrl_bit */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8aa1_019e @ 8AA1:019E (phys 0x8ABAE, 119B, 45 insns)
 * @address 8AA1:019E (phys 0x8ABAE, 119 bytes, 45 insns)
 * @ghidra void FUN_8000_abae(undefined2 param_1,char *param_2);
 * @calls post_hw_8538_0000(8538:0000), post_hw_894c_0071(894C:0071), post_hw_8aa1_0000(8AA1:0000), wca_diag_set_ctrl_bit(894C:00FF)
 */
uint16_t post_hw_8aa1_019e(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_far_call(cpu, 0x894CU, 0x0071U); /* post_hw_894c_0071 */
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x00FFU); /* wca_diag_set_ctrl_bit */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_far_call(cpu, 0x8AA1U, 0x0000U); /* post_hw_8aa1_0000 */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_8ABD7:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_8AC0F;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x8000U);
    b0_push(cpu, cpu->ax);
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x21CU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x21AU)));
    b0_far_call(cpu, 0x8538U, 0x0000U); /* post_hw_8538_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x31U);
    if (B0_ZF(cpu)) goto L_8AC0F;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_8ABD7;
L_8AC0F:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x894CU, 0x00FFU); /* wca_diag_set_ctrl_bit */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8aa1_0230 @ 8AA1:0230 (phys 0x8AC40, 124B, 47 insns)
 * @address 8AA1:0230 (phys 0x8AC40, 124 bytes, 47 insns)
 * @ghidra void FUN_8000_ac40(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in16_ptr(E07C:0000), common_io_out16(E07D:0000)
 */
uint16_t post_hw_8aa1_0230(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)((uint16_t)0x1004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07CU, 0x0000U); /* common_io_in16_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x00C3U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x1000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0040U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0040U);
    if (B0_ZF(cpu)) goto L_8ACB6;
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
L_8ACB6:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8aa1_02ac @ 8AA1:02AC (phys 0x8ACBC, 465B, 168 insns)
 * @address 8AA1:02AC (phys 0x8ACBC, 465 bytes, 168 insns)
 * @ghidra void FUN_8000_acbc(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in16_ptr(E07C:0000), common_io_out16(E07D:0000), far_e206_0000(E206:0000), far_e206_00ef(E206:00EF), far_e206_035b(E206:035B), post_hw_894c_0071(894C:0071), wca_diag_load_and_start(8C55:0027), wca_diag_wait_idle(8C55:0000)
 */
uint16_t post_hw_8aa1_02ac(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x8000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x8200U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x8000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)((uint16_t)0x8000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x8200U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x1000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0x0000U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    b0_far_call(cpu, 0x894CU, 0x0071U); /* post_hw_894c_0071 */
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x00EFU); /* far_e206_00ef */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->ax = (uint16_t)((uint16_t)0x1004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8C55U, 0x0027U); /* wca_diag_load_and_start */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_far_call(cpu, 0x8C55U, 0x0000U); /* wca_diag_wait_idle */
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07CU, 0x0000U); /* common_io_in16_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0040U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0040U);
    if (B0_ZF(cpu)) goto L_8ADAC;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0040U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0040U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
L_8ADAC:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xCU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8C55U, 0x0027U); /* wca_diag_load_and_start */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_far_call(cpu, 0x8C55U, 0x0000U); /* wca_diag_wait_idle */
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07CU, 0x0000U); /* common_io_in16_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0040U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0040U);
    if (!B0_ZF(cpu)) goto L_8ADFC;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_8ADFC;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0040U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x32U));
L_8ADFC:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8C55U, 0x0027U); /* wca_diag_load_and_start */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_far_call(cpu, 0x8C55U, 0x0000U); /* wca_diag_wait_idle */
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07CU, 0x0000U); /* common_io_in16_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0040U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0040U);
    if (!B0_ZF(cpu)) goto L_8AE4C;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_8AE4C;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0040U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x33U));
L_8AE4C:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x035BU); /* far_e206_035b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8aa1_047d @ 8AA1:047D (phys 0x8AE8D, 469B, 169 insns)
 * @address 8AA1:047D (phys 0x8AE8D, 469 bytes, 169 insns)
 * @ghidra void FUN_8000_ae8d(undefined2 param_1,char *param_2);
 * @calls common_io_in16_ptr(E07C:0000), common_io_out16(E07D:0000), far_e206_0000(E206:0000), far_e206_00ef(E206:00EF), far_e206_035b(E206:035B), post_hw_894c_0071(894C:0071), wca_diag_load_and_start(8C55:0027), wca_diag_wait_idle(8C55:0000)
 */
uint16_t post_hw_8aa1_047d(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0018U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0003U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x8200U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x8300U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x8400U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x8500U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)((uint16_t)0x0005U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)((uint16_t)0x0007U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)((uint16_t)0x0020U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x1000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0x0000U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    b0_far_call(cpu, 0x894CU, 0x0071U); /* post_hw_894c_0071 */
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x00EFU); /* far_e206_00ef */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)((uint16_t)0x0000U));
L_8AF17:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)), (uint16_t)0x0002U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_8AF20;
    goto L_8B021;
L_8AF20:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->ax = (uint16_t)((uint16_t)0x1004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->bp));
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di - 0x12U)));
    cpu->ax = (uint16_t)((uint16_t)0x1000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8C55U, 0x0027U); /* wca_diag_load_and_start */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_far_call(cpu, 0x8C55U, 0x0000U); /* wca_diag_wait_idle */
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07CU, 0x0000U); /* common_io_in16_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0020U)));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8AFA9;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)));
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0031U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
L_8AFA9:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xEU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8C55U, 0x0027U); /* wca_diag_load_and_start */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_far_call(cpu, 0x8C55U, 0x0000U); /* wca_diag_wait_idle */
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07CU, 0x0000U); /* common_io_in16_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0020U)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->bp));
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di - 0x16U)));
    if (B0_ZF(cpu)) goto L_8B01B;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_8B01B;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)));
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0032U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)));
    cpu->si = (uint16_t)(b0_shl16(cpu, cpu->si, (uint8_t)((uint8_t)0x01U)));
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, cpu->bp));
    b0_push(cpu, cpu->ss);
    cpu->es = (uint16_t)(b0_pop(cpu));
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si - 0x16U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0020U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
L_8B01B:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)))));
    goto L_8AF17;
L_8B021:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x035BU); /* far_e206_035b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8aa1_0652 @ 8AA1:0652 (phys 0x8B062, 383B, 139 insns)
 * @address 8AA1:0652 (phys 0x8B062, 383 bytes, 139 insns)
 * @ghidra void FUN_8000_b062(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in16_ptr(E07C:0000), common_io_out16(E07D:0000), far_e206_0000(E206:0000), far_e206_00ef(E206:00EF), far_e206_035b(E206:035B), post_hw_894c_0071(894C:0071), wca_diag_load_and_start(8C55:0027), wca_diag_wait_idle(8C55:0000)
 */
uint16_t post_hw_8aa1_0652(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000EU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x8200U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x8300U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x8400U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x8500U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x1000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0003U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0x0003U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    b0_far_call(cpu, 0x894CU, 0x0071U); /* post_hw_894c_0071 */
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x00EFU); /* far_e206_00ef */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->ax = (uint16_t)((uint16_t)0x1004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8C55U, 0x0027U); /* wca_diag_load_and_start */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_far_call(cpu, 0x8C55U, 0x0000U); /* wca_diag_wait_idle */
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07CU, 0x0000U); /* common_io_in16_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0003U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_8B150;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0003U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0001U));
L_8B150:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xEU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8C55U, 0x0027U); /* wca_diag_load_and_start */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_far_call(cpu, 0x8C55U, 0x0000U); /* wca_diag_wait_idle */
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07CU, 0x0000U); /* common_io_in16_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0003U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if (B0_ZF(cpu)) goto L_8B1A0;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_8B1A0;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x32U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0003U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
L_8B1A0:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x035BU); /* far_e206_035b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8aa1_07d1 @ 8AA1:07D1 (phys 0x8B1E1, 270B, 103 insns)
 * @address 8AA1:07D1 (phys 0x8B1E1, 270 bytes, 103 insns)
 * @ghidra void FUN_8000_b1e1(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in16_ptr(E07C:0000), common_io_out16(E07D:0000), far_e206_0000(E206:0000), far_e206_00ef(E206:00EF), far_e206_035b(E206:035B), post_hw_894c_0071(894C:0071), wca_diag_load_and_start(8C55:0027), wca_diag_wait_idle(8C55:0000)
 */
uint16_t post_hw_8aa1_07d1(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x8000U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x1000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0010U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0x0010U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    b0_far_call(cpu, 0x894CU, 0x0071U); /* post_hw_894c_0071 */
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x00EFU); /* far_e206_00ef */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)((uint16_t)0x1004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8C55U, 0x0027U); /* wca_diag_load_and_start */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_far_call(cpu, 0x8C55U, 0x0000U); /* wca_diag_wait_idle */
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07CU, 0x0000U); /* common_io_in16_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x001CU));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0010U);
    if (B0_ZF(cpu)) goto L_8B2AE;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x001CU));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
L_8B2AE:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x035BU); /* far_e206_035b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8aa1_08df @ 8AA1:08DF (phys 0x8B2EF, 270B, 103 insns)
 * @address 8AA1:08DF (phys 0x8B2EF, 270 bytes, 103 insns)
 * @ghidra void FUN_8000_b2ef(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in16_ptr(E07C:0000), common_io_out16(E07D:0000), far_e206_0000(E206:0000), far_e206_00ef(E206:00EF), far_e206_035b(E206:035B), post_hw_894c_0071(894C:0071), wca_diag_load_and_start(8C55:0027), wca_diag_wait_idle(8C55:0000)
 */
uint16_t post_hw_8aa1_08df(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x8000U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x1000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0x0000U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    b0_far_call(cpu, 0x894CU, 0x0071U); /* post_hw_894c_0071 */
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x00EFU); /* far_e206_00ef */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)((uint16_t)0x1004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8C55U, 0x0027U); /* wca_diag_load_and_start */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_far_call(cpu, 0x8C55U, 0x0000U); /* wca_diag_wait_idle */
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07CU, 0x0000U); /* common_io_in16_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x001CU));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0010U);
    if (!B0_ZF(cpu)) goto L_8B3BC;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x001CU));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
L_8B3BC:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x035BU); /* far_e206_035b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8aa1_09ed @ 8AA1:09ED (phys 0x8B3FD, 270B, 103 insns)
 * @address 8AA1:09ED (phys 0x8B3FD, 270 bytes, 103 insns)
 * @ghidra void FUN_8000_b3fd(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in16_ptr(E07C:0000), common_io_out16(E07D:0000), far_e206_0000(E206:0000), far_e206_00ef(E206:00EF), far_e206_035b(E206:035B), post_hw_894c_0071(894C:0071), wca_diag_load_and_start(8C55:0027), wca_diag_wait_idle(8C55:0000)
 */
uint16_t post_hw_8aa1_09ed(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x7FFFU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x1000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0004U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0x0004U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    b0_far_call(cpu, 0x894CU, 0x0071U); /* post_hw_894c_0071 */
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x00EFU); /* far_e206_00ef */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)((uint16_t)0x1004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8C55U, 0x0027U); /* wca_diag_load_and_start */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_far_call(cpu, 0x8C55U, 0x0000U); /* wca_diag_wait_idle */
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07CU, 0x0000U); /* common_io_in16_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x001CU));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0004U);
    if (B0_ZF(cpu)) goto L_8B4CA;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x001CU));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
L_8B4CA:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x035BU); /* far_e206_035b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8aa1_0afb @ 8AA1:0AFB (phys 0x8B50B, 270B, 103 insns)
 * @address 8AA1:0AFB (phys 0x8B50B, 270 bytes, 103 insns)
 * @ghidra void FUN_8000_b50b(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in16_ptr(E07C:0000), common_io_out16(E07D:0000), far_e206_0000(E206:0000), far_e206_00ef(E206:00EF), far_e206_035b(E206:035B), post_hw_894c_0071(894C:0071), wca_diag_load_and_start(8C55:0027), wca_diag_wait_idle(8C55:0000)
 */
uint16_t post_hw_8aa1_0afb(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x7FFFU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x1000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0x0000U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    b0_far_call(cpu, 0x894CU, 0x0071U); /* post_hw_894c_0071 */
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x00EFU); /* far_e206_00ef */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)((uint16_t)0x1004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8C55U, 0x0027U); /* wca_diag_load_and_start */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_far_call(cpu, 0x8C55U, 0x0000U); /* wca_diag_wait_idle */
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07CU, 0x0000U); /* common_io_in16_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x001CU));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0004U);
    if (!B0_ZF(cpu)) goto L_8B5D8;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x001CU));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
L_8B5D8:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x035BU); /* far_e206_035b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8aa1_0c09 @ 8AA1:0C09 (phys 0x8B619, 270B, 103 insns)
 * @address 8AA1:0C09 (phys 0x8B619, 270 bytes, 103 insns)
 * @ghidra void FUN_8000_b619(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in16_ptr(E07C:0000), common_io_out16(E07D:0000), far_e206_0000(E206:0000), far_e206_00ef(E206:00EF), far_e206_035b(E206:035B), post_hw_894c_0071(894C:0071), wca_diag_load_and_start(8C55:0027), wca_diag_wait_idle(8C55:0000)
 */
uint16_t post_hw_8aa1_0c09(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x8001U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x1000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0008U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0x0008U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    b0_far_call(cpu, 0x894CU, 0x0071U); /* post_hw_894c_0071 */
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x00EFU); /* far_e206_00ef */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)((uint16_t)0x1004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8C55U, 0x0027U); /* wca_diag_load_and_start */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_far_call(cpu, 0x8C55U, 0x0000U); /* wca_diag_wait_idle */
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07CU, 0x0000U); /* common_io_in16_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x001CU));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0008U);
    if (B0_ZF(cpu)) goto L_8B6E6;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x001CU));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
L_8B6E6:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x035BU); /* far_e206_035b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8aa1_0d17 @ 8AA1:0D17 (phys 0x8B727, 270B, 103 insns)
 * @address 8AA1:0D17 (phys 0x8B727, 270 bytes, 103 insns)
 * @ghidra void FUN_8000_b727(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in16_ptr(E07C:0000), common_io_out16(E07D:0000), far_e206_0000(E206:0000), far_e206_00ef(E206:00EF), far_e206_035b(E206:035B), post_hw_894c_0071(894C:0071), wca_diag_load_and_start(8C55:0027), wca_diag_wait_idle(8C55:0000)
 */
uint16_t post_hw_8aa1_0d17(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x8001U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x1000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0x0000U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    b0_far_call(cpu, 0x894CU, 0x0071U); /* post_hw_894c_0071 */
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x00EFU); /* far_e206_00ef */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)((uint16_t)0x1004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8C55U, 0x0027U); /* wca_diag_load_and_start */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_far_call(cpu, 0x8C55U, 0x0000U); /* wca_diag_wait_idle */
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07CU, 0x0000U); /* common_io_in16_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x001CU));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0008U);
    if (!B0_ZF(cpu)) goto L_8B7F4;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x001CU));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
L_8B7F4:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x035BU); /* far_e206_035b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8aa1_0e25 @ 8AA1:0E25 (phys 0x8B835, 309B, 113 insns)
 * @address 8AA1:0E25 (phys 0x8B835, 309 bytes, 113 insns)
 * @ghidra void FUN_8000_b835(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in16_ptr(E07C:0000), common_io_out16(E07D:0000), far_e206_0000(E206:0000), far_e206_00ef(E206:00EF), far_e206_035b(E206:035B), post_hw_894c_0071(894C:0071), wca_diag_load_and_start(8C55:0027), wca_diag_wait_idle(8C55:0000)
 */
uint16_t post_hw_8aa1_0e25(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x1000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0x0000U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    b0_far_call(cpu, 0x894CU, 0x0071U); /* post_hw_894c_0071 */
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x00EFU); /* far_e206_00ef */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
L_8B897:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x000FU);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_8B8A0;
    goto L_8B929;
L_8B8A0:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->ax = (uint16_t)((uint16_t)0x1004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0xD2AU))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xD2CU)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8C55U, 0x0027U); /* wca_diag_load_and_start */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_far_call(cpu, 0x8C55U, 0x0000U); /* wca_diag_wait_idle */
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07CU, 0x0000U); /* common_io_in16_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    (void)b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x001CU);
    if (B0_ZF(cpu)) goto L_8B923;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_8B923;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x001CU));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
L_8B923:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    goto L_8B897;
L_8B929:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x035BU); /* far_e206_035b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8aa1_0f60 @ 8AA1:0F60 (phys 0x8B970, 348B, 133 insns)
 * @address 8AA1:0F60 (phys 0x8B970, 348 bytes, 133 insns)
 * @ghidra void FUN_8000_b970(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in16_ptr(E07C:0000), common_io_out16(E07D:0000), far_e206_0000(E206:0000), far_e206_00ef(E206:00EF), far_e206_035b(E206:035B), post_hw_894c_0071(894C:0071), wca_diag_load_and_start(8C55:0027), wca_diag_wait_idle(8C55:0000)
 */
uint16_t post_hw_8aa1_0f60(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x1000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x5E00U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0x5E00U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    b0_far_call(cpu, 0x894CU, 0x0071U); /* post_hw_894c_0071 */
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x00EFU); /* far_e206_00ef */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_8B9CF:
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x000CU);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_8B9D7;
    goto L_8BA8B;
L_8B9D7:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->ax = (uint16_t)((uint16_t)0x1004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0558U));
    cpu->dx = (uint16_t)(cpu->cs);
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8C55U, 0x0027U); /* wca_diag_load_and_start */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_far_call(cpu, 0x8C55U, 0x0000U); /* wca_diag_wait_idle */
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0570U));
    cpu->dx = (uint16_t)(cpu->cs);
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8C55U, 0x0027U); /* wca_diag_load_and_start */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_far_call(cpu, 0x8C55U, 0x0000U); /* wca_diag_wait_idle */
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07CU, 0x0000U); /* common_io_in16_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0xFF00U));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x588U)));
    if (B0_ZF(cpu)) goto L_8BA87;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_8BA87;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    cpu->bx = (uint16_t)(cpu->si);
    cpu->bx = (uint16_t)(b0_shl16(cpu, cpu->bx, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x588U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0xFF00U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
L_8BA87:
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    goto L_8B9CF;
L_8BA8B:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x035BU); /* far_e206_035b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8aa1_10bc @ 8AA1:10BC (phys 0x8BACC, 321B, 122 insns)
 * @address 8AA1:10BC (phys 0x8BACC, 321 bytes, 122 insns)
 * @ghidra void FUN_8000_bacc(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in16_ptr(E07C:0000), common_io_out16(E07D:0000), far_e206_0000(E206:0000), far_e206_00ef(E206:00EF), far_e206_035b(E206:035B), post_hw_894c_0071(894C:0071), wca_diag_load_and_start(8C55:0027), wca_diag_wait_idle(8C55:0000)
 */
uint16_t post_hw_8aa1_10bc(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0010U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x1000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x5DEU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x5DEU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    b0_far_call(cpu, 0x894CU, 0x0071U); /* post_hw_894c_0071 */
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x00EFU); /* far_e206_00ef */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->ax = (uint16_t)((uint16_t)0x1004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_8BB5F:
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x0010U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_8BBCC;
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x05A0U));
    cpu->dx = (uint16_t)(cpu->cs);
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8C55U, 0x0027U); /* wca_diag_load_and_start */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_far_call(cpu, 0x8C55U, 0x0000U); /* wca_diag_wait_idle */
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07CU, 0x0000U); /* common_io_in16_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0xFF00U));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x5C0U)));
    if (B0_ZF(cpu)) goto L_8BBC9;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_8BBC9;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    cpu->bx = (uint16_t)(cpu->si);
    cpu->bx = (uint16_t)(b0_shl16(cpu, cpu->bx, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x5C0U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0xFF00U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
L_8BBC9:
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    goto L_8BB5F;
L_8BBCC:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x035BU); /* far_e206_035b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8aa1_11fd @ 8AA1:11FD (phys 0x8BC0D, 336B, 128 insns)
 * @address 8AA1:11FD (phys 0x8BC0D, 336 bytes, 128 insns)
 * @ghidra void FUN_8000_bc0d(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in16_ptr(E07C:0000), common_io_out16(E07D:0000), far_e206_0000(E206:0000), far_e206_00ef(E206:00EF), far_e206_035b(E206:035B), post_hw_894c_0071(894C:0071), wca_diag_load_and_start(8C55:0027), wca_diag_wait_idle(8C55:0000)
 */
uint16_t post_hw_8aa1_11fd(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x000EU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x1000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x616U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x616U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    b0_far_call(cpu, 0x894CU, 0x0071U); /* post_hw_894c_0071 */
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x00EFU); /* far_e206_00ef */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->ax = (uint16_t)((uint16_t)0x1004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1008U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_8BCAF:
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x000EU);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_8BD1C;
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x05E0U));
    cpu->dx = (uint16_t)(cpu->cs);
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8C55U, 0x0027U); /* wca_diag_load_and_start */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_far_call(cpu, 0x8C55U, 0x0000U); /* wca_diag_wait_idle */
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07CU, 0x0000U); /* common_io_in16_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0xFF00U));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x5FCU)));
    if (B0_ZF(cpu)) goto L_8BD19;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_8BD19;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    cpu->bx = (uint16_t)(cpu->si);
    cpu->bx = (uint16_t)(b0_shl16(cpu, cpu->bx, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x5FCU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0xFF00U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
L_8BD19:
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    goto L_8BCAF;
L_8BD1C:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x035BU); /* far_e206_035b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8aa1_134d @ 8AA1:134D (phys 0x8BD5D, 363B, 139 insns)
 * @address 8AA1:134D (phys 0x8BD5D, 363 bytes, 139 insns)
 * @ghidra void FUN_8000_bd5d(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in16_ptr(E07C:0000), common_io_out16(E07D:0000), far_e206_0000(E206:0000), far_e206_00ef(E206:00EF), far_e206_035b(E206:035B), post_hw_894c_0071(894C:0071), wca_diag_load_and_start(8C55:0027), wca_diag_wait_idle(8C55:0000)
 */
uint16_t post_hw_8aa1_134d(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x1000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x5E00U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0x5E00U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    b0_far_call(cpu, 0x894CU, 0x0071U); /* post_hw_894c_0071 */
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x00EFU); /* far_e206_00ef */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_8BDBC:
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x000CU);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_8BDC4;
    goto L_8BE87;
L_8BDC4:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->ax = (uint16_t)((uint16_t)0x1004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1008U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0618U));
    cpu->dx = (uint16_t)(cpu->cs);
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8C55U, 0x0027U); /* wca_diag_load_and_start */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_far_call(cpu, 0x8C55U, 0x0000U); /* wca_diag_wait_idle */
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0630U));
    cpu->dx = (uint16_t)(cpu->cs);
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8C55U, 0x0027U); /* wca_diag_load_and_start */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_far_call(cpu, 0x8C55U, 0x0000U); /* wca_diag_wait_idle */
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07CU, 0x0000U); /* common_io_in16_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0xFF00U));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x648U)));
    if (B0_ZF(cpu)) goto L_8BE83;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_8BE83;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    cpu->bx = (uint16_t)(cpu->si);
    cpu->bx = (uint16_t)(b0_shl16(cpu, cpu->bx, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x648U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0xFF00U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
L_8BE83:
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    goto L_8BDBC;
L_8BE87:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x035BU); /* far_e206_035b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8aa1_15c0 @ 8AA1:15C0 (phys 0x8BFD0, 373B, 133 insns)
 * @address 8AA1:15C0 (phys 0x8BFD0, 373 bytes, 133 insns)
 * @ghidra void FUN_8000_bfd0(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in16_ptr(E07C:0000), common_io_out16(E07D:0000), far_e206_0000(E206:0000), far_e206_00ef(E206:00EF), far_e206_035b(E206:035B), post_hw_894c_0071(894C:0071), wca_diag_load_and_start(8C55:0027), wca_diag_wait_idle(8C55:0000)
 */
uint16_t post_hw_8aa1_15c0(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x1002U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x558U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si + 0x1EU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si + 0x1EU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    b0_far_call(cpu, 0x894CU, 0x0071U); /* post_hw_894c_0071 */
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x00EFU); /* far_e206_00ef */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
L_8C040:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0010U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_8C049;
    goto L_8C104;
L_8C049:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->ax = (uint16_t)((uint16_t)0x1004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8C55U, 0x0027U); /* wca_diag_load_and_start */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_far_call(cpu, 0x8C55U, 0x0000U); /* wca_diag_wait_idle */
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x558U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x55AU)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x1006U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07CU, 0x0000U); /* common_io_in16_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x558U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x55AU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if (B0_ZF(cpu)) goto L_8C0FE;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_8C0FE;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->si = (uint16_t)(b0_shl16(cpu, cpu->si, (uint8_t)((uint8_t)0x01U)));
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, b0_rd16(cpu->cs, (uint16_t)(0x558U))));
    cpu->es = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x55AU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
L_8C0FE:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    goto L_8C040;
L_8C104:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x035BU); /* far_e206_035b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8aa1_1735 @ 8AA1:1735 (phys 0x8C145, 428B, 154 insns)
 * @address 8AA1:1735 (phys 0x8C145, 428 bytes, 154 insns)
 * @ghidra void FUN_8000_c145(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in16_ptr(E07C:0000), common_io_out16(E07D:0000), far_e206_0000(E206:0000), far_e206_00ef(E206:00EF), far_e206_035b(E206:035B), post_hw_894c_0071(894C:0071), wca_diag_load_and_start(8C55:0027), wca_diag_wait_idle(8C55:0000)
 */
uint16_t post_hw_8aa1_1735(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0000U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0xBU), (uint8_t)((uint8_t)0x31U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint8_t)((uint8_t)0x32U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x1002U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x57EU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x57EU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    b0_far_call(cpu, 0x894CU, 0x0071U); /* post_hw_894c_0071 */
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x00EFU); /* far_e206_00ef */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x0000U));
L_8C1BA:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0012U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_8C1C3;
    goto L_8C2B0;
L_8C1C3:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->ax = (uint16_t)((uint16_t)0x1004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->ax = (uint16_t)((uint16_t)0x1006U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x055CU));
    cpu->dx = (uint16_t)(cpu->cs);
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8C55U, 0x0027U); /* wca_diag_load_and_start */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_far_call(cpu, 0x8C55U, 0x0000U); /* wca_diag_wait_idle */
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07CU, 0x0000U); /* common_io_in16_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x55CU)));
    if (B0_ZF(cpu)) goto L_8C264;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_8C264;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0001U));
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cpu->si = (uint16_t)(b0_shl16(cpu, cpu->si, (uint8_t)((uint8_t)0x01U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->si + 0x55CU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0xBU)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
L_8C264:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07CU, 0x0000U); /* common_io_in16_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x55CU)));
    if (B0_ZF(cpu)) goto L_8C2AA;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_8C2AA;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0001U));
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cpu->si = (uint16_t)(b0_shl16(cpu, cpu->si, (uint8_t)((uint8_t)0x01U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->si + 0x55CU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
L_8C2AA:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)))));
    goto L_8C1BA;
L_8C2B0:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x035BU); /* far_e206_035b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8aa1_18e1 @ 8AA1:18E1 (phys 0x8C2F1, 283B, 106 insns)
 * @address 8AA1:18E1 (phys 0x8C2F1, 283 bytes, 106 insns)
 * @ghidra void FUN_8000_c2f1(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in16_ptr(E07C:0000), common_io_out16(E07D:0000), far_e206_0000(E206:0000), far_e206_00ef(E206:00EF), far_e206_035b(E206:035B), post_hw_894c_0071(894C:0071), wca_diag_load_and_start(8C55:0027), wca_diag_wait_idle(8C55:0000)
 */
uint16_t post_hw_8aa1_18e1(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x7FFFU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x1002U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x7FFFU));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0x7FFFU));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    b0_far_call(cpu, 0x894CU, 0x0071U); /* post_hw_894c_0071 */
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x00EFU); /* far_e206_00ef */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)((uint16_t)0x1004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->ax = (uint16_t)((uint16_t)0x1006U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8C55U, 0x0027U); /* wca_diag_load_and_start */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_far_call(cpu, 0x8C55U, 0x0000U); /* wca_diag_wait_idle */
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07CU, 0x0000U); /* common_io_in16_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x7FFFU);
    if (B0_ZF(cpu)) goto L_8C3CB;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
L_8C3CB:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x035BU); /* far_e206_035b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8aa1_19fc @ 8AA1:19FC (phys 0x8C40C, 283B, 106 insns)
 * @address 8AA1:19FC (phys 0x8C40C, 283 bytes, 106 insns)
 * @ghidra void FUN_8000_c40c(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_in16_ptr(E07C:0000), common_io_out16(E07D:0000), far_e206_0000(E206:0000), far_e206_00ef(E206:00EF), far_e206_035b(E206:035B), post_hw_894c_0071(894C:0071), wca_diag_load_and_start(8C55:0027), wca_diag_wait_idle(8C55:0000)
 */
uint16_t post_hw_8aa1_19fc(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0xFFFCU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x8002U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x1002U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x8001U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0x8001U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    b0_far_call(cpu, 0x894CU, 0x0071U); /* post_hw_894c_0071 */
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x00EFU); /* far_e206_00ef */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)((uint16_t)0x1004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->ax = (uint16_t)((uint16_t)0x1006U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8C55U, 0x0027U); /* wca_diag_load_and_start */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_far_call(cpu, 0x8C55U, 0x0000U); /* wca_diag_wait_idle */
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07CU, 0x0000U); /* common_io_in16_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x8001U);
    if (B0_ZF(cpu)) goto L_8C4E6;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
L_8C4E6:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x035BU); /* far_e206_035b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8c55_00d0 @ 8C55:00D0 (phys 0x8C620, 902B, 305 insns)
 * @address 8C55:00D0 (phys 0x8C620, 902 bytes, 305 insns)
 * @ghidra void FUN_8000_c620(undefined2 param_1,char *param_2);
 * @calls common_io_out8(E07F:0000), far_e061_0000(E061:0000), far_e082_0000(E082:0000), far_e091_0127(E091:0127), far_f0bb_032a(F0BB:032A), far_f1d1_00dd(F1D1:00DD), far_f1d1_0e1d(F1D1:0E1D), far_f1d1_0e2d(F1D1:0E2D), far_f1d1_0e40(F1D1:0E40), far_f1d1_0e53(F1D1:0E53), ... (+5 more)
 */
uint16_t post_hw_8c55_00d0(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0060U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x58U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x5AU), (uint16_t)((uint16_t)0x0000U));
    b0_far_call(cpu, 0x8CF6U, 0x00F8U); /* post_hw_8cf6_00f8 */
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xF1D1U, 0x0E1DU); /* far_f1d1_0e1d */
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF1D1U, 0x0E2DU); /* far_f1d1_0e2d */
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8538U, 0x0000U); /* post_hw_8538_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (B0_ZF(cpu)) goto L_8C65D;
    goto L_8C99A;
L_8C65D:
    { uint16_t _ea = (uint16_t)(0x506U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x59U);
    if (!B0_ZF(cpu)) goto L_8C66A;
    goto L_8C80A;
L_8C66A:
    b0_far_call(cpu, 0xF1D1U, 0x0E40U); /* far_f1d1_0e40 */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x54U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x52U), (uint16_t)(cpu->dx));
    b0_far_call(cpu, 0xF1D1U, 0x0E53U); /* far_f1d1_0e53 */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x50U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4EU), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x56U), (uint16_t)((uint16_t)0x0000U));
L_8C685:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x56U)), (uint16_t)0x0020U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_8C6C5;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x56U)));
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x50U))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4EU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x60U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x5EU), (uint16_t)(cpu->dx));
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x56U)));
    cpu->si = (uint16_t)(b0_shl16(cpu, cpu->si, (uint8_t)((uint8_t)0x01U)));
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x54U))));
    cpu->es = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x56U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x50AU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x50CU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->es, (uint16_t)(cpu->si), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x60U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x56U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x56U)))));
    goto L_8C685;
L_8C6C5:
    b0_far_call(cpu, 0xF1D1U, 0x00DDU); /* far_f1d1_00dd */
    b0_far_call(cpu, 0x8CF6U, 0x0253U); /* post_hw_8cf6_0253 */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x5CU), (uint16_t)(cpu->ax));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4EU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x50U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x003EU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE061U, 0x0000U); /* far_e061_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x50AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x3EU)));
    cpu->ax = (uint16_t)(b0_not16(cpu, cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x50U); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU), (uint16_t)((uint16_t)0x0000U));
L_8C70B:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)), (uint16_t)0x0020U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_8C714;
    goto L_8C802;
L_8C714:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x5CU)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8CF6U, 0x0000U); /* wca_diag_run_transfer */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_far_call(cpu, 0x8CF6U, 0x01FDU); /* wca_diag_poll_irq_bit4 */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x58U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x58U)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_8C7B1;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x50U); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x50AU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x50CU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_not16(cpu, cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    if (!B0_ZF(cpu)) goto L_8C756;
    goto L_8C7F8;
L_8C756:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x5AU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8C75F;
    goto L_8C7F8;
L_8C75F:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x5AU), (uint16_t)((uint16_t)0x0001U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4EU)));
    b0_push(cpu, cpu->si);
    b0_far_call(cpu, 0xE061U, 0x0000U); /* far_e061_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)(cpu->dx));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x50AU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x50CU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_not16(cpu, cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x50U); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_inc16(cpu, cpu->di));
    cpu->di = (uint16_t)(b0_inc16(cpu, cpu->di));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x54U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0xDEADU));
    goto L_8C7F8;
L_8C7B1:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x5AU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_8C7F8;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x5AU), (uint16_t)((uint16_t)0x0001U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4EU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x50U)));
    b0_far_call(cpu, 0xE061U, 0x0000U); /* far_e061_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)(cpu->dx));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x50AU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x50CU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_not16(cpu, cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x50U); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x32U));
L_8C7F8:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x50U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x50U)), (uint16_t)0x0002U)));
    goto L_8C70B;
L_8C802:
    b0_far_call(cpu, 0x8CF6U, 0x00F8U); /* post_hw_8cf6_00f8 */
    goto L_8C9A0;
L_8C80A:
    cpu->ax = (uint16_t)((uint16_t)0x00F9U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0902U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00FCU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0202U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00FCU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0402U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x42U), (uint8_t)((uint8_t)0x16U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x41U), (uint8_t)((uint8_t)0x07U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU), (uint16_t)((uint16_t)0x0000U));
L_8C847:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)), (uint16_t)0x0020U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_8C874;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)));
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->cx = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cpu->bp);
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->cx));
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)));
    cpu->si = (uint16_t)(b0_shl16(cpu, cpu->si, (uint8_t)((uint8_t)0x01U)));
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, b0_rd16(cpu->cs, (uint16_t)(0x50AU))));
    cpu->es = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x50CU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di - 0x40U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)))));
    goto L_8C847;
L_8C874:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0046U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x46U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE082U, 0x0000U); /* far_e082_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x510U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x50EU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE091U, 0x0127U); /* far_e091_0127 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x48U), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->dx);
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0044U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE061U, 0x0000U); /* far_e061_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x50AU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU), (uint16_t)((uint16_t)0x0000U));
L_8C8D7:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)), (uint16_t)0x0020U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_8C8E0;
    goto L_8C96A;
L_8C8E0:
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)));
    cpu->si = (uint16_t)(b0_shl16(cpu, cpu->si, (uint8_t)((uint8_t)0x01U)));
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU))));
    cpu->es = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x48U)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x50AU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x50CU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_not16(cpu, cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si + 0x6U)));
    if (B0_ZF(cpu)) goto L_8C964;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x5AU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_8C964;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x5AU), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)));
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x48U)));
    cpu->bx = (uint16_t)(cpu->ax);
    cpu->cx = (uint16_t)(cpu->dx);
    b0_push(cpu, cpu->cx);
    cpu->ax = (uint16_t)(cpu->bx);
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0006U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE061U, 0x0000U); /* far_e061_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)(cpu->dx));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x50AU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x50CU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_not16(cpu, cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)));
    cpu->si = (uint16_t)(b0_shl16(cpu, cpu->si, (uint8_t)((uint8_t)0x01U)));
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU))));
    cpu->es = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x48U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si + 0x6U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x33U));
L_8C964:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)))));
    goto L_8C8D7;
L_8C96A:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x48U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU)));
    b0_far_call(cpu, 0xF0BBU, 0x032AU); /* far_f0bb_032a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00FFU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0902U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00FFU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0202U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_8C9A0;
L_8C99A:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x35U));
L_8C9A0:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8c55_0456 @ 8C55:0456 (phys 0x8C9A6, 384B, 140 insns)
 * @address 8C55:0456 (phys 0x8C9A6, 384 bytes, 140 insns)
 * @ghidra void FUN_8000_c9a6(undefined2 param_1,undefined1 *param_2);
 * @calls common_io_out8(E07F:0000), common_mmu_pulse_strobe(EFEB:065F), dss_81db_0000(81DB:0000), far_e061_0000(E061:0000), far_e082_0000(E082:0000), far_e091_0127(E091:0127), far_f0bb_032a(F0BB:032A)
 */
uint16_t post_hw_8c55_0456(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x001AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x81DBU, 0x0000U); /* dss_81db_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0xFU)), (uint8_t)0x4EU);
    if (!B0_ZF(cpu)) goto L_8C9EB;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xFU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE061U, 0x0000U); /* far_e061_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0059U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0x004EU));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x3FU));
    goto L_8CB20;
L_8C9EB:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0x0001U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    cpu->ax = (uint16_t)((uint16_t)0x00F9U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0902U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00FCU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0202U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00FCU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0402U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint8_t)((uint8_t)0xFDU));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint8_t)((uint8_t)0x06U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE082U, 0x0000U); /* far_e082_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x514U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x512U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE091U, 0x0127U); /* far_e091_0127 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xAU); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si + 0x6U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->si);
    b0_far_call(cpu, 0xF0BBU, 0x032AU); /* far_f0bb_032a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x9U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_8CA9B;
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    goto L_8CB00;
L_8CA9B:
    b0_far_call(cpu, 0xEFEBU, 0x065FU); /* common_mmu_pulse_strobe */
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint8_t)((uint8_t)0x07U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE082U, 0x0000U); /* far_e082_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x518U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x516U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE091U, 0x0127U); /* far_e091_0127 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xAU); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si + 0x6U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->si);
    b0_far_call(cpu, 0xF0BBU, 0x032AU); /* far_f0bb_032a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x9U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_8CB00;
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x32U));
L_8CB00:
    cpu->ax = (uint16_t)((uint16_t)0x00FFU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0902U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00FFU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0202U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_8CB20:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8c55_0680 @ 8C55:0680 (phys 0x8CBD0, 893B, 303 insns)
 * @address 8C55:0680 (phys 0x8CBD0, 893 bytes, 303 insns)
 * @ghidra void FUN_8000_cbd0(undefined2 param_1,char *param_2);
 * @calls common_io_out16(E07D:0000), common_io_out8(E07F:0000), far_e061_0000(E061:0000), far_e082_0000(E082:0000), far_e091_0000(E091:0000), far_f0bb_032a(F0BB:032A), far_f1d1_0e1d(F1D1:0E1D), far_f1d1_0e2d(F1D1:0E2D), far_f1d1_0e40(F1D1:0E40), post_hw_8538_0000(8538:0000), ... (+5 more)
 */
uint16_t post_hw_8c55_0680(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x005CU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x58U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x5AU), (uint16_t)((uint16_t)0x0000U));
    b0_far_call(cpu, 0x8CF6U, 0x00F8U); /* post_hw_8cf6_00f8 */
    b0_far_call(cpu, 0x8CF6U, 0x00B2U); /* post_hw_8cf6_00b2 */
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xF1D1U, 0x0E1DU); /* far_f1d1_0e1d */
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF1D1U, 0x0E2DU); /* far_f1d1_0e2d */
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8538U, 0x0000U); /* post_hw_8538_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (B0_ZF(cpu)) goto L_8CC21;
    goto L_8CF41;
L_8CC21:
    { uint16_t _ea = (uint16_t)(0x37EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x59U);
    if (!B0_ZF(cpu)) goto L_8CC2E;
    goto L_8CDBD;
L_8CC2E:
    b0_far_call(cpu, 0xF1D1U, 0x0E40U); /* far_f1d1_0e40 */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x50U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4EU), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x54U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x52U), (uint16_t)(cpu->dx));
    b0_far_call(cpu, 0x8CF6U, 0x0253U); /* post_hw_8cf6_0253 */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x5CU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x56U), (uint16_t)((uint16_t)0x0000U));
L_8CC4C:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x56U)), (uint16_t)0x0020U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_8CC72;
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x56U)));
    cpu->si = (uint16_t)(b0_shl16(cpu, cpu->si, (uint8_t)((uint8_t)0x01U)));
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, b0_rd16(cpu->cs, (uint16_t)(0x382U))));
    cpu->es = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x384U)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x54U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x54U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x54U)), (uint16_t)0x0002U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x56U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x56U)))));
    goto L_8CC4C;
L_8CC72:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4EU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x50U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x003EU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE061U, 0x0000U); /* far_e061_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x382U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x3EU)));
    cpu->ax = (uint16_t)(b0_not16(cpu, cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x50U); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU), (uint16_t)((uint16_t)0x0000U));
L_8CCAB:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)), (uint16_t)0x0020U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_8CCB4;
    goto L_8CDA6;
L_8CCB4:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x5CU)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8CF6U, 0x0000U); /* wca_diag_run_transfer */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x5CU)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8CF6U, 0x0121U); /* wca_diag_handshake_transfer */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x58U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x58U)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_8CD55;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x50U); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x382U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x384U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_not16(cpu, cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    if (!B0_ZF(cpu)) goto L_8CD03;
    goto L_8CD9C;
L_8CD03:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x5AU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8CD0C;
    goto L_8CD9C;
L_8CD0C:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x5AU), (uint16_t)((uint16_t)0x0001U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4EU)));
    b0_push(cpu, cpu->si);
    b0_far_call(cpu, 0xE061U, 0x0000U); /* far_e061_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)(cpu->dx));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x382U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x384U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_not16(cpu, cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x50U); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x50U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)((uint16_t)0xDEADU));
    goto L_8CD9C;
L_8CD55:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x5AU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_8CD9C;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x5AU), (uint16_t)((uint16_t)0x0001U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4EU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x50U)));
    b0_far_call(cpu, 0xE061U, 0x0000U); /* far_e061_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)(cpu->dx));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x382U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x384U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_not16(cpu, cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x50U); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x32U));
L_8CD9C:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x50U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x50U)), (uint16_t)0x0002U)));
    goto L_8CCAB;
L_8CDA6:
    b0_far_call(cpu, 0x8CF6U, 0x00F8U); /* post_hw_8cf6_00f8 */
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
L_8CDB7:
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_8CF47;
L_8CDBD:
    cpu->ax = (uint16_t)((uint16_t)0x00F9U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0902U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00FAU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0202U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00FCU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0402U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x42U), (uint8_t)((uint8_t)0x16U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x41U), (uint8_t)((uint8_t)0x07U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU), (uint16_t)((uint16_t)0x0000U));
L_8CDFA:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)), (uint16_t)0x0020U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_8CE27;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)));
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->cx = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cpu->bp);
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->cx));
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)));
    cpu->si = (uint16_t)(b0_shl16(cpu, cpu->si, (uint8_t)((uint8_t)0x01U)));
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, b0_rd16(cpu->cs, (uint16_t)(0x382U))));
    cpu->es = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x384U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di - 0x40U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)))));
    goto L_8CDFA;
L_8CE27:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0046U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x46U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE082U, 0x0000U); /* far_e082_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE091U, 0x0000U); /* far_e091_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x48U), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->dx);
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0044U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE061U, 0x0000U); /* far_e061_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x382U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU), (uint16_t)((uint16_t)0x0000U));
L_8CE80:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)), (uint16_t)0x0020U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_8CE89;
    goto L_8CF13;
L_8CE89:
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)));
    cpu->si = (uint16_t)(b0_shl16(cpu, cpu->si, (uint8_t)((uint8_t)0x01U)));
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU))));
    cpu->es = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x48U)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x382U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x384U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_not16(cpu, cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si + 0x6U)));
    if (B0_ZF(cpu)) goto L_8CF0D;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x5AU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_8CF0D;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x5AU), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)));
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x48U)));
    cpu->bx = (uint16_t)(cpu->ax);
    cpu->cx = (uint16_t)(cpu->dx);
    b0_push(cpu, cpu->cx);
    cpu->ax = (uint16_t)(cpu->bx);
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0006U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE061U, 0x0000U); /* far_e061_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)(cpu->dx));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x382U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x384U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_not16(cpu, cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)));
    cpu->si = (uint16_t)(b0_shl16(cpu, cpu->si, (uint8_t)((uint8_t)0x01U)));
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU))));
    cpu->es = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x48U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si + 0x6U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x33U));
L_8CF0D:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)))));
    goto L_8CE80;
L_8CF13:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x48U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU)));
    b0_far_call(cpu, 0xF0BBU, 0x032AU); /* far_f0bb_032a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00FFU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0902U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00FFU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0202U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    goto L_8CDB7;
L_8CF41:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x35U));
L_8CF47:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8cf6_00b2 @ 8CF6:00B2 (phys 0x8D012, 70B, 32 insns)
 * @address 8CF6:00B2 (phys 0x8D012, 70 bytes, 32 insns)
 * @ghidra void FUN_8000_d012(void);
 * @calls common_io_out16(E07D:0000)
 */
uint16_t post_hw_8cf6_00b2(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1006U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8cf6_00f8 @ 8CF6:00F8 (phys 0x8D058, 41B, 20 insns)
 * @address 8CF6:00F8 (phys 0x8D058, 41 bytes, 20 insns)
 * @ghidra void FUN_8000_d058(void);
 * @calls common_io_out16(E07D:0000)
 */
uint16_t post_hw_8cf6_00f8(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1900U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x007FU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1860U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8cf6_0253 @ 8CF6:0253 (phys 0x8D1B3, 58B, 27 insns)
 * @address 8CF6:0253 (phys 0x8D1B3, 58 bytes, 27 insns)
 * @ghidra void FUN_8000_d1b3(void);
 * @calls far_f1d1_0e40(F1D1:0E40)
 */
uint16_t post_hw_8cf6_0253(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_far_call(cpu, 0xF1D1U, 0x0E40U); /* far_f1d1_0e40 */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->si = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->si = (uint16_t)(b0_shr16(cpu, cpu->si, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    B0_SET_LO(cpu->cx, (uint8_t)0x05U);
    cpu->ax = (uint16_t)(b0_shr16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, cpu->si));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0xE000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_hw_8d1e_000e @ 8D1E:000E (phys 0x8D1EE, 82B, 41 insns)
 * @address 8D1E:000E (phys 0x8D1EE, 82 bytes, 41 insns)
 * @ghidra undefined4 FUN_8000_d1ee(undefined2 param_1,uint param_2,uint param_3);
 */
uint16_t post_hw_8d1e_000e(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->dx = (uint16_t)((uint16_t)0x1860U);
    cpu->ax = (uint16_t)((uint16_t)0x00E3U);
    b0_out16(cpu->dx, cpu->ax);
    cpu->dx = (uint16_t)((uint16_t)0x187EU);
    cpu->ax = b0_in16(cpu->dx);
    cpu->bx = (uint16_t)(cpu->ax);
    cpu->dx = (uint16_t)((uint16_t)0x1860U);
    cpu->ax = (uint16_t)((uint16_t)0x0063U);
    b0_out16(cpu->dx, cpu->ax);
    cpu->cx = (uint16_t)((uint16_t)0x0200U);
L_8D210:
    cpu->bx = (uint16_t)(b0_and16(cpu, cpu->bx, cpu->si));
    (void)b0_sub16(cpu, cpu->bx, cpu->di);
    if (B0_ZF(cpu)) goto L_8D23A;
    if ((cpu->cx == 0U)) goto L_8D23A;
    cpu->dx = (uint16_t)((uint16_t)0x1900U);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_out16(cpu->dx, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    b0_out16(cpu->dx, cpu->ax);
    cpu->dx = (uint16_t)((uint16_t)0x1860U);
    cpu->ax = (uint16_t)((uint16_t)0x00E3U);
    b0_out16(cpu->dx, cpu->ax);
    cpu->dx = (uint16_t)((uint16_t)0x187EU);
    cpu->ax = b0_in16(cpu->dx);
    cpu->bx = (uint16_t)(cpu->ax);
    cpu->dx = (uint16_t)((uint16_t)0x1860U);
    cpu->ax = (uint16_t)((uint16_t)0x0063U);
    b0_out16(cpu->dx, cpu->ax);
    cpu->cx = (uint16_t)(b0_dec16(cpu, cpu->cx));
    goto L_8D210;
L_8D23A:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}
